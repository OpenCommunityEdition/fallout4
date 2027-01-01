#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <stdint.h>

// @f4 0x14023e470
// hknpShapeInstance::`scalar deleting destructor'
namespace f4m_14023e480 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x50];
    void* m50; // +0x50
};

struct Object2
{
    uint8_t pad0[0x58];
    Object3* m58; // +0x58
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(Object*, int);
};


extern int hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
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

Object* hknpShapeInstance_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->m50 != 0)
    {
        HkRemoveReference(apArg1->m50);
    }
    apArg1->m50 = 0;
    if ((apArg2 & 1) != 0)
    {
        TlsGetValue(hkMemoryRouter_s_memoryRouter)->m58->vf2(apArg1, 0x80);
    }
    return apArg1;
}
}   // namespace f4m_14023e480

// @f4 0x14023e600
// BSTArray<unsigned int,BSTSmallArrayHeapAllocator<16> >::Add   bstarray.inl:584
namespace f4m_14023e610 {
// The block of a BSTSmallArray: N bytes stored inline while the top bit of capacity is set.  src: RTTI
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetData() { return (capacity & 0x80000000) ? static_cast<void*>(local) : heap; }

    uint32_t capacity;  // 00
    uint32_t pad04;
    union {
        void* heap;     // 08
        char local[N];
    };
};

// A BSTSmallArray of 4-byte items.
struct SmallArray14023e610 {
    BSTSmallArrayHeapAllocator<16> allocator;  // 00
    BSTArrayBase base;                        // 18

    uint32_t BSTArray_Add(const uint32_t& item);
};

// BSTSmallArray<T>::push_back: append a copy of `item`; returns its index, or -1 when the array could not grow.
uint32_t SmallArray14023e610::BSTArray_Add(const uint32_t& item)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> > functor(&allocator);
    uint32_t index = base.AddUninitialized(functor, allocator.capacity & 0x7fffffff, sizeof(uint32_t));
    if (index != 0xffffffff)
    {
        new (static_cast<uint32_t*>(allocator.GetData()) + index) uint32_t(item);
    }
    return index;
}
}   // namespace f4m_14023e610

// @f4 0x14023e9e0
// BSTArray<BSTEventSink<PickRefUpdateEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_14023e9f0 {
struct BSTEventSinkPickRefUpdateEvent;  // BSTEventSink<PickRefUpdateEvent>

// BSTArray<BSTEventSink<PickRefUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPickRefUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_11(BSTEventSinkPickRefUpdateEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkPickRefUpdateEventPtrArray::BSTArray_Add_11(BSTEventSinkPickRefUpdateEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkPickRefUpdateEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkPickRefUpdateEvent**>(data)[index]) BSTEventSinkPickRefUpdateEvent*(item);
    }
    return index;
}
}   // namespace f4m_14023e9f0
