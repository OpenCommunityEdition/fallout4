#include "f4_common.h"
#include "hkAabb16.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>

// @f4 0x14176a6c0
// hknpNullShapeTagCodec::hknpNullShapeTagCodec   hknpnullshapetagcodec.cpp:14
namespace f4m_14176a6d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};

extern unsigned char DAT_142dc4808[];

Object* hknpNullShapeTagCodec_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m10 = 0;
    apArg1->m0 = DAT_142dc4808;
    return apArg1;
}
}   // namespace f4m_14176a6d0

// @f4 0x14176a6e0
// hknpNullShapeTagCodec::decode   hknpnullshapetagcodec.cpp:21
namespace f4m_14176a6f0 {
class hkBaseObject {
public:
    virtual void hknpNullShapeTagCodec_decode();
};

// src: PC_PDB_2019 0x14176a6f0
void hkBaseObject::hknpNullShapeTagCodec_decode() {}
}   // namespace f4m_14176a6f0

// @f4 0x14176a6f0
// hkEnum<enum hknpShapeTagCodec::Type,unsigned char>::hkEnum<enum hknpShapeTagCodec::Type,unsigned char>   hkbasetypes.h:753
namespace f4m_14176a700 {
struct Obj_14176a700 { unsigned char f; Obj_14176a700(int e); };
Obj_14176a700::Obj_14176a700(int e) { f = (unsigned char)e; }
}   // namespace f4m_14176a700

// @f4 0x14176a700
// hknpShapeTagCodec::hknpShapeTagCodec   hknpshapetagcodec.h:44
namespace f4m_14176a710 {
// src: PC_PDB_2019 0x14176a710 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkReferencedObject
{
public:
    hkReferencedObject() : unk08((uint32_t)0xffff0001) {}
    virtual ~hkReferencedObject();

    uint32_t unk08;   // 08
    uint8_t pad0C[0x4];
};

struct hkEnum_enum_hknpShapeTagCodec_Type_unsigned_char
{
    hkEnum_enum_hknpShapeTagCodec_Type_unsigned_char(uint8_t aunk00) : unk00(aunk00) {}

    uint8_t unk00;   // 00
    uint8_t pad01[0x7];
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    enum Type {};
    hknpShapeTagCodec(hknpShapeTagCodec::Type);

    hkEnum_enum_hknpShapeTagCodec_Type_unsigned_char m_type;   // 10 hkEnum<enum hknpShapeTagCodec::Type,unsigned char>
};

hknpShapeTagCodec::hknpShapeTagCodec(hknpShapeTagCodec::Type type)
    : m_type((uint8_t)type)
{
}
}   // namespace f4m_14176a710

// @f4 0x14176a720
// hknpNullShapeTagCodec::~hknpNullShapeTagCodec
namespace f4m_14176a730 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* hknpNullShapeTagCodec_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_14176a730

// @f4 0x14176a730
// hknpShapeTagCodec::~hknpShapeTagCodec
namespace f4m_14176a740 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* hknpShapeTagCodec_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_14176a740

// @f4 0x14176a740
// hknpNullShapeTagCodec::operator delete   hknpnullshapetagcodec.h:22
namespace f4m_14176a750 {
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

void hknpNullShapeTagCodec_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_14176a750

// @f4 0x14176a790
// hknpShapeTagCodec::operator delete   hknpshapetagcodec.h:41
namespace f4m_14176a7a0 {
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

void hknpShapeTagCodec_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_14176a7a0

// @f4 0x14176a7e0
// hknpNullShapeTagCodec::`scalar deleting destructor'
namespace f4m_14176a7f0 {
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

hkObj* target_14176a7f0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_14176a7f0

// @f4 0x14176a840
// hknpShapeTagCodec::`scalar deleting destructor'
namespace f4m_14176a850 {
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

hkObj* target_14176a850(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_14176a850
