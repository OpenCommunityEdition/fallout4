#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <emmintrin.h>
#include <atomic>
#include "BSFixedString.h"
#include "BSScrapArray.h"
#include <new>
#include "NiObject.h"
#include <stdint.h>
#include <stdlib.h>
#include <windows.h>
#include "hkPlanarPrelude.h"

// @f4 0x141609c40
// AllocateSufficient<BSTTuple<BSFixedString,BSFixedString>,BSScrapArrayAllocator>   bstarrayalg.h:162
namespace f4m_141609c50 {
struct BSTTupleBSFixedStringBSFixedString;  // BSTTuple<BSFixedString,BSFixedString>
class ScrapHeap;

// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSTTuple<BSFixedString,BSFixedString>, BSScrapArrayAllocator>
struct BSTTupleBSFixedStringBSFixedStringArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    
};

// Grows the block so that count more items fit.  src: modding community (Buffout 4 PDB)
void AllocateSufficient(BSTTupleBSFixedStringBSFixedStringArrayScrap& array, uint32_t count)
{
    uint32_t needed = array.size + count;
    if (needed > array.capacity) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(&array);
        BSTArrayBase_SetAllocSize(array, allocator, array.capacity, needed, 16  /* sizeof(BSTTuple<BSFixedString,BSFixedString>) */);
    }
}
}   // namespace f4m_141609c50

// @f4 0x141609c80
// AllocateSufficient<BSTTuple<BSFixedString,BSFixedString>,BSTArrayHeapAllocator>   bstarrayalg.h:162
namespace f4m_141609c90 {
// The same machine code as AllocateSufficient<BSTTuple<bhkCollisionQueryResultHandle,float>,BSTArrayHeapAllocator>(BSTArray<BSTTuple<bhkCollisionQueryResultHandle,float>,BSTArrayHeapAllocator>&,uint) (0x1410146f0); the declarations below are named after that copy's types.

struct BSTTupleBhkCollisionQueryResultHandleFloat;  // BSTTuple<bhkCollisionQueryResultHandle,float>
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSTTuple<bhkCollisionQueryResultHandle,float>, BSTArrayHeapAllocator>
struct BSTTupleBhkCollisionQueryResultHandleFloatArray : BSTArrayHeapAllocator, BSTArrayBase {
    
};

// Grows the block so that count more items fit.  src: modding community (Buffout 4 PDB)
void AllocateSufficient_f(BSTTupleBhkCollisionQueryResultHandleFloatArray& array, uint32_t count)
{
    uint32_t needed = array.size + count;
    if (needed > array.capacity) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array);
        BSTArrayBase_SetAllocSize(array, allocator, array.capacity, needed, 16  /* sizeof(BSTTuple<bhkCollisionQueryResultHandle,float>) */);
    }
}
}   // namespace f4m_141609c90

// @f4 0x14160a260
// Find<BSTSmartPointer<BSAnimationGraphChannel,BSTSmartPointerIntrusiveRefCount>,bool __cdecl(BSTSmartPointer<BSAnimationGraphChannel,BSTSmartPointerIntrusiveRefCount>,BSFixedString const &),BSTArrayHea   bstarrayalg.h:197
namespace f4m_14160a270 {
struct ReferencedEntry {
    void* dispatch;
    long referenceCount;
};

struct EntryReference {
    ReferencedEntry* entry;

    EntryReference(const EntryReference& source) : entry(source.entry)
    {
        if (source.entry)
            _InterlockedIncrement(&source.entry->referenceCount);
    }
};

struct SearchContext;
typedef bool (*EntryPredicate)(EntryReference entry, SearchContext* context);

struct EntryArray {
    EntryReference* entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    uint32_t Find_f(SearchContext* context, uint32_t first, EntryPredicate predicate);
};

uint32_t EntryArray::Find_f(SearchContext* context, uint32_t first, EntryPredicate predicate)
{
    const uint32_t end = count;
    const uint32_t missing = uint32_t(-1);
    uint32_t found = missing;
    for (uint32_t index = first; index < end && found == missing; ++index)
    {
        if (predicate(entries[index], context))
            found = index;
    }
    return found;
}
}   // namespace f4m_14160a270

// @f4 0x14160a2f0
// Find<BSAnimationGraphManager::DependentManagerSmartPtr,ArrayEqualFunctor<BSAnimationGraphManager::DependentManagerSmartPtr,BSTSmartPointer<BSAnimationGraphManager,BSTSmartPointerIntrusiveRefCount> >,B   bstarrayalg.h:197
namespace f4m_14160a300 {
// src: REASONED searches for the key after clearing the tag bit on each stored value.
uint32_t FindUntaggedKeyAt0(const BSTArrayHeapAllocator* entries, const uintptr_t* key, uint32_t start) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = start; i < base->size && result == UINT32_MAX; ++i) {
        const uintptr_t* data = static_cast<const uintptr_t*>(entries->data);
        if (*key == (data[static_cast<size_t>(i)] & ~uintptr_t(1))) {
            result = i;
        }
    }
    return result;
}
}   // namespace f4m_14160a300

// @f4 0x14160a340
// Find<BSAnimationGraphManager::DependentManagerSmartPtr,BSTArrayHeapAllocator,BSTSmartPointer<BSAnimationGraphManager,BSTSmartPointerIntrusiveRefCount> >   bstarrayalg.h:220
namespace f4m_14160a350 {
// An element of the dependent-manager array is an intrusive smart pointer;
// its low bit is a tag that must be cleared before comparing.
struct AnimationGraphManagerSmartPtr {
    uintptr_t pPtr;
};

// The array of dependent managers.  // src: PDB 1.10.155
struct DependentManagerArray {
    const uintptr_t* pBuffer; // 0x00
    uint64_t allocatorData;   // 0x08
    uint32_t size;            // 0x10
};

// Finds a dependent manager in the array, returning -1 when it is absent.
// Real name: BSTArray<BSAnimationGraphManager::DependentManagerSmartPtr,
// BSTArrayHeapAllocator>::Find  // src: PDB 1.10.155
int Find_2(const DependentManagerArray* arArray,
                  const AnimationGraphManagerSmartPtr* arValue)
{
    uint32_t iSize = arArray->size;
    int result = -1;
    uint32_t index = 0;

    if (iSize != 0) {
        uintptr_t byteOffset = 0;
        do {
            if (result != -1)
                break;
            uintptr_t raw = *(const uintptr_t*)((const char*)arArray->pBuffer + byteOffset);
            if (arValue->pPtr == (raw & ~(uintptr_t)1))
                result = (int)index;
            ++index;
            byteOffset += sizeof(uintptr_t);
        } while (index < iSize);
    }
    return result;
}
}   // namespace f4m_14160a350

// @f4 0x14160a400
// IsInArray<BSTSmartPointer<BSAnimationGraphChannel,BSTSmartPointerIntrusiveRefCount>,bool __cdecl(BSTSmartPointer<BSAnimationGraphChannel,BSTSmartPointerIntrusiveRefCount>,BSFixedString const &),BSTArr   bstarrayalg.h:305
namespace f4m_14160a410 {
int Find_f(void* a, void* b, void* c, void* d);

// src: reasoned; true when Find_f (with a null third argument) finds an index (not -1). Name unknown.
bool IsInArray_f(void* a, void* b, void* d)
{
    return Find_f(a, b, 0, d) != -1;
}
}   // namespace f4m_14160a410

// @f4 0x14160b570
// ReverseFind<BSTSmartPointer<BSAnimationGraphChannel,BSTSmartPointerIntrusiveRefCount>,bool __cdecl(BSTSmartPointer<BSAnimationGraphChannel,BSTSmartPointerIntrusiveRefCount>,BSFixedString const &),BSTA   bstarrayalg.h:278
namespace f4m_14160b580 {
// src: PC_PDB_2019 0x14160b580

class BSAnimationGraphChannel
{
public:
    void* unk00;             // 0x00
    volatile long refCount;  // 0x08
};

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& rhs) : pObject(rhs.pObject)
    {
        if (rhs.pObject)
            _InterlockedIncrement(&rhs.pObject->refCount);
    }

    T* pObject;  // 0x00
};

namespace BSStringPool
{
    struct Entry;
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

template <class T, class P, class Allocator, class Key>
unsigned int ReverseFind(const BSTArray<T, Allocator>& arArray, const Key& arValue, P& arFunctor)
{
    unsigned int i = arArray.size - 1;
    unsigned int found = (unsigned int)-1;
    if (i != found)
    {
        do
        {
            if (found != (unsigned int)-1)
                break;
            if (arFunctor(((T*)arArray.data)[i], arValue))
                found = i;
            --i;
        } while (i != (unsigned int)-1);
    }
    return found;
}

typedef BSTSmartPointer<BSAnimationGraphChannel, BSTSmartPointerIntrusiveRefCount> ChannelPtr;
typedef BSTArray<ChannelPtr, BSTArrayHeapAllocator> ChannelArray;
typedef bool ChannelPredicate(ChannelPtr, const BSFixedString&);

template unsigned int ReverseFind<ChannelPtr, ChannelPredicate, BSTArrayHeapAllocator, BSFixedString>(
    const ChannelArray& arArray, const BSFixedString& arValue, ChannelPredicate& arFunctor);
}   // namespace f4m_14160b580

// @f4 0x14160bdb0
// BSTArray<BSAnimationGraphManager::DependentManagerSmartPtr,BSTArrayHeapAllocator>::BSTArray<BSAnimationGraphManager::DependentManagerSmartPtr,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_14160bdc0 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_4: construct the array allocator and base, then return it.
void* BSTArray_ctor_4(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_14160bdc0

// @f4 0x14160c200
// BSTArray<BSAnimationGraphManager::DependentManagerSmartPtr,BSTArrayHeapAllocator>::~BSTArray<BSAnimationGraphManager::DependentManagerSmartPtr,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_14160c210 {
typedef uint64_t code_t(...);


void BSTArrayBase_dtor(uint64_t);
void BSTArrayHeapAllocator_Deallocate(uint64_t) throw();
void BSTArrayHeapAllocator_dtor(uint64_t);

void BSTArray_dtor_3(uint64_t *a1)
{
  int * __restrict pi1;
  uint64_t *pu3;
  uint64_t *pu2;
  uint64_t u4;
  
  pu3 = (uint64_t *)*a1;
  if (pu3 != (uint64_t *)0x0) {
    if (*(uint32_t *)(0x2 + a1) != 0) {
      u4 = (uint64_t)*(uint32_t *)(a1 + 2);
      do {
        *pu3 = *pu3 & 0xfffffffffffffffe;
        pu2 = (uint64_t *)*pu3;
        if (*pu3 != 0) {
          pi1 = (int *)(pu2 + 1); if (_InterlockedDecrement((long *)pi1) == 0) {
            (**(code_t **)*pu2)(pu2,1);
          }
        }
        u4 = u4 - 1;
        pu3 = pu3 + 1;
      } while (u4);
    }
    BSTArrayHeapAllocator_Deallocate((uint64_t)(a1));
    *(uint32_t *)(a1 + 2) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(a1 + 2));
  BSTArrayHeapAllocator_dtor((uint64_t)(a1));
  return;
}
}   // namespace f4m_14160c210

// @f4 0x14160c720
// BSAnimationGraphManager::DependentManagerSmartPtr::`scalar deleting destructor'
namespace f4m_14160c730 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

typedef void (*FUN_VTABLE_DTOR_14160c730)(void*, int);

struct RefCounted_14160c730 {
    void** vtable;
    volatile long refCount;
};

extern "C" void* BSAnimationGraphManager_DependentManagerSmartPtr_scalar_deleting_destructor(uint64_t* self, int flags)
{
    *self &= 0xFFFFFFFFFFFFFFFEULL;
    RefCounted_14160c730* obj = reinterpret_cast<RefCounted_14160c730*>(*self);
    if (obj != nullptr) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            FUN_VTABLE_DTOR_14160c730 dtor =
                reinterpret_cast<FUN_VTABLE_DTOR_14160c730>(obj->vtable[0]);
            dtor(obj, 1);
        }
    }
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2U) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_14160c730

// @f4 0x14160caf0
// BSTArray<BSAnimationGraphManager::DependentManagerSmartPtr,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14160cb00 {
struct BSAnimationGraphManager_DependentManagerSmartPtr;  // BSAnimationGraphManager::DependentManagerSmartPtr

// BSTArray<BSAnimationGraphManager::DependentManagerSmartPtr, BSTArrayHeapAllocator>
struct BSAnimationGraphManager_DependentManagerSmartPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSAnimationGraphManager_DependentManagerSmartPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSAnimationGraphManager::DependentManagerSmartPtr) */);
}
}   // namespace f4m_14160cb00

// @f4 0x14160cd60
// BSTArray<BSAnimationGraphManager::DependentManagerSmartPtr,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_14160cd70 {
// src: reasoned name (BSTArray<T>::Clear(bool freeMemory) shape): releases every tagged smart pointer in the array
// (low bit = tag, cleared first), optionally frees the block, and empties it.

class TaggedObject14160cd70
{
public:
    virtual ~TaggedObject14160cd70();

    volatile long refCount;   // 08
};

// A smart pointer whose low bit carries a flag.
struct TaggedPtr14160cd70
{
    ~TaggedPtr14160cd70()
    {
        bits &= ~(uintptr_t)1;
        TaggedObject14160cd70* object = (TaggedObject14160cd70*)bits;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }

    uintptr_t bits;
};

class TaggedPtrArray14160cd70 : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    void Clear(bool freeMemory);
};

void TaggedPtrArray14160cd70::Clear(bool freeMemory)
{
    TaggedPtr14160cd70* items = (TaggedPtr14160cd70*)data;
    if (items) {
        uint32_t count = size;
        for (uint32_t i = 0; i < count; ++i) {
            items->~TaggedPtr14160cd70();
            ++items;
        }
        if (freeMemory)
            Deallocate();
        size = 0;
    }
}
}   // namespace f4m_14160cd70

// @f4 0x14160cfb0
// BSTArray<BSAnimationGraphManager::DependentManagerSmartPtr,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_14160cfc0 {
struct RefCountedObject
{
    virtual void unk00(int flags) = 0;

    long refCount;
};

struct TaggedPointerArray_14160cfc0
{
    uint64_t* items;
};

void BSTArray_DestructItems_3(TaggedPointerArray_14160cfc0* array, uint32_t startIndex, uint32_t count)
{
    uint64_t* slot = &array->items[startIndex];
    for (uint32_t i = 0; i < count; ++i)
    {
        *slot &= 0xfffffffffffffffeULL;
        RefCountedObject* object = (RefCountedObject*)*slot;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            object->unk00(1);
        ++slot;
    }
}
}   // namespace f4m_14160cfc0

// @f4 0x14160d370
// BSTArray<BSAnimationGraphManager::DependentManagerSmartPtr,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_14160d380 {
struct BSAnimationGraphManager_DependentManagerSmartPtr;  // BSAnimationGraphManager::DependentManagerSmartPtr

// BSTArray<BSAnimationGraphManager::DependentManagerSmartPtr, BSTArrayHeapAllocator>
struct BSAnimationGraphManager_DependentManagerSmartPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSAnimationGraphManager_DependentManagerSmartPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(BSAnimationGraphManager::DependentManagerSmartPtr) */);
}
}   // namespace f4m_14160d380

// @f4 0x14160d9a0
// BSTArray<BSAnimationGraphManager::DependentManagerSmartPtr,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_14160d9b0 {
struct Counted_14160d9b0
{
    virtual void* Delete(uint32_t flags);
    volatile long refCount;         // 0x08
};

struct Slot_14160d9b0
{
    uint64_t bits;

    ~Slot_14160d9b0() throw()
    {
        bits &= 0xfffffffffffffffeull;
        Counted_14160d9b0* object = (Counted_14160d9b0*)bits;
        if (object)
        {
            if (_InterlockedDecrement(&object->refCount) == 0)
                object->Delete(1);
        }
    }
};

class SlotArray_14160d9b0
{
public:
    Slot_14160d9b0* data;           // 0x00
    uint32_t capacity;              // 0x08
    uint32_t pad0c;
    BSTArrayBase base;              // 0x10

    void BSTArray_Remove_2(uint32_t index, uint32_t count);
};

void SlotArray_14160d9b0::BSTArray_Remove_2(uint32_t index, uint32_t count)
{
    if (count == base.size)
    {
        if (data)
        {
            Slot_14160d9b0* it = data;
            if (base.size)
            {
                uint64_t i = base.size;
                do
                {
                    it->~Slot_14160d9b0();
                    ++it;
                    --i;
                } while (i != 0);
            }
            base.size = 0;
        }
        return;
    }
    Slot_14160d9b0* it = data + index;
    if (count)
    {
        uint64_t i = count;
        do
        {
            it->~Slot_14160d9b0();
            ++it;
            --i;
        } while (i != 0);
    }
    base.MoveItems(data, index, index + count, base.size - index - count, 8);
    base.size -= count;
}
}   // namespace f4m_14160d9b0
