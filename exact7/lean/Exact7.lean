/-
Logic for an exact proof of a(7) = 74. Core Lean only, on top of ../../lean/NoThreeInCube.lean.
1. a(7) = 74 is the same as "no legal set of exactly 75 points".
2. Cover bound: if classes C cover S and S has at most k points in each, then |S| <= sum of the k's.
3. Certificate: a legal P whose free cells split into m classes of pairwise incompatible cells
   lies in no legal set with more than |P| + m points.
4. Reduction: a family of certificates that every legal 75 must meet proves a(7) = 74.
-/
import NoThreeInCube
namespace Exact7
open NoThreeInCube

/-- `S` lists distinct grid points, no three collinear. -/
structure Legal (n : Int) (S : List Point) : Prop where
  nodup : S.Nodup
  grid : ∀ p ∈ S, InGrid n p
  nt : NoThreeCollinear S

theorem Legal.sublist {n S T} (h : Legal n S) (t : T.Sublist S) : Legal n T :=
  ⟨h.nodup.sublist t, fun p hp => h.grid p (t.subset hp),
   fun a ha b hb c hc => h.nt a (t.subset ha) b (t.subset hb) c (t.subset hc)⟩

/-- Every legal set has at most `m` points iff none has exactly `m + 1`. -/
theorem bound_iff (n : Int) (m : Nat) :
    (∀ S, Legal n S → S.length ≤ m) ↔ ¬ ∃ S, Legal n S ∧ S.length = m + 1 := by
  constructor
  · rintro h ⟨S, hS, e⟩
    have := h S hS; omega
  · intro h S hS
    apply Decidable.byContradiction
    intro hlt
    exact h ⟨S.take (m + 1), hS.sublist (List.take_sublist _ _), by simp; omega⟩

/-- Cover bound. Each class comes with a capacity that `S` respects. -/
theorem cover_bound (Cs : List (List Point × Nat)) (S : List Point)
    (cap : ∀ C ∈ Cs, (S.filter (fun p => decide (p ∈ C.1))).length ≤ C.2)
    (cov : ∀ p ∈ S, ∃ C ∈ Cs, p ∈ C.1) : S.length ≤ (Cs.map (·.2)).sum := by
  induction Cs generalizing S with
  | nil =>
    cases S with
    | nil => simp
    | cons a l => obtain ⟨C, hC, _⟩ := cov a (by simp); simp at hC
  | cons C Cs ih =>
    have split : S.length = (S.filter (fun p => decide (p ∈ C.1))).length
        + (S.filter (fun p => !decide (p ∈ C.1))).length := by
      clear cap cov ih
      induction S with
      | nil => rfl
      | cons a l il => by_cases h : a ∈ C.1 <;> simp [h] at il ⊢ <;> omega
    have rest := ih (S.filter (fun p => !decide (p ∈ C.1)))
      (fun D hD => Nat.le_trans
        ((List.Sublist.filter _ List.filter_sublist).length_le) (cap D (by simp [hD])))
      (fun p hp => by
        simp only [List.mem_filter, Bool.not_eq_true', decide_eq_false_iff_not] at hp
        obtain ⟨D, hD, hpD⟩ := cov p hp.1
        rcases List.mem_cons.mp hD with e | e
        · subst e; exact absurd hpD hp.2
        · exact ⟨D, e, hpD⟩)
    have := cap C (by simp)
    simp only [List.map_cons, List.sum_cons]
    omega

/-- A duplicate-free list without two distinct members has length at most one. -/
theorem length_le_one {l : List Point} (nd : l.Nodup) (h : ∀ a ∈ l, ∀ b ∈ l, a = b) :
    l.length ≤ 1 := by
  match l, nd, h with
  | [], _, _ => simp
  | [_], _, _ => simp
  | a :: b :: _, nd, h =>
    have := h a (by simp) b (by simp)
    simp [this] at nd

/-- Some two points of `P` are collinear with `x`. -/
def Blocked (P : List Point) (x : Point) : Prop :=
  ∃ p ∈ P, ∃ q ∈ P, p ≠ q ∧ p ≠ x ∧ q ≠ x ∧ Collinear p q x

/-- `x` and `y` cannot both be added to `P`. -/
def Clash (P : List Point) (x y : Point) : Prop :=
  ∃ p ∈ P, p ≠ x ∧ p ≠ y ∧ Collinear p x y

/-- `Cs` colours the free cells of `P`. -/
structure Certificate (n : Int) (P : List Point) (Cs : List (List Point)) : Prop where
  cover : ∀ x, InGrid n x → x ∈ P ∨ Blocked P x ∨ ∃ C ∈ Cs, x ∈ C
  clash : ∀ C ∈ Cs, ∀ x ∈ C, ∀ y ∈ C, x ≠ y → Clash P x y

/-- The colouring bound. -/
theorem Certificate.bound {n P Cs} (c : Certificate n P Cs) {S : List Point}
    (hS : Legal n S) (sub : ∀ p ∈ P, p ∈ S) : S.length ≤ P.length + Cs.length := by
  have key := cover_bound (P.map (fun p => ([p], 1)) ++ Cs.map (fun C => (C, 1))) S ?_ ?_
  · have one : ∀ {α : Type} (l : List α), (l.map (fun _ => 1)).sum = l.length := by
      intro α l; induction l with
      | nil => rfl
      | cons a l ih => simp only [List.map_cons, List.sum_cons, ih, List.length_cons]; omega
    simpa [List.map_append, List.map_map, Function.comp_def, one] using key
  · intro D hD
    rcases List.mem_append.mp hD with h | h
    · obtain ⟨p, _, rfl⟩ := List.mem_map.mp h
      refine length_le_one (hS.nodup.sublist List.filter_sublist) ?_
      intro a ha b hb
      simp at ha hb
      rw [ha.2, hb.2]
    · obtain ⟨C, hC, rfl⟩ := List.mem_map.mp h
      refine length_le_one (hS.nodup.sublist List.filter_sublist) ?_
      intro a ha b hb
      simp only [List.mem_filter, decide_eq_true_eq] at ha hb
      apply Decidable.byContradiction
      intro ne
      obtain ⟨p, hp, pa, pb, col⟩ := c.clash C hC a ha.2 b hb.2 ne
      exact hS.nt p (sub p hp) a ha.1 b hb.1 pa ne pb col
  · intro x hx
    rcases c.cover x (hS.grid x hx) with h | ⟨p, hp, q, hq, pq, px, qx, col⟩ | ⟨C, hC, h⟩
    · exact ⟨([x], 1), by simp [h], by simp⟩
    · exact absurd col (hS.nt p (sub p hp) q (sub q hq) x hx pq qx px)
    · exact ⟨(C, 1), by simp only [List.mem_append, List.mem_map]; exact .inr ⟨C, hC, rfl⟩, h⟩

/-- The shape of a complete proof: certificates with |P| + colours <= 74 that every legal 75 meets. -/
theorem le_74_of_unavoidable (F : List Point → Prop)
    (cert : ∀ P, F P → ∃ Cs, Certificate 7 P Cs ∧ P.length + Cs.length ≤ 74)
    (meet : ∀ S, Legal 7 S → S.length = 75 → ∃ P, F P ∧ ∀ p ∈ P, p ∈ S) :
    ∀ S, Legal 7 S → S.length ≤ 74 := by
  rw [bound_iff]
  rintro ⟨S, hS, e⟩
  obtain ⟨P, hP, sub⟩ := meet S hS e
  obtain ⟨Cs, c, small⟩ := cert P hP
  have := c.bound hS sub
  omega

#print axioms bound_iff
#print axioms Certificate.bound
#print axioms le_74_of_unavoidable
end Exact7
