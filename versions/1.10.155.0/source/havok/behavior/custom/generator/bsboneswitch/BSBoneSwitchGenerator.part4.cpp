#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <stddef.h>
#include <new>
#include <stdint.h>
#include <intrin.h>

// @f4 0x141f5f050
// hkArray<BSBoneSwitchGeneratorBoneData *,hkContainerHeapAllocator>::~hkArray<BSBoneSwitchGeneratorBoneData *,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141f5f060 {
// Havok heap interface; slot 4 returns a buffer to the heap.
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& requestedBytes);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator object.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// Havok array of 8-byte elements on the container heap.
struct PointerArray {
    void hkArray_dtor();

    void** data;
    int size;
    int capacityAndFlags;
};

// Empties the array and frees its buffer unless the buffer is not owned.
void PointerArray::hkArray_dtor()
{
    size = 0;
    if (capacityAndFlags >= 0) {
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->bufFree(data, (capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(void*)));
    }
    data = 0;
    capacityAndFlags = static_cast<int>(0x80000000);
}
}   // namespace f4m_141f5f060

// @f4 0x141f5f1e0
// hkArrayBase<BSBoneSwitchGeneratorBoneData *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141f5f1f0 {
typedef void* Element;

struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_clearAndDeallocate(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141f5f1f0

// @f4 0x141f5f240
// hkArrayBase<BSBoneSwitchGeneratorBoneData *>::_pushBack   hkarray.inl:274
namespace f4m_141f5f250 {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef void* Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void hkArrayUtil_reserveMore(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void hkArrayBase_pushBack(Allocator& allocator, const Element& value);
};
void Array::hkArrayBase_pushBack(Allocator& allocator, const Element& value) {
 if(count==(capacity&0x3fffffff)) hkArrayUtil_reserveMore(allocator,this,sizeof(Element));
 ConstructWithCopy(data+count,1,value);
 ++count;
}
}   // namespace f4m_141f5f250

// @f4 0x141f5f290
// hkArrayBase<BSBoneSwitchGeneratorBoneData *>::_reserveExactly   hkarray.inl:65
namespace f4m_141f5f2a0 {
struct ArrayAllocator;
struct ArrayStorage;
struct ReserveResult
{
    int32_t status;
};

void hkArrayUtil_reserve(ReserveResult* result, ArrayAllocator* allocator, ArrayStorage* array,
                   int32_t requestedCapacity, uint32_t elementSize);

struct ArrayStorage
{
    void* elements;
    int32_t size;
    int32_t capacityAndFlags;

    ReserveResult* hkArrayBase_reserveExactly(ReserveResult* result, ArrayAllocator* allocator, int32_t requestedCapacity);
};

ReserveResult* ArrayStorage::hkArrayBase_reserveExactly(ReserveResult* result, ArrayAllocator* allocator, int32_t requestedCapacity)
{
    if ((capacityAndFlags & 0x3fffffff) < requestedCapacity)
    {
        hkArrayUtil_reserve(result, allocator, this, requestedCapacity, sizeof(void*));
    }
    else
    {
        result->status = 0;
    }
    return result;
}
}   // namespace f4m_141f5f2a0

// @f4 0x141f5f350
// hkArray<BSBoneSwitchGeneratorBoneData *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141f5f360 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_clearAndDeallocate(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141f5f360

// @f4 0x141f5f3c0
// hkArray<BSBoneSwitchGeneratorBoneData *,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_141f5f3d0 {
// hkArray_pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void hkArray_pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::hkArray_pushBack(const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::hkArray_pushBack(const uint64_t& t);
}   // namespace f4m_141f5f3d0

// @f4 0x141f5f420
// hkArray<BSBoneSwitchGeneratorBoneData *,hkContainerHeapAllocator>::reserveExactly   hkarray.h:347
namespace f4m_141f5f430 {
// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator;

// Success or failure.  src: modding community (Buffout 4 PDB)
enum hkResultEnum {
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

// src: modding community (Buffout 4 PDB)
struct hkResult {
    hkResult(hkResultEnum value) : m_enum(value) {}

    hkResultEnum m_enum;
};

// Havok's untyped array growth.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // hkArrayUtil::_reserve  // src: modding community (Buffout 4 PDB)
    static hkResult hkArrayUtil_reserve(hkMemoryAllocator& allocator, void* array, int requestedCapacity, int elementSize);
    // hkArrayUtil::_reserveMore  // src: modding community (Buffout 4 PDB)
    static void hkArrayUtil_reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

// src: RTTI (class key)
class BSBoneSwitchGeneratorBoneData;

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    hkResult _reserve(hkMemoryAllocator& allocator, int n);
    T& _expandOne(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator Havok containers use)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
    hkResult reserveExactly(int n);
    void setSize(int n);
};

// Grows the block to room for exactly n items.  src: modding community (Buffout 4 PDB)
template <>
hkResult hkArray<BSBoneSwitchGeneratorBoneData*, hkContainerHeapAllocator>::reserveExactly(int n)
{
    if (getCapacity() < n) {
        return hkArrayUtil::hkArrayUtil_reserve(hkContainerHeapAllocator::get(), this, n, sizeof(BSBoneSwitchGeneratorBoneData*));
    }
    return HK_SUCCESS;
}
}   // namespace f4m_141f5f430
