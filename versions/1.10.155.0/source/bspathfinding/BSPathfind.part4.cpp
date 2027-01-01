#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <cstdint>
#include <new>
#include "BSScrapArray.h"
#include "NiRefObject.h"
#include <math.h>
#include "MemoryManager.h"
#include <stddef.h>
#include <climits>
#include <xlocale>

// @f4 0x142498ab0
// BSScrapArray<IPathingNodeGenerator *>::BSScrapArray<IPathingNodeGenerator *>   bsscraparray.inl:23
namespace f4m_142498ac0 {
struct InitializedOwner142498ac0 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void BSTArrayBase_ctor(void* child);

InitializedOwner142498ac0* BSScrapArray_ctor(InitializedOwner142498ac0* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace f4m_142498ac0

// @f4 0x142498ae0
// BSScrapArray<ISmoothingRayValidator *>::BSScrapArray<ISmoothingRayValidator *>   bsscraparray.inl:23
namespace f4m_142498af0 {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* BSTArrayBase_ctor(BSTArrayBase* base);

PointerListB* BSScrapArray_ctor_2(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_142498af0

// @f4 0x142498b10
// BSScrapArray<BSFastNavmeshEdgeLocation>::BSScrapArray<BSFastNavmeshEdgeLocation>   bsscraparray.inl:35
namespace f4m_142498b20 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BSFastNavmeshEdgeLocation>: a BSTArray<BSFastNavmeshEdgeLocation, BSScrapArrayAllocator>.
class BSFastNavmeshEdgeLocationScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BSFastNavmeshEdgeLocationScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSFastNavmeshEdgeLocationScrapArray* BSFastNavmeshEdgeLocationScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 40  /* sizeof(BSFastNavmeshEdgeLocation) */);
    return this;
}
}   // namespace f4m_142498b20

// @f4 0x142499120
// BSTAlignedScrapArrayAllocator<16>::Allocator::Allocator   bstalignedscraparrayallocator.h:123
namespace f4m_142499130 {
void BSTAlignedScrapArrayAllocatorBase_ctor(void* apThis);

void* BSTAlignedScrapArrayAllocator_Allocator_ctor(void* apThis)
{
	BSTAlignedScrapArrayAllocatorBase_ctor(apThis);
	return apThis;
}
}   // namespace f4m_142499130

// @f4 0x14249a4e0
// BSTAlignedScrapArrayAllocator<16>::AllocatorFunctor::`scalar deleting destructor'
namespace f4m_14249a4f0 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const DAT_142c496c8[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Free a block: heap, block, aligned.
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink14249a4f0 {
    const void* const* vftable;

    EventSink14249a4f0* BSTAlignedScrapArrayAllocator_AllocatorFunctor_scalar_deleting_destructor(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink14249a4f0* EventSink14249a4f0::BSTAlignedScrapArrayAllocator_AllocatorFunctor_scalar_deleting_destructor(uint32_t flags)
{
    vftable = DAT_142c496c8;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14249a4f0

// @f4 0x14249aea0
// BSTAlignedScrapArrayAllocator<16>::AllocatorFunctor::Allocate   bstalignedscraparrayallocator.h:91
namespace f4m_14249aeb0 {
void BSTAlignedScrapArrayAllocatorBase_Allocate(void* target, uint8_t type, uint32_t a, uint32_t b);

// Reasoned: forwards to the target at 0x08 as type 16.
struct FUN_14249aeb0_Owner
{
    void BSTAlignedScrapArrayAllocator_AllocatorFunctor_Allocate(uint32_t a, uint32_t b);

    uint64_t unk00;
    void*    target; // 0x08
};

void FUN_14249aeb0_Owner::BSTAlignedScrapArrayAllocator_AllocatorFunctor_Allocate(uint32_t a, uint32_t b)
{
    BSTAlignedScrapArrayAllocatorBase_Allocate(target, 0x10, a, b);
}
}   // namespace f4m_14249aeb0

// @f4 0x14249b2c0
// BSTAlignedScrapArrayAllocator<16>::AllocatorFunctor::Deallocate   bstalignedscraparrayallocator.h:100
namespace f4m_14249b2d0 {
class PinnedArrayAllocator;
void BSTAlignedScrapArrayAllocatorBase_Deallocate(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void BSTAlignedScrapArrayAllocator_AllocatorFunctor_Deallocate();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::BSTAlignedScrapArrayAllocator_AllocatorFunctor_Deallocate()
{
    BSTAlignedScrapArrayAllocatorBase_Deallocate(allocator);
}
}   // namespace f4m_14249b2d0

// @f4 0x14249bbe0
// BSTArray<BSFastNavmeshEdgeHandle,BSScrapArrayAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_14249bbf0 {
// src: REASONED moves the requested elements in the array’s allocated storage.
void MoveHeapArrayItemsOfSize18_14249bbf0(uint8_t* array, uint32_t dest, uint32_t source, uint32_t count) {
    reinterpret_cast<BSTArrayBase*>(array + 0x18)->MoveItems(*reinterpret_cast<void**>(array + 8), dest, source, count, 0x18);
}
}   // namespace f4m_14249bbf0

// @f4 0x14249bd00
// BSTAlignedScrapArrayAllocator<16>::Allocator::Reallocate   bstalignedscraparrayallocator.h:134
namespace f4m_14249bd10 {
bool BSTAlignedScrapArrayAllocatorBase_Reallocate(void* a1, unsigned char a2, uint32_t a3, uint32_t a4,
                   uint32_t a5, uint32_t a6, uint32_t a7);

bool BSTAlignedScrapArrayAllocator_Allocator_Reallocate(void* a1, uint32_t a2, uint32_t a3, uint32_t a4,
                   uint32_t a5, uint32_t a6)
{
    return BSTAlignedScrapArrayAllocatorBase_Reallocate(a1, 0x10, a2, a3, a4, a5, a6);
}
}   // namespace f4m_14249bd10

// @f4 0x14249bd30
// BSTAlignedScrapArrayAllocator<16>::AllocatorFunctor::Reallocate   bstalignedscraparrayallocator.h:97
namespace f4m_14249bd40 {
struct Object {
    uint8_t unknown000[8];
    void* target;
};

void BSTAlignedScrapArrayAllocatorBase_Reallocate(void* object, uint8_t flag, uint32_t first, uint32_t second, uint32_t third, uint32_t fourth, uint32_t fifth);

void BSTAlignedScrapArrayAllocator_AllocatorFunctor_Reallocate(Object* object, uint32_t first, uint32_t second, uint32_t third, uint32_t fourth, uint32_t fifth)
{
    BSTAlignedScrapArrayAllocatorBase_Reallocate(object->target, 0x10, first, second, third, fourth, fifth);
}
}   // namespace f4m_14249bd40

// @f4 0x14249bd60
// BSTArray<BSFastNavmeshEdgeHandle,BSScrapArrayAllocator>::Remove   bstarray.inl:1040
namespace f4m_14249bd70 {
void BSTArray_Remove(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x18);
    if (count == base->size) {
        if (*reinterpret_cast<void**>(raw + 0x8) != nullptr) {
            base->size = 0;
        }
    } else {
        base->MoveItems(*reinterpret_cast<void**>(raw + 0x8), index, index + count, base->size - index - count, 0x18);
        base->size -= count;
    }
}
}   // namespace f4m_14249bd70

// @f4 0x14249be80
// BSTArray<BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_14249be90 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_2(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_2(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_14249be90

// @f4 0x14249c040
// BSTArray<BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>::SetSize   bstarray.inl:380
namespace f4m_14249c050 {
extern "C" {
bool __fastcall BSScrapArrayAllocator_Allocate(void*, uint32_t, uint32_t);
bool __fastcall BSScrapArrayAllocator_Reallocate(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
void __fastcall BSTArray_DestructItems_9(void*, uint32_t, uint32_t);
}

struct RefObj {
    virtual ~RefObj() = 0;
    volatile long refCount;
};

struct SmartPtr {
    RefObj* ptr;
    __forceinline SmartPtr() : ptr(0) {}
    __forceinline ~SmartPtr() {
        RefObj* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                delete p;
            }
        }
    }
};

struct SmartPtrScrapAlloc {
    void* scrapHeap;
    SmartPtr* data;
    uint32_t capacity;
    uint32_t pad;
};

struct SmartPtrArray : public SmartPtrScrapAlloc {
    uint32_t size;

    __forceinline void ConstructItems(uint32_t start, uint32_t count) {
        SmartPtr* p = &data[start];
        if (count != 0) {
            size_t i = count;
            do {
                new (p) SmartPtr();
                ++p;
            } while (--i);
        }
    }

    __forceinline void Clear() {
        if (data) {
            SmartPtr* p = data;
            uint32_t count = size;
            if (count != 0) {
                size_t i = count;
                do {
                    p->~SmartPtr();
                    ++p;
                } while (--i);
            }
            size = 0;
        }
    }

    // src: PC_PDB_2019 0x14249c050
    bool BSTArray_SetSize_2(uint32_t newSize);
};

bool SmartPtrArray::BSTArray_SetSize_2(uint32_t newSize) {
    bool ok = true;
    if (newSize == 0) {
        Clear();
    } else if (newSize == size) {
        ok = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            ok = BSScrapArrayAllocator_Allocate(this, newSize, sizeof(SmartPtr));
        } else {
            ok = BSScrapArrayAllocator_Reallocate(this, newSize, size, 0, 0, sizeof(SmartPtr));
        }
        if (ok) {
            ConstructItems(size, newSize - size);
        }
    } else if (newSize < size) {
        BSTArray_DestructItems_9(this, newSize, size - newSize);
    } else {
        ConstructItems(size, newSize - size);
    }
    if (ok) {
        size = newSize;
    }
    return ok;
}
}   // namespace f4m_14249c050
