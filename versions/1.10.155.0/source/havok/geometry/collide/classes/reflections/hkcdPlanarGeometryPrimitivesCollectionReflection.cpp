#include "f4_common.h"
#include <windows.h>
#include <new>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <cstdint>

// @f4 0x141de9940
// finishLoadedObjecthkcdPlanarGeometryPrimitivesCollection28   hkcdplanargeometryprimitivescollectionreflection.cpp:71
namespace f4m_141de9950 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e638a0;

void finishLoadedObjecthkcdPlanarGeometryPrimitivesCollection28_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e638a0;
    }
}
}   // namespace f4m_141de9950

// @f4 0x141de9960
// cleanupLoadedObjecthkcdPlanarGeometryPrimitivesCollection28   hkcdplanargeometryprimitivescollectionreflection.cpp:77
namespace f4m_141de9970 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkcdPlanarGeometryPrimitivesCollection28_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de9970

// @f4 0x141de9970
// getVtablehkcdPlanarGeometryPrimitivesCollection28   hkcdplanargeometryprimitivescollectionreflection.cpp:81
namespace f4m_141de9980 {
extern unsigned char DAT_142e638a0[];

void* getVtablehkcdPlanarGeometryPrimitivesCollection28_f()
{
    return DAT_142e638a0;
}
}   // namespace f4m_141de9980

// @f4 0x141de9980
// hkcdPlanarGeometryPrimitives::Collection<28>::Collection<28>   hkcdplanargeometryprimitivescollection.h:92
namespace f4m_141de9990 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e638a0[];

Object* hkcdPlanarGeometryPrimitives_Collection_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e638a0;
    return apArg1;
}
}   // namespace f4m_141de9990

// @f4 0x141de9990
// hkcdPlanarGeometryPrimitives::Collection<28>::~Collection<28>
namespace f4m_141de99a0 {
// addr: 0x1415d86a0
// src: reasoned from RTTI (hkBaseObject-derived array holder destructor)

class Allocator1415d86a0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator1415d86a0 hkContainerHeapAllocator_s_alloc;
extern const void* const DAT_142c4a7c0[];

struct IntBuffer1415d86a0 {
    const void* const* vtable;
    uint64_t unk08;
    void* data;
    uint32_t unk18;
    int32_t count;
};

void hkcdPlanarGeometryPrimitives_Collection_dtor(IntBuffer1415d86a0* buffer)
{
    int32_t count = buffer->count;
    buffer->unk18 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator1415d86a0* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
    buffer->vtable = DAT_142c4a7c0;
}
}   // namespace f4m_141de99a0

// @f4 0x141de99f0
// hkcdPlanarGeometryPrimitives::Collection<28>::`scalar deleting destructor'
namespace f4m_141de9a00 {
// src: placeholder name hkcdPlanarGeometryPrimitives_Collection_scalar_deleting_destructor (scalar deleting destructor of an hkReferencedObject-derived class; shape from local disassembly)
extern "C" __declspec(dllimport) void *__stdcall TlsGetValue(unsigned long index);
extern unsigned int hkMemoryRouter_s_memoryRouter;
struct hkMemoryAllocatorStub {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void bufFree(void *p, int numBytes);
};
struct hkContainerHeapAllocatorStub : hkMemoryAllocatorStub { };
extern hkContainerHeapAllocatorStub hkContainerHeapAllocator_s_alloc;
struct hkHeapStub { virtual void v0(); virtual void v1(); virtual void blockFree(void *p, int numBytes); };
struct hkRouterStub { char pad[0x58]; hkHeapStub *heap; };
class hkBaseObject { public: virtual ~hkBaseObject() {} };
struct hkDerivedStub_141de9a00 {
    void *vtable; short pad8; unsigned short memSizeAndFlags;
    char *m_data; int m_size; int m_capacityAndFlags;
};
void *hkcdPlanarGeometryPrimitives_Collection_scalar_deleting_destructor(hkDerivedStub_141de9a00 *self, unsigned int flags)
{
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0)
        static_cast<hkMemoryAllocatorStub &>(hkContainerHeapAllocator_s_alloc).bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * (int)sizeof(int));
    ::new (static_cast<void *>(self)) hkBaseObject();
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
    if (flags & 1) {
        int size = self->memSizeAndFlags == 0xffff ? 0xd90 : self->memSizeAndFlags;
        ((hkRouterStub *)TlsGetValue(hkMemoryRouter_s_memoryRouter))->heap->blockFree(self, size);
    }
    return self;
}
}   // namespace f4m_141de9a00

// @f4 0x142b01940
// `dynamic initializer for 'hkcdPlanarGeometryPrimitivesCollection28Class''   hkcdplanargeometryprimitivescollectionreflection.cpp:65
namespace f4m_142b01950 {
extern unsigned char hkcdPlanarGeometryPrimitives_Collection_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkcdPlanarGeometryPrimitivesCollection28Class_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkcdPlanarGeometryPrimitivesCollection28Class()
{
    hkClass_ctor(hkcdPlanarGeometryPrimitivesCollection28Class_f, "hkcdPlanarGeometryPrimitivesCollection28", hkReferencedObjectClass_f, 3472, 0, 0, 0, 0, hkcdPlanarGeometryPrimitives_Collection_Members, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142b01950

// @f4 0x142b019b0
// `dynamic initializer for 'hkcdPlanarGeometryPrimitivesCollection28TypeInfo''   hkcdplanargeometryprimitivescollectionreflection.cpp:103
namespace f4m_142b019c0 {
extern const void* hkcdPlanarGeometryPrimitivesCollection28TypeInfo_f;
extern const void* DAT_14656ac18;
extern void (*DAT_14656ac20)();
extern void (*DAT_14656ac28)();
extern void* DAT_14656ac30;
extern unsigned __int64 DAT_14656ac38;
extern char DAT_142e638c0[];
extern char DAT_142e638f0[];
void* getVtablehkcdPlanarGeometryPrimitivesCollection28_f();
void finishLoadedObjecthkcdPlanarGeometryPrimitivesCollection28_f();
void cleanupLoadedObjecthkcdPlanarGeometryPrimitivesCollection28_f();

void init_hkcdPlanarGeometryPrimitivesCollection28TypeInfo()
{
	void* pResult = getVtablehkcdPlanarGeometryPrimitivesCollection28_f();
	hkcdPlanarGeometryPrimitivesCollection28TypeInfo_f = DAT_142e638c0;
	DAT_14656ac18 = DAT_142e638f0;
	DAT_14656ac20 = finishLoadedObjecthkcdPlanarGeometryPrimitivesCollection28_f;
	DAT_14656ac28 = cleanupLoadedObjecthkcdPlanarGeometryPrimitivesCollection28_f;
	DAT_14656ac30 = pResult;
	DAT_14656ac38 = 0xd90;
}
}   // namespace f4m_142b019c0
