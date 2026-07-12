#!/usr/bin/env python3
"""verify.py — diff two per-frame state traces (golden vs current).

Self-contained comparator for the headless golden harness. Both traces come from
the SAME binary/build under the SAME determinized RNG/time/input, so no boot-flow
alignment is needed — frames line up 1:1. Fields listed in noise.txt (draw-derived
values + process-unique heap pointers flagged by the trace scripts) are ignored.

    verify.py <golden.jsonl> <current.jsonl> [--noise noise.txt]

Exit 0 = MATCH, 1 = DIVERGENCE, 2 = malformed/no-overlap.
"""
import sys, json, fnmatch, argparse


class Trace:
    def __init__(self, path):
        self.meta = None
        self.frames = {}     # f -> {label: value}
        self.end = None
        with open(path) as fh:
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
                key = "%s.%s" % (base, name)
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
    ap.add_argument("--label", default="")
    args = ap.parse_args()

    a, b = Trace(args.golden), Trace(args.current)
    names = a.meta.get("names") or {}
    ignore = load_noise(args.noise) + (a.meta.get("noise") or [])

    common = sorted(set(a.frames) & set(b.frames))
    if not common:
        print("%sno overlapping frames (golden %d, current %d)"
              % (args.label, len(a.frames), len(b.frames)))
        return 2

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
