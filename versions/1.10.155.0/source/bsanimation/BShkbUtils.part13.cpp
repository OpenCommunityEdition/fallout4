#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x141708f00
// BSTObjectArena<BSTTuple<BSFixedString,float>,BSTObjectArenaScrapAlloc,32>::Add<BSFixedString const &,float>   bstobjectarena.h:207
namespace f4m_141708f10 {
extern "C" void* BSTObjectArena_Reserve_3(void* self);
extern "C" void BSFixedString_ctor_2(void* dst, void* src);

struct Cls_141708f10 {
    uint8_t unk00[0x38];
    uint32_t count;
};

extern "C" uint32_t BSTObjectArena_Add(Cls_141708f10* self, void* src, float value)
{
    void* node = BSTObjectArena_Reserve_3(self);
    if (node != nullptr) {
        BSFixedString_ctor_2(node, src);
        *reinterpret_cast<float*>(static_cast<uint8_t*>(node) + 8) = value;
    }
    return self->count - 1;
}
}   // namespace f4m_141708f10

// @f4 0x141709110
// AddUnique<LoadedBehavior,BSTObjectArenaScrapAlloc,32>   bstarrayalg.h:364
namespace f4m_141709120 {
// One arena element: an intrusive smart pointer to a behaviour graph.
// src: PC_PDB_2019 type (LoadedBehavior)
struct LoadedBehavior {
    void* m_pObject;   // +0x00 (BSTSmartPointer)
};

// The scrap-allocator base.  src: PC_PDB_2019 type
struct BSTObjectArenaScrapAlloc {
    uint8_t m_pad000[8];
};

// src: PC_PDB_2019 (BSTObjectArena<LoadedBehavior,BSTObjectArenaScrapAlloc,32>)
template <class T, class Alloc, unsigned int N>
class BSTObjectArena : public Alloc {
public:
    struct Page;

    Page* pHead;               // +0x08
    Page** ppTail;             // +0x10
    Page* pCurr;               // +0x18
    Page* pAvail;              // +0x20
    char* pCurrAddPos;         // +0x28
    char* pCurrHeadPos;        // +0x30
    unsigned int Size;         // +0x38
};

// The segmented-array search; the third argument is a stack out-slot.
// src: traced callee 0x1417094a0
extern "C" int Find_f(const void* apArray, const void* const* apValue, void* apExtra);

// The arena's reserve.  src: traced callee 0x14170ec50
extern "C" void* BSTObjectArena_Reserve_4(const void* apArena);

// The element copy constructor.  src: traced callee 0x1418843d0
extern "C" void LoadedBehavior_ctor(void* apDst, const void* apSrc);

// Returns the existing index of arValue, or appends a copy and returns its index.
template <class T, class Alloc, unsigned int N>
unsigned int AddUnique(BSTObjectArena<T, Alloc, N>& arObjectArena, const T& arValue)
{
    uintptr_t extra;
    unsigned int index = (unsigned int)Find_f(&arObjectArena,
                                                    (const void* const*)&arValue, &extra);
    if (index == 0xFFFFFFFF)
    {
        index = arObjectArena.Size;
        void* p = BSTObjectArena_Reserve_4(&arObjectArena);
        if (p)
            LoadedBehavior_ctor(p, &arValue);
    }
    return index;
}

template unsigned int AddUnique<LoadedBehavior, BSTObjectArenaScrapAlloc, 32>(
    BSTObjectArena<LoadedBehavior, BSTObjectArenaScrapAlloc, 32>&, const LoadedBehavior&);
}   // namespace f4m_141709120

// @f4 0x141709670
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,short,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFix   bstscattertable.h:342
namespace f4m_141709680 {
struct ScatterEntry
{
    uint64_t key;        // 00
    uint16_t value;      // 08
    ScatterEntry* next;  // 10
};

struct ScatterTable
{
    uint32_t pad00;          // 00
    uint32_t capacity;       // 04
    uint32_t free;           // 08
    uint32_t lastFree;       // 0C
    ScatterEntry* sentinel;  // 10

    bool BSTScatterTableKernel_GetAt(ScatterEntry* entries, uint32_t hash, const uint64_t& key, uint16_t& value) const;
};

// Looks the key up in its hash bucket chain and copies the stored value out when found.
bool ScatterTable::BSTScatterTableKernel_GetAt(ScatterEntry* entries, uint32_t hash, const uint64_t& key, uint16_t& value) const
{
    ScatterEntry* found = 0;
    if (entries)
    {
        size_t index = hash;
        ScatterEntry* entry = &entries[index & (capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    bool ok = found != 0;
    if (ok)
        value = found->value;
    return ok;
}
}   // namespace f4m_141709680

// @f4 0x1417096e0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTScatterTableEnt   bstscattertable.h:342
namespace f4m_1417096f0 {
struct ChainNode {
    uint64_t key;
    void* value;
    ChainNode* next;
};

struct ChainTable {
    uint32_t field_00;
    uint32_t bucket_count;
    uint64_t field_08;
    ChainNode* end_marker;
};

void BSFixedString_op_assign_2(void* context, void* value);

// Looks up a key in a chained hash table; when the key is found, passes its stored value on.
bool BSTScatterTableKernel_GetAt_2(ChainTable* table, ChainNode* buckets, uint32_t hash, const uint64_t* key, void* context) {
    ChainNode* found = 0;
    if (buckets != 0) {
        ChainNode* node = &buckets[(table->bucket_count - 1) & hash];
        if (node != 0 && node->next != 0) {
            do {
                if (node->key == *key) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != 0 && node != table->end_marker);
        }
    }
    bool ok = found != 0;
    if (ok) {
        BSFixedString_op_assign_2(context, &found->value);
    }
    return ok;
}
}   // namespace f4m_1417096f0

// @f4 0x14170a4c0
// QuickSort<BSBoneLODSetting,BSTArrayHeapAllocator>   bstarrayalg.inl:107
namespace f4m_14170a4d0 {
struct BSBoneLODSetting;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
};

template <class T>
struct ArrayQuickSortFunctor {
    bool operator()(const T& lhs, const T& rhs) const;
};

template <class T, class Functor, class Allocator>
uint32_t ArrayPartitionRecursive(
    BSTArray<T, Allocator>& arArray,
    const Functor& compare,
    uint32_t lo,
    uint32_t hi);

template <class T, class Functor, class Allocator>
void ArrayQuickSortRecursive(
    BSTArray<T, Allocator>& arArray,
    const Functor& compare,
    uint32_t lo,
    uint32_t hi);

template <class T, class Allocator>
void QuickSort(BSTArray<T, Allocator>& arArray);

// src: PC_PDB_2019 0x14170a4d0
template <>
void QuickSort<BSBoneLODSetting, BSTArrayHeapAllocator>(
    BSTArray<BSBoneLODSetting, BSTArrayHeapAllocator>& arArray) {
    const ArrayQuickSortFunctor<BSBoneLODSetting> compare = {};
    const uint32_t count = arArray.size;
    if (count > 1) {
        const uint32_t hi = count - 1;
        if (0 < hi) {
            const uint32_t pivot = ArrayPartitionRecursive(arArray, compare, 0, hi);
            if (pivot > 0) {
                ArrayQuickSortRecursive(arArray, compare, 0, pivot - 1);
            }
            if (pivot < arArray.size - 1) {
                ArrayQuickSortRecursive(arArray, compare, pivot + 1, hi);
            }
        }
    }
}
}   // namespace f4m_14170a4d0

// @f4 0x14170b040
// BSTDefaultScrapScatterTable<BSFixedString,BSFixedString>::BSTDefaultScrapScatterTable<BSFixedString,BSFixedString>   bstscraphashmap.h:63
namespace f4m_14170b050 {
void BSTScatterTableBase_ctor(void* apThis);

void* BSTDefaultScrapScatterTable_ctor(void* apThis)
{
	BSTScatterTableBase_ctor(apThis);
	return apThis;
}
}   // namespace f4m_14170b050

// @f4 0x14170b0b0
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BSFixedString,BSTDefaultScrapScatterTable<BSFixedString,BSFixedString> > >::BSTHashMapBase<BSTHashMapTraits<BSFixedString,BSFixedString,BSTDefaultScrapSca   bsthashmap.h:153
namespace f4m_14170b0c0 {
void BSTScatterTableBase_ctor(void*);

void* BSTHashMapBase_ctor_2(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor(ptr);
    return apArg1;
}
}   // namespace f4m_14170b0c0

// @f4 0x14170b110
// BSTObjectArena<BSTTuple<BSFixedString,int>,BSTObjectArenaScrapAlloc,32>::BSTObjectArena<BSTTuple<BSFixedString,int>,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:145
namespace f4m_14170b120 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_2(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_14170b120

// @f4 0x14170b190
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTScatterTableEntry   bstscattertable.h:1012
namespace f4m_14170b1a0 {
class ScrapHeap;
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern uint32_t DAT_14382e0b0;
extern void MemoryManager_UpdateInitState(MemoryManager* mgr, int32_t* initFlag);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t size, uint32_t align);

struct ScrapEntry_14170b1a0 {
    uint64_t payload[2];
    ScrapEntry_14170b1a0* next;
};

struct ScrapStorage_14170b1a0 {
    ScrapHeap* heap;
    ScrapEntry_14170b1a0* entries;

    ScrapStorage_14170b1a0() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        heap = DAT_1438cc980.GetThreadScrapHeap();
    }
};

struct ScrapTable_14170b1a0 {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    void* sentinel;
    ScrapStorage_14170b1a0 storage;

    void ClearEntries() {
        ScrapEntry_14170b1a0* e = storage.entries;
        if (e != 0) {
            for (uint32_t n = capacity; n != 0; --n, ++e) {
                e->next = 0;
            }
        }
    }

    // src: reasoned name (construct BSTScrapHashMap on thread scrap heap, entry stride 0x18)
    ScrapTable_14170b1a0(uint32_t initialSize);
};

static inline uint32_t CalcPow2Cap_14170b1a0(uint32_t initialSize) {
    uint32_t cap;
    if (initialSize != 0) {
        cap = 1;
        uint32_t shifts = 0x1f;
        while (cap < initialSize && shifts-- != 0) {
            cap += cap;
        }
    } else {
        cap = 0;
    }
    return cap;
}

ScrapTable_14170b1a0::ScrapTable_14170b1a0(uint32_t initialSize)
    : capacity(CalcPow2Cap_14170b1a0(initialSize)),
      freeCount(capacity),
      sentinel(&DAT_14382e0b0),
      lastFreeIndex(capacity)
{
    storage.entries = initialSize != 0
        ? static_cast<ScrapEntry_14170b1a0*>(ScrapHeap_Allocate(storage.heap, static_cast<size_t>(capacity) * sizeof(ScrapEntry_14170b1a0), 0x10))
        : 0;
    if (initialSize != 0) {
        ClearEntries();
    }
}
}   // namespace f4m_14170b1a0

// @f4 0x14170b2a0
// BSTScatterTableDefaultKVStorage<BSFixedString,int>::BSTScatterTableDefaultKVStorage<BSFixedString,int>   bstscattertable.h:1611
namespace f4m_14170b2b0 {
extern void* BSFixedString_ctor_2(void* dest, const uintptr_t* source);

// src: REASONED retains the source name and initializes the accompanying fields.
uint8_t* InitializeRetainedNameAndMetadataAt8_14170b2b0(uint8_t* fields, const uintptr_t* name, const uint32_t* metadata) {
    BSFixedString_ctor_2(fields, name);
    *reinterpret_cast<uint32_t*>(fields + 8) = *metadata;
    return fields;
}
}   // namespace f4m_14170b2b0

// @f4 0x14170b3c0
// BSTScrapHashMap<BSFixedString,BSFixedString>::BSTScrapHashMap<BSFixedString,BSFixedString>   bstscraphashmap.h:83
namespace f4m_14170b3d0 {
void BSTScatterTableBase_ctor(void*);

void* BSTScrapHashMap_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor(ptr);
    return apArg1;
}
}   // namespace f4m_14170b3d0

// @f4 0x14170b450
// BSTTuple<BSFixedString,int>::BSTTuple<BSFixedString,int>   bsttuple.h:31
namespace f4m_14170b460 {
void BSFixedString_ctor_2(void*, void*);

void* BSTTuple_ctor(void* apArg1, void* apArg2)
{
    BSFixedString_ctor_2(apArg1, apArg2);
    int32_t value = *(int32_t*)((uint8_t*)apArg2 + 8);
    *(int32_t*)((uint8_t*)apArg1 + 8) = value;
    return apArg1;
}
}   // namespace f4m_14170b460

// @f4 0x14170b480
// BSTTuple<BSFixedString,int>::BSTTuple<BSFixedString,int>   bsttuple.h:29
namespace f4m_14170b490 {
void BSFixedString_ctor_3(void* apThis);

void* BSTTuple_ctor_2(void* apThis)
{
	BSFixedString_ctor_3(apThis);
	return apThis;
}
}   // namespace f4m_14170b490

// @f4 0x14170b4a0
// BSTTuple<BSFixedString,float>::BSTTuple<BSFixedString,float>   bsttuple.h:30
namespace f4m_14170b4b0 {
extern void* BSFixedString_ctor_2(void* dest, const uintptr_t* source);

// src: REASONED retains the source name and initializes the accompanying fields.
uint8_t* InitializeRetainedNameAndMetadataAt8_14170b4b0(uint8_t* fields, const uintptr_t* name, const uint32_t* metadata) {
    BSFixedString_ctor_2(fields, name);
    *reinterpret_cast<uint32_t*>(fields + 8) = *metadata;
    return fields;
}
}   // namespace f4m_14170b4b0

// @f4 0x14170be60
// BSTObjectArena<BSTTuple<BSFixedString,int>,BSTObjectArenaScrapAlloc,32>::~BSTObjectArena<BSTTuple<BSFixedString,int>,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:149
namespace f4m_14170be70 {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct Item_14170be70 {
    void* str;
    uint64_t val;
    ~Item_14170be70() {
        BSFixedString_dtor(this);
    }
};

struct Page_14170be70 {
    Item_14170be70 items[32];
    Page_14170be70* next;
};

struct ChunkQueue_14170be70 {
    uint64_t unk00;
    Page_14170be70* head;
    Page_14170be70** tailNext;
    Page_14170be70* tail;
    Page_14170be70* freeList;
    Item_14170be70* headPtr;
    Item_14170be70* curItem;
    uint32_t count;

    void PopFrontPage(Page_14170be70* cur, Page_14170be70* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        head = next;
    }

    ~ChunkQueue_14170be70();
};

// Destroys remaining items and releases active and free-list pages.
// src: reasoned name
ChunkQueue_14170be70::~ChunkQueue_14170be70() {
    while (count != 0) {
        curItem->~Item_14170be70();
        Page_14170be70* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page_14170be70* next = freeList->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
        freeList = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace f4m_14170be70

// @f4 0x14170c380
// hkRefPtr<hkbStringEventPayload>::~hkRefPtr<hkbStringEventPayload>   hkrefptr.inl:61
namespace f4m_14170c390 {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

// Drops one owner from the object held in the slot, frees it through its vtable when the last owner
// goes, then clears the slot.
void hkRefPtr_dtor_2(SharedObject** slot)
{
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = nullptr;
}
}   // namespace f4m_14170c390

// @f4 0x14170d1e0
// BSTObjectArena<BSTTuple<BSFixedString,int>,BSTObjectArenaScrapAlloc,32>::Add   bstobjectarena.h:176
namespace f4m_14170d1f0 {
extern "C" void* BSTObjectArena_Reserve_5(void* self);
extern "C" void BSFixedString_ctor_2(void* dst, void* src);

struct Cls_14170d1f0 {
    uint8_t unk00[0x38];
    uint32_t count;
};

struct Cls_14170d1f0_arg {
    uint8_t unk00[8];
    uint32_t field08;
};

extern "C" uint32_t BSTObjectArena_Add_3(Cls_14170d1f0* self, Cls_14170d1f0_arg* arg)
{
    void* obj = BSTObjectArena_Reserve_5(self);
    if (obj != nullptr) {
        BSFixedString_ctor_2(obj, arg);
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = arg->field08;
    }
    return self->count - 1;
}
}   // namespace f4m_14170d1f0

// @f4 0x14170d230
// BSTObjectArena<LoadedBehavior,BSTObjectArenaScrapAlloc,32>::Add   bstobjectarena.h:176
namespace f4m_14170d240 {
uint64_t BSTObjectArena_Reserve_4();
uint64_t LoadedBehavior_ctor(uint64_t, uint64_t);

uint32_t BSTObjectArena_Add_4(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = BSTObjectArena_Reserve_4();
    if (callResult1 == 0) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x38);
        return (value2 - 1);
    }
    LoadedBehavior_ctor(callResult1, arg2);
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0x38);
    return (value3 - 1);
}
}   // namespace f4m_14170d240

// @f4 0x14170d270
// BSTObjectArena<BShkbUtils::StateMachineActivated,BSTObjectArenaScrapAlloc,32>::Add   bstobjectarena.h:176
namespace f4m_14170d280 {
// A 0x20-byte record of four pointer-sized fields.
struct Record
{
    void* fields[4];
};

// Pool of records; the live count sits at 0x38.
struct RecordPool
{
    uint8_t header[0x38];
    int count;  // 0x38

    Record* BSTObjectArena_Reserve_6();
    int BSTObjectArena_Add_5(const Record* record);
};

// Adds a copy of the record and returns its index.
int RecordPool::BSTObjectArena_Add_5(const Record* record)
{
    Record* slot = BSTObjectArena_Reserve_6();
    if (slot)
        new (slot) Record(*record);
    return count - 1;
}
}   // namespace f4m_14170d280

// @f4 0x14170d2c0
// BSTObjectArena<AnimationGraphData::WeightedClipData,BSTObjectArenaScrapAlloc,32>::Add   bstobjectarena.h:185
namespace f4m_14170d2d0 {
uint64_t BSTObjectArena_Reserve_7();
uint64_t AnimationGraphData_WeightedClipData_ctor(uint64_t, uint64_t);

uint32_t BSTObjectArena_Add_6(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = BSTObjectArena_Reserve_7();
    if (callResult1 == 0) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x38);
        return (value2 - 1);
    }
    AnimationGraphData_WeightedClipData_ctor(callResult1, arg2);
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0x38);
    return (value3 - 1);
}
}   // namespace f4m_14170d2d0

// @f4 0x14170d320
// BSTArray<BSBoneLODSetting,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14170d330 {
struct BSBoneLODSetting;  // BSBoneLODSetting

// BSTArray<BSBoneLODSetting, BSTArrayHeapAllocator>
struct BSBoneLODSettingArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSBoneLODSettingArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSBoneLODSetting) */);
}
}   // namespace f4m_14170d330

// @f4 0x14170d360
// BSTArray<BShkbUtils::StateRecursionData,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14170d370 {
struct BShkbUtils_StateRecursionData;  // BShkbUtils::StateRecursionData
class ScrapHeap;

// BSTArray<BShkbUtils::StateRecursionData, BSScrapArrayAllocator>
struct BShkbUtils_StateRecursionDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BShkbUtils_StateRecursionDataArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(BShkbUtils::StateRecursionData) */);
}
}   // namespace f4m_14170d370

// @f4 0x14170d4a0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString,int,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_14170d4b0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_2(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_14170d4b0

// @f4 0x14170d510
// BSTObjectArena<BSTTuple<BSFixedString,int>,BSTObjectArenaScrapAlloc,32>::Begin   bstobjectarena.h:554
namespace f4m_14170d520 {
// Returns a pair of pointers taken from the object's cursor fields.
struct CursorPair {
    void* first;
    void* second;

    CursorPair() {}
    CursorPair(void* firstValue, void* secondValue) : first(firstValue), second(secondValue) {}
};

struct CursorRange {
    void* field_00;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    void* field_28;
    void* field_30;

    CursorPair BSTObjectArena_Begin();
};

inline CursorPair CursorBeginPair(CursorRange* range) {
    void* cursor = range->field_28;
    if (range->field_18 != nullptr) {
        void* limit = static_cast<char*>(range->field_18) + 0x200;
        if (cursor >= limit) {
            void* link = *static_cast<void**>(limit);
            if (link != nullptr) {
                cursor = link;
            }
        }
    }
    return CursorPair(cursor, nullptr);
}

inline CursorPair CursorLinkPair(CursorRange* range) {
    void* first = range->field_08 != nullptr ? range->field_30 : nullptr;
    return CursorPair(first, range->field_08);
}

CursorPair CursorRange::BSTObjectArena_Begin() {
    return field_30 == field_28 ? CursorBeginPair(this) : CursorLinkPair(this);
}
}   // namespace f4m_14170d520

// @f4 0x14170d740
// BSTObjectArena<BSTTuple<BSFixedString,int>,BSTObjectArenaScrapAlloc,32>::Clear   bstobjectarena.h:367
namespace f4m_14170d750 {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct Item_14170d750 {
    uint64_t a;
    uint64_t b;
    ~Item_14170d750() {
        BSFixedString_dtor(this);
    }
};

struct Page_14170d750 {
    Item_14170d750 items[32];
    Page_14170d750* next;
};

struct ChunkQueue_14170d750 {
    uint64_t unk00;
    Page_14170d750* head;
    Page_14170d750** tailNext;
    Page_14170d750* tail;
    Page_14170d750* freeList;
    Item_14170d750* headPtr;
    Item_14170d750* curItem;
    uint32_t count;

    void PopFrontPage(Page_14170d750* cur, Page_14170d750* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Destroys queued string items and optionally frees active and free-list pages.
// src: reasoned name
void ChunkQueue_14170d750::Clear(bool freePages) {
    while (count != 0) {
        curItem->~Item_14170d750();
        Page_14170d750* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next, freePages);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, freePages);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (freePages) {
        while (freeList != NULL) {
            Page_14170d750* next = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace f4m_14170d750

// @f4 0x14170da20
// BSTObjectArena<BSTTuple<BSFixedString,int>,BSTObjectArenaScrapAlloc,32>::ClearFront   bstobjectarena.h:346
namespace f4m_14170da30 {
// A 16-byte entry whose two reference-tracked pointers are released by the
// engine's reference helper.  src: reasoned (release helper only reads the
// first pointer and never advances past the entry).
struct RefEntry {
    void* resource;
    void* owner;
};

// A page of entries plus the link to the next page.  The link sits directly
// after the 32 entries, which is the address the cursor is compared against.
struct RefPage {
    RefEntry entries[32];
    RefPage* next;
};

// Cursor over a paged array of reference-tracked entries.  src: reasoned
// (release-current-then-advance shape shared with the neighbouring helpers).
struct RefCursor {
    void* unk00;
    RefPage* page;
    void** unk10;
    RefPage* unk18;
    RefPage* freePage;
    void* unk28;
    RefEntry* cursor;
    uint32_t liveCount;
};

// Releases the reference held by one entry.
void BSFixedString_dtor(RefEntry* entry);

// Moves the cursor to the next page; recycles or frees the page just left.
void BSTObjectArena_RemoveHeadPage(RefCursor* self, bool releasePage);

void BSTObjectArena_ClearFront(RefCursor* self, bool releasePage)
{
    BSFixedString_dtor(self->cursor);
    self->cursor += 1;
    if (self->cursor >= self->page->entries + 32)
        BSTObjectArena_RemoveHeadPage(self, releasePage);
    self->liveCount--;
}
}   // namespace f4m_14170da30

// @f4 0x14170db60
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedS   bstscattertable.h:209
namespace f4m_14170db70 {
extern "C" void BSFixedString_ctor_2(void* self, const void* other);

struct BSFixedString_1405cf000 {
    void* unk00;
    uint32_t unk08;
    uint32_t pad0c;
    void* unk10;
};

extern "C" void BSTScatterTableKernel_ConstructEntry(BSFixedString_1405cf000* self, void* a2, const void* a3, uint32_t* a4)
{
    if (self == nullptr) {
        return;
    }
    BSFixedString_ctor_2(self, a3);
    uint32_t value = *a4;
    self->unk10 = a2;
    self->unk08 = value;
}
}   // namespace f4m_14170db70

// @f4 0x14170dba0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTScatterTableEnt   bstscattertable.h:209
namespace f4m_14170dbb0 {
extern "C" void BSFixedString_ctor_2(void* self, const void* other);

struct BSFixedString_14170dbb0 {
    void* data;
};

struct FUN_14170dbb0_Struct {
    BSFixedString_14170dbb0 str0;
    BSFixedString_14170dbb0 str8;
    void* ptr10;
};

extern "C" void BSTScatterTableKernel_ConstructEntry_2(FUN_14170dbb0_Struct* self, void* a2, const void* a3, const void* a4)
{
    if (self == nullptr) {
        return;
    }
    BSFixedString_ctor_2(&self->str0, a3);
    BSFixedString_ctor_2(&self->str8, a4);
    self->ptr10 = a2;
}
}   // namespace f4m_14170dbb0

// @f4 0x14170dc00
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTScatterTableEnt   bstscattertable.h:211
namespace f4m_14170dc10 {
extern "C" {
    void BSFixedString_dtor(void* param);
}

struct TargetObject {
    uint64_t unk_field_0x00;
    uint64_t unk_field_0x08;
    uint64_t unk_field_0x10;
};

void BSTScatterTableKernel_DestructEntry(TargetObject* self) {
    self->unk_field_0x10 = 0;
    BSFixedString_dtor((uint8_t*)self + 0x08);
    BSFixedString_dtor(self);
}
}   // namespace f4m_14170dc10

// @f4 0x14170de50
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,short,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixed   bstscattertable.h:1133
namespace f4m_14170de60 {
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,short,BSTScatterTableDefaultKVStorage,
// BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString,
// short,BSTScatterTableDefaultKVStorage> >,8> >::GetAtImpl  // src: PC_PDB_2019 0x14170de60

// Key and value of one table slot.  // src: PDB 1.10.155
template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key Key_;     // +0x00  // src: PDB 1.10.155
    Value Value_; // +0x08  // src: PDB 1.10.155
};

// Composes a keyed table's storage, hash policy and allocator types.  // src: PDB 1.10.155
template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator,
          int Size>
struct BSTScatterTableTraits
{
};

// Hashes a key.  // src: PDB 1.10.155
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// One slot: the key/value pair plus the chain link to the next slot in the bucket.
template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value>
{
    BSTScatterTableEntry<Key, Value, Storage>* pNext; // +0x10  // src: PDB 1.10.155
};

// Hands out slots from a scrap heap.  // src: PDB 1.10.155
template <class Entry>
struct BSTScatterTableScrapAllocator
{
    void* pThreadScrapHeap; // +0x00  // src: PDB 1.10.155
};

// Bucket and free counts plus the sentinel that ends every chain.  // src: PDB 1.10.155
template <class Traits>
struct BSTScatterTableKernel : Traits, Traits::HashPolicy
{
    bool hasValue;                           // +0x00
    unsigned int uiSize;                     // +0x04  // src: PDB 1.10.155
    unsigned int uiFree;                     // +0x08  // src: PDB 1.10.155
    unsigned int uiLastFree;                 // +0x0c  // src: PDB 1.10.155
    typename Traits::EntryType* pTerminator; // +0x10  // src: PDB 1.10.155
};

// The table itself: the above plus the bucket array.  // src: PDB 1.10.155
template <class Traits>
struct BSTScatterTableBase : BSTScatterTableKernel<Traits>, Traits::Allocator
{
    typename Traits::EntryType* pTable; // +0x20  // src: PDB 1.10.155

protected:
    bool GetAtImpl(BSFixedString const& aKey, short& aValue) const; // src: PC_PDB_2019 0x14170de60
};

// The entry and allocator shapes this table uses.  // src: PDB 1.10.155
typedef BSTScatterTableEntry<BSFixedString, short, BSTScatterTableDefaultKVStorage> FixedStringShortEntry;

// Pins the traits of the table the caller holds.  // src: reasoned
struct FixedStringShortTraits
{
    typedef FixedStringShortEntry EntryType;
    typedef BSTScatterTableDefaultHashPolicy<BSFixedString> HashPolicy;
    typedef BSTScatterTableScrapAllocator<FixedStringShortEntry> Allocator;
};

// BSCRC32::GenerateCRC  // src: PDB 1.10.155
unsigned int* BSCRC32_GenerateCRC(unsigned int* pOut, void* pData, unsigned int uiSeed);

// Looks aKey up in the table and hands its value back through aValue.  // src: PC_PDB_2019 0x14170de60
template <class Traits>
bool BSTScatterTableBase<Traits>::GetAtImpl(BSFixedString const& aKey, short& aValue) const
{
    unsigned int uiHash;
    BSCRC32_GenerateCRC(&uiHash, aKey.pData, 0);

    FixedStringShortEntry* pTable = this->pTable;
    FixedStringShortEntry* pFound = nullptr;
    if (pTable != nullptr) {
        FixedStringShortEntry* pEntry = &pTable[uiHash & (this->uiSize - 1)];
        if (pEntry != nullptr && pEntry->pNext != nullptr) {
            while (pEntry->Key_.pData != aKey.pData) {
                pEntry = pEntry->pNext;
                if (pEntry == nullptr)
                    goto done;
                if (pEntry != this->pTerminator)
                    continue;
                goto done;
            }
            pFound = pEntry;
        }
    }
done:
    bool bFound = pFound != nullptr;
    if (bFound)
        aValue = pFound->Value_;
    return bFound;
}

// The one instantiation this unit needs.
template struct BSTScatterTableBase<FixedStringShortTraits>;
}   // namespace f4m_14170de60

// @f4 0x14170def0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTScatterTableEntry   bstscattertable.h:1133
namespace f4m_14170df00 {
struct HashEntry {
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable {
    uint32_t field_00;
    uint32_t capacity;
    uint64_t field_08;
    HashEntry* sentinel;
    uint64_t field_18;
    HashEntry* entries;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSFixedString_op_assign_2(void* destination, void* source);

// Looks up a key in a chained hash table and copies the found value to the destination.
bool BSTScatterTableBase_GetAtImpl(HashTable* table, uint64_t* key, void* destination)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }

    bool result = found != 0;
    if (result)
        BSFixedString_op_assign_2(destination, &found->value);
    return result;
}
}   // namespace f4m_14170df00

// @f4 0x14170dff0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedS   bstscattertable.h:236
namespace f4m_14170e000 {
// BSTScatterTableEntry<BSFixedString, int>: one slot of the hash table.
struct BSFixedStringIntEntry {
    void* key;
    uint32_t value;
    BSFixedStringIntEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values int: the counts of a hash table.
struct BSFixedStringIntEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIntEntry* GetNewEntry(BSFixedStringIntEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIntEntry* BSFixedStringIntEntryKernel::GetNewEntry(BSFixedStringIntEntry* entries)
{
    BSFixedStringIntEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_14170e000

// @f4 0x14170e050
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTScatterTableEnt   bstscattertable.h:236
namespace f4m_14170e060 {
// BSTScatterTableEntry<BSFixedString, BSFixedString>: one slot of the hash table.
struct BSFixedStringBSFixedStringEntry {
    void* key;
    void* value;
    BSFixedStringBSFixedStringEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BSFixedString: the counts of a hash table.
struct BSFixedStringBSFixedStringEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBSFixedStringEntry* BSTScatterTableKernel_GetNewEntry_3(BSFixedStringBSFixedStringEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBSFixedStringEntry* BSFixedStringBSFixedStringEntryKernel::BSTScatterTableKernel_GetNewEntry_3(BSFixedStringBSFixedStringEntry* entries)
{
    BSFixedStringBSFixedStringEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_14170e060

// @f4 0x14170e360
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTScatterTableEnt   bstscattertable.h:148
namespace f4m_14170e370 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_14170e370

// @f4 0x14170e380
// BSTObjectArena<BSTTuple<BSFixedString,int>,BSTObjectArenaScrapAlloc,32>::PageEnd   bstobjectarena.h:66
namespace f4m_14170e390 {
// Returns the address of the object at offset 0x200 from the given base pointer.
char* BSTObjectArena_PageEnd_2(char* p)
{
    return p + 0x200;
}
}   // namespace f4m_14170e390

// @f4 0x14170e3a0
// BSTObjectArena<BShkbUtils::StateMachineActivated,BSTObjectArenaScrapAlloc,32>::PageEnd   bstobjectarena.h:66
namespace f4m_14170e3b0 {
void* BSTObjectArena_PageEnd_4(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x400);
}
}   // namespace f4m_14170e3b0

// @f4 0x14170e3b0
// BSTObjectArena<BSTTuple<BSFixedString,int>,BSTObjectArenaScrapAlloc,32>::PageEndT   bstobjectarena.h:68
namespace f4m_14170e3c0 {
void* BSTObjectArena_PageEndT(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x200);
}
}   // namespace f4m_14170e3c0

// @f4 0x14170e410
// BSTObjectArena<BSTTuple<BSFixedString,int>,BSTObjectArenaScrapAlloc,32>::QEmpty   bstobjectarena.h:157
namespace f4m_14170e420 {
// src: reasoned - negated dword field test at 0x38
bool BSTObjectArena_QEmpty(void* self)
{
    return !(*(int*)((char*)self + 0x38));
}
}   // namespace f4m_14170e420

// @f4 0x14170e4c0
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,int,BSTDefaultScatterTable<BSFixedString,int> > >::QSize   bsthashmap.h:309
namespace f4m_14170e4d0 {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int BSTHashMapBase_QSize(Obj* self) { return self->m_a - self->m_b; }
}   // namespace f4m_14170e4d0

// @f4 0x14170e4e0
// BSTObjectArena<BSTTuple<BSFixedString,int>,BSTObjectArenaScrapAlloc,32>::QSize   bstobjectarena.h:154
namespace f4m_14170e4f0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
};
int BSTObjectArena_QSize_2(const UnknownRecord* record)
{
    return record->unk38;
}
}   // namespace f4m_14170e4f0

// @f4 0x14170e500
// BSTObjectArena<BShkbUtils::StateMachineActivated,BSTObjectArenaScrapAlloc,32>::QSize   bstobjectarena.h:154
namespace f4m_14170e510 {
struct Object_14170e510
{
    uint8_t unk00[0x38];
    uint32_t value; // 0x38
};

// Returns the 32-bit field at offset 0x38.
uint32_t BSTObjectArena_QSize_4(const Object_14170e510* object)
{
    return object->value;
}
}   // namespace f4m_14170e510

// @f4 0x14170e510
// BSTObjectArena<AnimationGraphData::WeightedClipData,BSTObjectArenaScrapAlloc,32>::QSize   bstobjectarena.h:154
namespace f4m_14170e520 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
};
int BSTObjectArena_QSize_5(const UnknownRecord* record)
{
    return record->unk38;
}
}   // namespace f4m_14170e520

// @f4 0x14170e530
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStr   bstscattertable.h:1243
namespace f4m_14170e540 {
struct Record_14170e540
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int BSTScatterTableBase_QSizeImpl(const Record_14170e540* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace f4m_14170e540

// @f4 0x14170e550
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTScatterTableEnt   bstscattertable.h:163
namespace f4m_14170e560 {
extern char DAT_14382e0b0;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr() const
{
    return &DAT_14382e0b0;
}
}   // namespace f4m_14170e560

// @f4 0x14170e680
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStr   bstscattertable.h:916
namespace f4m_14170e690 {
struct MemoryManager
{
	uint8_t unk00[0x10];
};

struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_5(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_2(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&DAT_1438cc980, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_5(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_14170e690

// @f4 0x14170e790
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTScatterTableEntry   bstscattertable.h:916
namespace f4m_14170e7a0 {
// Element of the hashed array (0x18 bytes).
struct Node14170e7a0 {
    void* key;
    void* f08;
    void* f10;
};

// Stand-in (Q5 flagged until include/ has the class).
class Cls14170e7a0 {
public:
    uint32_t unk00;         // +0x00
    uint32_t f04;           // +0x04 count
    uint32_t f08;           // +0x08
    uint32_t f0c;           // +0x0c
    uint32_t unk10;         // +0x10
    uint32_t unk14;         // +0x14
    void* f18;              // +0x18 allocator context
    Node14170e7a0* f20;     // +0x20 data

    void BSTScatterTableBase_Rehash_3();
};

extern void* ScrapHeap_Allocate(void*, uint64_t, int);
extern void BSCRC32_GenerateCRC(int*, void*, int);
extern void BSTScatterTableKernel_SetAt_6(Cls14170e7a0*, Node14170e7a0*, int, Node14170e7a0*);
extern void ScrapHeap_Deallocate(void*, void*);

void Cls14170e7a0::BSTScatterTableBase_Rehash_3()
{
    uint32_t count = f04;
    Node14170e7a0* old = f20;
    uint32_t cap = count ? count * 2 : 8;
    Node14170e7a0* data = (Node14170e7a0*)ScrapHeap_Allocate(f18, (uint64_t)cap * sizeof(Node14170e7a0), 16);
    f04 = cap;
    f08 = cap;
    f20 = data;
    f0c = cap;
    if (data) {
        Node14170e7a0* q = data;
        for (uint32_t i = cap; i != 0; --i) {
            q->f10 = 0;
            ++q;
        }
    }
    if (old) {
        Node14170e7a0* p = old;
        uint32_t i = count;
        while (i != 0) {
            --i;
            if (p->f10) {
                int h;
                BSCRC32_GenerateCRC(&h, p->key, 0);
                BSTScatterTableKernel_SetAt_6(this, f20, h, p);
            }
            ++p;
        }
        ScrapHeap_Deallocate(f18, old);
    }
}
}   // namespace f4m_14170e7a0

// @f4 0x14170e860
// BSTObjectArena<BSTTuple<BSFixedString,int>,BSTObjectArenaScrapAlloc,32>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_14170e870 {
struct Node
{
    uint8_t unknown000[0x200];
    Node* unknown200;
};

struct Object
{
    uint8_t unknown000[0x08];
    Node* unknown008;
    Node** unknown010;
    Node* unknown018;
    Node* unknown020;
    void* unknown028;
    Node* unknown030;
};

void BSTObjectArenaScrapAlloc_Deallocate(Object* object, Node* node);

void BSTObjectArena_RemoveHeadPage(Object* object, bool flag)
{
    Node* node = object->unknown008;
    Node* next = node->unknown200;
    if (node == object->unknown018)
    {
        object->unknown010 = &object->unknown008;
        object->unknown028 = NULL;
        object->unknown030 = NULL;
        object->unknown018 = NULL;
    }
    else
    {
        object->unknown030 = next;
    }
    if (flag)
    {
        BSTObjectArenaScrapAlloc_Deallocate(object, node);
        object->unknown008 = next;
    }
    else
    {
        node->unknown200 = object->unknown020;
        Node* previousHead = object->unknown008;
        object->unknown008 = next;
        object->unknown020 = previousHead;
    }
}
}   // namespace f4m_14170e870

// @f4 0x14170ea90
// BSTObjectArena<BSTTuple<BSFixedString,int>,BSTObjectArenaScrapAlloc,32>::Reserve   bstobjectarena.h:72
namespace f4m_14170eaa0 {
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void*, uint32_t sz);
struct Block {
    char data[0x200];
    Block* next;
};
struct Queue {
    uint64_t u0;
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* BSTObjectArena_Reserve_5(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x200) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)BSTObjectArenaScrapAlloc_Allocate(q, 0x208);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x10;
    return slot;
}
}   // namespace f4m_14170eaa0

// @f4 0x14170eb20
// BSTObjectArena<BSTTuple<BSFixedString,float>,BSTObjectArenaScrapAlloc,32>::Reserve   bstobjectarena.h:72
namespace f4m_14170eb30 {
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void*, uint32_t sz);
struct Block {
    char data[0x200];
    Block* next;
};
struct Queue {
    uint64_t u0;
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* BSTObjectArena_Reserve_3(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x200) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)BSTObjectArenaScrapAlloc_Allocate(q, 0x208);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x10;
    return slot;
}
}   // namespace f4m_14170eb30

// @f4 0x14170ec40
// BSTObjectArena<LoadedBehavior,BSTObjectArenaScrapAlloc,32>::Reserve   bstobjectarena.h:72
namespace f4m_14170ec50 {
struct PoolBlock_14170ec50
{
    void* items[32];
    PoolBlock_14170ec50* next;
};

struct BlockPool_14170ec50
{
    uint64_t unk00;
    uint64_t unk08;
    PoolBlock_14170ec50** tailLink;
    PoolBlock_14170ec50* current;
    PoolBlock_14170ec50* freeList;
    void** cursor;
    PoolBlock_14170ec50* first;
    uint32_t count;
};

void* BSTObjectArenaScrapAlloc_Allocate(BlockPool_14170ec50* pool, size_t size);

void** BSTObjectArena_Reserve_4(BlockPool_14170ec50* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock_14170ec50* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock_14170ec50*)BSTObjectArenaScrapAlloc_Allocate(pool, sizeof(PoolBlock_14170ec50));
        }
        if (block) {
            block->next = 0;
            *pool->tailLink = block;
            pool->tailLink = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    void** slot = pool->cursor;
    ++pool->count;
    pool->cursor = slot + 1;
    return slot;
}
}   // namespace f4m_14170ec50

// @f4 0x14170ecd0
// BSTObjectArena<BShkbUtils::StateMachineActivated,BSTObjectArenaScrapAlloc,32>::Reserve   bstobjectarena.h:72
namespace f4m_14170ece0 {
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void*, uint32_t sz);
struct Block {
    char data[0x400];
    Block* next;
};
struct Queue {
    uint64_t u0;
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* BSTObjectArena_Reserve_6(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x400) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)BSTObjectArenaScrapAlloc_Allocate(q, 0x408);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x20;
    return slot;
}
}   // namespace f4m_14170ece0

// @f4 0x14170ed60
// BSTObjectArena<AnimationGraphData::WeightedClipData,BSTObjectArenaScrapAlloc,32>::Reserve   bstobjectarena.h:72
namespace f4m_14170ed70 {
// An element of the pool: 48 bytes.
struct PoolItem {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

// A block of 32 items, chained to the next block.
struct PoolBlock {
    PoolItem items[32];
    PoolBlock* next;
};

// The heap the pool takes its blocks from.
struct PoolAllocator {
    void* heap;
};

void* BSTObjectArenaScrapAlloc_Allocate(PoolAllocator* allocator, uint32_t size);

// A growing pool of 48-byte items, allocated 32 at a time; emptied blocks are kept for reuse.
struct ItemPool {
    PoolItem* Allocate();

    PoolAllocator allocator;
    void* unk08;
    PoolBlock** tail;
    PoolBlock* currentBlock;
    PoolBlock* freeBlocks;
    PoolItem* nextItem;
    PoolBlock* firstBlock;
    uint32_t count;
};

// src: reasoned name (hands out the next free item of the arena)
// Returns the next unused item, starting a new block when the current one is full.
PoolItem* ItemPool::Allocate()
{
    if (!currentBlock || nextItem == currentBlock->items + 32) {
        PoolBlock* block;
        if (freeBlocks) {
            block = freeBlocks;
            freeBlocks = block->next;
        } else {
            block = static_cast<PoolBlock*>(BSTObjectArenaScrapAlloc_Allocate(&allocator, sizeof(PoolBlock)));
        }
        if (block) {
            block->next = 0;
            *tail = block;
            tail = &block->next;
        }
        currentBlock = block;
        nextItem = block->items;
        if (!firstBlock) {
            firstBlock = block;
        }
    }
    ++count;
    return nextItem++;
}
}   // namespace f4m_14170ed70

// @f4 0x14170ee30
// BSTArray<BSBoneLODSetting,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_14170ee40 {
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
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_14170ee40

// @f4 0x14170ee70
// BSTArray<BShkbUtils::StateRecursionData,BSScrapArrayAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_14170ee80 {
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
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 24);
}
}   // namespace f4m_14170ee80

// @f4 0x14170eef0
// BSTArray<BSFlattenedBoneRef,BSTArrayHeapAllocator>::SetAt   bstarray.inl:492
namespace f4m_14170ef00 {
struct RefCounted_14170ef00 {
    void** vtable;
    volatile long refCount;
};

struct Entry_14170ef00 {
    RefCounted_14170ef00* ptr;
    uint32_t unk08;
    uint32_t pad0c;
};

struct Container_14170ef00 {
    Entry_14170ef00* data;
};

extern "C" void BSTArray_SetAt(Container_14170ef00* self, uint32_t index, Entry_14170ef00* src)
{
    RefCounted_14170ef00* incoming = src->ptr;
    Entry_14170ef00* slot = &self->data[index];
    RefCounted_14170ef00* old = slot->ptr;
    if (old != incoming) {
        if (incoming != nullptr) {
            _InterlockedIncrement(&incoming->refCount);
        }
        slot->ptr = incoming;
        if (old != nullptr) {
            if (_InterlockedDecrement(&old->refCount) == 0) {
                void** vt = old->vtable;
                typedef void (*DtorFn)(RefCounted_14170ef00*);
                DtorFn fn = reinterpret_cast<DtorFn>(vt[1]);
                fn(old);
            }
        }
    }
    slot->unk08 = src->unk08;
}
}   // namespace f4m_14170ef00

// @f4 0x14170f0f0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedS   bstscattertable.h:370
namespace f4m_14170f100 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_2(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_5(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_2(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_14170f100

// @f4 0x14170f240
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTScatterTableEnt   bstscattertable.h:370
namespace f4m_14170f250 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_3(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_6(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_3(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_14170f250

// @f4 0x14170f670
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStr   bstscattertable.h:1077
namespace f4m_14170f680 {
struct HashMap_14170f680
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_2(HashMap_14170f680* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_2(HashMap_14170f680* map);

void BSTScatterTableBase_SetAtImpl_5(HashMap_14170f680* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_2(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_2(map);
}
}   // namespace f4m_14170f680

// @f4 0x14170f700
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTScatterTableEntry   bstscattertable.h:1077
namespace f4m_14170f710 {
struct HashMap_14170f710
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_3(HashMap_14170f710* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_3(HashMap_14170f710* map);

void BSTScatterTableBase_SetAtImpl_6(HashMap_14170f710* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_3(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_3(map);
}
}   // namespace f4m_14170f710

// @f4 0x141710190
// hkRefPtr<hkbStringEventPayload>::setAndDontIncrementRefCount   hkrefptr.inl:139
namespace f4m_1417101a0 {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_setAndDontIncrementRefCount(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace f4m_1417101a0
