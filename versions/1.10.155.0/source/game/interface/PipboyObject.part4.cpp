#include "f4_common.h"
#include "MemoryManager.h"
#include <vector>
#include "BSTArray.h"
#include "BSFixedString.h"
#include <string.h>
#include <intrin.h>
#include <new>
#include <stdint.h>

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
