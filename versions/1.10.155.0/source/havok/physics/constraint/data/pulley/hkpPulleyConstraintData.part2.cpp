#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141930e10
// hkpPulleyConstraintData::isValid   hkppulleyconstraintdata.cpp:43
namespace f4m_141930e20 {
uint8_t * hkpPulleyConstraintData_isValid(int64_t argument1,uint8_t *argument2)
{
  if ((0.0 < *(float *)(argument1 + 0x80)) && (0.0 < *(float *)(argument1 + 0x84))) {
    *argument2 = 1;
    return argument2;
  }
  *argument2 = 0;
  return argument2;
}
}   // namespace f4m_141930e20
