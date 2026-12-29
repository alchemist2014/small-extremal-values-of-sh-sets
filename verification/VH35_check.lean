import Mathlib

open List

def triples : List (Fin 7 × Fin 7 × Fin 7) :=
  (List.finRange 7).flatMap fun a =>
    (List.finRange 7).flatMap fun b =>
      (List.finRange 7).filterMap fun c =>
        if a.val < b.val ∧ b.val < c.val then some (a, b, c) else none

def sumsFor (f : Fin 7 → Fin 5) (r : Fin 7) : List (Fin 5) :=
  triples.filterMap fun t =>
    if (t.1.val + t.2.1.val + t.2.2.val) % 7 = r.val then
      some (f t.1 + f t.2.1 + f t.2.2)
    else none

def ok (f : Fin 7 → Fin 5) : Bool :=
  (List.finRange 7).all fun r => (sumsFor f r).dedup.length == 5

theorem no_ok : ∀ f : Fin 7 → Fin 5, ok f = false := by
  native_decide

#print axioms no_ok
