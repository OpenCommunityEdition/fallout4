#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <new>
#include "havok_base.h"

// @f4 0x141f68320
// hkArray<BSIStateManagerModifier::BSiStateData,hkContainerHeapAllocator>::~hkArray<BSIStateManagerModifier::BSiStateData,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141f68330 {
// The Havok container heap allocator; slot 4 frees a buffer.
struct HeapAllocator141f68330 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void BufFree(void* buffer, int32_t bytes);
};
// The allocator instance (hkContainerHeapAllocator::s_alloc).
extern char hkContainerHeapAllocator_s_alloc[];

// A 16-byte element.
struct Item141f68330 {
    float v[4];
};

// hkArray<Item>: data, size, capacity (top bit = buffer not owned).
struct HavokArray141f68330 {
    Item141f68330* data;  // 00
    int32_t size;         // 08
    int32_t capacity;     // 0C

    void hkArray_dtor();
};

// hkArray::clearAndDeallocate.
void HavokArray141f68330::hkArray_dtor()
{
    size = 0;
    if (capacity >= 0)
    {
        reinterpret_cast<HeapAllocator141f68330*>(hkContainerHeapAllocator_s_alloc)->BufFree(data, (capacity & 0x3fffffff) * static_cast<int32_t>(sizeof(Item141f68330)));
    }
    data = NULL;
    capacity = static_cast<int32_t>(0x80000000);
}
}   // namespace f4m_141f68330

// @f4 0x141f68410
// hkArray<BSIStateManagerModifier::BSiStateData,hkContainerHeapAllocator>::operator=   hkarray.inl:583
namespace f4m_141f68420 {
struct Entry{void* first;void* second;Entry(const Entry& e):first(e.first),second(e.second){}};
struct Array;struct Allocator;extern Allocator hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserve(int*,Allocator*,Array*,int,int);
struct Array{Entry* data;int count,capacity;Array& hkArray_op_assign(const Array&);};
Array& Array::hkArray_op_assign(const Array& source){int total=source.count;int common=total>count?count:total;int cap=capacity&0x3fffffff;if(cap<total){int result;int doubled=cap*2;hkArrayUtil_reserve(&result,&hkContainerHeapAllocator_s_alloc,this,total<doubled?doubled:total,sizeof(Entry));}
 const Entry* sourceExisting=source.data;Entry* existing=data;for(int i=0;i<common;++i)existing[i]=sourceExisting[i];
 const Entry* input=source.data+common;Entry* destination=data+common;int remaining=total-common;for(int i=0;i<remaining;++i)new(destination+i) Entry(input[i]);count=total;return *this;}
}   // namespace f4m_141f68420

// @f4 0x141f68590
// hkArrayBase<BSIStateManagerModifier::BSiStateData>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141f685a0 {
struct Element { void* agent; void* collidable; };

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
}   // namespace f4m_141f685a0

// @f4 0x141f685f0
// hkArrayBase<BSIStateManagerModifier::BSiStateData>::_reserve   hkarray.inl:76
namespace f4m_141f68600 {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_reserve(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x10);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_141f68600

// @f4 0x141f68650
// hkArray<BSIStateManagerModifier::BSiStateData,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141f68660 {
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
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 16);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141f68660

// @f4 0x141f686e0
// hkArrayBase<BSIStateManagerModifier::BSiStateData>::copyFromArray   hkarray.inl:137
namespace f4m_141f686f0 {
// Reference: FNV Havok array assignment; explicit allocator and result-out ABI from target.
struct Entry {void* first;void* second;};
inline void Copy(Entry* d,const Entry* p,int n){for(int i=0;i<n;++i)d[i]=p[i];}
inline void Construct(Entry* d,int n,const Entry* p){for(int i=0;i<n;++i)::new(d+i) Entry(p[i]);}
struct Heap;
struct Array;
extern void hkArrayUtil_reserve(int*,Heap&,Array*,int,int);
struct Array {Entry* data;int count,capacity;Array& hkArrayBase_copyFromArray(Heap&,const Array&);};
Array& Array::hkArrayBase_copyFromArray(Heap& heap,const Array& rhs){int old=count;int total=rhs.count;int common=total>old?old:total;int available=capacity&0x3fffffff;if(available<total){int twice=2*available;int target=total<twice?twice:total;int result;hkArrayUtil_reserve(&result,heap,this,target,sizeof(Entry));}Copy(data,rhs.data,common);Construct(data+common,total-common,rhs.data+common);count=total;return *this;}
}   // namespace f4m_141f686f0
