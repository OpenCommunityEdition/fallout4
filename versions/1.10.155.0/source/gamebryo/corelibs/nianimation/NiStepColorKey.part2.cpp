#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include <string.h>

// @f4 0x141c50690
// NiStepColorKey::CreateFromStream   nistepcolorkey.cpp:112
namespace f4m_141c506a0 {
// The engine's heap.  src: modding community (MemoryManager)
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);

inline MemoryManager& GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

inline void* operator new[](size_t size) {
    return GetMemoryManager().Allocate(size, 0, false);
}

struct Owner;

#pragma pack(push, 4)
struct WeightSlot {
    WeightSlot() : weight(-1.0f), first(0), second(0) {}
    ~WeightSlot();

    float weight;
    void* first;
    void* second;
};
#pragma pack(pop)

void NiColorKey_LoadBinary(WeightSlot* slot, Owner* owner);

// Allocates count slots and binds each to the owner.
WeightSlot* NiStepColorKey_CreateFromStream(Owner* owner, uint32_t count) {
    WeightSlot* slots = new WeightSlot[count];
    for (uint32_t i = 0; i < count; ++i) {
        NiColorKey_LoadBinary(&slots[i], owner);
    }
    return slots;
}
}   // namespace f4m_141c506a0
