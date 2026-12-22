/- Fast certificate tests on natural-number points, and proofs that they are sound. -/
import Exact7
namespace Exact7
open NoThreeInCube

def on (a b c : NPoint) : Bool := !(off a.1 a.2.1 a.2.2 b.1 b.2.1 b.2.2 c.1 c.2.1 c.2.2)
def eqb (a b : NPoint) : Bool := Nat.beq a.1 b.1 && Nat.beq a.2.1 b.2.1 && Nat.beq a.2.2 b.2.2

theorem on_sound {a b c : NPoint} (h : on a b c = true) : Collinear (toInt a) (toInt b) (toInt c) := by
  obtain ⟨a1, a2, a3⟩ := a
  obtain ⟨b1, b2, b3⟩ := b
  obtain ⟨c1, c2, c3⟩ := c
  simp only [on, off, Bool.not_or, Bool.not_not, Bool.and_eq_true, Nat.beq_eq] at h
  obtain ⟨⟨h1, h2⟩, h3⟩ := h
  have e1 := congrArg Int.ofNat h1
  have e2 := congrArg Int.ofNat h2
  have e3 := congrArg Int.ofNat h3
  simp only [Int.ofNat_eq_natCast, Int.natCast_add, Int.natCast_mul] at e1 e2 e3
  simp only [Collinear, toInt]
  refine ⟨?_, ?_, ?_⟩ <;> grind

theorem eqb_false {a b : NPoint} (h : eqb a b = false) : toInt a ≠ toInt b := by
  obtain ⟨a1, a2, a3⟩ := a
  obtain ⟨b1, b2, b3⟩ := b
  intro e
  simp only [toInt, Prod.mk.injEq, Int.natCast_inj] at e
  obtain ⟨rfl, rfl, rfl⟩ := e
  simp [eqb] at h

theorem eqb_true {a b : NPoint} (h : eqb a b = true) : a = b := by
  obtain ⟨a1, a2, a3⟩ := a
  obtain ⟨b1, b2, b3⟩ := b
  simp only [eqb, Bool.and_eq_true, Nat.beq_eq] at h
  obtain ⟨⟨rfl, rfl⟩, rfl⟩ := h
  rfl

def blocked (P : List NPoint) (x : NPoint) : Bool :=
  P.any fun p => !eqb p x && P.any fun q => !eqb p q && !eqb q x && on p q x
def clash (P : List NPoint) (x y : NPoint) : Bool :=
  P.any fun p => !eqb p x && !eqb p y && on p x y
def coverOK (n : Nat) (P : List NPoint) (Cs : List (List NPoint)) : Bool :=
  (List.range n).all fun a => (List.range n).all fun b => (List.range n).all fun c =>
    P.any (eqb (a,b,c)) || Cs.any (·.any (eqb (a,b,c))) || blocked P (a,b,c)
def clashOK (P : List NPoint) (Cs : List (List NPoint)) : Bool :=
  Cs.all fun C => C.all fun x => C.all fun y => eqb x y || clash P x y

theorem sound {n : Nat} {P : List NPoint} {Cs : List (List NPoint)}
    (h1 : coverOK n P Cs = true) (h2 : clashOK P Cs = true) :
    Certificate n (P.map toInt) (Cs.map (·.map toInt)) := by
  constructor
  · rintro ⟨x, y, z⟩ ⟨⟨x0, xn⟩, ⟨y0, yn⟩, ⟨z0, zn⟩⟩
    obtain ⟨a, rfl⟩ := Int.eq_ofNat_of_zero_le x0
    obtain ⟨b, rfl⟩ := Int.eq_ofNat_of_zero_le y0
    obtain ⟨c, rfl⟩ := Int.eq_ofNat_of_zero_le z0
    simp only [coverOK, List.all_eq_true, List.mem_range] at h1
    have h := h1 a (by simp at xn; omega) b (by simp at yn; omega) c (by simp at zn; omega)
    simp only [Bool.or_eq_true, List.any_eq_true] at h
    rcases h with (⟨p, hp, e⟩ | ⟨C, hC, p, hp, e⟩) | h
    · exact .inl (List.mem_map.mpr ⟨p, hp, by rw [← eqb_true e]; rfl⟩)
    · exact .inr (.inr ⟨C.map toInt, List.mem_map.mpr ⟨C, hC, rfl⟩,
        List.mem_map.mpr ⟨p, hp, by rw [← eqb_true e]; rfl⟩⟩)
    · simp only [blocked, List.any_eq_true, Bool.and_eq_true, Bool.not_eq_true'] at h
      obtain ⟨p, hp, px, q, hq, ⟨pq, qx⟩, col⟩ := h
      exact .inr (.inl ⟨toInt p, List.mem_map.mpr ⟨p, hp, rfl⟩, toInt q, List.mem_map.mpr ⟨q, hq, rfl⟩,
        eqb_false pq, eqb_false px, eqb_false qx, on_sound col⟩)
  · intro C hC x hx y hy ne
    obtain ⟨D, hD, rfl⟩ := List.mem_map.mp hC
    obtain ⟨a, ha, rfl⟩ := List.mem_map.mp hx
    obtain ⟨b, hb, rfl⟩ := List.mem_map.mp hy
    simp only [clashOK, List.all_eq_true] at h2
    have h := h2 D hD a ha b hb
    simp only [Bool.or_eq_true] at h
    rcases h with e | h
    · exact absurd (congrArg toInt (eqb_true e)) ne
    · simp only [clash, List.any_eq_true, Bool.and_eq_true, Bool.not_eq_true'] at h
      obtain ⟨p, hp, ⟨pa, pb⟩, col⟩ := h
      exact ⟨toInt p, List.mem_map.mpr ⟨p, hp, rfl⟩, eqb_false pa, eqb_false pb, on_sound col⟩

/-! ### Proof trees: split on "x in S" until a cover closes the case. -/

/-- A leaf is a cover of the remaining cells by classes with capacities 1 or 2. -/
inductive Tree
  | leaf (cs : List (List NPoint × Nat))
  | split (x : NPoint) (yes no : Tree)

def Tree.leaves : Tree → Nat
  | leaf _ => 1
  | split _ y n => y.leaves + n.leaves

def classOK (P : List NPoint) (c : List NPoint × Nat) : Bool :=
  (Nat.beq c.2 1 && c.1.all fun x => c.1.all fun y => eqb x y || clash P x y) ||
  (Nat.beq c.2 2 && c.1.all fun x => c.1.all fun y => c.1.all fun z =>
    eqb x y || eqb y z || eqb x z || on x y z)

/-- `P` is inside `S`, `X` is outside `S`. -/
def Tree.check (n target : Nat) : Tree → List NPoint → List NPoint → Bool
  | leaf cs, P, X => Nat.ble (P.length + (cs.map (·.2)).sum) target && cs.all (classOK P) &&
      (List.range n).all fun a => (List.range n).all fun b => (List.range n).all fun c =>
        P.any (eqb (a,b,c)) || X.any (eqb (a,b,c)) || cs.any (·.1.any (eqb (a,b,c))) || blocked P (a,b,c)
  | split x y m, P, X => y.check n target (x :: P) X && m.check n target P (x :: X)

theorem length_le_two {l : List Point} (nd : l.Nodup)
    (h : ∀ a ∈ l, ∀ b ∈ l, ∀ c ∈ l, a = b ∨ b = c ∨ a = c) : l.length ≤ 2 := by
  match l, nd, h with
  | [], _, _ => simp
  | [_], _, _ => simp
  | [_, _], _, _ => simp
  | a :: b :: c :: _, nd, h =>
    have := h a (by simp) b (by simp) c (by simp)
    simp only [List.nodup_cons, List.mem_cons, not_or] at nd
    obtain ⟨⟨ab, ac, _⟩, ⟨bc, _⟩, _⟩ := nd
    rcases this with e | e | e
    · exact absurd e ab
    · exact absurd e bc
    · exact absurd e ac

theorem any_eqb {l : List NPoint} {x : NPoint} (h : l.any (eqb x) = true) : x ∈ l := by
  obtain ⟨p, hp, e⟩ := List.any_eq_true.mp h
  rw [eqb_true e]; exact hp

theorem classOK_sound {n : Int} {S : List Point} (hS : Legal n S) {P : List NPoint}
    (sub : ∀ p ∈ P, toInt p ∈ S) {c : List NPoint × Nat} (h : classOK P c = true) :
    (S.filter (fun p => decide (p ∈ c.1.map toInt))).length ≤ c.2 := by
  simp only [classOK, Bool.or_eq_true, Bool.and_eq_true, Nat.beq_eq] at h
  rcases h with ⟨e, h⟩ | ⟨e, h⟩
  · rw [e]
    refine length_le_one (hS.nodup.sublist List.filter_sublist) ?_
    intro a ha b hb
    simp only [List.mem_filter, decide_eq_true_eq, List.mem_map] at ha hb
    obtain ⟨aS, x, hx, rfl⟩ := ha
    obtain ⟨bS, y, hy, rfl⟩ := hb
    have t := List.all_eq_true.mp (List.all_eq_true.mp h x hx) y hy
    simp only [Bool.or_eq_true] at t
    rcases t with t | t
    · rw [eqb_true t]
    · simp only [clash, List.any_eq_true, Bool.and_eq_true, Bool.not_eq_true'] at t
      obtain ⟨p, hp, ⟨pa, pb⟩, col⟩ := t
      apply Decidable.byContradiction
      intro ne
      exact hS.nt _ (sub p hp) _ aS _ bS (eqb_false pa) ne (eqb_false pb) (on_sound col)
  · rw [e]
    refine length_le_two (hS.nodup.sublist List.filter_sublist) ?_
    intro a ha b hb d hd
    simp only [List.mem_filter, decide_eq_true_eq, List.mem_map] at ha hb hd
    obtain ⟨aS, x, hx, rfl⟩ := ha
    obtain ⟨bS, y, hy, rfl⟩ := hb
    obtain ⟨dS, z, hz, rfl⟩ := hd
    have t := List.all_eq_true.mp (List.all_eq_true.mp (List.all_eq_true.mp h x hx) y hy) z hz
    simp only [Bool.or_eq_true] at t
    rcases t with ((t | t) | t) | t
    · exact .inl (by rw [eqb_true t])
    · exact .inr (.inl (by rw [eqb_true t]))
    · exact .inr (.inr (by rw [eqb_true t]))
    · apply Decidable.byContradiction
      intro ne
      simp only [not_or] at ne
      exact hS.nt _ aS _ bS _ dS ne.1 ne.2.1 ne.2.2 (on_sound t)

theorem sum_append (a b : List Nat) : (a ++ b).sum = a.sum + b.sum := by
  induction a with
  | nil => simp
  | cons x l ih => simp only [List.cons_append, List.sum_cons, ih]; omega

theorem Tree.sound {n target : Nat} {S : List Point} (hS : Legal n S) (t : Tree) :
    ∀ P X : List NPoint, t.check n target P X = true → (∀ p ∈ P, toInt p ∈ S) →
      (∀ x ∈ X, toInt x ∉ S) → S.length ≤ target := by
  induction t with
  | split x y m iy im =>
    intro P X h hP hX
    simp only [Tree.check, Bool.and_eq_true] at h
    by_cases hx : toInt x ∈ S
    · exact iy _ _ h.1 (by simp only [List.mem_cons]; rintro p (rfl | hp); exact hx; exact hP p hp) hX
    · exact im _ _ h.2 hP (by simp only [List.mem_cons]; rintro p (rfl | hp); exact hx; exact hX p hp)
  | leaf cs =>
    intro P X h hP hX
    simp only [Tree.check, Bool.and_eq_true] at h
    obtain ⟨⟨size, ok⟩, cov⟩ := h
    have size := Nat.le_of_ble_eq_true size
    have key := cover_bound (P.map (fun p => ([toInt p], 1)) ++ cs.map (fun c => (c.1.map toInt, c.2))) S ?_ ?_
    · have one : ∀ l : List NPoint, (l.map (fun _ => 1)).sum = l.length := by
        intro l; induction l with
        | nil => rfl
        | cons a l ih => simp only [List.map_cons, List.sum_cons, ih, List.length_cons]; omega
      simp only [List.map_append, List.map_map, Function.comp_def, sum_append, one] at key
      omega
    · intro D hD
      rcases List.mem_append.mp hD with h | h
      · obtain ⟨p, _, rfl⟩ := List.mem_map.mp h
        refine length_le_one (hS.nodup.sublist List.filter_sublist) ?_
        intro a ha b hb
        simp at ha hb
        rw [ha.2, hb.2]
      · obtain ⟨c, hc, rfl⟩ := List.mem_map.mp h
        exact classOK_sound hS hP (List.all_eq_true.mp ok c hc)
    · rintro ⟨x, y, z⟩ hx
      obtain ⟨⟨x0, xn⟩, ⟨y0, yn⟩, ⟨z0, zn⟩⟩ := hS.grid _ hx
      obtain ⟨a, rfl⟩ := Int.eq_ofNat_of_zero_le x0
      obtain ⟨b, rfl⟩ := Int.eq_ofNat_of_zero_le y0
      obtain ⟨c, rfl⟩ := Int.eq_ofNat_of_zero_le z0
      simp only [List.all_eq_true, List.mem_range] at cov
      have h := cov a (by simp at xn; omega) b (by simp at yn; omega) c (by simp at zn; omega)
      simp only [Bool.or_eq_true] at h
      rcases h with ((h | h) | h) | h
      · exact ⟨([toInt (a,b,c)], 1), List.mem_append.mpr (.inl (List.mem_map.mpr ⟨_, any_eqb h, rfl⟩)),
          List.mem_singleton.mpr rfl⟩
      · exact absurd hx (hX _ (any_eqb h))
      · obtain ⟨d, hd, e⟩ := List.any_eq_true.mp h
        exact ⟨(d.1.map toInt, d.2), List.mem_append.mpr (.inr (List.mem_map.mpr ⟨d, hd, rfl⟩)),
          List.mem_map.mpr ⟨_, any_eqb e, rfl⟩⟩
      · simp only [blocked, List.any_eq_true, Bool.and_eq_true, Bool.not_eq_true'] at h
        obtain ⟨p, hp, px, q, hq, ⟨pq, qx⟩, col⟩ := h
        exact absurd (on_sound col) (hS.nt _ (hP p hp) _ (hP q hq) _ hx (eqb_false pq) (eqb_false qx) (eqb_false px))

/-- A checked tree proves the bound for every legal set. -/
theorem Tree.bound {n target : Nat} (t : Tree) (h : t.check n target [] [] = true) :
    ∀ S, Legal n S → S.length ≤ target :=
  fun _ hS => t.sound hS [] [] h (by simp) (by simp)

#print axioms Tree.bound
end Exact7
