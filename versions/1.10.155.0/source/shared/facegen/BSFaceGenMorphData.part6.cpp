#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "BSSpinLock.h"
#include <new>
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <stdint.h>

// @f4 0x1406847d0
// BSTArray<unsigned char,BSTSmallArrayHeapAllocator<4> >::BSTArray<unsigned char,BSTSmallArrayHeapAllocator<4> >   bstarray.inl:43
namespace f4m_1406847e0 {
void BSTArrayBase_ctor(void*);

void* BSTArray_ctor(void* apArg1)
{
    *(int*)apArg1 = 0x80000000;
    BSTArrayBase_ctor((char*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace f4m_1406847e0

// @f4 0x140684800
// BSTSmallArray<unsigned char,4>::BSTSmallArray<unsigned char,4>   bstsmallarray.inl:129
namespace f4m_140684810 {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_ctor(void* apArg1)
{
    *(int*)apArg1 = 0x80000000;
    BSTArrayBase_ctor((char*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace f4m_140684810

// @f4 0x140684890
// BSTArray<unsigned char,BSTSmallArrayHeapAllocator<4> >::~BSTArray<unsigned char,BSTSmallArrayHeapAllocator<4> >   bstarray.inl:155
namespace f4m_1406848a0 {
// An array that keeps a few items inline: the top bit of the first word says which storage is live.  src: modding community (BSTSmallArray)
struct SmallArray {
    uint32_t capacity;
    uint32_t unknown004;
    union {
        void* heap;
        char local[8];
    } storage;
    BSTArrayBase base;

    void BSTArray_dtor();
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallArray* array);
// The count's destructor.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);

// Frees the storage if there is any, empties the array and destroys the count.
void SmallArray::BSTArray_dtor()
{
    void* data = (capacity & 0x80000000) ? storage.local : storage.heap;
    if (data) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace f4m_1406848a0

// @f4 0x140684e40
// BSTArray<unsigned char,BSTSmallArrayHeapAllocator<4> >::Add   bstarray.inl:602
namespace f4m_140684e50 {
// src: PDB 1.10.155

template <uint32_t SIZE>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unk04;
    union {
        void* heap;
        uint8_t local[SIZE];
    } storage;

    __forceinline uint32_t GetCapacity() const { return capacity & 0x7fffffffu; }
    __forceinline void* GetData() {
        return (capacity & 0x80000000u) ? static_cast<void*>(storage.local) : storage.heap;
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add_140684e50(T&& item);
};

template <>
uint32_t BSTArray<uint8_t, BSTSmallArrayHeapAllocator<4>>::Add_140684e50(uint8_t&& item) {
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<4>> func(this);
    uint32_t idx = AddUninitialized(func, GetCapacity(), sizeof(uint8_t));
    ::new (static_cast<uint8_t*>(GetData()) + idx) uint8_t(item);
    return idx;
}
}   // namespace f4m_140684e50

// @f4 0x140684eb0
// BSTArray<unsigned char,BSTSmallArrayHeapAllocator<4> >::AddUninitialized   bstarray.inl:731
namespace f4m_140684ec0 {
extern const void* const DAT_142cbbb98[];

// src: REASONED grows the array using the allocator identified by RTTI and returns the new entry index.
uint32_t AppendInlineEntryOfSize1(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields) & 0x7fffffff;
    const void* callback[] = {DAT_142cbbb98, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x10)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x1);
}
}   // namespace f4m_140684ec0

// @f4 0x140684ef0
// BSTArray<unsigned char,BSTSmallArrayHeapAllocator<4> >::Clear   bstarray.inl:1188
namespace f4m_140684f00 {
// BSTArray_Clear: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_140684f00 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
};

struct SmallArray_140684f00 {
    void BSTArray_Clear(bool a_freeMemory);

    SmallArrayAllocator_140684f00 allocator;  // 00
    BSTArrayBase              base;       // 10
};

void SmallArray_140684f00::BSTArray_Clear(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace f4m_140684f00

// @f4 0x140685100
// FffTriMorphS::QName   trifileio.hpp:232
namespace f4m_140685110 {
// Returns the object itself.
void* FffTriMorphS_QName(void* self) { return self; }
}   // namespace f4m_140685110

// @f4 0x140685110
// BSResource::ID::Set   bsresourceid.h:143
namespace f4m_140685120 {
void BSResource_ID_GenerateFromPath(void* apThis);

void* BSResource_ID_Set(void* apThis)
{
	BSResource_ID_GenerateFromPath(apThis);
	return apThis;
}
}   // namespace f4m_140685120
