/-
Three sums in a progression-free set.

If `A` is a finite subset of an abelian group with no three-term arithmetic
progression, and `a, b, c` have distinct doubles, then at most `|A|` unordered
pairs of distinct elements of `A` have their sum in `{a, b, c}`.

Lean 4.24.0, no Mathlib. `IntModule G` is an abelian group with its
integer action. Finite sets are duplicate-free lists.
-/
open Lean.Grind

namespace ThreeSums

variable {G : Type} [IntModule G] [DecidableEq G]

/-- No `x, y, z` in `A` with `x ≠ y` and `x + y = z + z`. -/
def APFree (A : List G) : Prop :=
  ∀ x ∈ A, ∀ y ∈ A, ∀ z ∈ A, x + y = z + z → x = y

/-- `1` if `x` has a partner in `A`, different from `x`, with sum `s`. -/
def hit (s : G) (A : List G) (x : G) : Nat :=
  if s - x ∈ A ∧ s - x ≠ x then 1 else 0

/-- Number of ordered pairs of distinct elements of `A` with sum `s`. -/
def ordered (s : G) (A : List G) : Nat := (A.map (hit s A)).sum

/-! ### Counting -/

omit [IntModule G] [DecidableEq G] in
theorem sum_add (L : List G) (f g : G → Nat) :
    (L.map fun y => f y + g y).sum = (L.map f).sum + (L.map g).sum := by
  induction L with
  | nil => rfl
  | cons h t ih => simp only [List.map_cons, List.sum_cons, ih]; omega

theorem sum_partner (s x : G) (L : List G) (hL : L.Nodup) :
    (L.map fun y => if s - y = x then 1 else 0).sum = if s - x ∈ L then 1 else 0 := by
  induction L with
  | nil => simp
  | cons h t ih =>
    rw [List.nodup_cons] at hL
    simp only [List.map_cons, List.sum_cons, ih hL.2, List.mem_cons]
    by_cases e : s - h = x
    · have e' : s - x = h := by grind
      simp [e, e', hL.1]
    · have e' : s - x ≠ h := by grind
      simp [e, e']

theorem ordered_cons (s x : G) (L : List G) (hx : x ∉ L) (hL : L.Nodup) :
    ordered s (x :: L) = ordered s L + 2 * hit s L x := by
  have h1 : hit s (x :: L) x = hit s L x := by
    unfold hit; congr 1; simp only [List.mem_cons, eq_iff_iff]
    constructor
    · rintro ⟨h | h, n⟩
      · exact absurd h n
      · exact ⟨h, n⟩
    · rintro ⟨h, n⟩; exact ⟨Or.inr h, n⟩
  have h2 : L.map (hit s (x :: L)) =
      L.map fun y => hit s L y + if s - y = x then 1 else 0 := by
    apply List.map_congr_left
    intro y hy
    have hne : x ≠ y := fun e => hx (e ▸ hy)
    unfold hit
    by_cases e : s - y = x
    · simp [e, hx, hne]
    · simp [e]
  have h3 : hit s L x = if s - x ∈ L then 1 else 0 := by
    unfold hit
    by_cases e : s - x ∈ L
    · have : s - x ≠ x := fun e' => hx (e' ▸ e)
      simp [e, this]
    · simp [e]
  unfold ordered
  rw [List.map_cons, List.sum_cons, h1, h2, sum_add, sum_partner s x L hL, ← h3]
  unfold ordered at *
  omega

theorem ordered_perm (s : G) {A B : List G} (h : A.Perm B) :
    ordered s A = ordered s B := by
  have : hit s A = hit s B := by
    funext x; unfold hit; simp only [h.mem_iff]
  unfold ordered
  rw [this]
  exact (h.map _).sum_nat

/-! ### The obstruction -/

omit [DecidableEq G] in
/-- The key step for one orientation of the three colours. -/
theorem pinwheel {A : List G} (hA : APFree A) {a b c x : G}
    (hab : a + a ≠ b + b) (hbc : b + b ≠ c + c) (_hca : c + c ≠ a + a)
    (na : a - x ∈ A) (nb : b - x ∈ A) (nc : c - x ∈ A)
    (step : ∀ y ∈ A, ∀ s, (s = a ∨ s = b ∨ s = c) → s - y ∈ A →
      ∃ t, (t = a ∨ t = b ∨ t = c) ∧ t ≠ s ∧ t - y ∈ A)
    (ma : b - (a - x) ∈ A) (mc : a - (c - x) ∈ A) : False := by
  have la : c - (b - (a - x)) ∈ A := by
    obtain ⟨t, ht, hne, hm⟩ := step _ ma b (by simp) (by
      have : b - (b - (a - x)) = a - x := by grind
      rwa [this])
    rcases ht with rfl | rfl | rfl
    · have := hA _ hm _ nb _ na (by grind)
      exact absurd this (by grind)
    · exact absurd rfl hne
    · exact hm
  have lc : b - (a - (c - x)) ∈ A := by
    obtain ⟨t, ht, hne, hm⟩ := step _ mc a (by simp) (by
      have : a - (a - (c - x)) = c - x := by grind
      rwa [this])
    rcases ht with rfl | rfl | rfl
    · exact absurd rfl hne
    · exact hm
    · have := hA _ hm _ na _ nc (by grind)
      exact absurd this (by grind)
  have := hA _ la _ lc _ nc (by grind)
  exact absurd this (by grind)

omit [DecidableEq G] in
/-- If every element has two partners, no element has three. -/
theorem no_three {A : List G} (hA : APFree A) {a b c x : G}
    (hab : a + a ≠ b + b) (hbc : b + b ≠ c + c) (hca : c + c ≠ a + a)
    (hx : x ∈ A) (na : a - x ∈ A) (nb : b - x ∈ A) (nc : c - x ∈ A)
    (step : ∀ y ∈ A, ∀ s, (s = a ∨ s = b ∨ s = c) → s - y ∈ A →
      ∃ t, (t = a ∨ t = b ∨ t = c) ∧ t ≠ s ∧ t - y ∈ A) : False := by
  have back : ∀ s : G, s - (s - x) = x := by intro s; grind
  -- two colours cannot point at each other
  have swap : ∀ s t : G, s + s ≠ t + t → t - (s - x) ∈ A → s - (t - x) ∈ A → False := by
    intro s t hst h1 h2
    have := hA _ h1 _ h2 _ hx (by grind)
    exact absurd this (by grind)
  obtain ⟨ta, ha, ha', hma⟩ := step _ na a (by simp) (by rwa [back])
  obtain ⟨tb, hb, hb', hmb⟩ := step _ nb b (by simp) (by rwa [back])
  obtain ⟨tc, hc, hc', hmc⟩ := step _ nc c (by simp) (by rwa [back])
  have step' : ∀ y ∈ A, ∀ s, (s = a ∨ s = c ∨ s = b) → s - y ∈ A →
      ∃ t, (t = a ∨ t = c ∨ t = b) ∧ t ≠ s ∧ t - y ∈ A := by
    intro y hy s hs hm
    obtain ⟨t, ht, h⟩ := step y hy s (by grind) hm
    exact ⟨t, by grind, h⟩
  rcases ha with rfl | rfl | rfl
  · exact ha' rfl
  · -- a → b, so b → c, so c → a
    rcases hb with rfl | rfl | rfl
    · exact swap _ _ hab hma hmb
    · exact hb' rfl
    · rcases hc with rfl | rfl | rfl
      · exact pinwheel hA hab hbc hca na nb nc step hma hmc
      · exact swap _ _ hbc hmb hmc
      · exact hc' rfl
  · -- a → c, so c → b, so b → a
    rcases hc with rfl | rfl | rfl
    · exact swap _ _ hca hmc hma
    · rcases hb with rfl | rfl | rfl
      · exact pinwheel hA hca.symm hbc.symm hab.symm na nc nb step' hma hmb
      · exact hb' rfl
      · exact swap _ _ hbc hmb hmc
    · exact hc' rfl

/-! ### The theorem -/

omit [IntModule G] [DecidableEq G] in
theorem sum_le (L : List G) (f : G → Nat) (h : ∀ x ∈ L, f x ≤ 2) :
    (L.map f).sum ≤ 2 * L.length := by
  induction L with
  | nil => simp
  | cons y t ih =>
    have h1 := h y (by simp)
    have h2 := ih fun x hx => h x (by simp [hx])
    simp only [List.map_cons, List.sum_cons, List.length_cons]; omega

/-- Ordered form: the three sums have at most `2|A|` ordered pairs. -/
theorem ordered_le (a b c : G)
    (hab : a + a ≠ b + b) (hbc : b + b ≠ c + c) (hca : c + c ≠ a + a) :
    ∀ (n : Nat) (A : List G), A.length = n → A.Nodup → APFree A →
      ordered a A + ordered b A + ordered c A ≤ 2 * A.length := by
  intro n
  induction n with
  | zero =>
    intro A h _ _
    have : A = [] := List.eq_nil_of_length_eq_zero h
    subst this; simp [ordered]
  | succ n ih =>
    intro A hn hd hA
    by_cases hlow : ∃ x ∈ A, hit a A x + hit b A x + hit c A x ≤ 1
    · -- delete an element with at most one partner
      obtain ⟨x, hx, hdeg⟩ := hlow
      have hp := List.perm_cons_erase hx
      have hd' : (x :: A.erase x).Nodup := hp.nodup_iff.mp hd
      rw [List.nodup_cons] at hd'
      have hsub : ∀ y ∈ A.erase x, y ∈ A := fun y hy => List.mem_of_mem_erase hy
      have hlen : (A.erase x).length = n := by
        rw [List.length_erase_of_mem hx]; omega
      have hrec := ih (A.erase x) hlen hd'.2 fun u hu v hv w hw =>
        hA u (hsub u hu) v (hsub v hv) w (hsub w hw)
      have mono : ∀ s, hit s (A.erase x) x ≤ hit s A x := by
        intro s; unfold hit
        by_cases h : s - x ∈ A.erase x ∧ s - x ≠ x
        · simp [h, hsub _ h.1]
        · simp [h]
      have := mono a; have := mono b; have := mono c
      rw [ordered_perm a hp, ordered_perm b hp, ordered_perm c hp,
        ordered_cons a x _ hd'.1 hd'.2, ordered_cons b x _ hd'.1 hd'.2,
        ordered_cons c x _ hd'.1 hd'.2]
      omega
    · -- every element has two partners, so none has three
      have hall : ∀ y ∈ A, 2 ≤ hit a A y + hit b A y + hit c A y := by
        intro y hy
        have : ¬ (hit a A y + hit b A y + hit c A y ≤ 1) := fun h => hlow ⟨y, hy, h⟩
        omega
      have step : ∀ y ∈ A, ∀ s, (s = a ∨ s = b ∨ s = c) → s - y ∈ A →
          ∃ t, (t = a ∨ t = b ∨ t = c) ∧ t ≠ s ∧ t - y ∈ A := by
        intro y hy s hs _
        have h2 := hall y hy
        have nab : a ≠ b := fun e => hab (by rw [e])
        have nbc : b ≠ c := fun e => hbc (by rw [e])
        have nca : c ≠ a := fun e => hca (by rw [e])
        unfold hit at h2
        by_cases ea : a - y ∈ A <;> by_cases eb : b - y ∈ A <;>
          by_cases ec : c - y ∈ A <;> simp [ea, eb, ec] at h2 <;>
          grind
      have hle : ∀ x ∈ A, hit a A x + hit b A x + hit c A x ≤ 2 := by
        intro x hx
        apply Nat.le_of_not_lt
        intro h
        unfold hit at h
        by_cases ea : a - x ∈ A
        · by_cases eb : b - x ∈ A
          · by_cases ec : c - x ∈ A
            · exact no_three hA hab hbc hca hx ea eb ec step
            · simp only [ec, false_and, if_false] at h; split at h <;> split at h <;> omega
          · simp only [eb, false_and, if_false] at h; split at h <;> split at h <;> omega
        · simp only [ea, false_and, if_false] at h; split at h <;> split at h <;> omega
      have := sum_le A _ hle
      rw [sum_add A (fun x => hit a A x + hit b A x) (hit c A),
        sum_add A (hit a A) (hit b A)] at this
      exact this

/-- **Theorem.** Three sums with distinct doubles account for at most `|A|`
unordered pairs. Each unordered pair is counted twice in `ordered`. -/
theorem three_sums (A : List G) (hd : A.Nodup) (hA : APFree A) (a b c : G)
    (hab : a + a ≠ b + b) (hbc : b + b ≠ c + c) (hca : c + c ≠ a + a) :
    ordered a A + ordered b A + ordered c A ≤ 2 * A.length :=
  ordered_le a b c hab hbc hca _ A rfl hd hA

/-- The bound is attained by `{0, 1, 3}` with sums `1, 3, 4`. -/
example : ordered (1 : Int) [0, 1, 3] + ordered (3 : Int) [0, 1, 3]
    + ordered (4 : Int) [0, 1, 3] = 2 * 3 := by decide

example : APFree ([0, 1, 3] : List Int) := by unfold APFree; decide

end ThreeSums

#print axioms ThreeSums.three_sums
