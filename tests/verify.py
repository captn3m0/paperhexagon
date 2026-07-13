#!/usr/bin/env python3
"""verify.py — diff two per-frame state traces (golden vs current).

Self-contained comparator for the headless golden harness. Both traces come from
the SAME binary/build under the SAME determinized RNG/time/input, so no boot-flow
alignment is needed — frames line up 1:1. Fields listed in noise.txt (draw-derived
values + process-unique heap pointers flagged by the trace scripts) are ignored.

    verify.py <golden.jsonl[.zst]> <current.jsonl[.zst]> [--noise noise.txt]

Member renames: the golden's keys carry the member names it was captured with.
renames.txt (`gc.old_name = gc.new_name`, one per line) is applied to the golden
keys at load, so the frozen golden survives semantic renames without recapture.
A golden key absent from the current trace (rename without a map entry, removed
member) is a FAILURE — otherwise the field silently stops being compared.

Exit 0 = MATCH, 1 = DIVERGENCE/coverage loss, 2 = malformed/no-overlap.
"""
import sys, os, json, fnmatch, argparse, subprocess


def open_trace(path):
    if path.endswith(".zst"):
        p = subprocess.Popen(["zstd", "-dc", path], stdout=subprocess.PIPE, text=True)
        return p.stdout
    return open(path)


class Trace:
    def __init__(self, path, renames=None):
        self.meta = None
        self.frames = {}     # f -> {label: value}
        self.end = None
        self.renames = renames or {}
        with open_trace(path) as fh:
            for line in fh:
                line = line.strip()
                if not line:
                    continue
                rec = json.loads(line)
                t = rec["t"]
                if t == "meta":
                    self.meta = rec
                elif t == "frame":
                    self.frames[rec["f"]] = self._flatten(rec)
                elif t == "end":
                    self.end = rec
        if self.meta is None:
            raise SystemExit("no meta line in %s — trace did not start" % path)

    def _flatten(self, rec):
        out = {}
        for win in self.meta["windows"]:
            base = win["base"]
            for name, val in rec["w"][win["key"]].items():
                key = self.renames.get("%s.%s" % (base, name), "%s.%s" % (base, name))
                if isinstance(val, list):
                    for i, v in enumerate(val):
                        out["%s[%d]" % (key, i)] = v
                else:
                    out[key] = val
        en = rec["en"]
        out["enemy.n"] = en["n"]
        out["enemy.hash"] = en["hash"]
        for slot in en["slots"]:
            out["enemy[%d]" % slot[0]] = tuple(slot[1:])
        out["rng.count"] = rec["rng"]
        return out

    def label_name(self, label):
        name = (self.meta.get("names") or {}).get(label)
        return "%s (%s)" % (label, name) if name else label


def load_renames(path):
    """renames.txt: `gc.old_member = gc.new_member` per line (# comments ok).
    Maps the name a member had when the golden was captured to its current
    name; keep entries original -> latest (no chaining)."""
    ren = {}
    if path and os.path.exists(path):
        with open(path) as fh:
            for line in fh:
                line = line.split("#", 1)[0].strip()
                if not line:
                    continue
                old, new = (s.strip() for s in line.split("=", 1))
                ren[old] = new
    return ren


def rename_pattern(pat, ren):
    """Apply the rename map to a noise pattern (`gc.name` or `gc.name[*]`)."""
    if pat in ren:
        return ren[pat]
    if pat.endswith("]"):
        base, idx = pat.rsplit("[", 1)
        if base in ren:
            return "%s[%s" % (ren[base], idx)
    return pat


def load_noise(path):
    if not path:
        return []
    pats = []
    with open(path) as fh:
        for line in fh:
            line = line.split("#", 1)[0].strip()
            if line:
                pats.append(line)
    return pats


def ignored(label, patterns, names):
    name = names.get(label, "")
    for p in patterns:
        if p.endswith("[*]"):                       # whole-member wildcard: name + all indices
            base = p[:-3]
            if label == base or label.startswith(base + "["):
                return True
        elif fnmatch.fnmatch(label, p) or (name and fnmatch.fnmatch(name, p)):
            return True
    return False


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("golden")
    ap.add_argument("current")
    ap.add_argument("--noise", default=None)
    ap.add_argument("--renames",
                    default=os.path.join(os.path.dirname(os.path.abspath(__file__)),
                                         "renames.txt"))
    ap.add_argument("--label", default="")
    args = ap.parse_args()

    ren = load_renames(args.renames)
    a, b = Trace(args.golden, renames=ren), Trace(args.current)
    names = a.meta.get("names") or {}
    ignore = load_noise(args.noise) \
        + [rename_pattern(p, ren) for p in (a.meta.get("noise") or [])] \
        + (b.meta.get("noise") or [])

    common = sorted(set(a.frames) & set(b.frames))
    if not common:
        print("%sno overlapping frames (golden %d, current %d)"
              % (args.label, len(a.frames), len(b.frames)))
        return 2

    # Coverage: every (non-noise) golden field must still exist in the current
    # trace, else it silently stops being compared and the gate decays. Window
    # keys are identical on every frame, so one frame suffices; enemy[N] slot
    # keys legitimately come and go (set differences show in enemy.n/hash).
    wa = {l for l in a.frames[common[0]] if not l.startswith("enemy[")}
    wb = {l for l in b.frames[common[0]] if not l.startswith("enemy[")}
    lost = sorted(l for l in wa - wb if not ignored(l, ignore, names))
    added = sorted(l for l in wb - wa if not ignored(l, ignore, names))
    if added:
        print("%swarning: %d field(s) traced but not in golden (recapture to gate them): %s"
              % (args.label, len(added), " ".join(added[:8])))
    if lost:
        print("%sCOVERAGE LOSS: %d golden field(s) missing from current trace "
              "(renamed without a renames.txt entry, or member removed):"
              % (args.label, len(lost)))
        for l in lost[:12]:
            print("    %s" % a.label_name(l))
        return 1

    for f in common:
        fa, fb = a.frames[f], b.frames[f]
        bad = [l for l in fa
               if l in fb and fa[l] != fb[l] and not ignored(l, ignore, names)]
        if bad:
            print("%sFIRST DIVERGENCE at frame %d  (%d field(s))"
                  % (args.label, f, len(bad)))
            for l in bad[:12]:
                print("    %-22s golden=%s current=%s"
                      % (a.label_name(l), fa[l], fb[l]))
            return 1

    print("%sMATCH through frame %d (%d frames compared)"
          % (args.label, common[-1], len(common)))
    for t, tag in ((a, "golden"), (b, "current")):
        if t.end is None:
            print("%swarning: %s trace has no end marker (crashed / killed early?)"
                  % (args.label, tag))
            return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
