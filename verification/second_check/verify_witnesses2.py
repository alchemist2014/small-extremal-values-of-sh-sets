#!/usr/bin/env python3
"""Independent witness checker, written from the definition.

For each claimed S_h-set, form every h-element subset and check that the
resulting h-fold sums are pairwise distinct (and that there are C(k,h) of them).
"""
from itertools import combinations
from math import comb
from functools import reduce

def check_cyclic(N, A, h, name):
    A = sorted(set(A))
    assert len(A) == len(A), name
    sums = [sum(c) % N for c in combinations(A, h)]
    ok = len(sums) == len(set(sums)) == comb(len(A), h)
    print(f"{name}: |A|={len(A)} h={h} group=Z_{N} sums={len(sums)} distinct={len(set(sums))} ok={ok}")
    if not ok:
        # show a collision
        seen = {}
        for c, s in zip(combinations(A, h), sums):
            if s in seen:
                print("  collision", seen[s], c, "sum", s)
                break
            seen[s] = c
    return ok

def check_product(mods, coords, h, name):
    # mods: list of cyclic factor moduli; coords: list of tuples
    pts = [tuple(x % m for x, m in zip(c, mods)) for c in coords]
    assert len(set(pts)) == len(pts), "duplicate points"
    sums = []
    for sub in combinations(pts, h):
        sums.append(tuple(sum(p[j] for p in sub) % mods[j] for j in range(len(mods))))
    ok = len(sums) == len(set(sums)) == comb(len(pts), h)
    print(f"{name}: |A|={len(pts)} h={h} group=" + "x".join(f"Z_{m}" for m in mods)
          + f" sums={len(sums)} distinct={len(set(sums))} ok={ok}")
    if not ok:
        seen = {}
        for c, s in zip(combinations(pts, h), sums):
            if s in seen:
                print("  collision", seen[s], c, "sum", s)
                break
            seen[s] = c
    return ok

def main():
    all_ok = True
    all_ok &= check_cyclic(39, [1,2,3,12,19,22,26], 3, "v_3(7)=39 witness")
    all_ok &= check_cyclic(76, [1,8,9,10,12,15,29,49], 4, "v_4(8)=76 witness")
    all_ok &= check_cyclic(147, [1,6,18,29,40,58,83,87,91], 4, "v_4^cyc(9)=147 witness")
    all_ok &= check_product([7,5,2,2],
        [(4,0,0,0),(0,1,0,0),(0,4,0,0),(5,0,1,0),(2,2,1,0),(2,3,1,0),
         (0,0,0,1),(1,0,0,1),(2,0,0,1)], 4, "v_4(9)=140 witness")
    print("ALL_OK" if all_ok else "FAILURE")
    return 0 if all_ok else 1

if __name__ == "__main__":
    raise SystemExit(main())
