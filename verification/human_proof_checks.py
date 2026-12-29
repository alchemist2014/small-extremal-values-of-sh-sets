#!/usr/bin/env python3
"""Finite checks used in reports/HUMAN_PROOFS_VH.md (N=35, 36, 38 for k=7, h=3)."""
import json
from itertools import combinations, combinations_with_replacement, product
from collections import Counter

import os
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BASE = ROOT + "/verification/human_proof_checks.json"


def n35():
    triples = list(combinations(range(7), 3))
    by_r = {r: [] for r in range(7)}
    for t in triples:
        by_r[sum(t) % 7].append(t)
    cnt = 0
    for f in product(range(5), repeat=7):
        if all(len({(f[i] + f[j] + f[k]) % 5 for i, j, k in by_r[r]}) == 5 for r in range(7)):
            cnt += 1
    return {"functions_5pow7": 5 ** 7, "satisfying": cnt}


def n36():
    dists = set()
    for ms in combinations_with_replacement(range(4), 7):
        c = Counter(sum(t) % 4 for t in combinations(ms, 3))
        dists.add(tuple(sorted(c.values())))
    return {"distributions_mod4": sorted(map(list, dists)), "any_all_le_9": any(max(d) <= 9 for d in dists)}


def n38():
    cand = []
    for ms in combinations_with_replacement(range(19), 7):
        c = Counter(sum(t) % 19 for t in combinations(ms, 3))
        v = sorted(c.values(), reverse=True)
        v += [0] * (19 - len(v))
        if v in ([2] * 16 + [1] * 3, [2] * 17 + [1] + [0]):
            cand.append(ms)
    sols = 0
    for ms in cand:
        for bits in product(range(2), repeat=7):
            A = [r if r % 2 == b else r + 19 for r, b in zip(ms, bits)]
            if len({sum(t) % 38 for t in combinations(A, 3)}) == 35:
                sols += 1
                break
    return {"mod19_candidates": len(cand), "lifted_solutions": sols}




def n37():
    MOD = 37
    fact = [1] * 8
    for i in range(1, 8):
        fact[i] = fact[i - 1] * i % MOD

    def inv(a):
        return pow(a, MOD - 2, MOD)

    def egf_e3(S, K=7):
        def pm(m):
            arr = [0] * (K + 1)
            arr[0] = 7
            for j in range(1, K + 1):
                arr[j] = pow(m, j, MOD) * S[j] % MOD
            return arr

        def mul(a, b):
            r = [0] * (K + 1)
            for i in range(K + 1):
                for j in range(K + 1 - i):
                    r[i + j] = (r[i + j] + a[i] * b[j] * inv(fact[i] * fact[j] % MOD) * fact[i + j]) % MOD
            return r
        p1, p2, p3 = pm(1), pm(2), pm(3)
        a = mul(mul(p1, p1), p1)
        b = mul(p1, p2)
        return [(a[i] - 3 * b[i] + 2 * p3[i]) * inv(6) % MOD for i in range(K + 1)]

    sols = 0
    for p, q in combinations(range(MOD), 2):
        M = [0] * 8
        for k in range(1, 8):
            M[k] = (-(pow(p, k, MOD) + pow(q, k, MOD))) % MOD
        S = [0] * 8
        for k in range(1, 8):
            ck = (147 - 21 * (pow(2, k, MOD) + 1) + 2 * pow(3, k, MOD)) * inv(6) % MOD
            e = egf_e3(S)
            S[k] = (M[k] - e[k]) * inv(ck) % MOD
        e = [0] * 8
        e[0] = 1
        for k in range(1, 8):
            t = sum((1 if i % 2 else -1) * e[k - i] * S[i] for i in range(1, k + 1)) % MOD
            e[k] = t * inv(k) % MOD
        rs = []
        for x in range(MOD):
            v = sum((e[j] if j % 2 == 0 else -e[j]) * pow(x, 7 - j, MOD) for j in range(8)) % MOD
            if v == 0:
                rs.append(x)
        if len(rs) >= 7 and len({sum(t) % MOD for t in combinations(rs[:7], 3)}) == 35:
            sols += 1
    return {"pairs": 666, "solutions": sols}


if __name__ == "__main__":
    out = {"n35": n35(), "n36": n36(), "n37": n37(), "n38": n38()}
    print(out)
    json.dump(out, open(BASE, "w"), indent=1)
