#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <string.h>
#include <new>

// @f4 0x142809710
// BSPreCulledObjects::AddVisibilityCallBackForObj   bspreculledobjects.cpp:255
namespace f4m_142809720 {
class NiAVObject;

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

typedef BSTTuple<void (*)(void*, bool), void*> VisibilityCallback;

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aCRC, unsigned __int64 aValue, unsigned int aSeed);
}

struct Entry_142809720;

template <class K>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(K aKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)aKey, 0);
        return uiHash;
    }
};
struct CallbackMap_142809720;
struct NoOpPreviousValueFunctor_142809720 {};

// BSTScatterTableKernel<...>::SetAt<NoOpPreviousValueFunctor>
bool BSTScatterTableKernel_SetAt(CallbackMap_142809720* apThis, Entry_142809720* apEntries, unsigned int auiHash,
                   NiAVObject* const& aKey, const VisibilityCallback& aValue,
                   NoOpPreviousValueFunctor_142809720& arFunctor);
// BSTScatterTableBase<...>::Rehash
void BSTScatterTableBase_Rehash(CallbackMap_142809720* apThis);

extern Entry_142809720* DAT_1438c7928;          // callback map entries

// BSTScatterTable<NiAVObject*, BSTTuple<void(*)(void*,bool),void*>> kernel (BSPreCulledObjects callback map)
struct CallbackMap_142809720
{
};

extern bool DAT_1438c7890;                      // callbacks enabled
extern BSSpinLock BSPreCulledObjects_CallbackMapsLock;                // callback map lock
extern CallbackMap_142809720 DAT_1438c7908;     // callback map

namespace BSPreCulledObjects
{
    void AddVisibilityCallBackForObj(NiAVObject* apObj, const VisibilityCallback& arCallback);
}

// src: PC_PDB_2019 0x142809720
void BSPreCulledObjects::AddVisibilityCallBackForObj(NiAVObject* apObj, const VisibilityCallback& arCallback)
{
    NiAVObject* pObj = apObj;
    if (DAT_1438c7890)
    {
        BSAutoLock<BSSpinLock> lock(BSPreCulledObjects_CallbackMapsLock);
        if (arCallback.first)
        {
            unsigned int uiHash = BSTScatterTableDefaultHashPolicy<NiAVObject*>()(pObj);
            NoOpPreviousValueFunctor_142809720 functor;
            while (!BSTScatterTableKernel_SetAt(&DAT_1438c7908, DAT_1438c7928, uiHash, apObj, arCallback, functor))
                BSTScatterTableBase_Rehash(&DAT_1438c7908);
        }
    }
}
}   // namespace f4m_142809720

// @f4 0x14280a5d0
// BSPreCulledObjects::Get3DForID   bspreculledobjects.cpp:69
namespace f4m_14280a5e0 {
// src: PC_PDB_2019 0x14280a5e0
// BSShader/BSPreCulledObjects.cpp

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

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) == 0)
            DeleteThis();
    }

    unsigned int m_uiRefCount;
};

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

class NiAVObject : public NiRefObject
{
};

namespace BSPreCulledObjects
{
    NiAVObject* Get3DForID(unsigned int auiID);
}

// the pre-culled objects' 3D, by ID
extern BSTHashMap<unsigned int, NiPointer<NiAVObject>, BSTDefaultScatterTable> BSPreCulledObjects_IDto3Dmap;

NiAVObject* BSPreCulledObjects::Get3DForID(unsigned int auiID)
{
    NiPointer<NiAVObject> sp3D;
    BSPreCulledObjects_IDto3Dmap.GetValue(auiID, sp3D);
    return sp3D;
}
}   // namespace f4m_14280a5e0

// @f4 0x14280aaa0
// BSPreCulledObjects::TriggerAllVisibilityCallbacks   bspreculledobjects.cpp:118
namespace f4m_14280aab0 {
// A hash map: 32-byte entries (key, value, next); a free entry has no next pointer.
// src: PC_PDB_2019 (BSTHashMap; layout from its use)
template <class Key, class Value>
class BSTHashMap
{
public:
    struct Entry
    {
        Key kKey;          // 0x00
        Value kValue;      // 0x08
        Entry* pNext;      // 0x18
    };

    class iterator
    {
    public:
        iterator() : pEntry(0), pEnd(0) {}
        void SkipEmpty()
        {
            while (!IsValid())
                ++pEntry;
        }
        bool IsValid() const { return pEntry >= pEnd || pEntry->pNext; }
        bool operator!=(const iterator& arRhs) const { return pEntry != arRhs.pEntry; }
        iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (!IsValid());
            return *this;
        }
        Entry* operator->() const { return pEntry; }

        Entry* pEntry;
        Entry* pEnd;
    };

    iterator begin() const
    {
        iterator it;
        Entry* const pFirst = pEntries;
        const unsigned int uiCount = uiCapacity;
        if (pFirst)
        {
            it.pEnd = pFirst + uiCount;
            it.pEntry = pFirst;
            it.SkipEmpty();
        }
        return it;
    }
    iterator end() const
    {
        iterator it;
        it.pEntry = pEntries ? pEntries + uiCapacity : 0;
        return it;
    }

    unsigned int uiPad00;       // 0x00
    unsigned int uiCapacity;    // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiGood;        // 0x0c
    const Entry* pSentinel;     // 0x10
    unsigned __int64 uiPad18;   // 0x18
    Entry* pEntries;            // 0x20
};

namespace BSPreCulledObjects
{
    // A visibility callback: the function and the data it is called with.
    struct VisibilityCallback
    {
        // Calls the function with the data.
        void operator()(bool abVisible) const { pFunction(pData, abVisible); }

        void (*pFunction)(void* apData, bool abVisible);   // 0x00
        void* pData;                                      // 0x08
    };

    void TriggerAllVisibilityCallbacks();
}

extern BSSpinLock BSPreCulledObjects_CallbackMapsLock;                                                    // guards the callback maps
extern BSTHashMap<const void*, BSPreCulledObjects::VisibilityCallback> DAT_1438c78d8;   // the first callback map
extern BSTHashMap<const void*, BSPreCulledObjects::VisibilityCallback> DAT_1438c7908;   // the second callback map

// Calls every registered visibility callback, in both maps, with "visible".
// src: PC_PDB_2019 0x14280aab0
void BSPreCulledObjects::TriggerAllVisibilityCallbacks()
{
    BSAutoLock<BSSpinLock> kLocker(BSPreCulledObjects_CallbackMapsLock);
    for (BSTHashMap<const void*, VisibilityCallback>::iterator it = DAT_1438c78d8.begin(), itEnd = DAT_1438c78d8.end(); it != itEnd; ++it)
    {
        VisibilityCallback kCallback = it->kValue;
        VisibilityCallback& rCallback = kCallback;   // Q14: the game keeps the copy on the stack and calls through it
        rCallback(true);
    }
    for (BSTHashMap<const void*, VisibilityCallback>::iterator it = DAT_1438c7908.begin(), itEnd = DAT_1438c7908.end(); it != itEnd; ++it)
    {
        VisibilityCallback kCallback = it->kValue;
        VisibilityCallback& rCallback = kCallback;   // Q14: the game keeps the copy on the stack and calls through it
        rCallback(true);
    }
}
}   // namespace f4m_14280aab0

// @f4 0x14280b6c0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTTuple<void (__cdecl*)(void *,bool),void *>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHea   bstscattertable.h:438
namespace f4m_14280b6d0 {
struct ValT_14280b6d0 { uint64_t a; uint64_t b; ValT_14280b6d0(const ValT_14280b6d0& o) : a(o.a), b(o.b) {} ValT_14280b6d0& operator=(const ValT_14280b6d0& o) { if (&o != this) { a = o.a; b = o.b; } return *this; } };

struct ScatterEntry_14280b6d0 {
    uint32_t key;
    ValT_14280b6d0 value;
    ScatterEntry_14280b6d0* next;
    ScatterEntry_14280b6d0(const uint32_t& newKey, const ValT_14280b6d0& newValue, ScatterEntry_14280b6d0* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_14280b6d0;
extern ScatterEntry_14280b6d0* BSTScatterTableKernel_GetNewEntry(ScatterTable_14280b6d0* table, ScatterEntry_14280b6d0* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_14280b6d0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_14280b6d0* sentinel;
    bool SetAt(ScatterEntry_14280b6d0* entries, uint32_t hash, const uint32_t* key, const ValT_14280b6d0* value);
};

// src: PC_PDB_2019 0x14280b6d0
bool ScatterTable_14280b6d0::SetAt(ScatterEntry_14280b6d0* entries, uint32_t hash, const uint32_t* key, const ValT_14280b6d0* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_14280b6d0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_14280b6d0(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_14280b6d0* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_14280b6d0* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterEntry_14280b6d0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_14280b6d0(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_14280b6d0), entry, sizeof(ScatterEntry_14280b6d0));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_14280b6d0(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14280b6d0

// @f4 0x14280b860
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *,BSTTuple<void (__cdecl*)(void *,bool),void *>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHea   bstscattertable.h:438
namespace f4m_14280b870 {
struct ValT_14280b870 { uint64_t a; uint64_t b; ValT_14280b870(const ValT_14280b870& o) : a(o.a), b(o.b) {} ValT_14280b870& operator=(const ValT_14280b870& o) { if (&o != this) { a = o.a; b = o.b; } return *this; } };

struct ScatterEntry_14280b870 {
    uint64_t key;
    ValT_14280b870 value;
    ScatterEntry_14280b870* next;
    ScatterEntry_14280b870(const uint64_t& newKey, const ValT_14280b870& newValue, ScatterEntry_14280b870* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_14280b870;
extern ScatterEntry_14280b870* BSTScatterTableKernel_GetNewEntry_2(ScatterTable_14280b870* table, ScatterEntry_14280b870* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_14280b870 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_14280b870* sentinel;
    bool SetAt(ScatterEntry_14280b870* entries, uint32_t hash, const uint64_t* key, const ValT_14280b870* value);
};

// src: PC_PDB_2019 0x14280b870
bool ScatterTable_14280b870::SetAt(ScatterEntry_14280b870* entries, uint32_t hash, const uint64_t* key, const ValT_14280b870* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_14280b870* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_14280b870(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_14280b870* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_14280b870* freeEntry = BSTScatterTableKernel_GetNewEntry_2(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterEntry_14280b870* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_14280b870(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_14280b870), entry, sizeof(ScatterEntry_14280b870));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_14280b870(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14280b870
