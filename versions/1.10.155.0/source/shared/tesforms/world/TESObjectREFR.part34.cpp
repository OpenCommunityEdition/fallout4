#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>
#include "TESForm.h"
#include "BSExtraData.h"
#include <stdint.h>
#include "NiPoint3.h"
#include <pshpack1.h>
#include <poppack.h>
#include <float.h>
#include <stddef.h>
#include "NiRefObject.h"
#include "BSFixedString.h"
#include "BSSimpleList.h"
#include <cstdint>
#include <xmmintrin.h>
#include <atomic>
#include <math.h>
#include "NiObject.h"
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include <stdlib.h>
#include "BSScrapArray.h"
#include "ActorValueOwner.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include <new>
#include "BSIntrusiveRefCounted.h"
#include "BSPointerHandle.h"
#include "BaseFormComponent.h"
#include "TESObjectREFR.h"
#include "MemoryManager.h"
#include <utility>
#include <stdarg.h>
#include <stdio.h>

// @f4 0x14041a290
// AddUnique<BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>   bstarrayalg.h:351
namespace f4m_14041a2a0 {
struct Array_14041a2a0
{
    char pad00[8];
    void** data;      // 0x08
    char pad10[8];
    uint32_t size;    // 0x18

    int BSTArray_Add_8(void** item) throw();   // push back
    int AddUnique_4(void** item);
};

int Array_14041a2a0::AddUnique_4(void** item)
{
    int found = -1;
    for (uint32_t i = 0; i < size && found == -1; ++i)
    {
        if (data[i] == *item)
            found = i;
    }
    int result = found;
    if (found == -1)
        result = BSTArray_Add_8(item);
    return result;
}
}   // namespace f4m_14041a2a0

// @f4 0x14041ad10
// Find<BSTEventSink<BSAnimationGraphEvent> *,ArrayEqualFunctor<BSTEventSink<BSAnimationGraphEvent> *,BSTEventSink<BSAnimationGraphEvent> *>,BSTArrayHeapAllocator,BSTEventSink<BSAnimationGraphEvent> *>   bstarrayalg.h:197
namespace f4m_14041ad20 {
struct BSTEventSinkBSAnimationGraphEvent;  // BSTEventSink<BSAnimationGraphEvent>

// BSTArray<BSTEventSink<BSAnimationGraphEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSAnimationGraphEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSAnimationGraphEvent>*, BSTEventSink<BSAnimationGraphEvent>*>: tells whether two items are the same.
struct BSTEventSinkBSAnimationGraphEventEqualFunctor {
    bool operator()(const BSTEventSinkBSAnimationGraphEvent* a, const BSTEventSinkBSAnimationGraphEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_4(BSTEventSinkBSAnimationGraphEventPtrArray& array, BSTEventSinkBSAnimationGraphEvent*& key, uint32_t start, BSTEventSinkBSAnimationGraphEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBSAnimationGraphEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14041ad20

// @f4 0x14041ad60
// Find<BSTEventSink<BSAnimationGraphEvent> *,BSTArrayHeapAllocator,BSTEventSink<BSAnimationGraphEvent> *>   bstarrayalg.h:220
namespace f4m_14041ad70 {
struct BSTEventSinkBSAnimationGraphEvent;  // BSTEventSink<BSAnimationGraphEvent>

// BSTArray<BSTEventSink<BSAnimationGraphEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSAnimationGraphEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_5(BSTEventSinkBSAnimationGraphEventPtrArray& array, BSTEventSinkBSAnimationGraphEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSAnimationGraphEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14041ad70

// @f4 0x14041b0a0
// Find<BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>,ArrayEqualFunctor<BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCoun   bstarrayalg.h:197
namespace f4m_14041b0b0 {
int32_t Find_14(const void* self, const uint64_t* val, uint32_t startIdx) {
    const uint32_t size = *reinterpret_cast<const uint32_t*>(
        static_cast<const uint8_t*>(self) + 0x18);
    int32_t idx = -1;
    for (uint32_t i = startIdx; i < size && idx == -1; ++i) {
        const uint64_t* data = *reinterpret_cast<uint64_t* const*>(
            static_cast<const uint8_t*>(self) + 8);
        if (data[i] == *val) {
            idx = static_cast<int32_t>(i);
        }
    }
    return idx;
}
}   // namespace f4m_14041b0b0

// @f4 0x14041b0f0
// Find<BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator,BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount> >   bstarrayalg.h:220
namespace f4m_14041b100 {
struct LookupKey {
    const void* object;
};

struct PointerArray {
    void* vtbl;
    const void** items;
    signed char pad10[8];
    uint32_t size;
};

int Find_15(PointerArray* array, LookupKey* key)
{
    int found = -1;
    for (unsigned int index = 0; index < array->size; ++index)
    {
        if (found != -1)
            break;
        const void** slot = array->items + index;
        if (*slot == key->object)
            found = index;
    }
    return found;
}
}   // namespace f4m_14041b100

// @f4 0x1404223b0
// IsInArray<BSTEventSink<BSAnimationGraphEvent> *,ArrayEqualFunctor<BSTEventSink<BSAnimationGraphEvent> *,BSTEventSink<BSAnimationGraphEvent> *>,BSTArrayHeapAllocator,BSTEventSink<BSAnimationGraphEvent>   bstarrayalg.h:305
namespace f4m_1404223c0 {
struct BSTEventSinkBSAnimationGraphEvent;  // BSTEventSink<BSAnimationGraphEvent>

// BSTArray<BSTEventSink<BSAnimationGraphEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSAnimationGraphEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSAnimationGraphEvent>*, BSTEventSink<BSAnimationGraphEvent>*>: tells whether two items are the same.
struct BSTEventSinkBSAnimationGraphEventEqualFunctor {
    bool operator()(const BSTEventSinkBSAnimationGraphEvent* a, const BSTEventSinkBSAnimationGraphEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_3(BSTEventSinkBSAnimationGraphEventPtrArray& array, BSTEventSinkBSAnimationGraphEvent*& key, BSTEventSinkBSAnimationGraphEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBSAnimationGraphEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_1404223c0

// @f4 0x140422410
// IsInArray<BSTEventSink<BSAnimationGraphEvent> *,BSTArrayHeapAllocator,BSTEventSink<BSAnimationGraphEvent> *>   bstarrayalg.h:310
namespace f4m_140422420 {
struct BSTEventSinkBSAnimationGraphEvent;  // BSTEventSink<BSAnimationGraphEvent>

// BSTArray<BSTEventSink<BSAnimationGraphEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSAnimationGraphEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_4(BSTEventSinkBSAnimationGraphEventPtrArray& array, BSTEventSinkBSAnimationGraphEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSAnimationGraphEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140422420

// @f4 0x140422a30
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned short,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsig   bstscattertable.h:438
namespace f4m_140422a40 {
// src: PC_PDB_2019 0x140422a40

struct Entry_140422a40 {
    uint16_t key;
    bool     value;
    uint8_t  pad03[5];
    Entry_140422a40* next;
};

struct Table_140422a40 {
    uint32_t uiUnknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    Entry_140422a40* pTerminator;
};

namespace BSCRC32 { void GenerateCRC(uint32_t& auiResult, uint32_t auiKey, uint32_t auiMode); }
extern "C" Entry_140422a40* BSTScatterTableKernel_GetNewEntry(Table_140422a40* apThis, Entry_140422a40* apTable);

bool BSTScatterTableKernel_SetAt(Table_140422a40* apThis, Entry_140422a40* apTable, uint32_t auiHashValue, uint16_t const& arKey, bool const& arValue, void* apFunctor)
{
    (void)apFunctor;
    bool result = false;
    if (apTable)
    {
        uint32_t uiIndex = (apThis->uiSize - 1) & auiHashValue;
        Entry_140422a40* pEntry = &apTable[uiIndex];
        uint16_t wanted = arKey;

        if (!pEntry->next)
        {
            Entry_140422a40* pOld = pEntry;
            Entry_140422a40* pTerm = apThis->pTerminator;
            pOld->key = wanted;
            pOld->value = arValue;
            pOld->next = pTerm;
            --apThis->uiFree;
            result = true;
        }
        else
        {
            Entry_140422a40* pCur = pEntry;
            Entry_140422a40* pFound = 0;
            do
            {
                if (pCur->key == wanted)
                {
                    pFound = pCur;
                    break;
                }
                pCur = pCur->next;
            } while (pCur != apThis->pTerminator);

            if (pFound)
            {
                pFound->value = arValue;
                result = true;
            }
            else
            {
            Entry_140422a40* pNew = BSTScatterTableKernel_GetNewEntry(apThis, apTable);
            if (pNew)
            {
                uint32_t crc;
                BSCRC32::GenerateCRC(crc, pEntry->key, 0);
                uint32_t uiNewIndex = (apThis->uiSize - 1) & crc;
                Entry_140422a40* pNewEntry = &apTable[uiNewIndex];

                if (pEntry == pNewEntry)
                {
                    Entry_140422a40* pOld = pEntry;
                    Entry_140422a40* pNext = pOld->next;
                    pNew->key = arKey;
                    pNew->value = arValue;
                    pNew->next = pNext;
                    pOld->next = pNew;
                }
                else
                {
                    Entry_140422a40* pPrev = pNewEntry;
                    while (pPrev->next != pEntry)
                        pPrev = pPrev->next;

                    memcpy_s(pNew, sizeof(Entry_140422a40), pEntry, sizeof(Entry_140422a40));
                    pPrev->next = pNew;
                    Entry_140422a40* pOld = pEntry;
                    uint16_t k = arKey;
                    Entry_140422a40* pTerm = apThis->pTerminator;
                    pOld->key = k;
                    pOld->value = arValue;
                    pOld->next = pTerm;
                }
                result = true;
            }
            }
        }
    }
    return result;
}
}   // namespace f4m_140422a40

// @f4 0x140422da0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned short,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigne   bstscattertable.h:1058
namespace f4m_140422db0 {
// BSTScatterTableBase_SetAtImpl: inserts a key and its value into a scatter table keyed by 16-bit values, growing the table until the
// insertion succeeds; the caller's out flag is passed on to each attempt.


void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);  // the engine's hash of a 32-bit key

inline uint32_t HashKey(const uint16_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

class TableValue;  // the value type, passed through by reference only

// A BSTScatterTable keyed by 16-bit values; a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Entry;

    // Inserts into a table with room; false when it has none. The last argument is a one-byte out flag.
    bool BSTScatterTableKernel_SetAt(Entry* table, uint32_t hash, const uint16_t& key, const TableValue& value, bool& flag);
    void BSTScatterTableBase_Rehash();  // grows the table
    void BSTScatterTableBase_SetAtImpl(const uint16_t& key, const TableValue& value, bool& flag);

    unsigned char unknown000[0x20];
    Entry* entries;
};

void ScatterTable::BSTScatterTableBase_SetAtImpl(const uint16_t& key, const TableValue& value, bool& flag)
{
    uint32_t hash = HashKey(key);
    while (!BSTScatterTableKernel_SetAt(entries, hash, key, value, flag))
        BSTScatterTableBase_Rehash();
}
}   // namespace f4m_140422db0

// @f4 0x140424a00
// BSScrapArray<BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount> >::BSScrapArray<BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount> >   bsscraparray.inl:35
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_140424a10 {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSScrapArray_ctor_7(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, count, 8);
    return storage;
}
}   // namespace f4m_140424a10
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x140424af0
// BSTArray<BSTEventSource<BSAnimationGraphEvent> *,BSScrapArrayAllocator>::BSTArray<BSTEventSource<BSAnimationGraphEvent> *,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_140424b00 {
// A scratch-memory allocator: a block pointer, a second pointer and a capacity.
class BSScrapArrayAllocator {
public:
    void* field_00;
    void* field_08;
    uint32_t field_10;
};

struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t itemSize);

// Constructs an empty scratch array and reserves room for the requested number of eight byte items.
ScrapArray* BSTArray_ctor_3(ScrapArray* array, uint32_t capacity)
{
    array->allocator.field_00 = 0;
    array->allocator.field_08 = 0;
    array->allocator.field_10 = 0;
    BSTArrayBase_ctor(&array->base);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    BSTArrayBase_InitialReserve(&array->base, functor, capacity, 8);
    return array;
}
}   // namespace f4m_140424b00

// @f4 0x140424b60
// BSTArray<DECAL_CREATION_DATA *,BSTArrayHeapAllocator>::BSTArray<DECAL_CREATION_DATA *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140424b70 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_4(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140424b70

// @f4 0x140424d40
// BSTArray<BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>::BSTArray<BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>   bstarray.inl:56
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_140424d50 {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSTArray_ctor_12(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, count, 8);
    return storage;
}
}   // namespace f4m_140424d50
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x140426480
// BSTArray<BSTEventSource<BSAnimationGraphEvent> *,BSScrapArrayAllocator>::~BSTArray<BSTEventSource<BSAnimationGraphEvent> *,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_140426490 {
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

    void BSTArray_dtor_4();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_4()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_140426490

// @f4 0x140426620
// BSTArray<BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>::~BSTArray<BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_140426630 {
void BSTArray_Clear(void*, unsigned char);
void BSTArrayBase_dtor(void*);

void BSTArray_dtor_12(void* apArg1)
{
    BSTArray_Clear(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x18));
}
}   // namespace f4m_140426630

// @f4 0x140428d80
// BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>::`scalar deleting destructor'
namespace f4m_140428d90 {
// Releases the object held by a smart pointer and reports the release to the
// allocation tracker.  The tracker is bypassed while its state is 2.

extern "C" {
void BipedAnim_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* tracker, void* state);
void MemoryManager_Deallocate(void* tracker, void* ptr, void* tag);
extern int DAT_1438cce00;
extern char DAT_1438cc980;
}

extern "C" long _InterlockedDecrement(volatile long* value);

struct RefCounted {
    long refCount;
};

struct ManagedPointer {
    RefCounted* object;

    ManagedPointer* BSTSmartPointer_scalar_deleting_destructor(unsigned int flags);
};

ManagedPointer* ManagedPointer::BSTSmartPointer_scalar_deleting_destructor(unsigned int flags) {
    RefCounted* object = this->object;
    if (object) {
        if (_InterlockedDecrement(&object->refCount) == 0) {
            BipedAnim_dtor(object);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
        }
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_140428d90

// @f4 0x1404293a0
// BSTArray<BSTEventSink<BSAnimationGraphEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1404293b0 {
struct BSTEventSinkBSAnimationGraphEvent;  // BSTEventSink<BSAnimationGraphEvent>

// BSTArray<BSTEventSink<BSAnimationGraphEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSAnimationGraphEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_10(BSTEventSinkBSAnimationGraphEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkBSAnimationGraphEventPtrArray::BSTArray_Add_10(BSTEventSinkBSAnimationGraphEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkBSAnimationGraphEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkBSAnimationGraphEvent**>(data)[index]) BSTEventSinkBSAnimationGraphEvent*(item);
    }
    return index;
}
}   // namespace f4m_1404293b0

// @f4 0x140429750
// BSTArray<BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_140429760 {
class ScrapHeap; // src: PDB 1.10.155

// The object held by an intrusive smart pointer; its first word is the ref count.  // src: PDB 1.10.155
struct BipedAnim
{
    volatile long refCount;
};

// BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>  // src: PDB 1.10.155
struct BipedAnimPtr
{
    BipedAnim* pPtr;
};

// BSScrapArrayAllocator  // src: PDB 1.10.155
struct BSScrapArrayAllocator
{
    ScrapHeap* pScrapHeap;
    BipedAnimPtr* pBuffer;
    uint32_t uiAllocSize;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>  // src: PDB 1.10.155
struct ScrapAllocatorFunctor
{
    const void* vftable;
    BSScrapArrayAllocator* pAllocator;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>::`vftable'  // src: PDB 1.10.155
extern const unsigned char DAT_142c49db8[];

// BSTArrayBase::AddUninitialized  // src: PDB 1.10.155
uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* base, ScrapAllocatorFunctor* functor, uint32_t allocSize, uint32_t itemSize);

// BSTArray<BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>  // src: PDB 1.10.155
struct BipedAnimScrapArray
{
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// BSTArray<BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>::Add  // src: PDB 1.10.155
uint32_t BSTArray_Add_8(BipedAnimScrapArray* array, const BipedAnimPtr* value)
{
    ScrapAllocatorFunctor functor;
    functor.vftable = DAT_142c49db8;
    functor.pAllocator = &array->allocator;
    uint32_t index = BSTArrayBase_AddUninitialized(&array->base, &functor, array->allocator.uiAllocSize, 8u);
    if (index != 0xFFFFFFFFu)
    {
        BipedAnimPtr* dest = &array->allocator.pBuffer[index];
        if (dest != nullptr)
        {
            dest->pPtr = value->pPtr;
            if (value->pPtr != nullptr)
                _InterlockedIncrement(&value->pPtr->refCount);
        }
    }
    return index;
}
}   // namespace f4m_140429760

// @f4 0x140429be0
// BSTArray<BSTEventSink<BSAnimationGraphEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140429bf0 {
struct BSTEventSinkBSAnimationGraphEvent;  // BSTEventSink<BSAnimationGraphEvent>

// BSTArray<BSTEventSink<BSAnimationGraphEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSAnimationGraphEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSAnimationGraphEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSAnimationGraphEvent*));
}
}   // namespace f4m_140429bf0

// @f4 0x140429ca0
// BSTArray<BSTEventSource<BSAnimationGraphEvent> *,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140429cb0 {
struct BSTEventSourceBSAnimationGraphEvent;  // BSTEventSource<BSAnimationGraphEvent>
class ScrapHeap;

// BSTArray<BSTEventSource<BSAnimationGraphEvent>*, BSScrapArrayAllocator>
struct BSTEventSourceBSAnimationGraphEventPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSourceBSAnimationGraphEventPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSourceBSAnimationGraphEvent*));
}
}   // namespace f4m_140429cb0

// @f4 0x140429ea0
// BSTArray<BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140429eb0 {
struct BSTSmartPointerBipedAnimBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>
class ScrapHeap;

// BSTArray<BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>
struct BSTSmartPointerBipedAnimBSTSmartPointerIntrusiveRefCountArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerBipedAnimBSTSmartPointerIntrusiveRefCountArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_140429eb0

// @f4 0x14042a0e0
// BSTArray<BSTEventSink<BSAnimationGraphEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_14042a0f0 {
struct BSTEventSinkBSAnimationGraphEvent;  // BSTEventSink<BSAnimationGraphEvent>

// BSTArray<BSTEventSink<BSAnimationGraphEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSAnimationGraphEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSAnimationGraphEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14042a0f0

// @f4 0x14042a170
// BSTArray<BSTEventSource<BSAnimationGraphEvent> *,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_14042a180 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_2(bool enable);
};

void NiCamera::BSTArray_Clear_2(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_14042a180

// @f4 0x14042a300
// BSTArray<BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_14042a310 {
class MemoryManager
{
public:
    void Deallocate(void* memory, bool aligned);
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

struct SharedData;
void BipedAnim_dtor(SharedData* data);

struct SharedData
{
    long refCount;

    ~SharedData() { BipedAnim_dtor(this); }

    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(memory, false);
    }
};

class BSScrapArrayAllocator
{
public:
    void* heap;
    void* data;
    uint32_t capacity;
};

struct SharedDataArray : BSScrapArrayAllocator, BSTArrayBase
{
    void BSScrapArrayAllocator_Deallocate();
    void BSTArray_Clear(bool freeMemory);
};

// Releases every element, optionally frees the block, and empties the array.
void SharedDataArray::BSTArray_Clear(bool freeMemory)
{
    SharedData** items = static_cast<SharedData**>(data);
    if (items)
    {
        uint32_t count = size;
        for (uint32_t i = 0; i < count; ++i)
        {
            SharedData* item = items[i];
            if (item && _InterlockedDecrement(&item->refCount) == 0)
                delete item;
        }
        if (freeMemory)
            BSScrapArrayAllocator_Deallocate();
        size = 0;
    }
}
}   // namespace f4m_14042a310

// @f4 0x14042a9b0
// BSTArray<BSTEventSource<BSAnimationGraphEvent> *,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_14042a9c0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_2()
{
}
}   // namespace f4m_14042a9c0

// @f4 0x14042aa30
// BSTArray<BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_14042aa40 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager*, int*);
void MemoryManager_Deallocate(MemoryManager*, void*, bool);

class BipedAnim {
public:
    long refCount;
    void BipedAnim_dtor() throw();
    ~BipedAnim() { BipedAnim_dtor(); }
    static void operator delete(void* storage) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, storage, false);
    }
};

class ScrapHeap;
class BSScrapArrayAllocator {
protected:
    ScrapHeap* allocator;
    void* data;
    unsigned capacity;
};

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy> class BSTSmartPointer {
    T* pPtr;
public:
    ~BSTSmartPointer() {
        T* entry = pPtr;
        if (entry && _InterlockedDecrement(&entry->refCount) == 0)
            delete entry;
    }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

typedef BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> BipedPtr;

template<>
// src: PC_PDB_2019 0x14042aa40
void BSTArray<BipedPtr, BSScrapArrayAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    BipedPtr* next = static_cast<BipedPtr*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~BipedPtr();
}
}   // namespace f4m_14042aa40

// @f4 0x14042b870
// BSTArray<BSTEventSource<BSAnimationGraphEvent> *,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_14042b880 {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray14042b880 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray14042b880::BSTArray_InitialReserve(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_14042b880

// @f4 0x14042b930
// BSTArray<BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_14042b940 {
struct DispatchView14042b940 { const void* dispatch; void* receiver; };
extern const char DAT_142c49db8[];
void BSTArrayBase_InitialReserve(void* storage, const DispatchView14042b940* view, uint32_t index, uint32_t width);

void BSTArray_InitialReserve_4(void* self, uint32_t index)
{
    DispatchView14042b940 view = { DAT_142c49db8, self };
    BSTArrayBase_InitialReserve(static_cast<unsigned char*>(self) + 0x18, &view, index, 8);
}
}   // namespace f4m_14042b940

// @f4 0x14042bea0
// BSTArray<BSTEventSink<BSAnimationGraphEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_14042beb0 {
struct BSTEventSinkBSAnimationGraphEvent;  // BSTEventSink<BSAnimationGraphEvent>

// BSTArray<BSTEventSink<BSAnimationGraphEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSAnimationGraphEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSAnimationGraphEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSAnimationGraphEvent*));
}
}   // namespace f4m_14042beb0

// @f4 0x14042e1a0
// BSTArray<BSTEventSink<BSAnimationGraphEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_14042e1b0 {
struct BSTEventSinkBSAnimationGraphEvent;  // BSTEventSink<BSAnimationGraphEvent>

// BSTArray<BSTEventSink<BSAnimationGraphEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSAnimationGraphEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast_2(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkBSAnimationGraphEventPtrArray::BSTArray_RemoveFast_2(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, sizeof(BSTEventSinkBSAnimationGraphEvent*));
    size -= count;
}
}   // namespace f4m_14042e1b0

// @f4 0x14042f9b0
// BSTArray<BSTEventSink<BSAnimationGraphEvent> *,BSTArrayHeapAllocator>::end   bstarray.inl:308
namespace f4m_14042f9c0 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_end_2(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace f4m_14042f9c0

// @f4 0x14042fa40
// BSTArray<BSTEventSource<BSAnimationGraphEvent> *,BSScrapArrayAllocator>::end   bstarray.inl:308
namespace f4m_14042fa50 {
struct Object
{
    uint8_t unknown000[0x8];
    uint64_t* entries;
    uint8_t unknown010[0x8];
    uint32_t count;

    uint64_t** BSTArray_end_5(uint64_t** result);
};

uint64_t** Object::BSTArray_end_5(uint64_t** result)
{
    if (count == 0)
    {
        *result = 0;
        return result;
    }
    *result = entries + count;
    return result;
}
}   // namespace f4m_14042fa50

// @f4 0x14042fbf0
// BSTArray<BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>::end   bstarray.inl:308
namespace f4m_14042fc00 {
uint64_t BSTArray_end_14(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x18);
    if (!(value1 != 0)) {
        *reinterpret_cast<uint64_t*>(arg2) = 0;
        return arg2;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    *reinterpret_cast<uint64_t*>(arg2) = value2 + (static_cast<uint64_t>(value1) * 8);
    return arg2;
}
}   // namespace f4m_14042fc00
