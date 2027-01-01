#include "f4_common.h"


// @f4 0x1400678c0
// WorldToCellCoord   tes.h:126
namespace f4m_1400678c0 {
extern float DAT_142c48d60;

int WorldToCellCoord_f(float argument1)
{
  float value1;

  value1 = (float)(int)argument1;
  if (argument1 - value1 < 0.0) {
    value1 = value1 - DAT_142c48d60;
  }
  return (int)value1 >> 0xc;
}
}   // namespace f4m_1400678c0
