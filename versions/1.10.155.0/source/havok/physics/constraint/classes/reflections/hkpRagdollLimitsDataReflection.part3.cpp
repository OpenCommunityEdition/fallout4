#include "f4_common.h"


// @f4 0x141df2fa0
// finishLoadedObjecthkpRagdollLimitsData   hkpragdolllimitsdatareflection.cpp:142
namespace f4m_141df2fb0 {
extern uint8_t DAT_142dd5b78[];
extern void hkpRagdollLimitsData_setConeLimitStabilization(uint64_t, uint8_t);
extern void hkpConstraintData_ctor(void);

void finishLoadedObjecthkpRagdollLimitsData_f(uint64_t *argument1,int argument2)
{
  if (argument1 != (uint64_t *)0x0) {
    hkpConstraintData_ctor();
    *argument1 = reinterpret_cast<uint64_t>(DAT_142dd5b78);
    if ((argument2 != 0) && (*(char *)((int64_t)argument1 + 0xb6) != '\0')) {
      hkpRagdollLimitsData_setConeLimitStabilization((uint64_t)(argument1), (uint8_t)(1));
    }
  }
  return;
}
}   // namespace f4m_141df2fb0
