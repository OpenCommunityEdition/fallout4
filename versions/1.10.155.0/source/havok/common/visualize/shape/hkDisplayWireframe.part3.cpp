#include "f4_common.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>

// @f4 0x14192a520
// hkDisplayWireframe::~hkDisplayWireframe
namespace f4m_14192a530 {
class Object_14192a530 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Object_14192a530 hkContainerHeapAllocator_s_alloc;

void hkDisplayGeometry_dtor(void* object);

struct BufferOwner_14192a530 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    void* data;
    uint32_t unk74;
    int32_t count;
};

void hkDisplayWireframe_dtor(BufferOwner_14192a530* buffer)
{
    int32_t count = buffer->count;
    buffer->unk74 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 16;
        Object_14192a530* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
    hkDisplayGeometry_dtor(buffer);
}
}   // namespace f4m_14192a530

// @f4 0x14192a580
// hkDisplayWireframe::operator delete   hkdisplaywireframe.h:17
namespace f4m_14192a590 {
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

void hkDisplayWireframe_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_14192a590

// @f4 0x14192a670
// hkDisplayWireframe::buildGeometry   hkdisplaywireframe.h:21
namespace f4m_14192a680 {
// src: PC_PDB_2019 (hkDisplayWireframe), 128 bytes
class hkDisplayWireframe {
public:
    virtual void buildGeometry();
};

// The base display object draws no geometry.
// src: PC_PDB_2019 0x14192a680
void hkDisplayWireframe::buildGeometry()
{
}
}   // namespace f4m_14192a680
