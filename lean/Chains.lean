import Planes
namespace FullPlanes

theorem ten : chainFree 10 = true := by native_decide
#print axioms ten
theorem eleven : chainFree 11 = true := by native_decide
#print axioms eleven
end FullPlanes
