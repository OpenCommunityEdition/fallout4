#include "f4_common.h"
#include <algorithm>
#include <intrin.h>

// @f4 0x141f34780
// hkcdShape::hkcdShape   hkcdshape.cpp:19
namespace f4m_141f34790 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ea2060[];

Object* hkcdShape_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142ea2060;
    return apArg1;
}
}   // namespace f4m_141f34790

// @f4 0x141f34790
// hkEnum<enum hkcdShapeDispatchType::ShapeDispatchTypeEnum,unsigned char>::hkEnum<enum hkcdShapeDispatchType::ShapeDispatchTypeEnum,unsigned char>   hkbasetypes.h:749
namespace f4m_141f347a0 {
struct Obj_141f347a0
{
    void* hkEnum_ctor();
};

void* Obj_141f347a0::hkEnum_ctor()
{
    return this;
}
}   // namespace f4m_141f347a0

// @f4 0x141f347a0
// hkEnum<enum hkcdShapeInfoCodecType::ShapeInfoCodecTypeEnum,unsigned char>::hkEnum<enum hkcdShapeInfoCodecType::ShapeInfoCodecTypeEnum,unsigned char>   hkbasetypes.h:749
namespace f4m_141f347b0 {
struct Obj_141f347b0
{
    void* hkEnum_ctor_2();
};

void* Obj_141f347b0::hkEnum_ctor_2()
{
    return this;
}
}   // namespace f4m_141f347b0

// @f4 0x141f347b0
// hkEnum<enum hkcdShapeType::ShapeTypeEnum,unsigned char>::hkEnum<enum hkcdShapeType::ShapeTypeEnum,unsigned char>   hkbasetypes.h:749
namespace f4m_141f347c0 {
struct Obj_141f347c0
{
    void* hkEnum_ctor_3();
};

void* Obj_141f347c0::hkEnum_ctor_3()
{
    return this;
}
}   // namespace f4m_141f347c0

// @f4 0x141f347c0
// hkcdShape::~hkcdShape
namespace f4m_141f347d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* hkcdShape_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141f347d0

// @f4 0x141f347d0
// hkcdShape::operator delete   hkcdshape.h:113
namespace f4m_141f347e0 {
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

void hkcdShape_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141f347e0

// @f4 0x141f34820
// hkcdShape::`scalar deleting destructor'
namespace f4m_141f34830 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* DAT_142c4a7c0;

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

hkObj* target_141f34830(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141f34830
