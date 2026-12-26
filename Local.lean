import Finite
import LocalCheck

namespace Grid

-- A computational statement. The reduction to site masks is explained in
-- verification/lean.md and is outside the scope of this statement.
theorem localComputation26 : LocalCheck.run s26 = true := by
  native_decide

#print axioms localComputation26

end Grid
