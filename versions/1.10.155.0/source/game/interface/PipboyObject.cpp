#include "f4_common.h"
#include "MemoryManager.h"
#include <vector>
#include "BSTArray.h"
#include "BSFixedString.h"
#include <string.h>
#include <intrin.h>
#include <new>
#include <stdint.h>

// @f4 0x140c312c0
// PipboyObject::PipboyObject   pipboyobject.cpp:27
namespace f4m_140c312d0 {
extern "C" uint32_t DAT_143785a04;
extern "C" uint32_t DAT_1436d13e4;
extern "C" void BSTArrayBase_ctor(BSTArrayBase* apBase);
extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apAllocator);

class PipboyValue {
public:
    PipboyValue(unsigned __int64 aParent);
    virtual void vfn0();

    uint32_t uiId;
    bool IsDirtyToGame;
    bool IsDirtyToCompanion;
    PipboyValue* pParentValue;
};

template <uint32_t* Sentinel>
struct ScatterTableStandin {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t uiCapacity;
    uint32_t uiFreeCount;
    uint32_t uiLastFree;
    void* pSentinel;
    uint64_t unk20;
    void* pEntries;

    ScatterTableStandin()
        : uiCapacity(0),
          uiFreeCount(0),
          uiLastFree(0),
          pSentinel(Sentinel),
          pEntries(0) {}
};

struct HeapArrayStandin {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    HeapArrayStandin() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
};

class PipboyObject : public PipboyValue {
public:
    PipboyObject(PipboyValue* apParent);

    ScatterTableStandin<&DAT_143785a04> MemberMap;
    ScatterTableStandin<&DAT_1436d13e4> AddedMemberIds;
    HeapArrayStandin RemovedMemberIds;
    bool bNewlyCreated;
};

// src: PC_PDB_2019 0x140c312d0
PipboyObject::PipboyObject(PipboyValue* apParent)
    : PipboyValue(reinterpret_cast<unsigned __int64>(apParent)),
      bNewlyCreated(true) {}
}   // namespace f4m_140c312d0

// @f4 0x140c31340
// PipboyObject::~PipboyObject   pipboyobject.cpp:32
namespace f4m_140c31350 {
// src: RTTI (PipboyObject : PipboyValue). Destructor: clears its entries (PipboyObject_Clear), destroys its array
// (+0x78) and its members at +0x50 (BSTScatterTableBase_dtor) and +0x20 (BSTScatterTableBase_dtor_2), then the PipboyValue part
// (PipboyValue_dtor).

void BSTArrayBase_dtor(BSTArrayBase* base) throw();                     // ~BSTArrayBase
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator) throw();       // ~BSTArrayHeapAllocator

class PipboyValue;
void PipboyValue_dtor(PipboyValue* value) throw();   // PipboyValue::~PipboyValue

// src: RTTI (PipboyValue)
class __declspec(novtable) PipboyValue
{
public:
    virtual ~PipboyValue() { PipboyValue_dtor(this); }

    char unk08[0x20 - 0x08];
};

struct NameMap140c31350
{
    ~NameMap140c31350() throw() { BSTScatterTableBase_dtor_2(); }
    void BSTScatterTableBase_dtor_2() throw();

    char unk00[0x30];
};

struct Member140c31350
{
    ~Member140c31350() throw() { BSTScatterTableBase_dtor(); }
    void BSTScatterTableBase_dtor() throw();

    char unk00[0x28];
};

struct PodArray140c31350
{
    ~PodArray140c31350() throw()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;   // 00
    BSTArrayBase base;                 // 10
};

// src: RTTI (PipboyObject)
class PipboyObject : public PipboyValue
{
public:
    virtual ~PipboyObject();
    void PipboyObject_Clear() throw();

    NameMap140c31350 names;     // 20
    Member140c31350 members;    // 50
    PodArray140c31350 order;    // 78
};

PipboyObject::~PipboyObject()
{
    PipboyObject_Clear();
}
}   // namespace f4m_140c31350

// @f4 0x140c313c0
// PipboyObject::RemoveMember   pipboyobject.cpp:51
namespace f4m_140c313d0 {
// PipboyObject::RemoveMember (0x140c313d0): drops a named member, recording its ID as removed.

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
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey, 0);
        return uiHash;
    }
};

template <>
struct BSTScatterTableDefaultHashPolicy<BSFixedString>
{
    unsigned int operator()(const BSFixedString& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)akKey.pData, 0);
        return uiHash;
    }
};

inline bool operator==(const BSFixedString& arLhs, const BSFixedString& arRhs) { return arLhs.pData == arRhs.pData; }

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
    template <class> friend class BSTScatterTableKernel;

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

private:
    void Rehash();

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
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor
    {
    };

    entry_type* GetNewEntry(entry_type* apEntries);

    template <class F>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor);

    // Hands the removed value to the caller.
    struct AlwaysMatchExtractValueFunctor
    {
        explicit AlwaysMatchExtractValueFunctor(value_type* apValue) : pValue(apValue) {}

        value_type* pValue;
    };

    template <class F>
    bool ConditionalRemoveAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, F& arFunctor);

    __forceinline void RemoveAtData(const key_type& akKey, unsigned __int64 aulData, value_type& arValue)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aulData, 0);
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
    }

    __forceinline void RemoveAtHash(const key_type& akKey, unsigned int auiHash, value_type& arValue)
    {
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        ConditionalRemoveAt(this->pEntries, auiHash, akKey, kFunctor);
    }

    __forceinline value_type RemoveAndGet(const key_type& akKey)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        value_type kValue;
        AlwaysMatchExtractValueFunctor kFunctor(&kValue);
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
        return kValue;
    }

    __forceinline void RemoveAt(const key_type& akKey, value_type& arValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
    }

    __forceinline void SetAt(const key_type& akKey, const value_type& akValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!SetAt(this->pEntries, uiHash, akKey, akValue, kFunctor))
            this->Rehash();
    }
};


// Stores the value under the key; false when the table must grow first.
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor)
{
    if (!apEntries)
        return false;
    entry_type* pBucket = &apEntries[auiHash & (this->uiCapacity - 1)];
    if (!pBucket->pNext)
    {
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
        pBucket->pNext = this->pSentinel;
        --this->uiFree;
        return true;
    }
    entry_type* pEntry = pBucket;
    do
    {
        if (pEntry->kKey == akKey)
        {
            pEntry->kValue = akValue;
            return true;
        }
        pEntry = pEntry->pNext;
    } while (pEntry != this->pSentinel);

    entry_type* pFree = GetNewEntry(apEntries);
    if (!pFree)
        return false;
    entry_type* pHome = &apEntries[typename Traits::hash_policy()(pBucket->kKey) & (this->uiCapacity - 1)];
    if (pBucket == pHome)
    {
        pFree->kKey = akKey;
        pFree->kValue = akValue;
        pFree->pNext = pBucket->pNext;
        pBucket->pNext = pFree;
    }
    else
    {
        entry_type* pPrev = pHome;
        while (pPrev->pNext != pBucket)
            pPrev = pPrev->pNext;
        memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
        pPrev->pNext = pFree;
        pBucket->pNext = this->pSentinel;
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
    }
    return true;
}

template <class Key, class Value>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                      BSTScatterTableDefaultHashPolicy<Key>,
                                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                      8> >
{
};

class PipboyValue
{
public:
    virtual ~PipboyValue();

    unsigned int GetId() const;

    unsigned int uiId;              // 08
    bool IsDirtyToGame;             // 0c
    bool IsDirtyToCompanion;        // 0d
    PipboyValue* pParentValue;      // 10
};

class PipboyObject : public PipboyValue
{
public:
    void RemoveMember(const BSFixedString& arName);

private:
    void RecordRemovedMember(unsigned int auiId);

public:
    BSTHashMap<BSFixedString, PipboyValue*> MemberMap;    // 18
};

// src: PC_PDB_2019 0x140c313d0
void PipboyObject::RemoveMember(const BSFixedString& arName)
{
    const BSFixedString* const& rpName = &arName;
    const unsigned __int64 ulData = (unsigned __int64)rpName->pData;
    PipboyValue* pmember = 0;
    MemberMap.RemoveAtData(*rpName, ulData, pmember);
    if (pmember)
    {
        RecordRemovedMember(pmember->GetId());
        delete pmember;
    }
}
}   // namespace f4m_140c313d0

// @f4 0x140c31450
// PipboyObject::Clear   pipboyobject.cpp:64
namespace f4m_140c31460 {
class BSFixedString
{
public:
    ~BSFixedString();
    const char* pString;
};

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
class BSTScatterTableKernel
{
public:
    static void NoOpFunctor(const typename Traits::key_type& arKey, const typename Traits::value_type& arValue);
};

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

    // Destroy every entry and keep the storage.
    void Clear()
    {
        if (pEntries)
        {
            entry_type* pEntry = pEntries;
            unsigned int uiCount = uiCapacity;
            while (uiCount)
            {
                --uiCount;
                if (pEntry->pNext)
                {
                    BSTScatterTableKernel<Traits>::NoOpFunctor(pEntry->kKey, pEntry->kValue);
                    pEntry->pNext = 0;
                    pEntry->kKey.~key_type();
                }
                ++pEntry;
            }
        }
        else
        {
            uiCapacity = 0;
        }
        uiFree = uiCapacity;
        uiGood = uiCapacity;
    }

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

template <class Key, template <class> class HashPolicy>
class BSTSet
{
public:
    char cTableData[0x30];
};

// src: reasoned names (vtable, id and dirty flag, parent)
class PipboyValue
{
public:
    virtual ~PipboyValue();
    virtual void ClearDirtyToGame();

    unsigned int GetId() const;

    unsigned int uiID;
    bool bDirtyToGame;
    PipboyValue* pParent;
};

class PipboyObject : public PipboyValue
{
public:
    void Clear();

private:
    void RecordRemovedMember(unsigned int auiID);

public:
    BSTHashMap<BSFixedString, PipboyValue*, BSTDefaultScatterTable> MemberMap;
    BSTSet<unsigned int, BSTScatterTableDefaultHashPolicy> AddedMemberIds;
};

// src: PC_PDB_2019 0x140c31460
void PipboyObject::Clear()
{
    for (BSTHashMap<BSFixedString, PipboyValue*, BSTDefaultScatterTable>::const_iterator it = MemberMap.begin(); it != MemberMap.end(); ++it)
    {
        PipboyValue* pValue = 0;
        if (it.operator->())
            pValue = it->kValue;
        RecordRemovedMember(pValue->GetId());
        delete pValue;
    }
    MemberMap.Clear();
}
}   // namespace f4m_140c31460

// @f4 0x140c31570
// PipboyObject::ClearDirtyToGame   pipboyobject.cpp:99
namespace f4m_140c31580 {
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

template <class Key, template <class> class HashPolicy>
class BSTSet
{
public:
    char cTableData[0x30];
};

// src: reasoned names (vtable, parent and id before the dirty flag)
class PipboyValue
{
public:
    virtual ~PipboyValue();
    virtual void ClearDirtyToGame();

    unsigned int uiID;
    bool bDirtyToGame;
    PipboyValue* pParent;
};

class PipboyObject : public PipboyValue
{
public:
    virtual void ClearDirtyToGame();

    BSTHashMap<BSFixedString, PipboyValue*, BSTDefaultScatterTable> MemberMap;
    BSTSet<unsigned int, BSTScatterTableDefaultHashPolicy> AddedMemberIds;
};

// src: PC_PDB_2019 0x140c31580
void PipboyObject::ClearDirtyToGame()
{
    bDirtyToGame = false;
    for (BSTHashMap<BSFixedString, PipboyValue*, BSTDefaultScatterTable>::const_iterator it = MemberMap.begin(), itEnd = MemberMap.end(); it != itEnd; ++it)
    {
        if (it->kValue->bDirtyToGame)
            it->kValue->ClearDirtyToGame();
    }
}
}   // namespace f4m_140c31580

// @f4 0x140c31760
// PipboyObject::SerializeChanges   pipboyobject.cpp:138
namespace f4m_140c31770 {
class BSByteBuffer;
class BSBinarySerializer {
public:
  BSByteBuffer *buffer;
};
class BSFixedString {
public:
  const char *text;
};
class PipboyValue {
public:
  virtual ~PipboyValue();
  virtual void CleanDirtyToGame();
  virtual void Serialize(void *);
  virtual void SerializeChanges(BSBinarySerializer &, bool);
  virtual unsigned char GetType();
  virtual void NotifyChange();
  unsigned id;
  bool dirtyGame, dirtyCompanion;
  PipboyValue *parent;
};
extern void PipboyValue_SerializeChanges(PipboyValue *, BSBinarySerializer &, bool);
extern unsigned PipboyValue_GetId(const PipboyValue *);
extern void BSByteBuffer_Write(BSByteBuffer *, const void *, unsigned __int64);
extern void BSCRC32_GenerateCRC(unsigned &, unsigned, unsigned);
extern unsigned BSFixedString_QLength(const BSFixedString *);
extern const char *BSFixedString_QString(const BSFixedString *);
extern unsigned __int64 BSBinarySerializer_Serialize(BSBinarySerializer *, const char *,
                                      unsigned __int64);
extern void BSTScatterTableKernel_NoOpFunctor(const unsigned &, const unsigned &);
inline void writeCount(BSBinarySerializer &out, unsigned short n) {
  BSByteBuffer_Write(out.buffer, &n, sizeof(n));
}
struct Member {
  BSFixedString name;
  PipboyValue *value;
  Member *next;
};
struct Id {
  unsigned key;
  Id *next;
};
template <class Entry> struct Table {
  unsigned policy, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  unsigned count() const { return capacity - freeCount; }
};
struct Visitor {
  bool &full;
  BSBinarySerializer &serializer;
};
extern void BSTScatterTableBase_ForEachImpl(Table<Member> *, Visitor &);
struct RemovedIds : BSTArrayHeapAllocator, BSTArrayBase {
  void clear() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  unsigned *begin() { return size == 0 ? 0 : static_cast<unsigned *>(data); }
  unsigned *end() {
    return size == 0 ? 0 : static_cast<unsigned *>(data) + size;
  }
};
struct MemberIterator {
  Member *item;
  Member *limit;
  enum Position { First, End };
  MemberIterator(const Table<Member> &table, Position position)
      : item(0), limit(0) {
    if (position == First) {
      if (table.entries) {
        limit = table.entries + table.capacity;
        item = table.entries;
        skip();
      }
    } else {
      item = table.entries ? table.entries + table.capacity : 0;
      limit = item;
    }
  }
  bool occupiedOrEnd() const { return item >= limit || item->next != 0; }
  void skip() {
    while (!occupiedOrEnd())
      ++item;
  }
  Member &operator*() const { return *item; }
  MemberIterator &operator++() {
    do {
      ++item;
    } while (item < limit && !item->next);
    return *this;
  }
  bool operator!=(const MemberIterator &rhs) const { return item != rhs.item; }
};
struct ObjectMembers {
  void *policy;
  Table<Member> table;
  MemberIterator begin() const {
    return MemberIterator(table, MemberIterator::First);
  }
  MemberIterator end() const {
    return MemberIterator(table, MemberIterator::End);
  }
};
struct AddedIds {
  void *policy;
  Table<Id> table;
  bool contains(const unsigned &key) const {
    unsigned crc;
    BSCRC32_GenerateCRC(crc, key, 0);
    if (table.entries) {
      Id *entry = table.entries + (crc & (table.capacity - 1));
      if (entry && entry->next) {
        do {
          if (entry->key == key)
            return true;
          entry = entry->next;
        } while (entry && entry != table.sentinel);
      }
    }
    return false;
  }
  void clear() {
    Id *entry = table.entries;
    if (entry) {
      for (unsigned i = table.capacity; i--; ++entry) {
        if (entry->next) {
          BSTScatterTableKernel_NoOpFunctor(entry->key, entry->key);
          entry->next = 0;
        }
      }
    } else
      table.capacity = 0;
    table.freeIndex = table.freeCount = table.capacity;
  }
};
class PipboyObject : public PipboyValue {
  ObjectMembers MemberMap;
  AddedIds AddedMemberIds;
  RemovedIds RemovedMemberIds;
  bool bNewlyCreated;

public:
  virtual void SerializeChanges(BSBinarySerializer &, bool);
};
// src: PC_PDB_2019 0x140c31770
void PipboyObject::SerializeChanges(BSBinarySerializer &arSerializer,
                                    bool abFullSerialize) {
  {
    Visitor visitor = {abFullSerialize, arSerializer};
    BSTScatterTableBase_ForEachImpl(&MemberMap.table, visitor);
  }
  bool added = AddedMemberIds.table.count() != 0;
  bool removed = RemovedMemberIds.size != 0;
  if (!added && !removed && !abFullSerialize && !bNewlyCreated) {
    dirtyCompanion = false;
    return;
  }
  PipboyValue_SerializeChanges(this, arSerializer, abFullSerialize);
  unsigned n =
      abFullSerialize ? MemberMap.table.count() : AddedMemberIds.table.count();
  writeCount(arSerializer, static_cast<unsigned short>(n));
  if (added || abFullSerialize) {
    for (auto &entry : MemberMap) {
      unsigned id = PipboyValue_GetId(entry.value);
      if (abFullSerialize || AddedMemberIds.contains(id)) {
        BSByteBuffer_Write(arSerializer.buffer, &id, sizeof(id));
        const BSFixedString &name = entry.name;
        const unsigned length = BSFixedString_QLength(&name);
        BSBinarySerializer_Serialize(&arSerializer, BSFixedString_QString(&name), length);
      }
    }
  }
  unsigned deleted = abFullSerialize ? 0 : RemovedMemberIds.size;
  writeCount(arSerializer, static_cast<unsigned short>(deleted));
  if (removed && !abFullSerialize)
    for (auto &value : RemovedMemberIds)
      BSByteBuffer_Write(arSerializer.buffer, &value, sizeof(value));
  AddedMemberIds.clear();
  RemovedMemberIds.clear();
  bNewlyCreated = false;
}
}   // namespace f4m_140c31770

// @f4 0x140c31c40
// PipboyObject::RecordRemovedMember   pipboyobject.cpp:84
namespace f4m_140c31c50 {
namespace BSCRC32 {
void GenerateCRC(unsigned& crc, unsigned value, unsigned seed);
}

class PipboyValue {
public:
    virtual ~PipboyValue();

protected:
    void SetDirty();

private:
    unsigned uiId;
    bool IsDirtyToGame;
    bool IsDirtyToCompanion;
    PipboyValue* pParentValue;
};

template <class Key>
struct BSTSet {
    struct Entry {
        Key id;
        Entry* next;
    };

    uintptr_t traitsState;
    unsigned reserved;
    unsigned capacity;
    unsigned freeCount;
    unsigned lastFree;
    Entry* sentinel;
    uintptr_t allocatorState;
    Entry* entries;

    Entry* GetBucket(unsigned crc) const
    {
        Entry* buckets = entries;
        return buckets ? buckets + (crc & (capacity - 1)) : nullptr;
    }

    bool Contains(Entry* entry, Key id) const
    {
        if (entry && entry->next) {
            do {
                if (entry->id == id)
                    return true;
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
        return false;
    }
};

template <class T>
class BSTArray {
    BSTArrayHeapAllocator storage;
    BSTArrayBase array;

public:
    void PushBack(const T& value)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&storage);
        unsigned index = array.AddUninitialized(allocator, storage.capacity, sizeof(T));
        if (index != static_cast<unsigned>(-1))
            new (static_cast<T*>(storage.data) + index) T(value);
    }
};

class BSFixedString {
    const char* data;
};

template <class Key, class Value>
struct BSTHashMap {
    struct Entry {
        Key key;
        Value value;
        Entry* next;
    };

    uintptr_t traitsState;
    unsigned reserved;
    unsigned capacity;
    unsigned freeCount;
    unsigned lastFree;
    Entry* sentinel;
    uintptr_t allocatorState;
    Entry* entries;
};

class PipboyObject : public PipboyValue {
    void RecordRemovedMember(unsigned id);

    BSTHashMap<BSFixedString, PipboyValue*> MemberMap;
    BSTSet<unsigned> AddedMemberIds;
    BSTArray<unsigned> RemovedMemberIds;
    bool bNewlyCreated;
};

// src: PC_PDB_2019 0x140c31c50
void PipboyObject::RecordRemovedMember(unsigned id)
{
    {
        BSTSet<unsigned>& addedIds = AddedMemberIds;
        unsigned crc;
        BSCRC32::GenerateCRC(crc, id, 0);
        BSTSet<unsigned>::Entry* entry;
        if (addedIds.entries && addedIds.Contains(entry = addedIds.GetBucket(crc), id)) {
            BSCRC32::GenerateCRC(crc, id, 0);
            if (addedIds.entries) {
                entry = addedIds.GetBucket(crc);
                if (entry->next) {
                    decltype(entry) previous = nullptr;
                    do {
                        if (entry->id == id) {
                            auto next = entry->next;
                            if (next == addedIds.sentinel) {
                                if (previous)
                                    previous->next = addedIds.sentinel;
                                entry->next = nullptr;
                                ++addedIds.freeCount;
                                break;
                            }

                            entry->next = nullptr;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
                            next->next = nullptr;
                            ++addedIds.freeCount;
                            break;
                        }
                        previous = entry;
                        entry = entry->next;
                    } while (entry != addedIds.sentinel);
                }
            }
        } else {
            RemovedMemberIds.PushBack(id);
        }
    }

    SetDirty();
}
}   // namespace f4m_140c31c50

// @f4 0x140c31d90
// <lambda_80efccc5ac9912b67b71b9e7bff8b951>::operator()   pipboyobject.cpp:103
namespace f4m_140c31da0 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_80efccc5_op_call(char* arg0, char* arg1, char* arg2)
{
    uint8_t value1 = *reinterpret_cast<uint8_t*>((arg2 + 0xC));
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(arg2);
        (*reinterpret_cast<void (***)(char*)>(arg2))[1](arg2);
    }
    return 1;
}
}   // namespace f4m_140c31da0

// @f4 0x140c31dc0
// <lambda_80efccc5ac9912b67b71b9e7bff8b951>::<helper_func_cdecl>   pipboyobject.cpp:109
namespace f4m_140c31dd0 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_80efccc5(char* arg0, char* arg1)
{
    uint8_t value1 = *reinterpret_cast<uint8_t*>((arg1 + 0xC));
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(arg1);
        (*reinterpret_cast<void (***)(char*)>(arg1))[1](arg1);
    }
    return 1;
}
}   // namespace f4m_140c31dd0

// @f4 0x140c31e20
// <lambda_63c6167759fece38594d41a7dc357c7f>::operator()   pipboyobject.cpp:141
namespace f4m_140c31e30 {
struct FlagHolder
{
    uint8_t value;
};

struct SourceObject
{
    FlagHolder* unknown000;
    void* unknown008;
};

struct TargetInterface
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018(void* value, uint8_t flag) = 0;

    uint8_t unknown008_data[0x05];
    uint8_t unknown00d;
};

int lambda_63c61677_op_call(SourceObject* object, void* owner, TargetInterface* target)
{
    uint8_t flag = object->unknown000->value;
    if (flag != 0 || target->unknown00d != 0)
    {
        target->unknown018(object->unknown008, flag);
    }
    return 1;
}
}   // namespace f4m_140c31e30

// @f4 0x140c31e80
// <lambda_0001852ea0a58cd00e582edbee05dddb>::operator()   pipboyobject.cpp:164
namespace f4m_140c31e90 {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1
    };
}

class BSFixedString
{
public:
    unsigned int QLength() const;
    const char* QString() const;

    void* data;
};

class BSByteBuffer
{
public:
    void Write(const void* source, unsigned __int64 size);
};

class BSBinarySerializer
{
public:
    unsigned __int64 Serialize(const char* text, unsigned __int64 length);

    BSByteBuffer* buffer;  // 00
};

class PipboyValue
{
public:
    unsigned int GetId() const;
};

struct MemberIdEntry
{
    unsigned int key;       // 00
    MemberIdEntry* next;    // 08
};

struct MemberIdSet
{
    uint32_t unk00;           // 00
    uint32_t capacity;        // 04
    uint32_t free;            // 08
    uint32_t good;            // 0C
    MemberIdEntry* sentinel;  // 10
    void* allocator;          // 18
    MemberIdEntry* entries;   // 20
};

struct PipboyObjectData
{
    uint8_t unk00[0x50];
    MemberIdSet memberIds;  // 50
};

struct SerializeMembersClosure
{
    const bool* full;                  // 00
    const PipboyObjectData* object;    // 08
    BSBinarySerializer* serializer;    // 10

    BSContainer::ForEachResult lambda_0001852e_op_call(const BSFixedString& arKey, PipboyValue* apMember) const;
};

// Writes the member id and name when every member is sent or the id is in the object set.
BSContainer::ForEachResult SerializeMembersClosure::lambda_0001852e_op_call(const BSFixedString& arKey, PipboyValue* apMember) const
{
    unsigned int uimemberId = apMember->GetId();
    bool send = *full;
    if (!send)
    {
        const PipboyObjectData* data = object;
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, uimemberId, 0);
        if (data->memberIds.entries)
        {
            MemberIdEntry* entry = &data->memberIds.entries[crc & (data->memberIds.capacity - 1)];
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == uimemberId)
                    {
                        send = true;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != data->memberIds.sentinel);
            }
        }
    }
    if (send)
    {
        serializer->buffer->Write(&uimemberId, sizeof(uimemberId));
        serializer->Serialize(arKey.QString(), arKey.QLength());
    }
    return BSContainer::Continue;
}
}   // namespace f4m_140c31e90

// @f4 0x140c31f60
// <lambda_7c121ccffc7c1a3acfe6d154bcedae5a>::operator()   pipboyobject.cpp:183
namespace f4m_140c31f70 {
struct Owner;
struct Item;
void BSByteBuffer_Write(Owner* owner, Item* item, uint32_t kind);

// Hands each item to the captured owner as kind 4; always continues.
int lambda_7c121ccf_op_call(Owner*** capture, Item* item)
{
    BSByteBuffer_Write(**capture, item, 4);
    return 1;
}
}   // namespace f4m_140c31f70

// @f4 0x140c31f80
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,PipboyValue *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:606
namespace f4m_140c31f90 {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (dtor name)
class BSFixedString {
public:
    BSFixedString(const char* string);
    ~BSFixedString();
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

struct ScatterTableEntry140c31f90
{
    BSFixedString key;
    uint64_t value;
    ScatterTableEntry140c31f90* next;
};

struct ScatterTable140c31f90
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry140c31f90* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks and destroys the entry)
bool ScatterTable_Remove_140c31f90(ScatterTable140c31f90* table, ScatterTableEntry140c31f90* entries, uint32_t hash, const BSFixedString* key, uint64_t** value)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry140c31f90* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry140c31f90* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    **value = entry->value;
                    ScatterTableEntry140c31f90* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                        entry->key.~BSFixedString();
                    } else {
                        entry->next = 0;
                        entry->key.~BSFixedString();
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140c31f90

// @f4 0x140c320b0
// BSTArray<unsigned int,BSTArrayHeapAllocator>::ForEach<<lambda_7c121ccffc7c1a3acfe6d154bcedae5a> >   bstarray.h:700
namespace f4m_140c320c0 {
struct UIntArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    bool empty() const { return base.size == 0; }
    const uint32_t* begin() const { return empty() ? 0 : static_cast<const uint32_t*>(allocator.data); }
    const uint32_t* end() const { return empty() ? 0 : static_cast<const uint32_t*>(allocator.data) + base.size; }
};

struct Archive {
    void* stream;
};

struct Writer {
    Archive* archive;
};

void BSByteBuffer_Write(void* stream, const void* data, uint32_t length);

uint32_t BSTArray_ForEach(const UIntArray* array, Writer* writer)
{
    const uint32_t* begin = array->begin();
    const uint32_t* end = array->end();
    for (const uint32_t* item = begin; item != end; ++item) {
        BSByteBuffer_Write(writer->archive->stream, item, sizeof(*item));
    }
    return 1;
}
}   // namespace f4m_140c320c0

// @f4 0x140c32130
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,PipboyValue *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:1505
namespace f4m_140c32140 {
struct Entry {
    void* key;
    void* value;
    Entry* next;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && !current->next; }

struct Iterator {
    Entry* current;
    Entry* limit;

    void Skip()
    {
        while (IsEmpty(current, limit))
            current++;
    }
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint8_t pad[0x18];
    Entry* entries;

    Iterator begin()
    {
        Iterator it = { 0, 0 };
        if (entries) {
            it.current = entries;
            it.limit = entries + count;
            it.Skip();
        }
        return it;
    }

    Entry* end()
    {
        if (entries)
            return entries + count;
        return 0;
    }
};

extern int lambda_0001852e_op_call(void* visitor, Entry* entry, void* value);

// Calls a visitor on each used entry of a hash table until it returns something other than 1.
void BSTScatterTableBase_ForEachImpl_2(Table* table, void* visitor)
{
    Iterator it = table->begin();
    Entry* end = table->end();
    int result = 1;
    while (it.current != end && result == 1) {
        result = lambda_0001852e_op_call(visitor, it.current, it.current->value);
        do {
            it.current++;
        } while (it.current < it.limit && !it.current->next);
    }
}
}   // namespace f4m_140c32140

// @f4 0x140c321d0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,PipboyValue *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:1505
namespace f4m_140c321e0 {
struct Entry_140c321e0 {
    uint64_t key;
    struct Obj_140c321e0* val;
    Entry_140c321e0* next;
};

struct Iter_140c321e0 {
    Entry_140c321e0* cur;
    Entry_140c321e0* end;

    Iter_140c321e0(Entry_140c321e0* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct Table_140c321e0 {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    Entry_140c321e0* entries;

    Iter_140c321e0 Begin() const {
        return Iter_140c321e0(entries, cap);
    }

    Entry_140c321e0* End() const {
        return entries ? entries + cap : 0;
    }
};

struct Obj_140c321e0 {
    virtual void Pad0() = 0;
    virtual void Pad1() = 0;
    virtual void Pad2() = 0;
    virtual void Call3(void* arg, bool flag) = 0;
    uint8_t pad08[5];
    uint8_t b0d;
};
struct Visitor_140c321e0 {
    bool* pFlag;
    void* arg;
};

// Iterates occupied hash-table entries and invokes the entry visitor.
// src: PC_PDB_2019 0x140c321e0
void Traverse_140c321e0(Table_140c321e0* table, Visitor_140c321e0* vis) {
    Iter_140c321e0 it = table->Begin();
    Entry_140c321e0* end = table->End();
    while (it.cur != end) {
        Obj_140c321e0* obj = it.cur->val;
        bool f = *vis->pFlag;
        if (f || obj->b0d) {
            obj->Call3(vis->arg, f);
        }
        it.Advance();
    }
}
}   // namespace f4m_140c321e0

// @f4 0x140c32280
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,PipboyValue *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:1505
namespace f4m_140c32290 {
struct _140c32290_Obj {
    void (**vtbl)(...);
    uint32_t pad08;
    uint8_t bFlag;
    void Call8() {
        reinterpret_cast<void (*)(_140c32290_Obj*)>(vtbl[1])(this);
    }
};
struct _140c32290_Entry {
    uint64_t key;
    _140c32290_Obj* val;
    _140c32290_Entry* next;
};

struct _140c32290_Iter {
    _140c32290_Entry* cur;
    _140c32290_Entry* end;

    _140c32290_Iter(_140c32290_Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct _140c32290_Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    _140c32290_Entry* entries;

    _140c32290_Iter Begin() const {
        return _140c32290_Iter(entries, cap);
    }

    _140c32290_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries and invokes the entry visitor.
// src: PC_PDB_2019 0x140c32290
void _140c32290_TraverseEntries(_140c32290_Table* table) {
    _140c32290_Iter it = table->Begin();
    _140c32290_Entry* end = table->End();
    while (it.cur != end) {
        if (it.cur->val->bFlag) {
            it.cur->val->Call8();
        }
        it.Advance();
    }
}
}   // namespace f4m_140c32290

// @f4 0x140c32310
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,PipboyValue *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:962
namespace f4m_140c32320 {
struct Slot {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Slot* data;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void BSFixedString_dtor(Slot* slot);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback over each occupied slot, optionally frees the storage, then syncs the counters.
void BSTScatterTableBase_KillTable(Container* container, void (*callback)(Slot*, void**), bool release)
{
    Slot* slot = container->data;
    if (slot) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (slot->field_10) {
                    callback(slot, &slot->field_08);
                    slot->field_10 = 0;
                    BSFixedString_dtor(slot);
                }
                ++slot;
            } while (remaining != 0);
        }
        if (release) {
            void* memory = container->data;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
            container->count = 0;
            container->data = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace f4m_140c32320

// @f4 0x140c323d0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,PipboyValue *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:438
namespace f4m_140c323e0 {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry_140c323e0
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry_140c323e0* m_next;     // 10

	ScatterEntry_140c323e0(const BSFixedString& a_key, void* const& a_value, ScatterEntry_140c323e0* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC_2(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry(ScatterEntry_140c323e0* a_entry, ScatterEntry_140c323e0* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable_140c323e0
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry_140c323e0* m_eolPtr;   // 10

	ScatterEntry_140c323e0* BSTScatterTableKernel_GetNewEntry(ScatterEntry_140c323e0* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry_140c323e0* Find(ScatterEntry_140c323e0* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry_140c323e0* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt(ScatterEntry_140c323e0* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable_140c323e0::BSTScatterTableKernel_SetAt(ScatterEntry_140c323e0* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry_140c323e0* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry_140c323e0(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry_140c323e0* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry_140c323e0* freeEntry = BSTScatterTableKernel_GetNewEntry(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC_2(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry_140c323e0* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry_140c323e0* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry_140c323e0), entry, sizeof(ScatterEntry_140c323e0));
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
}   // namespace f4m_140c323e0

// @f4 0x140c32540
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,PipboyValue *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:1058
namespace f4m_140c32550 {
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
}   // namespace f4m_140c32550

// @f4 0x140c32670
// BSTScatterTableDefaultKVStorage<BSFixedString,PipboyValue *>::BSTScatterTableDefaultKVStorage<BSFixedString,PipboyValue *>   bstscattertable.h:1611
namespace f4m_140c32680 {
void BSFixedString_ctor(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_ctor(void* apArg1, void* apArg2, void* apArg3)
{
    BSFixedString_ctor(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_140c32680

// @f4 0x140c326a0
// BSTScatterTableEntry<BSFixedString,PipboyValue *,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<BSFixedString,PipboyValue *,BSTScatterTableDefaultKVStorage>   bstscattertable.h:70
namespace f4m_140c326b0 {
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
}   // namespace f4m_140c326b0

// @f4 0x140c32780
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,PipboyValue *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:1024
namespace f4m_140c32790 {
struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

struct EntryTable
{
    uint32_t unknown000;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint8_t unknown010[0x10];
    TableEntry* entries;
};

struct MemoryPool;

void BSTScatterTableKernel_NoOpFunctor_2(TableEntry* entry, void** value);
void BSFixedString_dtor(TableEntry* entry);
void MemoryManager_UpdateInitState(MemoryPool* pool, int* initState);
void MemoryManager_Deallocate(MemoryPool* pool, void* memory, int flags);  // MemoryManager::Deallocate (src: CommonLibF4 id 1582181)

extern MemoryPool DAT_1438cc980;  // g_mainHeap (src: F4SE 0.6.23 GameAPI.cpp)
extern int DAT_1438cce00;

inline void FreeMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
}

// Releases every used entry, frees the entry block and leaves the table empty.
void BSTScatterTableBase_dtor_2(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry != NULL)
    {
        uint32_t remaining = table->capacity;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                BSTScatterTableKernel_NoOpFunctor_2(entry, &entry->value);
                entry->next = NULL;
                BSFixedString_dtor(entry);
            }
            ++entry;
        }

        FreeMemory(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = NULL;
        table->lastFree = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->lastFree = 0;
    }
}
}   // namespace f4m_140c32790

// @f4 0x140c32920
// BSTScatterTableEntry<BSFixedString,PipboyValue *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140c32930 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedString_dtor(apArg1, apArg2);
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
}   // namespace f4m_140c32930

// @f4 0x140c32980
// PipboyObject::`scalar deleting destructor'
namespace f4m_140c32990 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class PipboyObject;

void PipboyObject_dtor(PipboyObject* object);  // PipboyObject's destructor

// src: RTTI (slot 0 of PipboyObject's vtable, .?AVPipboyObject@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PipboyObject* object, unsigned int flags)
{
    PipboyObject_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c32990

// @f4 0x140c329e0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString,PipboyValue *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140c329f0 {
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
}   // namespace f4m_140c329f0

// @f4 0x140c32b60
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,PipboyValue *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:209
namespace f4m_140c32b70 {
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
}   // namespace f4m_140c32b70

// @f4 0x140c32bb0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString,PipboyValue *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140c32bc0 {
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
}   // namespace f4m_140c32bc0

// @f4 0x140c32d00
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,PipboyValue *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:236
namespace f4m_140c32d10 {
// BSTScatterTableEntry<BSFixedString, PipboyValue*>: one slot of the hash table.
struct BSFixedStringPipboyValueEntry {
    void* key;
    void* value;
    BSFixedStringPipboyValueEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values PipboyValue*: the counts of a hash table.
struct BSFixedStringPipboyValueEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringPipboyValueEntry* GetNewEntry(BSFixedStringPipboyValueEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringPipboyValueEntry* BSFixedStringPipboyValueEntryKernel::GetNewEntry(BSFixedStringPipboyValueEntry* entries)
{
    BSFixedStringPipboyValueEntry* entry = nullptr;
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
}   // namespace f4m_140c32d10

// @f4 0x140c32d80
// PipboyObject::GetType   pipboyobject.h:84
namespace f4m_140c32d90 {
unsigned char PipboyObject_GetType(void* self)
{
    return 8;
}
}   // namespace f4m_140c32d90

// @f4 0x140c32d90
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,PipboyValue *,BSTDefaultScatterTable<BSFixedString,PipboyValue *> > >::GetValue   bsthashmap.h:394
namespace f4m_140c32da0 {
struct StandInStruct {
    uint64_t field0;
    uint64_t field8;
};

void BSTHashMapBase_GetValue(uint64_t* a, StandInStruct* b, uint64_t* c)
{
    uint64_t* ptr = (uint64_t*)b->field0;
    if (ptr != 0)
    {
        *c = ptr[1];
    }
}
}   // namespace f4m_140c32da0

// @f4 0x140c32db0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,PipboyValue *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:1369
namespace f4m_140c32dc0 {
struct StandInStruct {
    uint64_t field0;
    uint64_t field8;
};

void BSTScatterTableBase_GetValueImpl(uint64_t* a, StandInStruct* b, uint64_t* c)
{
    uint64_t* ptr = (uint64_t*)b->field0;
    if (ptr != 0)
    {
        *c = ptr[1];
    }
}
}   // namespace f4m_140c32dc0

// @f4 0x140c32dd0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,PipboyValue *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:217
namespace f4m_140c32de0 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_140c32de0

// @f4 0x140c32df0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,PipboyValue *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:701
namespace f4m_140c32e00 {
struct ArrayObject
{
    int32_t unk0;   
    int32_t count;  
};

void BSTScatterTableKernel_InitializeTable(ArrayObject* obj, void** data)
{
    if (!data)
        return;
    if (obj->count == 0)
        return;

    void** p = (void**)((uint8_t*)data + 0x10);
    int count = obj->count;
    while (count--)
    {
        *p = nullptr;
        p = (void**)((uint8_t*)p + 0x18);
    }
}
}   // namespace f4m_140c32e00

// @f4 0x140c32e10
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,PipboyValue *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:148
namespace f4m_140c32e20 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_2()
{
}
}   // namespace f4m_140c32e20

// @f4 0x140c32e20
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,PipboyValue *,BSTDefaultScatterTable<BSFixedString,PipboyValue *> > >::QSize   bsthashmap.h:309
namespace f4m_140c32e30 {
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int BSTHashMapBase_QSize(const int* bounds)
{
    return bounds[3] - bounds[4];
}
}   // namespace f4m_140c32e30

// @f4 0x140c32e30
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,PipboyValue *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:1243
namespace f4m_140c32e40 {
struct Record_140c32e40
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int BSTScatterTableBase_QSizeImpl(const Record_140c32e40* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace f4m_140c32e40

// @f4 0x140c32e40
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,PipboyValue *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:163
namespace f4m_140c32e50 {
extern char DAT_143785a04;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr() const
{
    return &DAT_143785a04;
}
}   // namespace f4m_140c32e50

// @f4 0x140c32e50
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,PipboyValue *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:916
namespace f4m_140c32e60 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint64_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_2(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash();
};

void BSTScatterTable::BSTScatterTableBase_Rehash() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_2(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_140c32e60

// @f4 0x140c32f60
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,PipboyValue *,BSTDefaultScatterTable<BSFixedString,PipboyValue *> > >::RemoveAt   bsthashmap.h:228
namespace f4m_140c32f70 {
// BSTHashMapBase_RemoveAt: hashes a pointer key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_2(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_140c32f70
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
};

struct Owner_140c32f70
{
	void*           vtbl;   // 00
	Table_140c32f70 table;  // 08

	void BSTHashMapBase_RemoveAt(void* const& a_key, void* a_value);
};
void Owner_140c32f70::BSTHashMapBase_RemoveAt(void* const& a_key, void* a_value)
{
	Table_140c32f70* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC_2(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt(t->entries, hash, a_key, value);
}
}   // namespace f4m_140c32f70

// @f4 0x140c32fc0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,PipboyValue *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:681
namespace f4m_140c32fd0 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt(a, b, c, d, &value);
}
}   // namespace f4m_140c32fd0

// @f4 0x140c32ff0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,PipboyValue *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:1150
namespace f4m_140c33000 {
// BSTScatterTableBase_RemoveAtImpl: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_2(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_140c33000
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
	void BSTScatterTableBase_RemoveAtImpl(void* const& a_key, void* a_value);
};

void Table_140c33000::BSTScatterTableBase_RemoveAtImpl(void* const& a_key, void* a_value)
{
	Table_140c33000* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_2(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt(t->entries, hash, a_key, value);
}
}   // namespace f4m_140c33000

// @f4 0x140c33060
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,PipboyValue *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:370
namespace f4m_140c33070 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
class BSTScatterTable {
public:
    // src: modding community
    struct Entry {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertNoGrow instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_2(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* BSTScatterTableKernel_GetNewEntry(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::BSTScatterTableKernel_SetAt_2(Entry* entries, uint32_t hash, const Entry* entry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = BSTScatterTableKernel_GetNewEntry(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC_2(&existingHash, bucket->key, 0);
            Entry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(Entry), entry, sizeof(Entry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(Entry), bucket, sizeof(Entry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace f4m_140c33070

// @f4 0x140c331b0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,PipboyValue *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:1077
namespace f4m_140c331c0 {
struct HashMap_140c331c0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_140c331c0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_140c331c0* map);

void BSTScatterTableBase_SetAtImpl_2(HashMap_140c331c0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_140c331c0
