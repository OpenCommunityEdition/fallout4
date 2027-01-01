#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include <new>
#include <stdint.h>
#include "BSScrapArray.h"
#include <cstdint>

// @f4 0x140179d00
// BSCRC32::CRC<TESFile *>   bscrc32.h:107
namespace f4m_140179d10 {
extern "C" {
void BSCRC32_GenerateCRC(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_140179d10

// @f4 0x140179d20
// BSCRC32::CRC<TESFile *>   bscrc32.h:96
namespace f4m_140179d30 {
void BSCRC32_GenerateCRC(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_2(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC(&value, *source, scale);
    return value;
}
}   // namespace f4m_140179d30

// @f4 0x140179ee0
// Find<ConstructFormData,bool __cdecl(ConstructFormData const &,unsigned int),BSTArrayHeapAllocator,unsigned int>   bstarrayalg.h:197
namespace f4m_140179ef0 {
struct Container_140179ef0 {
    void* data;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t count;
};

extern "C" int32_t Find_f(Container_140179ef0* self, void* key, uint32_t start, bool (*pred)(void*, uint32_t))
{
    uint32_t count = self->count;
    int32_t result = -1;
    uint32_t i = start;
    if (i < count) {
        do {
            if (result != -1) break;
            uint32_t value = *reinterpret_cast<uint32_t*>(key);
            void* element = reinterpret_cast<uint8_t*>(self->data) + (static_cast<uint64_t>(i) << 4);
            if (pred(element, value)) {
                result = static_cast<int32_t>(i);
            }
            ++i;
        } while (i < count);
    }
    return result;
}
}   // namespace f4m_140179ef0

// @f4 0x140179f50
// BSTArray<ConstructFormData,BSTArrayHeapAllocator>::ForEach<enum BSContainer::ForEachResult __cdecl(ConstructFormData const &)>   bstarray.h:712
namespace f4m_140179f60 {
struct Item_140179f60
{
    uint64_t first;
    uint64_t second;
};

struct ItemArray_140179f60
{
    Item_140179f60* data;       // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    Item_140179f60* begin() { return size == 0 ? 0 : data; }
    Item_140179f60* end() { return size == 0 ? 0 : data + size; }

    int BSTArray_ForEach_f(int (*visitor)(Item_140179f60*));
};

int ItemArray_140179f60::BSTArray_ForEach_f(int (*visitor)(Item_140179f60*))
{
    Item_140179f60* it = begin();
    Item_140179f60* last = end();
    int result = 1;
    for (; it != last; ++it)
    {
        result = visitor(it);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140179f60

// @f4 0x14017a4a0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSConstructCellBlocksMap *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScat   bstscattertable.h:342
namespace f4m_14017a4b0 {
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
}   // namespace f4m_14017a4b0

// @f4 0x14017a510
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSConstructCellSubBlocksMap *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:342
namespace f4m_14017a520 {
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
bool BSTScatterTableKernel_GetAt_2(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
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
}   // namespace f4m_14017a520

// @f4 0x14017a580
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSConstructCellsMap *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:342
namespace f4m_14017a590 {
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
bool BSTScatterTableKernel_GetAt_3(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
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
}   // namespace f4m_14017a590

// @f4 0x14017a5f0
// BSTScatterTableKernel<BSTScatterTableTraits<TESFile *,BGSConstructFormsInFileMap *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESFile *>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:342
namespace f4m_14017a600 {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool BSTScatterTableKernel_GetAt_4(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt_4(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}
}   // namespace f4m_14017a600

// @f4 0x14017a660
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSConstructFormsMap *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:342
namespace f4m_14017a670 {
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
bool BSTScatterTableKernel_GetAt_5(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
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
}   // namespace f4m_14017a670

// @f4 0x14017a730
// IsInArray<ConstructFormData,bool __cdecl(ConstructFormData const &,unsigned int),BSTArrayHeapAllocator,unsigned int>   bstarrayalg.h:305
namespace f4m_14017a740 {
struct Item_14017a740 {
    uint64_t first;     
    uint64_t second;    
};

struct ItemArray_14017a740 {
    Item_14017a740* items;   
    uint64_t unk08;          
    uint32_t size;           
};

bool IsInArray_f(ItemArray_14017a740* array, uint32_t* value, bool (*predicate)(Item_14017a740* item, uint32_t value))
{
    uint32_t size = array->size;
    uint32_t index = UINT32_MAX;
    uint32_t i = 0;
    while (i < size && index == UINT32_MAX)
    {
        Item_14017a740* item = &array->items[i];
        if (predicate(item, *value))
            index = i;
        ++i;
    }
    return index != UINT32_MAX;
}
}   // namespace f4m_14017a740

// @f4 0x14017a7b0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSConstructCellBlocksMap *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatte   bstscattertable.h:962
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_14017a7c0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

void BSTScatterTableBase_KillTable_5(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 24) {
            void*& next = *reinterpret_cast<void**>(entry + 16);
            if (next) {
                destroy(entry, entry + 8);
                next = nullptr;
            }
        }
        if (releaseStorage) {
            unsigned char* storage = entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace f4m_14017a7c0
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14017a870
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSConstructCellSubBlocksMap *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:962
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_14017a880 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

void BSTScatterTableBase_KillTable_6(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 24) {
            void*& next = *reinterpret_cast<void**>(entry + 16);
            if (next) {
                destroy(entry, entry + 8);
                next = nullptr;
            }
        }
        if (releaseStorage) {
            unsigned char* storage = entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace f4m_14017a880
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14017a930
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSConstructCellsMap *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTabl   bstscattertable.h:962
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_14017a940 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

void BSTScatterTableBase_KillTable_7(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 24) {
            void*& next = *reinterpret_cast<void**>(entry + 16);
            if (next) {
                destroy(entry, entry + 8);
                next = nullptr;
            }
        }
        if (releaseStorage) {
            unsigned char* storage = entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace f4m_14017a940
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14017a9f0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSConstructFormsMap *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTabl   bstscattertable.h:962
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_14017aa00 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

void BSTScatterTableBase_KillTable_8(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 24) {
            void*& next = *reinterpret_cast<void**>(entry + 16);
            if (next) {
                destroy(entry, entry + 8);
                next = nullptr;
            }
        }
        if (releaseStorage) {
            unsigned char* storage = entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace f4m_14017aa00
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14017aab0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,ConstructFormData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:962
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_14017aac0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

void BSTScatterTableBase_KillTable_9(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 32) {
            void*& next = *reinterpret_cast<void**>(entry + 24);
            if (next) {
                destroy(entry, entry + 8);
                next = nullptr;
            }
        }
        if (releaseStorage) {
            unsigned char* storage = entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace f4m_14017aac0
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14017ab70
// BSTScatterTableBase<BSTScatterTableTraits<TESFile *,BGSConstructFormsInFileMap *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESFile *>,BSTScatterTableHeapAllocator<BSTScatterTabl   bstscattertable.h:962
namespace f4m_14017ab80 {
// BSTScatterTableBase_KillTable_10: clears a hash map. Every occupied entry is passed to a_visitor and unlinked.
// When a_release is set the entry block goes back to the pool. The free and good counts are
// reset to the remaining capacity.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool DAT_1438cc980;
extern PoolState DAT_1438cce00;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void MemoryManager_Deallocate(InstancePool* a_pool, void* a_block, int a_unk);

struct NameKey
{
    void* data;
};

struct NameEntry
{
    void* value;
    NameKey key;
    NameEntry* next;
};

typedef void (*EntryVisitor)(NameEntry* a_entry, NameKey* a_key);

struct NameMap
{
    unsigned int unk00;
    unsigned int capacity;
    unsigned int free;
    unsigned int good;
    void* sentinel;
    void* unk18;
    NameEntry* entries;
};

void BSTScatterTableBase_KillTable_10(NameMap* a_map, EntryVisitor a_visitor, bool a_release)
{
    NameEntry* entry = a_map->entries;
    if (entry) {
        unsigned int remaining = a_map->capacity;
        while (remaining) {
            --remaining;
            if (entry->next) {
                a_visitor(entry, &entry->key);
                entry->next = 0;
            }
            ++entry;
        }
        if (a_release) {
            NameEntry* block = a_map->entries;
            if (DAT_1438cce00.state != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
            a_map->capacity = 0;
            a_map->entries = 0;
        }
    } else {
        a_map->capacity = 0;
    }
    a_map->free = a_map->capacity;
    a_map->good = a_map->capacity;
}
}   // namespace f4m_14017ab80

// @f4 0x14017af60
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSConstructFormsMap *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTabl   bstscattertable.h:962
namespace f4m_14017af70 {
struct Entry {
    void* field_00;
    void* data;
    void* flag;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Entry* entries;
};

extern void BGSConstructFormsMap_dtor(void* object);
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern void MemoryManager_UpdateInitState(void* heap, void* state);
extern void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

// Releases the data of every entry in a container and optionally the entry storage.
void BSTScatterTableBase_KillTable(Container* container, int unused, bool freeStorage)
{
    Entry* entries = container->entries;
    if (entries) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            Entry* entry = entries;
            do {
                --remaining;
                if (entry->flag) {
                    void* data = entry->data;
                    if (data) {
                        BGSConstructFormsMap_dtor(data);
                        if (DAT_1438cce00 != 2)
                            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                        MemoryManager_Deallocate(&DAT_1438cc980, data, false);
                    }
                    entry->flag = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            void* storage = container->entries;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, storage, false);
            container->count = 0;
            container->entries = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace f4m_14017af70

// @f4 0x14017b060
// BSTScatterTableBase<BSTScatterTableTraits<TESFile *,BGSConstructFormsInFileMap *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESFile *>,BSTScatterTableHeapAllocator<BSTScatterTabl   bstscattertable.h:962
namespace f4m_14017b070 {
struct Entry {
    void* field_00;
    void* data;
    void* flag;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Entry* entries;
};

extern void BGSConstructFormsInFileMap_dtor(void* object);
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern void MemoryManager_UpdateInitState(void* heap, void* state);
extern void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

// Releases the data of every entry in a container and optionally the entry storage.
void BSTScatterTableBase_KillTable_11(Container* container, int unused, bool freeStorage)
{
    Entry* entries = container->entries;
    if (entries) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            Entry* entry = entries;
            do {
                --remaining;
                if (entry->flag) {
                    void* data = entry->data;
                    if (data) {
                        BGSConstructFormsInFileMap_dtor(data);
                        if (DAT_1438cce00 != 2)
                            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                        MemoryManager_Deallocate(&DAT_1438cc980, data, false);
                    }
                    entry->flag = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            void* storage = container->entries;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, storage, false);
            container->count = 0;
            container->entries = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace f4m_14017b070

// @f4 0x14017bd90
// BSScrapArray<OffsetData>::BSScrapArray<OffsetData>   bsscraparray.inl:48
namespace f4m_14017bda0 {
struct Object
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint32_t unknown010;
    uint8_t unknown014[4];
    uint8_t unknown018;
};

void BSTArrayBase_ctor(void* field);
void BSTArray_InitialSetup(Object* object, uint32_t count, uint32_t flags);

Object* BSScrapArray_ctor(Object* object, uint32_t count, uint32_t flags)
{
    void* field = &object->unknown018;
    object->unknown000 = 0;
    object->unknown008 = 0;
    object->unknown010 = 0;
    BSTArrayBase_ctor(field);
    BSTArray_InitialSetup(object, count, flags);
    return object;
}
}   // namespace f4m_14017bda0

// @f4 0x14017bde0
// BSTArray<ConstructFormData,BSTArrayHeapAllocator>::BSTArray<ConstructFormData,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_14017bdf0 {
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
}   // namespace f4m_14017bdf0

// @f4 0x14017be00
// BSTArray<OffsetData,BSScrapArrayAllocator>::BSTArray<OffsetData,BSScrapArrayAllocator>   bstarray.inl:72
namespace f4m_14017be10 {
struct ScrapHeap;
struct ArrayEntry;

struct BSTArrayCount
{
    uint32_t count;
};

struct BSScrapArrayAllocator
{
    ScrapHeap* heap;
    ArrayEntry* entries;
    uint32_t capacity;
};

struct ScrapArray : BSScrapArrayAllocator
{
    BSTArrayCount count;
};

void BSTArrayBase_ctor(BSTArrayCount* count);
void BSTArray_InitialSetup(ScrapArray* array, uint32_t minimumCapacity, uint32_t initialCount);

ScrapArray* BSTArray_ctor_2(ScrapArray* array, uint32_t minimumCapacity, uint32_t initialCount)
{
    array->heap = 0;
    array->entries = 0;
    array->capacity = 0;
    BSTArrayBase_ctor(&array->count);
    BSTArray_InitialSetup(array, minimumCapacity, initialCount);
    return array;
}
}   // namespace f4m_14017be10

// @f4 0x14017c630
// BSTArray<ConstructFormData,BSTArrayHeapAllocator>::~BSTArray<ConstructFormData,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_14017c640 {
struct ConstructFormData;  // ConstructFormData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<ConstructFormData, BSTArrayHeapAllocator>
struct ConstructFormDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void ConstructFormDataArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_14017c640

// @f4 0x14017c670
// BSTArray<OffsetData,BSScrapArrayAllocator>::~BSTArray<OffsetData,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_14017c680 {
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

    void BSTArray_dtor_2();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_2()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_14017c680

// @f4 0x14017c830
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSConstructCellBlocksMap *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatte   bstscattertable.h:1024
namespace f4m_14017c840 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_2(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_5(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_2(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_14017c840

// @f4 0x14017c8f0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSConstructCellSubBlocksMap *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:1024
namespace f4m_14017c900 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct ScatterEntry;
void BSTScatterTableKernel_NoOpFunctor_3(ScatterEntry* entry, uint64_t* value);

struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* chain;

    void Clear()
    {
        if (chain)
        {
            BSTScatterTableKernel_NoOpFunctor_3(this, &value);
            chain = 0;
        }
    }
};

struct ScatterCounts
{
    uint32_t capacity;
    uint32_t freeCount;
};

struct ScatterTable
{
    uint32_t allocatorState;
    ScatterCounts counts;
    uint32_t freeHint;
    ScatterEntry* chainEnd;
    void* allocator;
    ScatterEntry* entries;

    void BSTScatterTableBase_dtor_4();
};

inline void ReleaseEntries(ScatterEntry* entries)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, entries, false);
}

void ScatterTable::BSTScatterTableBase_dtor_4()
{
    ScatterEntry* entry = entries;
    if (entry)
    {
        uint32_t remaining = counts.capacity;
        while (remaining)
        {
            --remaining;
            entry->Clear();
            ++entry;
        }
        ReleaseEntries(entries);
        counts.capacity = counts.freeCount = 0;
        entries = 0;
        freeHint = 0;
    }
    else
    {
        counts.capacity = counts.freeCount = 0;
        freeHint = 0;
    }
}
}   // namespace f4m_14017c900

// @f4 0x14017c9b0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSConstructCellsMap *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTabl   bstscattertable.h:1024
namespace f4m_14017c9c0 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

// One 24-byte slot of the table: key, value, then the chain link (null while free).
struct MapEntry
{
    uint64_t key;
    uint64_t value;  // 0x08
    MapEntry* next;  // 0x10
};

// Scatter table on the game heap (BSTHashMap layout).
struct HeapHashMap
{
    uint32_t unk00;
    uint32_t capacity;   // 0x04
    uint32_t freeCount;  // 0x08
    uint32_t freeIndex;  // 0x0c
    void* sentinel;      // 0x10
    uint64_t allocator;  // 0x18
    MapEntry* entries;   // 0x20

    void BSTScatterTableBase_dtor_3();
};

void BSTScatterTableKernel_NoOpFunctor_4(uint64_t* key, uint64_t* value);

// Destroys every used slot, frees the slot storage and leaves the table empty.
void HeapHashMap::BSTScatterTableBase_dtor_3()
{
    if (entries)
    {
        MapEntry* entry = entries;
        uint32_t remaining = capacity;
        while (remaining--)
        {
            if (entry->next)
            {
                BSTScatterTableKernel_NoOpFunctor_4(&entry->key, &entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        GameHeapFree(entries);
        capacity = 0;
        freeCount = 0;
        entries = 0;
        freeIndex = 0;
    }
    else
    {
        capacity = 0;
        freeCount = 0;
        freeIndex = 0;
    }
}
}   // namespace f4m_14017c9c0

// @f4 0x14017ca70
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSConstructFormsMap *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTabl   bstscattertable.h:1024
namespace f4m_14017ca80 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_5(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_2(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_5(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_14017ca80

// @f4 0x14017cb30
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,ConstructFormData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:1024
namespace f4m_14017cb40 {
extern "C" {
void BSTScatterTableKernel_NoOpFunctor(void* entry, void* val);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
extern uint32_t DAT_1438cce00;
extern uint32_t DAT_1438cc980;
}

void BSTScatterTableBase_dtor(uint8_t* self)
{
    uint8_t* entries = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (entries) {
        uint32_t count = *reinterpret_cast<uint32_t*>(self + 4);
        while (count) {
            --count;
            if (*reinterpret_cast<void**>(entries + 0x18)) {
                BSTScatterTableKernel_NoOpFunctor(entries, entries + 8);
                *reinterpret_cast<void**>(entries + 0x18) = nullptr;
            }
            entries += 0x20;
        }
        void* buf = *reinterpret_cast<void**>(self + 0x20);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, buf, 0);
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    } else {
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    }
}
}   // namespace f4m_14017cb40

// @f4 0x14017cbf0
// BSTScatterTableBase<BSTScatterTableTraits<TESFile *,BGSConstructFormsInFileMap *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESFile *>,BSTScatterTableHeapAllocator<BSTScatterTabl   bstscattertable.h:1024
namespace f4m_14017cc00 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_6(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_6(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_6(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_14017cc00

// @f4 0x14017d180
// BSContainer::HashMapDeleter<unsigned int,BGSConstructFormsMap *>::operator()   bsthashmaputils.h:36
namespace f4m_14017d190 {
// BSContainer_HashMapDeleter_op_call_3: deleter callback: tears down the given object and returns its block to the
// small-block pool; always reports success.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool DAT_1438cc980;
extern PoolState DAT_1438cce00;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void MemoryManager_Deallocate(InstancePool* a_pool, void* a_block, int a_unk);

struct PooledEntry
{
    void BGSConstructFormsMap_dtor();
};

unsigned int BSContainer_HashMapDeleter_op_call_3(void* a_context, void* a_key, PooledEntry* a_entry)
{
    if (a_entry) {
        a_entry->BGSConstructFormsMap_dtor();
        if (DAT_1438cce00.state != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, a_entry, 0);
    }
    return 1;
}
}   // namespace f4m_14017d190

// @f4 0x14017d1d0
// BSContainer::HashMapDeleter<TESFile *,BGSConstructFormsInFileMap *>::operator()   bsthashmaputils.h:36
namespace f4m_14017d1e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BGSConstructFormsInFileMap_dtor(void*, void*, void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

int BSContainer_HashMapDeleter_op_call_4(void* apArg1, void* apArg2, void* apArg3)
{
    if (apArg3 != 0)
    {
        BGSConstructFormsInFileMap_dtor(apArg3, apArg2, apArg3);
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg3, 0);
    }
    return 1;
}
}   // namespace f4m_14017d1e0

// @f4 0x14017d2a0
// BSTScatterTableEntry<unsigned int,BGSConstructCellBlocksMap *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_14017d2b0 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<uint, BGSConstructCellBlocksMap*>: one slot of the hash table.
struct UintBGSConstructCellBlocksMapEntry {
    uint32_t key;
    void* value;
    UintBGSConstructCellBlocksMapEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    UintBGSConstructCellBlocksMapEntry* BSTScatterTableEntry_scalar_deleting_destructor(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
UintBGSConstructCellBlocksMapEntry* UintBGSConstructCellBlocksMapEntry::BSTScatterTableEntry_scalar_deleting_destructor(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_14017d2b0

// @f4 0x14017d2f0
// BSTScatterTableEntry<unsigned int,BGSConstructCellSubBlocksMap *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_14017d300 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<uint, BGSConstructCellSubBlocksMap*>: one slot of the hash table.
struct UintBGSConstructCellSubBlocksMapEntry {
    uint32_t key;
    void* value;
    UintBGSConstructCellSubBlocksMapEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    UintBGSConstructCellSubBlocksMapEntry* BSTScatterTableEntry_scalar_deleting_destructor_2(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
UintBGSConstructCellSubBlocksMapEntry* UintBGSConstructCellSubBlocksMapEntry::BSTScatterTableEntry_scalar_deleting_destructor_2(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_14017d300

// @f4 0x14017d340
// BSTScatterTableEntry<unsigned int,BGSConstructCellsMap *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_14017d350 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<uint, BGSConstructCellsMap*>: one slot of the hash table.
struct UintBGSConstructCellsMapEntry {
    uint32_t key;
    void* value;
    UintBGSConstructCellsMapEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    UintBGSConstructCellsMapEntry* BSTScatterTableEntry_scalar_deleting_destructor_3(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
UintBGSConstructCellsMapEntry* UintBGSConstructCellsMapEntry::BSTScatterTableEntry_scalar_deleting_destructor_3(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_14017d350

// @f4 0x14017d390
// BSTScatterTableEntry<unsigned int,BGSConstructFormsMap *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_14017d3a0 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<uint, BGSConstructFormsMap*>: one slot of the hash table.
struct UintBGSConstructFormsMapEntry {
    uint32_t key;
    void* value;
    UintBGSConstructFormsMapEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    UintBGSConstructFormsMapEntry* BSTScatterTableEntry_scalar_deleting_destructor_4(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
UintBGSConstructFormsMapEntry* UintBGSConstructFormsMapEntry::BSTScatterTableEntry_scalar_deleting_destructor_4(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_14017d3a0

// @f4 0x14017d3e0
// BSTScatterTableEntry<unsigned int,ConstructFormData,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_14017d3f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

struct Object
{
    uint8_t pad0[0x18];
    void* field18;
};

void* BSTScatterTableEntry_scalar_deleting_destructor_5(Object* apObject, unsigned char apArg2)
{
    apObject->field18 = 0;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apObject, 0);
    }
    return apObject;
}
}   // namespace f4m_14017d3f0

// @f4 0x14017d430
// BSTScatterTableEntry<TESFile *,BGSConstructFormsInFileMap *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_14017d440 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<TESFile*, BGSConstructFormsInFileMap*>: one slot of the hash table.
struct TESFileBGSConstructFormsInFileMapEntry {
    void* key;
    void* value;
    TESFileBGSConstructFormsInFileMapEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    TESFileBGSConstructFormsInFileMapEntry* BSTScatterTableEntry_scalar_deleting_destructor_6(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
TESFileBGSConstructFormsInFileMapEntry* TESFileBGSConstructFormsInFileMapEntry::BSTScatterTableEntry_scalar_deleting_destructor_6(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_14017d440

// @f4 0x14017d660
// BGSConstructFormsInFileMap::`scalar deleting destructor'
namespace f4m_14017d670 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BGSConstructFormsInFileMap_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSConstructFormsInFileMap_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BGSConstructFormsInFileMap_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14017d670

// @f4 0x14017d6c0
// BGSConstructFormsMap::`scalar deleting destructor'
namespace f4m_14017d6d0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BGSConstructFormsMap_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSConstructFormsMap_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BGSConstructFormsMap_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14017d6d0

// @f4 0x14017d7a0
// BSTArray<ConstructFormData,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_14017d7b0 {
// One element of the array: two words.  src: reasoned name
struct PairEntry
{
    void* first;
    void* second;
};

// BSTArray<PairEntry, BSTArrayHeapAllocator>
struct PairEntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// Appends a copy of the element and hands back its index, or -1 when the array could not grow.
uint32_t BSTArray_Add(PairEntryArray* array, const PairEntry& value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, array->capacity, sizeof(value));
    if (index != uint32_t(-1))
        ::new (static_cast<PairEntry*>(array->data) + index) PairEntry(value);
    return index;
}
}   // namespace f4m_14017d7b0

// @f4 0x14017d810
// BSTArray<OffsetData,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_14017d820 {
// OffsetData
struct OffsetData {
    uint64_t value0;
    uint64_t value1;
};
class ScrapHeap;

// BSTArray<OffsetData, BSScrapArrayAllocator>
struct OffsetDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(const OffsetData& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t OffsetDataArrayScrap::Add(const OffsetData& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(OffsetData));
    if (index != (uint32_t)-1) {
        new (&static_cast<OffsetData*>(data)[index]) OffsetData(item);
    }
    return index;
}
}   // namespace f4m_14017d820

// @f4 0x14017d8f0
// BSTArray<ConstructFormData,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14017d900 {
struct ConstructFormData;  // ConstructFormData

// BSTArray<ConstructFormData, BSTArrayHeapAllocator>
struct ConstructFormDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t ConstructFormDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(ConstructFormData) */);
}
}   // namespace f4m_14017d900

// @f4 0x14017d930
// BSTArray<OffsetData,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14017d940 {
struct OffsetData;  // OffsetData
class ScrapHeap;

// BSTArray<OffsetData, BSScrapArrayAllocator>
struct OffsetDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t OffsetDataArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(OffsetData) */);
}
}   // namespace f4m_14017d940

// @f4 0x14017d970
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BGSConstructCellBlocksMap *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_14017d980 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<uint, BGSConstructCellBlocksMap*>: one slot of the hash table.
struct UintBGSConstructCellBlocksMapEntry {
    uint32_t key;
    void* value;
    UintBGSConstructCellBlocksMapEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint, BGSConstructCellBlocksMap*>>
struct UintBGSConstructCellBlocksMapEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate(uint32_t count);
};

// Allocates the entry block for count entries.
void* UintBGSConstructCellBlocksMapEntryAllocator::BSTScatterTableHeapAllocator_Allocate(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(UintBGSConstructCellBlocksMapEntry), 0, false);
}
}   // namespace f4m_14017d980

// @f4 0x14017d9c0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BGSConstructCellSubBlocksMap *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_14017d9d0 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<uint, BGSConstructCellSubBlocksMap*>: one slot of the hash table.
struct UintBGSConstructCellSubBlocksMapEntry {
    uint32_t key;
    void* value;
    UintBGSConstructCellSubBlocksMapEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint, BGSConstructCellSubBlocksMap*>>
struct UintBGSConstructCellSubBlocksMapEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_2(uint32_t count);
};

// Allocates the entry block for count entries.
void* UintBGSConstructCellSubBlocksMapEntryAllocator::BSTScatterTableHeapAllocator_Allocate_2(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(UintBGSConstructCellSubBlocksMapEntry), 0, false);
}
}   // namespace f4m_14017d9d0

// @f4 0x14017da10
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BGSConstructCellsMap *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_14017da20 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<uint, BGSConstructCellsMap*>: one slot of the hash table.
struct UintBGSConstructCellsMapEntry {
    uint32_t key;
    void* value;
    UintBGSConstructCellsMapEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint, BGSConstructCellsMap*>>
struct UintBGSConstructCellsMapEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_3(uint32_t count);
};

// Allocates the entry block for count entries.
void* UintBGSConstructCellsMapEntryAllocator::BSTScatterTableHeapAllocator_Allocate_3(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(UintBGSConstructCellsMapEntry), 0, false);
}
}   // namespace f4m_14017da20

// @f4 0x14017da60
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BGSConstructFormsMap *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_14017da70 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<uint, BGSConstructFormsMap*>: one slot of the hash table.
struct UintBGSConstructFormsMapEntry {
    uint32_t key;
    void* value;
    UintBGSConstructFormsMapEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint, BGSConstructFormsMap*>>
struct UintBGSConstructFormsMapEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_4(uint32_t count);
};

// Allocates the entry block for count entries.
void* UintBGSConstructFormsMapEntryAllocator::BSTScatterTableHeapAllocator_Allocate_4(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(UintBGSConstructFormsMapEntry), 0, false);
}
}   // namespace f4m_14017da70

// @f4 0x14017dab0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,ConstructFormData,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_14017dac0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_5(void*, uint32_t count)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_Allocate(DAT_1438cc980, static_cast<uint64_t>(count) * 32, 0, false);
}
}   // namespace f4m_14017dac0

// @f4 0x14017db00
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESFile *,BGSConstructFormsInFileMap *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_14017db10 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<TESFile*, BGSConstructFormsInFileMap*>: one slot of the hash table.
struct TESFileBGSConstructFormsInFileMapEntry {
    void* key;
    void* value;
    TESFileBGSConstructFormsInFileMapEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESFile*, BGSConstructFormsInFileMap*>>
struct TESFileBGSConstructFormsInFileMapEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_6(uint32_t count);
};

// Allocates the entry block for count entries.
void* TESFileBGSConstructFormsInFileMapEntryAllocator::BSTScatterTableHeapAllocator_Allocate_6(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(TESFileBGSConstructFormsInFileMapEntry), 0, false);
}
}   // namespace f4m_14017db10

// @f4 0x14017dc50
// BSTArray<ConstructFormData,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_14017dc60 {
struct ConstructFormData;  // ConstructFormData

// BSTArray<ConstructFormData, BSTArrayHeapAllocator>
struct ConstructFormDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void ConstructFormDataArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14017dc60

// @f4 0x14017dc80
// BSTArray<OffsetData,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_14017dc90 {
struct ScrapBuffer14035 {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t pad14;
    uint32_t size;
};

extern void BSScrapArrayAllocator_Deallocate(ScrapBuffer14035* buffer);

// src: reasoned name (empties the buffer, optionally releasing its storage)
void BSTArray_Clear(ScrapBuffer14035* buffer, bool release)
{
    if (buffer->data) {
        if (release)
            BSScrapArrayAllocator_Deallocate(buffer);
        buffer->size = 0;
    }
}
}   // namespace f4m_14017dc90

// @f4 0x14017de00
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BGSConstructCellBlocksMap *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_14017de10 {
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
}   // namespace f4m_14017de10

// @f4 0x14017de40
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BGSConstructCellSubBlocksMap *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_14017de50 {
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
}   // namespace f4m_14017de50

// @f4 0x14017de80
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BGSConstructCellsMap *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_14017de90 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_3(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14017de90

// @f4 0x14017dec0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BGSConstructFormsMap *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_14017ded0 {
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
}   // namespace f4m_14017ded0

// @f4 0x14017df00
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,ConstructFormData,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_14017df10 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_5(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14017df10

// @f4 0x14017df40
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESFile *,BGSConstructFormsInFileMap *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_14017df50 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_6(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14017df50

// @f4 0x14017e130
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSConstructCellBlocksMap *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScat   bstscattertable.h:301
namespace f4m_14017e140 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_6(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_6(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_14017e140

// @f4 0x14017e190
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSConstructCellSubBlocksMap *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:301
namespace f4m_14017e1a0 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_7(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_7(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_14017e1a0

// @f4 0x14017e1f0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSConstructCellsMap *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:301
namespace f4m_14017e200 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_8(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_8(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_14017e200

// @f4 0x14017e250
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSConstructFormsMap *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:301
namespace f4m_14017e260 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_9(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_9(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_14017e260

// @f4 0x14017e300
// BSTScatterTableKernel<BSTScatterTableTraits<TESFile *,BGSConstructFormsInFileMap *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESFile *>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:301
namespace f4m_14017e310 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_10(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_10(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_14017e310

// @f4 0x14017e360
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSConstructCellBlocksMap *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatte   bstscattertable.h:1133
namespace f4m_14017e370 {
void BSCRC32_GenerateCRC_2(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMapEntry_14017e370
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HashMapEntry_14017e370* next;
};

struct HashMap_14017e370
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry_14017e370* sentinel;
    uint64_t unk18;
    HashMapEntry_14017e370* entries;
};

bool BSTScatterTableBase_GetAtImpl(const HashMap_14017e370* a_map, const uint32_t& a_key, void*& a_value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, a_key, 0);

    const HashMapEntry_14017e370* found = 0;
    if (a_map->entries) {
        const HashMapEntry_14017e370* entry = &a_map->entries[hash & (a_map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == a_key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != a_map->sentinel);
        }
    }

    bool result = found != 0;
    if (result) {
        a_value = found->value;
    }
    return result;
}
}   // namespace f4m_14017e370

// @f4 0x14017e3f0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSConstructCellSubBlocksMap *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:1133
namespace f4m_14017e400 {
void BSCRC32_GenerateCRC_2(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMapEntry_14017e400
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HashMapEntry_14017e400* next;
};

struct HashMap_14017e400
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry_14017e400* sentinel;
    uint64_t unk18;
    HashMapEntry_14017e400* entries;
};

bool BSTScatterTableBase_GetAtImpl_2(const HashMap_14017e400* a_map, const uint32_t& a_key, void*& a_value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, a_key, 0);

    const HashMapEntry_14017e400* found = 0;
    if (a_map->entries) {
        const HashMapEntry_14017e400* entry = &a_map->entries[hash & (a_map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == a_key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != a_map->sentinel);
        }
    }

    bool result = found != 0;
    if (result) {
        a_value = found->value;
    }
    return result;
}
}   // namespace f4m_14017e400

// @f4 0x14017e480
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSConstructCellsMap *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTabl   bstscattertable.h:1133
namespace f4m_14017e490 {
void BSCRC32_GenerateCRC_2(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMapEntry_14017e490
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HashMapEntry_14017e490* next;
};

struct HashMap_14017e490
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry_14017e490* sentinel;
    uint64_t unk18;
    HashMapEntry_14017e490* entries;
};

bool BSTScatterTableBase_GetAtImpl_3(const HashMap_14017e490* a_map, const uint32_t& a_key, void*& a_value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, a_key, 0);

    const HashMapEntry_14017e490* found = 0;
    if (a_map->entries) {
        const HashMapEntry_14017e490* entry = &a_map->entries[hash & (a_map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == a_key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != a_map->sentinel);
        }
    }

    bool result = found != 0;
    if (result) {
        a_value = found->value;
    }
    return result;
}
}   // namespace f4m_14017e490

// @f4 0x14017e510
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSConstructFormsMap *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTabl   bstscattertable.h:1133
namespace f4m_14017e520 {
void BSCRC32_GenerateCRC_2(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMapEntry_14017e520
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HashMapEntry_14017e520* next;
};

struct HashMap_14017e520
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry_14017e520* sentinel;
    uint64_t unk18;
    HashMapEntry_14017e520* entries;
};

bool BSTScatterTableBase_GetAtImpl_4(const HashMap_14017e520* a_map, const uint32_t& a_key, void*& a_value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, a_key, 0);

    const HashMapEntry_14017e520* found = 0;
    if (a_map->entries) {
        const HashMapEntry_14017e520* entry = &a_map->entries[hash & (a_map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == a_key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != a_map->sentinel);
        }
    }

    bool result = found != 0;
    if (result) {
        a_value = found->value;
    }
    return result;
}
}   // namespace f4m_14017e520

// @f4 0x14017e5a0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,ConstructFormData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:1133
namespace f4m_14017e5b0 {
// Computes the hash of a 32-bit key into an out parameter.
extern void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t key, uint32_t seed);

// One slot of the hash table: a 4-byte key, a 16-byte value and the next
// slot in the same bucket.
struct HashEntry {
    uint32_t key;        // +0x00
    uint32_t hash;       // +0x04
    void*    first;      // +0x08
    void*    second;     // +0x10
    HashEntry* next;     // +0x18
};

struct HashTable {
    uint32_t size;       // +0x00
    uint32_t capacity;   // +0x04
    uint32_t freeCount;  // +0x08
    uint32_t unk0C;      // +0x0C
    HashEntry* end;      // +0x10
    uint32_t unk18;      // +0x18
    uint32_t unk1C;      // +0x1C
    HashEntry* entries;  // +0x20
};

struct HashValue {
    void* first;
    void* second;
};

bool BSTScatterTableBase_GetAtImpl_5(HashTable* table, const uint32_t& key, HashValue* out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);

    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->end);
        }
    }

    bool ok = found != 0;
    if (ok) {
        out->first = found->first;
        out->second = found->second;
    }
    return ok;
}
}   // namespace f4m_14017e5b0

// @f4 0x14017e640
// BSTScatterTableBase<BSTScatterTableTraits<TESFile *,BGSConstructFormsInFileMap *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESFile *>,BSTScatterTableHeapAllocator<BSTScatterTabl   bstscattertable.h:1133
namespace f4m_14017e650 {
void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry_14017e650
{
    uint64_t key;
    uint64_t value;
    HashEntry_14017e650* next;
};

struct HashMap_14017e650
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry_14017e650* sentinel;
    uint64_t unk18;
    HashEntry_14017e650* entries;
};

bool BSTScatterTableBase_GetAtImpl_6(HashMap_14017e650* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    HashEntry_14017e650* found = nullptr;
    if (map->entries) {
        HashEntry_14017e650* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *value = found->value;
    }
    return result;
}
}   // namespace f4m_14017e650

// @f4 0x14017e710
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSConstructCellBlocksMap *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScat   bstscattertable.h:236
namespace f4m_14017e720 {
// BSTScatterTableEntry<uint, BGSConstructCellBlocksMap*>: one slot of the hash table.
struct UintBGSConstructCellBlocksMapEntry {
    uint32_t key;
    void* value;
    UintBGSConstructCellBlocksMapEntry* next;
};

// BSTScatterTableKernel for keys uint and values BGSConstructCellBlocksMap*: the counts of a hash table.
struct UintBGSConstructCellBlocksMapEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBGSConstructCellBlocksMapEntry* BSTScatterTableKernel_GetNewEntry(UintBGSConstructCellBlocksMapEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBGSConstructCellBlocksMapEntry* UintBGSConstructCellBlocksMapEntryKernel::BSTScatterTableKernel_GetNewEntry(UintBGSConstructCellBlocksMapEntry* entries)
{
    UintBGSConstructCellBlocksMapEntry* entry = nullptr;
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
}   // namespace f4m_14017e720

// @f4 0x14017e770
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSConstructCellSubBlocksMap *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:236
namespace f4m_14017e780 {
// BSTScatterTableEntry<uint, BGSConstructCellSubBlocksMap*>: one slot of the hash table.
struct UintBGSConstructCellSubBlocksMapEntry {
    uint32_t key;
    void* value;
    UintBGSConstructCellSubBlocksMapEntry* next;
};

// BSTScatterTableKernel for keys uint and values BGSConstructCellSubBlocksMap*: the counts of a hash table.
struct UintBGSConstructCellSubBlocksMapEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBGSConstructCellSubBlocksMapEntry* BSTScatterTableKernel_GetNewEntry_2(UintBGSConstructCellSubBlocksMapEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBGSConstructCellSubBlocksMapEntry* UintBGSConstructCellSubBlocksMapEntryKernel::BSTScatterTableKernel_GetNewEntry_2(UintBGSConstructCellSubBlocksMapEntry* entries)
{
    UintBGSConstructCellSubBlocksMapEntry* entry = nullptr;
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
}   // namespace f4m_14017e780

// @f4 0x14017e7d0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSConstructCellsMap *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:236
namespace f4m_14017e7e0 {
// BSTScatterTableEntry<uint, BGSConstructCellsMap*>: one slot of the hash table.
struct UintBGSConstructCellsMapEntry {
    uint32_t key;
    void* value;
    UintBGSConstructCellsMapEntry* next;
};

// BSTScatterTableKernel for keys uint and values BGSConstructCellsMap*: the counts of a hash table.
struct UintBGSConstructCellsMapEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBGSConstructCellsMapEntry* BSTScatterTableKernel_GetNewEntry_3(UintBGSConstructCellsMapEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBGSConstructCellsMapEntry* UintBGSConstructCellsMapEntryKernel::BSTScatterTableKernel_GetNewEntry_3(UintBGSConstructCellsMapEntry* entries)
{
    UintBGSConstructCellsMapEntry* entry = nullptr;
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
}   // namespace f4m_14017e7e0

// @f4 0x14017e830
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSConstructFormsMap *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:236
namespace f4m_14017e840 {
// BSTScatterTableEntry<uint, BGSConstructFormsMap*>: one slot of the hash table.
struct UintBGSConstructFormsMapEntry {
    uint32_t key;
    void* value;
    UintBGSConstructFormsMapEntry* next;
};

// BSTScatterTableKernel for keys uint and values BGSConstructFormsMap*: the counts of a hash table.
struct UintBGSConstructFormsMapEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBGSConstructFormsMapEntry* BSTScatterTableKernel_GetNewEntry_4(UintBGSConstructFormsMapEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBGSConstructFormsMapEntry* UintBGSConstructFormsMapEntryKernel::BSTScatterTableKernel_GetNewEntry_4(UintBGSConstructFormsMapEntry* entries)
{
    UintBGSConstructFormsMapEntry* entry = nullptr;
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
}   // namespace f4m_14017e840

// @f4 0x14017e890
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,ConstructFormData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEn   bstscattertable.h:236
namespace f4m_14017e8a0 {
struct HashEntry
{
    char field_0[0x18];
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
};

// Finds an unused entry by scanning the table backwards from its free cursor; returns it, or null when none are free.
HashEntry* BSTScatterTableKernel_GetNewEntry_5(HashTable* table, HashEntry* entries)
{
    HashEntry* found = 0;
    uint32_t count = table->freeCount;
    if (count != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeCursor = (table->freeCursor - 1) & mask;
            HashEntry* entry = &entries[table->freeCursor];
            if (!entry->next)
                found = entry;
        } while (!found);
        table->freeCount = count - 1;
    }
    return found;
}
}   // namespace f4m_14017e8a0

// @f4 0x14017e8e0
// BSTScatterTableKernel<BSTScatterTableTraits<TESFile *,BGSConstructFormsInFileMap *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESFile *>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:236
namespace f4m_14017e8f0 {
// BSTScatterTableEntry<TESFile*, BGSConstructFormsInFileMap*>: one slot of the hash table.
struct TESFileBGSConstructFormsInFileMapEntry {
    void* key;
    void* value;
    TESFileBGSConstructFormsInFileMapEntry* next;
};

// BSTScatterTableKernel for keys TESFile* and values BGSConstructFormsInFileMap*: the counts of a hash table.
struct TESFileBGSConstructFormsInFileMapEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    TESFileBGSConstructFormsInFileMapEntry* BSTScatterTableKernel_GetNewEntry_6(TESFileBGSConstructFormsInFileMapEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
TESFileBGSConstructFormsInFileMapEntry* TESFileBGSConstructFormsInFileMapEntryKernel::BSTScatterTableKernel_GetNewEntry_6(TESFileBGSConstructFormsInFileMapEntry* entries)
{
    TESFileBGSConstructFormsInFileMapEntry* entry = nullptr;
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
}   // namespace f4m_14017e8f0

// @f4 0x14017e9f0
// BSTScatterTableDefaultHashPolicy<TESFile *>::Hash   bstscattertable.h:1634
namespace f4m_14017ea00 {
void BSCRC32_GenerateCRC(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t BSTScatterTableDefaultHashPolicy_Hash(void* unused, const uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_14017ea00

// @f4 0x14017ebf0
// BSTArray<OffsetData,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_14017ec00 {
struct DispatchView14017ec00 { const void* dispatch; void* receiver; };
extern const char DAT_142c49db8[];
void BSTArrayBase_InitialReserve(void* storage, const DispatchView14017ec00* view, uint32_t index, uint32_t width);

void BSTArray_InitialReserve(void* self, uint32_t index)
{
    DispatchView14017ec00 view = { DAT_142c49db8, self };
    BSTArrayBase_InitialReserve(static_cast<unsigned char*>(self) + 0x18, &view, index, 0x10);
}
}   // namespace f4m_14017ec00

// @f4 0x14017eda0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSConstructCellBlocksMap *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScat   bstscattertable.h:148
namespace f4m_14017edb0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_2()
{
}
}   // namespace f4m_14017edb0

// @f4 0x14017edb0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSConstructCellSubBlocksMap *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:148
namespace f4m_14017edc0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_3()
{
}
}   // namespace f4m_14017edc0

// @f4 0x14017edc0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSConstructCellsMap *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:148
namespace f4m_14017edd0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_4()
{
}
}   // namespace f4m_14017edd0

// @f4 0x14017edd0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSConstructFormsMap *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:148
namespace f4m_14017ede0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_5()
{
}
}   // namespace f4m_14017ede0

// @f4 0x14017ede0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,ConstructFormData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEn   bstscattertable.h:148
namespace f4m_14017edf0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_14017edf0

// @f4 0x14017edf0
// BSTScatterTableKernel<BSTScatterTableTraits<TESFile *,BGSConstructFormsInFileMap *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESFile *>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:148
namespace f4m_14017ee00 {
void BSTScatterTableKernel_NoOpFunctor_6()
{
}
}   // namespace f4m_14017ee00

// @f4 0x14017ee00
// TESDataHandler::QCompiledFiles   tesdatahandler.h:699
namespace f4m_14017ee10 {
struct Obj { char m_pad[1]; };
Obj* TESDataHandler_QCompiledFiles(Obj* self) { return (Obj*)((char*)self + 0xfc0); }
}   // namespace f4m_14017ee10

// @f4 0x14017ee20
// BSTScatterTableDefaultKVStorage<unsigned int,BGSConstructCellBlocksMap *>::QKey   bstscattertable.h:1615
namespace f4m_14017ee30 {
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_QKey(void* self) { return self; }
}   // namespace f4m_14017ee30

// @f4 0x14017ee30
// BSTScatterTableDefaultKVStorage<unsigned int,BGSConstructCellSubBlocksMap *>::QKey   bstscattertable.h:1615
namespace f4m_14017ee40 {
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_QKey_2(void* self) { return self; }
}   // namespace f4m_14017ee40

// @f4 0x14017ee40
// BSTScatterTableDefaultKVStorage<unsigned int,BGSConstructCellsMap *>::QKey   bstscattertable.h:1615
namespace f4m_14017ee50 {
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_QKey_3(void* self) { return self; }
}   // namespace f4m_14017ee50

// @f4 0x14017ee50
// BSTScatterTableDefaultKVStorage<unsigned int,BGSConstructFormsMap *>::QKey   bstscattertable.h:1615
namespace f4m_14017ee60 {
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_QKey_4(void* self) { return self; }
}   // namespace f4m_14017ee60

// @f4 0x14017ee60
// BSTScatterTableDefaultKVStorage<unsigned int,ConstructFormData>::QKey   bstscattertable.h:1615
namespace f4m_14017ee70 {
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_QKey_5(void* self) { return self; }
}   // namespace f4m_14017ee70

// @f4 0x14017ee70
// BSTScatterTableDefaultKVStorage<TESFile *,BGSConstructFormsInFileMap *>::QKey   bstscattertable.h:1615
namespace f4m_14017ee80 {
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_QKey_6(void* self) { return self; }
}   // namespace f4m_14017ee80

// @f4 0x14017ee80
// BSTScatterTableEntry<unsigned int,BGSConstructCellBlocksMap *,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_14017ee90 {
// Returns the object itself.
void* BSTScatterTableEntry_QKey(void* self) { return self; }
}   // namespace f4m_14017ee90

// @f4 0x14017ee90
// BSTScatterTableEntry<unsigned int,BGSConstructCellSubBlocksMap *,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_14017eea0 {
// Returns the object itself.
void* BSTScatterTableEntry_QKey_2(void* self) { return self; }
}   // namespace f4m_14017eea0

// @f4 0x14017eea0
// BSTScatterTableEntry<unsigned int,BGSConstructCellsMap *,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_14017eeb0 {
// Returns the object itself.
void* BSTScatterTableEntry_QKey_3(void* self) { return self; }
}   // namespace f4m_14017eeb0

// @f4 0x14017eeb0
// BSTScatterTableEntry<unsigned int,BGSConstructFormsMap *,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_14017eec0 {
// Returns the object itself.
void* BSTScatterTableEntry_QKey_4(void* self) { return self; }
}   // namespace f4m_14017eec0

// @f4 0x14017eec0
// BSTScatterTableEntry<unsigned int,ConstructFormData,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_14017eed0 {
// Returns the object itself.
void* BSTScatterTableEntry_QKey_5(void* self) { return self; }
}   // namespace f4m_14017eed0

// @f4 0x14017eed0
// BSTScatterTableEntry<TESFile *,BGSConstructFormsInFileMap *,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_14017eee0 {
// Returns the object itself.
void* BSTScatterTableEntry_QKey_6(void* self) { return self; }
}   // namespace f4m_14017eee0

// @f4 0x14017eee0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSConstructCellBlocksMap *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScat   bstscattertable.h:163
namespace f4m_14017eef0 {
// src: reasoned name

extern unsigned char DAT_1436d8598[];

void* BSTScatterTableKernel_QTerminatorAddr()
{
    return DAT_1436d8598;
}
}   // namespace f4m_14017eef0

// @f4 0x14017eef0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSConstructCellSubBlocksMap *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:163
namespace f4m_14017ef00 {
// src: reasoned name

extern unsigned char DAT_1436d8594[];

void* BSTScatterTableKernel_QTerminatorAddr_2()
{
    return DAT_1436d8594;
}
}   // namespace f4m_14017ef00

// @f4 0x14017ef00
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSConstructCellsMap *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:163
namespace f4m_14017ef10 {
// src: reasoned name

extern unsigned char DAT_1436d8590[];

void* BSTScatterTableKernel_QTerminatorAddr_3()
{
    return DAT_1436d8590;
}
}   // namespace f4m_14017ef10

// @f4 0x14017ef10
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSConstructFormsMap *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:163
namespace f4m_14017ef20 {
// src: reasoned name

extern unsigned char DAT_1436d858c[];

void* BSTScatterTableKernel_QTerminatorAddr_4()
{
    return DAT_1436d858c;
}
}   // namespace f4m_14017ef20

// @f4 0x14017ef20
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,ConstructFormData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEn   bstscattertable.h:163
namespace f4m_14017ef30 {
// src: reasoned name

extern unsigned char DAT_1436d8588[];

void* BSTScatterTableKernel_QTerminatorAddr_5()
{
    return DAT_1436d8588;
}
}   // namespace f4m_14017ef30

// @f4 0x14017ef30
// BSTScatterTableKernel<BSTScatterTableTraits<TESFile *,BGSConstructFormsInFileMap *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESFile *>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:163
namespace f4m_14017ef40 {
// src: reasoned name

extern unsigned char DAT_1436d859c[];

void* BSTScatterTableKernel_QTerminatorAddr_6()
{
    return DAT_1436d859c;
}
}   // namespace f4m_14017ef40

// @f4 0x14017ef40
// BSTScatterTableDefaultKVStorage<unsigned int,BGSConstructCellBlocksMap *>::QValue   bstscattertable.h:1616
namespace f4m_14017ef50 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14017ef50

// @f4 0x14017ef50
// BSTScatterTableDefaultKVStorage<unsigned int,BGSConstructCellSubBlocksMap *>::QValue   bstscattertable.h:1616
namespace f4m_14017ef60 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14017ef60

// @f4 0x14017ef60
// BSTScatterTableDefaultKVStorage<unsigned int,BGSConstructCellsMap *>::QValue   bstscattertable.h:1616
namespace f4m_14017ef70 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_3(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14017ef70

// @f4 0x14017ef70
// BSTScatterTableDefaultKVStorage<unsigned int,BGSConstructFormsMap *>::QValue   bstscattertable.h:1616
namespace f4m_14017ef80 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_4(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14017ef80

// @f4 0x14017ef80
// BSTScatterTableDefaultKVStorage<unsigned int,ConstructFormData>::QValue   bstscattertable.h:1616
namespace f4m_14017ef90 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_5(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14017ef90

// @f4 0x14017ef90
// BSTScatterTableDefaultKVStorage<TESFile *,BGSConstructFormsInFileMap *>::QValue   bstscattertable.h:1616
namespace f4m_14017efa0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_6(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14017efa0

// @f4 0x14017efa0
// BSTScatterTableEntry<unsigned int,BGSConstructCellBlocksMap *,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_14017efb0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14017efb0

// @f4 0x14017efb0
// BSTScatterTableEntry<unsigned int,BGSConstructCellSubBlocksMap *,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_14017efc0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14017efc0

// @f4 0x14017efc0
// BSTScatterTableEntry<unsigned int,BGSConstructCellsMap *,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_14017efd0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_3(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14017efd0

// @f4 0x14017efd0
// BSTScatterTableEntry<unsigned int,BGSConstructFormsMap *,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_14017efe0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_4(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14017efe0

// @f4 0x14017efe0
// BSTScatterTableEntry<unsigned int,ConstructFormData,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_14017eff0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_5(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14017eff0

// @f4 0x14017eff0
// BSTScatterTableEntry<TESFile *,BGSConstructFormsInFileMap *,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_14017f000 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_6(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14017f000

// @f4 0x14017f000
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSConstructCellBlocksMap *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatte   bstscattertable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_14017f010 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_7(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void BSTScatterTableBase_Rehash(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(DAT_1438cc980, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_7(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_14017f010
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14017f110
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSConstructCellSubBlocksMap *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_14017f120 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_8(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void BSTScatterTableBase_Rehash_2(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(DAT_1438cc980, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_8(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_14017f120
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14017f220
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSConstructCellsMap *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTabl   bstscattertable.h:916
namespace f4m_14017f230 {
struct MemoryManager;
extern "C" void  MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
extern "C" void  MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
extern "C" void  BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

extern "C" MemoryManager DAT_1438cc980;
extern "C" uint32_t      DAT_1438cce00;

struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint32_t, 8-byte value> (24-byte entry)  // src: modding community
struct ScatterTableEntry {
    uint32_t           key;
    uint64_t           value;
    ScatterTableEntry* next;
};

struct BSTScatterTable;
extern "C" void BSTScatterTableKernel_SetAt_9(
    BSTScatterTable*   table,
    ScatterTableEntry* entries,
    uint32_t           hash,
    ScatterTableEntry* sourceEntry);

struct BSTScatterTable {
    uint32_t                 tableFlags;
    uint32_t                 capacity;
    uint32_t                 freeCount;
    uint32_t                 lastFree;
    const ScatterTableEntry* sentinel;
    uint64_t                 allocatorTag;
    ScatterTableEntry*       entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_3();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_3() {
    uint32_t           oldCapacity = capacity;
    ScatterTableEntry* oldEntries  = entries;
    uint32_t           newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterTableEntry* newEntries = static_cast<ScatterTableEntry*>(MemoryManager_Allocate(
        MemoryManager::GetSingleton(),
        static_cast<size_t>(newCapacity) * sizeof(ScatterTableEntry),
        0,
        false));
    capacity  = newCapacity;
    freeCount = newCapacity;
    entries   = newEntries;
    lastFree  = newCapacity;

    if (newEntries) {
        ScatterTableEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterTableEntry* entry     = oldEntries;
        uint32_t           remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_9(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_14017f230

// @f4 0x14017f330
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSConstructFormsMap *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTabl   bstscattertable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_14017f340 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_10(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void BSTScatterTableBase_Rehash_4(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(DAT_1438cc980, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_10(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_14017f340
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14017f440
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,ConstructFormData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_14017f450 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_11(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void BSTScatterTableBase_Rehash_5(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 24> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(DAT_1438cc980, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_11(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_14017f450
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14017f550
// BSTScatterTableBase<BSTScatterTableTraits<TESFile *,BGSConstructFormsInFileMap *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESFile *>,BSTScatterTableHeapAllocator<BSTScatterTabl   bstscattertable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_14017f560 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_12(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void BSTScatterTableBase_Rehash_6(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(DAT_1438cc980, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_12(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_14017f560
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14017f660
// BSTArray<ConstructFormData,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_14017f670 {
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
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 16);
}
}   // namespace f4m_14017f670

// @f4 0x14017f7a0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSConstructCellBlocksMap *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScat   bstscattertable.h:370
namespace f4m_14017f7b0 {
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
bool BSTScatterTableKernel_SetAt_7(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
}   // namespace f4m_14017f7b0

// @f4 0x14017f8f0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSConstructCellSubBlocksMap *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:370
namespace f4m_14017f900 {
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

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_2(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_8(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
}   // namespace f4m_14017f900

// @f4 0x14017fa40
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSConstructCellsMap *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:370
namespace f4m_14017fa50 {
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

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_3(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_9(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
}   // namespace f4m_14017fa50

// @f4 0x14017fb90
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSConstructFormsMap *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:370
namespace f4m_14017fba0 {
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

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_4(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_10(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_4(table, entries);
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
}   // namespace f4m_14017fba0

// @f4 0x14017fe70
// BSTScatterTableKernel<BSTScatterTableTraits<TESFile *,BGSConstructFormsInFileMap *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESFile *>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:370
namespace f4m_14017fe80 {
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

extern HashEntry* BSTScatterTableKernel_GetNewEntry_6(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_12(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_6(table, entries);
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
}   // namespace f4m_14017fe80

// @f4 0x14017ffc0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSConstructCellBlocksMap *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatte   bstscattertable.h:1077
namespace f4m_14017ffd0 {
// A hash map whose entry table sits at +0x20.
struct HashMap_14017ffd0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_14017ffd0* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash(HashMap_14017ffd0* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_7(HashMap_14017ffd0* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash(map);
    }
}
}   // namespace f4m_14017ffd0

// @f4 0x140180050
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSConstructCellSubBlocksMap *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:1077
namespace f4m_140180060 {
struct TableEntry;
struct Value;

struct ScatterTable
{
    void* allocator;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    TableEntry* sentinel;
    TableEntry* entries;
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
void BSTScatterTableBase_Rehash_2(ScatterTable* table);
bool BSTScatterTableKernel_SetAt_2(ScatterTable* table, TableEntry* entries, uint32_t hash,
                   const uint32_t* key, const Value* value, bool* inserted);

void BSTScatterTableBase_SetAtImpl_8(ScatterTable* table, const uint32_t& key, const Value& value)
{
    uint32_t computedHash;
    BSCRC32_GenerateCRC_2(&computedHash, key, 0);
    const uint32_t hash = computedHash;
    bool inserted;
    while (!BSTScatterTableKernel_SetAt_2(table, table->entries, hash, &key, &value, &inserted))
    {
        BSTScatterTableBase_Rehash_2(table);
    }
}
}   // namespace f4m_140180060

// @f4 0x1401800e0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSConstructCellsMap *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTabl   bstscattertable.h:1077
namespace f4m_1401800f0 {
// A hash map whose entry table sits at +0x20.
struct HashMap_1401800f0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_3(HashMap_1401800f0* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_3(HashMap_1401800f0* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_9(HashMap_1401800f0* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_3(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_3(map);
    }
}
}   // namespace f4m_1401800f0

// @f4 0x140180170
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSConstructFormsMap *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTabl   bstscattertable.h:1077
namespace f4m_140180180 {
void BSCRC32_GenerateCRC_2( uint32_t* outHash, uint32_t key, uint32_t seed );
bool BSTScatterTableKernel_SetAt_4( void* table, void* entries, uint32_t hash, const uint32_t* key, const void* value, bool* outInserted );
void BSTScatterTableBase_Rehash_4( void* table );

struct ScatterTable  // src: reasoned
{
	uint64_t header[4];
	void* entries;

	__forceinline void InsertWithHash( uint32_t hash, const uint32_t* key, const void* value )
	{
		bool inserted;
		while ( !BSTScatterTableKernel_SetAt_4( this, entries, hash, key, value, &inserted ) )
		{
			BSTScatterTableBase_Rehash_4( this );
		}
	}

	void BSTScatterTableBase_SetAtImpl_10( const uint32_t* key, const void* value );  // src: reasoned
};

void ScatterTable::BSTScatterTableBase_SetAtImpl_10( const uint32_t* key, const void* value )
{
	uint32_t hash;
	BSCRC32_GenerateCRC_2( &hash, *key, 0 );
	InsertWithHash( hash, key, value );
}
}   // namespace f4m_140180180

// @f4 0x140180200
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,ConstructFormData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:1077
namespace f4m_140180210 {
// A hash map whose entry table sits at +0x20.
struct HashMap_140180210
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_6(HashMap_140180210* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_5(HashMap_140180210* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_11(HashMap_140180210* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_6(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_5(map);
    }
}
}   // namespace f4m_140180210

// @f4 0x140180290
// BSTScatterTableBase<BSTScatterTableTraits<TESFile *,BGSConstructFormsInFileMap *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESFile *>,BSTScatterTableHeapAllocator<BSTScatterTabl   bstscattertable.h:1077
namespace f4m_1401802a0 {
struct HashMap_1401802a0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_5(HashMap_1401802a0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_6(HashMap_1401802a0* map);

void BSTScatterTableBase_SetAtImpl_12(HashMap_1401802a0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_5(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_6(map);
}
}   // namespace f4m_1401802a0

// @f4 0x1429ad6f0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429ad700 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_1429ad700

// @f4 0x1429ad710
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429ad720 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429ad720
