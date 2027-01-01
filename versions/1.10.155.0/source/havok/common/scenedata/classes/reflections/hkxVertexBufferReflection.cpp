#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include <stdint.h>
#include <cstdint>

// @f4 0x141a97920
// finishLoadedObjecthkxVertexBufferVertexData   hkxvertexbufferreflection.cpp:78
namespace f4m_141a97930 {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkxVertexBufferVertexData_f() {
}
}   // namespace f4m_141a97930

// @f4 0x141a97930
// cleanupLoadedObjecthkxVertexBufferVertexData   hkxvertexbufferreflection.cpp:84
namespace f4m_141a97940 {
void hkxVertexBuffer_VertexData_dtor();

void cleanupLoadedObjecthkxVertexBufferVertexData_f(void)
{
    hkxVertexBuffer_VertexData_dtor();
    return;
}
}   // namespace f4m_141a97940

// @f4 0x141a97940
// finishLoadedObjecthkxVertexBuffer   hkxvertexbufferreflection.cpp:133
namespace f4m_141a97950 {
void hkxVertexBuffer_ctor(void* object);

void finishLoadedObjecthkxVertexBuffer_f(void* object)
{
    if (object != 0)
        hkxVertexBuffer_ctor(object);
}
}   // namespace f4m_141a97950

// @f4 0x141a97960
// cleanupLoadedObjecthkxVertexBuffer   hkxvertexbufferreflection.cpp:139
namespace f4m_141a97970 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkxVertexBuffer_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141a97970

// @f4 0x141a97970
// getVtablehkxVertexBuffer   hkxvertexbufferreflection.cpp:143
namespace f4m_141a97980 {
void hkxVertexBuffer_ctor(void*, int);

void* getVtablehkxVertexBuffer_f(void* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    struct { void* m0; uint8_t pad[0x88]; } tmp_o;
    void*& tmp = tmp_o.m0;
    hkxVertexBuffer_ctor(&tmp, 0);
    return tmp;
}
}   // namespace f4m_141a97980

// @f4 0x141a979c0
// hkxVertexBuffer::VertexData::~VertexData
namespace f4m_141a979d0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
    void* m10; // +0x10
    int m18; // +0x18
    int m1c; // +0x1c
    void* m20; // +0x20
    int m28; // +0x28
    int m2c; // +0x2c
    void* m30; // +0x30
    int m38; // +0x38
    int m3c; // +0x3c
    void* m40; // +0x40
    int m48; // +0x48
    int m4c; // +0x4c
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];

void hkxVertexBuffer_VertexData_dtor(Object* apArg1)
{
    int value = apArg1->m4c;
    apArg1->m48 = 0;
    if (value >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m40, value & 0x3fffffff);
    }
    apArg1->m40 = 0;
    apArg1->m4c = 0x80000000;
    int value2 = (&apArg1->m3c)[0];
    apArg1->m38 = 0;
    if (value2 >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m30, (value2 & 0x3fffffff) + (value2 & 0x3fffffff));
    }
    apArg1->m30 = 0;
    (&apArg1->m3c)[0] = 0x80000000;
    int value3 = apArg1->m2c;
    apArg1->m28 = 0;
    if (value3 >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m20, (value3 & 0x3fffffff) * 4);
    }
    apArg1->m20 = 0;
    apArg1->m2c = 0x80000000;
    int value4 = (&apArg1->m1c)[0];
    apArg1->m18 = 0;
    if (value4 >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m10, (value4 & 0x3fffffff) * 4);
    }
    apArg1->m10 = 0;
    (&apArg1->m1c)[0] = 0x80000000;
    int value5 = apArg1->mc;
    apArg1->m8 = 0;
    if (value5 >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m0, (value5 & 0x3fffffff) * 4);
    }
    apArg1->mc = 0x80000000;
    (&apArg1->m0)[0] = 0;
}
}   // namespace f4m_141a979d0

// @f4 0x141a97b10
// hkxVertexBuffer::VertexData::operator delete   hkxvertexbuffer.h:59
namespace f4m_141a97b20 {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct ThreadWorker_141a97b20
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t size);
};

struct ThreadContext_141a97b20
{
    uint8_t unk00[0x58];
    ThreadWorker_141a97b20* worker;            
};

void hkxVertexBuffer_VertexData_op_delete(void* object)
{
    if (object == 0)
        return;

    ThreadContext_141a97b20* context = (ThreadContext_141a97b20*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    ThreadWorker_141a97b20* worker = context->worker;
    worker->unk10(object, 0x68);
}
}   // namespace f4m_141a97b20

// @f4 0x141a97b50
// hkxVertexBuffer::VertexData::`scalar deleting destructor'
namespace f4m_141a97b60 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkxVertexBuffer_VertexData_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_141a97b60(void* self, uint32_t flags) {
    hkxVertexBuffer_VertexData_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x68);
    }
    return self;
}
}   // namespace f4m_141a97b60

// @f4 0x142ae9bd0
// `dynamic initializer for 'hkxVertexBufferClass''   hkxvertexbufferreflection.cpp:123
namespace f4m_142ae9be0 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;
struct hkClassInterface;

extern hkClass hkxVertexBufferClass_f;
extern const hkClass hkReferencedObjectClass_f;
extern const hkClassMember hkxVertexBuffer_Members;

hkClass* hkClass_ctor(hkClass* descriptor, const char* name, const hkClass* parent,
                       int32_t objectSize, const hkClassInterface* interfaces,
                       int32_t interfaceCount, const hkClassEnum* enums, int32_t enumCount,
                       const hkClassMember* members, int32_t memberCount, const void* defaults,
                       const hkCustomAttributes* attributes, uint32_t flags, int32_t version);

void init_hkxVertexBufferClass()
{
    hkClass_ctor(&hkxVertexBufferClass_f, "hkxVertexBuffer", &hkReferencedObjectClass_f,
                  0x88, 0, 0, 0, 0, &hkxVertexBuffer_Members, 2, 0, 0, 0, 1);
}
}   // namespace f4m_142ae9be0

// @f4 0x142ae9c40
// `dynamic initializer for 'hkxVertexBufferTypeInfo''   hkxvertexbufferreflection.cpp:165
namespace f4m_142ae9c50 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void* getVtablehkxVertexBuffer_f();
void finishLoadedObjecthkxVertexBuffer_f();
void cleanupLoadedObjecthkxVertexBuffer_f();

extern const char* hkxVertexBufferTypeInfo_f;
extern const char* DAT_145b0c308;
extern void (*DAT_145b0c310)();
extern void (*DAT_145b0c318)();
extern void* DAT_145b0c320;
extern uint64_t DAT_145b0c328;

void init_hkxVertexBufferTypeInfo()
{
    void* parent = getVtablehkxVertexBuffer_f();
    DAT_145b0c328 = 0x88;
    hkxVertexBufferTypeInfo_f = "hkxVertexBuffer";
    DAT_145b0c308 = "!hkxVertexBuffer";
    DAT_145b0c310 = finishLoadedObjecthkxVertexBuffer_f;
    DAT_145b0c318 = cleanupLoadedObjecthkxVertexBuffer_f;
    DAT_145b0c320 = parent;
}
}   // namespace f4m_142ae9c50

// @f4 0x142ae9ca0
// `dynamic initializer for 'hkxVertexBufferVertexDataClass''   hkxvertexbufferreflection.cpp:68
namespace f4m_142ae9cb0 {
extern unsigned char hkxVertexBuffer_VertexDataClass_Members[];
extern unsigned char hkxVertexBufferVertexDataClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkxVertexBufferVertexDataClass()
{
    hkClass_ctor(hkxVertexBufferVertexDataClass_f, "hkxVertexBufferVertexData", 0, 104, 0, 0, 0, 0, hkxVertexBuffer_VertexDataClass_Members, 11, 0, 0, 0, 2);
}
}   // namespace f4m_142ae9cb0
