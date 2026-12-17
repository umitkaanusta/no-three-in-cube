import Planes
namespace FullPlanes

theorem encode_bit (s : List Nat) (k : Nat) : (encode s).testBit k = true ↔ k ∈ s := by
  induction s with
  | nil => simp [encode]
  | cons a s ih => simp [encode, Nat.testBit_or, Nat.testBit_two_pow, ih]; grind

theorem get_tab {n i j : Nat} (hi : i < n*n) (hj : j < n*n) (f : Nat → Nat → Nat) :
    at2 (tab n f) i j = f i j := by
  simp [at2, tab, List.getElem?_range hi, List.getElem?_range hj]

def Inside (P : Nat → Prop) (l : List Nat) := ∀ i ∈ l, P i
def Retains (P : Nat → Prop) (m : Nat) := ∀ i, P i → m.testBit i = true
def Rich (P : Nat → Prop) (r : List Nat) := ∃ i ∈ r, ∃ j ∈ r, i < j ∧ P i ∧ P j

structure Board (n : Nat) (P : Nat → Prop) : Prop where
  bounded : ∀ i, P i → i < n*n
  good : ∀ i j k, P i → P j → P k → safe n i j k = true
  full : ∀ r ∈ rows n, Rich P r

variable {n : Nat} {P : Nat → Prop}

theorem keep (h : Board n P) {i free : Nat} (hi : P i)
    {l : List Nat} (hl : Inside P l) (hf : Retains P free) :
    Retains P (prune (lines n) i l free) := by
  induction l generalizing free with
  | nil => exact hf
  | cons j l ih =>
    have hj := hl j (by simp)
    apply ih (fun k hk => hl k (by simp [hk]))
    intro k hk
    rw [Nat.testBit_and, hf k hk, lines, get_tab (h.bounded i hi) (h.bounded j hj)]
    simp [encode_bit, h.bounded k hk, h.good i j k hi hj hk]

theorem viable_of_rich {r : List Nat} {m : Nat} (hr : Rich P r) (hm : Retains P m) :
    viable m r = true := by
  obtain ⟨i,hi,j,hj,hij,pi,pj⟩ := hr
  induction r with
  | nil => simp at hi
  | cons k l ih =>
    rw [viable]
    split
    · apply List.any_eq_true.mpr
      rcases List.mem_cons.mp hi with he|he
      · exact ⟨j,by grind,hm j pj⟩
      · exact ⟨i,he,hm i pi⟩
    · have := hm i pi
      have := hm j pj
      apply ih <;> grind

theorem complete_aux (h : Board n P) {rs : List (List Nat)} (hr : ∀ r ∈ rs, Rich P r)
    {l : List Nat} (hl : Inside P l) {m : Nat} (hm : Retains P m) :
    ∃ b ∈ search (lines n) l m rs, Inside P b := by
  induction rs generalizing l m with
  | nil => exact ⟨l, by simp [search], hl⟩
  | cons r rs ih =>
    obtain ⟨i,hi,j,hj,hij,pi,pj⟩ := hr r (by simp)
    have rest : ∀ s ∈ rs, Rich P s := fun s hs => hr s (by simp [hs])
    have ok : ∀ f, Retains P f → rs.all (viable f) = true :=
      fun _ hf => List.all_eq_true.mpr fun s hs => viable_of_rich (rest s hs) hf
    have pmi := keep h pi hl hm
    have pmj := keep h pj (l:=i::l) (by unfold Inside at *; grind) pmi
    obtain ⟨b, hb, pb⟩ := ih rest (l:=i::j::l) (by unfold Inside at *; grind) pmj
    refine ⟨b, ?_, pb⟩
    simp only [search, if_pos (ok m hm), branches_eq]
    refine List.mem_flatMap.mpr ⟨i,List.mem_filter.mpr ⟨hi, hm i pi⟩,?_⟩
    simp only [if_pos (ok _ pmi)]
    exact List.mem_flatMap.mpr ⟨j, List.mem_filter.mpr ⟨List.mem_filter.mpr ⟨hj, hm j pj⟩,
      by simp [hij,pmi j pj]⟩,hb⟩

theorem complete (h : Board n P) : ∃ b ∈ catalog n, Inside P b :=
  complete_aux h h.full (l:=[]) (by simp [Inside]) (by
    intro k hk
    simp [h.bounded k hk])

theorem union_bit (s : List Nat) (f : Nat → Nat) (i : Nat) :
    (unionOf s f).testBit i = true ↔ ∃ j ∈ s, (f j).testBit i = true := by
  have aux (v : Nat) : (s.foldl (fun m j => m ||| f j) v).testBit i = true ↔
      v.testBit i = true ∨ ∃ j ∈ s, (f j).testBit i = true := by
    induction s generalizing v with
    | nil => simp
    | cons a l ih => simp only [List.foldl_cons, ih, Nat.testBit_or, Bool.or_eq_true, List.mem_cons]; grind
  simpa [unionOf] using aux 0

theorem common_bit {a b : Nat} (h : a &&& b ≠ 0) :
    ∃ k, a.testBit k = true ∧ b.testBit k = true := by
  apply Classical.byContradiction
  intro h'
  apply h
  apply Nat.eq_zero_of_le_zero
  apply Nat.le_of_testBit
  simp only [Nat.testBit_and, Bool.and_eq_true]
  grind

end FullPlanes
