#include "f4_common.h"
#include <emmintrin.h>
#include <new>

// @f4 0x141f2a7d0
// hkcdPlanarGeometryPolygonCollection::hkcdPlanarGeometryPolygonCollection   hkcdplanargeometrypolygoncollection.cpp:16
namespace f4m_141f2a7e0 {
extern uint8_t DAT_142ea1e08[];
extern void hkcdPlanarGeometryPrimitives_Collection_clear(void);

uint64_t * hkcdPlanarGeometryPolygonCollection_ctor(uint64_t *argument1)
{
  *(uint32_t *)(argument1 + 1) = 0xffff0001;
  *(uint32_t *)((int64_t)argument1 + 0x1c) = 0x80000000;
  argument1[2] = 0;
  *(uint32_t *)(argument1 + 3) = 0;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ea1e08);
  hkcdPlanarGeometryPrimitives_Collection_clear();
  return argument1;
}
}   // namespace f4m_141f2a7e0

// @f4 0x141f2a810
// hkcdPlanarGeometryPolygonCollection::hkcdPlanarGeometryPolygonCollection   hkcdplanargeometrypolygoncollection.cpp:25
namespace f4m_141f2a820 {
extern uint8_t DAT_142ea1e08[];
extern void hkcdPlanarGeometryPrimitives_Collection_copy(void);

uint64_t * hkcdPlanarGeometryPolygonCollection_ctor_2(uint64_t *argument1)
{
  *(uint32_t *)(argument1 + 1) = 0xffff0001;
  *(uint32_t *)((int64_t)argument1 + 0x1c) = 0x80000000;
  argument1[2] = 0;
  *(uint32_t *)(argument1 + 3) = 0;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ea1e08);
  hkcdPlanarGeometryPrimitives_Collection_copy();
  return argument1;
}
}   // namespace f4m_141f2a820

// @f4 0x141f2a850
// hkcdPlanarGeometryPolygonCollection::hkcdPlanarGeometryPolygonCollection   hkcdplanargeometrypolygoncollection.cpp:32
namespace f4m_141f2a860 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ea1e08[];

Object* hkcdPlanarGeometryPolygonCollection_ctor_3(Object* apArg1)
{
    apArg1->m0 = DAT_142ea1e08;
    return apArg1;
}
}   // namespace f4m_141f2a860

// @f4 0x141f2ad70
// hkcdPlanarGeometryPolygonCollection::`scalar deleting destructor'
namespace f4m_141f2ad80 {
// src: placeholder name hkcdPlanarGeometryPolygonCollection_scalar_deleting_destructor (scalar deleting destructor of an hkReferencedObject-derived class; shape from local disassembly)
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
struct hkDerivedStub_141f2ad80 {
    void *vtable; short pad8; unsigned short memSizeAndFlags;
    char *m_data; int m_size; int m_capacityAndFlags;
};
void *hkcdPlanarGeometryPolygonCollection_scalar_deleting_destructor(hkDerivedStub_141f2ad80 *self, unsigned int flags)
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
}   // namespace f4m_141f2ad80
