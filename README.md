# Small extremal values of S_h-sets in finite abelian groups

Paper: https://alchemist2014.github.io/papers/small-extremal-values-of-sh-sets/ (DOI: https://doi.org/10.5281/zenodo.25736164)

An S_h-set of size k in an abelian group is a k-element subset whose sums of h distinct elements are all different.
v_h(k) is the least order of a finite abelian group that contains one (Goswami and Mistri, arXiv:2609.12480).

## Results
| value | attained by | affine orbits of minimising sets |
|---|---|---|
| v_3(6) = 20 | Z_20 | 1 (40 sets) |
| v_3(7) = v_4(7) = 39 | Z_39 | 1 (468 sets) |
| v_4(8) = 76 | Z_76 | 1 (2736 sets) |
| v_4(9) = 140 | Z_2 x Z_2 x Z_5 x Z_7 only | 1 (5040 sets) |
| least cyclic order for h = 4, k = 9: 147 | Z_147 | 2 (12348 sets each) |

A set is an S_h-set exactly when it is an S_(k-h)-set, so v_h(k) = v_(k-h)(k). Cases with h or k-h at most 2 are classical
(Haanpaa, Huima and Ostergard 2004; Haanpaa and Ostergard 2007) and are cited, not claimed.

## Contents
- `paper/` the note (LaTeX source and PDF)
- `experiments/middle_rank_modular/` first search programs and the lists of solutions containing 0 (order 39: all solutions)
- `verification/second_check/` second search program and its raw output for every group of orders 126-139 and every cyclic order 126-146
- `verification/third_check/` complete counts at the minimising orders by a third program
- `verification/*.py` checks of witnesses, affine orbits, the list of groups and the numerical steps of the hand proofs
- `verification/*.lean` Lean 4 checks of four finite steps in the hand proofs for orders 35 and 36 (they need Mathlib). The
  theorems themselves are not formalised.
- `VERIFICATION.md` what each check covers, and what it does not

## Reproduce
Needs gcc with OpenMP and Python 3. Everything below except the size-9 searches takes seconds.

    cd verification
    for f in verify_witnesses verify_orbits stabilisers independent_small_search group_classification_audit human_proof_checks; do python3 $f.py; done
    cd second_check && gcc -O3 -march=native -o ssearch2 ssearch2.c
    for n in 35 36 37 38; do ./ssearch2 7 3 $n count; done        # size 7
    for n in 70 71 72 73 74 75; do ./ssearch2 8 4 $n count; done  # size 8
    ./run_k9b.sh                                                  # size 9: a few core-hours; 16 parallel jobs
    cd ../third_check && gcc -O3 -march=native -fopenmp -o full_count full_count.c
    ./full_count 7 5 2 2     # 5040 sets, about half a core-hour
    ./full_count 3 49        # 24696 sets, about 12 core-minutes

To extend: v_4(10) is open here (counting bound 210), as is which pairs (h,k) have different cyclic and unrestricted minima.

## Status and AI use
Not peer reviewed. Searches of arXiv, OEIS, Zenodo, GitHub, OpenAlex and Crossref on 2026-12-28 found no earlier statement of the new
values; that does not prove there is none, and the full text of the 2004 paper could not be opened.
The first two search programs, the Python checks, the hand proofs and the first draft were written with DeepSeek V4.1 Flash (Hermes Agent). The third program was
written with Claude (Anthropic), which also reviewed and corrected the draft.

Code: Apache-2.0. Paper: CC BY 4.0. Cite with `CITATION.cff`.
