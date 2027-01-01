#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include <stdint.h>
#include <cstdint>

// @f4 0x141a97730
// hkxIndexBuffer::staticClass   hkxindexbufferreflection.cpp:83
namespace f4m_141a97740 {
extern unsigned char hkxIndexBufferClass_f[];

void* hkxIndexBuffer_staticClass()
{
    return hkxIndexBufferClass_f;
}
}   // namespace f4m_141a97740

// @f4 0x141a97740
// finishLoadedObjecthkxIndexBuffer   hkxindexbufferreflection.cpp:90
namespace f4m_141a97750 {
extern uint8_t DAT_142e03db8;

void finishLoadedObjecthkxIndexBuffer_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e03db8;
    }
}
}   // namespace f4m_141a97750

// @f4 0x141a97760
// cleanupLoadedObjecthkxIndexBuffer   hkxindexbufferreflection.cpp:96
namespace f4m_141a97770 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkxIndexBuffer_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141a97770

// @f4 0x141a97770
// getVtablehkxIndexBuffer   hkxindexbufferreflection.cpp:100
namespace f4m_141a97780 {
extern unsigned char DAT_142e03db8[];

void* getVtablehkxIndexBuffer_f()
{
    return DAT_142e03db8;
}
}   // namespace f4m_141a97780

// @f4 0x141a97780
// hkEnum<enum hkxIndexBuffer::IndexType,signed char>::hkEnum<enum hkxIndexBuffer::IndexType,signed char>   hkbasetypes.h:749
namespace f4m_141a97790 {
// src: PC_PDB_2019 0x141a97790  hkEnum<hkxIndexBuffer::IndexType,signed char>::hkEnum<hkxIndexBuffer::IndexType,signed char>()
struct hkEnum_ctor
{
    hkEnum_ctor();
};

hkEnum_ctor::hkEnum_ctor()
{
}
}   // namespace f4m_141a97790

// @f4 0x141a97790
// hkxIndexBuffer::hkxIndexBuffer   hkxindexbuffer.h:30
namespace f4m_141a977a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e03db8[];

Object* hkxIndexBuffer_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e03db8;
    return apArg1;
}
}   // namespace f4m_141a977a0

// @f4 0x141a97850
// hkxIndexBuffer::operator delete   hkxindexbuffer.h:26
namespace f4m_141a97860 {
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

void hkxIndexBuffer_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141a97860

// @f4 0x141a978a0
// hkxIndexBuffer::`scalar deleting destructor'
namespace f4m_141a978b0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkxIndexBuffer_dtor(void* self);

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

hkObj* target_141a978b0(hkObj* self, uint32_t flags) {
    hkxIndexBuffer_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x40 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141a978b0

// @f4 0x142ae9af0
// `dynamic initializer for 'hkxIndexBufferClass''   hkxindexbufferreflection.cpp:80
namespace f4m_142ae9b00 {
extern unsigned char hkxIndexBufferEnums[];
extern unsigned char hkxIndexBufferClass_Members_f[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkxIndexBufferClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkxIndexBufferClass()
{
    hkClass_ctor(hkxIndexBufferClass_f, "hkxIndexBuffer", hkReferencedObjectClass_f, 64, 0, 0, hkxIndexBufferEnums, 1, hkxIndexBufferClass_Members_f, 5, 0, 0, 0, 1);
}
}   // namespace f4m_142ae9b00

// @f4 0x142ae9b60
// `dynamic initializer for 'hkxIndexBufferClass_Members''   hkxindexbufferreflection.cpp:59
namespace f4m_142ae9b70 {
extern uint64_t hkxIndexBufferIndexTypeEnum;
extern uint64_t DAT_143840070;

void init_hkxIndexBufferClass_Members()
{
    DAT_143840070 = hkxIndexBufferIndexTypeEnum;
}
}   // namespace f4m_142ae9b70

// @f4 0x142ae9b70
// `dynamic initializer for 'hkxIndexBufferTypeInfo''   hkxindexbufferreflection.cpp:122
namespace f4m_142ae9b80 {
extern const char* hkxIndexBufferTypeInfo_f;
extern const char* DAT_145b0c238;
extern void* DAT_145b0c240;
extern void* DAT_145b0c248;
extern void* DAT_145b0c250;
extern unsigned __int64 DAT_145b0c258;
void* getVtablehkxIndexBuffer_f();
void finishLoadedObjecthkxIndexBuffer_f(void* apObject);
void cleanupLoadedObjecthkxIndexBuffer_f(void* apObject);

void init_hkxIndexBufferTypeInfo()
{
	void* pType = getVtablehkxIndexBuffer_f();
	hkxIndexBufferTypeInfo_f = "hkxIndexBuffer";
	DAT_145b0c238 = "!hkxIndexBuffer";
	DAT_145b0c240 = finishLoadedObjecthkxIndexBuffer_f;
	DAT_145b0c248 = cleanupLoadedObjecthkxIndexBuffer_f;
	DAT_145b0c250 = pType;
	DAT_145b0c258 = 0x40;
}
}   // namespace f4m_142ae9b80
