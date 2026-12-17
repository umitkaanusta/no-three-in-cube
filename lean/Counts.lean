import Layers
open NoThreeInCube
namespace FullPlanes

set_option maxHeartbeats 3000000 in
theorem count10 (f : Nat → Nat) (h : ∀ i, f i ≤ 20)
    (t : ∀ i j k l, i < j → i+k = 2*j → j+l = 2*k →
      f i = 20 → f j = 20 → f k = 20 → f l = 20 → False) :
    ((List.range 10).map f).sum ≤ 198 := by
  change (f 0 + (f 1 + (f 2 + (f 3 + (f 4 + (f 5 + (f 6 + (f 7 + (f 8 + (f 9 + 0)))))))))) ≤ 198
  have h0 := h 0
  have h1 := h 1
  have h2 := h 2
  have h3 := h 3
  have h4 := h 4
  have h5 := h 5
  have h6 := h 6
  have h7 := h 7
  have h8 := h 8
  have h9 := h 9
  have t01 : f 0 < 20 ∨ f 1 < 20 ∨ f 2 < 20 ∨ f 3 < 20 := by
    have := t 0 1 2 3 (by decide) rfl rfl
    grind
  have t41 : f 4 < 20 ∨ f 5 < 20 ∨ f 6 < 20 ∨ f 7 < 20 := by
    have := t 4 5 6 7 (by decide) rfl rfl
    grind
  omega

theorem bound10 (hn : chainFree 10 = true) (S : List Point) (nd : S.Nodup)
    (grid : ∀ p ∈ S, InGrid 10 p) (nt : NoThreeCollinear S) : S.length ≤ 198 := by
  have h : Legal 10 S := ⟨nd,grid,nt⟩
  rw [←split X S 10 (fun p hp => (grid p hp).1)]
  exact count10 _ (fun i => (layer h i).1) (fun _ _ _ _ => no_four hn h)


set_option maxHeartbeats 3000000 in
theorem count11 (f : Nat → Nat) (h : ∀ i, f i ≤ 22)
    (t : ∀ i j k l, i < j → i+k = 2*j → j+l = 2*k →
      f i = 22 → f j = 22 → f k = 22 → f l = 22 → False) :
    ((List.range 11).map f).sum ≤ 239 := by
  change (f 0 + (f 1 + (f 2 + (f 3 + (f 4 + (f 5 + (f 6 + (f 7 + (f 8 + (f 9 + (f 10 + 0))))))))))) ≤ 239
  have h0 := h 0
  have h1 := h 1
  have h2 := h 2
  have h3 := h 3
  have h4 := h 4
  have h5 := h 5
  have h6 := h 6
  have h7 := h 7
  have h8 := h 8
  have h9 := h 9
  have h10 := h 10
  have t01 : f 0 < 22 ∨ f 1 < 22 ∨ f 2 < 22 ∨ f 3 < 22 := by
    have := t 0 1 2 3 (by decide) rfl rfl
    grind
  have t11 : f 1 < 22 ∨ f 2 < 22 ∨ f 3 < 22 ∨ f 4 < 22 := by
    have := t 1 2 3 4 (by decide) rfl rfl
    grind
  have t21 : f 2 < 22 ∨ f 3 < 22 ∨ f 4 < 22 ∨ f 5 < 22 := by
    have := t 2 3 4 5 (by decide) rfl rfl
    grind
  have t31 : f 3 < 22 ∨ f 4 < 22 ∨ f 5 < 22 ∨ f 6 < 22 := by
    have := t 3 4 5 6 (by decide) rfl rfl
    grind
  have t41 : f 4 < 22 ∨ f 5 < 22 ∨ f 6 < 22 ∨ f 7 < 22 := by
    have := t 4 5 6 7 (by decide) rfl rfl
    grind
  have t51 : f 5 < 22 ∨ f 6 < 22 ∨ f 7 < 22 ∨ f 8 < 22 := by
    have := t 5 6 7 8 (by decide) rfl rfl
    grind
  have t61 : f 6 < 22 ∨ f 7 < 22 ∨ f 8 < 22 ∨ f 9 < 22 := by
    have := t 6 7 8 9 (by decide) rfl rfl
    grind
  have t71 : f 7 < 22 ∨ f 8 < 22 ∨ f 9 < 22 ∨ f 10 < 22 := by
    have := t 7 8 9 10 (by decide) rfl rfl
    grind
  have t02 : f 0 < 22 ∨ f 2 < 22 ∨ f 4 < 22 ∨ f 6 < 22 := by
    have := t 0 2 4 6 (by decide) rfl rfl
    grind
  have t12 : f 1 < 22 ∨ f 3 < 22 ∨ f 5 < 22 ∨ f 7 < 22 := by
    have := t 1 3 5 7 (by decide) rfl rfl
    grind
  have t22 : f 2 < 22 ∨ f 4 < 22 ∨ f 6 < 22 ∨ f 8 < 22 := by
    have := t 2 4 6 8 (by decide) rfl rfl
    grind
  have t32 : f 3 < 22 ∨ f 5 < 22 ∨ f 7 < 22 ∨ f 9 < 22 := by
    have := t 3 5 7 9 (by decide) rfl rfl
    grind
  have t42 : f 4 < 22 ∨ f 6 < 22 ∨ f 8 < 22 ∨ f 10 < 22 := by
    have := t 4 6 8 10 (by decide) rfl rfl
    grind
  have t03 : f 0 < 22 ∨ f 3 < 22 ∨ f 6 < 22 ∨ f 9 < 22 := by
    have := t 0 3 6 9 (by decide) rfl rfl
    grind
  have t13 : f 1 < 22 ∨ f 4 < 22 ∨ f 7 < 22 ∨ f 10 < 22 := by
    have := t 1 4 7 10 (by decide) rfl rfl
    grind
  omega

theorem bound11 (hn : chainFree 11 = true) (S : List Point) (nd : S.Nodup)
    (grid : ∀ p ∈ S, InGrid 11 p) (nt : NoThreeCollinear S) : S.length ≤ 239 := by
  have h : Legal 11 S := ⟨nd,grid,nt⟩
  rw [←split X S 11 (fun p hp => (grid p hp).1)]
  exact count11 _ (fun i => (layer h i).1) (fun _ _ _ _ => no_four hn h)

end FullPlanes
