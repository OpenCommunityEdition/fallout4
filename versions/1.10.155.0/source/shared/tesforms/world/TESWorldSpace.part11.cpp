#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "TESForm.h"
#include <string.h>
#include "BaseFormComponent.h"
#include "NiPoint3.h"
#include <stdlib.h>
#include "BSFixedString.h"
#include "BSSimpleList.h"
#include <emmintrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <new>
#include <limits.h>
#include <math.h>
#include "Setting.h"
#include <stddef.h>
#include "MemoryManager.h"
#include "BSScrapArray.h"
#include <windows.h>
#include <xmmintrin.h>

// @f4 0x1404998b0
// BSTScatterTableBase<BSTScatterTableTraits<int,TESObjectCELL *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<int,TESObjectCELL    bstscattertable.h:962
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_1404998c0 {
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

void BSTScatterTableBase_KillTable(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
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
}   // namespace f4m_1404998c0
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140499c70
// BSTScatterTableBase<BSTScatterTableTraits<int,TESObjectCELL *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<int,TESObjectCELL    bstscattertable.h:962
namespace f4m_140499c80 {
// The engine heap.  src: PC_PDB_2019
class MemoryManager {
public:
    // src: PC_PDB_2019 0x1400048a0
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::Instance()
{
    if (DAT_1438cce00 != 2) {
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// src: PC_PDB_2019
class TESObjectCELL {
public:
    virtual ~TESObjectCELL();
};

// src: PC_PDB_2019
struct BSTScatterTableDefaultKVStorage {
};

// src: PC_PDB_2019
template <class Key>
struct BSTScatterTableDefaultHashPolicy {
};

// src: PC_PDB_2019
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

// src: PC_PDB_2019
template <class Entry>
struct BSTScatterTableHeapAllocator {
    void Deallocate(Entry* block) { MemoryManager::Instance().Deallocate(block, false); }

    uint64_t unk00;
};

namespace BSContainer {
// Deletes the value of every entry.  src: PC_PDB_2019
template <class Key, class Value>
class HashMapDeleter {
public:
    void operator()(const Key&, const Value& value) const { delete value; }
};
}

// src: PC_PDB_2019
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, uint32_t ChunkSize>
struct BSTScatterTableTraits {
    typedef Key key_type;
    typedef Value mapped_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef Allocator allocator_type;
};

// src: PC_PDB_2019
template <class Traits>
class BSTScatterTableBase {
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

private:
    template <class Functor>
    void KillTable(Functor& functor, bool freeEntries);

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    entry_type* sentinel;
    typename Traits::allocator_type allocator;
    entry_type* entries;
};

// Hands every used entry to the functor, destroys it and optionally frees the entry block.
// src: PC_PDB_2019 0x140499c80
template <class Traits>
template <class Functor>
void BSTScatterTableBase<Traits>::KillTable(Functor& functor, bool freeEntries)
{
    if (entries) {
        entry_type* entry = entries;
        uint32_t count = capacity;
        while (count) {
            --count;
            if (entry->next) {
                functor(entry->key, entry->value);
                entry->next = 0;
                entry->~entry_type();
            }
            ++entry;
        }
        if (freeEntries) {
            allocator.Deallocate(entries);
            capacity = 0;
            entries = 0;
        }
    } else {
        capacity = 0;
    }
    free = capacity;
    lastFree = capacity;
}

typedef BSTScatterTableEntry<int, TESObjectCELL*, BSTScatterTableDefaultKVStorage> TableEntry;
typedef BSTScatterTableTraits<int, TESObjectCELL*, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<int>, BSTScatterTableHeapAllocator<TableEntry>, 8> TableTraits;

template void BSTScatterTableBase<TableTraits>::KillTable(
    BSContainer::HashMapDeleter<int, TESObjectCELL*>& functor, bool freeEntries);
}   // namespace f4m_140499c80

// @f4 0x14049a410
// BSTScatterTableBase<BSTScatterTableTraits<int,TESObjectCELL *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<int,TESObjectCELL    bstscattertable.h:1098
namespace f4m_14049a420 {
// The object the lookup runs on.  src: reasoned name
struct LookupOwner {
    uint8_t m_pad00[0x20];
    void* m_field20;  // +0x20
};

// Computes a value from a key.  src: reasoned name
extern "C" void BSCRC32_GenerateCRC(uint32_t* value, int32_t key, int32_t flag);
// Attempts the lookup with the computed value.  src: reasoned name
extern "C" int32_t BSTScatterTableKernel_SetAtIfNotPresent(void* self, void* field20, uint32_t value,
                                 int32_t* key, void* a3, void* a4);
// Advances the owner's state between attempts.  src: reasoned name
extern "C" void BSTScatterTableBase_Rehash(void* self);

// Retries the lookup until it succeeds and reports whether it matched exactly.
// src: reasoned name
bool LookupWithRetry(LookupOwner* self, int32_t* key, void* a3, void* a4)
{
    uint32_t computed;
    BSCRC32_GenerateCRC(&computed, *key, 0);
    uint32_t value = computed;

    int32_t result = BSTScatterTableKernel_SetAtIfNotPresent(self, self->m_field20, value, key, a3, a4);
    while (result == 0) {
        BSTScatterTableBase_Rehash(self);
        result = BSTScatterTableKernel_SetAtIfNotPresent(self, self->m_field20, value, key, a3, a4);
    }

    return result == 1;
}
}   // namespace f4m_14049a420

// @f4 0x14049a7c0
// BSTDefaultScatterTable<int,TESObjectCELL *>::BSTDefaultScatterTable<int,TESObjectCELL *>   bstscattertable.h:1679
namespace f4m_14049a7d0 {
void BSTScatterTableBase_ctor(void* apThis);

void* BSTDefaultScatterTable_ctor(void* apThis)
{
	BSTScatterTableBase_ctor(apThis);
	return apThis;
}
}   // namespace f4m_14049a7d0

// @f4 0x14049a840
// BSTHashMap<int,TESObjectCELL *,BSTDefaultScatterTable>::BSTHashMap<int,TESObjectCELL *,BSTDefaultScatterTable>   bsthashmap.h:455
namespace f4m_14049a850 {
void BSTScatterTableBase_ctor(void*);

void* BSTHashMap_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor(ptr);
    return apArg1;
}
}   // namespace f4m_14049a850

// @f4 0x14049a8c0
// BSTHashMapBase<BSTHashMapTraits<int,TESObjectCELL *,BSTDefaultScatterTable<int,TESObjectCELL *> > >::BSTHashMapBase<BSTHashMapTraits<int,TESObjectCELL *,BSTDefaultScatterTable<int,TESObjectCELL *> > >   bsthashmap.h:153
namespace f4m_14049a8d0 {
void BSTScatterTableBase_ctor(void*);

void* BSTHashMapBase_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor(ptr);
    return apArg1;
}
}   // namespace f4m_14049a8d0

// @f4 0x14049a940
// BSTScatterTable<int,TESObjectCELL *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator,8>::BSTScatterTable<int,TESObjectCELL *,BSTScatterTableDefaultKVStorag   bstscattertable.h:1593
namespace f4m_14049a950 {
void BSTScatterTableBase_ctor(void* apThis);

void* BSTScatterTable_ctor(void* apThis)
{
	BSTScatterTableBase_ctor(apThis);
	return apThis;
}
}   // namespace f4m_14049a950

// @f4 0x14049a9c0
// BSTScatterTableBase<BSTScatterTableTraits<int,TESObjectCELL *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<int,TESObjectCELL    bstscattertable.h:1012
namespace f4m_14049a9d0 {
extern char DAT_1436eb460;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* manager, void* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t capacity;
    uint32_t mask;
    void* field_10;
    uint64_t field_18;
    Entry* entries;
};

// Constructs a table with a power-of-two capacity and an entry array.
Table* BSTScatterTableBase_ctor(Table* table, uint32_t requested)
{
    uint32_t capacity;
    if (requested != 0) {
        capacity = 1;
        uint32_t steps = 31;
        while (capacity < requested) {
            if (steps-- == 0)
                break;
            capacity += capacity;
        }
    } else {
        capacity = 0;
    }
    table->count = capacity;
    table->capacity = capacity;
    table->mask = capacity;
    table->field_10 = &DAT_1436eb460;
    Entry* entries;
    if (requested != 0) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        entries = static_cast<Entry*>(MemoryManager_Allocate(&DAT_1438cc980, capacity * sizeof(Entry), 0, false));
    } else {
        entries = 0;
    }
    table->entries = entries;
    if (requested != 0 && entries != 0) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            Entry* entry = entries;
            do {
                entry->field_10 = 0;
                --remaining;
                ++entry;
            } while (remaining != 0);
        }
    }
    return table;
}
}   // namespace f4m_14049a9d0

// @f4 0x14049ad20
// NiTMap<TESFile *,TESWorldSpace::OFFSET_DATA *>::NiTMap<TESFile *,TESWorldSpace::OFFSET_DATA *>   nitmap.h:66
namespace f4m_14049ad30 {
class TESFile;
class TESWorldSpace
{
public:
    struct OFFSET_DATA;
};
template <class K, class V> class NiTMapItem;
template <class T> class DFALL;
template <class T> class NiTPointerAllocator;

void* NiMalloc(unsigned int size);
void* memset_f(void* destination, int value, unsigned __int64 size);

template <class Allocator, class K, class V>
class NiTMapBase
{
public:
    virtual ~NiTMapBase();

    NiTMapBase(unsigned int hashSize) : hashSize(hashSize)
    {
        count = 0;
        hashTable = static_cast<NiTMapItem<K, V>**>(NiMalloc(hashSize * 8));
        memset_f(hashTable, 0, sizeof(NiTMapItem<K, V>*) * this->hashSize);
    }

    unsigned int hashSize;
    NiTMapItem<K, V>** hashTable;
    unsigned int count;
};

template <class K, class V>
class NiTMap : public NiTMapBase<DFALL<NiTMapItem<K, V> >, K, V>
{
public:
    NiTMap(unsigned int hashSize);
};

// src: RTTI (vtable ??_7?$NiTMap@PEAVTESFile@@PEAUOFFSET_DATA@TESWorldSpace@@@@6B@)
template <>
NiTMap<TESFile*, TESWorldSpace::OFFSET_DATA*>::NiTMap(unsigned int hashSize) : NiTMapBase<DFALL<NiTMapItem<TESFile*, TESWorldSpace::OFFSET_DATA*> >, TESFile*, TESWorldSpace::OFFSET_DATA*>(hashSize)
{
}
}   // namespace f4m_14049ad30

// @f4 0x14049ad80
// NiTMapBase<DFALL<NiTMapItem<TESFile *,TESWorldSpace::OFFSET_DATA *> >,TESFile *,TESWorldSpace::OFFSET_DATA *>::NiTMapBase<DFALL<NiTMapItem<TESFile *,TESWorldSpace::OFFSET_DATA *> >,TESFile *,TESWorldS   nitmapbase.inl:21
namespace f4m_14049ad90 {
extern "C" void *NiMalloc(unsigned int bytes);
extern "C" char DAT_142c8a8d8;

struct MapStub
{
    void *vtable;
    unsigned int bucketCount;
    unsigned int pad0c;
    void *buckets;
    unsigned int size;

    // src: RTTI vtable ??_7?$NiTMapBase@V?$NiTPointerAllocator@_K@@PEBVNiObject@@I@@6B@ - stores the table vtable,
    // allocates the bucket array and clears it.
    MapStub *NiTMapBase_ctor(unsigned int buckets_);
};

MapStub *MapStub::NiTMapBase_ctor(unsigned int buckets_)
{
    this->bucketCount = buckets_;
    this->vtable = &DAT_142c8a8d8;
    this->size = 0;

    void *table = NiMalloc(buckets_ * 8);
    this->buckets = table;
    memset(table, 0, (size_t)this->bucketCount * 8);

    return this;
}
}   // namespace f4m_14049ad90

// @f4 0x14049b0c0
// BSTScatterTableBase<BSTScatterTableTraits<int,TESObjectCELL *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<int,TESObjectCELL    bstscattertable.h:1024
namespace f4m_14049b0d0 {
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

void BSTScatterTableKernel_NoOpFunctor(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_3(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor(entry, &entry->owner);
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
}   // namespace f4m_14049b0d0

// @f4 0x14049b4c0
// NiTMap<TESFile *,TESWorldSpace::OFFSET_DATA *>::~NiTMap<TESFile *,TESWorldSpace::OFFSET_DATA *>   nitmap.inl:17
namespace f4m_14049b4d0 {
// NiTMap<TESFile*, TESWorldSpace::OFFSET_DATA*> (Gamebryo hash map; hash table at +0x10).  src: RTTI
struct NiTMap_TESFile_TESWorldSpaceOFFSET_DATA {
    const void* const* vtable;
    uint32_t m_uiHashSize;
    void** m_ppkHashTable;
};

// vtables of NiTMap and of its NiTMapBase (src: RTTI)
extern const void* const DAT_142c8a918[];
extern const void* const DAT_142c8a8d8[];
// RemoveAll of this map type
void NiTMapBase_RemoveAll(NiTMap_TESFile_TESWorldSpaceOFFSET_DATA* map);
// NiFree
void NiFree_f(void* memory);

// src: RTTI: destructor of NiTMap<TESFile*, TESWorldSpace::OFFSET_DATA*> (NiTMapBase destructor inlined)
void DestroyNiTMap_TESFile_TESWorldSpaceOFFSET_DATA(NiTMap_TESFile_TESWorldSpaceOFFSET_DATA* map)
{
    map->vtable = DAT_142c8a918;
    NiTMapBase_RemoveAll(map);
    map->vtable = DAT_142c8a8d8;
    NiTMapBase_RemoveAll(map);
    NiFree_f(map->m_ppkHashTable);
}
}   // namespace f4m_14049b4d0

// @f4 0x14049b500
// NiTMapBase<DFALL<NiTMapItem<TESFile *,TESWorldSpace::OFFSET_DATA *> >,TESFile *,TESWorldSpace::OFFSET_DATA *>::~NiTMapBase<DFALL<NiTMapItem<TESFile *,TESWorldSpace::OFFSET_DATA *> >,TESFile *,TESWorld   nitmapbase.inl:34
namespace f4m_14049b510 {
uint64_t NiTMapBase_RemoveAll();
uint64_t NiFree_f(uint64_t);

extern unsigned char DAT_142c8a8d8[];

uint64_t NiTMapBase_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c8a8d8);
    NiTMapBase_RemoveAll();
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    return NiFree_f(value3);
}
}   // namespace f4m_14049b510

// @f4 0x14049b8f0
// BSContainer::HashMapDeleter<int,TESObjectCELL *>::operator()   bsthashmaputils.h:36
namespace f4m_14049b900 {
class FUN_14049b900_Object
{
public:
    virtual ~FUN_14049b900_Object();
};

// Reasoned: functor; deletes the object if any, continues.
int32_t BSContainer_HashMapDeleter_op_call(void* unused1, void* unused2, FUN_14049b900_Object* object)
{
    if (object)
        delete object;
    return 1;
}
}   // namespace f4m_14049b900

// @f4 0x14049bf50
// BSTScatterTableEntry<int,TESObjectCELL *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_14049bf60 {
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

// BSTScatterTableEntry<int, TESObjectCELL*>: one slot of the hash table.
struct IntTESObjectCELLEntry {
    uint32_t key;
    void* value;
    IntTESObjectCELLEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    IntTESObjectCELLEntry* BSTScatterTableEntry_scalar_deleting_destructor(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
IntTESObjectCELLEntry* IntTESObjectCELLEntry::BSTScatterTableEntry_scalar_deleting_destructor(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_14049bf60

// @f4 0x14049c100
// NiTMap<TESFile *,TESWorldSpace::OFFSET_DATA *>::`scalar deleting destructor'
namespace f4m_14049c110 {
void NiTMapBase_RemoveAll(void* map);
void NiFree_f(void* storage);
extern const void* const DAT_142c8a918[];
extern const void* const DAT_142c8a8d8[];
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI NiTMapTESFileTESWorldSpaceOFFSET_DATA; REASONED destroys the object and conditionally releases its storage.
void* DeleteNiTMapTESFileTESWorldSpaceOFFSET_DATA(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c8a918;
    NiTMapBase_RemoveAll(object);
    *static_cast<const void* const**>(object) = DAT_142c8a8d8;
    NiTMapBase_RemoveAll(object);
    NiFree_f(*reinterpret_cast<void**>(static_cast<unsigned char*>(object) + 0x10));
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14049c110

// @f4 0x14049c180
// NiTMapBase<DFALL<NiTMapItem<TESFile *,TESWorldSpace::OFFSET_DATA *> >,TESFile *,TESWorldSpace::OFFSET_DATA *>::`scalar deleting destructor'
namespace f4m_14049c190 {
void NiTMapBase_RemoveAll(void* map);
void NiFree_f(void* storage);
extern const void* const DAT_142c8a8d8[];
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI NiTMapBaseDFALLNiTMapItemTESFileTESWorldSpaceOFFSET_DATATESFileTESWorldSpaceOFFSET_DATA; REASONED destroys the object and conditionally releases its storage.
void* DeleteNiTMapBaseDFALLNiTMapItemTESFileTESWorldSpaceOFFSET_DATATESFileTESWorldSpaceOFFSET_DATA(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c8a8d8;
    NiTMapBase_RemoveAll(object);
    NiFree_f(*reinterpret_cast<void**>(static_cast<unsigned char*>(object) + 0x10));
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14049c190

// @f4 0x14049c3c0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<int,TESObjectCELL *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_14049c3d0 {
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

// BSTScatterTableEntry<int, TESObjectCELL*>: one slot of the hash table.
struct IntTESObjectCELLEntry {
    uint32_t key;
    void* value;
    IntTESObjectCELLEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<int, TESObjectCELL*>>
struct IntTESObjectCELLEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate(uint32_t count);
};

// Allocates the entry block for count entries.
void* IntTESObjectCELLEntryAllocator::BSTScatterTableHeapAllocator_Allocate(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(IntTESObjectCELLEntry), 0, false);
}
}   // namespace f4m_14049c3d0

// @f4 0x14049c500
// DFALL<NiTMapItem<TESFile *,TESWorldSpace::OFFSET_DATA *> >::Allocate   nitdefaultallocator.h:30
namespace f4m_14049c510 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* DFALL_Allocate()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    return MemoryManager_Allocate(&DAT_1438cc980, 24, 0, false);
}
}   // namespace f4m_14049c510

// @f4 0x14049c710
// NiTMapBase<DFALL<NiTMapItem<TESFile *,TESWorldSpace::OFFSET_DATA *> >,TESFile *,TESWorldSpace::OFFSET_DATA *>::ClearValue   nitmapbase.inl:197
namespace f4m_14049c720 {
class WorldSpaceOffsetMap
{
public:
    void NiTMapBase_ClearValue();
};

void WorldSpaceOffsetMap::NiTMapBase_ClearValue()
{
}
}   // namespace f4m_14049c720

// @f4 0x14049c750
// BSTScatterTableKernel<BSTScatterTableTraits<int,TESObjectCELL *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<int,TESObjectCEL   bstscattertable.h:209
namespace f4m_14049c760 {
void BSTScatterTableKernel_ConstructEntry(void* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    if (apArg1 != nullptr)
    {
        int value = *(int*)apArg3;
        *(int*)apArg1 = value;

        void* ptr1 = *(void**)apArg4;
        *(void**)((uint8_t*)apArg1 + 8) = ptr1;
        *(void**)((uint8_t*)apArg1 + 0x10) = apArg2;
    }
}
}   // namespace f4m_14049c760

// @f4 0x14049c820
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<int,TESObjectCELL *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_14049c830 {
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
}   // namespace f4m_14049c830

// @f4 0x14049c920
// DFALL<NiTMapItem<TESFile *,TESWorldSpace::OFFSET_DATA *> >::Deallocate   nitdefaultallocator.h:34
namespace f4m_14049c930 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void DFALL_Deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14049c930

// @f4 0x14049c960
// NiTMap<TESFile *,TESWorldSpace::OFFSET_DATA *>::DeleteItem   nitmap.inl:33
namespace f4m_14049c970 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct FUN_14049c970_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void NiTMap_DeleteItem(void* self, FUN_14049c970_Struct* ptr)
{
    ptr->unk10 = 0;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, ptr, false);
}
}   // namespace f4m_14049c970

// @f4 0x14049cc70
// NiTMapBase<DFALL<NiTMapItem<TESFile *,TESWorldSpace::OFFSET_DATA *> >,TESFile *,TESWorldSpace::OFFSET_DATA *>::GetAt   nitmapbase.inl:148
namespace f4m_14049cc80 {
struct HashNode
{
    HashNode* next;
    void* key;
    void* value;
};

class HashMap
{
public:
    virtual ~HashMap();
    virtual uint32_t Hash(void* key);
    virtual bool KeysEqual(void* key, void* nodeKey);

    uint64_t unk08;
    HashNode** buckets;

    bool NiTMapBase_GetAt(void* key, void** outValue);
};

bool HashMap::NiTMapBase_GetAt(void* key, void** outValue)
{
    uint32_t index = Hash(key);
    for (HashNode* node = buckets[index]; node; node = node->next) {
        if (KeysEqual(key, node->key)) {
            *outValue = node->value;
            return true;
        }
    }
    return false;
}
}   // namespace f4m_14049cc80

// @f4 0x14049cf40
// BSTScatterTableKernel<BSTScatterTableTraits<int,TESObjectCELL *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<int,TESObjectCEL   bstscattertable.h:236
namespace f4m_14049cf50 {
// BSTScatterTableEntry<int, TESObjectCELL*>: one slot of the hash table.
struct IntTESObjectCELLEntry {
    uint32_t key;
    void* value;
    IntTESObjectCELLEntry* next;
};

// BSTScatterTableKernel for keys int and values TESObjectCELL*: the counts of a hash table.
struct IntTESObjectCELLEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    IntTESObjectCELLEntry* BSTScatterTableKernel_GetNewEntry_4(IntTESObjectCELLEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
IntTESObjectCELLEntry* IntTESObjectCELLEntryKernel::BSTScatterTableKernel_GetNewEntry_4(IntTESObjectCELLEntry* entries)
{
    IntTESObjectCELLEntry* entry = nullptr;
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
}   // namespace f4m_14049cf50

// @f4 0x14049d0c0
// NiTMapBase<DFALL<NiTMapItem<TESFile *,TESWorldSpace::OFFSET_DATA *> >,TESFile *,TESWorldSpace::OFFSET_DATA *>::GetNext   nitmapbase.inl:214
namespace f4m_14049d0d0 {
// A hash map with chained buckets.  src: modding community (NiTMapBase shape; key and value are 8 bytes here)
class NiTMapBase {
public:
    // One key and value in a bucket's chain.
    struct Item {
        Item* next;
        void* key;
        void* value;
    };

    virtual void Unknown0();
    virtual uint32_t KeyToHashIndex(void* key) const;

    void NiTMapBase_GetNext(Item*& position, void*& key, void*& value) const;

    uint32_t hashSize;
    Item** hashTable;
};

// Returns the key and value at the position and moves the position on to the next item: the next in the same
// bucket, else the first of the next bucket that has any, else null.
void NiTMapBase::NiTMapBase_GetNext(Item*& position, void*& key, void*& value) const
{
    Item* item = position;
    key = item->key;
    value = item->value;
    if (item->next) {
        position = item->next;
        return;
    }

    uint32_t index = KeyToHashIndex(item->key);
    for (++index; index < hashSize; ++index) {
        item = hashTable[index];
        if (item) {
            position = item;
            return;
        }
    }
    position = 0;
}
}   // namespace f4m_14049d0d0

// @f4 0x14049d480
// NiTMapBase<DFALL<NiTMapItem<TESFile *,TESWorldSpace::OFFSET_DATA *> >,TESFile *,TESWorldSpace::OFFSET_DATA *>::IsKeysEqual   nitmapbase.inl:181
namespace f4m_14049d490 {
bool NiTMapBase_IsKeysEqual(const void* context, const void* left, const void* right)
{
    return left == right;
}
}   // namespace f4m_14049d490

// @f4 0x14049d5d0
// NiTMapBase<DFALL<NiTMapItem<TESFile *,TESWorldSpace::OFFSET_DATA *> >,TESFile *,TESWorldSpace::OFFSET_DATA *>::KeyToHashIndex   nitmapbase.inl:171
namespace f4m_14049d5e0 {
unsigned int NiTMapBase_KeyToHashIndex(char* apThis, unsigned __int64 auiKey)
{
	return static_cast<unsigned int>(auiKey % *reinterpret_cast<unsigned int*>(apThis + 8));
}
}   // namespace f4m_14049d5e0

// @f4 0x14049d5e0
// NiTMap<TESFile *,TESWorldSpace::OFFSET_DATA *>::NewItem   nitmap.inl:26
namespace f4m_14049d5f0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* NiTMap_NewItem()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    return MemoryManager_Allocate(&DAT_1438cc980, 24, 0, false);
}
}   // namespace f4m_14049d5f0

// @f4 0x14049d620
// BSTScatterTableKernel<BSTScatterTableTraits<int,TESObjectCELL *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<int,TESObjectCEL   bstscattertable.h:148
namespace f4m_14049d630 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_14049d630

// @f4 0x14049d720
// BSTHashMapBase<BSTHashMapTraits<int,TESObjectCELL *,BSTDefaultScatterTable<int,TESObjectCELL *> > >::QSize   bsthashmap.h:309
namespace f4m_14049d730 {
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int BSTHashMapBase_QSize(const int* bounds)
{
    return bounds[3] - bounds[4];
}
}   // namespace f4m_14049d730

// @f4 0x14049d740
// BSTScatterTableBase<BSTScatterTableTraits<int,TESObjectCELL *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<int,TESObjectCELL    bstscattertable.h:1243
namespace f4m_14049d750 {
struct Record_14049d750
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int BSTScatterTableBase_QSizeImpl(const Record_14049d750* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace f4m_14049d750

// @f4 0x14049d760
// BSTScatterTableKernel<BSTScatterTableTraits<int,TESObjectCELL *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<int,TESObjectCEL   bstscattertable.h:163
namespace f4m_14049d770 {
// src: reasoned name

extern unsigned char DAT_1436eb460[];

void* BSTScatterTableKernel_QTerminatorAddr()
{
    return DAT_1436eb460;
}
}   // namespace f4m_14049d770

// @f4 0x14049d800
// BSTScatterTableBase<BSTScatterTableTraits<int,TESObjectCELL *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<int,TESObjectCELL    bstscattertable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_14049d810 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_4(unsigned char* table, void* entries, uint32_t hash, const void* item);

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
                BSCRC32_GenerateCRC(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_4(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_14049d810
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14049dd20
// NiTMapBase<DFALL<NiTMapItem<TESFile *,TESWorldSpace::OFFSET_DATA *> >,TESFile *,TESWorldSpace::OFFSET_DATA *>::RemoveAll   nitmapbase.inl:130
namespace f4m_14049dd30 {
struct MapItem_14049dd30
{
    MapItem_14049dd30* next; // 0x00
};

// src: modding community (NiTMapBase)
struct NiTMapBase_14049dd30
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void ClearValue(MapItem_14049dd30* item); // slot 4
    virtual void unk05();
    virtual void FreeItem(MapItem_14049dd30* item);   // slot 6

    void NiTMapBase_RemoveAll();

    uint32_t            hashSize; // 0x08
    MapItem_14049dd30** buckets;  // 0x10
    uint32_t            count;    // 0x18
};

// Removes and frees every item.
void NiTMapBase_14049dd30::NiTMapBase_RemoveAll()
{
    for (uint32_t i = 0; i < hashSize; ++i)
    {
        while (buckets[i])
        {
            MapItem_14049dd30* item = buckets[i];
            buckets[i] = item->next;
            ClearValue(item);
            FreeItem(item);
        }
    }
    count = 0;
}
}   // namespace f4m_14049dd30

// @f4 0x14049ded0
// BSTScatterTableKernel<BSTScatterTableTraits<int,TESObjectCELL *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<int,TESObjectCEL   bstscattertable.h:370
namespace f4m_14049dee0 {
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
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_4(table, entries);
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
}   // namespace f4m_14049dee0

// @f4 0x14049e410
// NiTMapBase<DFALL<NiTMapItem<TESFile *,TESWorldSpace::OFFSET_DATA *> >,TESFile *,TESWorldSpace::OFFSET_DATA *>::SetAt   nitmapbase.inl:53
namespace f4m_14049e420 {
struct Entry{Entry* next;void* key;void* value;};
struct Map{virtual void slot0();virtual unsigned Hash(void*);virtual bool Equal(void*,void*);virtual void Set(Entry*,void*,void*);virtual void slot4();virtual Entry* Allocate();unsigned capacity;Entry** buckets;unsigned count;void NiTMapBase_SetAt(void*,void*);};
void Map::NiTMapBase_SetAt(void* key,void* value){unsigned index=Hash(key);Entry* item=buckets[index];while(item){if(Equal(key,item->key)){item->value=value;return;}item=item->next;}item=Allocate();Set(item,key,value);item->next=buckets[index];buckets[index]=item;++count;}
}   // namespace f4m_14049e420

// @f4 0x14049e870
// NiTMapBase<DFALL<NiTMapItem<TESFile *,TESWorldSpace::OFFSET_DATA *> >,TESFile *,TESWorldSpace::OFFSET_DATA *>::SetValue   nitmapbase.inl:189
namespace f4m_14049e880 {
class TESFile;
class TESWorldSpace
{
public:
    struct OFFSET_DATA;
};

struct WorldOffsetMapItem
{
    WorldOffsetMapItem* next;
    TESFile* key;
    TESWorldSpace::OFFSET_DATA* value;
};

class WorldOffsetMap
{
public:
    void NiTMapBase_SetValue(WorldOffsetMapItem* item, TESFile* file, TESWorldSpace::OFFSET_DATA* offsets);
};

void WorldOffsetMap::NiTMapBase_SetValue(WorldOffsetMapItem* item, TESFile* file, TESWorldSpace::OFFSET_DATA* offsets)
{
    item->key = file;
    item->value = offsets;
}
}   // namespace f4m_14049e880

// @f4 0x14049e880
// BSTHashMapBase<BSTHashMapTraits<int,TESObjectCELL *,BSTDefaultScatterTable<int,TESObjectCELL *> > >::begin   bsthashmap.h:349
namespace f4m_14049e890 {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    struct ConstIterator
    {
        ConstIterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        ConstIterator(entry_type* apEntry, entry_type* apEnd) : pEntry(apEntry), pEnd(apEnd) {}
        // The end position.
        explicit ConstIterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        __forceinline bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        ConstIterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const ConstIterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    __forceinline ConstIterator begin() const
    {
        ConstIterator kIter(pEntries, uiCapacity);
        return ConstIterator(kIter.pEntry, kIter.pEnd);
    }
    ConstIterator end() const { return ConstIterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        ConstIterator it = begin();
        ConstIterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

template <class Key, class Value>
struct BSTDefaultScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
                                                       BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

template <class Key, class Value, class Table>
struct BSTHashMapTraits
{
    typedef Key key_type;
    typedef Value mapped_type;
    typedef Table table_type;
};

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Traits>
class BSTHashMapBase : public BSTScatterTableDefaultHashPolicy<typename Traits::key_type>, public BSTScatterTableDefaultKVStorage,
                       public Traits::table_type
{
public:
    typedef typename Traits::table_type table_type;
    typename table_type::ConstIterator begin() const;
};

class TESObjectCELL;

typedef BSTHashMapBase<BSTHashMapTraits<int, TESObjectCELL*, BSTDefaultScatterTable<int, TESObjectCELL*> > > CellMap;

// src: PC_PDB_2019 0x14049e890
template <>
CellMap::table_type::ConstIterator CellMap::begin() const
{
    return table_type::begin();
}
}   // namespace f4m_14049e890

// @f4 0x14049e8c0
// BSTHashMapBase<BSTHashMapTraits<int,TESObjectCELL *,BSTDefaultScatterTable<int,TESObjectCELL *> > >::begin   bsthashmap.h:354
namespace f4m_14049e8d0 {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    struct ConstIterator
    {
        ConstIterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        ConstIterator(entry_type* apEntry, entry_type* apEnd) : pEntry(apEntry), pEnd(apEnd) {}
        // The end position.
        explicit ConstIterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        __forceinline bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        ConstIterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const ConstIterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    __forceinline ConstIterator begin() const
    {
        ConstIterator kIter(pEntries, uiCapacity);
        return ConstIterator(kIter.pEntry, kIter.pEnd);
    }
    ConstIterator end() const { return ConstIterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        ConstIterator it = begin();
        ConstIterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

template <class Key, class Value>
struct BSTDefaultScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
                                                       BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

template <class Key, class Value, class Table>
struct BSTHashMapTraits
{
    typedef Key key_type;
    typedef Value mapped_type;
    typedef Table table_type;
};

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Traits>
class BSTHashMapBase : public BSTScatterTableDefaultHashPolicy<typename Traits::key_type>, public BSTScatterTableDefaultKVStorage,
                       public Traits::table_type
{
public:
    typedef typename Traits::table_type table_type;
    typename table_type::ConstIterator BSTHashMapBase_begin() const;
};

class TESObjectCELL;

typedef BSTHashMapBase<BSTHashMapTraits<int, TESObjectCELL*, BSTDefaultScatterTable<int, TESObjectCELL*> > > CellMap;

// src: PC_PDB_2019 0x14049e8d0 (signature; the named copy is bound separately)
template <>
CellMap::table_type::ConstIterator CellMap::BSTHashMapBase_begin() const
{
    return table_type::begin();
}
}   // namespace f4m_14049e8d0

// @f4 0x14049e900
// BSTHashMapBase<BSTHashMapTraits<int,TESObjectCELL *,BSTDefaultScatterTable<int,TESObjectCELL *> > >::end   bsthashmap.h:362
namespace f4m_14049e910 {
void** BSTHashMapBase_end(char* apThis, void** apOut)
{
	char* pBase = *reinterpret_cast<char**>(apThis + 0x28);
	if (pBase)
	{
		char* pEnd = pBase + *reinterpret_cast<unsigned int*>(apThis + 0xc) * 24ull;
		apOut[0] = pEnd;
		apOut[1] = pEnd;
		return apOut;
	}
	apOut[0] = 0;
	apOut[1] = 0;
	return apOut;
}
}   // namespace f4m_14049e910

// @f4 0x14049e930
// BSTHashMapBase<BSTHashMapTraits<int,TESObjectCELL *,BSTDefaultScatterTable<int,TESObjectCELL *> > >::end   bsthashmap.h:370
namespace f4m_14049e940 {
void** BSTHashMapBase_end_2(char* apThis, void** apOut)
{
	char* pBase = *reinterpret_cast<char**>(apThis + 0x28);
	if (pBase)
	{
		char* pEnd = pBase + *reinterpret_cast<unsigned int*>(apThis + 0xc) * 24ull;
		apOut[0] = pEnd;
		apOut[1] = pEnd;
		return apOut;
	}
	apOut[0] = 0;
	apOut[1] = 0;
	return apOut;
}
}   // namespace f4m_14049e940
