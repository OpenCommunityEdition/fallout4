#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <new>
#include <float.h>
#include "NiPoint3.h"

// @f4 0x1410a5d40
// CombatTargetSelector::ClearCombatController   combattargetselector.h:65
namespace f4m_1410a5d50 {
struct Self1410a5d50 {
    void* f0;
    void* f1;
    void* value;
};

void CombatTargetSelector_ClearCombatController(Self1410a5d50* self)
{
    self->value = nullptr;
}
}   // namespace f4m_1410a5d50

// @f4 0x1410a5fe0
// CombatTargetSelector::GetClassType   combattargetselector.h:79
namespace f4m_1410a5ff0 {
extern uint32_t DAT_145ad8714, DAT_145ad8710;
extern const char DAT_142d64f60[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatTargetSelector; caches the registered type ID.
uint32_t CombatTargetSelector_GetClassType() {
    if (!(DAT_145ad8714 & 1)) {
        DAT_145ad8714 |= 1;
        return DAT_145ad8710 = CombatObjectBase_GenerateClassType(DAT_142d64f60);
    }
    return DAT_145ad8710;
}
}   // namespace f4m_1410a5ff0
