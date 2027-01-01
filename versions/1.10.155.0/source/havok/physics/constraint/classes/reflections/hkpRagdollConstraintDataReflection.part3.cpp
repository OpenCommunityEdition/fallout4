#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x141df0080
// finishLoadedObjecthkpRagdollConstraintData   hkpragdollconstraintdatareflection.cpp:164
namespace f4m_141df0090 {
extern uint8_t DAT_142dd69e8[];
extern void hkpRagdollConstraintData_Atoms_ctor(uint64_t, uint32_t);
extern void hkpRagdollConstraintData_setConeLimitStabilization(uint64_t, uint8_t);
extern void hkpConstraintData_ctor(void);

void finishLoadedObjecthkpRagdollConstraintData_f(uint64_t *argument1,int argument2)
{
  if (argument1 != (uint64_t *)0x0) {
    hkpConstraintData_ctor();
    *argument1 = reinterpret_cast<uint64_t>(DAT_142dd69e8);
    hkpRagdollConstraintData_Atoms_ctor((uint64_t)(argument1 + 4), (uint32_t)(argument2));
    if ((argument2 != 0) && (*(char *)((int64_t)argument1 + 0x156) != '\0')) {
      hkpRagdollConstraintData_setConeLimitStabilization((uint64_t)(argument1), (uint8_t)(1));
    }
  }
  return;
}
}   // namespace f4m_141df0090
