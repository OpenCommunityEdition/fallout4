#include "f4_common.h"
#include <stdint.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <intrin.h>
#include <atomic>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <windows.h>
#include <cstdint>
#include <new>

// @f4 0x14175fed0
// hkAlignedAllocate<hknpMotion>   hkmemoryrouter.h:304
namespace f4m_14175fee0 {
extern int hkMemoryRouter_s_memoryRouter;

void hkMemoryRouter_alignedAlloc(void* threadData, int shiftedIndex, int value);

void hkAlignedAllocate_f(int value, int index)
{
    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int shiftedIndex = index << 7;
    return hkMemoryRouter_alignedAlloc(*(void**)((char*)tls + 0x58), shiftedIndex, value);
}
}   // namespace f4m_14175fee0

// @f4 0x14175ff10
// hkAlignedDeallocate<hknpMotion>   hkmemoryrouter.h:312
namespace f4m_14175ff20 {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkMemoryRouter_alignedFree(uint64_t, uint64_t);

void hkAlignedDeallocate_f(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  hkMemoryRouter_alignedFree((uint64_t)(*(uint64_t *)(value1 + 0x58)), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_14175ff20

// @f4 0x141760380
// hkArray<hknpMotion,hkContainerHeapAllocator>::~hkArray<hknpMotion,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141760390 {
// src: PC_PDB_2019 0x140060630 (twin 0x141760390)

struct hkMemoryAllocator_141760390 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141760390 {
    uint64_t f[16];
};

template <typename T>
struct hkArray_141760390 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141760390*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141760390<Elem_141760390>;
}   // namespace f4m_141760390

// @f4 0x1417606d0
// hkArrayBase<hknpMotion>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1417606e0 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x1417606e0)

struct hkMemoryAllocator_1417606e0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_1417606e0 {
    uint64_t f[16];
};

template <typename T>
struct hkArrayBase_1417606e0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_1417606e0& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_1417606e0<Elem_1417606e0>;
}   // namespace f4m_1417606e0

// @f4 0x141760a80
// hkArray<hknpMotion,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141760a90 {
// src: PC_PDB_2019 0x140060630 (twin 0x141760a90)

struct hkMemoryAllocator_141760a90 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141760a90 {
    uint64_t f[16];
};

template <typename T>
struct hkArray_141760a90 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141760a90*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141760a90<Elem_141760a90>;
}   // namespace f4m_141760a90
