#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <new>
#include "NiRefObject.h"
#include <stdint.h>
#include <float.h>
#include "BSTArray.h"
#include "Setting.h"

// @f4 0x14108a520
// CombatObjectBase::~CombatObjectBase   combatobject.cpp:19
namespace f4m_14108a530 {
struct Obj {
    void* m_vt;
};
extern "C" char DAT_142c4cc38;
extern "C" long NiRefObject_ms_uiObjects;
extern "C" long __cdecl _InterlockedDecrement(long volatile*);
void CombatObjectBase_dtor(Obj* self) { self->m_vt = &DAT_142c4cc38; _InterlockedDecrement(&NiRefObject_ms_uiObjects); }
}   // namespace f4m_14108a530

// @f4 0x14108a540
// CombatObjectBase::GenerateClassType   combatobject.cpp:30
namespace f4m_14108a550 {
uint32_t* BSCRC32_GenerateCRC(uint32_t* id, const char* name, void* unk1, void* unk2);  // looks the type name up

// src: reasoned name (one instance of a lookup template). Looks the name up and returns the id it gives (0 when
// there is none).
uint32_t CombatObjectBase_GenerateClassType(const char* name)
{
    uint32_t id = 0;
    BSCRC32_GenerateCRC(&id, name, 0, 0);
    return id;
}
}   // namespace f4m_14108a550

// @f4 0x14108a570
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IBSTCreator<CombatObjectBase> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsig   bstscattertable.h:342
namespace f4m_14108a580 {
struct HashEntry
{
    uint32_t key;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t count;
    uint32_t capacity;
    HashEntry* entries;
    HashEntry* end;

    void Find(HashEntry*& found, HashEntry* buckets, uint32_t hash, const uint32_t& key) const
    {
        found = 0;
        if (buckets)
        {
            HashEntry* entry = buckets + (size_t(capacity - 1) & size_t(hash));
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
                } while (entry && entry != end);
            }
        }
    }

    bool BSTScatterTableKernel_GetAt(HashEntry* buckets, uint32_t hash, const uint32_t& key, void*& value) const;
};

bool HashTable::BSTScatterTableKernel_GetAt(HashEntry* buckets, uint32_t hash, const uint32_t& key, void*& value) const
{
    HashEntry* entry;
    Find(entry, buckets, hash, key);
    bool found = entry != 0;
    if (found)
        value = entry->value;
    return found;
}
}   // namespace f4m_14108a580

// @f4 0x14108a5e0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,NiPointer<CombatObjectBase>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator   bstscattertable.h:342
namespace f4m_14108a5f0 {
struct HashEntry
{
    unsigned long long key;     // 00
    unsigned long long value;   // 08
    HashEntry* next;            // 10
};

struct HashTableHeader_14108a5f0
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool BSTScatterTableKernel_GetAt_2(HashTableHeader_14108a5f0* table, HashEntry* entries, unsigned int hash, const unsigned long long* key)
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
}   // namespace f4m_14108a5f0

// @f4 0x14108a650
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,NiPointer<CombatObjectBase>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator   bstscattertable.h:342
namespace f4m_14108a660 {
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;
};

struct RefPtr_14108a660
{
    NiRefObject* object;

    RefPtr_14108a660& operator=(NiRefObject* rhs)
    {
        NiRefObject* old = object;
        if (old != rhs)
        {
            if (rhs)
                _InterlockedIncrement(&rhs->refCount);
            object = rhs;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                old->DeleteThis();
        }
        return *this;
    }
};

struct HashEntry
{
    unsigned __int64 key;
    NiRefObject* value;
    HashEntry* next;
};

struct HashTable
{
    unsigned int pad0;
    unsigned int capacity;
    unsigned __int64 free;
    HashEntry* eol;

    bool Get(HashEntry* entries, unsigned int hash, const unsigned __int64* key, RefPtr_14108a660& out);
};

bool HashTable::Get(HashEntry* entries, unsigned int hash, const unsigned __int64* key, RefPtr_14108a660& out)
{
    HashEntry* found = 0;
    if (entries)
    {
        HashEntry* entry = &entries[hash & (capacity - 1)];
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
            } while (entry && entry != eol);
        }
    }
    bool result = found != 0;
    if (result)
        out = found->value;
    return result;
}
}   // namespace f4m_14108a660

// @f4 0x14108a6f0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,NiPointer<CombatObjectBase>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator   bstscattertable.h:438
namespace f4m_14108a700 {
struct NiRefObj_1402645c0 {
    virtual ~NiRefObj_1402645c0();
    virtual void DeleteThis();
    volatile long refCount;
};

struct NiPtr_1402645c0 {
    NiRefObj_1402645c0* ptr;

    __forceinline NiPtr_1402645c0& operator=(const NiPtr_1402645c0& other) {
        NiRefObj_1402645c0* old = ptr;
        NiRefObj_1402645c0* p = other.ptr;
        if (old != p) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                old->DeleteThis();
            }
        }
        return *this;
    }

    NiPtr_1402645c0(const NiPtr_1402645c0& other) : ptr(other.ptr) {
        NiRefObj_1402645c0* p = other.ptr;
        if (p) {
            _InterlockedIncrement(&p->refCount);
        }
        ptr = p;
    }
};

struct ScatterEntry_1402645c0 {
    uint64_t key;
    NiPtr_1402645c0 value;
    ScatterEntry_1402645c0* next;

    ScatterEntry_1402645c0(const uint64_t& newKey, const NiPtr_1402645c0& newValue, ScatterEntry_1402645c0* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_1402645c0;
extern ScatterEntry_1402645c0* BSTScatterTableKernel_GetNewEntry(ScatterTable_1402645c0* table, ScatterEntry_1402645c0* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_1402645c0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1402645c0* sentinel;

    bool BSTScatterTableKernel_SetAt(ScatterEntry_1402645c0* entries, uint32_t hash, const uint64_t* key, const NiPtr_1402645c0* value);
};

// src: PC_PDB_2019 0x1402645c0
bool ScatterTable_1402645c0::BSTScatterTableKernel_SetAt(ScatterEntry_1402645c0* entries, uint32_t hash, const uint64_t* key, const NiPtr_1402645c0* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1402645c0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1402645c0(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1402645c0* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_1402645c0* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterEntry_1402645c0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_1402645c0(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1402645c0), entry, sizeof(ScatterEntry_1402645c0));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_1402645c0(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14108a700

// @f4 0x14108a8c0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,NiPointer<CombatObjectBase>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<B   bstscattertable.h:1058
namespace f4m_14108a8d0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash(ScatterTable* table);
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash(table);
    }
}
}   // namespace f4m_14108a8d0

// @f4 0x14108a9f0
// NiPointer<CombatObjectBase>::operator=   nismartpointer.h:143
namespace f4m_14108aa00 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_op_assign(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace f4m_14108aa00

// @f4 0x14108aa60
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64,NiPointer<CombatObjectBase>,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_14108aa70 {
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
}   // namespace f4m_14108aa70

// @f4 0x14108aae0
// BSTCreateFactoryManager<unsigned int,CombatObjectBase,512>::Create   bstcreatefactory.h:79
namespace f4m_14108aaf0 {
class BSFixedString;
class FactoryManager_14108aaf0;

class FactoryCreator_14108aaf0
{
public:
    virtual ~FactoryCreator_14108aaf0();
    virtual void* Create();
};

FactoryManager_14108aaf0* BSTSingletonImplicit_QInstance();
FactoryCreator_14108aaf0* BSTFactoryManager_GetFactory(FactoryManager_14108aaf0* manager, const BSFixedString& name);

// src: reasoned name (singleton creator table lookup by name, then the creator's Create slot)
void* CreateByName_14108aaf0(const BSFixedString& name)
{
    void* result = 0;
    FactoryCreator_14108aaf0* creator = BSTFactoryManager_GetFactory(BSTSingletonImplicit_QInstance(), name);
    if (creator)
        result = creator->Create();
    return result;
}
}   // namespace f4m_14108aaf0

// @f4 0x14108ab30
// BSTHashMapBase<BSTHashMapTraits<unsigned __int64,NiPointer<CombatObjectBase>,BSTDefaultScatterTable<unsigned __int64,NiPointer<CombatObjectBase> > > >::GetAt   bsthashmap.h:211
namespace f4m_14108ab40 {
struct HashTable;

void BSCRC32_GenerateCRC_2(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool BSTScatterTableKernel_GetAt_3(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(hash, key, 0);
        return BSTScatterTableKernel_GetAt_3(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool BSTHashMapBase_GetAt(TableOwner* owner, void* const& key, void*& value)
{
    return owner->table.Lookup(key, value);
}
}   // namespace f4m_14108ab40

// @f4 0x14108ab90
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IBSTCreator<CombatObjectBase> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsig   bstscattertable.h:301
namespace f4m_14108aba0 {
// One entry of the hash map: key, value, chain link.
struct Entry14108aba0 {
    uint32_t key;            // 00
    void* value;             // 08
    Entry14108aba0* next;    // 10 (null when the slot is empty)
};

// A BSTScatterTable keyed by uint32_t.
struct ScatterTable14108aba0 {
    char pad00[4];
    uint32_t capacity;          // 04
    char pad08[8];
    Entry14108aba0* sentinel;   // 10 (end of chain)

    Entry14108aba0* BSTScatterTableKernel_GetAt_4(Entry14108aba0* entries, uint32_t hash, const uint32_t& key);
};

// BSTScatterTable::find: the entry for `key` in the chain of its bucket, or null.
Entry14108aba0* ScatterTable14108aba0::BSTScatterTableKernel_GetAt_4(Entry14108aba0* entries, uint32_t hash, const uint32_t& key)
{
    Entry14108aba0* result = NULL;
    if (entries != NULL)
    {
        Entry14108aba0* entry = &entries[hash & (capacity - 1)];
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
}   // namespace f4m_14108aba0

// @f4 0x14108abf0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,NiPointer<CombatObjectBase>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator   bstscattertable.h:301
namespace f4m_14108ac00 {
struct HashNode
{
    void* key;
    uint8_t unknown008[8];
    HashNode* next;
};

struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashNode* sentinel;
};

struct KeyReference
{
    void* pointer;
};

HashNode* BSTScatterTableKernel_GetAt_5(HashTable* table, HashNode* buckets, uint32_t hash, KeyReference* key)
{
    HashNode* found = NULL;
    if (buckets != NULL)
    {
        uint32_t bucket = (table->capacity - 1) & hash;
        HashNode* node = &buckets[bucket];
        if (node != NULL && node->next != NULL)
        {
            void* target = key->pointer;
            do
            {
                if (node->key == target)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->sentinel);
        }
    }
    return found;
}
}   // namespace f4m_14108ac00

// @f4 0x14108ac50
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,IBSTCreator<CombatObjectBase> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsigne   bstscattertable.h:1133
namespace f4m_14108ac60 {
extern "C" void BSCRC32_GenerateCRC_3(uint32_t* hash, uint32_t key, uint32_t seed);

struct Entry_14108ac60 { uint32_t key; void* value; Entry_14108ac60* next; };

struct Table_14108ac60 {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry_14108ac60* sentinel;
    uint8_t pad18[0x3000];
    Entry_14108ac60* entries;

    __forceinline Entry_14108ac60* find(const uint32_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_3(&hash, key, 0);
        Entry_14108ac60* result = 0;
        if (entries) {
            Entry_14108ac60* e = &entries[hash & (capacity - 1)];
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
bool ScatterTableGet_14108ac60(Table_14108ac60* table, const uint32_t& key, void*& value)
{
    Entry_14108ac60* entry = table->find(key);
    bool found = entry != 0;
    if (found)
        value = entry->value;
    return found;
}
}   // namespace f4m_14108ac60

// @f4 0x14108acf0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,NiPointer<CombatObjectBase>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<B   bstscattertable.h:1133
namespace f4m_14108ad00 {
struct MapEntry;
struct MapValue;

// Hash map keyed by pointer; entries at 0x20.
struct PointerMap
{
    uint8_t headerData[0x20];
    MapEntry* entries;  // 0x20

    bool BSTScatterTableBase_GetAtImpl(void* const* key, MapValue** value);
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_GetAt_3(PointerMap* map, MapEntry* entries, uint32_t hash, void* const* key, MapValue** value);

// Looks the key up and copies its value out when present.
bool PointerMap::BSTScatterTableBase_GetAtImpl(void* const* key, MapValue** value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    return BSTScatterTableKernel_GetAt_3(this, entries, hash, key, value);
}
}   // namespace f4m_14108ad00

// @f4 0x14108ad50
// BSTFactoryManager<unsigned int,IBSTCreator<CombatObjectBase>,512,BSTSingletonImplicit>::GetFactory   bstfactory.h:124
namespace f4m_14108ad60 {
extern "C" void BSCRC32_GenerateCRC_3(uint32_t* hash, uint32_t key, uint32_t seed);

struct Entry_14108ad60 { uint32_t key; void* value; Entry_14108ad60* next; };

struct Table_14108ad60 {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry_14108ad60* sentinel;
    uint8_t pad18[0x3000];
    Entry_14108ad60* entries;

    __forceinline Entry_14108ad60* find(const uint32_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_3(&hash, key, 0);
        Entry_14108ad60* result = 0;
        if (entries) {
            Entry_14108ad60* e = &entries[hash & (capacity - 1)];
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

struct Owner_14108ad60 {
    uint8_t pad0[0x8];
    Table_14108ad60 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_14108ad60(Owner_14108ad60* table, const uint32_t& key)
{
    void* value = 0;
    Entry_14108ad60* e = table->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_14108ad60

// @f4 0x14108ade0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,NiPointer<CombatObjectBase>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator   bstscattertable.h:236
namespace f4m_14108adf0 {
// BSTScatterTableEntry<unsigned___int64, NiPointer<CombatObjectBase>>: one slot of the hash table.
struct UInt64NiPointerCombatObjectBaseEntry {
    uint64_t key;
    void* value;
    UInt64NiPointerCombatObjectBaseEntry* next;
};

// BSTScatterTableKernel for keys unsigned___int64 and values NiPointer<CombatObjectBase>: the counts of a hash table.
struct UInt64NiPointerCombatObjectBaseEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UInt64NiPointerCombatObjectBaseEntry* GetNewEntry(UInt64NiPointerCombatObjectBaseEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UInt64NiPointerCombatObjectBaseEntry* UInt64NiPointerCombatObjectBaseEntryKernel::GetNewEntry(UInt64NiPointerCombatObjectBaseEntry* entries)
{
    UInt64NiPointerCombatObjectBaseEntry* entry = nullptr;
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
}   // namespace f4m_14108adf0

// @f4 0x14108ae40
// CombatObjectSaveLoadManager::GetObjectA   combatobject.h:80
namespace f4m_14108ae50 {
// Game/AI/Combat/CombatObject.cpp

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed) throw();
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
    unsigned int operator()(const Key& kKey) const throw()
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey, 0);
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
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::entry_type entry_type;

protected:
    bool QContainsKeyImpl(const key_type& kKey) const;

    entry_type* FindImpl(const key_type& kKey) const throw();
    template <class V>
    bool GetValueImpl(const key_type& kKey, V& rValue) const throw();

public:
    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const throw() { return GetValueImpl(kKey, rValue); }

protected:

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


template <class Traits>
inline typename BSTScatterTableBase<Traits>::entry_type* BSTScatterTableBase<Traits>::FindImpl(const key_type& kKey) const throw()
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
    return pFound;
}


template <class Traits>
template <class V>
inline bool BSTScatterTableBase<Traits>::GetValueImpl(const key_type& kKey, V& rValue) const throw()
{
    entry_type* pEntry = FindImpl(kKey);
    if (pEntry)
    {
        rValue = pEntry->kValue;
        return true;
    }
    return false;
}


template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(const NiPointer& ptr)
    {
        if (m_pObject != ptr.m_pObject)
        {
            if (m_pObject)
                m_pObject->DecRefCount();
            m_pObject = ptr.m_pObject;
            if (m_pObject)
                m_pObject->IncRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class CombatObjectBase : public NiRefObject
{
};
struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage, public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                     BSTScatterTableDefaultHashPolicy<Key>,
                                                                     BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                     8> >
{
};

class CombatObjectSaveLoadManager
{
public:
    CombatObjectBase* GetObjectA(unsigned __int64 auiCombatObjectID) const;

    BSTHashMap<unsigned __int64, NiPointer<CombatObjectBase>, BSTDefaultScatterTable> Map;
};

// src: PC_PDB_2019 0x14108ae50
CombatObjectBase* CombatObjectSaveLoadManager::GetObjectA(unsigned __int64 auiCombatObjectID) const
{
    NiPointer<CombatObjectBase> spObject;
    Map.GetValue(auiCombatObjectID, spObject);
    return spObject;
}
}   // namespace f4m_14108ae50

// @f4 0x14108aef0
// CombatObjectSaveLoadManager::HasObject   combatobject.h:81
namespace f4m_14108af00 {
// src: PC_PDB_2019 0x14108af00
// Game/AI/Combat/CombatObject.cpp

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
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
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey, 0);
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
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::entry_type entry_type;

protected:
    bool QContainsKeyImpl(const key_type& kKey) const;

public:
    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }

protected:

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


template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

class CombatObjectBase;
struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage, public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                     BSTScatterTableDefaultHashPolicy<Key>,
                                                                     BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                     8> >
{
};

class CombatObjectSaveLoadManager
{
public:
    bool HasObject(unsigned __int64 auiCombatObjectID) const;

    BSTHashMap<unsigned __int64, NiPointer<CombatObjectBase>, BSTDefaultScatterTable> Map;
};

bool CombatObjectSaveLoadManager::HasObject(unsigned __int64 auiCombatObjectID) const
{
    return Map.QContainsKey(auiCombatObjectID);
}
}   // namespace f4m_14108af00

// @f4 0x14108b000
// CombatObjectT<CombatFormObject,CombatObjectSaveLoadManager,BGSSaveFormBuffer,BGSLoadFormBuffer>::Load   combatobject.cpp:64
namespace f4m_14108b010 {
namespace BSCRC32 {
void GenerateCRC(unsigned int &uiCRC, unsigned int uiData, unsigned int uiSeed);
}

class BGSLoadGameBuffer {
public:
  void LoadDataEndian(void *apData, unsigned int auiSize, unsigned int auiAlign);
};
class BGSLoadFormData {};
class BGSLoadFormBuffer : public BGSLoadGameBuffer {};
class BGSSaveFormBuffer;

class CombatObjectBase {
public:
  virtual ~CombatObjectBase();
  virtual void FUN_vslot1();
  virtual void FUN_vslot2();
  virtual void FUN_vslot3();
  virtual void LoadGame(BGSLoadGameBuffer *apBuffer);
};

class CombatObjectSaveLoadManager {
public:
  bool HasObject(unsigned __int64 auiID) const;
  CombatObjectBase *GetObjectA(unsigned __int64 auiID) const;
  void SetObject(unsigned __int64 auiID, CombatObjectBase *apObject);
};
// The thread's save/load manager (thread-local, .tls + 0x8e8).
extern __declspec(thread) CombatObjectSaveLoadManager *CombatObjectSaveLoadManager_pInstance;
inline CombatObjectSaveLoadManager &QManager() { return *CombatObjectSaveLoadManager_pInstance; }

template <class T> struct IBSTCreator {
  typedef T object_type;
  virtual ~IBSTCreator();
  virtual T *Create() const;
};

template <class T> class BSTSingletonImplicit {
public:
  static T &QInstance();
};

// BSTFactoryManager: a scatter table of creators by type id with inline storage for N entries.
template <class Key, class Creator, unsigned int N, template <class> class Singleton>
class BSTFactoryManager : public Singleton<BSTFactoryManager<Key, Creator, N, Singleton> > {
public:
  struct Entry {
    Key kKey;
    Creator *pCreator;
    Entry *pNext;
  };
  Entry *Find(const Key &kKey) const {
    unsigned int uiHash;
    BSCRC32::GenerateCRC(uiHash, kKey, 0);
    Entry *pFound = 0;
    if (pEntries) {
      Entry *pEntry = &pEntries[uiHash & (uiCapacity - 1)];
      if (pEntry && pEntry->pNext) {
        do {
          if (pEntry->kKey == kKey) {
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
  typename Creator::object_type *Create(const Key &kKey) const {
    typename Creator::object_type *pObject = 0;
    Entry *pEntry = Find(kKey);
    if (pEntry && pEntry->pCreator)
      pObject = pEntry->pCreator->Create();
    return pObject;
  }

  void *pVTable;
  unsigned int uiPad08;
  unsigned int uiCapacity;
  unsigned int uiFree;
  unsigned int uiGood;
  Entry *pSentinel;
  Entry kStorage[N];
  Entry *pEntries;
};

typedef BSTFactoryManager<unsigned int, IBSTCreator<CombatObjectBase>, 512, BSTSingletonImplicit> CombatObjectFactory;

template <class T, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public CombatObjectBase {
public:
  static T *Load(LoadBuffer *apLoadGameBuffer);
};
class CombatFormObject : public CombatObjectT<CombatFormObject, CombatObjectSaveLoadManager, BGSSaveFormBuffer, BGSLoadFormBuffer> {};

// src: PC_PDB_2019 0x14108b010
template <>
CombatFormObject *CombatObjectT<CombatFormObject, CombatObjectSaveLoadManager, BGSSaveFormBuffer,
                                BGSLoadFormBuffer>::Load(BGSLoadFormBuffer *apLoadGameBuffer) {
  CombatObjectBase *pObject = 0;
  unsigned __int64 uiID = 0;
  apLoadGameBuffer->LoadDataEndian(&uiID, 8, 8);
  if (uiID) {
    if (uiID & 1) {
      uiID &= ~1ull;
      unsigned int uiType = 0;
      apLoadGameBuffer->LoadDataEndian(&uiType, 4, 4);
      if (QManager().HasObject(uiID))
        pObject = QManager().GetObjectA(uiID);
      else
        pObject = CombatObjectFactory::QInstance().Create(uiType);
      QManager().SetObject(uiID, pObject);
      pObject->LoadGame(apLoadGameBuffer);
    } else {
      return static_cast<CombatFormObject *>(QManager().GetObjectA(uiID));
    }
  }
  return static_cast<CombatFormObject *>(pObject);
}
}   // namespace f4m_14108b010

// @f4 0x14108b180
// CombatObjectT<CombatObject,CombatObjectSaveLoadManager,BGSSaveGameBuffer,BGSLoadGameBuffer>::Load   combatobject.cpp:64
namespace f4m_14108b190 {
namespace BSCRC32 {
void GenerateCRC(unsigned int &uiCRC, unsigned int uiData, unsigned int uiSeed);
}

class BGSLoadGameBuffer {
public:
  void LoadDataEndian(void *apData, unsigned int auiSize, unsigned int auiAlign);
};
class BGSLoadFormData {};
class BGSLoadFormBuffer : public BGSLoadGameBuffer {};
class BGSSaveFormBuffer;

class CombatObjectBase {
public:
  virtual ~CombatObjectBase();
  virtual void FUN_vslot1();
  virtual void FUN_vslot2();
  virtual void FUN_vslot3();
  virtual void LoadGame(BGSLoadGameBuffer *apBuffer);
};

class CombatObjectSaveLoadManager {
public:
  bool HasObject(unsigned __int64 auiID) const;
  CombatObjectBase *GetObjectA(unsigned __int64 auiID) const;
  void SetObject(unsigned __int64 auiID, CombatObjectBase *apObject);
};
// The thread's save/load manager (thread-local, .tls + 0x8e8).
extern __declspec(thread) CombatObjectSaveLoadManager *CombatObjectSaveLoadManager_pInstance;
inline CombatObjectSaveLoadManager &QManager() { return *CombatObjectSaveLoadManager_pInstance; }

template <class T> struct IBSTCreator {
  typedef T object_type;
  virtual ~IBSTCreator();
  virtual T *Create() const;
};

template <class T> class BSTSingletonImplicit {
public:
  static T &QInstance();
};

// BSTFactoryManager: a scatter table of creators by type id with inline storage for N entries.
template <class Key, class Creator, unsigned int N, template <class> class Singleton>
class BSTFactoryManager : public Singleton<BSTFactoryManager<Key, Creator, N, Singleton> > {
public:
  struct Entry {
    Key kKey;
    Creator *pCreator;
    Entry *pNext;
  };
  Entry *Find(const Key &kKey) const {
    unsigned int uiHash;
    BSCRC32::GenerateCRC(uiHash, kKey, 0);
    Entry *pFound = 0;
    if (pEntries) {
      Entry *pEntry = &pEntries[uiHash & (uiCapacity - 1)];
      if (pEntry && pEntry->pNext) {
        do {
          if (pEntry->kKey == kKey) {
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
  typename Creator::object_type *Create(const Key &kKey) const {
    typename Creator::object_type *pObject = 0;
    Entry *pEntry = Find(kKey);
    if (pEntry && pEntry->pCreator)
      pObject = pEntry->pCreator->Create();
    return pObject;
  }

  void *pVTable;
  unsigned int uiPad08;
  unsigned int uiCapacity;
  unsigned int uiFree;
  unsigned int uiGood;
  Entry *pSentinel;
  Entry kStorage[N];
  Entry *pEntries;
};

typedef BSTFactoryManager<unsigned int, IBSTCreator<CombatObjectBase>, 512, BSTSingletonImplicit> CombatObjectFactory;

template <class T, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public CombatObjectBase {
public:
  static T *Load(LoadBuffer *apLoadGameBuffer);
};
class BGSSaveGameBuffer;
class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {};

// src: PC_PDB_2019 0x14108b190
template <>
CombatObject *CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer,
                            BGSLoadGameBuffer>::Load(BGSLoadGameBuffer *apLoadGameBuffer) {
  CombatObjectBase *pObject = 0;
  unsigned __int64 uiID = 0;
  apLoadGameBuffer->LoadDataEndian(&uiID, 8, 8);
  if (uiID) {
    if (uiID & 1) {
      uiID &= ~1ull;
      unsigned int uiType = 0;
      apLoadGameBuffer->LoadDataEndian(&uiType, 4, 4);
      if (QManager().HasObject(uiID))
        pObject = QManager().GetObjectA(uiID);
      else
        pObject = CombatObjectFactory::QInstance().Create(uiType);
      QManager().SetObject(uiID, pObject);
      pObject->LoadGame(apLoadGameBuffer);
    } else {
      return static_cast<CombatObject *>(QManager().GetObjectA(uiID));
    }
  }
  return static_cast<CombatObject *>(pObject);
}
}   // namespace f4m_14108b190

// @f4 0x14108b300
// CombatObjectT<CombatSharedObject,CombatObjectSharedSaveLoadManager,BGSSaveGameBuffer,BGSLoadGameBuffer>::Load   combatobject.cpp:64
namespace f4m_14108b310 {
namespace BSCRC32 {
void GenerateCRC(unsigned int &uiCRC, unsigned int uiData, unsigned int uiSeed);
void GenerateCRC(unsigned int &uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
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

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};

template <class T> class NiPointer {
public:
  T *pObject;
};

class BGSLoadGameBuffer {
public:
  void LoadDataEndian(void *apData, unsigned int auiSize, unsigned int auiAlign);
};
class BGSLoadFormData {};
class BGSLoadFormBuffer : public BGSLoadGameBuffer {};
class BGSSaveFormBuffer;

class CombatObjectBase {
public:
  virtual ~CombatObjectBase();
  virtual void FUN_vslot1();
  virtual void FUN_vslot2();
  virtual void FUN_vslot3();
  virtual void LoadGame(BGSLoadGameBuffer *apBuffer);
};

class CombatObjectSaveLoadManager {
public:
  bool HasObject(unsigned __int64 auiID) const;
  CombatObjectBase *GetObjectA(unsigned __int64 auiID) const;
  void SetObject(unsigned __int64 auiID, CombatObjectBase *apObject);

  BSTHashMap<unsigned __int64, NiPointer<CombatObjectBase>, BSTDefaultScatterTable> kObjects;
};
// The thread's save/load manager (thread-local, .tls + 0x8e8).
extern __declspec(thread) CombatObjectSaveLoadManager *CombatObjectSaveLoadManager_pInstance;
template <class T> struct BSTSingletonSDM {};
template <class T> struct BSTSingletonSDMOpStaticBuffer {};
class CombatObjectSharedSaveLoadManager : public BSTSingletonSDM<CombatObjectSharedSaveLoadManager>,
                                          public BSTSingletonSDMOpStaticBuffer<CombatObjectSharedSaveLoadManager>,
                                          public CombatObjectSaveLoadManager {};
// CombatObjectSharedSaveLoadManager::pInstanceS
extern CombatObjectSharedSaveLoadManager *DAT_145a73640;
inline CombatObjectSaveLoadManager *QManager() { return DAT_145a73640; }

template <class T> struct IBSTCreator {
  typedef T object_type;
  virtual ~IBSTCreator();
  virtual T *Create() const;
};

template <class T> class BSTSingletonImplicit {
public:
  static T &QInstance();
};

// BSTFactoryManager: a scatter table of creators by type id with inline storage for N entries.
template <class Key, class Creator, unsigned int N, template <class> class Singleton>
class BSTFactoryManager : public Singleton<BSTFactoryManager<Key, Creator, N, Singleton> > {
public:
  struct Entry {
    Key kKey;
    Creator *pCreator;
    Entry *pNext;
  };
  Entry *Find(const Key &kKey) const {
    unsigned int uiHash;
    BSCRC32::GenerateCRC(uiHash, kKey, 0);
    Entry *pFound = 0;
    if (pEntries) {
      Entry *pEntry = &pEntries[uiHash & (uiCapacity - 1)];
      if (pEntry && pEntry->pNext) {
        do {
          if (pEntry->kKey == kKey) {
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
  static typename Creator::object_type *CreateObject(const Key &kKey) {
    typename Creator::object_type *pObject = 0;
    Entry *pEntry = BSTFactoryManager::QInstance().Find(kKey);
    if (pEntry && pEntry->pCreator)
      pObject = pEntry->pCreator->Create();
    return pObject;
  }

  void *pVTable;
  unsigned int uiPad08;
  unsigned int uiCapacity;
  unsigned int uiFree;
  unsigned int uiGood;
  Entry *pSentinel;
  Entry kStorage[N];
  Entry *pEntries;
};

typedef BSTFactoryManager<unsigned int, IBSTCreator<CombatObjectBase>, 512, BSTSingletonImplicit> CombatObjectFactory;

template <class T, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public CombatObjectBase {
public:
  static T *Load(LoadBuffer *apLoadGameBuffer);
};
class BGSSaveGameBuffer;
class CombatSharedObject
    : public CombatObjectT<CombatSharedObject, CombatObjectSharedSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {};

// src: PC_PDB_2019 0x14108b310
template <>
CombatSharedObject *CombatObjectT<CombatSharedObject, CombatObjectSharedSaveLoadManager, BGSSaveGameBuffer,
                                  BGSLoadGameBuffer>::Load(BGSLoadGameBuffer *apLoadGameBuffer) {
  CombatObjectBase *pObject = 0;
  unsigned __int64 uiID = 0;
  apLoadGameBuffer->LoadDataEndian(&uiID, 8, 8);
  if (uiID) {
    if (uiID & 1) {
      uiID &= ~1ull;
      unsigned int uiType = 0;
      apLoadGameBuffer->LoadDataEndian(&uiType, 4, 4);
      if (QManager()->HasObject(uiID))
        pObject = QManager()->GetObjectA(uiID);
      else
        pObject = CombatObjectFactory::CreateObject(uiType);
      QManager()->SetObject(uiID, pObject);
      pObject->LoadGame(apLoadGameBuffer);
    } else {
      pObject = QManager()->GetObjectA(uiID);
    }
  }
  return static_cast<CombatSharedObject *>(pObject);
}
}   // namespace f4m_14108b310

// @f4 0x14108b4a0
// CombatObjectT<CombatFormObject,CombatObjectSaveLoadManager,BGSSaveFormBuffer,BGSLoadFormBuffer>::LoadGame   combatobject.cpp:21
namespace f4m_14108b4b0 {
// Does nothing (an empty override or callback).
void CombatObjectT_LoadGame()
{
}
}   // namespace f4m_14108b4b0

// @f4 0x14108b4b0
// CombatObjectT<CombatObject,CombatObjectSaveLoadManager,BGSSaveGameBuffer,BGSLoadGameBuffer>::LoadGame   combatobject.cpp:21
namespace f4m_14108b4c0 {
// Does nothing (an empty override or callback).
void CombatObjectT_LoadGame_2()
{
}
}   // namespace f4m_14108b4c0

// @f4 0x14108b4c0
// CombatObjectT<CombatSharedObject,CombatObjectSharedSaveLoadManager,BGSSaveGameBuffer,BGSLoadGameBuffer>::LoadGame   combatobject.cpp:21
namespace f4m_14108b4d0 {
// Does nothing (an empty override or callback).
void CombatObjectT_LoadGame_3()
{
}
}   // namespace f4m_14108b4d0

// @f4 0x14108b4d0
// CombatObjectT<CombatFormObject,CombatObjectSaveLoadManager,BGSSaveFormBuffer,BGSLoadFormBuffer>::LoadPointer   combatobject.cpp:111
namespace f4m_14108b4e0 {
namespace BSCRC32 {
void GenerateCRC(unsigned int &uiCRC, unsigned int uiData, unsigned int uiSeed);
}

class BGSLoadGameBuffer {
public:
  void LoadDataEndian(void *apData, unsigned int auiSize, unsigned int auiAlign);
};
class BGSLoadFormData {};
class BGSLoadFormBuffer : public BGSLoadGameBuffer {};
class BGSSaveFormBuffer;

class CombatObjectBase {
public:
  virtual ~CombatObjectBase();
  virtual void FUN_vslot1();
  virtual void FUN_vslot2();
  virtual void FUN_vslot3();
  virtual void LoadGame(BGSLoadGameBuffer *apBuffer);
};

class CombatObjectSaveLoadManager {
public:
  bool HasObject(unsigned __int64 auiID) const;
  CombatObjectBase *GetObjectA(unsigned __int64 auiID) const;
  void SetObject(unsigned __int64 auiID, CombatObjectBase *apObject);
};
// The thread's save/load manager (thread-local, .tls + 0x8e8).
extern __declspec(thread) CombatObjectSaveLoadManager *CombatObjectSaveLoadManager_pInstance;
inline CombatObjectSaveLoadManager &QManager() { return *CombatObjectSaveLoadManager_pInstance; }

template <class T> struct IBSTCreator {
  typedef T object_type;
  virtual ~IBSTCreator();
  virtual T *Create() const;
};

template <class T> class BSTSingletonImplicit {
public:
  static T &QInstance();
};

// BSTFactoryManager: a scatter table of creators by type id with inline storage for N entries.
template <class Key, class Creator, unsigned int N, template <class> class Singleton>
class BSTFactoryManager : public Singleton<BSTFactoryManager<Key, Creator, N, Singleton> > {
public:
  struct Entry {
    Key kKey;
    Creator *pCreator;
    Entry *pNext;
  };
  Entry *Find(const Key &kKey) const {
    unsigned int uiHash;
    BSCRC32::GenerateCRC(uiHash, kKey, 0);
    Entry *pFound = 0;
    if (pEntries) {
      Entry *pEntry = &pEntries[uiHash & (uiCapacity - 1)];
      if (pEntry && pEntry->pNext) {
        do {
          if (pEntry->kKey == kKey) {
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
  static typename Creator::object_type *CreateObject(const Key &kKey) {
    typename Creator::object_type *pObject = 0;
    Entry *pEntry = BSTFactoryManager::QInstance().Find(kKey);
    if (pEntry && pEntry->pCreator)
      pObject = pEntry->pCreator->Create();
    return pObject;
  }

  void *pVTable;
  unsigned int uiPad08;
  unsigned int uiCapacity;
  unsigned int uiFree;
  unsigned int uiGood;
  Entry *pSentinel;
  Entry kStorage[N];
  Entry *pEntries;
};

typedef BSTFactoryManager<unsigned int, IBSTCreator<CombatObjectBase>, 512, BSTSingletonImplicit> CombatObjectFactory;

template <class T, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public CombatObjectBase {
public:
  static T *Load(LoadBuffer *apLoadGameBuffer);
  static T *LoadPointer(LoadBuffer *apLoadGameBuffer);
};
class CombatFormObject : public CombatObjectT<CombatFormObject, CombatObjectSaveLoadManager, BGSSaveFormBuffer, BGSLoadFormBuffer> {};

// src: PC_PDB_2019 0x14108b4e0
template <>
CombatFormObject *CombatObjectT<CombatFormObject, CombatObjectSaveLoadManager, BGSSaveFormBuffer,
                                BGSLoadFormBuffer>::LoadPointer(BGSLoadFormBuffer *apLoadGameBuffer) {
  CombatObjectBase *pObject = 0;
  unsigned __int64 uiID = 0;
  apLoadGameBuffer->LoadDataEndian(&uiID, 8, 8);
  if (uiID) {
    unsigned int uiType = 0;
    apLoadGameBuffer->LoadDataEndian(&uiType, 4, 4);
    pObject = QManager().GetObjectA(uiID);
    if (!pObject) {
      pObject = CombatObjectFactory::CreateObject(uiType);
      QManager().SetObject(uiID, pObject);
    }
  }
  return static_cast<CombatFormObject *>(pObject);
}
}   // namespace f4m_14108b4e0

// @f4 0x14108b5f0
// CombatObjectT<CombatObject,CombatObjectSaveLoadManager,BGSSaveGameBuffer,BGSLoadGameBuffer>::LoadPointer   combatobject.cpp:111
namespace f4m_14108b600 {
namespace BSCRC32 {
void GenerateCRC(unsigned int &uiCRC, unsigned int uiData, unsigned int uiSeed);
}

class BGSLoadGameBuffer {
public:
  void LoadDataEndian(void *apData, unsigned int auiSize, unsigned int auiAlign);
};
class BGSLoadFormData {};
class BGSLoadFormBuffer : public BGSLoadGameBuffer {};
class BGSSaveFormBuffer;

class CombatObjectBase {
public:
  virtual ~CombatObjectBase();
  virtual void FUN_vslot1();
  virtual void FUN_vslot2();
  virtual void FUN_vslot3();
  virtual void LoadGame(BGSLoadGameBuffer *apBuffer);
};

class CombatObjectSaveLoadManager {
public:
  bool HasObject(unsigned __int64 auiID) const;
  CombatObjectBase *GetObjectA(unsigned __int64 auiID) const;
  void SetObject(unsigned __int64 auiID, CombatObjectBase *apObject);
};
// The thread's save/load manager (thread-local, .tls + 0x8e8).
extern __declspec(thread) CombatObjectSaveLoadManager *CombatObjectSaveLoadManager_pInstance;
inline CombatObjectSaveLoadManager &QManager() { return *CombatObjectSaveLoadManager_pInstance; }

template <class T> struct IBSTCreator {
  typedef T object_type;
  virtual ~IBSTCreator();
  virtual T *Create() const;
};

template <class T> class BSTSingletonImplicit {
public:
  static T &QInstance();
};

// BSTFactoryManager: a scatter table of creators by type id with inline storage for N entries.
template <class Key, class Creator, unsigned int N, template <class> class Singleton>
class BSTFactoryManager : public Singleton<BSTFactoryManager<Key, Creator, N, Singleton> > {
public:
  struct Entry {
    Key kKey;
    Creator *pCreator;
    Entry *pNext;
  };
  Entry *Find(const Key &kKey) const {
    unsigned int uiHash;
    BSCRC32::GenerateCRC(uiHash, kKey, 0);
    Entry *pFound = 0;
    if (pEntries) {
      Entry *pEntry = &pEntries[uiHash & (uiCapacity - 1)];
      if (pEntry && pEntry->pNext) {
        do {
          if (pEntry->kKey == kKey) {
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
  static typename Creator::object_type *CreateObject(const Key &kKey) {
    typename Creator::object_type *pObject = 0;
    Entry *pEntry = BSTFactoryManager::QInstance().Find(kKey);
    if (pEntry && pEntry->pCreator)
      pObject = pEntry->pCreator->Create();
    return pObject;
  }

  void *pVTable;
  unsigned int uiPad08;
  unsigned int uiCapacity;
  unsigned int uiFree;
  unsigned int uiGood;
  Entry *pSentinel;
  Entry kStorage[N];
  Entry *pEntries;
};

typedef BSTFactoryManager<unsigned int, IBSTCreator<CombatObjectBase>, 512, BSTSingletonImplicit> CombatObjectFactory;

template <class T, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public CombatObjectBase {
public:
  static T *Load(LoadBuffer *apLoadGameBuffer);
  static T *LoadPointer(LoadBuffer *apLoadGameBuffer);
};
class BGSSaveGameBuffer;
class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {};

// src: PC_PDB_2019 0x14108b600
template <>
CombatObject *CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer,
                                BGSLoadGameBuffer>::LoadPointer(BGSLoadGameBuffer *apLoadGameBuffer) {
  CombatObjectBase *pObject = 0;
  unsigned __int64 uiID = 0;
  apLoadGameBuffer->LoadDataEndian(&uiID, 8, 8);
  if (uiID) {
    unsigned int uiType = 0;
    apLoadGameBuffer->LoadDataEndian(&uiType, 4, 4);
    pObject = QManager().GetObjectA(uiID);
    if (!pObject) {
      pObject = CombatObjectFactory::CreateObject(uiType);
      QManager().SetObject(uiID, pObject);
    }
  }
  return static_cast<CombatObject *>(pObject);
}
}   // namespace f4m_14108b600

// @f4 0x14108b710
// CombatObjectT<CombatSharedObject,CombatObjectSharedSaveLoadManager,BGSSaveGameBuffer,BGSLoadGameBuffer>::LoadPointer   combatobject.cpp:111
namespace f4m_14108b720 {
namespace BSCRC32 {
void GenerateCRC(unsigned int &uiCRC, unsigned int uiData, unsigned int uiSeed);
void GenerateCRC(unsigned int &uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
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

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};

template <class T> class NiPointer {
public:
  T *pObject;
};

class BGSLoadGameBuffer {
public:
  void LoadDataEndian(void *apData, unsigned int auiSize, unsigned int auiAlign);
};
class BGSLoadFormData {};
class BGSLoadFormBuffer : public BGSLoadGameBuffer {};
class BGSSaveFormBuffer;

class CombatObjectBase {
public:
  virtual ~CombatObjectBase();
  virtual void FUN_vslot1();
  virtual void FUN_vslot2();
  virtual void FUN_vslot3();
  virtual void LoadGame(BGSLoadGameBuffer *apBuffer);
};

class CombatObjectSaveLoadManager {
public:
  bool HasObject(unsigned __int64 auiID) const;
  CombatObjectBase *GetObjectA(unsigned __int64 auiID) const;
  void SetObject(unsigned __int64 auiID, CombatObjectBase *apObject);

  BSTHashMap<unsigned __int64, NiPointer<CombatObjectBase>, BSTDefaultScatterTable> kObjects;
};
// The thread's save/load manager (thread-local, .tls + 0x8e8).
extern __declspec(thread) CombatObjectSaveLoadManager *CombatObjectSaveLoadManager_pInstance;
template <class T> struct BSTSingletonSDM {};
template <class T> struct BSTSingletonSDMOpStaticBuffer {};
class CombatObjectSharedSaveLoadManager : public BSTSingletonSDM<CombatObjectSharedSaveLoadManager>,
                                          public BSTSingletonSDMOpStaticBuffer<CombatObjectSharedSaveLoadManager>,
                                          public CombatObjectSaveLoadManager {};
// CombatObjectSharedSaveLoadManager::pInstanceS
extern CombatObjectSharedSaveLoadManager *DAT_145a73640;
inline CombatObjectSaveLoadManager *QManager() { return DAT_145a73640; }

template <class T> struct IBSTCreator {
  typedef T object_type;
  virtual ~IBSTCreator();
  virtual T *Create() const;
};

template <class T> class BSTSingletonImplicit {
public:
  static T &QInstance();
};

// BSTFactoryManager: a scatter table of creators by type id with inline storage for N entries.
template <class Key, class Creator, unsigned int N, template <class> class Singleton>
class BSTFactoryManager : public Singleton<BSTFactoryManager<Key, Creator, N, Singleton> > {
public:
  struct Entry {
    Key kKey;
    Creator *pCreator;
    Entry *pNext;
  };
  Entry *Find(const Key &kKey) const {
    unsigned int uiHash;
    BSCRC32::GenerateCRC(uiHash, kKey, 0);
    Entry *pFound = 0;
    if (pEntries) {
      Entry *pEntry = &pEntries[uiHash & (uiCapacity - 1)];
      if (pEntry && pEntry->pNext) {
        do {
          if (pEntry->kKey == kKey) {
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
  static typename Creator::object_type *CreateObject(const Key &kKey) {
    typename Creator::object_type *pObject = 0;
    Entry *pEntry = BSTFactoryManager::QInstance().Find(kKey);
    if (pEntry && pEntry->pCreator)
      pObject = pEntry->pCreator->Create();
    return pObject;
  }

  void *pVTable;
  unsigned int uiPad08;
  unsigned int uiCapacity;
  unsigned int uiFree;
  unsigned int uiGood;
  Entry *pSentinel;
  Entry kStorage[N];
  Entry *pEntries;
};

typedef BSTFactoryManager<unsigned int, IBSTCreator<CombatObjectBase>, 512, BSTSingletonImplicit> CombatObjectFactory;

template <class T, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public CombatObjectBase {
public:
  static T *Load(LoadBuffer *apLoadGameBuffer);
  static T *LoadPointer(LoadBuffer *apLoadGameBuffer);
};
class BGSSaveGameBuffer;
class CombatSharedObject
    : public CombatObjectT<CombatSharedObject, CombatObjectSharedSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {};

// src: PC_PDB_2019 0x14108b720
template <>
CombatSharedObject *CombatObjectT<CombatSharedObject, CombatObjectSharedSaveLoadManager, BGSSaveGameBuffer,
                                BGSLoadGameBuffer>::LoadPointer(BGSLoadGameBuffer *apLoadGameBuffer) {
  CombatObjectBase *pObject = 0;
  unsigned __int64 uiID = 0;
  apLoadGameBuffer->LoadDataEndian(&uiID, 8, 8);
  if (uiID) {
    unsigned int uiType = 0;
    apLoadGameBuffer->LoadDataEndian(&uiType, 4, 4);
    pObject = QManager()->GetObjectA(uiID);
    if (!pObject) {
      pObject = CombatObjectFactory::CreateObject(uiType);
      QManager()->SetObject(uiID, pObject);
    }
  }
  return static_cast<CombatSharedObject *>(pObject);
}
}   // namespace f4m_14108b720

// @f4 0x14108b850
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,NiPointer<CombatObjectBase>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator   bstscattertable.h:360
namespace f4m_14108b860 {
struct HashEntry
{
    unsigned long long key;     // 00
    unsigned long long value;   // 08
    HashEntry* next;            // 10
};

struct HashTableHeader_14108b860
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool BSTScatterTableKernel_QContainsKey(HashTableHeader_14108b860* table, HashEntry* entries, unsigned int hash, const unsigned long long* key)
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
}   // namespace f4m_14108b860

// @f4 0x14108b8c0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,NiPointer<CombatObjectBase>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<B   bstscattertable.h:1138
namespace f4m_14108b8d0 {
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry_14108b8d0 { uint64_t key; void* value; ScatterEntry_14108b8d0* next; };

struct ScatterTable_14108b8d0 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_14108b8d0* sentinel;
    uint8_t pad18[8];
    ScatterEntry_14108b8d0* entries;

    __forceinline ScatterEntry_14108b8d0* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, key, 0);
        ScatterEntry_14108b8d0* result = 0;
        if (entries) {
            ScatterEntry_14108b8d0* e = &entries[hash & (capacity - 1)];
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
bool ScatterTableContains_14108b8d0(ScatterTable_14108b8d0* table, const uint64_t& key)
{
    return table->find(key) ? true : false;
}
}   // namespace f4m_14108b8d0

// @f4 0x14108b9b0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,NiPointer<CombatObjectBase>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<B   bstscattertable.h:916
namespace f4m_14108b9c0 {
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
void BSCRC32_GenerateCRC_2(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_2(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash(ScatterTable* table)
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
			BSCRC32_GenerateCRC_2(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_2(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_14108b9c0

// @f4 0x14108bac0
// CombatObjectT<CombatFormObject,CombatObjectSaveLoadManager,BGSSaveFormBuffer,BGSLoadFormBuffer>::Save   combatobject.cpp:40
namespace f4m_14108bad0 {
class BGSSaveGameBuffer;

class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
    virtual void vf1();
    virtual unsigned int GetObjectType();
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);
};

class CombatObjectSaveLoadManager {
public:
    CombatObjectBase* GetObjectA(unsigned __int64 auiObjectID) const;
    void SetObject(unsigned __int64 auiObjectID, CombatObjectBase* apObject);
};

class BGSSaveLoadBuffer {};

class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer();
    char* Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiAlignment, unsigned int auiUnk);

    template <class T>
    void SaveData(const T* apData, unsigned int auiSize, unsigned int auiUnk = 1) {
        if (auiSize == sizeof(T)) {
            T val = *apData;
            unsigned int newPos = iBufferPosition + auiSize;
            if (newPos > iBufferSize)
                ExpandBuffer(newPos);
            *(T*)(Buffer + iBufferPosition) = val;
            iBufferPosition = newPos;
        } else {
            SaveDataEndian(apData, auiSize, sizeof(T), auiUnk);
        }
    }

protected:
    void ExpandBuffer(unsigned int auiSize);
};

class BGSLoadGameBuffer;
class BGSLoadFormBuffer;

class BGSSaveFormBuffer : public BGSSaveGameBuffer {
public:
    char pad18[0x18];
};

template <class T1, class T2, class T3, class T4>
class CombatObjectT : public CombatObjectBase {
public:
    static void Save(T3* apSaveGameBuffer, T1* apCombatObject);
};

class CombatFormObject : public CombatObjectT<CombatFormObject, CombatObjectSaveLoadManager, BGSSaveFormBuffer, BGSLoadFormBuffer> {
};

extern "C" {
    extern __declspec(thread) CombatObjectSaveLoadManager* CombatObjectSaveLoadManager_pInstance;
}

// src: PC_PDB_2019 0x14108bad0
template <>
void CombatObjectT<CombatFormObject, CombatObjectSaveLoadManager, BGSSaveFormBuffer, BGSLoadFormBuffer>::Save(
    BGSSaveFormBuffer* apSaveGameBuffer, CombatFormObject* apCombatObject)
{
    unsigned __int64 uicombatObjectID = (unsigned __int64)apCombatObject;
    if (apCombatObject != 0) {
        if (!CombatObjectSaveLoadManager_pInstance->GetObjectA(uicombatObjectID)) {
            uicombatObjectID |= 1;
            apSaveGameBuffer->SaveData(&uicombatObjectID, 8);
            unsigned int uiobjectType = apCombatObject->GetObjectType();
            apSaveGameBuffer->SaveData(&uiobjectType, 4);
            CombatObjectSaveLoadManager_pInstance->SetObject(uicombatObjectID & ~1ULL, apCombatObject);
            apCombatObject->SaveGame(apSaveGameBuffer);
            return;
        }
    }
    apSaveGameBuffer->SaveData(&uicombatObjectID, 8);
}
}   // namespace f4m_14108bad0

// @f4 0x14108bbe0
// CombatObjectT<CombatObject,CombatObjectSaveLoadManager,BGSSaveGameBuffer,BGSLoadGameBuffer>::Save   combatobject.cpp:40
namespace f4m_14108bbf0 {
class BGSSaveGameBuffer;

class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
    virtual void vf1();
    virtual unsigned int GetObjectType();
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);
};

class CombatObjectSaveLoadManager {
public:
    CombatObjectBase* GetObjectA(unsigned __int64 auiObjectID) const;
    void SetObject(unsigned __int64 auiObjectID, CombatObjectBase* apObject);
};

class BGSSaveLoadBuffer {};

class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer();
    char* Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiAlignment, unsigned int auiUnk);

    template <class T>
    void SaveData(const T* apData, unsigned int auiSize, unsigned int auiUnk = 1) {
        if (auiSize == sizeof(T)) {
            T val = *apData;
            unsigned int newPos = iBufferPosition + auiSize;
            if (newPos > iBufferSize)
                ExpandBuffer(newPos);
            *(T*)(Buffer + iBufferPosition) = val;
            iBufferPosition = newPos;
        } else {
            SaveDataEndian(apData, auiSize, sizeof(T), auiUnk);
        }
    }

protected:
    void ExpandBuffer(unsigned int auiSize);
};

class BGSLoadGameBuffer;
class BGSLoadFormBuffer;

class BGSSaveFormBuffer : public BGSSaveGameBuffer {
public:
    char pad18[0x18];
};

template <class T1, class T2, class T3, class T4>
class CombatObjectT : public CombatObjectBase {
public:
    static void Save(T3* apSaveGameBuffer, T1* apCombatObject);
};

class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {
};

extern "C" {
    extern __declspec(thread) CombatObjectSaveLoadManager* CombatObjectSaveLoadManager_pInstance;
}

// src: PC_PDB_2019 0x14108bbf0
template <>
void CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(
    BGSSaveGameBuffer* apSaveGameBuffer, CombatObject* apCombatObject)
{
    unsigned __int64 uicombatObjectID = (unsigned __int64)apCombatObject;
    if (apCombatObject != 0) {
        if (!CombatObjectSaveLoadManager_pInstance->GetObjectA(uicombatObjectID)) {
            uicombatObjectID |= 1;
            apSaveGameBuffer->SaveData(&uicombatObjectID, 8);
            unsigned int uiobjectType = apCombatObject->GetObjectType();
            apSaveGameBuffer->SaveData(&uiobjectType, 4);
            CombatObjectSaveLoadManager_pInstance->SetObject(uicombatObjectID & ~1ULL, apCombatObject);
            apCombatObject->SaveGame(apSaveGameBuffer);
            return;
        }
    }
    apSaveGameBuffer->SaveData(&uicombatObjectID, 8);
}
}   // namespace f4m_14108bbf0

// @f4 0x14108bd00
// CombatObjectT<CombatSharedObject,CombatObjectSharedSaveLoadManager,BGSSaveGameBuffer,BGSLoadGameBuffer>::Save   combatobject.cpp:40
namespace f4m_14108bd10 {
// src: PC_PDB_2019 (BGSSaveGameBuffer: the buffer at 0x08, its size at 0x10, the write position at 0x14)
class BGSSaveGameBuffer
{
public:
    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiCount, unsigned int auiElementSize);

    template <class T>
    void SaveData(const T& arValue)
    {
        if (sizeof(T) > 8)
        {
            SaveDataEndian(&arValue, sizeof(T), 1, sizeof(T));
            return;
        }
        const T kValue = arValue;
        const unsigned int uiNewPosition = iBufferPosition + sizeof(T);
        if (uiNewPosition > iBufferSize)
            ExpandBuffer(uiNewPosition);
        *reinterpret_cast<T*>(&Buffer[iBufferPosition]) = kValue;
        iBufferPosition = uiNewPosition;
    }

protected:
    void ExpandBuffer(unsigned int auiMinSize);

    void* pVTable;               // 0x00
    char* Buffer;                    // 0x08 (the save/load buffer)
    unsigned int iBufferSize;        // 0x10
    unsigned int iBufferPosition;    // 0x14
};

class BGSLoadGameBuffer;
class CombatObjectSharedSaveLoadManager;

// src: PC_PDB_2019 (CombatObjectBase: slot 2 gives the object's type, slot 3 saves it; names assumed)
class CombatObjectBase : public NiRefObject
{
public:
    virtual unsigned int GetObjectType() const = 0;
    virtual void SaveGame(BGSSaveGameBuffer* apBuffer) = 0;
};

class CombatSharedObject;

// src: PC_PDB_2019 (CombatObjectSaveLoadManager: saved objects by their id)
class CombatObjectSaveLoadManager
{
public:
    CombatObjectBase* GetObjectA(unsigned __int64 auiID) const;
    void SetObject(unsigned __int64 auiID, CombatObjectBase* apObject);

    char cData[0x40];
};

extern CombatObjectSharedSaveLoadManager* DAT_145a73640;

// src: PC_PDB_2019 (the manager's first base: a polymorphic singleton; name assumed)
class CombatObjectSharedSingleton
{
public:
    virtual ~CombatObjectSharedSingleton();
};

// src: PC_PDB_2019 (CombatObjectSharedSaveLoadManager: the save/load manager after a singleton base)
class CombatObjectSharedSaveLoadManager : public CombatObjectSharedSingleton, public CombatObjectSaveLoadManager
{
public:
    static CombatObjectSharedSaveLoadManager* QInstance() { return DAT_145a73640; }
};

// src: PC_PDB_2019 (CombatObjectT<Object, Manager, SaveBuffer, LoadBuffer>: a combat object saved through its manager)
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public CombatObjectBase
{
public:
    static void Save(SaveBuffer* apSaveGameBuffer, Object* apCombatObject);
};

// src: PC_PDB_2019 (CombatSharedObject)
class CombatSharedObject : public CombatObjectT<CombatSharedObject, CombatObjectSharedSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>
{
};

// Saves an object's id; the first time it is seen, also its type and data (the id then carries bit 0).
// src: PC_PDB_2019 0x14108bd10
template <>
void CombatObjectT<CombatSharedObject, CombatObjectSharedSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(BGSSaveGameBuffer* apSaveGameBuffer, CombatSharedObject* apCombatObject)
{
    unsigned __int64 uicombatObjectID = reinterpret_cast<unsigned __int64>(apCombatObject);
    if (apCombatObject && !static_cast<CombatObjectSaveLoadManager*>(CombatObjectSharedSaveLoadManager::QInstance())->GetObjectA(uicombatObjectID))
    {
        uicombatObjectID |= 1;
        apSaveGameBuffer->SaveData(uicombatObjectID);
        const unsigned int uiobjectType = apCombatObject->GetObjectType();
        apSaveGameBuffer->SaveData(uiobjectType);
        static_cast<CombatObjectSaveLoadManager*>(CombatObjectSharedSaveLoadManager::QInstance())->SetObject(uicombatObjectID & ~1ull, apCombatObject);
        apCombatObject->SaveGame(apSaveGameBuffer);
    }
    else
    {
        apSaveGameBuffer->SaveData(uicombatObjectID);
    }
}
}   // namespace f4m_14108bd10

// @f4 0x14108be30
// CombatObjectT<CombatFormObject,CombatObjectSaveLoadManager,BGSSaveFormBuffer,BGSLoadFormBuffer>::SaveGame   combatobject.cpp:20
namespace f4m_14108be40 {
// Does nothing (an empty override or callback).
void CombatObjectT_SaveGame()
{
}
}   // namespace f4m_14108be40

// @f4 0x14108be40
// CombatObjectT<CombatObject,CombatObjectSaveLoadManager,BGSSaveGameBuffer,BGSLoadGameBuffer>::SaveGame   combatobject.cpp:20
namespace f4m_14108be50 {
// Does nothing (an empty override or callback).
void CombatObjectT_SaveGame_2()
{
}
}   // namespace f4m_14108be50

// @f4 0x14108be50
// CombatObjectT<CombatSharedObject,CombatObjectSharedSaveLoadManager,BGSSaveGameBuffer,BGSLoadGameBuffer>::SaveGame   combatobject.cpp:20
namespace f4m_14108be60 {
// Does nothing (an empty override or callback).
void CombatObjectT_SaveGame_3()
{
}
}   // namespace f4m_14108be60

// @f4 0x14108be60
// CombatObjectT<CombatFormObject,CombatObjectSaveLoadManager,BGSSaveFormBuffer,BGSLoadFormBuffer>::SavePointer   combatobject.cpp:97
namespace f4m_14108be70 {
// src: PC_PDB_2019 0x14108be70 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method and parameter names, template arguments, bases, slots, layouts, the save
// helpers' layering)

class BGSLoadFormBuffer;

// src: PDB 1.10.155 (member)
class BGSSaveLoadBuffer
{
public:
    char* pBuffer;
};

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, the SaveData overloads used here
// and SaveSimpleData, with their parameters); SaveData writes a value of its own size directly and hands any other
// size to SaveDataEndian, and SaveSimpleData grows the buffer when needed, as the game's own copies of them do
// (SaveData for unsigned __int64 0x1400dc720 and for unsigned int 0x140043fe0, SaveSimpleData<unsigned __int64>
// 0x1400d0030 and <unsigned int> 0x140041a70)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const unsigned __int64* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(unsigned __int64))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(unsigned __int64), aiUnusuedMetaDataArg);
    }
    void SaveData(const unsigned int* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(unsigned int))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(unsigned int), aiUnusuedMetaDataArg);
    }

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int newPosition = iBufferPosition + sizeof(T);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = newPosition;
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PDB 1.10.155 (base)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};

// src: PDB 1.10.155 (the virtual destructor, DeleteThis, GetObjectType, SaveGame and LoadGame in slots 0 to 4; the
// size, 0x10)
class CombatObjectBase
{
public:
    virtual ~CombatObjectBase();
    virtual void DeleteThis();
    virtual unsigned int GetObjectType() const = 0;

private:
    uint8_t unknown008[0x8];
};

class CombatFormObject;
class CombatObjectSaveLoadManager;

template <class Object, class SaveLoadManager, class SaveBuffer, class LoadBuffer>
class CombatObjectT;

// src: PDB 1.10.155 (base, SaveGame and LoadGame, SavePointer)
template <>
class CombatObjectT<CombatFormObject, CombatObjectSaveLoadManager, BGSSaveFormBuffer, BGSLoadFormBuffer>
    : public CombatObjectBase
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const = 0;
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer) = 0;

    static void SavePointer(BGSSaveFormBuffer* apSaveGameBuffer, CombatFormObject* apCombatObject);
};

// src: PDB 1.10.155 (base)
class CombatFormObject
    : public CombatObjectT<CombatFormObject, CombatObjectSaveLoadManager, BGSSaveFormBuffer, BGSLoadFormBuffer>
{
};

// Saves the object as its id (its address), then, for an object, its type, so a load can find or build it. The
// metadata argument is unused by these writes and the game's code shows no value for it: written 0.
void CombatObjectT<CombatFormObject, CombatObjectSaveLoadManager, BGSSaveFormBuffer, BGSLoadFormBuffer>::SavePointer(
    BGSSaveFormBuffer* apSaveGameBuffer, CombatFormObject* apCombatObject)
{
    unsigned __int64 uicombatObjectID = reinterpret_cast<unsigned __int64>(apCombatObject);
    apSaveGameBuffer->SaveData(&uicombatObjectID, sizeof(uicombatObjectID), 0);
    if (uicombatObjectID != 0)
    {
        unsigned int uiobjectType = apCombatObject->GetObjectType();
        apSaveGameBuffer->SaveData(&uiobjectType, sizeof(uiobjectType), 0);
    }
}
}   // namespace f4m_14108be70

// @f4 0x14108bef0
// CombatObjectT<CombatObject,CombatObjectSaveLoadManager,BGSSaveGameBuffer,BGSLoadGameBuffer>::SavePointer   combatobject.cpp:97
namespace f4m_14108bf00 {
// src: PC_PDB_2019 0x14108bf00 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method and parameter names, template arguments, bases, slots, layouts, the save
// helpers' layering)

class BGSLoadGameBuffer;

// src: PDB 1.10.155 (member)
class BGSSaveLoadBuffer
{
public:
    char* pBuffer;
};

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, the SaveData overloads used here
// and SaveSimpleData, with their parameters); SaveData writes a value of its own size directly and hands any other
// size to SaveDataEndian, and SaveSimpleData grows the buffer when needed, as the game's own copies of them do
// (SaveData for unsigned __int64 0x1400dc720 and for unsigned int 0x140043fe0, SaveSimpleData<unsigned __int64>
// 0x1400d0030 and <unsigned int> 0x140041a70)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const unsigned __int64* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(unsigned __int64))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(unsigned __int64), aiUnusuedMetaDataArg);
    }
    void SaveData(const unsigned int* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(unsigned int))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(unsigned int), aiUnusuedMetaDataArg);
    }

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int newPosition = iBufferPosition + sizeof(T);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = newPosition;
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PDB 1.10.155 (the virtual destructor, DeleteThis, GetObjectType, SaveGame and LoadGame in slots 0 to 4; the
// size, 0x10)
class CombatObjectBase
{
public:
    virtual ~CombatObjectBase();
    virtual void DeleteThis();
    virtual unsigned int GetObjectType() const = 0;

private:
    uint8_t unknown008[0x8];
};

class CombatObject;
class CombatObjectSaveLoadManager;

template <class Object, class SaveLoadManager, class SaveBuffer, class LoadBuffer>
class CombatObjectT;

// src: PDB 1.10.155 (base, SaveGame and LoadGame, SavePointer)
template <>
class CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>
    : public CombatObjectBase
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const = 0;
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer) = 0;

    static void SavePointer(BGSSaveGameBuffer* apSaveGameBuffer, CombatObject* apCombatObject);
};

// src: PDB 1.10.155 (base)
class CombatObject
    : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>
{
};

// Saves the object as its id (its address), then, for an object, its type, so a load can find or build it. The
// metadata argument is unused by these writes and the game's code shows no value for it: written 0.
void CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::SavePointer(
    BGSSaveGameBuffer* apSaveGameBuffer, CombatObject* apCombatObject)
{
    unsigned __int64 uicombatObjectID = reinterpret_cast<unsigned __int64>(apCombatObject);
    apSaveGameBuffer->SaveData(&uicombatObjectID, sizeof(uicombatObjectID), 0);
    if (uicombatObjectID != 0)
    {
        unsigned int uiobjectType = apCombatObject->GetObjectType();
        apSaveGameBuffer->SaveData(&uiobjectType, sizeof(uiobjectType), 0);
    }
}
}   // namespace f4m_14108bf00

// @f4 0x14108bf80
// CombatObjectT<CombatSharedObject,CombatObjectSharedSaveLoadManager,BGSSaveGameBuffer,BGSLoadGameBuffer>::SavePointer   combatobject.cpp:97
namespace f4m_14108bf90 {
// src: PC_PDB_2019 0x14108bf90 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method and parameter names, template arguments, bases, slots, layouts, the save
// helpers' layering)

class BGSLoadGameBuffer;

// src: PDB 1.10.155 (member)
class BGSSaveLoadBuffer
{
public:
    char* pBuffer;
};

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, the SaveData overloads used here
// and SaveSimpleData, with their parameters); SaveData writes a value of its own size directly and hands any other
// size to SaveDataEndian, and SaveSimpleData grows the buffer when needed, as the game's own copies of them do
// (SaveData for unsigned __int64 0x1400dc720 and for unsigned int 0x140043fe0, SaveSimpleData<unsigned __int64>
// 0x1400d0030 and <unsigned int> 0x140041a70)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const unsigned __int64* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(unsigned __int64))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(unsigned __int64), aiUnusuedMetaDataArg);
    }
    void SaveData(const unsigned int* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(unsigned int))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(unsigned int), aiUnusuedMetaDataArg);
    }

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int newPosition = iBufferPosition + sizeof(T);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = newPosition;
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PDB 1.10.155 (the virtual destructor, DeleteThis, GetObjectType, SaveGame and LoadGame in slots 0 to 4; the
// size, 0x10)
class CombatObjectBase
{
public:
    virtual ~CombatObjectBase();
    virtual void DeleteThis();
    virtual unsigned int GetObjectType() const = 0;

private:
    uint8_t unknown008[0x8];
};

class CombatSharedObject;
class CombatObjectSharedSaveLoadManager;

template <class Object, class SaveLoadManager, class SaveBuffer, class LoadBuffer>
class CombatObjectT;

// src: PDB 1.10.155 (base, SaveGame and LoadGame, SavePointer)
template <>
class CombatObjectT<CombatSharedObject, CombatObjectSharedSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>
    : public CombatObjectBase
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const = 0;
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer) = 0;

    static void SavePointer(BGSSaveGameBuffer* apSaveGameBuffer, CombatSharedObject* apCombatObject);
};

// src: PDB 1.10.155 (base)
class CombatSharedObject
    : public CombatObjectT<CombatSharedObject, CombatObjectSharedSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>
{
};

// Saves the object as its id (its address), then, for an object, its type, so a load can find or build it. The
// metadata argument is unused by these writes and the game's code shows no value for it: written 0.
void CombatObjectT<CombatSharedObject, CombatObjectSharedSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::SavePointer(
    BGSSaveGameBuffer* apSaveGameBuffer, CombatSharedObject* apCombatObject)
{
    unsigned __int64 uicombatObjectID = reinterpret_cast<unsigned __int64>(apCombatObject);
    apSaveGameBuffer->SaveData(&uicombatObjectID, sizeof(uicombatObjectID), 0);
    if (uicombatObjectID != 0)
    {
        unsigned int uiobjectType = apCombatObject->GetObjectType();
        apSaveGameBuffer->SaveData(&uiobjectType, sizeof(uiobjectType), 0);
    }
}
}   // namespace f4m_14108bf90

// @f4 0x14108c020
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,NiPointer<CombatObjectBase>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator   bstscattertable.h:370
namespace f4m_14108c030 {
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

extern HashEntry* BSTScatterTableKernel_GetNewEntry(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_2(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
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
}   // namespace f4m_14108c030

// @f4 0x14108c170
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,NiPointer<CombatObjectBase>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<B   bstscattertable.h:1077
namespace f4m_14108c180 {
struct HashMap_14108c180
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_14108c180* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_14108c180* map);

void BSTScatterTableBase_SetAtImpl_2(HashMap_14108c180* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_14108c180

// @f4 0x14108c200
// CombatObjectSaveLoadManager::SetObject   combatobject.h:79
namespace f4m_14108c210 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    virtual void vf0() throw();
    virtual void vf1();
    int m8;
};

struct Object2
{
    uint8_t pad0[0x8];
    unsigned char m8;
};

struct Object3
{
    uint8_t pad0[0x20];
    void* m20;
};

unsigned char BSTScatterTableKernel_SetAt(Object3*, void*, int, void*, void*, void*);
void BSTScatterTableBase_Rehash(Object3*);
void BSCRC32_GenerateCRC_2(void*, void*, int);

void CombatObjectSaveLoadManager_SetObject(Object2* apArg1, void* apArg2, Object* apArg3)
{
    void* tmp;
    int tmp2;
    int8_t tmp3;
    tmp = apArg3;
    if (0 != apArg3)
    {
        _InterlockedIncrement((long*)&apArg3->m8);
    }
    Object3* sub = (Object3*)&apArg1->m8;
    BSCRC32_GenerateCRC_2(&tmp2, apArg2, 0);
    int value2 = tmp2;
    if ((BSTScatterTableKernel_SetAt(sub, (&sub->m20)[0], tmp2, &apArg2, &tmp, &tmp3)) == 0)
    {
        do
        {
            BSTScatterTableBase_Rehash(sub);
        } while ((BSTScatterTableKernel_SetAt(sub, sub->m20, value2, &apArg2, &tmp, &tmp3)) == 0);
    }
    if (0 != apArg3)
    {
        if (_InterlockedDecrement((long*)&apArg3->m8) == 0)
        {
            apArg3->vf1();
        }
    }
}
}   // namespace f4m_14108c210
