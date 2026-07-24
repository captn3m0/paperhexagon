#!/usr/bin/env python3
# gen_layout.py — dump a per-build DWARF layout map so the trace reads game state
# by MEMBER (not fixed offset), making the golden gate independent of the pinned
# layout. Writes tests/trace_layout.js (loaded by trace_common.js).
import re, subprocess, json, sys, os
HERE = os.path.dirname(os.path.abspath(__file__))
BIN = sys.argv[1] if len(sys.argv)>1 else os.path.join(HERE, '..', 'dist', 'paperhexagon')
NOISE = os.path.join(HERE, 'noise.txt')
OUT = os.path.join(HERE, 'trace_layout.js')
def dump(cls):
    out=subprocess.run(['gdb','-batch','-ex','set max-value-size unlimited',
                        '-ex',f'ptype /o {cls}',BIN],capture_output=True,text=True).stdout.splitlines()
    stack=[[]]; oi=[None]
    for l in out[1:]:
        mem=re.match(r'/\*\s*(\d+)\s*\|\s*(\d+)\s*\*/\s+(.+?)\s+([A-Za-z_]\w*)(\[(\d+)\])?;\s*$',l)
        opens=l.rstrip().endswith('{'); closem=re.match(r'\s*\}\s*([A-Za-z_]\w*)?\s*;',l)
        if opens:
            m=re.match(r'/\*\s*(\d+)\s*\|\s*(\d+)\s*\*/\s*(.*?)\s*\{',l)
            oi.append((int(m.group(1)),int(m.group(2)),m.group(3)) if m else None); stack.append([])
        elif closem:
            fr=stack.pop(); o=oi.pop()
            if closem.group(1) is None: stack[-1].extend(fr)
            elif o: stack[-1].append((o[0],o[1],closem.group(1),o[2] or 'agg',1))
        elif mem:
            stack[-1].append((int(mem.group(1)),int(mem.group(2)),mem.group(4),mem.group(3).strip(),
                              int(mem.group(6)) if mem.group(6) else 1))
    return sorted(stack[0])
def off_of(rows,name):
    for o,sz,n,t,c in rows:
        if n==name: return o,sz
    return None,None
gc=dump('gameclass'); gfx=dump('graphicsclass'); shx=dump('superhex'); en=dump('enemyclass')
gc_base=off_of(shx,'_gc')[0]; gfx_base=off_of(shx,'_gfx')[0]
def kind(t): return 'd' if 'double' in t else ('c' if t.strip() in ('char','unsigned char','_Bool') else 'i')
# Capture windows are defined by MEMBER NAME (not byte range) so the golden gate
# survives freeing the layout -- relayout moves members to new offsets but keeps
# their names, so the same state is captured/compared. (Pads are excluded here:
# they carry no behavioral state and are being deleted; strings/geometry stay in
# the noise set.) Members are emitted in current-offset order.
WINDOWS_BY_NAME=[
  ('gA','gc',['state8','soundenabled','fullscreen','field_1c','field_20','assigned',
    'field_2d','field_30','await_key_release','field_38','controlnames']),
  ('gB','gc',['field_e0','start_pulse','scene_rotation','start_camera','start_divisor','str_108',
    'cursector','field_118','field_120','field_124','field_12c','field_130','field_134',
    'field_138','morph_state','wave_cycle_step']),
  ('gW','gc',['enemy_count','next_level_time','wave_delay','waves_generated','wave_kind_flag',
    'wall_speed','start_val_a','start_val_b','rotate_speed','wall_contact','check_collisions_flag',
    'besttimes','current_time','camera_offset','field_28c0','damage_flash_timer','levelup_flag',
    'pulse_decay_timer','cur_stage_num','level_progress','field_28dc','wave_pattern_seed']),
  ('gS','gc',['field_5380','seekangle_cur','visual_override_value','visual_pulse_state',
    'visual_pulse_value','visual_pulse_trigger','visual_sweep_state','visual_sweep_value',
    'visual_sweep_timer','rotation_effect_state','rotation_effect_timer','stage_transition_state',
    'pulse_cooldown','curstage','rotation','compl_a','compl_b','menu_id','wheel_spin',
    'win_state','first_wave_pending','hyperflag','side_change_pending','field_5418','field_541c','field_5420',
    'field_5424','field_5428','field_542c','levelthresh','bar_start','bar_end','bar_cur',
    'levelnames','graphicsmode','camdepth','field_5508','field_550c','tutorial_active','tutorial_phase',
    'tutorial_tick','tutorialflag','special_screen','field_5524','field_5530','field_5538','field_553c',
    'rotate_dir','field_5544','credits','field_5568','field_556c','field_5570','field_5574',
    'field_5578','field_557c','field_5580','projsx','projsy','splash_fade_active',
    'splash_fade_timer']),
  ('xP','gfx',['changepal_flag','changepal_val','field_29fc']),
  ('xV','gfx',['vcount','index_count']),
  ('gX','gc',['geom_x']),('gY','gc',['geom_y']),('gZ','gc',['geom_z']),('gSX','gc',['screenx']),
]
# Draw-derived scratch buffers: 8.4KB/frame of always-noise-masked floats.
# Captured only under debug_geom (render investigations), skipped in the gate.
DIAG_WINDOWS={'gX','gY','gZ','gSX'}
rows={'gc':gc,'gfx':gfx}
windows=[]
for key,base,names in WINDOWS_BY_NAME:
    nameset=set(names); order={n:i for i,n in enumerate(names)}
    mems=sorted(([n,o,sz,c,kind(t)] for o,sz,n,t,c in rows[base] if n in nameset),
                key=lambda m: order[m[0]])
    win={'key':key,'base':base,'members':mems}
    if key in DIAG_WINDOWS: win['diag']=True
    windows.append(win)
enc,ens=off_of(gc,'enemies'); ensize=en[-1][0]+en[-1][1] if en else 0x14
countoff=off_of(gc,'enemy_count')[0]
layout={'bases':{'gc':gc_base,'gfx':gfx_base},'windows':windows,
        'enemies':{'off':enc,'stride':(en[0][1] if en else 0x14) if False else 0x14,
                   'countOff':countoff,'slots':500,'detailCap':32}}
# enemyclass stride = its size
layout['enemies']['stride']=(ens//500 if ens else 0x14)
# fake_timer hook fields (gameclass members) + noise re-expressed as member names
def offn(rows,name):
    for o,sz,n,t,c in rows:
        if n==name: return o
    return None
layout['hook']={'pulse':offn(gc,'start_pulse'),'timer':offn(gc,'current_time'),'stage':offn(gc,'curstage')}
# ctl = gameclass members the autopilot reads/uses to steer a live run (resolved
# by name so the bot survives relayout). enemies{} above carries the wall array.
CTL_MEMBERS=['start_val_b','start_divisor','rotate_speed','wall_speed','start_pulse',
             'start_camera','curstage','enemy_count','check_collisions_flag','tutorial_active',
             'wave_delay','side_change_pending','morph_state','first_wave_pending','waves_generated',
             'wave_kind_flag','visual_pulse_state','visual_sweep_state','camera_offset','wave_cycle_step',
             'wave_pattern_seed']
layout['ctl']={n:offn(gc,n) for n in CTL_MEMBERS}
# noise = fields that can never match run-to-run or across layouts:
#  (1) heap-pointer members (std::string / vector / raw pointers) -- process-unique
#  (2) draw-derived geometry buffers -- rendering scratch, not update() logic state
# Both are expressed as MEMBER names (whole array -> [*]) so they survive relayout.
HEAP_RE=re.compile(r'string|vector|_Rb_tree|map<|\bset<|ofPtr|shared_ptr|\*')
# pad/scratch members (naming convention _pNN / _padNN) are never behavioral
# state we want to anchor -- real fields get NAMED out of them. Noising them
# lets the layout-freeing refactor retype pads (char[] -> int[] etc.) without
# spuriously diverging the frozen golden, while named members stay compared.
PAD_RE=re.compile(r'^_p(ad)?[0-9A-Za-z_]')   # _pNN _padNN _p_NN _pg1 _ph ... (no real gc/gfx member starts with _p)
# element count exactly as snapshot() reads a member (must match verify.py flatten,
# which emits name[i] when >1 element, bare name otherwise).
def nelem(sz,t): k=kind(t); return sz if k=='c' else (sz//8 if k=='d' else sz//4)
def wild(base,n,sz,t): return f'{base}.{n}[*]' if nelem(sz,t)>1 else f'{base}.{n}'
# (3) draw-derived fields: rendering scratch written during draw(), not update()
# logic state -- listed by MEMBER NAME (not the old byte offsets in noise.txt,
# which stop corresponding to these members once the layout/ABI changes).
DRAW_NOISE={
  'gc':['geom_x','geom_y','geom_z','screenx',        # transformed-vertex buffers
        'bar_start','bar_end','bar_cur',             # NEW-RECORD bar rebase
        'field_118','field_120','field_124','field_134',  # per-draw GUI counters
        'field_5380',                                # compose3dframe scratch
        'field_5418','field_541c','field_5420','field_5424','field_5428','field_542c',
        'levelup_flag'],                             # decays per draw via the banner path
  'gfx':['vcount'],
}
noise=[]
rowsby={'gc':gc,'gfx':gfx}
for base,rows in rowsby.items():
    for o,sz,n,t,c in rows:
        if HEAP_RE.search(t) or PAD_RE.match(n): noise.append(wild(base,n,sz,t))
for base,names in DRAW_NOISE.items():
    for o,sz,n,t,c in rowsby[base]:
        if n in names: noise.append(wild(base,n,sz,t))
layout['noise']=sorted(set(noise))
open(OUT,'w').write('globalThis.TRACE_LAYOUT = '+json.dumps(layout)+';\n')
print(f"trace_layout.js: gc@{gc_base} gfx@{gfx_base} enemies@{enc} stride={layout['enemies']['stride']} countOff={countoff}, {sum(len(w['members']) for w in windows)} window members")
