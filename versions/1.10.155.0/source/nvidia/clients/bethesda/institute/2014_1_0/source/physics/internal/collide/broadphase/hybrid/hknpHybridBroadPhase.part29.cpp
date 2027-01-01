#include "f4_common.h"
#include <cstdint>
#include "hkPlanarPrelude.h"

// @f4 0x14179bff0
// hkArray<hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::Node const *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_14179c000 {
// src: PC_PDB_2019 0x140060630 (twin 0x14179c000)

struct hkMemoryAllocator_14179c000 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_14179c000 {
    uint64_t f;
};

template <typename T>
struct hkArray_14179c000 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14179c000*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14179c000<Elem_14179c000>;
}   // namespace f4m_14179c000

// @f4 0x14179c050
// hkArray<hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::Node const *,hkContainerTempAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_14179c060 {
// src: PC_PDB_2019 0x140060630 (twin 0x14179c060)

struct hkMemoryAllocator_14179c060 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem_14179c060 {
    uint64_t f;
};

template <typename T>
struct hkArray_14179c060 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14179c060*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14179c060<Elem_14179c060>;
}   // namespace f4m_14179c060

// @f4 0x14179c0b0
// hkArray<BuildWorkStruct,hkContainerTempAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_14179c0c0 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x14179c0c0)

struct hkMemoryAllocator_14179c0c0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem_14179c0c0 {
    uint64_t f[3];
};

template <typename T>
struct hkArray_14179c0c0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_14179c0c0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14179c0c0*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14179c0c0<Elem_14179c0c0>;
}   // namespace f4m_14179c0c0

// @f4 0x14179c110
// hkArray<TraverseHelper<unsigned int,unsigned int,hkAabb16>::LevelData,hkContainerTempAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_14179c120 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x14179c120)

struct hkMemoryAllocator_14179c120 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem_14179c120 {
    uint32_t f[5];
};

template <typename T>
struct hkArray_14179c120 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_14179c120() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14179c120*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14179c120<Elem_14179c120>;
}   // namespace f4m_14179c120

// @f4 0x14179c170
// hkArray<OptimizeStruct,hkContainerTempAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_14179c180 {
// src: PC_PDB_2019 0x140060630 (twin 0x14179c180)

struct hkMemoryAllocator_14179c180 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem_14179c180 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_14179c180 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14179c180*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14179c180<Elem_14179c180>;
}   // namespace f4m_14179c180

// @f4 0x14179c1d0
// hkArray<hkRadixSort::SortData32,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_14179c1e0 {
// src: PC_PDB_2019 0x140060630 (twin 0x14179c1e0)

struct hkMemoryAllocator_14179c1e0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_14179c1e0 {
    uint64_t f;
};

template <typename T>
struct hkArray_14179c1e0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14179c1e0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14179c1e0<Elem_14179c1e0>;
}   // namespace f4m_14179c1e0

// @f4 0x14179c230
// hkArray<UpdateWorkStruct,hkContainerTempAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_14179c240 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x14179c240)

struct hkMemoryAllocator_14179c240 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem_14179c240 {
    uint64_t f[3];
};

template <typename T>
struct hkArray_14179c240 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_14179c240() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14179c240*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14179c240<Elem_14179c240>;
}   // namespace f4m_14179c240

// @f4 0x14179c4a0
// hkArray<BuildWorkStruct,hkContainerTempAllocator>::expandOne   hkarray.h:351
namespace f4m_14179c4b0 {
// The static member hkContainerTempAllocator::s_alloc, declared as a placeholder global because the checker binds only placeholders.

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h,
// Common/Base/Container/hkContainerAllocators.h
// src: PC_PDB_2019 0x14179c4b0 (struct BuildWorkStruct & hkArray<struct BuildWorkStruct,struct hkContainerTempAllocator>::expandOne(void)); 0x1414d7200 (hkArrayUtil::_reserveMore)

struct BuildWorkStruct
{
    uint8_t unknown000[0x18];
};

class hkMemoryAllocator;

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    T& _expandOne(hkMemoryAllocator& alloc);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
    if (m_size == getCapacity())
    {
        hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
    }
    return m_data[m_size++];
}

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;

struct hkContainerTempAllocator
{
    hkMemoryAllocator& get(const void*) { return hkContainerTempAllocator_s_alloc; }
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    typedef Allocator AllocatorType;

    T& expandOne();
};

template <typename T, typename Allocator>
T& hkArray<T, Allocator>::expandOne()
{
    return hkArrayBase<T>::_expandOne(AllocatorType().get(this));
}

template BuildWorkStruct& hkArray<BuildWorkStruct, hkContainerTempAllocator>::expandOne();
}   // namespace f4m_14179c4b0
