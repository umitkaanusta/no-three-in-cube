import Counts
import Chains
open NoThreeInCube
namespace FullPlanes

theorem a10_le_198 (S : List Point) (nd : S.Nodup)
    (grid : ∀ p ∈ S, InGrid 10 p) (nt : NoThreeCollinear S) : S.length ≤ 198 :=
  bound10 ten S nd grid nt

theorem a11_le_239 (S : List Point) (nd : S.Nodup)
    (grid : ∀ p ∈ S, InGrid 11 p) (nt : NoThreeCollinear S) : S.length ≤ 239 :=
  bound11 eleven S nd grid nt

end FullPlanes
#print axioms FullPlanes.a10_le_198
#print axioms FullPlanes.a11_le_239
