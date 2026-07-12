'use strict';
// trace_common.js — shared engine for the differential-testing oracle.
//
// Loaded (via eval) by the thin per-side wrappers tools/trace_orig.js and
// tools/trace_port.js, which set globalThis.TRACE_DEF = { side, root }.
// Both binaries are unstripped and share mangled symbol names, so ONE field
// list + hook list below drives both sides. Output is a JSONL trace:
//
//   {"t":"meta",  ...}                        one header line (names, config)
//   {"t":"input", "f":N, "ev":"press", ...}   injected input events
//   {"t":"call",  "f":N, "fn":..., "args":[]} pivotal function calls
//   {"t":"frame", "f":N, "rng":k, "w":{...},  one snapshot per update()
//                 "en":{...}}
//   {"t":"end",   "frames":N}                 footer (proves a clean run)
//
// Frame index = number of completed superhex::update() calls. Input events
// are applied at update() ENTRY of their frame (before gameinput runs);
// the snapshot is taken at update() EXIT (after gamelogic).
//
// Determinization:
//   - ofRandom/ofRandomf/ofRandomuf are replaced by one shared LCG stream
//     (seeded from config; identical on both sides).
//   - ofGetElapsedTime{Millis,Micros,f} return frame-derived values.
//   - musicclass::play / playef are logged and (by default) no-op'd; any
//     *SoundPlayer::getPosition returns 0.0f — the original keys camera zoom
//     off music position, which the port SCOPE-CUTs.
//
// Config: JSON at <root>/build/trace/<side>.config.json (written by
// tools/diffbehavior.py run); missing file = defaults below.

const DEF = globalThis.TRACE_DEF;
if (!DEF || !DEF.side || !DEF.root)
    throw new Error('TRACE_DEF not set — load via trace_orig.js / trace_port.js');

// ---------------------------------------------------------------------------
// THE SHARED FIELD LIST.
// Bases: gc = gameclass (app+0x18), gfx = graphicsclass (app+0xc1d8),
//        app = the superhex object itself.
// Windows are [off, end) dumps of little-endian int32s; every int in a window
// is compared. NAMES gives friendly labels for known offsets (they ride along
// in the meta line so diffbehavior.py needs no second copy).
// ---------------------------------------------------------------------------
const BASES = { app: 0x0, gc: 0x18, gfx: 0xc1d8 };

const WINDOWS = [
    { key: 'gA', base: 'gc',  off: 0x0,    end: 0x60   }, // flags/geometry head
    { key: 'gB', base: 'gc',  off: 0xe0,   end: 0x150  }, // start/camera cluster
    { key: 'gW', base: 'gc',  off: 0x2860, end: 0x28f0 }, // wave/angle/timer cluster
    { key: 'gS', base: 'gc',  off: 0x5380, end: 0x55a0 }, // the state machine cluster
    { key: 'xP', base: 'gfx', off: 0x29f0, end: 0x2a00 }, // changepal flag/val
    { key: 'xV', base: 'gfx', off: 0x87e8, end: 0x87f0 }, // vcount/index_count
    { key: 'gX', base: 'gc',  off: 0x2928, end: 0x2970 }, // geometry x-buffer [0..8] (double)
    { key: 'gY', base: 'gc',  off: 0x3288, end: 0x32d0 }, // geometry y-buffer [0..8] (double)
    { key: 'gF', base: 'gc',  off: 0x5588, end: 0x55a0 }, // proj scale + fov cluster
    { key: 'gZ', base: 'gc',  off: 0x3be8, end: 0x3c30 }, // geometry z-buffer [0..8] (double)
    { key: 'gSX',base: 'gc',  off: 0x49f8, end: 0x4a40 }, // projected screen-x [0..8] (int)
];

// enemy array: gc+0x150, 500 slots x 0x14 = {int p1,int dist,int p3,int p4,u8 active}
const ENEMIES = { base: 'gc', off: 0x150, slots: 500, stride: 0x14,
                  countOff: 0x2860, detailCap: 32 };

const NAMES = {
    'gc+0x8':    'state8',
    'gc+0xe4':   'start_pulse',
    'gc+0xf0':   'camera_zoom',
    'gc+0xfc':   'start_divisor',
    'gc+0x114':  'cursector',
    'gc+0x2860': 'enemy_count',
    'gc+0x2864': 'next_level_time',
    'gc+0x2868': 'wave_delay',
    'gc+0x286c': 'waves_generated',
    'gc+0x2874': 'wave_kind_flag',
    'gc+0x2884': 'angle_prev',
    'gc+0x2888': 'player_angle',
    'gc+0x2898': 'check_collisions_flag',
    'gc+0x28b8': 'current_time',
    'gc+0x28c4': 'zoom_target',
    'gc+0x28c8': 'damage_flash_timer',
    'gc+0x28cc': 'levelup_flag',
    'gc+0x28d0': 'pulse_decay_timer',
    'gc+0x28d4': 'cur_stage_num',
    'gc+0x28e4': 'wave_pattern_seed',
    'gc+0x5388': 'seekangle_cur',
    'gc+0x538c': 'visual_override_value',
    'gc+0x5390': 'visual_pulse_state',
    'gc+0x5394': 'visual_pulse_value',
    'gc+0x5398': 'visual_pulse_trigger',
    'gc+0x539c': 'visual_sweep_state',
    'gc+0x53a0': 'visual_sweep_value',
    'gc+0x53a4': 'visual_sweep_timer',
    'gc+0x53a8': 'rotation_effect_state',
    'gc+0x53ac': 'rotation_effect_timer',
    'gc+0x53b0': 'stage_transition_state',
    'gc+0x53b4': 'pulse_cooldown',
    'gc+0x53bc': 'curstage',
    'gc+0x53c0': 'rotation',
    'gc+0x53c8': 'compl_a0', 'gc+0x53cc': 'compl_a1', 'gc+0x53d0': 'compl_a2',
    'gc+0x53e0': 'compl_b0', 'gc+0x53e4': 'compl_b1', 'gc+0x53e8': 'compl_b2',
    'gc+0x5408': 'winlevel_flag_5408',
    'gc+0x5410': 'hyperflag',
    'gc+0x5448': 'bar_start',
    'gc+0x544c': 'bar_end',
    'gc+0x5450': 'bar_cur',
    'gc+0x551c': 'postrun_countdown_state',
    'gc+0x5524': 'postrun_stage',
    'gc+0x5570': 'menu_return_state',
    'gfx+0x29f0': 'changepal_flag',
    'gfx+0x29f8': 'changepal_val',
    'gfx+0x87e8': 'vcount',
    'gfx+0x87ec': 'index_count',
};

// Labels that can never match across two processes: std::string members
// (the 0xbabbb8-style empty-rep pointer noted in PORT.md) and other heap
// pointers that landed inside the snapshot windows. diffbehavior.py ignores
// these by default (override with --no-default-ignore).
const NOISE = [
    'gc+0x40', 'gc+0x44', 'gc+0x48', 'gc+0x4c', 'gc+0x50', 'gc+0x54',
    'gc+0x58', 'gc+0x5c',                       // string members in the head
    'gc+0x108', 'gc+0x10c',                     // pointer in the start cluster
    'gc+0x5458', 'gc+0x545c', 'gc+0x5460', 'gc+0x5464', 'gc+0x5468',
    'gc+0x546c', 'gc+0x5470', 'gc+0x5474', 'gc+0x5478', 'gc+0x547c',
    'gc+0x5480', 'gc+0x5484', 'gc+0x5488', 'gc+0x548c', 'gc+0x5490',
    'gc+0x5494', 'gc+0x5498', 'gc+0x549c', 'gc+0x54a0', 'gc+0x54a4',
    'gc+0x54a8', 'gc+0x54ac', 'gc+0x54b0', 'gc+0x54b4',
    'gc+0x54b8', 'gc+0x54bc', 'gc+0x54c0', 'gc+0x54c4', 'gc+0x54c8',
    'gc+0x54cc', 'gc+0x54d0', 'gc+0x54d4', 'gc+0x54d8', 'gc+0x54dc',
    'gc+0x54e0', 'gc+0x54e4', 'gc+0x54e8', 'gc+0x54ec', 'gc+0x54f0',
    'gc+0x54f4',                                // std::string array
    'gc+0x5550', 'gc+0x5554', 'gc+0x5558', 'gc+0x555c', 'gc+0x5560',
    'gc+0x5564',                                // more heap pointers
];

// Pivotal calls to log. args: 'i' = int32 (by position, `this` is arg 0).
// mute: replace with a logging no-op when cfg.hooks.mute_music is on.
const CALLS = [
    { sym: '_ZN9gameclass12generatewaveEi',  name: 'generatewave',  args: [1] },
    { sym: '_ZN9gameclass13changetostageEiR13graphicsclassR10musicclass',
      name: 'changetostage', args: [1] },
    { sym: '_ZN9gameclass7restartEv',        name: 'restart',       args: [] },
    { sym: '_ZN9gameclass10resetwavesEv',    name: 'resetwaves',    args: [] },
    { sym: '_ZN9gameclass8winlevelEv',       name: 'winlevel',      args: [] },
    { sym: '_ZN9gameclass7levelupEi',        name: 'levelup',       args: [1] },
    { sym: '_ZN9gameclass9seekangleEi',      name: 'seekangle',     args: [1] },
    { sym: '_ZN9gameclass8addenemyEiiii',    name: 'addenemy',      args: [1, 2, 3, 4] },
    { sym: '_ZN13graphicsclass6setpalEib',   name: 'setpal',        args: [1, 2] },
    { sym: '_ZN10musicclass6playefEi',       name: 'playef',        args: [1], mute: true },
    { sym: '_ZN10musicclass6playefEii',      name: 'playef2',       args: [1, 2], mute: true },
    { sym: '_ZN10musicclass4playEi',         name: 'musicplay',     args: [1], mute: true },
];

const KEYMAP = { left: 356, up: 357, right: 358, down: 359,
                 enter: 13, esc: 27, space: 32 };

// ---------------------------------------------------------------------------
// config
// ---------------------------------------------------------------------------
const cfg = {
    out: DEF.root + '/out.jsonl',
    frames: 600,
    input: [],                       // [{f, ev:'press'|'release', key}]
    rng_seed: 0xC0FFEE,
    hooks: { rng: true, time: true, mute_music: true, fix_sound_position: true },
    exit_when_done: true,
};
(function loadConfig() {
    const path = DEF.root + '/config.json';
    let text = null;
    try { text = File.readAllText(path); } catch (e) { return; }
    const user = JSON.parse(text);
    for (const k of ['out', 'frames', 'rng_seed', 'input', 'exit_when_done',
                     'debug_ra', 'fake_timer'])
        if (user[k] !== undefined) cfg[k] = user[k];
    if (user.hooks)
        for (const k in user.hooks) cfg.hooks[k] = user.hooks[k];
})();
for (const ev of cfg.input) {
    if (typeof ev.key === 'string') {
        const k = KEYMAP[ev.key.toLowerCase()];
        if (k === undefined) throw new Error('unknown key name: ' + ev.key);
        ev.key = k;
    }
}
cfg.input.sort((a, b) => a.f - b.f);

// ---------------------------------------------------------------------------
// symbol resolution (both binaries are unstripped; match by mangled name)
// ---------------------------------------------------------------------------
const mainMod = Process.mainModule;
const symAddr = {};
for (const s of mainMod.enumerateSymbols())
    if (s.name && !s.address.isNull()) symAddr[s.name] = s.address;

function mustSym(name) {
    const a = symAddr[name];
    if (!a) throw new Error('symbol not found in ' + mainMod.name + ': ' + name);
    return a;
}
function findSymLike(substrs) {   // all substrings must appear
    for (const n in symAddr)
        if (substrs.every(s => n.indexOf(s) >= 0)) return { name: n, addr: symAddr[n] };
    return null;
}
function gexport(name) {          // libc export, across frida API versions
    if (typeof Module.findGlobalExportByName === 'function') {
        const a = Module.findGlobalExportByName(name);
        if (a) return a;
    }
    if (typeof Module.findExportByName === 'function') {
        const a = Module.findExportByName(null, name);
        if (a) return a;
    }
    throw new Error('libc export not found: ' + name);
}

// ---------------------------------------------------------------------------
// trace output
// ---------------------------------------------------------------------------
const outFile = new File(cfg.out, 'w');
function emit(o) { outFile.write(JSON.stringify(o) + '\n'); }

let frames = 0;          // completed update() calls
let seenUpdate = false;
let rngCount = 0;

emit({
    t: 'meta', side: DEF.side, binary: mainMod.path, base: mainMod.base.toString(),
    frames: cfg.frames, rng_seed: cfg.rng_seed, hooks: cfg.hooks,
    input: cfg.input, windows: WINDOWS, names: NAMES, bases: BASES,
    enemies: ENEMIES, noise: NOISE, wallclock: new Date().toISOString(),
});

// ---------------------------------------------------------------------------
// deterministic RNG + time hooks
// ---------------------------------------------------------------------------
let lcgState = cfg.rng_seed >>> 0;
function uniform() {
    lcgState = (Math.imul(lcgState, 1664525) + 1013904223) >>> 0;
    rngCount++;
    return (lcgState >>> 8) / 16777216.0;   // 24-bit mantissa, engine-stable
}
if (cfg.hooks.rng) {
    Interceptor.replace(mustSym('_Z8ofRandomf'), new NativeCallback(
        max => uniform() * max, 'float', ['float']));
    Interceptor.replace(mustSym('_Z8ofRandomff'), new NativeCallback(
        (a, b) => a + uniform() * (b - a), 'float', ['float', 'float']));
    Interceptor.replace(mustSym('_Z9ofRandomfv'), new NativeCallback(
        () => uniform() * 2 - 1, 'float', []));
    Interceptor.replace(mustSym('_Z10ofRandomufv'), new NativeCallback(
        () => uniform(), 'float', []));
}
// Frame-derived clock. It must still ADVANCE between reads within one frame:
// the original blocks in an in-frame duration wait at game start (freezing
// the clock deadlocks it at frame ~147). Each read moves time forward 1 ms;
// the counter resets at every update() entry, so values stay a deterministic
// function of the frame index + read order.
let timeCalls = 0;
function nowMs() { timeCalls++; return frames * 17 + timeCalls; }
if (cfg.hooks.time) {
    Interceptor.replace(mustSym('_Z22ofGetElapsedTimeMillisv'), new NativeCallback(
        () => nowMs(), 'int', []));
    const micros = findSymLike(['ofGetElapsedTimeMicros']);
    if (micros)
        Interceptor.replace(micros.addr, new NativeCallback(
            () => nowMs() * 1000, 'uint64', []));
    const timef = findSymLike(['ofGetElapsedTimef']);
    if (timef)
        Interceptor.replace(timef.addr, new NativeCallback(
            () => nowMs() / 1000.0, 'float', []));
}
if (cfg.hooks.fix_sound_position) {
    // the original keys camera zoom off music position; port SCOPE-CUTs it
    const gp = findSymLike(['SoundPlayer', 'getPosition']);
    if (gp)
        Interceptor.replace(gp.addr, new NativeCallback(() => 0, 'float', ['pointer']));
}

// ---------------------------------------------------------------------------
// pivotal-call logging (and music muting)
// ---------------------------------------------------------------------------
// With cfg.debug_ra, each call event carries the call site's return address
// (module-relative) — how the collision hunt located the death dispatch.
function logCall(name, argv, retaddr) {
    const rec = { t: 'call', f: frames, pre: !seenUpdate || undefined,
                  fn: name, args: argv };
    if (cfg.debug_ra && retaddr)
        rec.ra = '0x' + retaddr.sub(mainMod.base).toString(16);
    emit(rec);
}
for (const c of CALLS) {
    const addr = symAddr[c.sym];
    if (!addr) { console.error('[trace] missing (skipped): ' + c.sym); continue; }
    if (c.mute && cfg.hooks.mute_music) {
        const types = ['pointer'].concat(c.args.map(() => 'int'));
        Interceptor.replace(addr, new NativeCallback(function () {
            logCall(c.name, Array.prototype.slice.call(arguments, 1),
                    this.returnAddress);
        }, 'void', types));
    } else {
        Interceptor.attach(addr, {
            onEnter(args) {
                logCall(c.name, c.args.map(i => args[i].toInt32()),
                        this.returnAddress);
            },
        });
    }
}

// ---------------------------------------------------------------------------
// per-frame: input injection at update() entry, snapshot at update() exit
// ---------------------------------------------------------------------------
const keyPressed  = new NativeFunction(mustSym('_ZN8superhex10keyPressedEi'),
                                       'void', ['pointer', 'int']);
const keyReleased = new NativeFunction(mustSym('_ZN8superhex11keyReleasedEi'),
                                       'void', ['pointer', 'int']);
const libcExit = new NativeFunction(gexport('_exit'), 'void', ['int']);

let inputIdx = 0;
let appPtr = null;

function fnv1a(bytes) {
    let h = 0x811c9dc5;
    for (let i = 0; i < bytes.length; i++) {
        h ^= bytes[i];
        h = (h + ((h << 1) + (h << 4) + (h << 7) + (h << 8) + (h << 24))) >>> 0;
    }
    return h >>> 0;
}

function snapshot(app) {
    const w = {};
    for (const win of WINDOWS) {
        const p = app.add(BASES[win.base] + win.off);
        const n = (win.end - win.off) >> 2;
        const dv = new DataView(p.readByteArray(n * 4));
        const a = new Array(n);
        for (let i = 0; i < n; i++) a[i] = dv.getInt32(i * 4, true);
        w[win.key] = a;
    }
    const eBase = app.add(BASES[ENEMIES.base] + ENEMIES.off);
    const eBuf = eBase.readByteArray(ENEMIES.slots * ENEMIES.stride);
    const eBytes = new Uint8Array(eBuf);
    const dv = new DataView(eBuf);
    const count = app.add(BASES[ENEMIES.base] + ENEMIES.countOff).readS32();
    const slots = [];
    const lim = Math.min(Math.max(count, 0), ENEMIES.slots);
    for (let i = 0; i < lim && slots.length < ENEMIES.detailCap; i++) {
        const o = i * ENEMIES.stride;
        slots.push([i, dv.getInt32(o, true), dv.getInt32(o + 4, true),
                    dv.getInt32(o + 8, true), dv.getInt32(o + 12, true),
                    eBytes[o + 16]]);
    }
    return { w: w, en: { n: count, hash: fnv1a(eBytes), slots: slots } };
}

let fakeTimerDone = false;
Interceptor.attach(mustSym('_ZN8superhex6updateEv'), {
    onEnter(args) {
        seenUpdate = true;
        timeCalls = 0;
        appPtr = args[0];
        // fake_timer: once, at run start (in-run stage, pulse settled, timer
        // ticking), jump the run timer to N jiffies — identical on both
        // sides, so traces stay comparable while fast-forwarding the
        // rank/win thresholds.
        if (cfg.fake_timer > 0 && !fakeTimerDone) {
            const stage = appPtr.add(0x53d4).readS32();
            const pulse = appPtr.add(0xfc).readS32();
            const t = appPtr.add(0x28d0).readS32();
            if (stage >= 0 && stage <= 3 && pulse < 1 &&
                t > 0 && t < cfg.fake_timer) {
                appPtr.add(0x28d0).writeS32(cfg.fake_timer);
                fakeTimerDone = true;
                emit({ t: 'fake_timer', f: frames, from: t, to: cfg.fake_timer });
            }
        }
        while (inputIdx < cfg.input.length && cfg.input[inputIdx].f <= frames) {
            const ev = cfg.input[inputIdx++];
            emit({ t: 'input', f: frames, ev: ev.ev, key: ev.key });
            (ev.ev === 'press' ? keyPressed : keyReleased)(appPtr, ev.key);
        }
    },
    onLeave(_ret) {
        const s = snapshot(appPtr);
        emit({ t: 'frame', f: frames, rng: rngCount, w: s.w, en: s.en });
        outFile.flush();
        frames++;
        if (frames >= cfg.frames) {
            emit({ t: 'end', frames: frames });
            outFile.flush();
            outFile.close();
            if (cfg.exit_when_done) libcExit(0);
        }
    },
});

// DIAG: read the geometry buffer right after compose3dframe (before
// transformscene) to separate the two, plus sintable[321].
try {
    let cfGc = null, cfHc = null, cfDone = false;
    Interceptor.attach(mustSym('_ZN13graphicsclass14compose3dframeER9gameclassR9helpclass'), {
        onEnter(args) {
            cfGc = args[1]; cfHc = args[2];
            if (!cfDone && frames >= 20) {
                console.log('[cf] onEnter sides(0xfc)=' + cfGc.add(0xfc).readS32() +
                    ' 53b0=' + cfGc.add(0x53b0).readS32() +
                    ' f0=' + cfGc.add(0xf0).readS32() +
                    ' 28bc=' + cfGc.add(0x28bc).readS32() +
                    ' 138=' + cfGc.add(0x138).readDouble().toFixed(2) +
                    ' 144=' + cfGc.add(0x144).readS32());
            }
        },
        onLeave() {
            if (cfDone || frames < 20) return;
            cfDone = true;
            const gx = [], gy = [];
            for (let i = 0; i < 6; i++) {
                gx.push(cfGc.add(0x2928 + i * 8).readDouble().toFixed(1));
                gy.push(cfGc.add(0x3288 + i * 8).readDouble().toFixed(1));
            }
            const sinp = cfHc.readPointer();
            const s321 = sinp.isNull() ? 'NULL' : sinp.add(321 * 8).readDouble().toFixed(3);
            const ec = cfGc.add(0xec).readS32();
            console.log('[cf] postCompose(pre-transform) gX=[' + gx.join(',') +
                        '] gY=[' + gy.join(',') + '] sin[321]=' + s321 + ' ec=' + ec);
        }
    });
} catch (e) { console.log('[cf] hook failed: ' + e); }

// DIAG: log the first setpoint calls of frame 20 — (i, x written to gc+0x2928+i*8).
try {
    let spGc = null, spI = 0, spN = 0;
    Interceptor.attach(mustSym('_ZN9gameclass8setpointEidddi'), {
        onEnter(args) { spGc = args[0]; spI = args[1].toInt32(); },
        onLeave() {
            if (frames !== 20 || spN >= 8) return;
            spN++;
            const x = spGc.add(0x2928 + spI * 8).readDouble();
            const rad = spGc.add(0xf0).readS32() + spGc.add(0x28bc).readS32();
            const ang = spGc.add(0x120).readS32();
            // recompute expected x = sintable[ang]*rad using the same helpclass table
            const hc = appPtr.add(0x3e128);
            const sinp = hc.readPointer();
            const st = sinp.isNull() ? NaN : sinp.add(ang * 8).readDouble();
            console.log('[sp] i=' + spI + ' xWritten=' + x.toFixed(1) +
                        ' rad=' + rad + ' ang=' + ang + ' sin[ang]=' + st.toFixed(3) +
                        ' expected=' + (st * rad).toFixed(1));
        }
    });
} catch (e) { console.log('[sp] hook failed: ' + e); }

console.log('[trace] ' + DEF.side + ': hooks installed, tracing ' + cfg.frames +
            ' frames to ' + cfg.out);
