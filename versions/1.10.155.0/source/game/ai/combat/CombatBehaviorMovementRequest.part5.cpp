#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "NiRefObject.h"
#include <new>
#include <string.h>
#include "MemoryManager.h"
#include <windows.h>
#include <emmintrin.h>

// @f4 0x140884790
// CombatDelegate<void __cdecl(CombatMovementRequestEvent const &)>::CombatDelegate<void __cdecl(CombatMovementRequestEvent const &)>   combatdelegate.h:87
namespace f4m_1408847a0 {
extern "C" {
    void CombatPtr_ctor(void* param1);
}

struct TargetObject {
    uint64_t unk_field_0;
    uint64_t unk_field_1;
    void* unk_field_2;
};

TargetObject* CombatDelegate_ctor(TargetObject* self, void* unk_arg1, void* unk_arg2, void* unk_arg3) {
    void* arg_r9 = unk_arg3;
    
    CombatPtr_ctor(self);
    
    self->unk_field_2 = arg_r9;
    
    return self;
}
}   // namespace f4m_1408847a0

// @f4 0x142a713c0
// `dynamic initializer for 'CombatEventT<CombatMovementRequestEvent>::uiEventID''   combatevent.inl:23
namespace f4m_142a713d0 {
extern uint32_t DAT_145a594e0;
extern uint32_t CombatEventT_uiEventID;

void init_uiEventID()
{
    uint32_t value = DAT_145a594e0;
    CombatEventT_uiEventID = value;
    DAT_145a594e0 = value + 1;
}
}   // namespace f4m_142a713d0
