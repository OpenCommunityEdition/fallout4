#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <string.h>
#include <new>
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x140266ae0
// BSCRC32::CRC<TESObjectCELL *>   bscrc32.h:107
namespace f4m_140266af0 {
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
}   // namespace f4m_140266af0

// @f4 0x140266b00
// BSCRC32::CRC<TESObjectCELL *>   bscrc32.h:96
namespace f4m_140266b10 {
void BSCRC32_GenerateCRC(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_2(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC(&value, *source, scale);
    return value;
}
}   // namespace f4m_140266b10

// @f4 0x140266b40
// BSTScatterTableKernel<BSTScatterTableTraits<TESObjectCELL *,NiPointer<NVFlex::DebrisNode>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESObjectCELL *>,BSTScatterTableHeapAllocator   bstscattertable.h:342
namespace f4m_140266b50 {
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;
};

struct RefPtr_140266b50
{
    NiRefObject* object;

    RefPtr_140266b50& operator=(NiRefObject* rhs)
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

    bool Get(HashEntry* entries, unsigned int hash, const unsigned __int64* key, RefPtr_140266b50& out);
};

bool HashTable::Get(HashEntry* entries, unsigned int hash, const unsigned __int64* key, RefPtr_140266b50& out)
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
}   // namespace f4m_140266b50

// @f4 0x140266be0
// BSTScatterTableBase<BSTScatterTableTraits<TESObjectCELL *,NiPointer<NVFlex::DebrisNode>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESObjectCELL *>,BSTScatterTableHeapAllocator<B   bstscattertable.h:962
namespace f4m_140266bf0 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager*, uint32_t*) throw();

class SharedObject {
public:
    virtual void Slot0();
    virtual void DeleteThis();
    volatile long refCount;
};

struct Entry {
    void* key;
    SharedObject* shared;
    void* data;
};

typedef void (*EntryCallback)(Entry*, SharedObject**);

class EntryTable {
public:
    void BSTScatterTableBase_KillTable(EntryCallback callback, bool freeMemory);

    uint32_t pad0;
    uint32_t count;
    uint32_t used;
    uint32_t used2;
    char pad10[0x10];
    Entry* entries;
};

void EntryTable::BSTScatterTableBase_KillTable(EntryCallback callback, bool freeMemory)
{
    Entry* e = entries;
    if (e) {
        uint32_t i = count;
        if (i) {
            do {
                --i;
                if (e->data != 0) {
                    callback(e, &e->shared);
                    SharedObject* s = e->shared;
                    e->data = 0;
                    if (s && AtomicDecrement(&s->refCount) == 0)
                        s->DeleteThis();
                }
                ++e;
            } while (i != 0);
        }
        if (freeMemory) {
            Entry* block = entries;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(block, false);
            count = 0;
            entries = 0;
        }
    } else {
        count = 0;
    }
    uint32_t c = count;
    used = c;
    used2 = c;
}
}   // namespace f4m_140266bf0

// @f4 0x140267220
// BSTScatterTableBase<BSTScatterTableTraits<TESObjectCELL *,NiPointer<NVFlex::DebrisNode>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESObjectCELL *>,BSTScatterTableHeapAllocator<B   bstscattertable.h:1024
namespace f4m_140267230 {
// addr: 0x140364e60
// src: reasoned from PC_PDB_2019 0x140364e60 (BSTScatterTableBase destructor, BSGeometry to NiPointer of BSFadeNode)

// src: reasoned from PC_PDB_2019 0x140364e60
class RefObj_140364e60
{
public:
    virtual ~RefObj_140364e60();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

// src: reasoned from PC_PDB_2019 0x140364e60
struct Entry_140364e60
{
    void* key;
    RefObj_140364e60* value;
    Entry_140364e60* pNext;
};

// src: reasoned from PC_PDB_2019 0x140364e60
struct Table_140364e60
{
    unsigned int m_unk00;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    unsigned long long m_unk10;
    unsigned long long m_unk18;
    Entry_140364e60* pTable;
};

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
void BSTScatterTableKernel_NoOpFunctor(Entry_140364e60* apEntry, RefObj_140364e60** apValue);
void MemoryManager_UpdateInitState(char* apBuffer, unsigned int* apFence);
void MemoryManager_Deallocate(char* apMgr, void* apMemory, bool abAligned);

// src: reasoned from PC_PDB_2019 0x140364e60
void BSTScatterTableBase_dtor(Table_140364e60* apThis)
{
    if (apThis->pTable)
    {
        Entry_140364e60* pEntry = apThis->pTable;
        for (unsigned int i = apThis->uiSize; i; )
        {
            --i;
            if (pEntry->pNext)
            {
                BSTScatterTableKernel_NoOpFunctor(pEntry, &pEntry->value);
                RefObj_140364e60* pObj = pEntry->value;
                pEntry->pNext = 0;
                if (pObj)
                {
                    long count = _InterlockedDecrement(&pObj->m_uiRefCount);
                    if (count == 0)
                        pObj->DeleteThis();
                }
            }
            ++pEntry;
        }
        pEntry = apThis->pTable;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, pEntry, false);
        apThis->uiSize = 0;
        apThis->uiFree = 0;
        apThis->pTable = 0;
        apThis->uiLastFree = 0;
    }
    else
    {
        apThis->uiSize = 0;
        apThis->uiFree = 0;
        apThis->uiLastFree = 0;
    }
}
}   // namespace f4m_140267230

// @f4 0x140267440
// BSTScatterTableEntry<TESObjectCELL *,NiPointer<NVFlex::DebrisNode>,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140267450 {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

void MemoryManager_UpdateInitState(unsigned char* cbuffer, unsigned* initFence);
void MemoryManager_Deallocate(unsigned char* cbuffer, void* block, bool aligned);

class TESObjectCELL;

namespace NVFlex {
struct DebrisNode {
    virtual void dtr_NiRefObject(); // vtable slot 0
    virtual void DeleteThis();      // vtable slot 1
    volatile long m_uiRefCount;     // offset 8
};
} // namespace NVFlex

template <class T>
struct NiPointer {
    T* m_pObject;
};

template <class TKey, class TValue>
struct BSTScatterTableDefaultKVStorage {
    TKey Key;
    TValue Value;
};

template <class TKey, class TValue, template <class, class> class TStorage>
struct BSTScatterTableEntry : TStorage<TKey, TValue> {
    BSTScatterTableEntry* pNext;
};

typedef NiPointer<NVFlex::DebrisNode> DebrisNodePointer;
typedef BSTScatterTableDefaultKVStorage<TESObjectCELL*, DebrisNodePointer> DebrisNodeStorage;
typedef BSTScatterTableEntry<TESObjectCELL*, DebrisNodePointer, BSTScatterTableDefaultKVStorage> DebrisNodeEntry;

// BSTScatterTableEntry<TESObjectCELL *,NiPointer<NVFlex::DebrisNode>,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'  // src: PDB 1.10.155
DebrisNodeEntry* BSTScatterTableEntry_scalar_deleting_destructor(DebrisNodeEntry* entry, int flags)
{
    entry->pNext = nullptr;

    NVFlex::DebrisNode* object = entry->Value.m_pObject;
    if (object != nullptr && _InterlockedDecrement(&object->m_uiRefCount) == 0)
        object->DeleteThis();

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, entry, false);
    }

    return entry;
}
}   // namespace f4m_140267450

// @f4 0x140267520
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectCELL *,NiPointer<NVFlex::DebrisNode>,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140267530 {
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

// BSTScatterTableEntry<TESObjectCELL*, NiPointer<NVFlex::DebrisNode>>: one slot of the hash table.
struct TESObjectCELLNiPointerNVFlex_DebrisNodeEntry {
    void* key;
    void* value;
    TESObjectCELLNiPointerNVFlex_DebrisNodeEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectCELL*, NiPointer<NVFlex::DebrisNode>>>
struct TESObjectCELLNiPointerNVFlex_DebrisNodeEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate(uint32_t count);
};

// Allocates the entry block for count entries.
void* TESObjectCELLNiPointerNVFlex_DebrisNodeEntryAllocator::BSTScatterTableHeapAllocator_Allocate(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(TESObjectCELLNiPointerNVFlex_DebrisNodeEntry), 0, false);
}
}   // namespace f4m_140267530

// @f4 0x1402675a0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectCELL *,NiPointer<NVFlex::DebrisNode>,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_1402675b0 {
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
}   // namespace f4m_1402675b0

// @f4 0x140267640
// BSTHashMapBase<BSTHashMapTraits<TESObjectCELL *,NiPointer<NVFlex::DebrisNode>,BSTDefaultScatterTable<TESObjectCELL *,NiPointer<NVFlex::DebrisNode> > > >::GetAt   bsthashmap.h:211
namespace f4m_140267650 {
struct HashTable;

void BSCRC32_GenerateCRC(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool BSTScatterTableKernel_GetAt(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(hash, key, 0);
        return BSTScatterTableKernel_GetAt(this, entries, hash, key, value);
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
}   // namespace f4m_140267650

// @f4 0x1402676a0
// BSTScatterTableKernel<BSTScatterTableTraits<TESObjectCELL *,NiPointer<NVFlex::DebrisNode>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESObjectCELL *>,BSTScatterTableHeapAllocator   bstscattertable.h:301
namespace f4m_1402676b0 {
struct Entry_1402676b0
{
    uint64_t key;                     // 0x00
    void* value;                      // 0x08
    Entry_1402676b0* next;            // 0x10: null when the slot is empty
};

struct Table_1402676b0
{
    uint32_t pad00;
    uint32_t capacity;                // 0x04
    char pad08[0x8];
    Entry_1402676b0* sentinel;        // 0x10
};

// Finds the entry for the key in the hashed bucket chain, or null.
Entry_1402676b0* BSTScatterTableKernel_GetAt_2(Table_1402676b0* table, Entry_1402676b0* entries, uint32_t hash, const uint64_t* key)
{
    Entry_1402676b0* result = 0;
    if (entries)
    {
        Entry_1402676b0* entry = &entries[hash & (table->capacity - 1)];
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
}   // namespace f4m_1402676b0

// @f4 0x140267700
// BSTScatterTableBase<BSTScatterTableTraits<TESObjectCELL *,NiPointer<NVFlex::DebrisNode>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESObjectCELL *>,BSTScatterTableHeapAllocator<B   bstscattertable.h:1133
namespace f4m_140267710 {
struct MapEntry;
struct MapValue;

// Checksum of a 64-bit key.
void BSCRC32_GenerateCRC(uint32_t* checksum, uint64_t key, uint32_t seed);

// Hash map keyed by 64-bit values.
struct KeyedMap
{
    uint64_t reserved00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t growth;
    uint32_t reserved14;
    MapEntry* sentinel;
    MapEntry* entries;

    bool BSTScatterTableKernel_GetAt(MapEntry* table, uint32_t hash, const uint64_t& key, MapValue* value);
    bool BSTScatterTableBase_GetAtImpl(const uint64_t& key, MapValue* value);
};

// Inserts or replaces the value stored under key.
bool KeyedMap::BSTScatterTableBase_GetAtImpl(const uint64_t& key, MapValue* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return BSTScatterTableKernel_GetAt(entries, hash, key, value);
}
}   // namespace f4m_140267710

// @f4 0x140267760
// BSTScatterTableKernel<BSTScatterTableTraits<TESObjectCELL *,NiPointer<NVFlex::DebrisNode>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESObjectCELL *>,BSTScatterTableHeapAllocator   bstscattertable.h:236
namespace f4m_140267770 {
// BSTScatterTableEntry<TESObjectCELL*, NiPointer<NVFlex::DebrisNode>>: one slot of the hash table.
struct TESObjectCELLNiPointerNVFlex_DebrisNodeEntry {
    void* key;
    void* value;
    TESObjectCELLNiPointerNVFlex_DebrisNodeEntry* next;
};

// BSTScatterTableKernel for keys TESObjectCELL* and values NiPointer<NVFlex::DebrisNode>: the counts of a hash table.
struct TESObjectCELLNiPointerNVFlex_DebrisNodeEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    TESObjectCELLNiPointerNVFlex_DebrisNodeEntry* BSTScatterTableKernel_GetNewEntry(TESObjectCELLNiPointerNVFlex_DebrisNodeEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
TESObjectCELLNiPointerNVFlex_DebrisNodeEntry* TESObjectCELLNiPointerNVFlex_DebrisNodeEntryKernel::BSTScatterTableKernel_GetNewEntry(TESObjectCELLNiPointerNVFlex_DebrisNodeEntry* entries)
{
    TESObjectCELLNiPointerNVFlex_DebrisNodeEntry* entry = nullptr;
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
}   // namespace f4m_140267770

// @f4 0x1402677c0
// BSTScatterTableDefaultHashPolicy<TESObjectCELL *>::Hash   bstscattertable.h:1634
namespace f4m_1402677d0 {
void BSCRC32_GenerateCRC(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t BSTScatterTableDefaultHashPolicy_Hash(void* unused, const uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_1402677d0

// @f4 0x140267850
// BSTScatterTableKernel<BSTScatterTableTraits<TESObjectCELL *,NiPointer<NVFlex::DebrisNode>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESObjectCELL *>,BSTScatterTableHeapAllocator   bstscattertable.h:148
namespace f4m_140267860 {
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_140267860

// @f4 0x140267860
// BSTScatterTableDefaultKVStorage<TESObjectCELL *,NiPointer<NVFlex::DebrisNode> >::QKey   bstscattertable.h:1615
namespace f4m_140267870 {
void* BSTScatterTableDefaultKVStorage_QKey(void* value)
{
    return value;
}
}   // namespace f4m_140267870

// @f4 0x140267870
// BSTScatterTableEntry<TESObjectCELL *,NiPointer<NVFlex::DebrisNode>,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_140267880 {
void* BSTScatterTableEntry_QKey(void* value)
{
    return value;
}
}   // namespace f4m_140267880

// @f4 0x140267880
// BSTScatterTableKernel<BSTScatterTableTraits<TESObjectCELL *,NiPointer<NVFlex::DebrisNode>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESObjectCELL *>,BSTScatterTableHeapAllocator   bstscattertable.h:163
namespace f4m_140267890 {
// src: reasoned name

extern unsigned char DAT_1436de2b8[];

void* BSTScatterTableKernel_QTerminatorAddr()
{
    return DAT_1436de2b8;
}
}   // namespace f4m_140267890

// @f4 0x140267890
// BSTScatterTableDefaultKVStorage<TESObjectCELL *,NiPointer<NVFlex::DebrisNode> >::QValue   bstscattertable.h:1616
namespace f4m_1402678a0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1402678a0

// @f4 0x1402678a0
// BSTScatterTableEntry<TESObjectCELL *,NiPointer<NVFlex::DebrisNode>,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_1402678b0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1402678b0

// @f4 0x1402678b0
// BSTScatterTableBase<BSTScatterTableTraits<TESObjectCELL *,NiPointer<NVFlex::DebrisNode>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESObjectCELL *>,BSTScatterTableHeapAllocator<B   bstscattertable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_1402678c0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_2(unsigned char* table, void* entries, uint32_t hash, const void* item);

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
                BSTScatterTableKernel_SetAt_2(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_1402678c0
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1402679f0
// BSTScatterTableKernel<BSTScatterTableTraits<TESObjectCELL *,NiPointer<NVFlex::DebrisNode>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESObjectCELL *>,BSTScatterTableHeapAllocator   bstscattertable.h:370
namespace f4m_140267a00 {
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
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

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
}   // namespace f4m_140267a00

// @f4 0x140267b40
// BSTScatterTableBase<BSTScatterTableTraits<TESObjectCELL *,NiPointer<NVFlex::DebrisNode>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESObjectCELL *>,BSTScatterTableHeapAllocator<B   bstscattertable.h:1077
namespace f4m_140267b50 {
struct HashMap_140267b50
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_140267b50* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_140267b50* map);

void BSTScatterTableBase_SetAtImpl_2(HashMap_140267b50* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_140267b50
