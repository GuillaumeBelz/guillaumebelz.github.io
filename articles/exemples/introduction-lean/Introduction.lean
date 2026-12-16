def double (n : Nat) : Nat := n + n

#eval double 5

theorem double_zero : double 0 = 0 := by
  rfl

theorem addition_commutative (a b : Nat) : a + b = b + a := by
  exact Nat.add_comm a b

theorem inverser_et (p q : Prop) : p ∧ q → q ∧ p := by
  intro h
  exact And.intro h.right h.left

theorem double_succ (n : Nat) : double (n + 1) = double n + 2 := by
  simp [double, Nat.add_assoc, Nat.add_comm, Nat.add_left_comm]

#print axioms double_zero
#print axioms addition_commutative
#print axioms inverser_et
#print axioms double_succ
