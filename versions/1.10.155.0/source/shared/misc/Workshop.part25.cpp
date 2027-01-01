#include "f4_common.h"
#include <intrin.h>
#include <emmintrin.h>
#include <string.h>

// @f4 0x140243310
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSet<PowerUtils::GridConnection,BSTScatterTableDefaultHashPolicy> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned   bstscattertable.h:301
namespace f4m_140243320 {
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

    TableEntry* BSTScatterTableKernel_GetAt(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt(TableEntry* table, uint32_t hash, const uint32_t& key) const {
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
}   // namespace f4m_140243320

// @f4 0x140243370
// BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR *,BSTArray<BSTTuple3<TESObjectREFR *,float,unsigned int>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPo   bstscattertable.h:301
namespace f4m_140243380 {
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

    TableEntry* BSTScatterTableKernel_GetAt_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_2(TableEntry* table, uint32_t hash, const uint64_t& key) const {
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
}   // namespace f4m_140243380

// @f4 0x140243440
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSet<PowerUtils::GridConnection,BSTScatterTableDefaultHashPolicy> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned i   bstscattertable.h:1133
namespace f4m_140243450 {
void BSCRC32_GenerateCRC(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMapEntry_140243450
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HashMapEntry_140243450* next;
};

struct HashMap_140243450
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry_140243450* sentinel;
    uint64_t unk18;
    HashMapEntry_140243450* entries;
};

bool BSTScatterTableBase_GetAtImpl(const HashMap_140243450* a_map, const uint32_t& a_key, void*& a_value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, a_key, 0);

    const HashMapEntry_140243450* found = 0;
    if (a_map->entries) {
        const HashMapEntry_140243450* entry = &a_map->entries[hash & (a_map->capacity - 1)];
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
}   // namespace f4m_140243450

// @f4 0x1402434d0
// BSTScatterTableBase<BSTScatterTableTraits<TESObjectREFR *,BSTArray<BSTTuple3<TESObjectREFR *,float,unsigned int>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPoli   bstscattertable.h:1133
namespace f4m_1402434e0 {
void BSCRC32_GenerateCRC_2(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool BSTScatterTableBase_GetAtImpl_2(HashTable *table, const void **key, uint64_t *out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *out = found->value;

    return result;
}
}   // namespace f4m_1402434e0

// @f4 0x140243570
// BSTScatterTableBase<BSTScatterTableTraits<PowerUtils::GridConnection,PowerUtils::GridConnection,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<PowerUtils::GridConnection>,BSTScatterTableHeapAll   bstscattertable.h:1133
namespace f4m_140243580 {
void BSCRC32_GenerateCRC_2(uint32_t*,const void*,uint32_t);

struct PairKey_140243580 {
    uint32_t first;     
    uint32_t second;    
};

struct PairEntry_140243580 {
    uint32_t first;     
    uint32_t second;    
    PairEntry_140243580 *next;    
};

struct PairTable_140243580 {
    uint32_t unk000;    
    uint32_t mask;      
    uint64_t unk008;    
    PairEntry_140243580 *end;     
    uint64_t unk018;    
    PairEntry_140243580 *buckets; 
};

bool BSTScatterTableBase_GetAtImpl_3(PairTable_140243580 *table, PairKey_140243580 *key, uint64_t *out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, (const void*)(*(uint64_t *)key), 0);

    PairEntry_140243580 *found = 0;
    PairEntry_140243580 *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (uint64_t)(table->mask - 1) & (uint64_t)hash;
        PairEntry_140243580 *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->first == key->first && entry->second == key->second) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *out = *(uint64_t *)found;

    return result;
}
}   // namespace f4m_140243580

// @f4 0x140243680
// PowerUtils::PowerGrid::GetConditionalCapacity   workshop.cpp:3173
namespace f4m_140243690 {
extern unsigned int DAT_1438cce00;
extern char DAT_1438cc980[];
extern char DAT_142c66808[];

void MemoryManager_UpdateInitState(char* buffer, unsigned int* fence);
void* MemoryManager_Allocate(void* heap, int size, int align, int flags);
void* BSTScatterTableBase_ForEachImpl(void* map, void* ppFunc);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

struct Capture
{
    const void* arGenerator;
    float* capacity;
};

struct FuncImpl
{
    void* vtable;
    Capture capture;
};

struct FuncVt
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void destroy(bool del);
};

struct FuncClass
{
    void* storage[3];
    FuncVt* impl;
};

float PowerUtils_PowerGrid_GetConditionalCapacity(void* self, const void* arGenerator)
{
    float capacity = 0.0f;
    Capture capture;
    capture.arGenerator = arGenerator;
    capture.capacity = &capacity;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

    FuncImpl* impl = (FuncImpl*)MemoryManager_Allocate(DAT_1438cc980, 0x20, 0, 0);
    if ((&impl)[0] == nullptr)
    {
        std::_Xbad_alloc();
        __debugbreak();
    }

    ((void**)impl)[0] = (void*)DAT_142c66808;
    impl->capture = capture;

    FuncClass fn;
    fn.impl = (FuncVt*)impl;
    FuncClass* pfn = &fn;
    BSTScatterTableBase_ForEachImpl((uint8_t*)self + 8, &pfn);

    if (fn.impl != nullptr)
        fn.impl->destroy((void*)fn.impl != (void*)&fn);

    return capacity;
}
}   // namespace f4m_140243690

// @f4 0x140243770
// TESObjectREFR::GetCount   tesobjectrefr.h:1917
namespace f4m_140243780 {
int16_t ExtraDataList_GetCount(void* object);

// Reasoned: ExtraDataList_GetCount of the object at 0x100, widened.
struct FUN_140243780_Owner
{
    int32_t TESObjectREFR_GetCount() const;

    uint8_t unk000[0x100];
    void*   object; // 0x100
};

int32_t FUN_140243780_Owner::TESObjectREFR_GetCount() const
{
    return ExtraDataList_GetCount(object);
}
}   // namespace f4m_140243780

// @f4 0x1402437f0
// BSTSetBase<BSTSetTraits<PowerUtils::GridConnection,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::GetIsElement   bstset.h:68
namespace f4m_140243800 {
// src: PC_PDB_2019 0x140243800
// Shared/misc/Workshop.cpp

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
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
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, rValue); }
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
    bool GetValueImpl(const key_type& kKey, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, typename Traits::hash_policy()(kKey));
        if (pEntry)
        {
            rValue = pEntry->kValue;
            return true;
        }
        return false;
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

namespace PowerUtils
{
    struct GridConnection
    {
        bool operator==(const GridConnection& kOther) const
        {
            return uiConnection == kOther.uiConnection && uiConnector == kOther.uiConnector;
        }

        unsigned int uiConnection;
        unsigned int uiConnector;
    };
}

template <>
struct BSTScatterTableDefaultHashPolicy<PowerUtils::GridConnection>
{
    unsigned int operator()(const PowerUtils::GridConnection& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, *reinterpret_cast<const unsigned __int64*>(&kKey), 0);
        return uiHash;
    }
};

template <class Key>
struct BSTSetEntry
{
    Key kKey;
    BSTSetEntry* pNext;
};

template <class Key, template <class> class HashPolicy, template <class> class Allocator>
struct BSTSetTraits
{
    typedef Key key_type;
    typedef Key value_type;
    typedef BSTSetEntry<Key> entry_type;
    typedef HashPolicy<Key> hash_policy;
};

struct BSTSetKeyValuePolicy
{
};

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Traits>
class BSTSetBase : public Traits, public BSTSetKeyValuePolicy, public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::key_type key_type;

    bool GetIsElement(const key_type& arElem) const;
};

template <class Traits>
bool BSTSetBase<Traits>::GetIsElement(const key_type& arElem) const
{
    return this->FindImpl(arElem, typename Traits::hash_policy()(arElem)) ? true : false;
}

template bool BSTSetBase<BSTSetTraits<PowerUtils::GridConnection, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator> >::GetIsElement(
    const PowerUtils::GridConnection& arElem) const;
}   // namespace f4m_140243800

// @f4 0x1402438a0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSet<PowerUtils::GridConnection,BSTScatterTableDefaultHashPolicy> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned   bstscattertable.h:236
namespace f4m_1402438b0 {
// BSTScatterTableEntry<uint, BSTSet<PowerUtils::GridConnection,BSTScatterTableDefaultHashPolicy>*>: one slot of the hash table.
struct UintBSTSetPowerUtils_GridConnectionBSTScatterTableDefaultHashPolicyEntry {
    uint32_t key;
    void* value;
    UintBSTSetPowerUtils_GridConnectionBSTScatterTableDefaultHashPolicyEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSTSet<PowerUtils::GridConnection,BSTScatterTableDefaultHashPolicy>*: the counts of a hash table.
struct UintBSTSetPowerUtils_GridConnectionBSTScatterTableDefaultHashPolicyEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSTSetPowerUtils_GridConnectionBSTScatterTableDefaultHashPolicyEntry* BSTScatterTableKernel_GetNewEntry(UintBSTSetPowerUtils_GridConnectionBSTScatterTableDefaultHashPolicyEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSTSetPowerUtils_GridConnectionBSTScatterTableDefaultHashPolicyEntry* UintBSTSetPowerUtils_GridConnectionBSTScatterTableDefaultHashPolicyEntryKernel::BSTScatterTableKernel_GetNewEntry(UintBSTSetPowerUtils_GridConnectionBSTScatterTableDefaultHashPolicyEntry* entries)
{
    UintBSTSetPowerUtils_GridConnectionBSTScatterTableDefaultHashPolicyEntry* entry = nullptr;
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
}   // namespace f4m_1402438b0

// @f4 0x140243900
// BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR *,BSTArray<BSTTuple3<TESObjectREFR *,float,unsigned int>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPo   bstscattertable.h:236
namespace f4m_140243910 {
// BSTScatterTableEntry<TESObjectREFR*, BSTArray<BSTTuple3<TESObjectREFR*,float,uint>,BSTArrayHeapAllocator>*>: one slot of the hash table.
struct TESObjectREFRBSTArrayBSTTuple3TESObjectREFRFloatUintBSTArrayHeapAllocatorEntry {
    void* key;
    void* value;
    TESObjectREFRBSTArrayBSTTuple3TESObjectREFRFloatUintBSTArrayHeapAllocatorEntry* next;
};

// BSTScatterTableKernel for keys TESObjectREFR* and values BSTArray<BSTTuple3<TESObjectREFR*,float,uint>,BSTArrayHeapAllocator>*: the counts of a hash table.
struct TESObjectREFRBSTArrayBSTTuple3TESObjectREFRFloatUintBSTArrayHeapAllocatorEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    TESObjectREFRBSTArrayBSTTuple3TESObjectREFRFloatUintBSTArrayHeapAllocatorEntry* BSTScatterTableKernel_GetNewEntry_2(TESObjectREFRBSTArrayBSTTuple3TESObjectREFRFloatUintBSTArrayHeapAllocatorEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
TESObjectREFRBSTArrayBSTTuple3TESObjectREFRFloatUintBSTArrayHeapAllocatorEntry* TESObjectREFRBSTArrayBSTTuple3TESObjectREFRFloatUintBSTArrayHeapAllocatorEntryKernel::BSTScatterTableKernel_GetNewEntry_2(TESObjectREFRBSTArrayBSTTuple3TESObjectREFRFloatUintBSTArrayHeapAllocatorEntry* entries)
{
    TESObjectREFRBSTArrayBSTTuple3TESObjectREFRFloatUintBSTArrayHeapAllocatorEntry* entry = nullptr;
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
}   // namespace f4m_140243910

// @f4 0x140243960
// BSTScatterTableKernel<BSTScatterTableTraits<PowerUtils::GridConnection,PowerUtils::GridConnection,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<PowerUtils::GridConnection>,BSTScatterTableHeapA   bstscattertable.h:236
namespace f4m_140243970 {
struct HashEntry_140243970
{
    uint64_t value;     // 00
    HashEntry_140243970* next;    // 08
};

struct HashTable_140243970
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_140243970* BSTScatterTableKernel_GetNewEntry_3(HashTable_140243970* table, HashEntry_140243970* entries)
{
    HashEntry_140243970* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_140243970* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_140243970

// @f4 0x1402439b0
// bhkCollisionFilter::GetNewSystemGroup   bhkcollisionfilter.h:289
namespace f4m_1402439c0 {
struct Counter_1402439c0
{
    unsigned __int64 field00, field08, field10;
    unsigned int field18;
    unsigned int next;
};

// src: reasoned - advances a sixteen-bit identifier, replacing wrapped zero with ten.
unsigned __int64 AdvanceIdentifier(Counter_1402439c0* counter)
{
    unsigned int next = static_cast<unsigned int>((counter->next + 1u) & 0xffffULL);
    if (next == 0)
        next = 10;
    counter->next = next;
    return next;
}
}   // namespace f4m_1402439c0

// @f4 0x1402439d0
// PowerUtils::GridAdjacencyMapNode::GetObjectReference   workshop.cpp:2112
namespace f4m_1402439e0 {
extern "C" void TESForm_GetFormByNumericID(int);

struct Self1402439e0 {
    int value;
};

void PowerUtils_GridAdjacencyMapNode_GetObjectReference(Self1402439e0* self)
{
    TESForm_GetFormByNumericID(self->value);
}
}   // namespace f4m_1402439e0

// @f4 0x1402439e0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSet<PowerUtils::GridConnection,BSTScatterTableDefaultHashPolicy> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned   bstscattertable.h:171
namespace f4m_1402439f0 {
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
}   // namespace f4m_1402439f0

// @f4 0x140243a00
// BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR *,BSTArray<BSTTuple3<TESObjectREFR *,float,unsigned int>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPo   bstscattertable.h:171
namespace f4m_140243a10 {
// addr: 0x140cd2190
// src: reasoned name

struct Node140cd2190 {
    char pad[0x10];
    void* field10;
};

Node140cd2190* BSTScatterTableKernel_GetOccupied_2(Node140cd2190* cur, Node140cd2190* end)
{
    auto keepGoing = [](Node140cd2190* c, Node140cd2190* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(cur, end))
        cur = (Node140cd2190*)((char*)cur + 0x18);
    return cur;
}
}   // namespace f4m_140243a10

// @f4 0x140243a20
// BSTScatterTableKernel<BSTScatterTableTraits<PowerUtils::GridConnection,PowerUtils::GridConnection,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<PowerUtils::GridConnection>,BSTScatterTableHeapA   bstscattertable.h:171
namespace f4m_140243a30 {
// BSTScatterTableKernel_GetOccupied_3: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry_140243a30 {
    uint64_t unk00;  // 00
    void*    value;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty_140243a30(const Entry_140243a30* a_it, const Entry_140243a30* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry_140243a30* BSTScatterTableKernel_GetOccupied_3(Entry_140243a30* a_begin, Entry_140243a30* a_end)
{
    while (IsEmpty_140243a30(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace f4m_140243a30

// @f4 0x140243a40
// TESObjectREFR::GetRelevantWaterType   tesobjectrefr.h:2050
namespace f4m_140243a50 {
struct Obj {
    char m_pad_0x0[0xf0];
    char* m_value;
};

void* TESObjectREFR_GetRelevantWaterType(Obj* self) { return self->m_value ? *(void**)(self->m_value + 0x10) : 0; }
}   // namespace f4m_140243a50

// @f4 0x140243a60
// NiAVObject::GetWorldBoundRadius   niavobject.h:111
namespace f4m_140243a70 {
struct Obj {
    char m_pad_0x0[0xbc];
    float m_value;
};

float NiAVObject_GetWorldBoundRadius(Obj* self) { return self->m_value; }
}   // namespace f4m_140243a70

// @f4 0x140243a70
// HK2NI   bhkconvert.h:237
namespace f4m_140243a80 {
extern "C" {
    extern __m128 DirectX_g_XMMask3;
}

struct FUN_140243a80_Struct {
    __m128 unk00;
    __m128 unk10;
    __m128 unk20;
};

extern "C" FUN_140243a80_Struct* HK2NI_f(FUN_140243a80_Struct* self, const __m128* src) {
    __m128 v0 = *src;
    v0 = _mm_and_ps(v0, DirectX_g_XMMask3);
    _mm_store_ps(reinterpret_cast<float*>(&self->unk00), v0);

    __m128 v1 = *(src + 1);
    v1 = _mm_and_ps(v1, DirectX_g_XMMask3);
    _mm_store_ps(reinterpret_cast<float*>(&self->unk10), v1);

    __m128 v2 = *(src + 2);
    v2 = _mm_and_ps(v2, DirectX_g_XMMask3);
    _mm_store_ps(reinterpret_cast<float*>(&self->unk20), v2);

    return self;
}
}   // namespace f4m_140243a80

// @f4 0x140243aa0
// HK2NI   bhkconvert.h:112
namespace f4m_140243ab0 {
// src: the lane masks the game reads (the x, y and z lane of a four-lane vector); they have no symbol-map name
extern __declspec(align(16)) const float DAT_142c62ef0[4];
extern __declspec(align(16)) const float DAT_142c62f00[4];
extern __declspec(align(16)) const float DAT_142c62f20[4];

struct Vector3_140243ab0
{
    float x;
    float y;
    float z;
};

// src: every lane of the masked value is or'ed into all four lanes
static inline __m128 HorizontalOr_140243ab0(__m128 value)
{
    __m128 shifted = _mm_shuffle_ps(value, value, 0x4e);
    value = _mm_or_ps(shifted, value);
    shifted = _mm_shuffle_ps(value, value, 0xb1);
    return _mm_or_ps(shifted, value);
}

// src: PC_PDB_2019 0x140243ab0 (no symbol-map name: reconstructed from the code)
Vector3_140243ab0* HK2NI_2(Vector3_140243ab0* result, const __m128* value)
{
    // src: the float constant the game loads (69.99125f)
    const __m128 scale = _mm_set_ss(69.99125f);

    __m128 x = _mm_and_ps(_mm_load_ps(DAT_142c62ef0), *value);
    x = HorizontalOr_140243ab0(x);
    x = _mm_mul_ss(x, scale);
    _mm_store_ss(&result->x, x);

    __m128 y = _mm_and_ps(_mm_load_ps(DAT_142c62f00), *value);
    y = HorizontalOr_140243ab0(y);
    y = _mm_mul_ss(y, scale);
    _mm_store_ss(&result->y, y);

    __m128 z = _mm_and_ps(_mm_load_ps(DAT_142c62f20), *value);
    z = HorizontalOr_140243ab0(z);
    z = _mm_mul_ss(z, scale);
    _mm_store_ss(&result->z, z);

    return result;
}
}   // namespace f4m_140243ab0

// @f4 0x140243b20
// HK2NI   bhkconvert.h:266
namespace f4m_140243b30 {
// addr: 0x140243b30
// src: reasoned name

// Keep-XYZ mask (0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0).
extern "C" const __m128i DirectX_g_XMMask3;

// Keep-W mask (0, 0, 0, 0xFFFFFFFF).
extern "C" const __m128i DirectX_g_XMMaskW;

// Translation scale vector (scale, scale, scale, 0.0f).
extern "C" __m128 vHk2BSScaleSC;

// Copies three rotation vectors with zeroed W and scales the translation XYZ while preserving destination W.
float* HK2NI_3(float* dst, const __m128* src)
{
    _mm_store_ps(dst + 0, _mm_and_ps(src[0], _mm_castsi128_ps(DirectX_g_XMMask3)));
    _mm_store_ps(dst + 4, _mm_and_ps(src[1], _mm_castsi128_ps(DirectX_g_XMMask3)));
    _mm_store_ps(dst + 8, _mm_and_ps(src[2], _mm_castsi128_ps(DirectX_g_XMMask3)));

    __m128 keepW = _mm_and_ps(_mm_load_ps(dst + 12), _mm_castsi128_ps(DirectX_g_XMMaskW));
    __m128 scaled = _mm_mul_ps(src[3], vHk2BSScaleSC);
    _mm_store_ps(dst + 12, _mm_castsi128_ps(_mm_or_si128(_mm_castps_si128(keepW), _mm_castps_si128(scaled))));
    return dst;
}
}   // namespace f4m_140243b30

// @f4 0x140243b70
// HK2NI   bhkconvert.h:76
namespace f4m_140243b80 {
extern "C" float fHk2BSScaleSC;

float HK2NI(float scalar)
{
    float factor = fHk2BSScaleSC;
    return scalar * factor;
}
}   // namespace f4m_140243b80

// @f4 0x140243b80
// BSTBTreePolicy<TESObjectREFR *,TESObjectREFR *,BSTScrapSet<TESObjectREFR *>::Entry,BSTObjectArenaScrapAlloc,128,0>::HandleUnderflow   bstbtree.h:800
namespace f4m_140243b90 {
typedef unsigned __int64 TreeKey;

struct KeyTreeNode {
    TreeKey entries[6];
    KeyTreeNode *branches[7];
    unsigned count;

    void copy(unsigned dest, const KeyTreeNode *source, unsigned first, unsigned amount) {
        if (amount) {
            size_t bytes = sizeof(TreeKey) * amount;
            memcpy_s(entries + dest, bytes,
                     source->entries + first, bytes);
            bytes = sizeof(KeyTreeNode *) * amount;
            memcpy_s(branches + 1 + dest, bytes,
                     source->branches + 1 + first, bytes);
        }
    }
    void move(unsigned dest, unsigned first, unsigned amount) {
        if (amount) {
            size_t bytes = sizeof(TreeKey) * amount;
            memmove_s(entries + dest, bytes,
                     entries + first, bytes);
            bytes = sizeof(KeyTreeNode *) * amount;
            memmove_s(branches + 1 + dest, bytes,
                     branches + 1 + first, bytes);
        }
    }
};
struct KeyTree {
    void *storage;
    unsigned size;
    KeyTreeNode *root;
    KeyTreeNode *freeNodes;

    // src: REASONED, repairs an underfull child in the six-key search tree.
    void BSTBTreePolicy_HandleUnderflow(KeyTreeNode *parent, KeyTreeNode *node, unsigned &underflow, unsigned index);
};

void KeyTree::BSTBTreePolicy_HandleUnderflow(KeyTreeNode *parent, KeyTreeNode *node,
                                  unsigned &underflow, unsigned index) {
    if (index < parent->count) {
        KeyTreeNode *right = parent->branches[index + 1];
        unsigned transfer = (right->count - 2) / 2;
        node->copy(2, parent, index, 1);
        node->branches[3] = right->branches[0];
        if (transfer) {
            unsigned remain = right->count - transfer;
            if (transfer - 1) {
                memcpy_s(node->entries + 3, (transfer - 1) * sizeof(TreeKey),
                         right->entries, (transfer - 1) * sizeof(TreeKey));
                memcpy_s(node->branches + 4, (transfer - 1) * sizeof(KeyTreeNode *),
                         right->branches + 1, (transfer - 1) * sizeof(KeyTreeNode *));
            }
            parent->copy(index, right, transfer - 1, 1);
            right->branches[0] = parent->branches[index + 1];
            parent->branches[index + 1] = right;
            if (remain) {
                memmove_s(right->entries, remain * sizeof(TreeKey),
                         right->entries + transfer, remain * sizeof(TreeKey));
                memmove_s(right->branches + 1, remain * sizeof(KeyTreeNode *),
                         right->branches + 1 + transfer, remain * sizeof(KeyTreeNode *));
            }
            right->count = remain;
            node->count = transfer + 2;
            underflow = 0;
        } else {
            unsigned count = parent->count - 1;
            node->copy(3, right, 0, 3);
            right->branches[0] = freeNodes;
            right->count = 0;
            freeNodes = right;
            if (count - index) {
                memmove_s(parent->entries + index, (count - index) * sizeof(TreeKey),
                         parent->entries + index + 1, (count - index) * sizeof(TreeKey));
                memmove_s(parent->branches + 1 + index, (count - index) * sizeof(KeyTreeNode *),
                         parent->branches + 2 + index, (count - index) * sizeof(KeyTreeNode *));
            }
            parent->count = count;
            node->count = 6;
            underflow = count < 3;
        }
    } else {
        --index;
        KeyTreeNode *left = parent->branches[index];
        unsigned count = left->count;
        unsigned transfer = (count - 2) / 2;
        if (transfer) {
            unsigned remain = count - transfer;
            node->move(transfer, 0, 2);
            node->copy(transfer - 1, parent, index, 1);
            node->branches[transfer] = node->branches[0];
            unsigned firstMoved = remain + 1;
            if (transfer - 1) {
                memcpy_s(node->entries, (transfer - 1) * sizeof(TreeKey),
                         left->entries + firstMoved, (transfer - 1) * sizeof(TreeKey));
                memcpy_s(node->branches + 1, (transfer - 1) * sizeof(KeyTreeNode *),
                         left->branches + 1 + firstMoved, (transfer - 1) * sizeof(KeyTreeNode *));
            }
            parent->copy(index, left, remain, 1);
            node->branches[0] = parent->branches[index + 1];
            parent->branches[index + 1] = node;
            node->count = transfer + 2;
            left->count = remain;
            underflow = 0;
        } else {
            parent->branches[index + 1] = node->branches[0];
            left->copy(3, parent, index, 1);
            left->copy(4, node, 0, 2);
            node->branches[0] = freeNodes;
            node->count = 0;
            freeNodes = node;
            left->count = 6;
            unsigned parentCount = parent->count - 1;
            parent->count = parentCount;
            underflow = parentCount < 3;
        }
    }
}
}   // namespace f4m_140243b90

// @f4 0x140243fb0
// BGSTypedKeywordValueArray<9>::HasKeyword   bgskeyword.h:414
namespace f4m_140243fc0 {
class TESForm;
TESForm* BGSKeyword_GetTypedKeywordByIndex(uint32_t kind, uint16_t id);

struct IdList {
    uint16_t* ids;
    uint32_t count;
};

// True when one of the ids resolves (as kind 9) to form.
bool BGSTypedKeywordValueArray_HasKeyword(IdList* list, TESForm* form) {
    int32_t found = -1;
    for (uint32_t i = 0; i < list->count; ++i) {
        if (BGSKeyword_GetTypedKeywordByIndex(9, list->ids[i]) == form) {
            found = i;
            i = list->count;
        }
    }
    return found != -1;
}
}   // namespace f4m_140243fc0
