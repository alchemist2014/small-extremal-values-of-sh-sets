#!/usr/bin/env python3
"""Check the translation stabiliser of every dumped solution (independence check)."""
import json
from math import prod

import os
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BASE = ROOT + "/experiments/middle_rank_modular"


def coords(i, mods):
    out = []
    for m in mods:
        out.append(i % m)
        i //= m
    return tuple(out)


def add(a, b, mods):
    return tuple((x + y) % m for x, y, m in zip(a, b, mods))


def main():
    out = {}
    for fname, mods in [("sol76.txt", (76,)), ("sols147.txt", (147,)), ("sols140.txt", (7, 5, 2, 2)),
                        ("sets_39.txt", (39,))]:
        rows = [tuple(map(int, l.split())) for l in open(f"{BASE}/{fname}") if l.strip()]
        N = prod(mods)
        trivial = 0
        for r in rows:
            s = frozenset(coords(i, mods) for i in r)
            st = [t for t in range(1, N) if frozenset(add(x, coords(t, mods), mods) for x in s) == s]
            trivial += (len(st) == 0)
        out[fname] = {"sets": len(rows), "trivial_stabiliser": trivial}
        print(fname, out[fname])
    json.dump(out, open(ROOT + "/verification/stabilisers_output.json", "w"), indent=1)


if __name__ == "__main__":
    main()
