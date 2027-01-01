#include "f4_common.h"
#include <cstdint>
#include <stdint.h>
#include <windows.h>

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
