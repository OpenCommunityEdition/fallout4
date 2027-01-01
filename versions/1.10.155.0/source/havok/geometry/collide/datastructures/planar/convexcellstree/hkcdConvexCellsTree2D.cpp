#include "f4_common.h"
#include <intrin.h>

// @f4 0x1420372c0
// hkInt64Vector4Impl::vec2x64_max   hksseint64vector4.inl:349
namespace f4m_1420372d0 {
// src: PC_PDB_2019 0x1420372d0

extern "C" __m128i hkInt64Vector4Impl_vec2x64_max(__m128i a, __m128i b)
{
    __m128i sa = _mm_shuffle_epi32(_mm_srai_epi32(a, 31), 0xf5);
    __m128i sb = _mm_shuffle_epi32(_mm_srai_epi32(b, 31), 0xf5);
    __m128i diff = _mm_sub_epi64(a, b);
    __m128i diffsign = _mm_xor_si128(sb, sa);
    __m128i sd = _mm_shuffle_epi32(_mm_srai_epi32(diff, 31), 0xf5);
    __m128i t0 = _mm_and_si128(b, sd);
    __m128i t1 = _mm_and_si128(b, sa);
    __m128i t2 = _mm_andnot_si128(sa, a);
    __m128i t3 = _mm_andnot_si128(sd, a);
    __m128i r0 = _mm_or_si128(t3, t0);
    __m128i r1 = _mm_or_si128(t2, t1);
    return _mm_or_si128(_mm_andnot_si128(diffsign, r0), _mm_and_si128(r1, diffsign));
}
}   // namespace f4m_1420372d0

// @f4 0x142037ac0
// hkcdConvexCellsTree<hkcdPlanarGeometryPolygonCollection::Polygon,hkHandle<unsigned int,0,hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>,hkcdPlanarGeometry>::hkcdConvexCellsTree<hkcdPlanar   hkcdconvexcellstree.inl:16
namespace f4m_142037ad0 {
typedef uint64_t code_t(...);
typedef void *LPVOID;

extern int hkMemoryRouter_s_memoryRouter;
extern uint64_t PTR_FUN_142e62670;
extern uint64_t PTR_FUN_142eae028;
extern "C" __declspec(dllimport) uint64_t TlsGetValue(...);
uint64_t * hkcdPlanarGeometry_ctor(uint64_t *a1,int64_t a2,int32_t a3,int64_t a4);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    int m8; // +0x8
};
static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = ((1 + oldVal) & 0xffff) | (oldVal & 0xffff0000);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}
static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if ((((&o->m8)[0] >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

uint64_t * hkcdConvexCellsTree_ctor(uint64_t *a1,int64_t a2)
{

  int64_t *pl2;
  LPVOID pv3;
  int64_t l4;
  int64_t *pl5;


  
  l4 = *(int64_t *)(a2 + 0x10);
  *(uint32_t *)(1 + a1) = 0xffff0001;
  *a1 = (uint64_t)(&PTR_FUN_142e62670);
  if ((l4 != 0)) {
    HkAddReference(((void *)l4));
  }
  a1[2] = l4;
  pl5 = (int64_t *)0x0;
  *a1 = (uint64_t)(&PTR_FUN_142eae028);
  *(3 + a1) = 0;
  HkAddReference((void *)a2);
  a1[4] = a2;
  pv3 = (LPVOID)(TlsGetValue(hkMemoryRouter_s_memoryRouter));
  l4 = (**(code_t **)(**(int64_t **)(0x58 + (int64_t)pv3) + 8)) (*(int64_t **)((int64_t)pv3 + 0x58),0x30);
  if (l4 != 0) {
    pl5 = (int64_t *)hkcdPlanarGeometry_ctor((uint64_t *)(l4),0,0,0);
  }
  pl2 = (int64_t *)a1[3];
  if (((pl2 != (int64_t *)0x0) && (pl2 != pl5))) {
    HkRemoveReference((void *)pl2);
  }
  a1[3] = (uint64_t)(pl5);
  return a1;
}
}   // namespace f4m_142037ad0

// @f4 0x142037bf0
// hkcdConvexCellsTree<hkcdPlanarGeometryPolygonCollection::Polygon,hkHandle<unsigned int,0,hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>,hkcdPlanarGeometry>::operator delete   hkcdconvexcellstree.h:28
namespace f4m_142037c00 {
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

void hkcdConvexCellsTree_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_142037c00

// @f4 0x142037c40
// hkcdConvexCellsTree2D::operator delete   hkcdconvexcellstree2d.h:21
namespace f4m_142037c50 {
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

void hkcdConvexCellsTree2D_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_142037c50

// @f4 0x142037c90
// hkcdConvexCellsTree<hkcdPlanarGeometryPolygonCollection::Polygon,hkHandle<unsigned int,0,hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>,hkcdPlanarGeometry>::`scalar deleting destructor'
namespace f4m_142037ca0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkcdConvexCellsTree_dtor(void* self);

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

hkObj* target_142037ca0(hkObj* self, uint32_t flags) {
    hkcdConvexCellsTree_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x28 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_142037ca0

// @f4 0x142037cf0
// hkcdConvexCellsTree2D::`scalar deleting destructor'
namespace f4m_142037d00 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkcdConvexCellsTree_dtor(void* self);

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

hkObj* target_142037d00(hkObj* self, uint32_t flags) {
    hkcdConvexCellsTree_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_142037d00
