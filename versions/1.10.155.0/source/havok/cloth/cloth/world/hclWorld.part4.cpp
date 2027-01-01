#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include <windows.h>
#include <new>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "BSTArray.h"

// @f4 0x141dd11d0
// hkArray<hclCollidable const *,hkContainerHeapAllocator>::~hkArray<hclCollidable const *,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141dd11e0 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_dtor_4(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141dd11e0

// @f4 0x141dd14b0
// hkArrayBase<hclCollidable const *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141dd14c0 {
typedef void* Element;
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate_4(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_clearAndDeallocate_4(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141dd14c0

// @f4 0x141dd1600
// hkArrayBase<hclCollidable const *>::_pushBack   hkarray.inl:274
namespace f4m_141dd1610 {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef void* Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void hkArrayUtil_reserveMore(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void hkArrayBase_pushBack_4(Allocator& allocator, const Element& value);
};
void Array::hkArrayBase_pushBack_4(Allocator& allocator, const Element& value) {
 if(count==(capacity&0x3fffffff)) hkArrayUtil_reserveMore(allocator,this,sizeof(Element));
 ConstructWithCopy(data+count,1,value);
 ++count;
}
}   // namespace f4m_141dd1610

// @f4 0x141dd1900
// hkArray<hclCollidable const *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141dd1910 {
struct Allocator
{
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void Reserved3();
    virtual void Free(void* memory, uint32_t size);
};

extern Allocator hkContainerHeapAllocator_s_alloc;

inline void ReleaseMemory(void* memory, uint32_t size)
{
    Allocator* allocator = &hkContainerHeapAllocator_s_alloc;
    allocator->Free(memory, size);
}

struct PointerArray
{
    void** entries;
    uint32_t count;
    int32_t capacityAndFlags;

    void hkArray_clearAndDeallocate_4();
};

void PointerArray::hkArray_clearAndDeallocate_4()
{
    const int32_t capacity = capacityAndFlags;
    count = 0;
    if (capacity >= 0)
    {
        ReleaseMemory(entries, (capacity & 0x3fffffff) * sizeof(*entries));
        entries = 0;
        capacityAndFlags = INT32_MIN;
        return;
    }
    entries = 0;
    capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141dd1910

// @f4 0x141dd19d0
// hkArrayBase<hclCollidable const *>::getCapacity   hkarray.inl:47
namespace f4m_141dd19e0 {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t hkArrayBase_getCapacity_4(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace f4m_141dd19e0

// @f4 0x141dd19f0
// hkArrayBase<hclCollidable *>::getSize   hkarray.inl:41
namespace f4m_141dd1a00 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkArrayBase_getSize(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_141dd1a00

// @f4 0x141dd1a20
// hkArrayBase<hclCollidable const *>::getSize   hkarray.inl:41
namespace f4m_141dd1a30 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkArrayBase_getSize_4(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_141dd1a30

// @f4 0x141dd1ac0
// hkArrayBase<hclCollidable const *>::indexOf   hkarray.inl:236
namespace f4m_141dd1ad0 {
struct Body;
struct BodyArray
{
    Body** data;
    int size;
    int capacity;
    int hkArrayBase_indexOf_3(Body* const& value, int first, int last) const;
};

// src: New Vegas Havok array search reference.
int BodyArray::hkArrayBase_indexOf_3(Body* const& value, int first, int last) const
{
    if (last < 0)
        last = size;
    for (int i = first; i < last; ++i)
        if (data[i] == value)
            return i;
    return -1;
}
}   // namespace f4m_141dd1ad0

// @f4 0x141dd1c50
// hkArray<hclCollidable const *,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_141dd1c60 {
// hkArray_pushBack_4: appends an 8-byte element to an array, growing the buffer through the container allocator first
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

    void hkArray_pushBack_4(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::hkArray_pushBack_4(const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::hkArray_pushBack_4(const uint64_t& t);
}   // namespace f4m_141dd1c60
