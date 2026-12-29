import Mathlib

open List

def triples3 : List (Fin 7 × Fin 7 × Fin 7) :=
  (List.finRange 7).flatMap fun a =>
    (List.finRange 7).flatMap fun b =>
      (List.finRange 7).filterMap fun c =>
        if a.val < b.val ∧ b.val < c.val then some (a, b, c) else none

def countClass (f : Fin 7 → Fin 4) (r : Fin 4) : Nat :=
  (triples3.filter fun t => ((f t.1).val + (f t.2.1).val + (f t.2.2).val) % 4 = r.val).length

def maxCount (f : Fin 7 → Fin 4) : Nat :=
  (List.finRange 4).foldl (fun m r => max m (countClass f r)) 0

theorem n36_maxClass : ∀ f : Fin 7 → Fin 4, 10 ≤ maxCount f := by
  native_decide
