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
