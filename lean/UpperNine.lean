import Layers
import Test9
open NoThreeInCube
namespace FullPlanes

set_option maxHeartbeats 4000000 in
theorem nine_count (f : Nat → Nat) (h : ∀ i, f i ≤ 18)
    (t : ∀ i j k, i < j → i+k = 2*j → f i = 18 → f j = 18 → f k = 18 → False) :
    ((List.range 9).map f).sum ≤ 158 := by
  change (f 0 + (f 1 + (f 2 + (f 3 + (f 4 + (f 5 + (f 6 + (f 7 + (f 8 + 0))))))))) ≤ 158
  have h0 := h 0
  have t01 : f 0 ≠ 18 ∨ f 1 ≠ 18 ∨ f 2 ≠ 18 := by
    have := t 0 1 2 (by decide) rfl
    grind
  have t02 : f 0 ≠ 18 ∨ f 2 ≠ 18 ∨ f 4 ≠ 18 := by
    have := t 0 2 4 (by decide) rfl
    grind
  have t03 : f 0 ≠ 18 ∨ f 3 ≠ 18 ∨ f 6 ≠ 18 := by
    have := t 0 3 6 (by decide) rfl
    grind
  have t04 : f 0 ≠ 18 ∨ f 4 ≠ 18 ∨ f 8 ≠ 18 := by
    have := t 0 4 8 (by decide) rfl
    grind
  have h1 := h 1
  have t11 : f 1 ≠ 18 ∨ f 2 ≠ 18 ∨ f 3 ≠ 18 := by
    have := t 1 2 3 (by decide) rfl
    grind
  have t12 : f 1 ≠ 18 ∨ f 3 ≠ 18 ∨ f 5 ≠ 18 := by
    have := t 1 3 5 (by decide) rfl
    grind
  have t13 : f 1 ≠ 18 ∨ f 4 ≠ 18 ∨ f 7 ≠ 18 := by
    have := t 1 4 7 (by decide) rfl
    grind
  have h2 := h 2
  have t21 : f 2 ≠ 18 ∨ f 3 ≠ 18 ∨ f 4 ≠ 18 := by
    have := t 2 3 4 (by decide) rfl
    grind
  have t22 : f 2 ≠ 18 ∨ f 4 ≠ 18 ∨ f 6 ≠ 18 := by
    have := t 2 4 6 (by decide) rfl
    grind
  have t23 : f 2 ≠ 18 ∨ f 5 ≠ 18 ∨ f 8 ≠ 18 := by
    have := t 2 5 8 (by decide) rfl
    grind
  have h3 := h 3
  have t31 : f 3 ≠ 18 ∨ f 4 ≠ 18 ∨ f 5 ≠ 18 := by
    have := t 3 4 5 (by decide) rfl
    grind
  have t32 : f 3 ≠ 18 ∨ f 5 ≠ 18 ∨ f 7 ≠ 18 := by
    have := t 3 5 7 (by decide) rfl
    grind
  have h4 := h 4
  have t41 : f 4 ≠ 18 ∨ f 5 ≠ 18 ∨ f 6 ≠ 18 := by
    have := t 4 5 6 (by decide) rfl
    grind
  have t42 : f 4 ≠ 18 ∨ f 6 ≠ 18 ∨ f 8 ≠ 18 := by
    have := t 4 6 8 (by decide) rfl
    grind
  have h5 := h 5
  have t51 : f 5 ≠ 18 ∨ f 6 ≠ 18 ∨ f 7 ≠ 18 := by
    have := t 5 6 7 (by decide) rfl
    grind
  have h6 := h 6
  have t61 : f 6 ≠ 18 ∨ f 7 ≠ 18 ∨ f 8 ≠ 18 := by
    have := t 6 7 8 (by decide) rfl
    grind
  have h7 := h 7
  have h8 := h 8
  omega

theorem a9_le_158 (S : List Point) (nd : S.Nodup)
    (grid : ∀ p ∈ S, InGrid 9 p) (nt : NoThreeCollinear S) : S.length ≤ 158 := by
  have h : Legal 9 S := ⟨nd,grid,nt⟩
  rw [←split X S 9 (fun p hp => (grid p hp).1)]
  exact nine_count _ (fun i => (layer h i).1) (fun _ _ _ => no_full_triple nine h)

end FullPlanes
#print axioms FullPlanes.a9_le_158
