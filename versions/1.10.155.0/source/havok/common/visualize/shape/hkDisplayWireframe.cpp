#include "f4_common.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>

// @f4 0x14192a490
// hkDisplayWireframe::hkDisplayWireframe   hkdisplaywireframe.cpp:13
namespace f4m_14192a4a0 {
// addr: 0x14192a4a0
// src: reasoned constructor sequence

extern void* DAT_142dd50d8[];
extern void* DAT_142dd5300[];
extern "C" const __m128 DAT_143828620;
extern "C" const __m128 DAT_143828630;
extern "C" const __m128 DAT_143828640;

struct DisplayWireframe_14192a4a0
{
    void* vtbl;
    int32_t f08;
    void* f10;
    char pad18[8];
    __m128 f20;
    __m128 f30;
    __m128 f40;
    __m128 f50;
    int32_t f60;
    char pad64[12];
    void* f70;
    int32_t f78;
    int32_t f7c;
};

DisplayWireframe_14192a4a0* hkDisplayWireframe_ctor(DisplayWireframe_14192a4a0* self)
{
    self->f08 = 0xffff0001;
    self->f60 = 12;
    self->f10 = 0;
    self->vtbl = DAT_142dd50d8;
    __m128* p = &self->f20;
    p[0] = DAT_143828620;
    p[1] = DAT_143828630;
    p[2] = DAT_143828640;
    p[3] = _mm_setzero_ps();
    self->vtbl = DAT_142dd5300;
    int32_t* a = &self->f78;
    self->f70 = 0;
    a[0] = 0;
    a[1] = 0x80000000;
    self->f10 = 0;
    return self;
}
}   // namespace f4m_14192a4a0

// @f4 0x14192a500
// hkDisplayWireframe::getWireframeGeometry   hkdisplaywireframe.cpp:18
namespace f4m_14192a510 {
struct Object;

struct Object
{
    uint8_t pad0[0x70];
    void* m70; // +0x70
    int m78; // +0x78
};

void hkArrayBase_append(void*, void*, void*, int);

void hkDisplayWireframe_getWireframeGeometry(Object* apArg1, void* apArg2, void* apArg3)
{
    hkArrayBase_append(apArg2, apArg3, apArg1->m70, apArg1->m78);
}
}   // namespace f4m_14192a510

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

// @f4 0x14192a5d0
// hkDisplayWireframe::`scalar deleting destructor'
namespace f4m_14192a5e0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0xa];
    unsigned short ma; // +0xa
    uint8_t padc[0x64];
    void* m70; // +0x70
    int m78; // +0x78
    int m7c; // +0x7c
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

struct Object3
{
    uint8_t pad0[0x58];
    Object4* m58; // +0x58
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(Object*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkDisplayGeometry_dtor(Object*);
extern "C" __declspec(dllimport) Object3* __stdcall TlsGetValue(int);

Object* hkDisplayWireframe_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    int value = apArg1->m7c;
    apArg1->m78 = 0;
    if (value >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m70, (value & 0x3fffffff) * 0x10);
    }
    apArg1->m70 = 0;
    apArg1->m7c = 0x80000000;
    hkDisplayGeometry_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        int value4 = 0x80;
        if (apArg1->ma != 0xffff)
        {
            value4 = apArg1->ma;
        }
        Object3* result3 = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result3->m58->vf2(apArg1, value4);
    }
    return apArg1;
}
}   // namespace f4m_14192a5e0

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
