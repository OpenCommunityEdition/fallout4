#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <atomic>
#include <float.h>
#include <new>
#include "NiPoint3.h"
#include "MemoryManager.h"
#include <xmmintrin.h>
#include "BSTArray_inst.h"
#include "BSScrapArray.h"
#include "BSTSmartPointer_BSPathingCell_BSTSmartPointerIntrusiveRefCount.h"
#include <string.h>
#include <stddef.h>
#include "BSPathingLocation.h"
#include <windows.h>
#include <cstdint>

// @f4 0x1407725b0
// BSTHashMap<PathingCellInfo,BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable>::BSTHashMap<PathingCellInfo,BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiveRefCoun   bsthashmap.h:455
namespace f4m_1407725c0 {
void BSTScatterTableBase_ctor(void*);

void* BSTHashMap_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor(ptr);
    return apArg1;
}
}   // namespace f4m_1407725c0

// @f4 0x1407725d0
// BSTHashMapBase<BSTHashMapTraits<PathingCellInfo,BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable<PathingCellInfo,BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiv   bsthashmap.h:153
namespace f4m_1407725e0 {
void BSTScatterTableBase_ctor(void*);

void* BSTHashMapBase_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor(ptr);
    return apArg1;
}
}   // namespace f4m_1407725e0

// @f4 0x140772d60
// BSTArray<BSTTuple<unsigned __int64,BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiveRefCount> >,BSTArrayHeapAllocator>::~BSTArray<BSTTuple<unsigned __int64,BSTSmartPointer<PathingCell,BSTSmartPoint   bstarray.inl:155
namespace f4m_140772d70 {
struct RefCountedObject {
    virtual void DeleteThis(uint32_t flags);
    uint32_t refCount;
};

struct RefCountedEntry {
    void* key;
    RefCountedObject* value;
};

struct RefCountedArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

void BSTArray_dtor(RefCountedArray* array)
{
    if (array->allocator.data) {
        uint32_t count = array->base.size;
        if (count != 0) {
            size_t remaining = count;
            RefCountedEntry* entry = static_cast<RefCountedEntry*>(array->allocator.data);
            do {
                RefCountedObject* object = entry->value;
                if (object && _InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0) {
                    object->DeleteThis(1);
                }
                ++entry;
            } while (--remaining != 0);
        }
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}
}   // namespace f4m_140772d70

// @f4 0x140773110
// BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_140773120 {
// A reference-counted object; slot 0 is its deleting destructor.
struct RefCounted140773120 {
    virtual void DeleteThis(uint32_t flags);
    long refCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer140773120 {
    RefCounted140773120* object;

    SmartPointer140773120* BSTSmartPointer_op_assign_2(const SmartPointer140773120& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer140773120* SmartPointer140773120::BSTSmartPointer_op_assign_2(const SmartPointer140773120& other)
{
    RefCounted140773120* newObject = other.object;
    RefCounted140773120* oldObject = object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
        {
            _InterlockedIncrement(&newObject->refCount);
        }
        object = newObject;
        if (oldObject != NULL && _InterlockedDecrement(&oldObject->refCount) == 0)
        {
            oldObject->DeleteThis(1);
        }
    }
    return this;
}
}   // namespace f4m_140773120

// @f4 0x140773150
// BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_140773160 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* BSTSmartPointer_op_assign_3(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::BSTSmartPointer_op_assign_3(RefObject* other)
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
}   // namespace f4m_140773160

// @f4 0x140773190
// BSTSmartPointer<PathingSpace,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_1407731a0 {
struct RefCounted_1407731a0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18(int mode);

    uint32_t field08;
};

struct RefSlot_1407731a0
{
    RefCounted_1407731a0* object;
};

RefSlot_1407731a0* BSTSmartPointer_op_assign_4(RefSlot_1407731a0* slot, RefCounted_1407731a0* incoming)
{
    RefCounted_1407731a0* previous = slot->object;

    if (incoming != previous)
    {
        if (incoming != 0)
            _InterlockedIncrement((long*)&incoming->field08);

        slot->object = incoming;

        if (previous != 0 && _InterlockedDecrement((long*)&previous->field08) == 0)
            previous->unk18(1);
    }

    return slot;
}
}   // namespace f4m_1407731a0

// @f4 0x1407743b0
// BSTArray<BSNavmeshInfo const *,BSScrapArrayAllocator>::Add   bstarray.inl:602
namespace f4m_1407743c0 {
// src: modding community (Buffout 4 PDB)
class BSNavmeshInfo;

class ScrapHeap;

// BSTArray<BSNavmeshInfo*, BSScrapArrayAllocator>
struct BSNavmeshInfoPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(BSNavmeshInfo*&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t BSNavmeshInfoPtrArrayScrap::Add(BSNavmeshInfo*&& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSNavmeshInfo*));
    new (&static_cast<BSNavmeshInfo**>(data)[index]) BSNavmeshInfo*(static_cast<BSNavmeshInfo*&&>(item));
    return index;
}
}   // namespace f4m_1407743c0

// @f4 0x140774410
// BSTArray<BSNavmeshInfo const *,BSTArrayHeapAllocator>::Add   bstarray.inl:602
namespace f4m_140774420 {
// The element type: the array holds pointers to keywords.
struct Keyword;

// The array object: the heap block and its capacity, followed by the element count.
struct KeywordPointerArray
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Appends one keyword pointer, growing the array first when it is full, and returns its index.
uint32_t BSTArray_Add_7(KeywordPointerArray* array, Keyword* const& keyword)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, 8);
    new (static_cast<Keyword**>(array->storage.data) + index) Keyword*(keyword);
    return index;
}
}   // namespace f4m_140774420

// @f4 0x140774470
// BSTArray<ParentSpaceNode,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140774480 {
// ParentSpaceNode
struct ParentSpaceNode {
    uint64_t value0;
    uint64_t value1;
    uint64_t value2;
};

// BSTArray<ParentSpaceNode, BSTArrayHeapAllocator>
struct ParentSpaceNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const ParentSpaceNode& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t ParentSpaceNodeArray::Add(const ParentSpaceNode& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(ParentSpaceNode));
    if (index != (uint32_t)-1) {
        new (&static_cast<ParentSpaceNode*>(data)[index]) ParentSpaceNode(item);
    }
    return index;
}
}   // namespace f4m_140774480

// @f4 0x1407744f0
// BSTArray<TeleportLink,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140774500 {
// addr: 0x140774500
// src: public symbol PC_PDB_2019 0x140774500
// BSTArray<TeleportLink,BSTArrayHeapAllocator>::Add(aValue)

struct NiPoint3_140774500
{
    float x;  // 0x00
    float y;  // 0x04
    float z;  // 0x08

    NiPoint3_140774500(const NiPoint3_140774500& arOther)
        : x(arOther.x), y(arOther.y), z(arOther.z) // member-wise copy
    { }
};

struct TeleportLink_140774500
{
    void* pDoor;                     // 0x00
    NiPoint3_140774500 position;     // 0x08
};

struct TeleportLinkArray_140774500 : public BSTArrayHeapAllocator
{
    BSTArrayBase base;
};

uint32_t BSTArray_Add_8(TeleportLinkArray_140774500* arr, const TeleportLink_140774500& aValue)
{
    uint32_t capacity = arr->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(arr);
    uint32_t index = arr->base.AddUninitialized(functor, capacity, sizeof(TeleportLink_140774500));
    if (index != 0xffffffff)
    {
        TeleportLink_140774500* element = (TeleportLink_140774500*)arr->data + index;
        if (element)
            new (element) TeleportLink_140774500(aValue);
    }
    return index;
}
}   // namespace f4m_140774500

// @f4 0x140774710
// BSTArray<ParentSpaceNode,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140774720 {
struct ParentSpaceNode;  // ParentSpaceNode

// BSTArray<ParentSpaceNode, BSTArrayHeapAllocator>
struct ParentSpaceNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t ParentSpaceNodeArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(ParentSpaceNode) */);
}
}   // namespace f4m_140774720

// @f4 0x140774750
// BSTArray<TeleportLink,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140774760 {
struct TeleportLink;  // TeleportLink

// BSTArray<TeleportLink, BSTArrayHeapAllocator>
struct TeleportLinkArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TeleportLinkArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(TeleportLink) */);
}
}   // namespace f4m_140774760

// @f4 0x1407748b0
// BSTArray<BSTTuple<unsigned __int64,BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiveRefCount> >,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1407748c0 {
// BSTArray_Clear_2: empties a heap array of keyed entries: when it has a buffer, releases each entry's counted object
// (the last release deletes it), gives the buffer back when asked, and sets the size to 0. The array uses include/
// BSTArray.h; the entry, its counted pointer and the counted object are private stand-ins in own words.

struct CountedObject
{
    virtual ~CountedObject();

    long refCount;
};

// A pointer that holds one reference to its object.
struct CountedPointer
{
    ~CountedPointer()
    {
        CountedObject* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0)
            delete released;
    }

    CountedObject* object;
};

struct KeyedEntry
{
    void* key;
    CountedPointer value;
};

struct KeyedEntryArray
{
    void BSTArray_Clear_2(bool release);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void KeyedEntryArray::BSTArray_Clear_2(bool release)
{
    KeyedEntry* entries = static_cast<KeyedEntry*>(allocator.data);
    if (entries)
    {
        uint32_t size = base.size;
        for (uint32_t i = 0; i < size; ++i)
            entries[i].~KeyedEntry();
        if (release)
            allocator.Deallocate();
        base.size = 0;
    }
}
}   // namespace f4m_1407748c0

// @f4 0x140774ab0
// BSTArray<BSTTuple<unsigned __int64,BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiveRefCount> >,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140774ac0 {
struct RefCountedObject
{
    virtual ~RefCountedObject();
    long refCount;
};

struct Entry
{
    uint64_t key;
    RefCountedObject* object;
};

struct EntryArray
{
    Entry* data;
};

void BSTArray_DestructItems(EntryArray* array, uint32_t start, uint32_t count)
{
    Entry* entries = array->data + start;
    for (uint32_t i = 0; i < count; ++i)
    {
        RefCountedObject* object = entries[i].object;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }
}
}   // namespace f4m_140774ac0

// @f4 0x140774df0
// BSTScatterTableKernel<BSTScatterTableTraits<PathingCellInfo,BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<PathingCellIn   bstscattertable.h:236
namespace f4m_140774e00 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* BSTScatterTableKernel_GetNewEntry_2(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_140774e00

// @f4 0x140774ea0
// BSTScatterTableDefaultHashPolicy<PathingCellInfo>::Hash   bstscattertable.h:1634
namespace f4m_140774eb0 {
void BSCRC32_GenerateCRC(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t BSTScatterTableDefaultHashPolicy_Hash(void* unused, const uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_140774eb0

// @f4 0x1407751a0
// BSTArray<float,BSScrapArrayAllocator>::Insert   bstarray.inl:745
namespace f4m_1407751b0 {
// addr: 0x1407751b0
// src: PC_PDB_2019 0x1407751b0
// src: public symbol name BSTArray<float, BSScrapArrayAllocator>::Insert

class BSScrapArrayAllocator;

// BSTArrayBase::InsertUninitialized
bool BSTArrayBase_InsertUninitialized(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& allocator, void* items, uint32_t capacity, uint32_t index, uint32_t itemSize);

struct FloatScrapArray_1407751b0
{
    bool BSTArray_Insert_2(uint32_t aiIndex, const float& aValue);

    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t pad14;
    BSTArrayBase base;
};

bool FloatScrapArray_1407751b0::BSTArray_Insert_2(uint32_t aiIndex, const float& aValue)
{
    bool inserted = BSTArrayBase_InsertUninitialized(&base, BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(reinterpret_cast<BSScrapArrayAllocator*>(this)), data, capacity, aiIndex, sizeof(float));
    if (inserted)
        new (&static_cast<float*>(data)[aiIndex]) float(aValue);
    return inserted;
}
}   // namespace f4m_1407751b0

// @f4 0x140775290
// BSTArray<PathingCoverLocation,BSScrapArrayAllocator>::Insert   bstarray.inl:745
namespace f4m_1407752a0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    int m10; // +0x10
    uint8_t pad14[0x4];
    unsigned char m18; // +0x18
};

struct StackObj30
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char DAT_142c49db8[];
void* BSTArray_ConstructItems_2(void*, int, int, void*);
unsigned char BSTArrayBase_InsertUninitialized(void*, void*, void*, int, int, int);

int BSTArray_Insert_3(Object* apArg1, int apArg2, void* apArg3)
{
    StackObj30 tmp;
    int value = apArg1->m10;
    void* value2 = apArg1->m8;
    tmp.m8 = apArg1;
    tmp.m0 = DAT_142c49db8;
    unsigned char result = BSTArrayBase_InsertUninitialized(&apArg1->m18, &tmp, value2, value, apArg2, 0x68);
    if (result != 0)
    {
        BSTArray_ConstructItems_2(apArg1, apArg2, 1, apArg3);
    }
    return result;
}
}   // namespace f4m_1407752a0

// @f4 0x140775320
// BSTArray<float,BSScrapArrayAllocator>::InsertUninitialized   bstarray.inl:1024
namespace f4m_140775330 {
uint64_t BSTArrayBase_InsertUninitialized(uint64_t, uint64_t, uint64_t, uint32_t, uint32_t, uint32_t);

extern unsigned char DAT_142c49db8[];

uint64_t BSTArray_InsertUninitialized(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    localState1.value2 = arg1;
    localState1.value1 = reinterpret_cast<uintptr_t>(DAT_142c49db8);
    const uint64_t callResult1 = BSTArrayBase_InsertUninitialized((arg1 + 0x18), reinterpret_cast<uintptr_t>(&localState1), value2, value1, static_cast<uint32_t>(arg2), 4);
    return callResult1;
}
}   // namespace f4m_140775330

// @f4 0x1407753a0
// BSTArray<PathingCoverLocation,BSScrapArrayAllocator>::InsertUninitialized   bstarray.inl:1024
namespace f4m_1407753b0 {
uint64_t BSTArrayBase_InsertUninitialized(uint64_t, uint64_t, uint64_t, uint32_t, uint32_t, uint32_t);

extern unsigned char DAT_142c49db8[];

uint64_t BSTArray_InsertUninitialized_3(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    localState1.value2 = arg1;
    localState1.value1 = reinterpret_cast<uintptr_t>(DAT_142c49db8);
    const uint64_t callResult1 = BSTArrayBase_InsertUninitialized((arg1 + 0x18), reinterpret_cast<uintptr_t>(&localState1), value2, value1, static_cast<uint32_t>(arg2), 0x68);
    return callResult1;
}
}   // namespace f4m_1407753b0

// @f4 0x1407753e0
// BSTArray<BSTTuple<unsigned __int64,BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiveRefCount> >,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1407753f0 {
struct BSTTupleUInt64BSTSmartPointerPathingCellBSTSmartPointerIntrusiveRefCount;  // BSTTuple<unsigned___int64,BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiveRefCount>>

// BSTArray<BSTTuple<unsigned___int64,BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiveRefCount>>, BSTArrayHeapAllocator>
struct BSTTupleUInt64BSTSmartPointerPathingCellBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTTupleUInt64BSTSmartPointerPathingCellBSTSmartPointerIntrusiveRefCountArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 16  /* sizeof(BSTTuple<unsigned___int64,BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiveRefCount>>) */);
}
}   // namespace f4m_1407753f0

// @f4 0x140775670
// BSTScatterTableBase<BSTScatterTableTraits<PathingCellInfo,BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<PathingCellInfo   bstscattertable.h:916
namespace f4m_140775680 {
struct MemoryManager;
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

extern "C" MemoryManager DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;

struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct BSTScatterTable;
extern "C" void BSTScatterTableKernel_SetAt_4(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable::Grow  // src: reasoned
    void Grow();
};

void BSTScatterTable::Grow() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_4(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_140775680

// @f4 0x140775800
// BSTHashMapBase<BSTHashMapTraits<PathingCellInfo,BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable<PathingCellInfo,BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiv   bsthashmap.h:238
namespace f4m_140775810 {
struct UnkTable_140775810
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_140775810
{
    uint64_t unk00;
    UnkTable_140775810 table;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt(UnkTable_140775810* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove(UnkOwner_140775810* owner, uint64_t* key)
{
    UnkTable_140775810* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_140775810

// @f4 0x140775850
// BSTScatterTableKernel<BSTScatterTableTraits<PathingCellInfo,BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<PathingCellIn   bstscattertable.h:691
namespace f4m_140775860 {
struct ScatterTable64;
struct ScatterTableEntry64;

// The removed entry's copy.  src: reasoned name
struct RemovedEntry {
    uint64_t key;
    uint64_t value;
};

bool BSTScatterTableKernel_ConditionalRemoveAt(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool BSTScatterTableKernel_Remove(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key)
{
    RemovedEntry removed;
    return BSTScatterTableKernel_ConditionalRemoveAt(table, entries, count, key, &removed);
}
}   // namespace f4m_140775860

// @f4 0x140775870
// BSTArray<BSTTuple<unsigned __int64,BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiveRefCount> >,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140775880 {
// A reference-counted object: vtable at +0, count at +8.  src: reasoned name
struct RefObject {
    void** vtable;     // 0x00
    long refCount;     // 0x08
};

// One 0x10-byte element: an unused word and a counted pointer.
// src: reasoned name
struct Element {
    uint8_t pad00[8];   // 0x00
    RefObject* object;  // 0x08
};

// The array: data at +0, capacity at +8, count at +0x10.
// src: reasoned name
struct Array {
    void* data;          // 0x00
    uint32_t capacity;   // 0x08
    uint32_t pad0c;      // 0x0c
    BSTArrayBase base;   // 0x10
};

// Destroys `count` elements at `first` and compacts the tail into the hole.
// src: reasoned name
void BSTArray_RemoveFast(Array* self, uint32_t first, uint32_t count)
{
    uint32_t tail = self->base.size - first - count;
    uint32_t move = count;
    if (tail < count)
        move = tail;

    Element* element = &((Element*)self->data)[first];
    for (uint32_t i = 0; i < count; ++i) {
        RefObject* object = element[i].object;
        if (object != NULL && _InterlockedDecrement(&object->refCount) == 0)
            reinterpret_cast<void (*)(RefObject*, uint32_t)>(object->vtable[0])(object, 1);
    }

    self->base.MoveItems(self->data, first, self->base.size - move, move,
                         sizeof(Element));
    self->base.size -= count;
}
}   // namespace f4m_140775880

// @f4 0x140775930
// BSTScatterTableBase<BSTScatterTableTraits<PathingCellInfo,BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<PathingCellInfo   bstscattertable.h:1159
namespace f4m_140775940 {
struct HashMap_140775940
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt(HashMap_140775940* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl(HashMap_140775940* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_140775940

// @f4 0x140775a60
// BSTArray<ParentSpaceNode,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_140775a70 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 24);
}
}   // namespace f4m_140775a70

// @f4 0x140775aa0
// BSTArray<TeleportLink,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_140775ab0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_2(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_2(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 24);
}
}   // namespace f4m_140775ab0

// @f4 0x140775ae0
// BSTArray<PathingCoverLocation,BSScrapArrayAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_140775af0 {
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
    void BSTArray_SetAllocSize_3(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_3(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 104);
}
}   // namespace f4m_140775af0

// @f4 0x140775c90
// BSTScatterTableKernel<BSTScatterTableTraits<PathingCellInfo,BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<PathingCellIn   bstscattertable.h:370
namespace f4m_140775ca0 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_2(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_4(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_2(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_140775ca0

// @f4 0x140775e70
// BSTScatterTableBase<BSTScatterTableTraits<PathingCellInfo,BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<PathingCellInfo   bstscattertable.h:1077
namespace f4m_140775e80 {
struct HashMap_140775e80
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_2(HashMap_140775e80* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_2(HashMap_140775e80* map);

void BSTScatterTableBase_SetAtImpl_4(HashMap_140775e80* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_2(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_2(map);
}
}   // namespace f4m_140775e80
