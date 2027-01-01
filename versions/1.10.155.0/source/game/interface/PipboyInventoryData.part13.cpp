#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include "TESForm.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <type_traits>
#include <string.h>
#include "BSScrapArray.h"

// @f4 0x140c14ec0
// BSCRC32::CRC<BGSInventoryItem::Stack const *>   bscrc32.h:107
namespace f4m_140c14ed0 {
extern "C" {
void BSCRC32_GenerateCRC(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_3: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_3(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_140c14ed0

// @f4 0x140c14ee0
// BSCRC32::CRC<BGSInventoryItem::Stack const *>   bscrc32.h:96
namespace f4m_140c14ef0 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSCRC32_CRC_4(Key** key, int flags, Context* context)
{
    Handle handle;
    BSCRC32_GenerateCRC(&handle, *key, flags);
    return handle.value;
}
}   // namespace f4m_140c14ef0

// @f4 0x140c14fc0
// BSTScatterTableKernel<BSTScatterTableTraits<int,PipboyInventoryData::ItemEntry *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:606
namespace f4m_140c14fd0 {
struct ScatterTableEntry140c14fd0
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry140c14fd0* next;
};

struct ScatterTable140c14fd0
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry140c14fd0* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove_140c14fd0(ScatterTable140c14fd0* table, ScatterTableEntry140c14fd0* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry140c14fd0* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry140c14fd0* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry140c14fd0* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140c14fd0

// @f4 0x140c16e70
// BSTScatterTableKernel<BSTScatterTableTraits<int,PipboyInventoryData::ItemEntry *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:342
namespace f4m_140c16e80 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace f4m_140c16e80

// @f4 0x140c174a0
// BSTScatterTableBase<BSTScatterTableTraits<BGSInventoryItem::Stack const *,BGSInventoryItem::Stack const *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSInventoryItem::Stack const *>,BSTScat   bstscattertable.h:962
namespace f4m_140c174b0 {
struct Entry {
    void* field_00;
    void* payload;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback on every occupied entry, clears it, and optionally frees the storage.
void BSTScatterTableBase_KillTable(EntryTable* table, void (*callback)(Entry*, Entry*), bool freeStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->payload) {
                    callback(entry, entry);
                    entry->payload = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            void* memory = table->entries;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_140c174b0

// @f4 0x140c18040
// BSScrapArray<PipboyInventoryData::StackEntry *>::BSScrapArray<PipboyInventoryData::StackEntry *>   bsscraparray.inl:23
namespace f4m_140c18050 {
extern void BSTArrayBase_ctor(void*);

// Record whose tail storage is handed to the allocator.
struct Rec140c18050 {
    void* unk00;        // +0x00
    void* unk08;        // +0x08
    uint32_t unk10;     // +0x10
    uint32_t unk14;     // +0x14
    char slot18[1];     // +0x18, storage handed to the allocator
};

Rec140c18050* BSScrapArray_ctor(Rec140c18050* rec)
{
    rec->unk00 = 0;
    rec->unk08 = 0;
    rec->unk10 = 0;
    BSTArrayBase_ctor(rec->slot18);
    return rec;
}
}   // namespace f4m_140c18050

// @f4 0x140c18070
// BSTArray<PipboyInventoryData::StackEntry *,BSScrapArrayAllocator>::BSTArray<PipboyInventoryData::StackEntry *,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_140c18080 {
extern void BSTArrayBase_ctor(void*);

// Record whose tail storage is handed to the allocator.
struct Rec140c18080 {
    void* unk00;        // +0x00
    void* unk08;        // +0x08
    uint32_t unk10;     // +0x10
    uint32_t unk14;     // +0x14
    char slot18[1];     // +0x18, storage handed to the allocator
};

Rec140c18080* BSTArray_ctor(Rec140c18080* rec)
{
    rec->unk00 = 0;
    rec->unk08 = 0;
    rec->unk10 = 0;
    BSTArrayBase_ctor(rec->slot18);
    return rec;
}
}   // namespace f4m_140c18080

// @f4 0x140c187d0
// BSTArray<PipboyInventoryData::StackEntry *,BSScrapArrayAllocator>::~BSTArray<PipboyInventoryData::StackEntry *,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_140c187e0 {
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

    void BSTArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_140c187e0

// @f4 0x140c18830
// BSTList<PipboyInventoryData::StackEntry *,BSTListHeapAllocator>::~BSTList<PipboyInventoryData::StackEntry *,BSTListHeapAllocator>   bstlist.inl:138
namespace f4m_140c18840 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSTList_Clear(void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSTList_dtor(void* apArg1)
{
    BSTList_Clear(apArg1);
    void* obj = *(void**)apArg1;
    if (obj != nullptr)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, obj, 0);
        *(void**)apArg1 = nullptr;
    }
}
}   // namespace f4m_140c18840

// @f4 0x140c19200
// BSTScatterTableEntry<BGSInventoryItem::Stack const *,BGSInventoryItem::Stack const *,BSTSetKeyValuePolicy>::`scalar deleting destructor'
namespace f4m_140c19210 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_destructor(void** self, uint32_t flags) {
    self[1] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140c19210

// @f4 0x140c195a0
// BSTArray<PipboyInventoryData::StackEntry *,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_140c195b0 {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    void* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// Appends one element and hands back its index, or -1 when the array could not grow.
uint32_t BSTArray_Add(ScrapPointerArray* array, void* const& value)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, available, sizeof(value));
    if (index != uint32_t(-1))
    {
        new (array->elements + index) void*(value);
    }
    return index;
}
}   // namespace f4m_140c195b0

// @f4 0x140c19860
// BSTArray<PipboyInventoryData::StackEntry *,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140c19870 {
struct PipboyInventoryData_StackEntry;  // PipboyInventoryData::StackEntry
class ScrapHeap;

// BSTArray<PipboyInventoryData::StackEntry*, BSScrapArrayAllocator>
struct PipboyInventoryData_StackEntryPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t PipboyInventoryData_StackEntryPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(PipboyInventoryData_StackEntry*));
}
}   // namespace f4m_140c19870

// @f4 0x140c19960
// BSTListHeapAllocator<PipboyInventoryData::StackEntry *>::Allocate   bstlist.inl:1306
namespace f4m_140c19970 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTListHeapAllocator_Allocate()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    return MemoryManager_Allocate(&DAT_1438cc980, 24, 0, false);
}
}   // namespace f4m_140c19970

// @f4 0x140c199a0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<int,PipboyInventoryData::ItemEntry *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140c199b0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140c199b0

// @f4 0x140c19a40
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSInventoryItem::Stack const *,BGSInventoryItem::Stack const *,BSTSetKeyValuePolicy> >::Allocate   bstscattertable.h:1665
namespace f4m_140c19a50 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_3(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140c19a50

// @f4 0x140c19c10
// BSTArray<PipboyInventoryData::StackEntry *,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_140c19c20 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear(bool enable);
};

void NiCamera::BSTArray_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_140c19c20

// @f4 0x140c19c80
// BSTList<PipboyInventoryData::StackEntry *,BSTListHeapAllocator>::Clear   bstlist.inl:970
namespace f4m_140c19c90 {
struct MemoryPool;

struct ListNode
{
    ListNode* next;
    ListNode* prev;
};

struct ListOwner
{
    ListNode* head;
};

void MemoryManager_UpdateInitState(MemoryPool* pool, int* initState);
void MemoryManager_Deallocate(MemoryPool* pool, void* memory, int flags);

extern MemoryPool DAT_1438cc980;
extern int DAT_1438cce00;

void BSTList_Clear(ListOwner* owner)
{
    if (owner->head != NULL)
    {
        ListNode* node = owner->head->next;
        while (node != owner->head)
        {
            ListNode* next = node->next;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, node, 0);
            node = next;
        }
        owner->head->prev = owner->head;
        owner->head->next = owner->head;
    }
}
}   // namespace f4m_140c19c90

// @f4 0x140c19df0
// BSTList<PipboyInventoryData::StackEntry *,BSTListHeapAllocator>::CreateList   bstlist.inl:1057
namespace f4m_140c19e00 {
struct ListNode
{
    ListNode* next;
    ListNode* prev;
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* pool, int* initState);

bool BSTList_CreateList(ListNode** result)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ListNode* node = (ListNode*)DAT_1438cc980.Allocate(0x18, 0, false);
    *result = node;
    if (node != NULL)
    {
        node->next = node;
        (*result)->prev = *result;
    }
    return *result != NULL;
}
}   // namespace f4m_140c19e00

// @f4 0x140c19e50
// BSTList<PipboyInventoryData::StackEntry *,BSTListHeapAllocator>::CreateNode   bstlist.inl:1095
namespace f4m_140c19e60 {
// BSTList_CreateNode: makes a new 24-byte node on the heap and builds a copy of the given value in it; returns the node (or
// null). The list's own fields are not used. The list, its node and the value are private stand-ins in own words;
// MemoryManager::Allocate is bound by name.

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

struct NodeValue
{
    void* data;
};

struct ListNode
{
    ListNode* links[2];
    NodeValue value;
};

struct NodeList
{
    ListNode* BSTList_CreateNode(const NodeValue& value);
};

ListNode* NodeList::BSTList_CreateNode(const NodeValue& value)
{
    ListNode* node = static_cast<ListNode*>(GetMemoryManager().Allocate(sizeof(ListNode), 0, false));
    if (node)
        new (&node->value) NodeValue(value);
    return node;
}
}   // namespace f4m_140c19e60

// @f4 0x140c19eb0
// BSTListHeapAllocator<PipboyInventoryData::StackEntry *>::Deallocate   bstlist.inl:1314
namespace f4m_140c19ec0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTListHeapAllocator_Deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140c19ec0

// @f4 0x140c19ef0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSInventoryItem::Stack const *,BGSInventoryItem::Stack const *,BSTSetKeyValuePolicy> >::Deallocate   bstscattertable.h:1666
namespace f4m_140c19f00 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140c19f00

// @f4 0x140c19f30
// BSTList<PipboyInventoryData::StackEntry *,BSTListHeapAllocator>::DestroyList   bstlist.inl:1077
namespace f4m_140c19f40 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSTList_DestroyList(void* apArg1)
{
    void* lValue = *(void**)apArg1;
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, lValue, 0);
    *(void**)apArg1 = 0;
}
}   // namespace f4m_140c19f40

// @f4 0x140c1a0b0
// BSTScatterTableKernel<BSTScatterTableTraits<int,PipboyInventoryData::ItemEntry *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:301
namespace f4m_140c1a0c0 {
// One entry of the hash map: key, value, chain link.
struct Entry140c1a0c0 {
    uint32_t key;            // 00
    void* value;             // 08
    Entry140c1a0c0* next;    // 10 (null when the slot is empty)
};

// A BSTScatterTable keyed by uint32_t.
struct ScatterTable140c1a0c0 {
    char pad00[4];
    uint32_t capacity;          // 04
    char pad08[8];
    Entry140c1a0c0* sentinel;   // 10 (end of chain)

    Entry140c1a0c0* BSTScatterTableKernel_GetAt_4(Entry140c1a0c0* entries, uint32_t hash, const uint32_t& key);
};

// BSTScatterTable::find: the entry for `key` in the chain of its bucket, or null.
Entry140c1a0c0* ScatterTable140c1a0c0::BSTScatterTableKernel_GetAt_4(Entry140c1a0c0* entries, uint32_t hash, const uint32_t& key)
{
    Entry140c1a0c0* result = NULL;
    if (entries != NULL)
    {
        Entry140c1a0c0* entry = &entries[hash & (capacity - 1)];
        if (entry != NULL && entry->next != NULL)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != NULL && entry != sentinel);
        }
    }
    return result;
}
}   // namespace f4m_140c1a0c0

// @f4 0x140c1a1c0
// BSTScatterTableBase<BSTScatterTableTraits<int,PipboyInventoryData::ItemEntry *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<i   bstscattertable.h:1133
namespace f4m_140c1a1d0 {
struct Entry140c1a1d0 {
    uint32_t key;
    uint32_t unk04;
    void* value;
    Entry140c1a1d0* next;
};

struct Table140c1a1d0 {
    uint32_t unk00;
    uint32_t capacity;
    uint8_t unk08[0x8];
    Entry140c1a1d0* sentinel;
    uint8_t unk18[0x8];
    Entry140c1a1d0* entries;
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

// Looks the key up in the table and copies its value out when present.
bool BSTScatterTableBase_GetAtImpl(Table140c1a1d0* table, const uint32_t* key, void** value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    Entry140c1a1d0* found = nullptr;
    if (table->entries) {
        Entry140c1a1d0* entry = &table->entries[hash & (table->capacity - 1)];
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
    bool present = found != nullptr;
    if (present)
        *value = found->value;
    return present;
}
}   // namespace f4m_140c1a1d0

// @f4 0x140c1a2f0
// BSTScatterTableBase<BSTScatterTableTraits<BGSInventoryItem::Stack const *,BGSInventoryItem::Stack const *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSInventoryItem::Stack const *>,BSTScat   bstscattertable.h:1133
namespace f4m_140c1a300 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

struct _140c1a300_Entry {
    uint64_t val;
    _140c1a300_Entry* next;
};

struct _140c1a300_Table {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t f0c;
    _140c1a300_Entry* sentinel;
    uint64_t f18;
    _140c1a300_Entry* entries;

    // Looks up a 64-bit key in the scatter table and stores it on hit.
    // src: reasoned name
    bool Find_140c1a300(const uint64_t* key, uint64_t* out);
};

bool _140c1a300_Table::Find_140c1a300(const uint64_t* key, uint64_t* out) {
    uint32_t h;
    BSCRC32_GenerateCRC(&h, *key, 0);
    _140c1a300_Entry* found = 0;
    if (entries) {
        _140c1a300_Entry* cur = &entries[h & (capacity - 1)];
        if (cur && cur->next) {
            uint64_t k = *key;
            do {
                if (cur->val == k) {
                    found = cur;
                    break;
                }
                cur = cur->next;
            } while (cur && cur != sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *out = found->val;
    }
    return ok;
}
}   // namespace f4m_140c1a300

// @f4 0x140c1a420
// BSTScatterTableKernel<BSTScatterTableTraits<int,PipboyInventoryData::ItemEntry *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:236
namespace f4m_140c1a430 {
// BSTScatterTableEntry<int, PipboyInventoryData::ItemEntry*>: one slot of the hash table.
struct IntPipboyInventoryData_ItemEntryEntry {
    uint32_t key;
    void* value;
    IntPipboyInventoryData_ItemEntryEntry* next;
};

// BSTScatterTableKernel for keys int and values PipboyInventoryData::ItemEntry*: the counts of a hash table.
struct IntPipboyInventoryData_ItemEntryEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    IntPipboyInventoryData_ItemEntryEntry* GetNewEntry(IntPipboyInventoryData_ItemEntryEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
IntPipboyInventoryData_ItemEntryEntry* IntPipboyInventoryData_ItemEntryEntryKernel::GetNewEntry(IntPipboyInventoryData_ItemEntryEntry* entries)
{
    IntPipboyInventoryData_ItemEntryEntry* entry = nullptr;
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
}   // namespace f4m_140c1a430

// @f4 0x140c1a4e0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSInventoryItem::Stack const *,BGSInventoryItem::Stack const *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSInventoryItem::Stack const *>,BSTSc   bstscattertable.h:236
namespace f4m_140c1a4f0 {
struct HashEntry_140c1a4f0
{
    uint64_t value;     // 00
    HashEntry_140c1a4f0* next;    // 08
};

struct HashTable_140c1a4f0
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_140c1a4f0* BSTScatterTableKernel_GetNewEntry_3(HashTable_140c1a4f0* table, HashEntry_140c1a4f0* entries)
{
    HashEntry_140c1a4f0* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_140c1a4f0* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_140c1a4f0

// @f4 0x140c1a580
// BSTScatterTableKernel<BSTScatterTableTraits<int,PipboyInventoryData::ItemEntry *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:171
namespace f4m_140c1a590 {
// addr: 0x140cd2190
// src: reasoned name

struct Node140cd2190 {
    char pad[0x10];
    void* field10;
};

Node140cd2190* BSTScatterTableKernel_GetOccupied(Node140cd2190* cur, Node140cd2190* end)
{
    auto keepGoing = [](Node140cd2190* c, Node140cd2190* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(cur, end))
        cur = (Node140cd2190*)((char*)cur + 0x18);
    return cur;
}
}   // namespace f4m_140c1a590

// @f4 0x140c1a610
// BSTHashMapBase<BSTHashMapTraits<int,PipboyInventoryData::ItemEntry *,BSTDefaultScatterTable<int,PipboyInventoryData::ItemEntry *> > >::GetValue   bsthashmap.h:394
namespace f4m_140c1a620 {
struct StandInStruct {
    uint64_t field0;
    uint64_t field8;
};

void BSTHashMapBase_GetValue(uint64_t* a, StandInStruct* b, uint64_t* c)
{
    uint64_t* ptr = (uint64_t*)b->field0;
    if (ptr != 0)
    {
        *c = ptr[1];
    }
}
}   // namespace f4m_140c1a620

// @f4 0x140c1a630
// BSTScatterTableBase<BSTScatterTableTraits<int,PipboyInventoryData::ItemEntry *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<i   bstscattertable.h:1369
namespace f4m_140c1a640 {
struct StandInStruct {
    uint64_t field0;
    uint64_t field8;
};

void BSTScatterTableBase_GetValueImpl(uint64_t* a, StandInStruct* b, uint64_t* c)
{
    uint64_t* ptr = (uint64_t*)b->field0;
    if (ptr != 0)
    {
        *c = ptr[1];
    }
}
}   // namespace f4m_140c1a640

// @f4 0x140c1a670
// BSTScatterTableDefaultHashPolicy<BGSInventoryItem::Stack const *>::Hash   bstscattertable.h:1634
namespace f4m_140c1a680 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSTScatterTableDefaultHashPolicy_Hash_2(Context* context, Key** key)
{
    Handle handle;
    BSCRC32_GenerateCRC(&handle, *key, 0);
    return handle.value;
}
}   // namespace f4m_140c1a680

// @f4 0x140c1ac00
// BSTScatterTableKernel<BSTScatterTableTraits<BGSInventoryItem::Stack const *,BGSInventoryItem::Stack const *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSInventoryItem::Stack const *>,BSTSc   bstscattertable.h:148
namespace f4m_140c1ac10 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_3()
{
}
}   // namespace f4m_140c1ac10

// @f4 0x140c1ac90
// BSTScatterTableKernel<BSTScatterTableTraits<int,PipboyInventoryData::ItemEntry *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:360
namespace f4m_140c1aca0 {
struct HashEntry
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int free;
    unsigned int pad0C;
    HashEntry* sentinel;
};

bool BSTScatterTableKernel_QContainsKey(HashTable* table, HashEntry* entries, unsigned int hash, const unsigned int* key)
{
    HashEntry* found = 0;
    HashEntry* entry;
    if (entries) {
        entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next != 0) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_140c1aca0

// @f4 0x140c1acf0
// BSTScatterTableBase<BSTScatterTableTraits<int,PipboyInventoryData::ItemEntry *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<i   bstscattertable.h:1138
namespace f4m_140c1ad00 {
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, int unused);

struct HashEntry
{
    unsigned int key;     // 0x00
    void* value;          // 0x08
    HashEntry* next;      // 0x10
};

struct HashTable
{
    unsigned int pad;     // 0x00
    unsigned int capacity; // 0x04
    unsigned int free;    // 0x08
    unsigned int grow;    // 0x0C
    HashEntry* eol;       // 0x10
    void* allocator;      // 0x18
    HashEntry* entries;   // 0x20
};

bool BSTScatterTableBase_QContainsKeyImpl(HashTable* table, const unsigned int* key)
{
    unsigned int hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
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
                if (!entry)
                    break;
            } while (entry != table->eol);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_140c1ad00

// @f4 0x140c1b350
// BSTEventSource<InventoryInterface::FavoriteChangedEvent>::RegisterSink   bstevent.h:131
namespace f4m_140c1b360 {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_RegisterSink_4(RegistrationLists* lists, void* item)
{
	if (!item)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(item);
	else
		lists->inactive.AddUnique(item);
	uint32_t index = lists->pending.Find(item);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace f4m_140c1b360

// @f4 0x140c1bd00
// BSTHashMapBase<BSTHashMapTraits<int,PipboyInventoryData::ItemEntry *,BSTDefaultScatterTable<int,PipboyInventoryData::ItemEntry *> > >::Remove   bsthashmap.h:238
namespace f4m_140c1bd10 {
struct UnkMap_140c1bd10
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_140c1bd10
{
    uint64_t unk00;
    UnkMap_140c1bd10 map;  // 08
};

void BSCRC32_GenerateCRC_2(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt(UnkMap_140c1bd10* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove(UnkOwner_140c1bd10* a_this, const uint32_t* a_key)
{
    UnkMap_140c1bd10* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *a_key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_140c1bd10

// @f4 0x140c1bda0
// BSTScatterTableKernel<BSTScatterTableTraits<int,PipboyInventoryData::ItemEntry *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:691
namespace f4m_140c1bdb0 {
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
}   // namespace f4m_140c1bdb0

// @f4 0x140c1bfa0
// BSTScatterTableBase<BSTScatterTableTraits<int,PipboyInventoryData::ItemEntry *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<i   bstscattertable.h:1159
namespace f4m_140c1bfb0 {
struct UnkMap_140c1bfb0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt(UnkMap_140c1bfb0* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl(UnkMap_140c1bfb0* map, const uint32_t* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt(map, map->entries, hash, key, &found);
}
}   // namespace f4m_140c1bfb0

// @f4 0x140c1c410
// BSTScatterTableKernel<BSTScatterTableTraits<int,PipboyInventoryData::ItemEntry *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:370
namespace f4m_140c1c420 {
struct ScatterEntry
{
    uint32_t key;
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

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_4(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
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
}   // namespace f4m_140c1c420

// @f4 0x140c1ca80
// BSTScatterTableBase<BSTScatterTableTraits<int,PipboyInventoryData::ItemEntry *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<i   bstscattertable.h:1077
namespace f4m_140c1ca90 {
// A hash map whose entry table sits at +0x20.
struct HashMap_140c1ca90
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_140c1ca90* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash(HashMap_140c1ca90* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_4(HashMap_140c1ca90* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash(map);
    }
}
}   // namespace f4m_140c1ca90

// @f4 0x140c1cba0
// BSTScatterTableBase<BSTScatterTableTraits<BGSInventoryItem::Stack const *,BGSInventoryItem::Stack const *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSInventoryItem::Stack const *>,BSTScat   bstscattertable.h:1077
namespace f4m_140c1cbb0 {
struct HashMap_140c1cbb0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_3(HashMap_140c1cbb0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_4(HashMap_140c1cbb0* map);

void BSTScatterTableBase_SetAtImpl_6(HashMap_140c1cbb0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_3(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_4(map);
}
}   // namespace f4m_140c1cbb0

// @f4 0x140c1d250
// BSTEventSource<InventoryInterface::FavoriteChangedEvent>::UnregisterSink   bstevent.h:166
namespace f4m_140c1d260 {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_5(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_UnregisterSink_5(ObjectLists* lists, ListedObject* object)
{
    if (!object) {
        return;
    }
    BSSpinLock_Lock(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = object;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            BSTArray_RemoveFast_5(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == object) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace f4m_140c1d260
