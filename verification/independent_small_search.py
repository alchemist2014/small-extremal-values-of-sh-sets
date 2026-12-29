#!/usr/bin/env python3
"""Independent exhaustive check of the small S_h values (pure Python, itertools).

Checks, for small orders, that no k-subset of Z_N has all C(k,h) h-sums distinct,
by direct enumeration over all k-subsets of the residues (no pruning, no
symmetry reduction).
"""
import json
from itertools import combinations
from math import comb

import os
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BASE = ROOT


def exists(k, h, N):
    """Return (found_set, count) over all k-subsets of Z_N."""
    T = list(combinations(range(k), h))
    cnt = 0
    first = None
    for S in combinations(range(N), k):
        if len({sum(S[i] for i in t) % N for t in T}) == comb(k, h):
            cnt += 1
            if first is None:
                first = S
    return first, cnt


def main():
    out = {}
    # k=5, h=3: N=10 must have none, N=11 must have some
    for N in (10, 11):
        f, c = exists(5, 3, N)
        out[f"k5_N{N}"] = {"found": f is not None, "count": c, "example": list(f) if f else None}
        print("k=5 h=3 N=%d ->" % N, out[f"k5_N{N}"])
    # k=6, h=3: N=19 none (pigeonhole: C(6,3)=20), N=20 some
    for N in (19, 20):
        f, c = exists(6, 3, N)
        out[f"k6_N{N}"] = {"found": f is not None, "count": c, "example": list(f) if f else None}
        print("k=6 h=3 N=%d ->" % N, out[f"k6_N{N}"])
    # k=4, h=3: N=3 none (only 3 elements), N=4 some
    for N in (3, 4):
        if N >= 4:
            f, c = exists(4, 3, N)
        else:
            f, c = None, 0
        out[f"k4_N{N}"] = {"found": f is not None, "count": c, "example": list(f) if f else None}
        print("k=4 h=3 N=%d ->" % N, out[f"k4_N{N}"])
    json.dump(out, open(f"{BASE}/verification/independent_small_search.json", "w"), indent=1)


if __name__ == "__main__":
    main()
