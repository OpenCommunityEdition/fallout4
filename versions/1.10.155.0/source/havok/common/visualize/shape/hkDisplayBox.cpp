#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <xmmintrin.h>
#include <new>

// @f4 0x141aab240
// hkDisplayBox::hkDisplayBox   hkdisplaybox.cpp:14
namespace f4m_141aab250 {
extern void* DAT_142dd50d8;
extern void* DAT_142e068d0;
extern __m128 DAT_143828620;
extern __m128 DAT_143828630;
extern __m128 DAT_143828640;

union VtableSlot_141aab250
{
    void* base;
    void* derived;
};

struct DisplayBox_141aab250
{
    VtableSlot_141aab250 vtbl;
    uint32_t flags;
    uint8_t unk0c[4];
    uint64_t unk10;
    uint64_t unk18;
    __m128 vec20;
    __m128 vec30;
    __m128 vec40;
    __m128 vec50;
    uint32_t kind;
    uint8_t unk64[0xc];
    float extents[4];
};

DisplayBox_141aab250* hkDisplayBox_ctor(DisplayBox_141aab250* self, const float* extents)
{
    self->flags = 0xffff0001u;
    self->unk10 = 0;
    self->kind = 2;
    self->vtbl.base = &DAT_142dd50d8;
    void* derivedVtable = &DAT_142e068d0;
    self->vec20 = DAT_143828620;
    self->vec30 = DAT_143828630;
    (&self->vec40)[0] = DAT_143828640;
    self->vec50 = _mm_setzero_ps();
    self->vtbl.derived = derivedVtable;
    DisplayBox_141aab250* result = self;
    _mm_storeu_ps(self->extents, _mm_load_ps(extents));
    _mm_store_ps(self->extents, _mm_load_ps(extents));
    return result;
}
}   // namespace f4m_141aab250

// @f4 0x141aab2b0
// hkDisplayBox::hkDisplayBox   hkdisplaybox.cpp:20
namespace f4m_141aab2c0 {
// src: PC_PDB_2019 0x141aab2c0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

extern char DAT_142dd50d8[];
extern char DAT_142e068d0[];

extern __m128 DAT_143828620;
extern __m128 DAT_143828630;
extern __m128 DAT_143828640;

class hkDisplayBox
{
public:
    hkDisplayBox();

    void* vtable00;
    uint32_t unk08;   // 08
    uint8_t pad0C[0x4];
    uint64_t unk10;   // 10
    uint8_t pad18[0x8];
    __m128 unk20;   // 20
    __m128 unk30;   // 30
    __m128 unk40;   // 40
    __m128 unk50;   // 50
    uint32_t unk60;   // 60
    uint8_t pad64[0xc];
    struct { __m128 unk00; } m_halfExtents;   // 70 hkVector4f
};

hkDisplayBox::hkDisplayBox()
{
    unk08 = (uint32_t)0xffff0001;
    unk10 = 0;
    unk60 = (uint32_t)0x2;
    ((void**)this)[0] = (void*)DAT_142dd50d8;
    unk20 = DAT_143828620;
    unk30 = DAT_143828630;
    unk40 = DAT_143828640;
    unk50 = _mm_setzero_ps();
    m_halfExtents.unk00 = _mm_setzero_ps();
    ((void**)this)[0] = (void*)DAT_142e068d0;
}
}   // namespace f4m_141aab2c0

// @f4 0x141aab310
// hkDisplayBox::setParameters   hkdisplaybox.cpp:25
namespace f4m_141aab320 {
struct Matrix4_141aab320 {
    __m128 row0;   
    __m128 row1;   
    __m128 row2;   
    __m128 row3;   
};

struct Target_141aab320 {
    uint8_t unk00[0x20];       
    __m128 field20;            
    __m128 field30;            
    __m128 field40;            
    __m128 field50;            
    uint8_t unk60[0x10];       
    __m128 field70;            
};

void hkDisplayBox_setParameters(Target_141aab320* target, const __m128* value, const Matrix4_141aab320* matrix)
{
    target->field70 = *value;
    target->field20 = matrix->row0;
    target->field30 = matrix->row1;
    target->field40 = matrix->row2;
    target->field50 = matrix->row3;
}
}   // namespace f4m_141aab320

// @f4 0x141aabc40
// hkDisplayBox::operator delete   hkdisplaybox.h:17
namespace f4m_141aabc50 {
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

void hkDisplayBox_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141aabc50

// @f4 0x141aabc90
// hkDisplayBox::`scalar deleting destructor'
namespace f4m_141aabca0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkDisplayGeometry_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141aabca0(hkObj* self, uint32_t flags) {
    hkDisplayGeometry_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x80 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141aabca0
