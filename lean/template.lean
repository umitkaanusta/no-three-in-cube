/-
A set of 117 points in the 9 x 9 x 9 grid with no three collinear: a(9) >= 117 for OEIS A399138.
Core Lean only (no Mathlib). The finite check runs in the Lean kernel (`decide +kernel`), not
through compiled code (`native_decide`).
-/
namespace NoThreeInCube

abbrev Point := Int × Int × Int

/-- `a`, `b`, `c` lie on a common line: the cross product of `b - a` and `c - a` is zero. -/
def Collinear (a b c : Point) : Prop :=
  (b.1 - a.1) * (c.2.1 - a.2.1) = (b.2.1 - a.2.1) * (c.1 - a.1) ∧
  (b.2.1 - a.2.1) * (c.2.2 - a.2.2) = (b.2.2 - a.2.2) * (c.2.1 - a.2.1) ∧
  (b.2.2 - a.2.2) * (c.1 - a.1) = (b.1 - a.1) * (c.2.2 - a.2.2)

instance (a b c : Point) : Decidable (Collinear a b c) := by
  unfold Collinear; infer_instance

/-- `p` is a point of the `n x n x n` grid with coordinates `0, ..., n-1`. -/
def InGrid (n : Int) (p : Point) : Prop :=
  (0 ≤ p.1 ∧ p.1 < n) ∧ (0 ≤ p.2.1 ∧ p.2.1 < n) ∧ (0 ≤ p.2.2 ∧ p.2.2 < n)

instance (n : Int) (p : Point) : Decidable (InGrid n p) := by
  unfold InGrid; infer_instance

/-- No three distinct members of `S` are collinear. -/
def NoThreeCollinear (S : List Point) : Prop :=
  ∀ a ∈ S, ∀ b ∈ S, ∀ c ∈ S, a ≠ b → b ≠ c → a ≠ c → ¬ Collinear a b c

theorem swap12 {a b c : Point} (h : Collinear a b c) : Collinear b a c := by
  unfold Collinear at *; grind
theorem swap23 {a b c : Point} (h : Collinear a b c) : Collinear a c b := by
  unfold Collinear at *; grind

/-- Every triple in list order is non-collinear. -/
def Ordered : List Point → Prop
  | [] => True
  | a :: l => l.Pairwise (fun b c => ¬ Collinear a b c) ∧ Ordered l

/-- The same test with natural-number coordinates and all minus signs moved across, which the
kernel evaluates with fast arithmetic. `true` means some cross-product component is nonzero. -/
def off (a1 a2 a3 b1 b2 b3 c1 c2 c3 : Nat) : Bool :=
  !(Nat.beq (b1*c2 + b2*a1 + a2*c1) (b2*c1 + b1*a2 + a1*c2)) ||
  !(Nat.beq (b2*c3 + b3*a2 + a3*c2) (b3*c2 + b2*a3 + a2*c3)) ||
  !(Nat.beq (b3*c1 + b1*a3 + a1*c3) (b1*c3 + b3*a1 + a3*c1))

abbrev NPoint := Nat × Nat × Nat
def toInt (p : NPoint) : Point := (p.1, p.2.1, p.2.2)

theorem off_sound (a b c : NPoint)
    (h : off a.1 a.2.1 a.2.2 b.1 b.2.1 b.2.2 c.1 c.2.1 c.2.2 = true) :
    ¬ Collinear (toInt a) (toInt b) (toInt c) := by
  obtain ⟨a1, a2, a3⟩ := a
  obtain ⟨b1, b2, b3⟩ := b
  obtain ⟨c1, c2, c3⟩ := c
  intro hc
  simp only [Collinear, toInt] at hc
  obtain ⟨h1, h2, h3⟩ := hc
  have e1 : b1*c2 + b2*a1 + a2*c1 = b2*c1 + b1*a2 + a1*c2 := by
    apply Int.ofNat.inj; simp only [Int.ofNat_eq_natCast, Int.natCast_add, Int.natCast_mul]; grind
  have e2 : b2*c3 + b3*a2 + a3*c2 = b3*c2 + b2*a3 + a2*c3 := by
    apply Int.ofNat.inj; simp only [Int.ofNat_eq_natCast, Int.natCast_add, Int.natCast_mul]; grind
  have e3 : b3*c1 + b1*a3 + a1*c3 = b1*c3 + b3*a1 + a3*c1 := by
    apply Int.ofNat.inj; simp only [Int.ofNat_eq_natCast, Int.natCast_add, Int.natCast_mul]; grind
  simp [off, e1, e2, e3] at h

/-- Boolean checkers, evaluated by the kernel. -/
def row (a1 a2 a3 b1 b2 b3 : Nat) : List NPoint → Bool
  | [] => true
  | (c1, c2, c3) :: l => off a1 a2 a3 b1 b2 b3 c1 c2 c3 && row a1 a2 a3 b1 b2 b3 l
def pairs (a1 a2 a3 : Nat) : List NPoint → Bool
  | [] => true
  | (b1, b2, b3) :: l => row a1 a2 a3 b1 b2 b3 l && pairs a1 a2 a3 l
def check : List NPoint → Bool
  | [] => true
  | (a1, a2, a3) :: l => pairs a1 a2 a3 l && check l

theorem row_sound (a b : NPoint) (l : List NPoint)
    (h : row a.1 a.2.1 a.2.2 b.1 b.2.1 b.2.2 l = true) :
    ∀ c ∈ l.map toInt, ¬ Collinear (toInt a) (toInt b) c := by
  induction l with
  | nil => intro c hc; cases hc
  | cons p l ih =>
    simp only [row, Bool.and_eq_true] at h
    intro c hc
    rcases List.mem_cons.1 hc with rfl | hc
    · exact off_sound a b p h.1
    · exact ih h.2 c hc

theorem pairs_sound (a : NPoint) (l : List NPoint) (h : pairs a.1 a.2.1 a.2.2 l = true) :
    (l.map toInt).Pairwise (fun b c => ¬ Collinear (toInt a) b c) := by
  induction l with
  | nil => exact .nil
  | cons b l ih =>
    simp only [pairs, Bool.and_eq_true] at h
    exact .cons (row_sound a b l h.1) (ih h.2)

theorem check_sound (l : List NPoint) (h : check l = true) : Ordered (l.map toInt) := by
  induction l with
  | nil => trivial
  | cons a l ih =>
    simp only [check, Bool.and_eq_true] at h
    exact ⟨pairs_sound a l h.1, ih h.2⟩

theorem pairwise_mem {R : Point → Point → Prop} {l : List Point} (h : l.Pairwise R)
    {b c : Point} (hb : b ∈ l) (hc : c ∈ l) (hne : b ≠ c) : R b c ∨ R c b := by
  induction h with
  | nil => cases hb
  | cons h1 _ ih => grind

theorem ordered_sound (l : List Point) (h : Ordered l) : NoThreeCollinear l := by
  induction l with
  | nil => intro a ha; cases ha
  | cons p l ih =>
    obtain ⟨h1, h2⟩ := h
    have key : ∀ b ∈ l, ∀ c ∈ l, b ≠ c → ¬ Collinear p b c := by
      intro b hb c hc hne hcol
      rcases pairwise_mem h1 hb hc hne with h | h
      · exact h hcol
      · exact h (swap23 hcol)
    intro a ha b hb c hc hab hbc hac hcol
    rcases List.mem_cons.1 ha with rfl | ha' <;> rcases List.mem_cons.1 hb with rfl | hb' <;>
      rcases List.mem_cons.1 hc with rfl | hc'
    all_goals first
      | exact absurd rfl hab
      | exact absurd rfl hbc
      | exact absurd rfl hac
      | exact key _ hb' _ hc' hbc hcol
      | exact key _ ha' _ hc' hac (swap12 hcol)
      | exact key _ ha' _ hb' hab (swap12 (swap23 hcol))
      | exact ih h2 a ha' b hb' c hc' hab hbc hac hcol

/-- The configuration. -/
def witness : List NPoint :=
  [POINTS]

set_option maxRecDepth 100000 in
theorem witness_check : check witness = true := by decide +kernel

/-- **a(9) ≥ 117**: 117 distinct points of the 9 x 9 x 9 grid, no three collinear. -/
theorem a9_ge_117 : ∃ S : List Point,
    S.length = 117 ∧ S.Nodup ∧ (∀ p ∈ S, InGrid 9 p) ∧ NoThreeCollinear S :=
  ⟨witness.map toInt, by decide +kernel, by decide +kernel, by decide +kernel,
    ordered_sound _ (check_sound _ witness_check)⟩

end NoThreeInCube

#print axioms NoThreeInCube.a9_ge_117
