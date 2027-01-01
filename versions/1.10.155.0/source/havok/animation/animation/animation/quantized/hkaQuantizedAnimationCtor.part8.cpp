#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <cstdint>
#include <new>

// @f4 0x141faa6e0
// hkMemoryAllocator::_bufAlloc<hkaQuantizedAnimation::TrackCompressionParams>   hkmemoryallocator.h:187
namespace f4m_141faa6f0 {
class hkMemoryAllocator {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void* bufAlloc(int& reqNumBytesInOut);   // src: reasoned (slot 3)

    template <class T> T* _bufAlloc(int& numElemsInOut);
};

class hkaQuantizedAnimation {
public:
    struct TrackCompressionParams {
        char d[16];   // src: reasoned
    };
};

// src: PC_PDB_2019 0x14193b610
template <class T>
T* hkMemoryAllocator::_bufAlloc(int& numElemsInOut)
{
    int numBytes = numElemsInOut * (int)sizeof(T);
    T* p = (T*)bufAlloc(numBytes);
    numElemsInOut = numBytes / (int)sizeof(T);
    return p;
}

template hkaQuantizedAnimation::TrackCompressionParams* hkMemoryAllocator::_bufAlloc<hkaQuantizedAnimation::TrackCompressionParams>(int&);
}   // namespace f4m_141faa6f0

// @f4 0x141faa730
// hkArrayUtil::construct<hkaQuantizedAnimation::TrackCompressionParams>   hkarrayutil.inl:15
namespace f4m_141faa740 {
struct Item16_141faa740
{
    uint8_t unk00[0x10];
};

void hkaQuantizedAnimation_TrackCompressionParams_ctor(Item16_141faa740* item);

void hkArrayUtil_construct(Item16_141faa740* items, int count)
{
    if (count <= 0)
        return;

    uint64_t remaining = (uint32_t)count;
    Item16_141faa740* current = items;
    do
    {
        if (current != 0)
            hkaQuantizedAnimation_TrackCompressionParams_ctor(current);
        current = (Item16_141faa740*)((uint8_t*)current + 0x10);
        --remaining;
    } while (remaining != 0);
}
}   // namespace f4m_141faa740

// @f4 0x141faae20
// hkArray<hkaQuantizedAnimation::TrackCompressionParams,hkContainerHeapAllocator>::~hkArray<hkaQuantizedAnimation::TrackCompressionParams,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141faae30 {
// src: PC_PDB_2019 0x140060630 (twin 0x141faae30)

struct hkMemoryAllocator_141faae30 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141faae30 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_141faae30 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141faae30*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141faae30<Elem_141faae30>;
}   // namespace f4m_141faae30

// @f4 0x141fab140
// hkArrayBase<hkaQuantizedAnimation::TrackCompressionParams>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141fab150 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141fab150)

struct hkMemoryAllocator_141fab150 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141fab150 {
    uint64_t f[2];
};

template <typename T>
struct hkArrayBase_141fab150 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141fab150& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_141fab150<Elem_141fab150>;
}   // namespace f4m_141fab150

// @f4 0x141fab1a0
// hkArrayBase<hkaQuantizedAnimationBuilder::DynamicRotation>::_pushBack   hkarray.inl:274
namespace f4m_141fab1b0 {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h and hkArrayUtil.inl
// src: PC_PDB_2019 0x1414e11e0 (the real name: void hkArrayBase<struct hknpMotionId>::hkArrayBase_pushBack(class hkMemoryAllocator &,struct hknpMotionId const &)); 0x1414d7200 (hkArrayUtil::_reserveMore)

struct hknpMotionId
{
    uint8_t unknown000[0x4];
};

class hkMemoryAllocator;

namespace hkTrait
{
    struct TypeIsClass
    {
    };
}

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);

    template <typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy, hkTrait::TypeIsClass)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T(tcopy);
        }
    }
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    void hkArrayBase_pushBack(hkMemoryAllocator& alloc, const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// hkArrayBase<T>::_pushBack (src: PC_PDB_2019 0x1414e11e0); f4check binds no target at this address under the map's name, so the function keeps its placeholder.
template <typename T>
void hkArrayBase<T>::hkArrayBase_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
    {
        hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
    }
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t, hkTrait::TypeIsClass());
    m_size++;
}

template void hkArrayBase<hknpMotionId>::hkArrayBase_pushBack(hkMemoryAllocator& alloc, const hknpMotionId& t);
}   // namespace f4m_141fab1b0

// @f4 0x141fab200
// hkArrayBase<hkaQuantizedAnimationBuilder::DynamicScalar>::_pushBack   hkarray.inl:274
namespace f4m_141fab210 {
struct hkMemoryAllocator;

namespace hkaQuantizedAnimationBuilder
{
    struct DynamicScalar
    {
        __m128 m_range[2];
        uint16_t m_trackElement;
        uint16_t m_boneElement;
    };
}

template <class T>
class hkArrayBase
{
public:
    void _pushBack(hkMemoryAllocator& alloc, const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& alloc, void* array, int elementSize);

// src: PC_PDB_2019 0x141fab210
void hkArrayBase<hkaQuantizedAnimationBuilder::DynamicScalar>::_pushBack(hkMemoryAllocator& alloc, const hkaQuantizedAnimationBuilder::DynamicScalar& t)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(alloc, this, 0x30);
    }

    hkaQuantizedAnimationBuilder::DynamicScalar* slot = m_data + m_size;
    if (slot != 0)
    {
        slot->m_range[0] = t.m_range[0];
        slot->m_range[1] = t.m_range[1];
        __m128 value = _mm_load_ps((const float*)((const uint8_t*)&t + 0x20));
        _mm_store_ps((float*)((uint8_t*)slot + 0x20), value);
    }

    ++m_size;
}
}   // namespace f4m_141fab210

// @f4 0x141fab270
// hkArrayBase<hkaQuantizedAnimationBuilder::StaticRotation>::_pushBack   hkarray.inl:274
namespace f4m_141fab280 {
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

void hkArrayBase_pushBack_2(EntryArray_1418a6030* array, hkMemoryAllocator& allocator, const Entry_1418a6030* entry)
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
}   // namespace f4m_141fab280

// @f4 0x141fab2d0
// hkArrayBase<hkaQuantizedAnimationBuilder::StaticScalar>::_pushBack   hkarray.inl:274
namespace f4m_141fab2e0 {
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

void hkArrayBase_pushBack_3(EntryArray_1418a6030* array, hkMemoryAllocator& allocator, const Entry_1418a6030* entry)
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
}   // namespace f4m_141fab2e0

// @f4 0x141fab5a0
// hkArray<hkaQuantizedAnimation::TrackCompressionParams,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141fab5b0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141fab5b0)

struct hkMemoryAllocator_141fab5b0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141fab5b0 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_141fab5b0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141fab5b0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141fab5b0<Elem_141fab5b0>;
}   // namespace f4m_141fab5b0

// @f4 0x141fab6d0
// hkArray<hkaQuantizedAnimationBuilder::DynamicRotation,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_141fab6e0 {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h and hkArrayUtil.inl,
// Common/Base/Container/hkContainerAllocators.h
// src: PC_PDB_2019 0x1414e2750 (the real name: void hkArray<struct hknpMotionId,struct hkContainerTempAllocator>::hkArray_pushBack(struct hknpMotionId const &)); 0x1414d7200 (hkArrayUtil::_reserveMore)

struct hknpMotionId
{
    uint8_t unknown000[0x4];
};

class hkMemoryAllocator;

namespace hkTrait
{
    struct TypeIsClass
    {
    };
}

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);

    template <typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy, hkTrait::TypeIsClass)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T(tcopy);
        }
    }
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    void _pushBack(hkMemoryAllocator& alloc, const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
    {
        hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
    }
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t, hkTrait::TypeIsClass());
    m_size++;
}

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerTempAllocator
{
    hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    typedef Allocator AllocatorType;

    void hkArray_pushBack(const T& e);
};

// hkArray<T, Allocator>::pushBack (src: PC_PDB_2019 0x1414e2750); f4check binds no target at this address under the map's name, so the function keeps its placeholder.
template <typename T, typename Allocator>
void hkArray<T, Allocator>::hkArray_pushBack(const T& e)
{
    hkArrayBase<T>::_pushBack(AllocatorType().get(this), e);
}

template void hkArray<hknpMotionId, hkContainerTempAllocator>::hkArray_pushBack(const hknpMotionId& e);
}   // namespace f4m_141fab6e0

// @f4 0x141fab730
// hkArray<hkaQuantizedAnimationBuilder::DynamicScalar,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_141fab740 {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

class hkaQuantizedAnimationBuilder
{
public:
    __declspec(align(16)) struct DynamicScalar
    {
        uint8_t m_data[0x30];
    };
};

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    void pushBack(const Element& e);
};

// src: PC_PDB_2019 0x141fab740
template <>
void hkArray<hkaQuantizedAnimationBuilder::DynamicScalar, hkContainerHeapAllocator>::pushBack(const hkaQuantizedAnimationBuilder::DynamicScalar& e)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
    {
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(hkaQuantizedAnimationBuilder::DynamicScalar));
    }
    new (m_data + m_size) hkaQuantizedAnimationBuilder::DynamicScalar(e);
    ++m_size;
}
}   // namespace f4m_141fab740

// @f4 0x141fab7a0
// hkArray<hkaQuantizedAnimationBuilder::StaticRotation,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_141fab7b0 {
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
}   // namespace f4m_141fab7b0

// @f4 0x141fab800
// hkArray<hkaQuantizedAnimationBuilder::StaticScalar,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_141fab810 {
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

void hkArray_pushBack_3(EntryArray_1418a60a0* array, const Entry_1418a60a0* entry)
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
}   // namespace f4m_141fab810
