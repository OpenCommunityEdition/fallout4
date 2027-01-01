#include "f4_common.h"


// @f4 0x1411fd100
// CombatUtilities::CheckDistanceCloser<NiPoint3,NiPoint3,NiPoint3>   combatutilities.h:213
namespace f4m_1411fd110 {
struct NiPoint3 {
  float x, y, z;
  NiPoint3 operator-(const NiPoint3& rhs) const {
    NiPoint3 r;
    r.x = x - rhs.x;
    r.y = y - rhs.y;
    r.z = z - rhs.z;
    return r;
  }
  float SquaredLength() const { return x*x + y*y + z*z; }
};

bool CombatUtilities_CheckDistanceCloser(NiPoint3 *argument1,NiPoint3 *argument2,NiPoint3 *argument3)
{
  return (*argument1 - *argument3).SquaredLength() <
         (*argument2 - *argument3).SquaredLength();
}
}   // namespace f4m_1411fd110
