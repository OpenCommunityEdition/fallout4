#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <stdint.h>
#include <intrin.h>
#include <cstdint>

// @f4 0x141e128c0
// hkaDefaultAnimatedReferenceFrame::~hkaDefaultAnimatedReferenceFrame
namespace f4m_141e128d0 {
class Allocator;

class Allocator_141e128d0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;
extern const void* const DAT_142c4a7c0[];

struct Object_141e128d0 {
    const void* const* vtable;       
    uint64_t unk08;                  
    uint64_t unk10;                  
    uint64_t unk18;                  
    uint64_t unk20;                  
    uint64_t unk28;                  
    uint64_t unk30;                  
    uint64_t unk38;                  
    uint64_t unk40;                  
    void* items;                     
    uint32_t unk50;                  
    int32_t count;                   
};

void hkaDefaultAnimatedReferenceFrame_dtor(Object_141e128d0* buffer)
{
    int32_t count = buffer->count;
    buffer->unk50 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 16;
        Allocator_141e128d0* allocator = reinterpret_cast<Allocator_141e128d0*>(&hkContainerHeapAllocator_s_alloc);
        allocator->unk20(buffer->items, bytes);
    }
    buffer->items = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
    buffer->vtable = DAT_142c4a7c0;
}
}   // namespace f4m_141e128d0

// @f4 0x141e12980
// hkaDefaultAnimatedReferenceFrame::operator delete   hkadefaultanimatedreferenceframe.h:27
namespace f4m_141e12990 {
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

void hkaDefaultAnimatedReferenceFrame_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141e12990
