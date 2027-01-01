#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include <stdint.h>
#include <string.h>
#include <float.h>
#include "BSTArray_inst.h"
#include <cstdint>
#include "TESForm.h"
#include "BSSpinLock.h"
#include <new>
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include <type_traits>

// @f4 0x140af4950
// BSTArray<BSTTuple<BGSInventoryItem const *,unsigned int>,BSScrapArrayAllocator>::Add<BGSInventoryItem const *,unsigned int>   bstarray.inl:641
namespace f4m_140af4960 {
// The heap block of a scrap array (memory from the thread's scrap heap).  src: RTTI (class key from
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>)
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;

    uint32_t GetCapacity() const { return capacity; }
};

// A 16-byte item: a pointer and a 32-bit value.
struct ScrapPairItem {
    void* first;      // 00
    uint32_t second;  // 08

    ScrapPairItem(void* a_first, uint32_t a_second) : first(a_first), second(a_second) {}
};

// A scrap array of such items.
struct ScrapPairArray_140af4960 : BSScrapArrayAllocator {
    BSTArrayBase base;

    uint32_t BSTArray_Add_3(void* a_first, uint32_t a_second);
};

// Appends an item built from the two values; returns its index, or 0xFFFFFFFF when the array could not grow.
uint32_t ScrapPairArray_140af4960::BSTArray_Add_3(void* a_first, uint32_t a_second)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = base.AddUninitialized(functor, GetCapacity(), sizeof(ScrapPairItem));
    if (index != 0xFFFFFFFF)
        new (&static_cast<ScrapPairItem*>(data)[index]) ScrapPairItem(a_first, a_second);
    return index;
}
}   // namespace f4m_140af4960

// @f4 0x140af7010
// BSScrapArray<BSTTuple<BGSInventoryItem const *,unsigned int> >::BSScrapArray<BSTTuple<BGSInventoryItem const *,unsigned int> >   bsscraparray.inl:23
namespace f4m_140af7020 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls140af7020 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls140af7020* BSScrapArray_ctor_2();
};

extern void BSTArrayBase_ctor(void*);

Cls140af7020* Cls140af7020::BSScrapArray_ctor_2()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_140af7020

// @f4 0x140af71b0
// BSTArray<BSTTuple<BGSInventoryItem const *,unsigned int>,BSScrapArrayAllocator>::BSTArray<BSTTuple<BGSInventoryItem const *,unsigned int>,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_140af71c0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls140af71c0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls140af71c0* BSTArray_ctor_4();
};

extern void BSTArrayBase_ctor(void*);

Cls140af71c0* Cls140af71c0::BSTArray_ctor_4()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_140af71c0

// @f4 0x140af7560
// BSTArray<BSTTuple<BGSInventoryItem const *,unsigned int>,BSScrapArrayAllocator>::~BSTArray<BSTTuple<BGSInventoryItem const *,unsigned int>,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_140af7570 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_3();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_3()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_140af7570

// @f4 0x140af7b20
// BSTArray<BSTTuple<BGSInventoryItem const *,unsigned int>,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140af7b30 {
// A BSTArray of 0x10-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray10 : public BSScrapArrayAllocator, public BSTArrayBase {
};

// src: reasoned name (BSScrapArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0x10-byte item through the scrap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_2(ScrapArray10* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, 0x10);
}
}   // namespace f4m_140af7b30

// @f4 0x140af7be0
// BSTArray<BSTTuple<BGSInventoryItem const *,unsigned int>,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_140af7bf0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_3(bool enable);
};

void NiCamera::BSTArray_Clear_3(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_140af7bf0
