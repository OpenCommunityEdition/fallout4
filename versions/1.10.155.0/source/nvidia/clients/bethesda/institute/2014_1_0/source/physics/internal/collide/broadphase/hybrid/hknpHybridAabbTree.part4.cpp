#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hknpSolverInfo.h"
#include <emmintrin.h>
#include <intrin.h>
#include <xmmintrin.h>
#include <cstdint>
#include "hkAabb16.h"
#include <stddef.h>
#include <stdint.h>
#include <new>
#include <type_traits>

// @f4 0x1419160d0
// hkArrayUtil::construct<OptimizeStruct<unsigned int,unsigned int,hkAabb16> >   hkarrayutil.inl:15
namespace f4m_1419160e0 {
void hkArrayUtil_construct()
{
}
}   // namespace f4m_1419160e0

// @f4 0x141916130
// hkArrayUtil::constructWithCopy<OptimizeStruct<unsigned int,unsigned int,hkAabb16> >   hkarrayutil.inl:33
namespace f4m_141916140 {
// src: PC_PDB_2019 0x141916140

namespace hkTrait
{
    template <int V>
    struct TraitBool
    {
    };
}

struct __declspec(align(16)) hkAabb16
{
    short m_min[3];
    short m_max[3];
};

template <typename A, typename B, typename C>
struct __declspec(align(16)) OptimizeStruct
{
    A m_a;
    B m_b;
    C m_c;
};

struct hkArrayUtil
{
    template <typename T>
    static void constructWithCopy(T* t, int n, T const& tcopy, hkTrait::TraitBool<0> formal);
};

// Copy the prototype into each constructed element, skipping a null destination.
template <typename T>
void hkArrayUtil::constructWithCopy(T* t, int n, T const& tcopy, hkTrait::TraitBool<0> formal)
{
    for (int64_t i = 0; i < n; ++i)
    {
        if (t)
        {
            *t = tcopy;
        }
        ++t;
    }
}

template void hkArrayUtil::constructWithCopy<OptimizeStruct<unsigned int, unsigned int, hkAabb16> >(
    OptimizeStruct<unsigned int, unsigned int, hkAabb16>* t, int n,
    OptimizeStruct<unsigned int, unsigned int, hkAabb16> const& tcopy, hkTrait::TraitBool<0> formal);
}   // namespace f4m_141916140

// @f4 0x141916160
// hkArrayUtil::destruct<OptimizeStruct<unsigned int,unsigned int,hkAabb16> >   hkarrayutil.inl:66
namespace f4m_141916170 {
void hkArrayUtil_destruct()
{
}
}   // namespace f4m_141916170

// @f4 0x1419161f0
// hkAddByteOffsetConst<OptimizeStruct<unsigned int,unsigned int,hkAabb16> >   hkbasetypes.h:57
namespace f4m_141916200 {
// hkAddByteOffsetConst_f: adds a byte offset to a buffer pointer.
char* hkAddByteOffsetConst_f(char* a, size_t b) {
    return a + b;
}
}   // namespace f4m_141916200

// @f4 0x141916a50
// hkArray<OptimizeStruct<unsigned int,unsigned int,hkAabb16>,hkContainerHeapAllocator>::~hkArray<OptimizeStruct<unsigned int,unsigned int,hkAabb16>,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141916a60 {
// src: PC_PDB_2019 0x140060630 (twin 0x141916a60)

struct hkMemoryAllocator_141916a60 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141916a60 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141916a60 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141916a60*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141916a60<Elem_141916a60>;
}   // namespace f4m_141916a60

// @f4 0x141916cd0
// hkInplaceArrayAligned16<OptimizeStruct<unsigned int,unsigned int,hkAabb16>,64,hkContainerHeapAllocator>::~hkInplaceArrayAligned16<OptimizeStruct<unsigned int,unsigned int,hkAabb16>,64,hkContainerHeapA   hkarray.h:433
namespace f4m_141916ce0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141916ce0)

struct hkMemoryAllocator_141916ce0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141916ce0 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141916ce0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141916ce0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141916ce0<Elem_141916ce0>;
}   // namespace f4m_141916ce0

// @f4 0x141917090
// hkArrayBase<OptimizeStruct<unsigned int,unsigned int,hkAabb16> >::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1419170a0 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x1419170a0)

struct hkMemoryAllocator_1419170a0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_1419170a0 {
    uint64_t f[4];
};

template <typename T>
struct hkArrayBase_1419170a0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_1419170a0& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_1419170a0<Elem_1419170a0>;
}   // namespace f4m_1419170a0

// @f4 0x1419172b0
// hkArrayBase<OptimizeStruct<unsigned int,unsigned int,hkAabb16> >::_pushBack   hkarray.inl:274
namespace f4m_1419172c0 {
// addr: 0x1418a6030
// src: reasoned from the exported symbol name and instruction flow

class hkMemoryAllocator;

struct hkArrayUtilBase_1418a6030 {};
struct hkArrayUtil : hkArrayUtilBase_1418a6030 {
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int elemSize);
};

struct Entry_1418a6030
{
    __m128 unk00;
    __m128 unk10;
};

struct EntryArray_1418a6030
{
    Entry_1418a6030* data;
    int32_t size;
    uint32_t sizeAndFlags;
};

void hkArrayBase_pushBack(EntryArray_1418a6030* array, hkMemoryAllocator& allocator, const Entry_1418a6030* entry)
{
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(allocator, array, 0x20);

    Entry_1418a6030* slot = array->data + array->size;
    if (slot != 0)
    {
        slot->unk00 = entry->unk00;
        slot->unk10 = entry->unk10;
    }

    ++array->size;
}
}   // namespace f4m_1419172c0

// @f4 0x141918600
// hkArray<OptimizeStruct<unsigned int,unsigned int,hkAabb16>,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141918610 {
// src: PC_PDB_2019 0x140060630 (twin 0x141918610)

struct hkMemoryAllocator_141918610 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141918610 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141918610 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141918610*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141918610<Elem_141918610>;
}   // namespace f4m_141918610

// @f4 0x141919390
// hkArray<OptimizeStruct<unsigned int,unsigned int,hkAabb16>,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_1419193a0 {
// addr: 0x1418a60a0
// src: reasoned from Havok hkArray pushBack of a 32-byte element

struct Entry_1418a60a0
{
    __m128 unk00;   
    __m128 unk10;   
};

struct EntryArray_1418a60a0
{
    Entry_1418a60a0* data;   
    int32_t size;            
    uint32_t capacity;       
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reserveMore(void*, void*, int);

void hkArray_pushBack_2(EntryArray_1418a60a0* array, const Entry_1418a60a0* entry)
{
    if (array->size == (int32_t)(array->capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 0x20);

    Entry_1418a60a0* slot = array->data + array->size;
    if (slot != 0)
    {
        slot->unk00 = entry->unk00;
        slot->unk10 = entry->unk10;
    }

    ++array->size;
}
}   // namespace f4m_1419193a0
