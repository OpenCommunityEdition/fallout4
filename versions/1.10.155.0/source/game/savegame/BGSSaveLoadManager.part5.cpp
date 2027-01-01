#include "f4_common.h"
#include <windows.h>
#include <string.h>
#include <stdio.h>
#include <io.h>
#include "BSFixedString.h"
#include <stdint.h>
#include <stdlib.h>
#include "MemoryManager.h"
#include <new>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "TESForm.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <Windows.h>
#include <stdarg.h>
#include "havok_base.h"
#include "NiObject.h"

// @f4 0x140cf4f00
// ClearArray<BGSSaveLoadFileEntry,BSTArrayHeapAllocator>   bstarrayalg.h:137
namespace f4m_140cf4f10 {
struct Element;

struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element** begin() const { return base.size == 0 ? 0 : static_cast<Element**>(allocator.data); }
    Element** end() const { return base.size == 0 ? 0 : static_cast<Element**>(allocator.data) + base.size; }
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void BGSSaveLoadFileEntry_dtor(Element* element);
void MemoryManager_UpdateInitState(char* heap, int* state);
void MemoryManager_Deallocate(char* heap, void* memory, bool aligned);

// Destroys and frees every element, then optionally releases the array's storage.
void ClearArray_f(ElementList* list, bool freeStorage)
{
    for (Element* element : *list) {
        if (element) {
            BGSSaveLoadFileEntry_dtor(element);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, element, false);
        }
    }
    if (list->allocator.data) {
        if (freeStorage)
            list->allocator.Deallocate();
        list->base.size = 0;
    }
}
}   // namespace f4m_140cf4f10

// @f4 0x140cf5190
// Find<BGSSaveLoadFileEntry *,ArrayEqualFunctor<BGSSaveLoadFileEntry *,BGSSaveLoadFileEntry *>,BSTArrayHeapAllocator,BGSSaveLoadFileEntry *>   bstarrayalg.h:197
namespace f4m_140cf51a0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_f(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140cf51a0

// @f4 0x140cf51e0
// FindFirstGreaterEqualSorted<BGSSaveLoadFileEntry *,int __cdecl(BGSSaveLoadFileEntry *,BGSSaveLoadFileEntry *),BSTArrayHeapAllocator,BGSSaveLoadFileEntry *>   bstarrayalg.inl:262
namespace f4m_140cf51f0 {
// addr: 0x140cf51f0
// src: Fallout 4 PC_PDB_2019 0x140cf51f0 (FindFirstGreaterEqualSorted, BGSSaveLoadFileEntry pointer array with a comparison function)

class BGSSaveLoadFileEntry;

struct BSTArray_140cf51f0 {
    BGSSaveLoadFileEntry** data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;

    BGSSaveLoadFileEntry* const& operator[](uint32_t auiIndex) const { return data[auiIndex]; }
};

// Binary search of a sorted array with a three-way comparison (value against element): the index of an equal
// element, else the index where the value would be inserted.
unsigned int FindFirstGreaterEqualSorted_f(const BSTArray_140cf51f0& arArray, BGSSaveLoadFileEntry* const& arValue,
                           int (&arFunctor)(BGSSaveLoadFileEntry*, BGSSaveLoadFileEntry*))
{
    int iFound = -1;
    int iLow = 0;
    if (arArray.size == 0) {
        iFound = iLow;
    } else {
        int iHigh = static_cast<int>(arArray.size) - 1;
        while (iLow <= iHigh && iFound == -1) {
            const int iMid = ((iHigh - iLow) >> 1) + iLow;
            const int iResult = arFunctor(arValue, arArray[iMid]);
            if (iResult > 0) {
                iLow = iMid + 1;
            } else if (iResult < 0) {
                iHigh = iMid - 1;
            } else {
                iFound = iMid;
            }
        }
        if (iFound == -1) {
            iFound = iLow;
        }
    }
    return iFound;
}
}   // namespace f4m_140cf51f0

// @f4 0x140cf5280
// FindFirstGreaterEqualSorted<BGSSaveLoadFileEntry *,int __cdecl(BGSSaveLoadFileEntry *,BGSSaveLoadFileEntry *),BSTArrayHeapAllocator,BGSSaveLoadFileEntry *>   bstarrayalg.inl:210
namespace f4m_140cf5290 {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    unsigned int GetSize() const { return size; }

    const T& operator[](unsigned int index) const {
        return static_cast<const T*>(this->data)[index];
    }
};

class BGSSaveLoadFileEntry;
typedef int CompareSaveEntries(BGSSaveLoadFileEntry*, BGSSaveLoadFileEntry*);

// src: PC_PDB_2019 0x140cf5290
template <class T, class Compare, class Allocator, class Key>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray,
    const Key& arValue, const Compare& arFunctor, bool& arbFoundExact);

template <>
unsigned int FindFirstGreaterEqualSorted<BGSSaveLoadFileEntry*, CompareSaveEntries, BSTArrayHeapAllocator, BGSSaveLoadFileEntry*>(const BSTArray<BGSSaveLoadFileEntry*, BSTArrayHeapAllocator>& arArray,
    BGSSaveLoadFileEntry* const& arValue, CompareSaveEntries& arFunctor, bool& arbFoundExact) {
    arbFoundExact = false;
    int match = -1;
    int lower = 0;
    const unsigned int count = arArray.GetSize();
    if (count == 0) {
        match = lower;
    } else {
        int upper = count - 1;
        while (lower <= upper && match == -1) {
            int middle = lower + ((upper - lower) >> 1);
            int comparison = arFunctor(arValue, arArray[middle]);
            if (comparison > 0) {
                lower = middle + 1;
            } else if (comparison < 0) {
                upper = middle - 1;
            } else {
                match = middle;
                arbFoundExact = true;
            }
        }
        if (match == -1)
            match = lower;
    }

    return match;
}
}   // namespace f4m_140cf5290

// @f4 0x140cf5320
// BSTArray<BGSSaveLoadFileEntry *,BSTArrayHeapAllocator>::ForEach<BSContainer::ArrayElementDeleter<BGSSaveLoadFileEntry> >   bstarray.h:676
namespace f4m_140cf5330 {
// BSTArray_ForEach: destroys every item an array points to with BGSSaveLoadFileEntry_dtor and returns its memory to the heap;
// empty slots are passed over. Returns 1. The array and its items are private stand-ins; MemoryManager::Deallocate is
// bound by name.

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

class Item;

void BGSSaveLoadFileEntry_dtor(Item* item);

struct ItemArray
{
    bool empty() const { return base.size == 0; }
    Item** begin() { return empty() ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() { return empty() ? 0 : static_cast<Item**>(allocator.data) + base.size; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t BSTArray_ForEach(ItemArray* items)
{
    for (Item* item : *items)
    {
        if (item)
        {
            BGSSaveLoadFileEntry_dtor(item);
            GetMemoryManager().Deallocate(item, false);
        }
    }
    return 1;
}
}   // namespace f4m_140cf5330

// @f4 0x140cf59d0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:342
namespace f4m_140cf59e0 {
extern "C" void BSFixedString_op_assign(void* dst, void* src);
struct Entry {
    uint32_t key;
    uint32_t pad4;
    uint64_t val;
    Entry* next;
};
struct Table {
    uint32_t pad0;
    uint32_t cap;
    void* pad8;
    Entry* sentinel;
};
bool BSTScatterTableKernel_GetAt_2(Table* t, Entry* entries, uint32_t hash, uint32_t* keyPtr, void* outVal) {
    Entry* found = 0;
    if (entries) {
        Entry* e = &entries[hash & (t->cap - 1)];
        if (e && e->next) {
            uint32_t k = *keyPtr;
            do {
                if (e->key == k) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != t->sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        BSFixedString_op_assign(outVal, &found->val);
    }
    return ok;
}
}   // namespace f4m_140cf59e0

// @f4 0x140cf5a40
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:342
namespace f4m_140cf5a50 {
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

void BSFixedString_op_assign(void* context, void* value);

// Looks up a key in a chained hash table; when the key is found, passes its stored value on.
bool BSTScatterTableKernel_GetAt_3(ChainTable* table, ChainNode* buckets, uint32_t hash, const uint64_t* key, void* context) {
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
        BSFixedString_op_assign(context, &found->value);
    }
    return ok;
}
}   // namespace f4m_140cf5a50

// @f4 0x140cf5b70
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:962
namespace f4m_140cf5b80 {
// A pooled string handle. It is one machine word wide, which is what places the two handles
// of an entry at +0x00 and +0x08 with the entry's payload right after them; only its
// destructor is called here. The type is not in include/ yet (Q5).
struct BSFixedString
{
    ~BSFixedString();

    const char* text; // +0x00
};

// One record of the table: two string handles and, at +0x10, the block that belongs to the
// pair rather than to the record.
struct NamedEntry
{
    BSFixedString first;  // +0x00
    BSFixedString second; // +0x08
    void* payload;        // +0x10
};

// The records, and the counts that go with them: how many there are at +0x04, and the two
// counts kept in step with it at +0x08 and +0x0c.
struct NamedEntryTable
{
    uint32_t gap00;       // +0x00
    uint32_t count;       // +0x04
    uint32_t field08;     // +0x08
    uint32_t field0c;     // +0x0c
    uint8_t gap10[0x10];  // +0x10
    NamedEntry* entries;  // +0x20
};

// Called for every record that still owns a block, before that block is dropped from the
// record.
typedef void (*NamedEntryVisitor)(NamedEntry* entry, BSFixedString* second);

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* self, uint32_t* state);

// Drops every record of the table: each record still holding a block is handed to `visitor`
// first, then both of its strings are released and the block is forgotten. With `release` the
// block of records itself goes back to the memory manager and the table is emptied; either
// way the two counts behind the record count end up equal to it.
void BSTScatterTableBase_KillTable_2(NamedEntryTable* table, NamedEntryVisitor visitor, bool release)
{
    NamedEntry* entry = table->entries;

    if (entry != 0) {
        uint32_t remaining = table->count;
        while (remaining != 0) {
            --remaining;

            if (entry->payload != 0) {
                visitor(entry, &entry->second);
                entry->payload = 0;
                entry->second.~BSFixedString();
                entry->first.~BSFixedString();
            }

            ++entry;
        }

        if (release) {
            void* block = table->entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(block, false);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }

    table->field08 = table->count;
    table->field0c = table->count;
}
}   // namespace f4m_140cf5b80

// @f4 0x140cf5eb0
// RemoveFirstEqual<BGSSaveLoadFileEntry *,ArrayEqualFunctor<BGSSaveLoadFileEntry *,BGSSaveLoadFileEntry *>,BSTArrayHeapAllocator,BGSSaveLoadFileEntry *>   bstarrayalg.h:409
namespace f4m_140cf5ec0 {
// A pointer array laid out as the engine's arrays are.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Removes the first entry equal to the given pointer; returns whether one was found.
bool RemoveFirstEqual_2(PointerArray* array, void** target)
{
    uint32_t index = 0xFFFFFFFF;
    for (int i = 0; static_cast<uint32_t>(i) < array->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *target) {
            index = i;
        }
    }
    if (index != 0xFFFFFFFF) {
        if (array->base.size == 1) {
            if (array->allocator.data) {
                array->base.size = 0;
            }
        } else {
            uint32_t count = array->base.size - index - 1;
            array->base.MoveItems(array->allocator.data, index, index + 1, count, sizeof(void*));
            --array->base.size;
        }
    }
    return index != 0xFFFFFFFF;
}
}   // namespace f4m_140cf5ec0

// @f4 0x140cf5f50
// RemoveFirstEqual<BGSSaveLoadFileEntry *,BSTArrayHeapAllocator,BGSSaveLoadFileEntry *>   bstarrayalg.h:417
namespace f4m_140cf5f60 {
// A pointer array laid out as the engine's arrays are.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Removes the first entry equal to the given pointer; returns whether one was found.
bool RemoveFirstEqual_f(PointerArray* array, void** target)
{
    uint32_t index = 0xFFFFFFFF;
    for (int i = 0; static_cast<uint32_t>(i) < array->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *target) {
            index = i;
        }
    }
    if (index != 0xFFFFFFFF) {
        if (array->base.size == 1) {
            if (array->allocator.data) {
                array->base.size = 0;
            }
        } else {
            uint32_t count = array->base.size - index - 1;
            array->base.MoveItems(array->allocator.data, index, index + 1, count, sizeof(void*));
            --array->base.size;
        }
    }
    return index != 0xFFFFFFFF;
}
}   // namespace f4m_140cf5f60

// @f4 0x140cf5ff0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:438
namespace f4m_140cf6000 {
struct FixedStr_140cf6000 { void* pData; };
extern "C" {
void BSFixedString_ctor_3(FixedStr_140cf6000* dst, const FixedStr_140cf6000* src);
void BSFixedString_op_assign(FixedStr_140cf6000* dst, const FixedStr_140cf6000* src);
}

struct ScatterEntry_140cf6000;
extern "C" void BSTScatterTableKernel_ConstructEntry(ScatterEntry_140cf6000* dst, ScatterEntry_140cf6000* next, const uint32_t* key, const FixedStr_140cf6000* value);

struct ScatterEntry_140cf6000 {
    uint32_t key;
    FixedStr_140cf6000 value;
    ScatterEntry_140cf6000* next;
    __forceinline ScatterEntry_140cf6000(ScatterEntry_140cf6000* nextEntry, const uint32_t& newKey, const FixedStr_140cf6000& newValue) {
        key = newKey;
        BSFixedString_ctor_3(&value, &newValue);
        next = nextEntry;
    }
};

struct ScatterTable_140cf6000;
extern ScatterEntry_140cf6000* BSTScatterTableKernel_GetNewEntry(ScatterTable_140cf6000* table, ScatterEntry_140cf6000* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_140cf6000 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140cf6000* sentinel;
    bool SetAt(ScatterEntry_140cf6000* entries, uint32_t hash, const uint32_t* key, const FixedStr_140cf6000* value);
};

// src: PC_PDB_2019 0x140cf6000
bool ScatterTable_140cf6000::SetAt(ScatterEntry_140cf6000* entries, uint32_t hash, const uint32_t* key, const FixedStr_140cf6000* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_140cf6000* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140cf6000(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140cf6000* cur = entry;
            do {
                if (cur->key == *key) {
                    BSFixedString_op_assign(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_140cf6000* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterEntry_140cf6000* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140cf6000), entry, sizeof(ScatterEntry_140cf6000));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140cf6000

// @f4 0x140cf6290
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:438
namespace f4m_140cf62a0 {
struct ValObj_140cf62a0 {
    uint64_t data;
};

extern "C" {
void BSFixedString_ctor_3(ValObj_140cf62a0* dst, const ValObj_140cf62a0* src);
void BSFixedString_op_assign(ValObj_140cf62a0* dst, const ValObj_140cf62a0* src);
}

struct ScatterEntry_140cf62a0;
extern "C" void BSTScatterTableKernel_ConstructEntry_2(ScatterEntry_140cf62a0* dst, ScatterEntry_140cf62a0* next, const uint64_t* key, const ValObj_140cf62a0* value);

struct ScatterEntry_140cf62a0 {
    uint64_t key;
    ValObj_140cf62a0 value;
    ScatterEntry_140cf62a0* next;

    ScatterEntry_140cf62a0(ScatterEntry_140cf62a0* nextEntry, const uint64_t& newKey, const ValObj_140cf62a0& newValue) {
        key = newKey;
        BSFixedString_ctor_3(&value, &newValue);
        next = nextEntry;
    }
};

struct ScatterTable_140cf62a0;
extern ScatterEntry_140cf62a0* BSTScatterTableKernel_GetNewEntry_3(ScatterTable_140cf62a0* table, ScatterEntry_140cf62a0* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_140cf62a0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140cf62a0* sentinel;
    bool SetAt(ScatterEntry_140cf62a0* entries, uint32_t hash, const uint64_t* key, const ValObj_140cf62a0* value);
};

// src: PC_PDB_2019 0x140cf62a0
bool ScatterTable_140cf62a0::SetAt(ScatterEntry_140cf62a0* entries, uint32_t hash, const uint64_t* key, const ValObj_140cf62a0* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_140cf62a0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140cf62a0(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140cf62a0* cur = entry;
            do {
                if (cur->key == *key) {
                    BSFixedString_op_assign(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_140cf62a0* freeEntry = BSTScatterTableKernel_GetNewEntry_3(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterEntry_140cf62a0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_2(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140cf62a0), entry, sizeof(ScatterEntry_140cf62a0));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_2(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140cf62a0

// @f4 0x140cf6560
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<un   bstscattertable.h:1098
namespace f4m_140cf6570 {
struct Table_140cf6570
{
    char pad0[0x20];
    void* entries;      // 0x20
};
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);
int BSTScatterTableKernel_SetAtIfNotPresent(Table_140cf6570* table, void* entries, uint32_t hash, uint32_t* key, void* a, void* b);
void BSTScatterTableBase_Rehash_2(Table_140cf6570* table);
bool BSTScatterTableBase_SetAtIfNotPresentImpl(Table_140cf6570* table, uint32_t* key, void* a, void* b)
{
    uint32_t hashValue;
    BSCRC32_GenerateCRC_2(&hashValue, *key, 0);
    uint32_t hash = hashValue;
    int result = BSTScatterTableKernel_SetAtIfNotPresent(table, table->entries, hash, key, a, b);
    while (result == 0)
    {
        BSTScatterTableBase_Rehash_2(table);
        result = BSTScatterTableKernel_SetAtIfNotPresent(table, table->entries, hash, key, a, b);
    }
    return result == 1;
}
}   // namespace f4m_140cf6570

// @f4 0x140cf6600
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<un   bstscattertable.h:1058
namespace f4m_140cf6610 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_2(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_2(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_2(object);
}
}   // namespace f4m_140cf6610

// @f4 0x140cf6720
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTable   bstscattertable.h:1058
namespace f4m_140cf6730 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_3(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_3(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_4(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_3(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_3(table);
    }
}
}   // namespace f4m_140cf6730

// @f4 0x140cf67b0
// SortedInsert<BGSSaveLoadFileEntry *,int __cdecl(BGSSaveLoadFileEntry *,BGSSaveLoadFileEntry *),BSTArrayHeapAllocator>   bstarrayalg.inl:336
namespace f4m_140cf67c0 {
class SortedArray;
class SortedObject;
typedef int (*EntryCompare)(const SortedObject* left, const SortedObject* right);

extern int32_t FindFirstGreaterEqualSorted_f(const SortedArray* entries, SortedObject* const& entry, EntryCompare compare);
extern void BSTArray_Insert(SortedArray* entries, uint32_t index, SortedObject* const& entry);

int32_t SortedInsert_f(SortedArray* entries, SortedObject* const& entry, EntryCompare compare)
{
    const int32_t index = FindFirstGreaterEqualSorted_f(entries, entry, compare);
    if (index != -1)
        BSTArray_Insert(entries, index, entry);
    return index;
}
}   // namespace f4m_140cf67c0

// @f4 0x140cf6d40
// BSTArray<BGSSaveLoadFileEntry *,BSTArrayHeapAllocator>::BSTArray<BGSSaveLoadFileEntry *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140cf6d50 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140cf6d50

// @f4 0x140cf7170
// BSTScatterTableDefaultKVStorage<unsigned int,BSFixedString>::BSTScatterTableDefaultKVStorage<unsigned int,BSFixedString>   bstscattertable.h:1611
namespace f4m_140cf7180 {
// The head of a record: a 32-bit value followed by an embedded container
// starting at offset 8.
struct RecordHead
{
    int value;
    int unk04;
};

void BSFixedString_ctor_3(void* container, void* other);

// src: reasoned name (stores the incoming value, initialises the embedded
// container and returns the record).
RecordHead* BSTScatterTableDefaultKVStorage_ctor(RecordHead* self, const int* value, void* other)
{
    self->value = *value;
    BSFixedString_ctor_3((unsigned char*)self + 8, other);
    return self;
}
}   // namespace f4m_140cf7180

// @f4 0x140cf71a0
// BSTScatterTableDefaultKVStorage<unsigned __int64,BSFixedString>::BSTScatterTableDefaultKVStorage<unsigned __int64,BSFixedString>   bstscattertable.h:1611
namespace f4m_140cf71b0 {
struct RefPtr {
    void* pointee;
};
void BSFixedString_ctor_3(void*,void*);

struct RefCountedHolder {
    int64_t unk00;
    RefPtr unk08;
};

RefCountedHolder* BSTScatterTableDefaultKVStorage_ctor_2(RefCountedHolder* self, const RefCountedHolder* rhs, const RefPtr* extra)
{
    self->unk00 = rhs->unk00;
    BSFixedString_ctor_3((void*)&self->unk08, (void*)extra);
    return self;
}
}   // namespace f4m_140cf71b0

// @f4 0x140cf7a70
// BSTArray<BGSSaveLoadFileEntry *,BSTArrayHeapAllocator>::~BSTArray<BGSSaveLoadFileEntry *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140cf7a80 {
struct BGSSaveLoadFileEntry;  // BGSSaveLoadFileEntry
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSSaveLoadFileEntry*, BSTArrayHeapAllocator>
struct BGSSaveLoadFileEntryPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSSaveLoadFileEntryPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140cf7a80

// @f4 0x140cf7ec0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTable   bstscattertable.h:1024
namespace f4m_140cf7ed0 {
struct OwnedObject;

struct PoolEntry2;
struct PoolTable2;

void BSTScatterTableKernel_NoOpFunctor(void*, void*);
void BSFixedString_dtor(void*);
void MemoryManager_Deallocate(uint64_t*,OwnedObject*,int);
void MemoryManager_UpdateInitState(uint64_t*, int*);

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;

struct PoolTable2
{
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    PoolEntry2* entries;
};

struct PoolEntry2
{
    uint64_t unk00;
    uint64_t unk08;
    int64_t unk10;
};

void BSTScatterTableBase_dtor_3(void* tablePtr)
{
    PoolTable2* table = (PoolTable2*)tablePtr;
    PoolEntry2* entry = table->entries;
    if (entry != nullptr)
    {
        uint32_t remaining = table->count;
        if (remaining != 0)
        {
            do
            {
                --remaining;
                if (entry->unk10 != 0)
                {
                    BSTScatterTableKernel_NoOpFunctor(entry, &entry->unk08);
                    entry->unk10 = 0;
                    BSFixedString_dtor(&entry->unk08);
                }
                ++entry;
            } while (remaining != 0);
        }
        PoolEntry2* released = table->entries;
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, (OwnedObject*)released, 0);
        table->count = 0;
        table->unk08 = 0;
        table->entries = nullptr;
        table->unk0c = 0;
    }
    else
    {
        table->count = 0;
        table->unk08 = 0;
        table->unk0c = 0;
    }
}
}   // namespace f4m_140cf7ed0

// @f4 0x140cf7fb0
// BSTScatterTableDefaultKVStorage<BSFixedString,BSFixedString>::~BSTScatterTableDefaultKVStorage<BSFixedString,BSFixedString>
namespace f4m_140cf7fc0 {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
};

void BSFixedString_dtor(Object* obj);

void BSTScatterTableDefaultKVStorage_dtor(Object* obj)
{
    BSFixedString_dtor(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 8));
    BSFixedString_dtor(obj);
}
}   // namespace f4m_140cf7fc0

// @f4 0x140cf8010
// BSTScatterTableEntry<BSFixedString,BSFixedString,BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry<BSFixedString,BSFixedString,BSTScatterTableDefaultKVStorage>   bstscattertable.h:73
namespace f4m_140cf8020 {
extern "C" {
    void BSFixedString_dtor(void* param);
}

struct TargetObject {
    uint64_t unk_field_0x00;
    uint64_t unk_field_0x08;
    uint64_t unk_field_0x10;
};

void BSTScatterTableEntry_dtor(TargetObject* self) {
    self->unk_field_0x10 = 0;
    BSFixedString_dtor((uint8_t*)self + 0x08);
    BSFixedString_dtor(self);
}
}   // namespace f4m_140cf8020

// @f4 0x140cf8790
// BSContainer::ArrayElementDeleter<BGSSaveLoadFileEntry>::operator()   bstarrayalg.h:114
namespace f4m_140cf87a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BGSSaveLoadFileEntry_dtor(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

int BSContainer_ArrayElementDeleter_op_call(void* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        BGSSaveLoadFileEntry_dtor(apArg2, apArg2);
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg2, 0);
    }
    return 1;
}
}   // namespace f4m_140cf87a0

// @f4 0x140cf8810
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:137
namespace f4m_140cf8820 {
void BSFixedString_op_assign(void*, void*);

bool BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_op_call(void* apArg1, void* apArg2, void* apArg3)
{
    BSFixedString_op_assign(*(void**)apArg1, apArg3);
    return true;
}
}   // namespace f4m_140cf8820

// @f4 0x140cf90f0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BSFixedString,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140cf9100 {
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
}   // namespace f4m_140cf9100

// @f4 0x140cf9190
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64,BSFixedString,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140cf91a0 {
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

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140cf91a0

// @f4 0x140cf9290
// BSTArray<BGSSaveLoadFileEntry *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140cf92a0 {
struct BGSSaveLoadFileEntry;  // BGSSaveLoadFileEntry

// BSTArray<BGSSaveLoadFileEntry*, BSTArrayHeapAllocator>
struct BGSSaveLoadFileEntryPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSSaveLoadFileEntryPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140cf92a0

// @f4 0x140cf9480
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:209
namespace f4m_140cf9490 {
void BSFixedString_ctor_3(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTScatterTableKernel_ConstructEntry_2(char* arg0, char* arg1, char* arg2, char* arg3)
{
    if (arg0 != 0) {
        char* value1 = *reinterpret_cast<char**>(arg2);
        *reinterpret_cast<char**>(arg0) = value1;
        BSFixedString_ctor_3((arg0 + 0x8), arg3);
        *reinterpret_cast<char**>((arg0 + 0x10)) = arg1;
    }
}
}   // namespace f4m_140cf9490

// @f4 0x140cf9570
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString,BSFixedString,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140cf9580 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_2(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140cf9580

// @f4 0x140cf95f0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64,BSFixedString,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140cf9600 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_4(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140cf9600

// @f4 0x140cf9680
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:211
namespace f4m_140cf9690 {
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
}   // namespace f4m_140cf9690

// @f4 0x140cfa190
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:301
namespace f4m_140cfa1a0 {
// One entry of the hash map: key, value, chain link.
struct Entry140cfa1a0 {
    uint32_t key;            // 00
    void* value;             // 08
    Entry140cfa1a0* next;    // 10 (null when the slot is empty)
};

// A BSTScatterTable keyed by uint32_t.
struct ScatterTable140cfa1a0 {
    char pad00[4];
    uint32_t capacity;          // 04
    char pad08[8];
    Entry140cfa1a0* sentinel;   // 10 (end of chain)

    Entry140cfa1a0* BSTScatterTableKernel_GetAt_4(Entry140cfa1a0* entries, uint32_t hash, const uint32_t& key);
};

// BSTScatterTable::find: the entry for `key` in the chain of its bucket, or null.
Entry140cfa1a0* ScatterTable140cfa1a0::BSTScatterTableKernel_GetAt_4(Entry140cfa1a0* entries, uint32_t hash, const uint32_t& key)
{
    Entry140cfa1a0* result = NULL;
    if (entries != NULL)
    {
        Entry140cfa1a0* entry = &entries[hash & (capacity - 1)];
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
}   // namespace f4m_140cfa1a0

// @f4 0x140cfa1f0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:301
namespace f4m_140cfa200 {
// One 24-byte slot of a scatter table: key, value, then the chain link.
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;      // 0x08
    ScatterEntry* next;  // 0x10, null while the slot is free
};

// Scatter table bookkeeping (BSTScatterTable layout, public modding-community facts).
struct ScatterTable
{
    uint32_t pad;
    uint32_t capacity;       // 0x04
    uint32_t freeCount;      // 0x08
    uint32_t freeIndex;      // 0x0c
    ScatterEntry* sentinel;  // 0x10, marks the end of a chain
};

// Walks the chain for hash looking for key; returns the entry or null.
ScatterEntry* BSTScatterTableKernel_GetAt_5(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const uint64_t* key)
{
    ScatterEntry* result = 0;
    if (entries)
    {
        ScatterEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace f4m_140cfa200

// @f4 0x140cfa250
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<un   bstscattertable.h:1133
namespace f4m_140cfa260 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    uint64_t field_18;
    HashEntry* entries;
};

extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);
extern void BSFixedString_op_assign(void* destination, uintptr_t* source);

// Looks up a key in a chained scatter table and copies the value out if it is present.
bool BSTScatterTableBase_GetAtImpl(HashTable* table, const uint32_t* key, void* destination)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[size_t(hash) & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->chainEnd);
        }
    }
    bool present = found != 0;
    if (present) {
        BSFixedString_op_assign(destination, &found->value);
    }
    return present;
}
}   // namespace f4m_140cfa260

// @f4 0x140cfa2f0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTable   bstscattertable.h:1133
namespace f4m_140cfa300 {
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
void BSFixedString_op_assign(void* destination, void* source);

// Looks up a key in a chained hash table and copies the found value to the destination.
bool BSTScatterTableBase_GetAtImpl_2(HashTable* table, uint64_t* key, void* destination)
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
        BSFixedString_op_assign(destination, &found->value);
    return result;
}
}   // namespace f4m_140cfa300

// @f4 0x140cfa940
// BSTArray<BGSSaveLoadFileEntry *,BSTArrayHeapAllocator>::Insert   bstarray.inl:745
namespace f4m_140cfa950 {
// Array object: the allocator (block pointer and capacity) followed by the element count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* block, uint32_t capacity, uint32_t index, uint32_t itemSize);

bool BSTArray_Insert(ItemArray* array, uint32_t index, void* const* value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    bool grown = BSTArrayBase_InsertUninitialized(&array->base, functor, array->allocator.data, array->allocator.capacity, index, sizeof(void*));
    if (grown) {
        void** element = static_cast<void**>(array->allocator.data) + index;
        if (element != nullptr) {
            *element = *value;
        }
    }
    return grown;
}
}   // namespace f4m_140cfa950

// @f4 0x140cfaa50
// BSTArray<BGSSaveLoadFileEntry *,BSTArrayHeapAllocator>::InsertUninitialized   bstarray.inl:1024
namespace f4m_140cfaa60 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_InsertUninitialized(uint32_t count);
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::BSTArray_InsertUninitialized(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_InsertUninitialized(this, functor, oldData, oldCapacity, count, 8);
}
}   // namespace f4m_140cfaa60

// @f4 0x140cfabb0
// BSTArray<BGSSaveLoadFileEntry *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140cfabc0 {
struct BGSSaveLoadFileEntry;  // BGSSaveLoadFileEntry

// BSTArray<BGSSaveLoadFileEntry*, BSTArrayHeapAllocator>
struct BGSSaveLoadFileEntryPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSSaveLoadFileEntryPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BGSSaveLoadFileEntry*));
}
}   // namespace f4m_140cfabc0

// @f4 0x140cfaca0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:148
namespace f4m_140cfacb0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_4()
{
}
}   // namespace f4m_140cfacb0

// @f4 0x140cfacc0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:148
namespace f4m_140cfacd0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_140cfacd0

// @f4 0x140cfb370
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:360
namespace f4m_140cfb380 {
struct HashEntry
{
    unsigned long long key;     // 00
    unsigned long long value;   // 08
    HashEntry* next;            // 10
};

struct HashTableHeader_140cfb380
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool BSTScatterTableKernel_QContainsKey(HashTableHeader_140cfb380* table, HashEntry* entries, unsigned int hash, const unsigned long long* key)
{
    HashEntry* found = 0;
    if (entries) {
        HashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_140cfb380

// @f4 0x140cfb3e0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTable   bstscattertable.h:1138
namespace f4m_140cfb3f0 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry_140cfb3f0 { uint64_t key; void* value; ScatterEntry_140cfb3f0* next; };

struct ScatterTable_140cfb3f0 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_140cfb3f0* sentinel;
    uint8_t pad18[8];
    ScatterEntry_140cfb3f0* entries;

    __forceinline ScatterEntry_140cfb3f0* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        ScatterEntry_140cfb3f0* result = 0;
        if (entries) {
            ScatterEntry_140cfb3f0* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

// src: reasoned name (hash-table membership test)
bool ScatterTableContains_140cfb3f0(ScatterTable_140cfb3f0* table, const uint64_t& key)
{
    return table->find(key) ? true : false;
}
}   // namespace f4m_140cfb3f0

// @f4 0x140cfb720
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<un   bstscattertable.h:916
namespace f4m_140cfb730 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint32_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_4(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_2();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_2() {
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
                BSCRC32_GenerateCRC_2(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_4(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_140cfb730

// @f4 0x140cfb940
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTable   bstscattertable.h:916
namespace f4m_140cfb950 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint64_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_6(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_3();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_3() {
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
                BSTScatterTableKernel_SetAt_6(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_140cfb950

// @f4 0x140cfbaf0
// BSTArray<BGSSaveLoadFileEntry *,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_140cfbb00 {
void BSTArray_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace f4m_140cfbb00

// @f4 0x140cfbbb0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:681
namespace f4m_140cfbbc0 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt(a, b, c, d, &value);
}
}   // namespace f4m_140cfbbc0

// @f4 0x140cfbbe0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTable   bstscattertable.h:1150
namespace f4m_140cfbbf0 {
// BSTScatterTableBase_RemoveAtImpl: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_140cfbbf0
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
	void BSTScatterTableBase_RemoveAtImpl(void* const& a_key, void* a_value);
};

void Table_140cfbbf0::BSTScatterTableBase_RemoveAtImpl(void* const& a_key, void* a_value)
{
	Table_140cfbbf0* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt(t->entries, hash, a_key, value);
}
}   // namespace f4m_140cfbbf0

// @f4 0x140cfc150
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<un   bstscattertable.h:1120
namespace f4m_140cfc160 {
// src: PC_PDB_2019 0x140cfc160

extern "C" void BSCRC32_GenerateCRC_2(uint32_t& crc, uint32_t key, uint32_t seed);
extern "C" int BSTScatterTableKernel_SetAtIfNotPresent(void* self, void* table, uint32_t crc, const uint32_t& key, const uint32_t& value, void* functor);
extern "C" void BSTScatterTableBase_Rehash_2(void* self);

struct NoOpFunctor { };
struct Table { uint8_t pad[0x20]; void* entries; };

bool BSTScatterTableBase_SetAtIfNotPresentImpl_2(Table* self, const uint32_t& key, const uint32_t& value)
{
    uint32_t crcRaw;
    BSCRC32_GenerateCRC_2(crcRaw, key, 0);
    uint32_t crc = crcRaw;
    NoOpFunctor functor;
    int result = BSTScatterTableKernel_SetAtIfNotPresent(self, self->entries, crc, key, value, &functor);
    while (result == 0) {
        BSTScatterTableBase_Rehash_2(self);
        result = BSTScatterTableKernel_SetAtIfNotPresent(self, self->entries, crc, key, value, &functor);
    }
    return result == 1;
}
}   // namespace f4m_140cfc160

// @f4 0x140cfc1f0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<un   bstscattertable.h:1077
namespace f4m_140cfc200 {
// A hash map whose entry table sits at +0x20.
struct HashMap_140cfc200
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_140cfc200* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_2(HashMap_140cfc200* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl(HashMap_140cfc200* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_2(map);
    }
}
}   // namespace f4m_140cfc200

// @f4 0x140cfc310
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTable   bstscattertable.h:1077
namespace f4m_140cfc320 {
struct HashMap_140cfc320
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_3(HashMap_140cfc320* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_3(HashMap_140cfc320* map);

void BSTScatterTableBase_SetAtImpl_6(HashMap_140cfc320* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_3(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_3(map);
}
}   // namespace f4m_140cfc320
