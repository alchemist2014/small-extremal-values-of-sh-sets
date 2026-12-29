#!/usr/bin/env python3
"""Audit of the finite abelian group enumeration via the classification theorem.

For every order in the ranges used by the sweeps, list all abelian groups
(from the partitions of the prime exponents) and check the sweep's group list
against it. Independent of the C++ programs.
"""
import json
from math import gcd, prod

import os
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BASE = ROOT


def factor(n):
    f, d = {}, 2
    while d * d <= n:
        while n % d == 0:
            f[d] = f.get(d, 0) + 1
            n //= d
        d += 1
    if n > 1:
        f[n] = f.get(n, 0) + 1
    return f


def partitions(n, maxp=None):
    if n == 0:
        yield []
        return
    maxp = maxp or n
    for first in range(min(n, maxp), 0, -1):
        for rest in partitions(n - first, first):
            yield [first] + rest


def abelian_types(n):
    """All abelian groups of order n as tuples of cyclic factor orders (elementary divisors)."""
    f = factor(n)
    out = [[]]
    for p, e in f.items():
        parts = list(partitions(e))
        out = [o + [p ** k for k in pt] for o in out for pt in parts]
    # canonical form: sort descending; merge coprime factors into invariant factors
    res = set()
    for t in out:
        # merge coprime factors greedily to invariant-factor form
        facs = list(t)
        changed = True
        while changed:
            changed = False
            for i in range(len(facs)):
                for j in range(i + 1, len(facs)):
                    if gcd(facs[i], facs[j]) == 1:
                        facs[i] *= facs[j]
                        del facs[j]
                        changed = True
                        break
                if changed:
                    break
        res.add(tuple(sorted(facs, reverse=True)))
    return sorted(res)


def elementary(mods):
    """Canonical elementary-divisor multiset of a tuple of cyclic factor orders."""
    out = []
    for m in mods:
        for p, e in factor(m).items():
            out.append(p ** e)
    return tuple(sorted(out))


def main():
    report = {}
    # all orders where a sweep was run
    ranges = {"v3(7)": range(35, 40), "v4(8)": range(70, 77), "v4(9)": range(126, 148)}
    for name, rng in ranges.items():
        rows = {}
        for n in rng:
            ts = abelian_types(n)
            noncyc = [t for t in ts if len(t) > 1]
            rows[n] = {"count": len(ts), "noncyclic": [list(t) for t in noncyc],
                       "cyclic": [list(t) for t in ts if len(t) == 1]}
        report[name] = rows
    # check the groups.txt list used in the 126-146 sweep
    glist = [tuple(sorted(map(int, l.split()), reverse=True)) for l in
             open(f"{BASE}/experiments/middle_rank_modular/groups.txt") if l.strip()]
    expected = []
    for n in range(126, 147):
        for t in abelian_types(n):
            if len(t) > 1:
                expected.append(tuple(t))
    got = sorted(elementary(g) for g in glist)
    exp = sorted(elementary(e) for e in expected)
    print("groups.txt entries:", len(got), "expected non-cyclic types 126-146:", len(exp))
    print("match:", got == exp)
    if got != exp:
        print("only in list:", set(got) - set(exp))
        print("missing:", set(exp) - set(got))
    json.dump({"ranges": report, "groups_txt_matches_classification": got == exp,
               "n_groups_txt": len(got), "n_expected": len(exp)},
              open(f"{BASE}/verification/group_classification_audit.json", "w"), indent=1)


if __name__ == "__main__":
    main()
