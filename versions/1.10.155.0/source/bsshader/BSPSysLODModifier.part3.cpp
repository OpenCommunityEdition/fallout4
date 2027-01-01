#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <d3d11.h>
#include <type_traits>

// @f4 0x1428c8080
// CreateNS_BSPSysLODModifier::Create   bspsyslodmodifier.cpp:111
namespace f4m_1428c8090 {
// Same code as 0x14019c020 (matched). Original name unknown.
void BSPSysLODModifier_CreateObject();

void CreateNS_BSPSysLODModifier_Create(void)
{
    BSPSysLODModifier_CreateObject();
    return;
}
}   // namespace f4m_1428c8090

// @f4 0x1428c80a0
// BSPSysLODModifier::`scalar deleting destructor'
namespace f4m_1428c80b0 {
struct MemoryManager;
class NiPSysModifier;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void NiPSysModifier_dtor(NiPSysModifier* modifier);

NiPSysModifier* BSPSysLODModifier_scalar_deleting_destructor(NiPSysModifier* modifier, uint32_t flags)
{
    NiPSysModifier_dtor(modifier);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, modifier, false);
    }
    return modifier;
}
}   // namespace f4m_1428c80b0
