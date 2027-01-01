#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x141ddd690
// hkArray<hclBuffer *,hkContainerHeapAllocator>::~hkArray<hclBuffer *,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141ddd6a0 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141ddd6a0

// @f4 0x141ddd6f0
// hkArray<hclSimClothInstance *,hkContainerHeapAllocator>::~hkArray<hclSimClothInstance *,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141ddd700 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_dtor_2(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141ddd700

// @f4 0x141ddd8c0
// hkArrayBase<hclBuffer *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141ddd8d0 {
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
    void hkArrayBase_clearAndDeallocate(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_clearAndDeallocate(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141ddd8d0

// @f4 0x141ddd920
// hkArrayBase<hclSimClothInstance *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141ddd930 {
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
    void hkArrayBase_clearAndDeallocate_2(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_clearAndDeallocate_2(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141ddd930

// @f4 0x141ddd9e0
// hkArrayBase<hclSimClothInstance *>::_pushBack   hkarray.inl:274
namespace f4m_141ddd9f0 {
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
}   // namespace f4m_141ddd9f0

// @f4 0x141ddda30
// hkArrayBase<hclBuffer *>::_reserve   hkarray.inl:76
namespace f4m_141ddda40 {
// The array-like object whose size field lives at offset 0xC.
struct GrowTarget {
    void* unk00;       // 0x0
    uint32_t unk08;    // 0x8
    uint32_t size;     // 0xC
};

// Grows/reallocates the backing store.  src: callee named in the pack.
int* hkArrayUtil_reserve(int* out, void* alloc, GrowTarget* obj, int count, int elemSize);

// Ensures the backing store can hold at least `count` elements; writes whether a
// reallocation happened into *out and returns out.
int* hkArrayBase_reserve(GrowTarget* obj, int* out, void* alloc, int count)
{
    int cap = (int)(obj->size & 0x3fffffff);
    if (cap < count) {
        int wanted = count;
        int doubled = cap + cap;
        if (wanted < doubled)
            wanted = doubled;
        hkArrayUtil_reserve(out, alloc, obj, wanted, 8);
        return out;
    }
    *out = 0;
    return out;
}
}   // namespace f4m_141ddda40

// @f4 0x141dddad0
// hkArrayBase<hclBuffer *>::_setSize   hkarray.inl:319
namespace f4m_141dddae0 {
// src: Havok 2014 SDK (hkBaseTypes.h, hkArray.h, hkArray.inl, hkArrayUtil.h)
class hkMemoryAllocator;

enum hkResultEnum {
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult {
    hkResult() {}
    hkResult(hkResultEnum b) { m_enum = b; }

    hkResultEnum m_enum;
};

hkResult hkArrayUtil_reserve(hkMemoryAllocator& a, void* array, int reqElem, int sizeElem);

// Copy-constructs n plain-data items at t from tcopy.
template <typename T>
inline void constructWithCopy(T* t, int n, const T& tcopy)
{
    for (int i = 0; i < n; ++i) {
        t[i] = tcopy;
    }
}

template <typename T>
class hkArrayBase {
public:
    enum {
        CAPACITY_MASK = int(0x3FFFFFFF)
    };

    int getCapacity() const { return m_capacityAndFlags & int(CAPACITY_MASK); }

    hkResult _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n) {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            return hkArrayUtil_reserve(alloc, this, newSize, sizeof(T));
        }
        return HK_SUCCESS;
    }

    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Resizes the array to n entries, filling any new ones with a copy of fill.
template <typename T>
void hkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n, const T& fill)
{
    _reserve(alloc, n);
    constructWithCopy(m_data + m_size, n - m_size, fill);
    m_size = n;
}

template class hkArrayBase<void*>;
}   // namespace f4m_141dddae0

// @f4 0x141dddc20
// hkArray<hclBuffer *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141dddc30 {
// Allocator interface; slot 4 frees a block of the given size.
class BlockAllocator
{
public:
    virtual ~BlockAllocator();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Free(void* memory, uint32_t size);
};

extern BlockAllocator hkContainerHeapAllocator_s_alloc;

// Array of 8-byte items: bit 31 of capacity marks storage the array does not own.
struct ItemArray
{
    uint64_t* items;
    uint32_t size;      // 0x08
    int32_t capacity;   // 0x0c
};

// Empties the array, freeing owned storage, and leaves it with no storage.
void hkArray_clearAndDeallocate(ItemArray* array)
{
    array->size = 0;
    if (array->capacity >= 0)
    {
        BlockAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Free(array->items, (array->capacity & 0x3fffffff) * sizeof(uint64_t));
    }
    array->items = 0;
    array->capacity = 0x80000000;
}
}   // namespace f4m_141dddc30

// @f4 0x141dddc80
// hkArray<hclSimClothInstance *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141dddc90 {
struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void FreeBlock();
};

void BufferStub::FreeBlock()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        AllocatorStub *allocator = (AllocatorStub *)&hkContainerHeapAllocator_s_alloc;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace f4m_141dddc90

// @f4 0x141dddd90
// hkArray<hclSimClothInstance *,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_141dddda0 {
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
}   // namespace f4m_141dddda0

// @f4 0x141ddddf0
// hkArray<hclBuffer *,hkContainerHeapAllocator>::setSize   hkarray.h:349
namespace f4m_141ddde00 {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserve(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray8 { uint64_t* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
void hkArray_setSize(hkArray8* self, int numElem, const uint64_t& fill) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int32_t res;
        int cap2 = cap + cap;
        hkArrayUtil_reserve(&res, hkContainerHeapAllocator_s_alloc, self, (numElem < cap2) ? cap2 : numElem, 8);
    }
    int oldSize = self->m_size;
    int count = numElem - oldSize;
    uint64_t* dst = &self->m_data[oldSize];
    for (int i = 0; i < count; ++i) {
        dst[i] = fill;
    }
    self->m_size = numElem;
}
}   // namespace f4m_141ddde00
