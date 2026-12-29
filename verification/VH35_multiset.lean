import Mathlib

open Finset

/-- Step 3 of the N=35 proof: a 7-element multiset over Z/7 with e1 = e2 = e3 = 0 is either constant or a
complete residue system. Stated via power sums S1 = S2 = S3 = 0 (equivalent mod 7 by Newton). -/
theorem multiset_classification :
    ∀ f : Fin 7 → ZMod 7,
      (∑ i, f i = 0) → (∑ i, (f i) ^ 2 = 0) → (∑ i, (f i) ^ 3 = 0) →
      (∃ c, ∀ i, f i = c) ∨ Function.Bijective f := by
  native_decide
