import NoThreeInCube
import Coverage
open NoThreeInCube
namespace FullPlanes

def slice (f : Point → Int) (l : List Point) (x : Nat) :=
  l.filter (fun p => f p == (x : Int))

def X (p : Point) := p.1
def Y (p : Point) := p.2.1
def Z (p : Point) := p.2.2

structure Legal (n : Nat) (S : List Point) : Prop where
  nd : S.Nodup
  grid : ∀ p ∈ S, InGrid n p
  nt : NoThreeCollinear S

variable {n : Nat} {S : List Point}

theorem split (f : Point → Int) (S : List Point) (n : Nat)
    (h : ∀ p ∈ S, 0 ≤ f p ∧ f p < n) :
    ((List.range n).map (fun i => (slice f S i).length)).sum = S.length := by
  induction n generalizing S with
  | zero =>
    cases S with
    | nil => simp
    | cons a l => have := h a (by simp); omega
  | succ n ih =>
    let r := S.filter (fun p => f p != (n : Int))
    have hr : ∀ p ∈ r, 0 ≤ f p ∧ f p < n := by
      intro p hp; simp [r] at hp; have := h p hp.1; omega
    have ht : r.length + (slice f S n).length = S.length := by
      simp only [r, slice]
      clear h hr ih
      induction S with
      | nil => simp
      | cons p l ih =>
        by_cases e : f p = (n : Int) <;> simp [e] at * <;> omega
    have e : (List.range n).map (fun i => (slice f S i).length) =
        (List.range n).map (fun i => (slice f r i).length) := by
      apply List.map_congr_left
      intro i hi
      have lt := List.mem_range.mp hi
      simp only [r,slice,List.filter_filter]
      congr 1
      apply List.filter_congr
      intro p _
      by_cases he : f p = (i : Int)
      · simp [he]; omega
      · simp [he]
    rw [List.range_succ, List.map_append, List.sum_append_nat, e, ih r hr]
    simpa using ht

theorem bound_sum {α : Type} (l : List α) (f : α → Nat) (k : Nat) (h : ∀ i ∈ l, f i ≤ k) :
    (l.map f).sum ≤ k*l.length ∧
    ((l.map f).sum = k*l.length → ∀ i ∈ l, f i = k) := by
  induction l with
  | nil => simp
  | cons a l ih =>
    obtain ⟨u,v⟩ := ih (fun i hi => h i (by simp [hi]))
    have ha := h a (by simp)
    simp only [List.map_cons, List.sum_cons, List.length_cons, Nat.mul_succ]
    constructor
    · omega
    intro eq i hi
    rcases List.mem_cons.mp hi with he | he
    · subst i; omega
    · exact v (by omega) i he

theorem row_bound (h : Legal n S) (x y : Nat) :
    (slice Y (slice X S x) y).length ≤ 2 := by
  have nd := h.nd.sublist (List.filter_sublist (p:=fun p => X p == (x:Int)))
  have nd' := nd.sublist (List.filter_sublist (p:=fun p => Y p == (y:Int)))
  have mem : ∀ p ∈ slice Y (slice X S x) y, p ∈ S ∧ p.1 = x ∧ p.2.1 = y := by
    simp [slice,X,Y]; grind
  change (slice Y (slice X S x) y).Nodup at nd'
  generalize slice Y (slice X S x) y = l at *
  match l with
  | [] | [_] | [_,_] => simp
  | a::b::c::l =>
    obtain ⟨ha,ax,ay⟩ := mem a (by simp)
    obtain ⟨hb,bx,by'⟩ := mem b (by simp)
    obtain ⟨hc,cx,cy⟩ := mem c (by simp)
    simp at nd'
    exact False.elim (h.nt a ha b hb c hc (by grind) (by grind) (by grind)
      (by simp [Collinear,ax,ay,bx,by',cx,cy]))

theorem layer (h : Legal n S) (x : Nat) :
    (slice X S x).length ≤ 2*n ∧
    ((slice X S x).length = 2*n → ∀ y < n, (slice Y (slice X S x) y).length = 2) := by
  have e := split Y (slice X S x) n (fun p hp => (h.grid p (List.mem_filter.mp hp).1).2.1)
  have b := bound_sum (List.range n) (fun y => (slice Y (slice X S x) y).length) 2
    (fun y _ => row_bound h x y)
  rw [e, List.length_range] at b
  simpa using b

def cell (n x i : Nat) : Point := (x, ↑(i/n), ↑(i%n))
def occ (n : Nat) (S : List Point) (x i : Nat) := i < n*n ∧ cell n x i ∈ S

theorem rich (h : Legal n S) {x : Nat} (full : (slice X S x).length = 2*n) :
    ∀ r ∈ rows n, Rich (occ n S x) r := by
  intro r hr
  obtain ⟨y,hy,rfl⟩ := List.mem_map.mp hr
  have yl := List.mem_range.mp hy
  have len := (layer h x).2 full y yl
  have nd := h.nd.sublist (List.filter_sublist (p:=fun p => X p == (x:Int)))
  have nd' := nd.sublist (List.filter_sublist (p:=fun p => Y p == (y:Int)))
  change (slice Y (slice X S x) y).Nodup at nd'
  have mem : ∀ p ∈ slice Y (slice X S x) y,
      ∃ i ∈ (List.range n).map (fun z => y*n+z), occ n S x i ∧ p = cell n x i := by
    intro p hp
    simp only [slice,List.mem_filter,beq_iff_eq,X,Y] at hp
    have hz := (h.grid p hp.1.1).2.2
    have z : p.2.2.toNat < n := by omega
    refine ⟨y*n+p.2.2.toNat, List.mem_map.mpr ⟨_,List.mem_range.mpr z,rfl⟩,?_⟩
    have eq : p = cell n x (y*n+p.2.2.toNat) := by
      have pos : 0 < n := by omega
      simp only [cell,Nat.mul_comm y n,Nat.mul_add_div pos,Nat.div_eq_of_lt z,
        Nat.add_zero,Nat.mul_add_mod,Nat.mod_eq_of_lt z,Int.toNat_of_nonneg hz.1]
      exact Prod.ext hp.1.2 (Prod.ext hp.2 rfl)
    have l := Nat.mul_le_mul_right n yl
    rw [Nat.succ_mul] at l
    exact ⟨⟨by omega, eq ▸ hp.1.1⟩,eq⟩
  generalize slice Y (slice X S x) y = l at *
  match l with
  | [] | [_] | _::_::_::_ => simp at len
  | [a,b] =>
    obtain ⟨i,hi,pi,ei⟩ := mem a (by simp)
    obtain ⟨j,hj,pj,ej⟩ := mem b (by simp)
    simp at nd'
    by_cases lt : i < j
    · exact ⟨i,hi,j,hj,lt,pi,pj⟩
    · exact ⟨j,hj,i,hi,by grind,pj,pi⟩
end FullPlanes

namespace FullPlanes
variable {n : Nat} {S : List Point}

theorem cell_eq {n x i j : Nat} (he : cell n x i = cell n x j) : i = j := by
  simp only [cell, Prod.mk.injEq, true_and, Int.ofNat_inj] at he
  have hi := Nat.div_add_mod i n
  rwa [he.1, he.2, Nat.div_add_mod, eq_comm] at hi

theorem board_of_full (h : Legal n S) {x : Nat} (full : (slice X S x).length = 2*n) :
    Board n (occ n S x) := by
  refine ⟨fun i hi => hi.1, ?_, rich h full⟩
  intro i j k hi hj hk
  apply Classical.byContradiction
  intro hf
  simp [safe] at hf
  apply h.nt _ hi.2 _ hj.2 _ hk.2 (fun e => ?_) (fun e => ?_) (fun e => ?_)
  · simp only [Collinear,cell]
    obtain ⟨_, e⟩ := hf
    have hh := congrArg (fun m : Nat => (m : Int)) e
    simp only [Int.natCast_add,Int.natCast_mul] at hh
    grind
  all_goals have := cell_eq e; grind

theorem misses (h : Legal n S) {x y z : Nat}
    (lt : x < y) (ap : x+z = 2*y)
    {a b c : List Nat} (pa : Inside (occ n S x) a)
    (pb : Inside (occ n S y) b) (pc : Inside (occ n S z) c) :
    shadow (tab n (mid n)) a c &&& encode b = 0 := by
  apply Classical.byContradiction
  intro neq
  obtain ⟨j,hj,jb⟩ := common_bit neq
  obtain ⟨i,ia,t⟩ := (union_bit _ _ _).mp hj
  obtain ⟨k,kc,w⟩ := (union_bit _ _ _).mp t
  have pi := pa i ia
  have pj := pb j ((encode_bit _ _).mp jb)
  have pk := pc k kc
  rw [get_tab pi.1 pk.1] at w
  unfold mid at w
  split at w
  next he =>
    simp [Nat.testBit_two_pow] at w
    simp at he
    have np : n > 0 := by cases n with | zero => exact False.elim (Nat.not_lt_zero _ pi.1) | succ _ => omega
    have e : (i+k)/2 = n*((i/n+k/n)/2) + (i%n+k%n)/2 := by
      have aux : i+k = n*((i/n+k/n)/2)*2 + (i%n+k%n) := by
        rw [Nat.mul_assoc, Nat.mul_comm _ 2, show 2*((i/n+k/n)/2)=i/n+k/n by omega,
            Nat.mul_add]
        have := Nat.div_add_mod i n
        have := Nat.div_add_mod k n
        omega
      omega
    have lo : (i%n+k%n)/2 < n := by
      have := Nat.mod_lt i np; have := Nat.mod_lt k np; omega
    have d : i/n + k/n = 2*(j/n) := by
      rw [←w,e,Nat.mul_add_div np,Nat.div_eq_of_lt lo]; omega
    have m : i%n + k%n = 2*(j%n) := by
      rw [←w,e,Nat.mul_add_mod,Nat.mod_eq_of_lt lo]; omega
    apply h.nt _ pi.2 _ pj.2 _ pk.2
    · simp [cell]; omega
    · simp [cell]; omega
    · simp [cell]; omega
    simp only [Collinear, cell]
    have ex : (z:Int) = 2*y-x := by omega
    have ey : (↑(k/n):Int) = 2*↑(j/n)-↑(i/n) := by omega
    have ez : (↑(k%n):Int) = 2*↑(j%n)-↑(i%n) := by omega
    rw [ex,ey,ez]; grind
  next => simp at w
theorem no_full_triple (hn : noAP n = true) (h : Legal n S) {x y z : Nat}
    (lt : x < y) (ap : x+z = 2*y)
    (hx : (slice X S x).length = 2*n) (hy : (slice X S y).length = 2*n)
    (hz : (slice X S z).length = 2*n) : False := by
  obtain ⟨a,ha,pa⟩ := complete (board_of_full h hx)
  obtain ⟨b,hb,pb⟩ := complete (board_of_full h hy)
  obtain ⟨c,hc,pc⟩ := complete (board_of_full h hz)
  unfold noAP at hn
  have eq := List.all_eq_true.mp (List.all_eq_true.mp
      (List.all_eq_true.mp hn _ ha) _ hc) _ (List.mem_map_of_mem hb (f:=encode))
  exact bne_iff_ne.mp eq (misses h lt ap pa pb pc)

theorem allowed (h : Legal n S) {x y z : Nat}
    (lt : x < y) (ap : x+z = 2*y)
    {a b c : List Nat} (pa : Inside (occ n S x) a)
    (pb : Inside (occ n S y) b) (pc : Inside (occ n S z) c)
    (ha : a ∈ catalog n) (hb : b ∈ catalog n) (hc : c ∈ catalog n) :
    (a,b,c) ∈ compatible n (catalog n) := by
  refine List.mem_flatMap.mpr ⟨a,ha,List.mem_flatMap.mpr ⟨c,hc,?_⟩⟩
  exact List.mem_map.mpr ⟨(encode b,b),List.mem_filter.mpr
    ⟨List.mem_map.mpr ⟨b,hb,rfl⟩,beq_iff_eq.mpr (misses h lt ap pa pb pc)⟩,rfl⟩

theorem no_four (hn : chainFree n = true) (h : Legal n S) {x y z w : Nat}
    (lt : x < y) (ap : x+z = 2*y) (ap' : y+w = 2*z)
    (hx : (slice X S x).length = 2*n) (hy : (slice X S y).length = 2*n)
    (hz : (slice X S z).length = 2*n) (hw : (slice X S w).length = 2*n) : False := by
  obtain ⟨a,ha,pa⟩ := complete (board_of_full h hx)
  obtain ⟨b,hb,pb⟩ := complete (board_of_full h hy)
  obtain ⟨c,hc,pc⟩ := complete (board_of_full h hz)
  obtain ⟨d,hd,pd⟩ := complete (board_of_full h hw)
  have first := allowed h lt ap pa pb pc ha hb hc
  have second := allowed h (by omega : y < z) ap' pb pc pd hb hc hd
  unfold chainFree at hn
  have bad := List.all_eq_true.mp (List.all_eq_true.mp hn _ first) _ second
  simp at bad

end FullPlanes
