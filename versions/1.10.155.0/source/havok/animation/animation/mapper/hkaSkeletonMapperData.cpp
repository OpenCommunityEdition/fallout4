#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <windows.h>
#include <xmmintrin.h>
#include <cstdint>

// @f4 0x141988840
// hkaSkeletonMapperData::hkaSkeletonMapperData   hkaskeletonmapperdata.cpp:14
namespace f4m_141988850 {
// src: PC_PDB_2019 0x141988850
extern const __m128 DAT_143828650, DAT_143828480;
template<class T> struct hkRefPtr { T* ptr; hkRefPtr() : ptr(0) {} };
template<class T> struct hkArray { T* data; int size,capacity; hkArray() : data(0),size(0),capacity(0x80000000) {} };
struct hkQsTransformf {
    __m128 translation,rotation,scale;
    void setIdentity() { translation=_mm_setzero_ps(); rotation=DAT_143828650; scale=DAT_143828480; }
};
class hkaSkeleton;
class hkaSkeletonMapperData {
public:
    struct PartitionMappingRange;
    struct SimpleMapping;
    struct ChainMapping;
    hkRefPtr<const hkaSkeleton> skeletonA,skeletonB;
    hkArray<short> partitionMap;
    hkArray<PartitionMappingRange> simpleMappingPartitionRanges,chainMappingPartitionRanges;
    hkArray<SimpleMapping> simpleMappings;
    hkArray<ChainMapping> chainMappings;
    hkArray<short> unmappedBones;
    hkQsTransformf extractedMotionMapping;
    bool keepUnmappedLocal;
    int mappingType;
    hkaSkeletonMapperData();
};
hkaSkeletonMapperData::hkaSkeletonMapperData() : keepUnmappedLocal(true) {
    extractedMotionMapping.setIdentity();
}
}   // namespace f4m_141988850

// @f4 0x1419888e0
// hkaSkeletonMapperData::hkaSkeletonMapperData   hkaskeletonmapperdata.cpp:28
namespace f4m_1419888f0 {
// src: PC_PDB_2019 0x1419888f0  hkaSkeletonMapperData::hkaSkeletonMapperData(hkFinishLoadedObjectFlag f)
struct hkaSkeletonMapperData_ctor
{
    hkaSkeletonMapperData_ctor();
};

hkaSkeletonMapperData_ctor::hkaSkeletonMapperData_ctor()
{
}
}   // namespace f4m_1419888f0

// @f4 0x141988c40
// hkArray<hkaSkeletonMapperData::ChainMapping,hkContainerHeapAllocator>::~hkArray<hkaSkeletonMapperData::ChainMapping,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141988c50 {
// addr: 0x1400603a0
// src: reasoned name

class Allocator_1400603a0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator_1400603a0 hkContainerHeapAllocator_s_alloc;

struct Buffer_1400603a0 {
    void* data;
    uint32_t field08;
    int32_t count;
};


void hkArray_dtor(Buffer_1400603a0* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 0x70;
        Allocator_1400603a0* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141988c50

// @f4 0x141988ca0
// hkArray<hkaSkeletonMapperData::PartitionMappingRange,hkContainerHeapAllocator>::~hkArray<hkaSkeletonMapperData::PartitionMappingRange,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141988cb0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141988cb0)

struct hkMemoryAllocator_141988cb0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141988cb0 {
    uint64_t f;
};

template <typename T>
struct hkArray_141988cb0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141988cb0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141988cb0<Elem_141988cb0>;
}   // namespace f4m_141988cb0

// @f4 0x141988d00
// hkArray<hkaSkeletonMapperData::SimpleMapping,hkContainerHeapAllocator>::~hkArray<hkaSkeletonMapperData::SimpleMapping,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141988d10 {
// src: PC_PDB_2019 0x140060630 (twin 0x141988d10)

struct hkMemoryAllocator_141988d10 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141988d10 {
    uint64_t f[8];
};

template <typename T>
struct hkArray_141988d10 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141988d10*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141988d10<Elem_141988d10>;
}   // namespace f4m_141988d10

// @f4 0x141988d90
// hkArrayBase<hkaSkeletonMapperData::ChainMapping>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141988da0 {
// Havok's array base: storage, size and capacity with a "do not deallocate" flag; the allocator is passed
// to every operation that allocates or frees.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <class T>
    void _bufFree(T* p, int numElements) { bufFree(p, numElements * int(sizeof(T))); }
};

namespace hkArrayUtil
{
// Destroys n elements, last first.
template <class T>
__forceinline void destruct(T* ptr, int numElements)
{
    for (int i = numElements - 1; i >= 0; --i)
        ptr[i].~T();
}
}

template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
__forceinline void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

class hkaSkeletonMapperData
{
public:
    struct ChainMapping
    {
    public:
        void* unk00;
        void* unk08;
        void* unk10;
        void* unk18;
        void* unk20;
        void* unk28;
        void* unk30;
        void* unk38;
        void* unk40;
        void* unk48;
        void* unk50;
        void* unk58;
        void* unk60;
        void* unk68;
    };
};

// src: PC_PDB_2019 0x141988da0
template <>
void hkArrayBase<hkaSkeletonMapperData::ChainMapping>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<hkaSkeletonMapperData::ChainMapping>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141988da0

// @f4 0x141988df0
// hkArrayBase<hkaSkeletonMapperData::PartitionMappingRange>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141988e00 {
// addr: 0x141505ed0
// src: reasoned name

class Allocator_141505ed0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer_141505ed0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void hkArrayBase_clearAndDeallocate(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141988e00

// @f4 0x141988e50
// hkArrayBase<hkaSkeletonMapperData::SimpleMapping>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141988e60 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141988e60)

struct hkMemoryAllocator_141988e60 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141988e60 {
    uint64_t f[8];
};

template <typename T>
struct hkArrayBase_141988e60 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141988e60& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_141988e60<Elem_141988e60>;
}   // namespace f4m_141988e60

// @f4 0x141988ee0
// hkArray<hkaSkeletonMapperData::ChainMapping,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141988ef0 {
// addr: 0x1400603a0
// src: reasoned name

class Allocator_1400603a0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator_1400603a0 hkContainerHeapAllocator_s_alloc;

struct Buffer_1400603a0 {
    void* data;
    uint32_t field08;
    int32_t count;
};


void hkArray_clearAndDeallocate(Buffer_1400603a0* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 0x70;
        Allocator_1400603a0* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141988ef0

// @f4 0x141988f40
// hkArray<hkaSkeletonMapperData::PartitionMappingRange,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141988f50 {
// src: PC_PDB_2019 0x140060630 (twin 0x141988f50)

struct hkMemoryAllocator_141988f50 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141988f50 {
    uint64_t f;
};

template <typename T>
struct hkArray_141988f50 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141988f50*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141988f50<Elem_141988f50>;
}   // namespace f4m_141988f50

// @f4 0x141988fa0
// hkArray<hkaSkeletonMapperData::SimpleMapping,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141988fb0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141988fb0)

struct hkMemoryAllocator_141988fb0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141988fb0 {
    uint64_t f[8];
};

template <typename T>
struct hkArray_141988fb0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141988fb0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141988fb0<Elem_141988fb0>;
}   // namespace f4m_141988fb0
