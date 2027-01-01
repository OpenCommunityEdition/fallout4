#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <windows.h>
#include <stdint.h>
#include <emmintrin.h>

// @f4 0x141802e50
// hknpGlobals::~hknpGlobals
namespace f4m_141802e60 {
class Allocator_141802e60 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];
extern void* DAT_142c4a7c0;

struct PairBuffer_141802e60 {
    const void* const* vtable;
    uint8_t unk08[0xf8];
    void* data;
    uint32_t unk108;
    int32_t count;
};

void hknpGlobals_dtor(PairBuffer_141802e60* buffer)
{
    int32_t count = buffer->count;
    buffer->unk108 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 16;
        Allocator_141802e60* allocator = reinterpret_cast<Allocator_141802e60*>(hkContainerHeapAllocator_s_alloc);
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
    buffer->vtable = reinterpret_cast<const void* const*>(&DAT_142c4a7c0);
}
}   // namespace f4m_141802e60

// @f4 0x141802ec0
// hknpGlobals::operator new   hknpglobals.h:34
namespace f4m_141802ed0 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hknpGlobals_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141802ed0

// @f4 0x141802ef0
// hknpGlobals::operator delete   hknpglobals.h:34
namespace f4m_141802f00 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hknpGlobals_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141802f00
