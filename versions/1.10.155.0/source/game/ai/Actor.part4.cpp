#include "f4_common.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <string.h>
#include "BSSimpleList.h"
#include "Setting.h"
#include <type_traits>
#include <stddef.h>
#include <stdint.h>
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include <xmmintrin.h>
#include <algorithm>
#include "BSFixedString.h"
#include "BSScrapArray.h"
#include <emmintrin.h>
#include <atomic>
#include "MemoryManager.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSExtraData.h"
#include "Actor.h"
#include <float.h>
#include "BSPathingLocation.h"
#include "NiPoint3A.h"
#include <math.h>
#include "IMovementState.h"
#include "WEAPON_STATE.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "IPostAnimationChannelUpdateFunctor.h"
#include "MagicTarget.h"
#include "AIProcess.h"
#include <DirectXMath.h>
#include "NiObject.h"
#include <cstdint>
#include <stdlib.h>

// @f4 0x140dd05c0
// AllocateSufficient<SpellItem *,BSTSmallArrayHeapAllocator<8> >   bstarrayalg.h:162
namespace f4m_140dd05d0 {
uint64_t BSTArrayBase_SetAllocSize(uint64_t, uint64_t, uint32_t, uint32_t, uint32_t);

extern unsigned char DAT_142c4b9d0[];

void AllocateSufficient_f(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1);
    if ((value1 + static_cast<uint32_t>(arg2)) <= (value2 & ~(1u << 31))) {
        return;
    }
    localState1.value2 = arg1;
    localState1.value1 = reinterpret_cast<uintptr_t>(DAT_142c4b9d0);
    BSTArrayBase_SetAllocSize((arg1 + 16), reinterpret_cast<uintptr_t>(&localState1), (value2 & ~(1u << 31)), (value1 + static_cast<uint32_t>(arg2)), 8);
    return;
}
}   // namespace f4m_140dd05d0

// @f4 0x140de0840
// BSTArray<SpellItem *,BSTSmallArrayHeapAllocator<8> >::BSTArray<SpellItem *,BSTSmallArrayHeapAllocator<8> >   bstarray.inl:43
namespace f4m_140de0850 {
void BSTArrayBase_ctor(void*);

void* BSTArray_ctor_15(void* apArg1)
{
    *(int*)apArg1 = 0x80000000;
    BSTArrayBase_ctor((char*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace f4m_140de0850

// @f4 0x140de1660
// BSTSmallArray<SpellItem *,1>::BSTSmallArray<SpellItem *,1>   bstsmallarray.inl:129
namespace f4m_140de1670 {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_ctor(void* apArg1)
{
    *(int*)apArg1 = 0x80000000;
    BSTArrayBase_ctor((char*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace f4m_140de1670

// @f4 0x140de3340
// BSTArray<SpellItem *,BSTSmallArrayHeapAllocator<8> >::~BSTArray<SpellItem *,BSTSmallArrayHeapAllocator<8> >   bstarray.inl:155
namespace f4m_140de3350 {
// An array that keeps a few items inline: the top bit of the first word says which storage is live.  src: modding community (BSTSmallArray)
struct SmallArray {
    uint32_t capacity;
    uint32_t unknown004;
    union {
        void* heap;
        char local[8];
    } storage;
    BSTArrayBase base;

    void BSTArray_dtor_13();
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallArray* array);
// The count's destructor.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);

// Frees the storage if there is any, empties the array and destroys the count.
void SmallArray::BSTArray_dtor_13()
{
    void* data = (capacity & 0x80000000) ? storage.local : storage.heap;
    if (data) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace f4m_140de3350

// @f4 0x140de5020
// BSTSmartPointer<bhkRagdollPenetrationUtil,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_140de5030 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* BSTSmartPointer_op_assign_7(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::BSTSmartPointer_op_assign_7(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace f4m_140de5030

// @f4 0x140de8990
// BSTArray<SpellItem *,BSTSmallArrayHeapAllocator<8> >::Add   bstarray.inl:584
namespace f4m_140de89a0 {
// The allocator of a small array: the capacity in the top bit of the first word, then either the inline
// storage or the heap block the entries were moved to.
// src: RTTI (BSTSmallArrayHeapAllocator class template)
template <int InlineBytes>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacityAndStorage;  // 0x00, bit 31 set while the entries are still inline
    union
    {
        void* inlineEntries[InlineBytes / sizeof(void*)];  // 0x08
        void** heapEntries;                                // 0x08
    };
};

typedef BSTSmallArrayHeapAllocator<8> SmallPointerStorage_140de89a0;
typedef BSTArrayAllocatorFunctor<SmallPointerStorage_140de89a0> SmallPointerAllocator_140de89a0;

// An array of up to 1 pointers held inline, growing to a heap block as needed.
class SmallPointerArray_140de89a0 : public SmallPointerStorage_140de89a0
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_36(SmallPointerArray_140de89a0* array, void* const& entry)
{
    const uint32_t capacity = array->capacityAndStorage & 0x7fffffff;
    SmallPointerAllocator_140de89a0 allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, sizeof(void*));
    if (index != uint32_t(-1))
    {
        void** entries = array->capacityAndStorage & 0x80000000 ? array->inlineEntries : array->heapEntries;
        new (entries + index) void*(entry);
    }
    return index;
}
}   // namespace f4m_140de89a0

// @f4 0x140de8ec0
// BSTArray<SpellItem *,BSTSmallArrayHeapAllocator<8> >::AddUninitialized   bstarray.inl:731
namespace f4m_140de8ed0 {
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
	uint32_t capacity;
	char pad04[4];
	char local[N];
};

struct SmallArray
{
	BSTSmallArrayHeapAllocator<8> kAlloc;
	BSTArrayBase kBase;
};

uint32_t BSTArray_AddUninitialized_2(SmallArray* apThis)
{
	BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> > kFunctor(&apThis->kAlloc);
	return apThis->kBase.AddUninitialized(kFunctor, apThis->kAlloc.capacity & 0x7fffffff, 8);
}
}   // namespace f4m_140de8ed0

// @f4 0x140de94d0
// BSTArray<SpellItem *,BSTSmallArrayHeapAllocator<8> >::Clear   bstarray.inl:1188
namespace f4m_140de94e0 {
// BSTArray_Clear_4: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_140de94e0 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
};

struct SmallArray_140de94e0 {
    void BSTArray_Clear_4(bool a_freeMemory);

    SmallArrayAllocator_140de94e0 allocator;  // 00
    BSTArrayBase              base;       // 10
};

void SmallArray_140de94e0::BSTArray_Clear_4(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace f4m_140de94e0

// @f4 0x140dea470
// BSTArray<SpellItem *,BSTSmallArrayHeapAllocator<8> >::DestructItems   bstarray.inl:1452
namespace f4m_140dea480 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_11()
{
}
}   // namespace f4m_140dea480

// @f4 0x140df2ad0
// BSTArray<SpellItem *,BSTSmallArrayHeapAllocator<8> >::SetAllocSize   bstarray.inl:451
namespace f4m_140df2ae0 {
struct SpellItem;  // SpellItem

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<SpellItem*, BSTSmallArrayHeapAllocator<8>>
struct SpellItemPtrArraySmall8 : BSTSmallArrayHeapAllocator<8>, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void SpellItemPtrArraySmall8::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8>> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, newSize, sizeof(SpellItem*));
}
}   // namespace f4m_140df2ae0
