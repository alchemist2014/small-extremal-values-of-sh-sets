#!/usr/bin/env python3
"""Independent verification of the S_h-set witnesses, counts and orbit data.

Pure Python (stdlib only). Uses explicit coordinates and a separate
implementation from the C++ search programs in experiments/middle_rank_modular/.
"""
import json
from collections import Counter
from itertools import combinations
from math import gcd, prod

import os
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BASE = ROOT


def zn_add(x, y, mods):
    """Add two elements of Z_m1 x ... x Z_md given as coordinate tuples."""
    return tuple((a + b) % m for a, b, m in zip(x, y, mods))


def zn_index(coords, mods):
    r, mul = 0, 1
    for c, m in zip(coords, mods):
        r += c * mul
        mul *= m
    return r


def zn_coords(i, mods):
    out = []
    for m in mods:
        out.append(i % m)
        i //= m
    return tuple(out)


def h_sums(A, h, mods):
    """All h-element subset sums of A (list of coordinate tuples)."""
    out = []
    for comb in combinations(A, h):
        out.append(tuple(sum(c[i] for c in comb) % mods[i] for i in range(len(mods))))
    return out


def check_witness(A, h, mods, label):
    sums = h_sums(A, h, mods)
    distinct = len(set(sums)) == len(sums)
    print(f"{label}: |A|={len(A)} h={h} #sums={len(sums)} distinct={distinct}")
    return distinct, sums


def orbit_stats(sols0, k, mods, aut_generators=None):
    """sols0: list of tuples of coordinate-tuples, all containing the zero element.
    Returns counts of translation orbits, total sets (via translation), affine orbits."""
    N = prod(mods)
    zero = tuple([0] * len(mods))
    # 1. translation stabiliser trivial? and total distinct translates
    allsets = set()
    for s in sols0:
        for t in range(N):
            tc = zn_coords(t, mods)
            allsets.add(tuple(sorted(zn_add(x, tc, mods) for x in s)))
    total = len(allsets)
    # translation orbits: canonical by min over translations
    canon_t = {}
    for s in allsets:
        best = min(tuple(sorted(zn_add(x, zn_coords(t, mods), mods) for x in s)) for t in range(N))
        canon_t.setdefault(best, 0)
    return total, len(canon_t)


def main():
    res = {}
    # ---- witnesses from explicit coordinates ----
    # n=7, h=3 in Z_39: witness from the search (indices)
    w39 = [1, 2, 3, 12, 19, 22, 26]
    A39 = [zn_coords(i, (39,)) for i in w39]
    ok39, _ = check_witness(A39, 3, (39,), "v3(7) witness Z_39")
    # n=8, h=4 in Z_76
    w76 = [1, 8, 9, 10, 12, 15, 29, 49]
    A76 = [zn_coords(i, (76,)) for i in w76]
    ok76, _ = check_witness(A76, 4, (76,), "v4(8) witness Z_76")
    # n=9, h=4 in Z_147
    w147 = [1, 6, 18, 29, 40, 58, 83, 87, 91]
    A147 = [zn_coords(i, (147,)) for i in w147]
    ok147, _ = check_witness(A147, 4, (147,), "v4(9) cyclic witness Z_147")
    # n=9, h=4 in Z_7 x Z_5 x Z_2 x Z_2 (order 140) given as coordinates
    coords140 = [(4, 0, 0, 0), (0, 1, 0, 0), (0, 4, 0, 0), (5, 0, 1, 0), (2, 2, 1, 0),
                 (2, 3, 1, 0), (0, 0, 0, 1), (1, 0, 0, 1), (2, 0, 0, 1)]
    mods140 = (7, 5, 2, 2)
    idx140 = [zn_index(c, mods140) for c in coords140]
    print("index reconstruction from coordinates:", idx140)
    ok140, s140 = check_witness(coords140, 4, mods140, "v4(9) witness Z7xZ5xZ2xZ2")
    fibers = Counter((c[2], c[3]) for c in coords140)
    print("Z2xZ2 fiber distribution:", dict(fibers))
    # n=5, h=3 in Z_11
    ok11, _ = check_witness([zn_coords(i, (11,)) for i in (0, 1, 2, 4, 7)], 3, (11,), "v3(5) witness Z_11")
    # n=6, h=3 in Z_20
    ok20, _ = check_witness([zn_coords(i, (20,)) for i in (0, 1, 2, 4, 7, 13)], 3, (20,), "v3(6) witness Z_20")
    # n=4, h=3 in Z_4
    ok4, _ = check_witness([zn_coords(i, (4,)) for i in (0, 1, 2, 3)], 3, (4,), "v3(4) witness Z_4")

    # ---- dumped solution files: counts and orbit statistics ----
    files = {
        "Z_39 n=7 h=3": ("experiments/middle_rank_modular/sets_39.txt", (39,), 7),
        "Z_76 n=8 h=4": ("experiments/middle_rank_modular/sol76.txt", (76,), 8),
        "Z_147 n=9 h=4": ("experiments/middle_rank_modular/sols147.txt", (147,), 9),
        "Z7xZ5xZ2xZ2 n=9 h=4": ("experiments/middle_rank_modular/sols140.txt", (7, 5, 2, 2), 9),
    }
    out = {}
    for label, (path, mods, k) in files.items():
        rows = [tuple(map(int, l.split())) for l in open(f"{BASE}/{path}") if l.strip()]
        sets0 = [tuple(sorted(zn_coords(i, mods) for i in r)) for r in rows]
        N = prod(mods)
        # validity of every dumped solution
        valid = all(len(set(h_sums(s, 4 if k in (8, 9) else 3, mods))) ==
                    (70 if k == 8 else 126 if k == 9 else 35) for s in sets0)
        total, torb = orbit_stats(sets0, k, mods)
        nz = sum(1 for r in rows if 0 in r)
        out[label] = {"rows": len(rows), "with_zero": nz, "total": total, "translation_orbits": torb,
                      "formula_check": (nz * N // k == total) if nz == len(rows) else None, "all_valid": valid}
        print(label, out[label])
    json.dump({"witness_checks": {"Z39": ok39, "Z76": ok76, "Z147": ok147, "Z140": ok140,
                                  "Z11": ok11, "Z20": ok20, "Z4": ok4},
               "index_from_coords_140": idx140, "fiber_distribution_140": {str(k): v for k, v in fibers.items()},
               "files": out}, open(f"{BASE}/verification/verify_witnesses_output.json", "w"), indent=1)


if __name__ == "__main__":
    main()
