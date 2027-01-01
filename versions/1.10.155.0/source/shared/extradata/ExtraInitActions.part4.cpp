#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <wchar.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include <memory>
#include "BSExtraData.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <stdlib.h>
#include "BSSpinLock.h"
#include <stdarg.h>
#include <stdio.h>

// @f4 0x140045720
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IBSTCreator<InitActionI> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsigned i   bstscattertable.h:342
namespace f4m_140045720 {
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
}   // namespace f4m_140045720

// @f4 0x140045790
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,IBSTCreator<InitActionI> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsigned int   bstscattertable.h:962
namespace f4m_140045790 {
struct MapEntry_140045790 {
    void* key;       
    void* value;     
    MapEntry_140045790* next;  
};

struct HashMapWithCallbacks_140045790 {
    uint8_t unk0000[0x198];  
    MapEntry_140045790* buckets;       
};

struct ExtendedMap_140045790 {
    uint32_t unk00;     
    uint32_t count;     
    uint32_t unk08;     
    uint32_t unk0c;     
    uint32_t unk10;     
    uint32_t unk14;     
    uint8_t unk18[0x180];  
    MapEntry_140045790* buckets;     
};

typedef void (*EntryCallback_140045790)(MapEntry_140045790* entry, void** value);

void BSTScatterTableBase_KillTable(ExtendedMap_140045790* map, EntryCallback_140045790 callback, bool freeBuckets)
{
    MapEntry_140045790* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    callback(entry, &entry->value);
                    entry->next = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeBuckets) {
            map->count = 0;
            map->buckets = 0;
        }
    } else {
        map->count = 0;
    }
    map->unk08 = map->count;
    map->unk0c = map->count;
}
}   // namespace f4m_140045790

// @f4 0x140045a90
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,IBSTCreator<InitActionI> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsigned int   bstscattertable.h:1024
namespace f4m_140045a90 {
struct Entry_140045a90
{
    uint64_t key;                     // 0x00
    char value[0x8];                  // 0x08
    Entry_140045a90* next;            // 0x10: null when the slot is empty
};

struct Table_140045a90
{
    uint32_t pad000;
    uint32_t capacity;                // 0x04
    uint32_t free;                    // 0x08
    uint32_t grow;                    // 0x0C
    char pad010[0x198 - 0x10];
    Entry_140045a90* entries;         // 0x198
};

void BSTScatterTableKernel_NoOpFunctor(Entry_140045a90* entry, void* value);

// Destroys every used entry and resets the table to empty.
void BSTScatterTableBase_dtor(Table_140045a90* table)
{
    Entry_140045a90* entry = table->entries;
    if (entry)
    {
        uint32_t count = table->capacity;
        while (count--)
        {
            if (entry->next)
            {
                BSTScatterTableKernel_NoOpFunctor(entry, entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        table->capacity = 0;
        table->free = 0;
        table->entries = 0;
    }
    else
    {
        table->capacity = 0;
        table->free = 0;
    }
    table->grow = 0;
}
}   // namespace f4m_140045a90

// @f4 0x140045be0
// std::unique_ptr<InitActionI,std::default_delete<InitActionI> >::operator=   memory:1310
namespace f4m_140045be0 {
struct I { virtual void vf0(uint32_t); };
struct S { I* obj; };

S* std_unique_ptr_op_assign_2(S* self)
{
    if (self->obj) {
        self->obj->vf0(1);
        self->obj = nullptr;
    }
    return self;
}
}   // namespace f4m_140045be0

// @f4 0x140045c60
// BSTScatterTableEntry<unsigned int,IBSTCreator<InitActionI> const *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140045c60 {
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

// BSTScatterTableEntry<uint, IBSTCreator<InitActionI>*>: one slot of the hash table.
struct UintIBSTCreatorInitActionIEntry {
    uint32_t key;
    void* value;
    UintIBSTCreatorInitActionIEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    UintIBSTCreatorInitActionIEntry* BSTScatterTableEntry_scalar_deleting_destructor(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
UintIBSTCreatorInitActionIEntry* UintIBSTCreatorInitActionIEntry::BSTScatterTableEntry_scalar_deleting_destructor(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_140045c60

// @f4 0x140045de0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IBSTCreator<InitActionI> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsigned i   bstscattertable.h:301
namespace f4m_140045de0 {
// One entry of the hash map: key, value, chain link.
struct Entry140045de0 {
    uint32_t key;            // 00
    void* value;             // 08
    Entry140045de0* next;    // 10 (null when the slot is empty)
};

// A BSTScatterTable keyed by uint32_t.
struct ScatterTable140045de0 {
    char pad00[4];
    uint32_t capacity;          // 04
    char pad08[8];
    Entry140045de0* sentinel;   // 10 (end of chain)

    Entry140045de0* BSTScatterTableKernel_GetAt_2(Entry140045de0* entries, uint32_t hash, const uint32_t& key);
};

// BSTScatterTable::find: the entry for `key` in the chain of its bucket, or null.
Entry140045de0* ScatterTable140045de0::BSTScatterTableKernel_GetAt_2(Entry140045de0* entries, uint32_t hash, const uint32_t& key)
{
    Entry140045de0* result = NULL;
    if (entries != NULL)
    {
        Entry140045de0* entry = &entries[hash & (capacity - 1)];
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
}   // namespace f4m_140045de0

// @f4 0x140045e40
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,IBSTCreator<InitActionI> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsigned int   bstscattertable.h:1133
namespace f4m_140045e40 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);

struct Entry_140045e40 { uint32_t key; void* value; Entry_140045e40* next; };

struct Table_140045e40 {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry_140045e40* sentinel;
    uint8_t pad18[0x180];
    Entry_140045e40* entries;

    __forceinline Entry_140045e40* find(const uint32_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        Entry_140045e40* result = 0;
        if (entries) {
            Entry_140045e40* e = &entries[hash & (capacity - 1)];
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

// src: reasoned name (hash-table get: copies the mapped value out when the key is present)
bool ScatterTableGet_140045e40(Table_140045e40* table, const uint32_t& key, void*& value)
{
    Entry_140045e40* entry = table->find(key);
    bool found = entry != 0;
    if (found)
        value = entry->value;
    return found;
}
}   // namespace f4m_140045e40

// @f4 0x140045f40
// BSTFactoryManager<unsigned int,IBSTCreator<InitActionI>,16,BSTSingletonImplicit>::GetFactory   bstfactory.h:124
namespace f4m_140045f40 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);

struct Entry_140045f40 { uint32_t key; void* value; Entry_140045f40* next; };

struct Table_140045f40 {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry_140045f40* sentinel;
    uint8_t pad18[0x180];
    Entry_140045f40* entries;

    __forceinline Entry_140045f40* find(const uint32_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        Entry_140045f40* result = 0;
        if (entries) {
            Entry_140045f40* e = &entries[hash & (capacity - 1)];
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

struct Owner_140045f40 {
    uint8_t pad0[0x8];
    Table_140045f40 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_140045f40(Owner_140045f40* table, const uint32_t& key)
{
    void* value = 0;
    Entry_140045f40* e = table->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_140045f40

// @f4 0x140046000
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IBSTCreator<InitActionI> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsigned i   bstscattertable.h:148
namespace f4m_140046000 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_140046000

// @f4 0x140046020
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<InitActionI>,16,BSTSingletonImplicit> >::QInstance   bstsingleton.h:412
namespace f4m_140046020 {
// src: PC_PDB_2019 0x140046020
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<InitActionI>,64,BSTSingletonImplicit> >::QInstance


extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class InitActionI;
// src: PC_PDB_2019 (IBSTCreator<T>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const = 0;
};

// src: PC_PDB_2019 (BSTScatterTableEntry<Key, const Creator*>)
template <class Key, class Creator>
struct FactoryMapEntry
{
    Key key;                            // 00
    const Creator* value;               // 08
    FactoryMapEntry* next;              // 10
};

// The scatter tables' shared end-of-chain sentinel ("deadbeef").
extern char DAT_1436cdea4;

// src: PC_PDB_2019 (BSTFactoryManager: a BSTStaticHashMap<Key, const Creator*, N>, reduced)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    typedef FactoryMapEntry<Key, Creator> Entry;

    BSTFactoryManager() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((Entry*)&DAT_1436cdea4), pEntries(0) {}
    ~BSTFactoryManager();

    uint64_t uiHashPad;                 // 00
    uint32_t uiPad08;                   // 08
    uint32_t uiCapacity;                // 0c
    uint32_t uiFree;                    // 10
    uint32_t uiGood;                    // 14
    Entry* pSentinel;                   // 18
    Entry staticEntries[N];             // 20
    Entry* pEntries;                    // 620 (N = 64)
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef BSTFactoryManager<unsigned int, IBSTCreator<InitActionI>, 16, BSTSingletonImplicit> InitActionFactory;

extern unsigned int DAT_1458ceea8;
extern uint32_t DAT_1458cf058;
extern InitActionFactory DAT_1458ceeb0;
void QInstance_10_destroy_instance();

template <>
InitActionFactory& BSTSingletonImplicit<InitActionFactory>::QInstance()
{
    struct SpinCounter { unsigned int uiCount; };
    unsigned int uiBarrier = DAT_1458ceea8;
    if (uiBarrier != 2)
    {
        uiBarrier = (unsigned int)_InterlockedCompareExchange((long*)&DAT_1458ceea8, 1, 0);
        if (uiBarrier == 1)
        {
            SpinCounter spin = { 0 };
            do
            {
                if (spin.uiCount < 10000)
                {
                    ++spin.uiCount;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
                uiBarrier = DAT_1458ceea8;
            } while (uiBarrier == 1);
        }
    }

    if (!(DAT_1458cf058 & 1))
    {
        DAT_1458cf058 |= 1;
        new (&DAT_1458ceeb0) InitActionFactory;
        atexit(QInstance_10_destroy_instance);
    }

    if (uiBarrier == 0)
    {
        _mm_mfence();
        DAT_1458ceea8 = 2;
    }
    return DAT_1458ceeb0;
}
}   // namespace f4m_140046020

// @f4 0x140046280
// std::unique_ptr<InitActionI,std::default_delete<InitActionI> >::reset   memory:1432
namespace f4m_140046280 {
struct VirtualObject
{
    virtual void unknown000(int value);
};

void std_unique_ptr_reset(VirtualObject** target, VirtualObject* object)
{
    VirtualObject* previous = *target;
    if (object != previous)
    {
        if (previous != NULL)
            previous->unknown000(1);
        *target = object;
    }
}
}   // namespace f4m_140046280

// @f4 0x142b52750
// `BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<InitActionI>,16,BSTSingletonImplicit> >::QInstance'::`10'::`dynamic atexit destructor for 'instance''
namespace f4m_142b52760 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458ceeb8;
void BSTScatterTableBase_dtor(void *object);

void QInstance_10_destroy_instance() { BSTScatterTableBase_dtor(&DAT_1458ceeb8); }
}   // namespace f4m_142b52760
