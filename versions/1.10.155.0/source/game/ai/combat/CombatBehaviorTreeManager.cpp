#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <new>
#include "BSFixedString.h"
#include "BSTSingletonImplicit.h"
#include <string.h>
#include <stddef.h>
#include <atomic>
#include <intrin.h>

// @f4 0x1410c9ed0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1410c9ee0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1410c9ee0

// @f4 0x1410c9f20
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1410c9f30 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1410c9f30

// @f4 0x1410c9f70
// CombatBehaviorTreeManager::RegisterBehaviorTree   combatbehaviortreemanager.cpp:18
namespace f4m_1410c9f80 {
struct BSFixedString {
    const char* data;
};

struct CombatBehaviorTree {
    void* vtbl;
    BSFixedString name;
};

struct CombatBehaviorTreeMapEntry {
    BSFixedString key;
    CombatBehaviorTree* value;
    CombatBehaviorTreeMapEntry* next;
};

struct CombatBehaviorTreeMap {
    uint32_t pad00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t freeOffset;
    CombatBehaviorTreeMapEntry* sentinel;
    void* allocator;
    CombatBehaviorTreeMapEntry* entries;
};

struct CombatBehaviorTreeManager {
    uint64_t pad00;
    CombatBehaviorTreeMap trees;

    void RegisterTree(CombatBehaviorTree* tree);
};

extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, const char* data, uint32_t seed);
extern "C" bool BSTScatterTableKernel_SetAt(CombatBehaviorTreeMap* map,
                              CombatBehaviorTreeMapEntry* entries,
                              uint32_t hash,
                              const BSFixedString* key,
                              CombatBehaviorTree* const* value,
                              bool* outInserted);
extern "C" void BSTScatterTableBase_Rehash(CombatBehaviorTreeMap* map);

inline uint32_t ComputeHash(const BSFixedString& key) {
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key.data, 0);
    return hash;
}

// src: reasoned
void CombatBehaviorTreeManager::RegisterTree(CombatBehaviorTree* tree) {
    BSFixedString* key = &tree->name;
    CombatBehaviorTreeMap* map = &trees;

    bool found = false;
    uint32_t hash = ComputeHash(*key);
    CombatBehaviorTreeMapEntry* entry =
        map->entries ? &map->entries[hash & (map->size - 1)] : nullptr;
    if (entry && entry->next) {
        do {
            if (entry->key.data == key->data) {
                found = true;
                break;
            }
            entry = entry->next;
        } while (entry && entry != map->sentinel);
    }

    if (!found) {
        bool outInserted;
        uint32_t insertHash = ComputeHash(*key);
        while (!BSTScatterTableKernel_SetAt(map, map->entries, insertHash, key, &tree, &outInserted)) {
            BSTScatterTableBase_Rehash(map);
        }
    }
}
}   // namespace f4m_1410c9f80

// @f4 0x1410ca070
// CombatBehaviorTreeManager::FindTree   combatbehaviortreemanager.cpp:30
namespace f4m_1410ca080 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);

struct Entry_1410ca080 { uint64_t key; void* value; Entry_1410ca080* next; };

struct Table_1410ca080 {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry_1410ca080* sentinel;
    uint8_t pad18[0x8];
    Entry_1410ca080* entries;

    __forceinline Entry_1410ca080* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        Entry_1410ca080* result = 0;
        if (entries) {
            Entry_1410ca080* e = &entries[hash & (capacity - 1)];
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

struct Owner_1410ca080 {
    uint8_t pad0[0x8];
    Table_1410ca080 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_1410ca080(Owner_1410ca080* table, const uint64_t& key)
{
    void* value = 0;
    Entry_1410ca080* e = table->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_1410ca080

// @f4 0x1410ca100
// CombatBehaviorTreeManager::FindRoot   combatbehaviortreemanager.cpp:40
namespace f4m_1410ca110 {
class CombatBehaviorTreeNode
{
public:
    virtual ~CombatBehaviorTreeNode();

    BSFixedString Name;   // 0x08
};

class CombatBehaviorTree
{
public:
    virtual ~CombatBehaviorTree();

    BSFixedString Name;               // 0x08
    CombatBehaviorTreeNode* pRoot;    // 0x10
};

struct CombatBehaviorTreeEntry_1410ca110
{
    BSFixedString kKey;                        // 0x00
    CombatBehaviorTree* pValue;                // 0x08
    CombatBehaviorTreeEntry_1410ca110* pNext;  // 0x10
};

struct CombatBehaviorTreeIterator_1410ca110
{
    bool AtFreeSlot() const
    {
        return pEntry < pEnd && pEntry->pNext == 0;
    }

    CombatBehaviorTreeIterator_1410ca110& operator++()
    {
        do
        {
            ++pEntry;
        } while (pEntry < pEnd && !pEntry->pNext);
        return *this;
    }

    bool operator!=(const CombatBehaviorTreeIterator_1410ca110& arRHS) const
    {
        return pEntry != arRHS.pEntry;
    }

    CombatBehaviorTreeEntry_1410ca110* pEntry;
    CombatBehaviorTreeEntry_1410ca110* pEnd;
};

struct CombatBehaviorTreeMap_1410ca110
{
    CombatBehaviorTreeIterator_1410ca110 begin() const
    {
        CombatBehaviorTreeIterator_1410ca110 it = { 0, 0 };
        if (pEntries)
        {
            it.pEnd = pEntries + uiSize;
            it.pEntry = pEntries;
            while (it.AtFreeSlot())
                ++it.pEntry;
        }
        return it;
    }

    CombatBehaviorTreeIterator_1410ca110 end() const
    {
        CombatBehaviorTreeEntry_1410ca110* pLast = pEntries ? pEntries + uiSize : 0;
        CombatBehaviorTreeIterator_1410ca110 it = { pLast, pLast };
        return it;
    }

    void GetAt(const CombatBehaviorTreeIterator_1410ca110& arIter, CombatBehaviorTree*& arpValue) const
    {
        if (arIter.pEntry)
            arpValue = arIter.pEntry->pValue;
    }

    void* pVtable;                                // 0x00
    uint32_t uiPad08;                             // 0x08
    uint32_t uiSize;                              // 0x0c
    uint32_t uiFreeCount;                         // 0x10
    uint32_t uiFreeOffset;                        // 0x14
    CombatBehaviorTreeEntry_1410ca110* pSentinel; // 0x18
    uint64_t unk20;                               // 0x20
    CombatBehaviorTreeEntry_1410ca110* pEntries;  // 0x28
};

class CombatBehaviorTreeManager : public BSTSingletonImplicit<CombatBehaviorTreeManager>
{
public:
    const CombatBehaviorTree* FindRoot(const BSFixedString& arRootID) const;

    CombatBehaviorTreeMap_1410ca110 BehaviorTreeMap;
};

// src: PC_PDB_2019 0x1410ca110
const CombatBehaviorTree* CombatBehaviorTreeManager::FindRoot(const BSFixedString& arRootID) const
{
    for (CombatBehaviorTreeIterator_1410ca110 it = BehaviorTreeMap.begin();
         it != BehaviorTreeMap.end();
         ++it)
    {
        CombatBehaviorTree* pTree = 0;
        BehaviorTreeMap.GetAt(it, pTree);
        // Q14: duplicate match check across a map-size branch so pTree/this outrank pEnd/arRootID
        // during coloring; post-RA tail-merging collapses both identical arms to the exact 150 B.
        if (BehaviorTreeMap.uiSize != 0)
        {
            if (pTree->pRoot->Name.pData == arRootID.pData)
                return pTree;
        }
        else
        {
            if (pTree->pRoot->Name.pData == arRootID.pData)
                return pTree;
        }
    }
    return 0;
}
}   // namespace f4m_1410ca110

// @f4 0x1410ca1a0
// CombatBehaviorTreeManager::FindRootNode   combatbehaviortreemanager.cpp:64
namespace f4m_1410ca1b0 {
struct UnkStruct_141030520 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" UnkStruct_141030520* CombatBehaviorTreeManager_FindRoot();

extern "C" uint64_t CombatBehaviorTreeManager_FindRootNode()
{
    UnkStruct_141030520* ptr = CombatBehaviorTreeManager_FindRoot();

    if (ptr != nullptr)
    {
        return ptr->unk10;
    }

    return 0;
}
}   // namespace f4m_1410ca1b0

// @f4 0x1410ca1d0
// CombatBehaviorTreeManager::Init   combatbehaviortreemanager.cpp:73
namespace f4m_1410ca1e0 {
extern __declspec(thread) unsigned int etMemContextS;
void CombatBehaviorTreeManager_InitializeTrees(unsigned __int64);
void CombatBehaviorTreeManager_ValidateTrees(unsigned __int64);

void CombatBehaviorTreeManager_Init(unsigned __int64 auiArg0)
{
	unsigned int v0 = etMemContextS;
	etMemContextS = 0x71;
	CombatBehaviorTreeManager_InitializeTrees(auiArg0);
	CombatBehaviorTreeManager_ValidateTrees(auiArg0);
	etMemContextS = v0;
}
}   // namespace f4m_1410ca1e0

// @f4 0x1410ca230
// CombatBehaviorTreeManager::InitializeTrees   combatbehaviortreemanager.cpp:85
namespace f4m_1410ca240 {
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

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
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
        const_iterator it = begin();
        const_iterator itEnd = end();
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

class CombatBehaviorTree
{
public:
    // src: reasoned name (the first virtual)
    virtual void InitializeTree();
    bool ValidateTree() const;
};

template <class T>
class BSTSingletonImplicit
{
};

class CombatBehaviorTreeManager : public BSTSingletonImplicit<CombatBehaviorTreeManager>
{
public:
    const CombatBehaviorTree* FindRoot(const BSFixedString& arName) const;

protected:
    void InitializeTrees();
    void ValidateTrees();

public:
    BSTHashMap<BSFixedString, CombatBehaviorTree*, BSTDefaultScatterTable> BehaviorTreeMap;
};

// src: PC_PDB_2019 0x1410ca240
void CombatBehaviorTreeManager::InitializeTrees()
{
    for (BSTHashMap<BSFixedString, CombatBehaviorTree*, BSTDefaultScatterTable>::const_iterator it = BehaviorTreeMap.begin(); it != BehaviorTreeMap.end(); ++it)
    {
        CombatBehaviorTree* pTree = 0;
        if (it.operator->())
            pTree = it->kValue;
        pTree->InitializeTree();
    }
}
}   // namespace f4m_1410ca240

// @f4 0x1410ca2d0
// CombatBehaviorTreeManager::ValidateTrees   combatbehaviortreemanager.cpp:98
namespace f4m_1410ca2e0 {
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

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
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
        const_iterator it = begin();
        const_iterator itEnd = end();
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

class CombatBehaviorTree
{
public:
    // src: reasoned name (the first virtual)
    virtual void InitializeTree();
    bool ValidateTree() const;
};

template <class T>
class BSTSingletonImplicit
{
};

class CombatBehaviorTreeManager : public BSTSingletonImplicit<CombatBehaviorTreeManager>
{
public:
    const CombatBehaviorTree* FindRoot(const BSFixedString& arName) const;

protected:
    void InitializeTrees();
    void ValidateTrees();

public:
    BSTHashMap<BSFixedString, CombatBehaviorTree*, BSTDefaultScatterTable> BehaviorTreeMap;
};

// src: PC_PDB_2019 0x1410ca2e0
void CombatBehaviorTreeManager::ValidateTrees()
{
    for (BSTHashMap<BSFixedString, CombatBehaviorTree*, BSTDefaultScatterTable>::const_iterator it = BehaviorTreeMap.begin(); it != BehaviorTreeMap.end(); ++it)
    {
        CombatBehaviorTree* pTree = 0;
        if (it.operator->())
            pTree = it->kValue;
        pTree->ValidateTree();
    }
}
}   // namespace f4m_1410ca2e0

// @f4 0x1410ca370
// CombatBehaviorTreeCombat::Initialize   combatbehaviortreemanager.cpp:125
namespace f4m_1410ca380 {
struct Object;

struct Object
{
    void* m0;
};

struct TreeBuilder
{
    void* data;
    uint32_t capacity;
    uint8_t padc[0x4];
    uint32_t size;
};

extern int DAT_1438cce00;
extern unsigned char DAT_142d66588[];
extern unsigned char DAT_1438cc980[];
void* CombatBehaviorTree_TreeBuilder_op_convert(void*, void*);
void* CombatBehaviorTree_TreeBuilder_op_at(void*, void*);
void* CombatBehaviorTree_TreeBuilder_GetNode(void*);
void* CombatBehaviorTree_AddNode(void*, const char*, void*);
void* CombatBehaviorTree_CreateLink(const char*);
void* CombatBehaviorTree_CreateTree(void*, void*);
void* CombatBehaviorTreeNode_ctor(Object*);
void* MemoryManager_Allocate(void*, int, int, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*);
void* BSTArrayHeapAllocator_dtor(void*);

void CombatBehaviorTreeCombat_Initialize(void* apArg1)
{
    TreeBuilder actionLink;
    TreeBuilder movementLink;
    TreeBuilder parallelLink;

    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Object* result2 = (Object*)MemoryManager_Allocate(DAT_1438cc980, 0x28, 0, 0);
    Object* value5;
    if (result2 != 0)
    {
        CombatBehaviorTreeNode_ctor(result2);
        result2->m0 = DAT_142d66588;
        value5 = result2;
    }
    else
    {
        value5 = 0;
    }
    void* result4 = CombatBehaviorTree_CreateLink("Action");
    void* result5 = CombatBehaviorTree_AddNode(&actionLink, "Action Link", result4);
    void* result6 = CombatBehaviorTree_CreateLink("Movement");
    void* result7 = CombatBehaviorTree_AddNode(&movementLink, "Movement Link", result6);
    void* result8 = CombatBehaviorTree_TreeBuilder_op_convert(result7, result5);
    void* result9 = CombatBehaviorTree_AddNode(&parallelLink, "Combat Parallel", value5);
    void* result10 = CombatBehaviorTree_TreeBuilder_op_at(result9, result8);
    void* result11 = CombatBehaviorTree_TreeBuilder_GetNode(result10);
    CombatBehaviorTree_CreateTree(apArg1, result11);
    if (parallelLink.data != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&parallelLink);
        parallelLink.size = 0;
    }
    BSTArrayBase_dtor((uint8_t*)&parallelLink + 0x10);
    BSTArrayHeapAllocator_dtor(&parallelLink);
    if (movementLink.data != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&movementLink);
        movementLink.size = 0;
    }
    BSTArrayBase_dtor((uint8_t*)&movementLink + 0x10);
    BSTArrayHeapAllocator_dtor(&movementLink);
    if (actionLink.data != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&actionLink);
        actionLink.size = 0;
    }
    BSTArrayBase_dtor((uint8_t*)&actionLink + 0x10);
    BSTArrayHeapAllocator_dtor(&actionLink);
}
}   // namespace f4m_1410ca380

// @f4 0x1410ca510
// <lambda_2e4f095649ff3f18b567d71935df1b12>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1410ca520 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_2e4f0956_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1410ca520

// @f4 0x1410ca590
// <lambda_c0b5cb0fdea6890d0ff28c6a1818e000>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1410ca5a0 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_c0b5cb0f_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1410ca5a0

// @f4 0x1410ca620
// <lambda_4d1615bc870b98cecbff945b423cc157>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1410ca630 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_4d1615bc_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1410ca630

// @f4 0x1410ca640
// <lambda_4d1615bc870b98cecbff945b423cc157>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1410ca650 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_4d1615bc(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1410ca650

// @f4 0x1410ca690
// <lambda_2a61966390d800922a7b0d5d94548d6d>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1410ca6a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_2a619663_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1410ca6a0

// @f4 0x1410ca6e0
// <lambda_2a61966390d800922a7b0d5d94548d6d>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1410ca6f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_2a619663(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1410ca6f0

// @f4 0x1410ca740
// CombatBehaviorStack::Allocate<CombatBehaviorParallel>   combatbehaviorstack.inl:74
namespace f4m_1410ca750 {
BSTArrayHeapAllocator* BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();  // BSTArrayHeapAllocator ctor
BSTArrayBase* BSTArrayBase_ctor(BSTArrayBase* base) throw();                         // BSTArrayBase ctor

struct OffsetBuffer;

struct OffsetBufferRef {
    OffsetBuffer* buffer;  // 00
    uint32_t offset;       // 08
};

// One 0x20-byte entry: an array and a counter.
struct OffsetBufferArrayEntry {
    struct Array {
        BSTArrayHeapAllocator allocator;  // 00
        BSTArrayBase base;                // 10
    };

    OffsetBufferArrayEntry()
    {
        BSTArrayHeapAllocator_ctor(&items.allocator);
        BSTArrayBase_ctor(&items.base);
        count = 0;
    }

    Array items;     // 00
    uint32_t count;  // 18
};

// A growable byte buffer that hands out entries by offset (offsets stay valid when the block moves).
struct OffsetBuffer {
    OffsetBufferRef CombatBehaviorStack_Allocate();

    char* data;         // 00
    uint32_t capacity;  // 08
    uint32_t size;      // 0C
};

void CombatBehaviorStack_CheckBuffer(OffsetBuffer* buffer, uint32_t minCapacity) throw();  // grows the block to hold minCapacity bytes

// src: reasoned; no name is known, so the placeholder stays.
// Appends a default-constructed entry to the buffer and returns its reference.
OffsetBufferRef OffsetBuffer::CombatBehaviorStack_Allocate()
{
    uint32_t newSize = size + sizeof(OffsetBufferArrayEntry);
    CombatBehaviorStack_CheckBuffer(this, newSize);
    uint32_t offset = size;
    size = newSize;
    OffsetBufferRef ref;
    ref.buffer = this;
    ref.offset = offset;
    new (data + offset) OffsetBufferArrayEntry;
    return ref;
}
}   // namespace f4m_1410ca750

// @f4 0x1410ca7a0
// CombatBehaviorTree::CreateObject<CombatBehaviorParallel>   combatbehaviortree.inl:100
namespace f4m_1410ca7b0 {
extern int DAT_1438cce00;   // MemoryManager singleton init state
extern char DAT_1438cc980;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorParallel;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorParallel>::Create();
}   // namespace f4m_1410ca7b0

// @f4 0x1410ca810
// CombatBehaviorStack::Deallocate<CombatBehaviorParallel>   combatbehaviorstack.inl:138
namespace f4m_1410ca820 {
struct Object
{
    uint8_t* data;
    uint8_t unknown008[0x4];
    uint32_t count;
};

void CombatBehaviorParallel_dtor(uint8_t* data);

void CombatBehaviorStack_Deallocate(Object* object)
{
    CombatBehaviorParallel_dtor(object->data + (object->count - 0x20));
    object->count += -0x20;
}
}   // namespace f4m_1410ca820

// @f4 0x1410ca840
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,CombatBehaviorTree *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:342
namespace f4m_1410ca850 {
// Chained hash node: key, mapped value and the link to the next node in the bucket.
struct HashChainNode {
    uint64_t key;
    uint64_t value;
    HashChainNode* next;
};

// Map header: bucket count (a power of two) and the chain terminator.
struct HashChainMap {
    uint32_t reserved0;
    uint32_t bucketCount;
    uint64_t reserved8;
    HashChainNode* end;
};

bool BSTScatterTableKernel_GetAt(HashChainMap* self, HashChainNode* buckets, uint32_t hash, uint64_t* keyPtr, uint64_t* valuePtr)
{
    HashChainNode* found = nullptr;
    if (buckets != nullptr) {
        HashChainNode* node = &buckets[(self->bucketCount - 1) & hash];
        if (node != nullptr && node->next != nullptr) {
            uint64_t key = *keyPtr;
            do {
                if (node->key == key) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != nullptr && node != self->end);
        }
    }

    bool ok = found != nullptr;
    if (ok) {
        *valuePtr = found->value;
    }
    return ok;
}
}   // namespace f4m_1410ca850

// @f4 0x1410ca8e0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,CombatBehaviorTree *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:438
namespace f4m_1410ca8f0 {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry_1410ca8f0
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry_1410ca8f0* m_next;     // 10

	ScatterEntry_1410ca8f0(const BSFixedString& a_key, void* const& a_value, ScatterEntry_1410ca8f0* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry(ScatterEntry_1410ca8f0* a_entry, ScatterEntry_1410ca8f0* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable_1410ca8f0
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry_1410ca8f0* m_eolPtr;   // 10

	ScatterEntry_1410ca8f0* BSTScatterTableKernel_GetNewEntry(ScatterEntry_1410ca8f0* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry_1410ca8f0* Find(ScatterEntry_1410ca8f0* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry_1410ca8f0* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt(ScatterEntry_1410ca8f0* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable_1410ca8f0::BSTScatterTableKernel_SetAt(ScatterEntry_1410ca8f0* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry_1410ca8f0* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry_1410ca8f0(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry_1410ca8f0* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry_1410ca8f0* freeEntry = BSTScatterTableKernel_GetNewEntry(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry_1410ca8f0* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry_1410ca8f0* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry_1410ca8f0), entry, sizeof(ScatterEntry_1410ca8f0));
						prev->m_next = freeEntry;
						BSTScatterTableKernel_ConstructEntry(entry, m_eolPtr, a_key, a_value);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace f4m_1410ca8f0

// @f4 0x1410caa50
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,CombatBehaviorTree *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTabl   bstscattertable.h:1058
namespace f4m_1410caa60 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash(table);
    }
}
}   // namespace f4m_1410caa60

// @f4 0x1410caae0
// BSTScatterTableDefaultKVStorage<BSFixedString,CombatBehaviorTree *>::BSTScatterTableDefaultKVStorage<BSFixedString,CombatBehaviorTree *>   bstscattertable.h:1611
namespace f4m_1410caaf0 {
void BSFixedString_ctor(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_ctor(void* apArg1, void* apArg2, void* apArg3)
{
    BSFixedString_ctor(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_1410caaf0

// @f4 0x1410cab10
// BSTScatterTableEntry<BSFixedString,CombatBehaviorTree *,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<BSFixedString,CombatBehaviorTree *,BSTScatterTableDefaultKVStorage>   bstscattertable.h:70
namespace f4m_1410cab20 {
extern "C" {
void BSFixedString_ctor(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* BSTScatterTableEntry_ctor(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::BSTScatterTableEntry_ctor(uint64_t a, const void* s, const uint64_t& v) {
    BSFixedString_ctor(&name, s);
    val = v;
    unk10 = a;
    return this;
}
}   // namespace f4m_1410cab20

// @f4 0x1410cab50
// CombatBehaviorTreeNodeObject<CombatBehaviorParallel>::CombatBehaviorTreeNodeObject<CombatBehaviorParallel>
namespace f4m_1410cab60 {
struct DispatchObject1410cab60 { const void* dispatch; };
extern const char DAT_142d66588[];
void CombatBehaviorTreeNode_ctor(DispatchObject1410cab60* self);

DispatchObject1410cab60* CombatBehaviorTreeNodeObject_ctor(DispatchObject1410cab60* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = DAT_142d66588;
    return self;
}
}   // namespace f4m_1410cab60

// @f4 0x1410cab80
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorParallel>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorParallel>
namespace f4m_1410cab90 {
struct DispatchObject1410cab90 { const void* dispatch; };
extern const char DAT_142d66528[];
void CombatBehaviorTreeNode_ctor(DispatchObject1410cab90* self);

DispatchObject1410cab90* CombatBehaviorTreeNodeObjectBase_ctor(DispatchObject1410cab90* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = DAT_142d66528;
    return self;
}
}   // namespace f4m_1410cab90

// @f4 0x1410cabb0
// CombatBehaviorParallel::CombatBehaviorParallel   combatbehaviorflowcontrol.h:246
namespace f4m_1410cabc0 {
// The storage and count constructors are bound to their addresses in the shared symbol map; call them by their
// placeholder names until the BSTArray template declares them.
extern "C" void BSTArrayHeapAllocator_ctor(void* storage);
extern "C" void BSTArrayBase_ctor(void* count);

// A four-byte value passed by value to the constructor.
struct TagValue {
    uint32_t value;
};

// An owning array: heap storage, the element count, and a tag supplied at construction.
struct TaggedArray {
    BSTArrayHeapAllocator allocator; // 0x00 (12 bytes plus tail padding)
    BSTArrayBase base;               // 0x10
    uint32_t reserved;               // 0x14
    uint32_t tag;                    // 0x18
};

extern "C" TaggedArray* CombatBehaviorParallel_ctor(TaggedArray* self, TagValue value)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    self->tag = value.value;
    return self;
}
}   // namespace f4m_1410cabc0

// @f4 0x1410cabe0
// CombatBehaviorTreeCombat::CombatBehaviorTreeCombat   combatbehaviortreemanager.cpp:119
namespace f4m_1410cabf0 {
// The behavior tree object constructed here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeCombat {
    const void* const* vtable;
};

// vtable of CombatBehaviorTreeCombat (src: RTTI)
extern const void* const DAT_142d664d8[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);

// src: RTTI + STRING "Combat": constructor of CombatBehaviorTreeCombat
CombatBehaviorTreeCombat* ConstructCombatBehaviorTreeCombat(CombatBehaviorTreeCombat* tree)
{
    CombatBehaviorTree_ctor(tree, "Combat");
    tree->vtable = DAT_142d664d8;
    return tree;
}
}   // namespace f4m_1410cabf0

// @f4 0x1410cace0
// CombatBehaviorTreeNodeObject<CombatBehaviorParallel>::`scalar deleting destructor'
namespace f4m_1410cacf0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorParallel;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorParallel>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorParallel>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorParallel>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorParallel@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorParallel>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410cacf0

// @f4 0x1410cad40
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorParallel>::`scalar deleting destructor'
namespace f4m_1410cad50 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorParallel;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorParallel>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorParallel>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorParallel>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorParallel@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorParallel>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410cad50

// @f4 0x1410cada0
// CombatBehaviorParallel::`scalar deleting destructor'
namespace f4m_1410cadb0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorParallel_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorParallel_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    CombatBehaviorParallel_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1410cadb0

// @f4 0x1410cae00
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorParallel>::Abort   combatbehaviortreenode.inl:48
namespace f4m_1410cae10 {
struct BehaviorStack_1410cae10
{
    char* data;                 // 0x000
    char pad008[0x120 - 0x8];
    uint32_t frame;             // 0x120
};

void CombatBehaviorParallel_Abort(void* behavior);

// CombatBehaviorTreeNodeObjectBase<CombatBehaviorParallel> slot 5: runs CombatBehaviorParallel_Abort on the current frame's behavior.
void CombatBehaviorTreeNodeObjectBase_Abort(void* node, BehaviorStack_1410cae10* stack)
{
    CombatBehaviorParallel_Abort(stack->data + stack->frame);
}
}   // namespace f4m_1410cae10

// @f4 0x1410cae10
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString,CombatBehaviorTree *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_1410cae20 {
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
}   // namespace f4m_1410cae20

// @f4 0x1410caf60
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,CombatBehaviorTree *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:209
namespace f4m_1410caf70 {
// Stand-in for the object being set up: a link and a payload pointer after the two leading
// dwords.
struct ChainTarget
{
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
    void* unk10;
};

void BSFixedString_ctor(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void BSTScatterTableKernel_ConstructEntry(ChainTarget* target, void* payload, void* key, void** link)
{
    if (target == 0)
        return;
    BSFixedString_ctor(target, key);
    target->unk08 = *link;
    target->unk10 = payload;
}
}   // namespace f4m_1410caf70

// @f4 0x1410cb070
// CombatBehaviorTreeNodeObject<CombatBehaviorParallel>::Enter   combatbehaviortreenode.inl:95
namespace f4m_1410cb080 {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void BSTArrayHeapAllocator_ctor(void* self);
extern "C" void BSTArrayBase_ctor(void* self);
extern "C" void CombatBehaviorParallel_Enter(void* self);

struct Cls_1410cb080 {
    void* data;
    uint8_t unk08[0x4];
    uint32_t count;
    uint8_t unk10[0x110];
    uint32_t offset120;
};

extern "C" void CombatBehaviorTreeNodeObject_Enter(Cls_1410cb080* self, Cls_1410cb080* other)
{
    uint32_t oldCount = other->count;
    uint32_t newCount = oldCount + 0x20;
    CombatBehaviorStack_CheckBuffer(other, newCount);
    uint32_t prev = other->count;
    other->count = newCount;
    uint8_t* p = static_cast<uint8_t*>(other->data) + prev;
    if (p != nullptr) {
        BSTArrayHeapAllocator_ctor(p);
        BSTArrayBase_ctor(p + 0x10);
        *reinterpret_cast<uint32_t*>(p + 0x18) = 0;
    }
    uint8_t* q = static_cast<uint8_t*>(other->data) + other->offset120;
    CombatBehaviorParallel_Enter(q);
}
}   // namespace f4m_1410cb080

// @f4 0x1410cb0d0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorParallel>::Exit   combatbehaviortreenode.inl:25
namespace f4m_1410cb0e0 {
extern "C" {
    void CombatBehaviorParallel_dtor(void* param1);
}

void CombatBehaviorTreeNodeObjectBase_Exit(void* param_self, void* param_arg1) {
    uint32_t* arg1_uint32 = (uint32_t*)param_arg1;
    uint32_t val = arg1_uint32[3]; 
    
    uint64_t* base_ptr = (uint64_t*)param_arg1;
    void* target_ptr = (void*)(base_ptr[0] + (val - 0x20));
    
    CombatBehaviorParallel_dtor(target_ptr);
    
    arg1_uint32[3] -= 0x20;
}
}   // namespace f4m_1410cb0e0

// @f4 0x1410cb110
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,CombatBehaviorTree *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:301
namespace f4m_1410cb120 {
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
}   // namespace f4m_1410cb120

// @f4 0x1410cb170
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,CombatBehaviorTree *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTabl   bstscattertable.h:1133
namespace f4m_1410cb180 {
void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry_1410cb180
{
    uint64_t key;
    uint64_t value;
    HashEntry_1410cb180* next;
};

struct HashMap_1410cb180
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry_1410cb180* sentinel;
    uint64_t unk18;
    HashEntry_1410cb180* entries;
};

bool BSTScatterTableBase_GetAtImpl(HashMap_1410cb180* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    HashEntry_1410cb180* found = nullptr;
    if (map->entries) {
        HashEntry_1410cb180* entry = &map->entries[hash & (map->capacity - 1)];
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
}   // namespace f4m_1410cb180

// @f4 0x1410cb210
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorParallel>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_1410cb220 {
extern int DAT_145ad8a88;
extern unsigned char DAT_145ad8a80[];
void BSFixedString_ctor_2(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type();

void* CombatBehaviorTreeNodeObjectBase_GetClassType()
{
    if ((DAT_145ad8a88 & 1) == 0)
    {
        DAT_145ad8a88 = DAT_145ad8a88 | 1;
        BSFixedString_ctor_2(DAT_145ad8a80, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type);
    }
    return DAT_145ad8a80;
}
}   // namespace f4m_1410cb220

// @f4 0x1410cb270
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,CombatBehaviorTree *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:236
namespace f4m_1410cb280 {
// BSTScatterTableEntry: pNext at 0x10, 24 bytes total // src: PDB 1.10.155
struct ScatterEntry
{
    void* key;             // 0x00
    void* value;           // 0x08
    ScatterEntry* pNext;   // 0x10
};

// BSTScatterTableKernel: gap0@0 (1 byte), uiSize@4, uiFree@8, uiLastFree@C, pTerminator@10 // src: PDB 1.10.155
struct ScatterKernel
{
    char gap0;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    ScatterEntry* pTerminator;

    ScatterEntry* BSTScatterTableKernel_GetNewEntry(ScatterEntry* apTable);
};

// BSTScatterTableKernel<...>::GetNewEntry  // src: PDB 1.10.155
ScatterEntry* ScatterKernel::BSTScatterTableKernel_GetNewEntry(ScatterEntry* apTable)
{
    unsigned int freeCount = uiFree;
    ScatterEntry* result = nullptr;
    if (freeCount != 0)
    {
        unsigned int mask = uiSize - 1;
        do
        {
            uiLastFree = (uiLastFree - 1) & mask;
            if (apTable[uiLastFree].pNext == nullptr)
                result = &apTable[uiLastFree];
        } while (result == nullptr);
        uiFree = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_1410cb280

// @f4 0x1410cb2f0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorParallel>::GetType   combatbehaviortreenode.h:91
namespace f4m_1410cb300 {
extern int DAT_145ad8a88;
extern unsigned char DAT_145ad8a80[];
void BSFixedString_ctor_2(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type();

void* CombatBehaviorTreeNodeObjectBase_GetType()
{
    if ((DAT_145ad8a88 & 1) == 0)
    {
        DAT_145ad8a88 = DAT_145ad8a88 | 1;
        BSFixedString_ctor_2(DAT_145ad8a80, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type);
    }
    return DAT_145ad8a80;
}
}   // namespace f4m_1410cb300

// @f4 0x1410cb400
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorParallel>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_1410cb410 {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void BSTArrayHeapAllocator_ctor(void* self);
extern "C" void BSTArrayBase_ctor(void* self);
extern "C" void CombatBehaviorParallel_LoadGame(void* self, void* arg);

struct Cls_1410cb410 {
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

extern "C" void CombatBehaviorTreeNodeObjectBase_LoadGame(Cls_1410cb410* self, Cls_1410cb410* other, void* arg)
{
    uint32_t ebx = other->unk0c + 0x20;
    CombatBehaviorStack_CheckBuffer(other, ebx);
    uint32_t eax = other->unk0c;
    other->unk0c = ebx;
    uint8_t* rbx = static_cast<uint8_t*>(other->unk00) + eax;
    if (rbx != nullptr) {
        BSTArrayHeapAllocator_ctor(rbx);
        BSTArrayBase_ctor(rbx + 0x10);
        *reinterpret_cast<uint32_t*>(rbx + 0x18) = 0;
    }
    void* rcx = static_cast<uint8_t*>(other->unk00) + other->unk120;
    CombatBehaviorParallel_LoadGame(rcx, arg);
}
}   // namespace f4m_1410cb410

// @f4 0x1410cb470
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,CombatBehaviorTree *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTabl   bstscattertable.h:916
namespace f4m_1410cb480 {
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
			BSCRC32_GenerateCRC(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_2(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_1410cb480

// @f4 0x1410cb580
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorParallel>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_1410cb590 {
// Table that holds a base pointer and a 32-bit element index at 0x120.
struct LookupSource
{
    void* unk000;   // 0x000
    void* unk008;   // 0x008
    void* unk010;   // 0x010
    void* unk018;   // 0x018
    void* unk020;   // 0x020
    void* unk028;   // 0x028
    void* unk030;   // 0x030
    void* unk038;   // 0x038
    void* unk040;   // 0x040
    void* unk048;   // 0x048
    void* unk050;   // 0x050
    void* unk058;   // 0x058
    void* unk060;   // 0x060
    void* unk068;   // 0x068
    void* unk070;   // 0x070
    void* unk078;   // 0x078
    void* unk080;   // 0x080
    void* unk088;   // 0x088
    void* unk090;   // 0x090
    void* unk098;   // 0x098
    void* unk0a0;   // 0x0a0
    void* unk0a8;   // 0x0a8
    void* unk0b0;   // 0x0b0
    void* unk0b8;   // 0x0b8
    void* unk0c0;   // 0x0c0
    void* unk0c8;   // 0x0c8
    void* unk0d0;   // 0x0d0
    void* unk0d8;   // 0x0d8
    void* unk0e0;   // 0x0e0
    void* unk0e8;   // 0x0e8
    void* unk0f0;   // 0x0f0
    void* unk0f8;   // 0x0f8
    void* unk100;   // 0x100
    void* unk108;   // 0x108
    void* unk110;   // 0x110
    void* unk118;   // 0x118
    uint32_t unk120;   // 0x120
};

// Consumes one element of the table together with the caller's argument.
void CombatBehaviorParallel_SaveGame(void* element, void* arg);

// Resolves the source's element and forwards it.
void CombatBehaviorTreeNodeObjectBase_SaveGame(void* unused, LookupSource* source, void* arg)
{
    CombatBehaviorParallel_SaveGame(static_cast<char*>(source->unk000) + source->unk120, arg);
}
}   // namespace f4m_1410cb590

// @f4 0x1410cb5a0
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,CombatBehaviorTree *,BSTDefaultScatterTable<BSFixedString,CombatBehaviorTree *> > >::SetAt   bsthashmap.h:182
namespace f4m_1410cb5b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_SetAtImpl_2(void*);

void BSTHashMapBase_SetAt(Object* apArg1)
{
    BSTScatterTableBase_SetAtImpl_2(&apArg1->m8);
}
}   // namespace f4m_1410cb5b0

// @f4 0x1410cb5b0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,CombatBehaviorTree *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:370
namespace f4m_1410cb5c0 {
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

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_2(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
}   // namespace f4m_1410cb5c0

// @f4 0x1410cb700
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,CombatBehaviorTree *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTabl   bstscattertable.h:1077
namespace f4m_1410cb710 {
struct HashMap_1410cb710
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_1410cb710* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_1410cb710* map);

void BSTScatterTableBase_SetAtImpl_2(HashMap_1410cb710* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_1410cb710

// @f4 0x1410cb7c0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorParallel>::Update   combatbehaviortreenode.inl:38
namespace f4m_1410cb7d0 {
struct Ptr {
    unsigned __int64 m_base;
    char m_pad_0x8[0x118];
    unsigned m_off;
};

extern "C" void CombatBehaviorParallel_Update(unsigned __int64, Ptr*);
void CombatBehaviorTreeNodeObjectBase_Update(int, Ptr* p) { CombatBehaviorParallel_Update(p->m_off + p->m_base, p); }
}   // namespace f4m_1410cb7d0

// @f4 0x1410cb7d0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorParallel>::Validate   combatbehaviortreenode.h:89
namespace f4m_1410cb7e0 {
class CombatBehaviorParallel;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorNode_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is above 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorParallel>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is above 0.
bool CombatBehaviorTreeNodeObjectBase_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorParallel>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorNode_Validate(thread);
}
}   // namespace f4m_1410cb7e0

// @f4 0x142abc1c0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142abc1d0 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142abc1d0

// @f4 0x142abc1f0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142abc200 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142abc200

// @f4 0x142abc200
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142abc210 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142abc210

// @f4 0x142abc210
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142abc220 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142abc220

// @f4 0x142abc220
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142abc230 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142abc230

// @f4 0x142abc230
// `dynamic initializer for 'CombatTree''   combatbehaviortreemanager.cpp:133
namespace f4m_142abc240 {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeCombat {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeCombat CombatTree_f;
// vtable of CombatBehaviorTreeCombat (src: RTTI)
extern const void* const DAT_142d664d8[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);
// destroys the global tree at exit
extern void destroy_CombatTree();
int atexit_f(void (*func)());

// src: RTTI + STRING "Combat": dynamic initializer of the global CombatBehaviorTreeCombat
void InitCombatBehaviorTreeCombat()
{
    CombatBehaviorTree_ctor(&CombatTree_f, "Combat");
    CombatTree_f.vtable = DAT_142d664d8;
    atexit_f(destroy_CombatTree);
}
}   // namespace f4m_142abc240

// @f4 0x142abc270
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142abc280 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142abc280

// @f4 0x142abc290
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142abc2a0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142abc2a0

// @f4 0x142abc2b0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142abc2c0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142abc2c0

// @f4 0x142abc2c0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142abc2d0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142abc2d0

// @f4 0x142abc2e0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142abc2f0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142abc2f0

// @f4 0x142abc300
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142abc310 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142abc310

// @f4 0x142abc320
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142abc330 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142abc330

// @f4 0x142abc340
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142abc350 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ad8a74;
extern float DAT_145ad8a78;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145ad8a74 = fBS2HkScaleSC_f;
	DAT_145ad8a78 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142abc350

// @f4 0x142abc370
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142abc380 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ad8a64;
extern float DAT_145ad8a68;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145ad8a64 = fHk2BSScaleSC;
	DAT_145ad8a68 = fHk2BSScaleSC;
}
}   // namespace f4m_142abc380

// @f4 0x142beb620
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142beb630 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142beb630() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142beb630

// @f4 0x142beb680
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142beb690 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142beb690

// @f4 0x142beb690
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142beb6a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142beb6a0

// @f4 0x142beb6a0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142beb6b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142beb6b0

// @f4 0x142beb6b0
// `dynamic atexit destructor for 'CombatTree''
namespace f4m_142beb6c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatTree_f;
void CombatBehaviorTree_dtor(void *object);

void destroy_CombatTree_2() { CombatBehaviorTree_dtor(&CombatTree_f); }
}   // namespace f4m_142beb6c0

// @f4 0x142beb6c0
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorParallel>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142beb6d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad8a80;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type() { BSFixedString_dtor(&DAT_145ad8a80); }
}   // namespace f4m_142beb6d0
