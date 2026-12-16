import Mathlib.Analysis.InnerProductSpace.Basic

open scoped InnerProductSpace

variable {V : Type*} [NormedAddCommGroup V] [InnerProductSpace ℝ V]

theorem pythagore (u v : V) (h : ⟪u, v⟫_ℝ = 0) :
    ‖u - v‖ ^ 2 = ‖u‖ ^ 2 + ‖v‖ ^ 2 := by
  rw [norm_sub_sq_real, h]
  simp

#print axioms pythagore
