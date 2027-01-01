#include "f4_common.h"
#include <intrin.h>
#include <emmintrin.h>
#include <string.h>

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
