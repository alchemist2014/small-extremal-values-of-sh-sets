#!/usr/bin/env python3
"""Independent affine-orbit computation (BFS with generators) for the S_h solution sets."""
import json
from collections import Counter, deque
from itertools import combinations
from math import prod

import os
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BASE = ROOT


def coords(i, mods):
    out = []
    for m in mods:
        out.append(i % m)
        i //= m
    return tuple(out)


def add(a, b, mods):
    return tuple((x + y) % m for x, y, m in zip(a, b, mods))


def apply_map(s, f):
    return tuple(sorted(f(x) for x in s))


def orbit_sizes(sets, gens, mods):
    """sets: set of frozenset/tuple-of-tuples; gens: list of functions on elements."""
    seen = set()
    sizes = []
    for s in sets:
        if s in seen:
            continue
        q = deque([s])
        seen.add(s)
        cnt = 0
        while q:
            cur = q.popleft()
            cnt += 1
            for g in gens:
                nxt = apply_map(cur, g)
                if nxt not in seen:
                    seen.add(nxt)
                    q.append(nxt)
        sizes.append(cnt)
    return Counter(sizes)


def cyclic_gens(mods):
    N = mods[0]
    import math
    units = [u for u in range(1, N) if math.gcd(u, N) == 1]
    gens = [lambda x: ((x[0] + 1) % N,)]
    for u in units:
        gens.append((lambda u: (lambda x: ((u * x[0]) % N,)))(u))
    return gens, len(units)


def main():
    out = {}
    # cyclic cases
    for label, path, N, k in [("Z_39", "experiments/middle_rank_modular/sets_39.txt", 39, 7),
                              ("Z_76", "experiments/middle_rank_modular/sol76.txt", 76, 8),
                              ("Z_147", "experiments/middle_rank_modular/sols147.txt", 147, 9)]:
        rows = [tuple(map(int, l.split())) for l in open(f"{BASE}/{path}") if l.strip()]
        sets = set()
        for r in rows:
            for t in range(N):
                sets.add(tuple(sorted((((x + t) % N,)) for x in r)))
        gens, root = cyclic_gens((N,))
        sizes = orbit_sizes(sets, gens, (N,))
        out[label] = {"sets": len(sets), "orbits": dict(Counter(sizes.values()) if False else {str(k2): v for k2, v in Counter(sizes).items()}),
                      "n_orbits": sum(sizes.values()), "mult_unit": root}
        print(label, "sets", len(sets), "orbit sizes", dict(sizes), "n orbits", sum(sizes.values()))
    # Z7 x Z5 x Z2 x Z2
    mods = (7, 5, 2, 2)
    rows = [tuple(map(int, l.split())) for l in open(f"{BASE}/experiments/middle_rank_modular/sols140.txt") if l.strip()]
    sets = set()
    for r in rows:
        cs = [coords(i, mods) for i in r]
        for t in range(prod(mods)):
            tc = coords(t, mods)
            sets.add(tuple(sorted(add(x, tc, mods) for x in cs)))
    gens = []
    for j in range(4):
        def mk(j):
            def f(x):
                y = list(x); y[j] = (y[j] + 1) % mods[j]; return tuple(y)
            return f
        gens.append(mk(j))
    gens.append(lambda x: ((3 * x[0]) % 7, x[1], x[2], x[3]))
    gens.append(lambda x: (x[0], (2 * x[1]) % 5, x[2], x[3]))
    # GL(2,2) generators on the last two coordinates
    gens.append(lambda x: (x[0], x[1], x[3], x[2]))
    gens.append(lambda x: (x[0], x[1], (x[2] + x[3]) % 2, x[3]))
    sizes = orbit_sizes(sets, gens, mods)
    print("Z7xZ5xZ2xZ2 sets", len(sets), "orbit sizes", dict(sizes), "n orbits", sum(sizes.values()))
    out["Z7xZ5xZ2xZ2"] = {"sets": len(sets), "orbit_sizes": {str(k): v for k, v in sizes.items()}, "n_orbits": sum(sizes.values())}
    json.dump(out, open(f"{BASE}/verification/verify_orbits_output.json", "w"), indent=1)


if __name__ == "__main__":
    main()
