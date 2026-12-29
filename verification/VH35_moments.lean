import Mathlib

open Finset

def trp : Finset (Fin 7 × Fin 7 × Fin 7) :=
  Finset.univ.filter (fun t => t.1.val < t.2.1.val ∧ t.2.1.val < t.2.2.val)

def T1 (f : Fin 7 → ZMod 7) : ZMod 7 :=
  Finset.sum trp (fun t => f t.1 + f t.2.1 + f t.2.2)

def T2 (f : Fin 7 → ZMod 7) : ZMod 7 :=
  Finset.sum trp (fun t => (f t.1 + f t.2.1 + f t.2.2) ^ 2)

theorem moment1 : ∀ f : Fin 7 → ZMod 7, T1 f = 15 * Finset.sum Finset.univ (fun i => f i) := by
  native_decide

theorem moment2 :
    ∀ f : Fin 7 → ZMod 7,
      T2 f = 10 * Finset.sum Finset.univ (fun i => (f i) ^ 2)
        + 5 * (Finset.sum Finset.univ (fun i => f i)) ^ 2 := by
  native_decide
