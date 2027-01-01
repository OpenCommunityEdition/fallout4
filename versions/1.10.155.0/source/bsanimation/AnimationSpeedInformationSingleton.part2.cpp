#include "f4_common.h"
#include "BSSpinLock.h"
#include <stdlib.h>

// @f4 0x14164bd30
// AnimationSpeedInformationHelperSingleton::AddSpeedInformationForSubgraph   animationspeedinformationsingleton.cpp:60
namespace f4m_14164bd40 {
// src: PC_PDB_2019 0x14164bd40 (function name, parameters)
// src: PDB 1.10.155 (class, struct, member, method and template argument names of the stand-in types; untouched ranges are gaps named by their offset)

class AnimationSpeedInformation;

namespace BSCRC32
{
    // src: PC_PDB_2019 0x141b10830
    void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
}

// src: PDB 1.10.155 (struct, member)
struct SubgraphIdentifier
{
    unsigned __int64 ulIdentifier;
};

// src: PC_PDB_2019 0x141b10930, 0x141b10bf0, 0x141b109b0, 0x141b10c00; src: PDB 1.10.155 (its members). A private
// stand-in: the kit's BSReadWriteLock header is flag-only and does not declare these members.
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();
    void LockForWrite();
    void UnlockWrite();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// src: PDB 1.10.155 (struct template BSAutoLockReadLockPolicy: Lock and Unlock)
template <class TLockObj>
struct BSAutoLockReadLockPolicy
{
    static void Lock(TLockObj& aLock) { aLock.LockForRead(); }
    static void Unlock(TLockObj& aLock) { aLock.UnlockRead(); }
};

// src: PDB 1.10.155 (struct template BSAutoLockWriteLockPolicy: Lock and Unlock)
template <class TLockObj>
struct BSAutoLockWriteLockPolicy
{
    static void Lock(TLockObj& aLock) { aLock.LockForWrite(); }
    static void Unlock(TLockObj& aLock) { aLock.UnlockWrite(); }
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& aKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, *reinterpret_cast<const unsigned __int64*>(&aKey), 0);
        return uiHash;
    }
};

// src: PDB 1.10.155 (struct BSTScatterTableDefaultKVStorage)
struct BSTScatterTableDefaultKVStorage
{
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: its members)
template <class TLookup, class TStored, class TKVStorage>
struct BSTScatterTableEntry
{
    TLookup Key;
    TStored Value;
    BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155 (struct template BSTScatterTableHeapAllocator)
template <class TEntry>
struct BSTScatterTableHeapAllocator
{
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; the typedef names are ours)
template <class TLookup, class TStored, class TKVStorage, class THashPolicy, class TAllocator, unsigned int uiMinSize>
struct BSTScatterTableTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef BSTScatterTableEntry<TLookup, TStored, TKVStorage> EntryType;
    typedef THashPolicy HashPolicyType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: its bases, its nested functor and its members)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    struct NoOpPreviousValueFunctor
    {
    };

    template <class TPrevFunc>
    bool SetAt(EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey, const ValueType& aValue,
               TPrevFunc& arPreviousValueHandler);

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: its bases, its members and the table)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>,
                            public BSTScatterTableHeapAllocator<typename TTraits::EntryType>
{
public:
    typedef BSTScatterTableKernel<TTraits> KernelType;
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

protected:
    bool SetAtImpl(const KeyType& aKey, const ValueType& aValue)
    {
        const unsigned int uiHash = this->Hash(aKey);
        typename KernelType::NoOpPreviousValueFunctor functor;
        bool bInserted = this->SetAt(pTable, uiHash, aKey, aValue, functor);  // Q14: the kernel result, kept for the bytes (the PDB lists no such local; the loop written without it makes the target DIFFER)
        while (!bInserted)
        {
            Rehash();
            bInserted = this->SetAt(pTable, uiHash, aKey, aValue, functor);
        }
        return bInserted;
    }

    bool QContainsKeyImpl(const KeyType& aKey) const;

private:
    void Rehash();

public:
    EntryType* pTable;
};

// src: PDB 1.10.155 (class template BSTScatterTable over its traits)
template <class TLookup, class TStored, class TKVStorage, template <class> class THashPolicy, template <class> class TAllocator,
          unsigned int uiMinSize>
class BSTScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TKVStorage, THashPolicy<TLookup>,
                                                       TAllocator<BSTScatterTableEntry<TLookup, TStored, TKVStorage> >, uiMinSize> >
{
};

// src: PDB 1.10.155 (struct template BSTDefaultScatterTable over BSTScatterTable)
template <class TLookup, class TStored>
struct BSTDefaultScatterTable
    : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy,
                             BSTScatterTableHeapAllocator, 8>
{
};

// src: PDB 1.10.155 (struct template BSTHashMapTraits; the typedef names are ours)
template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TTable TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase: its bases, QContainsKey and SetAt)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::TableType TableType;

    bool QContainsKey(const KeyType& aKey) const { return TTraits::TableType::QContainsKeyImpl(aKey); }

    bool SetAt(const KeyType& aKey, const ValueType& aValue) { return SetAtImpl(aKey, aValue); }
};

// src: PDB 1.10.155 (class template BSTHashMap over its base)
template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

// src: PDB 1.10.155 (struct template BSTSingletonSDMOpStaticBuffer)
template <class T>
struct BSTSingletonSDMOpStaticBuffer
{
};

// src: PDB 1.10.155 (struct template BSTSDMTraits; the typedef names are ours)
template <class T, class TOperations>
struct BSTSDMTraits
{
    typedef TOperations OperationsType;
};

// src: PDB 1.10.155 (struct template BSTSingletonSDMBase: its traits base and its private storage-operations base)
template <class TTraits>
struct BSTSingletonSDMBase : public TTraits, private TTraits::OperationsType
{
};

// src: PDB 1.10.155 (struct template BSTSingletonSDM: the singleton base)
template <class T, template <class> class TOperations>
struct BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T, TOperations<T> > >
{
};

// src: PDB 1.10.155 (base, members; the size, 0x40)
class AnimationSpeedInformationHelperSingleton : public BSTSingletonSDM<AnimationSpeedInformationHelperSingleton, BSTSingletonSDMOpStaticBuffer>
{
public:
    bool AddSpeedInformationForSubgraph(const SubgraphIdentifier& arIdentifierC, const AnimationSpeedInformation* apSpeedInformation);

    BSTHashMap<SubgraphIdentifier, const AnimationSpeedInformation*, BSTDefaultScatterTable> SpeedInfoMap;
    BSReadWriteLock InternalsLock;
};

// src: PC_PDB_2019 0x14164bd40
bool AnimationSpeedInformationHelperSingleton::AddSpeedInformationForSubgraph(const SubgraphIdentifier& arIdentifierC,
                                                                             const AnimationSpeedInformation* apSpeedInformation)
{
    bool bContainsKey = false;
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> readLock(InternalsLock);
        bContainsKey = SpeedInfoMap.QContainsKey(arIdentifierC);
    }
    if (!bContainsKey)
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> writeLock(InternalsLock);
        if (!SpeedInfoMap.QContainsKey(arIdentifierC))
        {
            SpeedInfoMap.SetAt(arIdentifierC, 0);
        }
    }
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> readLock(InternalsLock);
    return SpeedInfoMap.SetAt(arIdentifierC, apSpeedInformation);
}
}   // namespace f4m_14164bd40

// @f4 0x14164c7b0
// AnimationSpeedInformationHelperSingleton::RemoveSpeedInformationForSubgraph   animationspeedinformationsingleton.cpp:81
namespace f4m_14164c7c0 {
// src: PC_PDB_2019 0x14164c7c0

class AnimationSpeedInformation;

struct SubgraphIdentifier
{
    unsigned __int64 ulIdentifier;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
}

// the lock's member functions, which the shared header does not declare yet
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

struct BSAutoReadLock
{
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// the hash is the CRC of the key's raw value
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64&)kKey, 0);
        return uiHash;
    }
};

struct BSTScatterTableDefaultKVStorage
{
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

template <class Traits>
class BSTScatterTableKernel;

template <class Traits>
class BSTScatterTableBase
{
    friend class BSTScatterTableKernel<Traits>;

public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    unsigned int uiUnknown00;   // meaning unknown
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiUnknown18;   // meaning unknown
    entry_type* pEntries;

private:
    void Rehash();
};

template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    struct NoOpPreviousValueFunctor
    {
    };

    using BSTScatterTableBase<Traits>::Rehash;

    template <class PreviousValueFunctor>
    bool SetAt(typename Traits::entry_type* apEntries, unsigned int auiHash, const typename Traits::key_type& arKey,
               const typename Traits::value_type& arValue, PreviousValueFunctor& arPrevious);
};

struct BSTDefaultScatterTable;

typedef BSTScatterTableTraits<SubgraphIdentifier, const AnimationSpeedInformation*, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<SubgraphIdentifier>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<SubgraphIdentifier, const AnimationSpeedInformation*, BSTScatterTableDefaultKVStorage> >,
                              8> SpeedInfoTraits;
typedef BSTScatterTableKernel<SpeedInfoTraits> SpeedInfoKernel;

// the table object sits at +8, after the two empty bases
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage
{
public:
    BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                 BSTScatterTableDefaultHashPolicy<Key>,
                                                 BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                 8> > mTable;
};

template <class T, class Op>
class BSTSingletonSDM
{
public:
    T* pInstance;
};

struct BSTSingletonSDMOpStaticBuffer;

class AnimationSpeedInformationHelperSingleton
    : public BSTSingletonSDM<AnimationSpeedInformationHelperSingleton, BSTSingletonSDMOpStaticBuffer>
{
public:
    void RemoveSpeedInformationForSubgraph(const SubgraphIdentifier& arIdentifierC);

private:
    BSTHashMap<SubgraphIdentifier, const AnimationSpeedInformation*, BSTDefaultScatterTable> SpeedInfoMap;   // 0x08
    BSReadWriteLock InternalsLock;                                                                         // 0x38
};

void AnimationSpeedInformationHelperSingleton::RemoveSpeedInformationForSubgraph(const SubgraphIdentifier& arIdentifierC)
{
    BSAutoReadLock locker(&InternalsLock);
    const AnimationSpeedInformation* pNoInformation = 0;
    SpeedInfoKernel* pTable = &SpeedInfoMap.mTable;
    const unsigned int uiHash = SpeedInfoMap(arIdentifierC);
    SpeedInfoKernel::NoOpPreviousValueFunctor previous;
    while (!pTable->SetAt(pTable->pEntries, uiHash, arIdentifierC, pNoInformation, previous))
        pTable->Rehash();
}
}   // namespace f4m_14164c7c0
