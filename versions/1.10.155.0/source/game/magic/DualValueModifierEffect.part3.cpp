#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x140c5cc70
// DualValueModifierEffect::Instantiate   dualvaluemodifiereffect.cpp:71
namespace f4m_140c5cc80 {
// DualValueModifierEffect_Instantiate: 173 bytes.
// Allocates a 0xb8-byte object through the memory manager, constructs it with
// the three given arguments, and returns it.  The allocation runs under the
// engine's 0x5c memory context.

extern __declspec(thread) int etMemContextS;

extern MemoryManager DAT_1438cc980;      // MemoryManager singleton
extern uint32_t DAT_1438cce00;           // MemoryManager::FlagsMemoryManager
extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* flags);
extern void* DualValueModifierEffect_ctor(void* object, void* owner, void* value, void* extra);

// Allocation context scope: stores the previous tag and restores it on exit.
struct AllocationTagScope
{
    int previous;

    AllocationTagScope(int tag)
    {
        previous = etMemContextS;
        etMemContextS = tag;
    }

    ~AllocationTagScope()
    {
        etMemContextS = previous;
    }
};

void* DualValueModifierEffect_Instantiate(void* owner, void* value, void* extra)
{
    AllocationTagScope scope(0x5c);

    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    void* memory = DAT_1438cc980.Allocate(0xb8, 0, false);
    if (memory) {
        memory = DualValueModifierEffect_ctor(memory, owner, value, extra);
    }

    return memory;
}
}   // namespace f4m_140c5cc80
