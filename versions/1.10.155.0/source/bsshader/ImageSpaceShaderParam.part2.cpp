#include "f4_common.h"


// @f4 0x14282caa0
// NiTNewInterface<NiPointer<NiTexture> >::Allocate   nitcollection.h:40
namespace f4m_14282cab0 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void MemoryManager_UpdateInitState(void* allocator, int* state);
void* MemoryManager_Allocate(void* allocator, size_t size, uint32_t alignment, bool flag);

inline void* operator new[](size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

inline void operator delete[](void*)
{
}

struct Slot
{
    uint64_t value;
    Slot() : value(0) {}
    ~Slot() {}
};

// Allocates and zero-initialises an array of slots.
Slot* NiTNewInterface_Allocate(uint32_t count)
{
    return new Slot[count];
}
}   // namespace f4m_14282cab0
