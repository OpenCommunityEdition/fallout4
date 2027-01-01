#include "f4_common.h"
#include <cstdint>
#include <stdint.h>
#include <windows.h>

// @f4 0x141ac0e70
// hkTrackerScanCalculator::createSnapshot   hktrackerscancalculator.cpp:16
namespace f4m_141ac0e80 {
struct Manager_141ac0e80
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
};

extern void* hkMemoryTracker_s_singleton;

void hkTrackerTypeInit_registerTypes(Manager_141ac0e80* manager);
uint64_t hkTrackerScanCalculator_createSnapshot(uint64_t arg1, uint64_t arg2, uint64_t arg3);

uint64_t hkTrackerScanCalculator_createSnapshot_2(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    hkTrackerTypeInit_registerTypes((*reinterpret_cast<Manager_141ac0e80**>(&hkMemoryTracker_s_singleton)));
    uint64_t result = hkTrackerScanCalculator_createSnapshot(arg1, arg2, arg3);
    if ((*reinterpret_cast<Manager_141ac0e80**>(&hkMemoryTracker_s_singleton)) != 0)
        (*reinterpret_cast<Manager_141ac0e80**>(&hkMemoryTracker_s_singleton))->unk38();
    return result;
}
}   // namespace f4m_141ac0e80

// @f4 0x141ac1620
// hkTrackerLayoutBlock::`scalar deleting destructor'
namespace f4m_141ac1630 {
class Allocator_141ac1630 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

class Destructor_141ac1630 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t flags);
};

struct ThreadState_141ac1630 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    Destructor_141ac1630* destructor;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct ValueBuffer_141ac1630 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* data;
    uint32_t unk28;
    int32_t count;
};

ValueBuffer_141ac1630* hkTrackerLayoutBlock_scalar_deleting_destructor(ValueBuffer_141ac1630* buffer, uint32_t flags)
{
    int32_t count = buffer->count;
    buffer->unk28 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        Allocator_141ac1630* allocator = reinterpret_cast<Allocator_141ac1630*>(&hkContainerHeapAllocator_s_alloc);
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);

    if (flags & 1)
    {
        void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        ThreadState_141ac1630* state = static_cast<ThreadState_141ac1630*>(tls);
        Destructor_141ac1630* destructor = state->destructor;
        destructor->unk10(buffer, 0x30);
    }
    return buffer;
}
}   // namespace f4m_141ac1630
