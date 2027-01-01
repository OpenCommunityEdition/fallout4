#include "f4_common.h"
#include "BSSpinLock.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"
#include "BSTEventSink.h"
#include "BSTSingletonSDM.h"
#include <string.h>
#include <new>
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "TESForm.h"
#include <functional>

// @f4 0x1412f8670
// GameScript::GetFromMapCallAndClear<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,GameScript::`anonymous namespace'::HitFilterSet,<lambda_cdd873e430e4582d344b27e94d45440f> >   bgsgamescriptutils.h:335
namespace f4m_1412f8680 {
// the array's constructors and destructors are the game's here: the filter set's own destructor calls them
#define BSTARRAY_SPECIAL_MEMBERS


// Game/Script/EventHandlers/BGSGameScriptCombatEventHandler.cpp

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
}

// objects that count the references held to them
struct BSIntrusiveRefCounted
{
    volatile long lRefCount;
};

// the game's delete (kept copy 0x140003110): the block goes back to the memory manager
inline void operator delete(void* apMemory)
{
    MemoryManager::Instance().Deallocate(apMemory, false);
}

// the reference count policy of BSTSmartPointer: the object carries the count itself
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void IncRefCount(T* apObject)
    {
        _InterlockedIncrement(&apObject->lRefCount);
    }

    static void Release(T* apObject)
    {
        if (apObject && _InterlockedDecrement(&apObject->lRefCount) == 0)
            delete apObject;
    }
};

// a smart pointer to an object that carries its own reference count
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        RefCountPolicy<T>::Release(pPtr);
    }

    T* operator->() const { return pPtr; }

    bool empty() const { return pPtr == 0; }

    bool operator==(const BSTSmartPointer& apRHS) const { return pPtr == apRHS.pPtr; }

    BSTSmartPointer& operator=(const BSTSmartPointer& apRHS)
    {
        if (apRHS.pPtr != pPtr)
        {
            T* pOld = pPtr;
            T* pNew = apRHS.pPtr;
            if (pNew)
                RefCountPolicy<T>::IncRefCount(pNew);
            pPtr = pNew;
            if (pOld)
                RefCountPolicy<T>::Release(pOld);
        }
        return *this;
    }

    T* pPtr;   // 0x00
};

namespace BSScript
{
    class Object;
}

namespace GameScript
{
    namespace
    {
        class HitFilter;

        // the filters of one script; the shared array has no destructor modelled yet, so this one frees its block as
        // the game's does before the base parts go
        class HitFilterArray : public BSTArray<HitFilter, BSTArrayHeapAllocator>
        {
        public:
            ~HitFilterArray()
            {
                if (data)
                    Deallocate();
                size = 0;
            }
        };

        // the hits one script filters, each matched by a set of values
        class HitFilterSet : public BSIntrusiveRefCounted
        {
        public:
            bool empty() const { return Filters.size == 0; }

            HitFilterArray Filters;   // 0x08
        };

        // the values one hit is matched by; one entry of a filter set
        class HitFilter
        {
        public:
            unsigned __int64 uiScriptObject;   // 0x00
            unsigned int uiTargetID;           // 0x08
            unsigned int uiCasterID;           // 0x0c
            unsigned int uiFunction;           // 0x10
            unsigned int uiExplosion;          // 0x14
            unsigned int uiProjectile;         // 0x18
            unsigned int uiCollision;          // 0x1c
            bool bBlockAttack;                 // 0x20
        };

        // takes the matching filters out of a script's filter set (kept copy 0x1412f46a0)
        void BSTArray_ConditionalRemove(BSTArray<HitFilter, BSTArrayHeapAllocator>* apFilters, HitFilter aFilter, bool abAll);

        // takes one filter out of a script's filter set; the values it is matched by stay with the caller
        struct HitFilterFunctor;

        // the functor's own work (kept copy 0x1412ee960)
        inline void lambda_cdd873e4_op_call(const HitFilterFunctor& arFunctor, const BSTSmartPointer<HitFilterSet, BSTSmartPointerIntrusiveRefCount>& arFilterSet);

        struct HitFilterFunctor
        {
            void operator()(const BSTSmartPointer<HitFilterSet, BSTSmartPointerIntrusiveRefCount>& arFilterSet) const
            {
                lambda_cdd873e4_op_call(*this, arFilterSet);
            }

            const unsigned __int64* m_pScriptObject;   // 0x00
            const TESForm* const* m_ppTarget;          // 0x08
            const TESForm* const* m_ppCaster;          // 0x10
            const unsigned int* m_pFunction;           // 0x18
            const unsigned int* m_pExplosion;          // 0x20
            const unsigned int* m_pProjectile;         // 0x28
            const unsigned int* m_pCollision;          // 0x30
            const bool* m_pbBlockAttack;               // 0x38
        };

        // one filter is built from the captured values and taken out
        inline void lambda_cdd873e4_op_call(const HitFilterFunctor& arFunctor, const BSTSmartPointer<HitFilterSet, BSTSmartPointerIntrusiveRefCount>& arFilterSet)
        {
            HitFilter filter;
            filter.uiScriptObject = *arFunctor.m_pScriptObject;
            filter.uiTargetID = arFunctor.m_ppTarget ? (*arFunctor.m_ppTarget)->iFormID : 0;
            filter.uiCasterID = arFunctor.m_ppCaster ? (*arFunctor.m_ppCaster)->iFormID : 0;
            filter.uiFunction = *arFunctor.m_pFunction;
            filter.uiExplosion = *arFunctor.m_pExplosion;
            filter.uiProjectile = *arFunctor.m_pProjectile;
            filter.uiCollision = *arFunctor.m_pCollision;
            filter.bBlockAttack = *arFunctor.m_pbBlockAttack;
            BSTArray_ConditionalRemove(&arFilterSet->Filters, filter, true);
        }
    }
}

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

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;

protected:
    template <class V>
    bool GetAtImpl(const key_type& arKey, V& arValue) const;

    bool RemoveImpl(const key_type& arKey);
};

template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    // matches every entry
    struct AlwaysMatchFunctor
    {
    };

    // the entry that holds the key, or null
    const typename Traits::entry_type* GetAt(const typename Traits::entry_type* apEntries, unsigned int auiHash,
                                             const typename Traits::key_type& arKey) const
    {
        const typename Traits::entry_type* pFound = 0;
        if (apEntries)
        {
            const typename Traits::entry_type* pEntry = &apEntries[auiHash & (this->uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == arKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != this->pSentinel);
            }
        }
        return pFound;
    }

    template <class V>
    bool GetAt(const typename Traits::entry_type* apEntries, unsigned int auiHash, const typename Traits::key_type& arKey, V& arValue) const
    {
        const typename Traits::entry_type* pEntry = GetAt(apEntries, auiHash, arKey);
        bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->kValue;
        return bFound;
    }

    template <class MatchFunctor>
    bool ConditionalRemoveAt(typename Traits::entry_type* apEntries, unsigned int auiHash, const typename Traits::key_type& arKey,
                             MatchFunctor& arMatch);
};

// the lookups belong to the kernel, so they are written out here, after it
template <class Traits>
template <class V>
bool BSTScatterTableBase<Traits>::GetAtImpl(const key_type& arKey, V& arValue) const
{
    return static_cast<const BSTScatterTableKernel<Traits>*>(this)->GetAt(pEntries, typename Traits::hash_policy()(arKey), arKey, arValue);
}

// the match functors belong to the kernel, so the removal is written out here, after it
template <class Traits>
bool BSTScatterTableBase<Traits>::RemoveImpl(const key_type& arKey)
{
    unsigned int uiHash;
    BSCRC32::GenerateCRC(uiHash, (unsigned __int64&)arKey, 0);
    BSTScatterTableKernel<Traits>::AlwaysMatchFunctor match;
    return static_cast<BSTScatterTableKernel<Traits>*>(this)->ConditionalRemoveAt(pEntries, uiHash, arKey, match);
}

// the game's usual table for a key and value pair
template <class Key, class Value>
struct BSTDefaultScatterTable : public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                                     BSTScatterTableDefaultHashPolicy<Key>,
                                                                                     BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value,
                                                                                                                     BSTScatterTableDefaultKVStorage> >,
                                                                                     8> >
{
};

template <class Key, class Value, class Table>
struct BSTHashMapTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef Table table_type;
};

// the table object sits at +8, after the two empty bases
template <class Traits>
class BSTHashMapBase : public BSTScatterTableDefaultHashPolicy<typename Traits::key_type>,
                       public BSTScatterTableDefaultKVStorage,
                       public Traits::table_type
{
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;

public:
    bool GetAt(const key_type& arKey, value_type& arValue) const { return this->GetAtImpl(arKey, arValue); }
    bool Remove(const key_type& arKey) { return this->RemoveImpl(arKey); }
};

template <class Key, class Value, template <class, class> class Table>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, Table<Key, Value> > >
{
};

namespace GameScript
{
    // looks one value up, lets the functor work on it, and erases the entry when that leaves it empty
    // src: PC_PDB_2019 0x1412f8680
    template <class Key, class Value, class Functor>
    void GetFromMapCallAndClear(BSTHashMap<Key, Value, BSTDefaultScatterTable>& arMap, const Key& arKeyToFind, const Functor& aFunctor)
    {
        Value pvalue;
        if (arMap.GetAt(arKeyToFind, pvalue))
        {
            bool bEmpty = pvalue.empty();
            if (!bEmpty)
            {
                aFunctor(pvalue);
                bEmpty = pvalue->empty();
            }
            if (bEmpty)
                arMap.Remove(arKeyToFind);
        }
    }
}

typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ScriptObjectPtr;
typedef BSTSmartPointer<GameScript::HitFilterSet, BSTSmartPointerIntrusiveRefCount> FilterSetPtr;
typedef BSTHashMap<ScriptObjectPtr, FilterSetPtr, BSTDefaultScatterTable> FilterSetMap;

template void GameScript::GetFromMapCallAndClear<ScriptObjectPtr, FilterSetPtr, GameScript::HitFilterFunctor>(FilterSetMap&,
                                                                                                               const ScriptObjectPtr&,
                                                                                                               const GameScript::HitFilterFunctor&);
}   // namespace f4m_1412f8680

// @f4 0x1412f89f0
// GameScript::GetFromMapCallAndClear<unsigned __int64,GameScript::Internal::HitRegistrationList,<lambda_7afa60fa4da988fe1a0e7577cf1a647a> >   bgsgamescriptutils.h:335
namespace f4m_1412f8a00 {
// src: PDB 1.10.155 (GameScript::GetFromMapCallAndClear<unsigned __int64, GameScript::Internal::HitRegistrationList, <lambda_4bdb1f7dcab3694cd5af1006044ddcb0> >, parameters and local pvalue)
// src: PDB 1.10.155 (class, struct, enumeration, enumerator, member, method and layout of the stand-in types)

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

namespace BSCRC32
{
    // src: PC_PDB_2019 0x141b10830
    void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
}

// src: PDB 1.10.155 (struct template BSIntToType)
template <int TypeValue>
struct BSIntToType
{
};

namespace BSCRC32
{
    // src: PDB 1.10.155 (function templates CRC)
    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue, BSIntToType<8>)
    {
        unsigned int uiCRC;
        GenerateCRC(uiCRC, *reinterpret_cast<const unsigned __int64*>(&aData), aInitialValue);
        return uiCRC;
    }

    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue)
    {
        return CRC(aData, aInitialValue, BSIntToType<sizeof(T)>());
    }
}

// src: PDB 1.10.155 (struct BSIntrusiveRefCounted: member, IncRef, DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (struct template BSTSmartPointerIntrusiveRefCount: Acquire, Release)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr)
            apPtr->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (class template BSTSmartPointer)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(T* apPtr)
    {
        T* pOldPtr = pPtr;
        if (apPtr != pOldPtr)
        {
            pPtr = RefCountPolicy<T>::Acquire(apPtr);
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    const BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        if (arOther.pPtr != pPtr)
        {
            T* pOldPtr = pPtr;
            pPtr = RefCountPolicy<T>::Acquire(arOther.pPtr);
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }
    bool operator!() const { return pPtr == 0; }

    T* pPtr;
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& aKey) const { return BSCRC32::CRC(aKey, 0); }
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: Key, Value, QKey, QValue)
template <class TLookupKey, class TMappedValue>
struct BSTScatterTableDefaultKVStorage
{
    const TLookupKey& QKey() const { return Key; }
    const TMappedValue& QValue() const { return Value; }

private:
    TLookupKey Key;
    TMappedValue Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: base, pNext, QKey, QValue)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    const TLookup& QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }

    BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155 (struct template BSTScatterTableHeapAllocator)
template <class TEntry>
struct BSTScatterTableHeapAllocator
{
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator, unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    struct AlwaysMatchFunctor
    {
    };

    // src: PDB 1.10.155 (BSTScatterTableKernel<...>::NoOpFunctor for HitFilterSet map; no map name)
    static void BSTScatterTableKernel_NoOpFunctor_5(const KeyType&, const ValueType&);
    static void NoOpFunctor(const KeyType&, const ValueType&);

    unsigned int HashToIndex(unsigned int auiHashValue) const { return auiHashValue & (uiSize - 1); }
    const EntryType* HashToEntry(const EntryType* apTable, unsigned int auiHashValue) const { return &apTable[HashToIndex(auiHashValue)]; }

    const EntryType* GetAt(const EntryType* apTable, unsigned int aHashValue, const KeyType& aKey) const
    {
        const EntryType* pFound = 0;
        if (apTable)
        {
            const EntryType* pEntry = HashToEntry(apTable, aHashValue);
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->QKey() == aKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    // src: PC_PDB_2019 0x1412f5070
    template <class TFunctor>
    bool ConditionalRemoveAt(EntryType* apTable, unsigned int auiHashValue, const KeyType& arKey, TFunctor& arFunctor);

    unsigned int QSize() const { return uiSize - uiFree; }

protected:
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    ~BSTScatterTableBase() { ClearImpl(true); }

protected:
    bool GetAtImpl(const KeyType& aKey, ValueType& aValue) const
    {
        const EntryType* pEntry = this->GetAt(pTable, this->Hash(aKey), aKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            aValue = pEntry->QValue();
        return bFound;
    }

    bool RemoveImpl(const KeyType& aKey)
    {
        typename BSTScatterTableKernel<TTraits>::AlwaysMatchFunctor functor;
        return this->ConditionalRemoveAt(pTable, this->Hash(aKey), aKey, functor);
    }

    void ClearImpl(bool abFreeMemory) { KillTable(BSTScatterTableKernel<TTraits>::NoOpFunctor, abFreeMemory); }

    unsigned int QSizeImpl() const { return this->QSize(); }

private:
    // src: PC_PDB_2019 0x1412f9b80
    template <class TFunctor>
    void KillTable(TFunctor& aFunctor, bool abFreeMemory);

    EntryType* pTable;
};

// src: PDB 1.10.155 (class template BSTScatterTable: base)
template <class TLookup, class TStored, template <class, class> class TStorage, template <class> class THashPolicy, template <class> class TAllocator, unsigned int CHUNK>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TStorage, THashPolicy<TLookup>, TAllocator<BSTScatterTableEntry<TLookup, TStored, TStorage> >, CHUNK> >
{
};

// src: PDB 1.10.155 (struct template BSTDefaultScatterTable: base)
template <class TLookup, class TStored>
struct BSTDefaultScatterTable : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>
{
};

// src: PDB 1.10.155 (struct template BSTHashMapTraits; typedef names are ours)
template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TTable TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    bool GetAt(const typename TTraits::KeyType& aKey, typename TTraits::ValueType& aValue) const { return this->GetAtImpl(aKey, aValue); }
    bool Remove(const typename TTraits::KeyType& aKey) { return this->RemoveImpl(aKey); }
    unsigned int QSize() const { return this->QSizeImpl(); }
};

// src: PDB 1.10.155 (class template BSTHashMap: base)
template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

namespace BSScript
{
    class Object;
}

class TESForm;

namespace GameScript
{
    namespace
    {
        class HitFilterSet;
    }

    // src: PDB 1.10.155 (class CombatEventHandler and enumeration BoolFilter)
    class CombatEventHandler
    {
    public:
        enum BoolFilter
        {
            FILTER_DO_NOT_CARE = 0,
            FILTER_TRUE_ONLY = 1,
            FILTER_FALSE_ONLY = 2,
            FILTER_COUNT = 3
        };
    };

    namespace Internal
    {
        // src: PDB 1.10.155 (base, RegistrationMap, RemoveRegistration, QEmpty; size 0x38)
        class HitRegistrationList : public BSIntrusiveRefCounted
        {
        public:
            void RemoveRegistration(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apObjToUnregister,
                                    unsigned __int64 ahCauseFilter,
                                    const TESForm* apSourceFilter,
                                    const TESForm* apProjectileFilter,
                                    CombatEventHandler::BoolFilter aePowerHitFilter,
                                    CombatEventHandler::BoolFilter aeSneakHitFilter,
                                    CombatEventHandler::BoolFilter aeBashHitFilter,
                                    CombatEventHandler::BoolFilter aeBlockHitFilter,
                                    bool abMatchFilter);
            bool QEmpty() const { return RegistrationMap.QSize() == 0; }

            BSTHashMap<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<HitFilterSet, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> RegistrationMap;  // 08
        };
    }
}

// The hit filter map's NoOpFunctor has no shared-map name, so this instance's ClearImpl names its placeholder BSTScatterTableKernel_NoOpFunctor_5 (src: PDB 1.10.155).
template <>
inline void BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>,
                                                      BSTSmartPointer<GameScript::HitFilterSet, BSTSmartPointerIntrusiveRefCount>,
                                                      BSTScatterTableDefaultKVStorage,
                                                      BSTScatterTableDefaultHashPolicy<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> >,
                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<GameScript::HitFilterSet, BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultKVStorage> >,
                                                      8> >::ClearImpl(bool abFreeMemory)
{
    KillTable(BSTScatterTableKernel<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>,
                                                          BSTSmartPointer<GameScript::HitFilterSet, BSTSmartPointerIntrusiveRefCount>,
                                                          BSTScatterTableDefaultKVStorage,
                                                          BSTScatterTableDefaultHashPolicy<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> >,
                                                          BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<GameScript::HitFilterSet, BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultKVStorage> >,
                                                          8> >::BSTScatterTableKernel_NoOpFunctor_5,
              abFreeMemory);
}

// The lambda of GameScript::Internal::HitRegistrationList::RemoveRegistration, written out as the closure the compiler generates,
// because the checker binds only placeholders.
// src: PDB 1.10.155 (captures of <lambda_cdd873e430e4582d344b27e94d45440f>)
struct HitRegistrationListRemoveVisit
{
    unsigned __int64& ahCauseFilter;
    const TESForm*& apSourceFilter;
    const TESForm*& apProjectileFilter;
    GameScript::CombatEventHandler::BoolFilter& aePowerHitFilter;
    GameScript::CombatEventHandler::BoolFilter& aeSneakHitFilter;
    GameScript::CombatEventHandler::BoolFilter& aeBashHitFilter;
    GameScript::CombatEventHandler::BoolFilter& aeBlockHitFilter;
    bool& abMatchFilter;
};

// src: PDB 1.10.155 (GameScript::GetFromMapCallAndClear<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, GameScript::HitFilterSet, <lambda_cdd873e430e4582d344b27e94d45440f> >)
void GameScript_GetFromMapCallAndClear_2(BSTHashMap<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<GameScript::HitFilterSet, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable>& arMap,
                   const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& arKeyToFind,
                   const HitRegistrationListRemoveVisit& aFunctor);

// src: PDB 1.10.155 (GameScript::Internal::HitRegistrationList::RemoveRegistration; no shared-map name)
inline void GameScript::Internal::HitRegistrationList::RemoveRegistration(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apObjToUnregister,
                                                                          unsigned __int64 ahCauseFilter,
                                                                          const TESForm* apSourceFilter,
                                                                          const TESForm* apProjectileFilter,
                                                                          CombatEventHandler::BoolFilter aePowerHitFilter,
                                                                          CombatEventHandler::BoolFilter aeSneakHitFilter,
                                                                          CombatEventHandler::BoolFilter aeBashHitFilter,
                                                                          CombatEventHandler::BoolFilter aeBlockHitFilter,
                                                                          bool abMatchFilter)
{
    const HitRegistrationListRemoveVisit visit = {
        ahCauseFilter, apSourceFilter, apProjectileFilter, aePowerHitFilter, aeSneakHitFilter, aeBashHitFilter, aeBlockHitFilter, abMatchFilter
    };
    GameScript_GetFromMapCallAndClear_2(RegistrationMap, apObjToUnregister, visit);
}

// The lambda of GameScript::CombatEventHandler::UnregisterForHitEvent, written out as the closure the compiler generates (its captures and
// its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (captures of <lambda_4bdb1f7dcab3694cd5af1006044ddcb0>)
struct UnregisterForHitEventVisit
{
    // src: PDB 1.10.155 (<lambda_4bdb1f7dcab3694cd5af1006044ddcb0>::operator(); no shared-map name)
    void lambda_7afa60fa_op_call(const BSTSmartPointer<GameScript::Internal::HitRegistrationList, BSTSmartPointerIntrusiveRefCount>& apHitList) const
    {
        apHitList->RemoveRegistration(apObject, ahCauseFilter, apSourceFilter, apProjectileFilter, aePowerHitFilter, aeSneakHitFilter, aeBashHitFilter, aeBlockHitFilter, abMatchFilter);
    }

    const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apObject;
    unsigned __int64& ahCauseFilter;
    const TESForm*& apSourceFilter;
    const TESForm*& apProjectileFilter;
    GameScript::CombatEventHandler::BoolFilter& aePowerHitFilter;
    GameScript::CombatEventHandler::BoolFilter& aeSneakHitFilter;
    GameScript::CombatEventHandler::BoolFilter& aeBashHitFilter;
    GameScript::CombatEventHandler::BoolFilter& aeBlockHitFilter;
    bool& abMatchFilter;
};

// src: PDB 1.10.155 (GameScript::GetFromMapCallAndClear<unsigned __int64, GameScript::Internal::HitRegistrationList, <lambda_4bdb1f7dcab3694cd5af1006044ddcb0> >)
void GameScript_GetFromMapCallAndClear_3(BSTHashMap<unsigned __int64, BSTSmartPointer<GameScript::Internal::HitRegistrationList, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable>& arMap,
                   const unsigned __int64& arKeyToFind,
                   const UnregisterForHitEventVisit& aFunctor)
{
    BSTSmartPointer<GameScript::Internal::HitRegistrationList, BSTSmartPointerIntrusiveRefCount> pvalue;
    if (arMap.GetAt(arKeyToFind, pvalue))
    {
        // Q14: whether the registration list is null or has no registered object left, kept for the bytes (the PDB lists no such local)
        bool bEmpty = !pvalue;
        if (!bEmpty)
        {
            aFunctor.lambda_7afa60fa_op_call(pvalue);
            bEmpty = pvalue->QEmpty();
        }
        if (bEmpty)
            arMap.Remove(arKeyToFind);
    }
}
}   // namespace f4m_1412f8a00

// @f4 0x1412fa730
// GameScript::LoadMap<unsigned __int64,GameScript::Internal::HitRegistrationList,<lambda_f23f4b21db41f4456935e4761e2e3cbc> >   bgsgamescriptutils.h:221
namespace f4m_1412fa740 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

class BSStorage;

class TESForm;

namespace BSCRC32 {
void GenerateCRC(uint32_t& aruiCRC, unsigned __int64 auiData, uint32_t auiSeed);
}

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    explicit BSTSmartPointer(T* apPtr) : pPtr(apPtr)
    {
        if (pPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&pPtr->uiRefCount));
    }
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (arOther.pPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&arOther.pPtr->uiRefCount));
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& arOther);
    const BSTSmartPointer& operator=(T* apPtr)
    {
        if (pPtr != apPtr) {
            T* pOld = pPtr;
            if (apPtr)
                _InterlockedIncrement(reinterpret_cast<long*>(&apPtr->uiRefCount));
            pPtr = apPtr;
            if (pOld) {
                if (_InterlockedDecrement(reinterpret_cast<long*>(&pOld->uiRefCount)) == 0)
                    delete pOld;
            }
        }
        return *this;
    }
    ~BSTSmartPointer()
    {
        if (pPtr) {
            if (_InterlockedDecrement(reinterpret_cast<long*>(&pPtr->uiRefCount)) == 0)
                delete pPtr;
        }
    }
    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

// @f4-second-body 0x141300020
template <class T, class RefManager>
const BSTSmartPointer<T, RefManager>& BSTSmartPointer<T, RefManager>::operator=(const BSTSmartPointer& arOther)
{
    if (arOther.pPtr != pPtr) {
        T* pOld = pPtr;
        T* pNew = arOther.pPtr;
        if (pNew)
            _InterlockedIncrement(reinterpret_cast<long*>(&pNew->uiRefCount));
        pPtr = pNew;
        if (pOld) {
            if (_InterlockedDecrement(reinterpret_cast<long*>(&pOld->uiRefCount)) == 0)
                delete pOld;
        }
    }
    return *this;
}

struct BSTScatterTableDefaultKVStorage;
template <class K>
struct BSTScatterTableDefaultHashPolicy;
template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    BSTScatterTableEntry(const K& arKey, const V& arValue, BSTScatterTableEntry* apNext) : kKey(arKey), kValue(arValue), pNext(apNext) {}

    K kKey;
    V kValue;
    BSTScatterTableEntry* pNext;
};
template <class Entry>
struct BSTScatterTableHeapAllocator;
template <class K, class V, class Storage, class Hash, class Allocator, int N>
struct BSTScatterTableTraits {
    typedef K key_type;
    typedef V mapped_type;
    typedef BSTScatterTableEntry<K, V, Storage> entry_type;
};

extern const uint32_t DAT_14380b51c;

template <class Traits>
class BSTScatterTableKernel {
public:
    struct NoOpPreviousValueFunctor {
        void operator()(const typename Traits::mapped_type&) const {}
    };
    typedef typename Traits::entry_type entry_type;

    BSTScatterTableKernel() : uiSize(0), uiFree(0), uiGood(0), pSentinel(reinterpret_cast<const entry_type*>(&DAT_14380b51c)) {}

    template <class Functor>
    bool SetAt(entry_type* apEntries, uint32_t auiHash, const typename Traits::key_type& arKey,
        const typename Traits::mapped_type& arValue, Functor& arFunctor);
    entry_type* GetNewEntry(entry_type* apEntries);
    static void ConstructEntry(entry_type* apEntry, entry_type* apNext, const typename Traits::key_type& arKey,
        const typename Traits::mapped_type& arValue)
    {
        new (apEntry) entry_type(arKey, arValue, apNext);
    }

    entry_type* GetAt(entry_type* apEntries, uint32_t auiHash, const typename Traits::key_type& arKey) const
    {
        entry_type* pFound = 0;
        if (apEntries) {
            entry_type* pEntry = &apEntries[auiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->kKey == arKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiGood;
    const entry_type* pSentinel;
};

// Q14: stand-in for the table's hash policy
inline uint32_t HashKey(unsigned __int64 auiKey)
{
    // Q14: align(8) is shaping: the game keeps this 4-byte hash in its own 8-byte stack unit (rsp+0x40)
    __declspec(align(8)) uint32_t uiHash;
    BSCRC32::GenerateCRC(uiHash, auiKey, 0);
    return uiHash;
}

// @f4-second-body 0x1412fc550
template <class Traits>
template <class Functor>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apEntries, uint32_t auiHash, const typename Traits::key_type& arKey,
    const typename Traits::mapped_type& arValue, Functor& arFunctor)
{
    if (!apEntries)
        return false;
    entry_type* pEntry = &apEntries[auiHash & (uiSize - 1)];
    if (!pEntry->pNext) {
        ConstructEntry(pEntry, const_cast<entry_type*>(pSentinel), arKey, arValue);
        --uiFree;
        return true;
    }
    entry_type* pFound = pEntry;
    do {
        if (pFound->kKey == arKey) {
            arFunctor(pFound->kValue);
            pFound->kValue = arValue;
            return true;
        }
        pFound = pFound->pNext;
    } while (pFound != pSentinel);
    entry_type* pNew = GetNewEntry(apEntries);
    if (pNew) {
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, pEntry->kKey, 0);
        entry_type* pHome = &apEntries[uiHash & (uiSize - 1)];
        if (pEntry == pHome) {
            ConstructEntry(pNew, pEntry->pNext, arKey, arValue);
            pEntry->pNext = pNew;
        } else {
            while (pHome->pNext != pEntry)
                pHome = pHome->pNext;
            memcpy_s(pNew, sizeof(entry_type), pEntry, sizeof(entry_type));
            pHome->pNext = pNew;
            ConstructEntry(pEntry, const_cast<entry_type*>(pSentinel), arKey, arValue);
        }
        return true;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
    typedef typename Traits::entry_type entry_type;
    typedef typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor NoOpPreviousValueFunctor;

    BSTScatterTableBase() : pEntries(0) {}

    void Reserve(uint32_t auiCount) { ReserveImpl(auiCount); }

    bool GetAtImpl(const typename Traits::key_type& arKey, typename Traits::mapped_type& arValue) const
    {
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey, 0);
        const entry_type* pEntry = this->GetAt(pEntries, uiHash, arKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->kValue;
        return bFound;
    }

    // The hash is a by-value parameter here: that keeps it in a register across the Rehash loop
    __forceinline void SetAtHash(uint32_t auiHash, const typename Traits::key_type& arKey, const typename Traits::mapped_type& arValue)
    {
        NoOpPreviousValueFunctor functor;
        while (!BSTScatterTableKernel<Traits>::SetAt(pEntries, auiHash, arKey, arValue, functor))
            Rehash();
    }
    __forceinline void SetAtImpl(const typename Traits::key_type& arKey, const typename Traits::mapped_type& arValue)
    {
        SetAtHash(HashKey(arKey), arKey, arValue);
    }

    void* unk18;
    entry_type* pEntries;

protected:
    void ReserveImpl(uint32_t auiCount);

private:
    void Rehash();
};

// Q14: stand-in for BSTHashMap, with only the two calls this function has inline
template <class K, class V>
class BSTHashMap {
public:
    typedef BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> >
        table_type;

    bool GetAt(const K& arKey, V& arValue) const { return kTable.GetAtImpl(arKey, arValue); }
    void SetAt(const K& arKey, const V& arValue) { kTable.SetAtImpl(arKey, arValue); }
    void Reserve(uint32_t auiCount) { kTable.Reserve(auiCount); }

    void* unk00;
    table_type kTable;
};

namespace BSStorageDefs {
enum ErrorCode {
    kErrorNone = 0
};
}

class BSStorage {
public:
    virtual ~BSStorage();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual BSStorageDefs::ErrorCode Read(unsigned __int64 auiSize, void* apBuffer) const;

    template <class T>
    BSStorageDefs::ErrorCode Read(T& arValue) const
    {
        // Q14: align(8) is shaping: the game keeps this 4-byte temporary in its own 8-byte stack unit (rsp+0x38)
        __declspec(align(8)) T temp;
        BSStorageDefs::ErrorCode eError = Read(sizeof(T), &temp);
        if (eError == BSStorageDefs::kErrorNone)
            arValue = temp;
        return eError;
    }
};

namespace BSScript {
class Object;
class IVMSaveLoadInterface;
struct IHandleReaderWriter {
    virtual ~IHandleReaderWriter();
    virtual void Unk01();
    virtual void Unk02();
    virtual bool ReadHandle(const BSStorage& arStorage, unsigned __int64& aruiHandle) const;
};
}
typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr;

extern __declspec(thread) int32_t etMemContextS;

struct MemoryContextScope {
    MemoryContextScope(int32_t aiContext)
    {
        iPrevious = etMemContextS;
        etMemContextS = aiContext;
    }
    ~MemoryContextScope() { etMemContextS = iPrevious; }

    int32_t iPrevious;
};

struct Unknown1412f9b80Entry;
class Unknown1412f9b80SharedPtr;
void BSTScatterTableKernel_NoOpFunctor_5(Unknown1412f9b80Entry* apEntry, Unknown1412f9b80SharedPtr* apValue);

// Q14: stand-in for the scatter table of BSTHashMap<BSTSmartPointer<BSScript::Object>, BSTSmartPointer<HitFilterSet>>
class Unknown1412f9b80Table {
public:
    Unknown1412f9b80Table() : uiSize(0), uiFree(0), uiGood(0), pSentinel(&DAT_14380b51c), pEntries(0) {}
    void Clear(void (*apFunction)(Unknown1412f9b80Entry*, Unknown1412f9b80SharedPtr*), bool abFree);
    bool QEmpty() const { return (uiSize - uiFree) == 0; }

    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiGood;
    const void* pSentinel;
    void* unk18;
    Unknown1412f9b80Entry* pEntries;
};

// Q14: stand-in for that hash map
class FilterSetMap {
public:
    ~FilterSetMap() { kTable.Clear(BSTScatterTableKernel_NoOpFunctor_5, true); }
    bool QEmpty() const { return kTable.QEmpty(); }

    void* unk00;
    Unknown1412f9b80Table kTable;
};

// Q14: stand-in for the key-loading closure LoadMap is given by HitRegistrationList::Load
struct LoadObjectFunctor {
    LoadObjectFunctor(const BSStorage& arStorage, const BSScript::IVMSaveLoadInterface& arSaveLoadInterface) :
        rStorage(arStorage), rSaveLoadInterface(arSaveLoadInterface)
    {
    }

    const BSStorage& rStorage;
    const BSScript::IVMSaveLoadInterface& rSaveLoadInterface;
};

// Q14: noalias on this out-of-line callee is shaping. The game's compiler knew the callee does not keep the address of
// entryValid, so it stores entryValid = true after the key reader's vtable load, right before the call. Without it
// Visual C++ 2012 places that store before the vtable load.
__declspec(noalias) bool GameScript_LoadMap_4(FilterSetMap& aMapToLoad, const LoadObjectFunctor& aLoadKeyFunctor, const BSScript::IVMSaveLoadInterface& aSaveLoadInterface,
    const BSScript::IHandleReaderWriter& aHandleReaderWriter, const BSStorage& aStorage, bool& arDataValid);

namespace GameScript {
namespace Internal {
class HitRegistrationList {
public:
    HitRegistrationList() : uiRefCount(0) {}

    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    bool Load(const BSScript::IVMSaveLoadInterface& arSaveLoadInterface, const BSScript::IHandleReaderWriter& arHandleReaderWriter,
        const BSStorage& arStorage, bool& arDataValid)
    {
        MemoryContextScope context(0x12);
        return GameScript_LoadMap_4(kMap, LoadObjectFunctor(arStorage, arSaveLoadInterface), arSaveLoadInterface, arHandleReaderWriter, arStorage,
            arDataValid);
    }

    uint32_t uiRefCount;
    FilterSetMap kMap;
};
}
}

typedef BSTSmartPointer<GameScript::Internal::HitRegistrationList, BSTSmartPointerIntrusiveRefCount> ListPtr;

// Q14: stand-in for the key-loading closure
struct LoadKeyFunctor {
    bool operator()(unsigned __int64& aruiKey) const { return rHandleReaderWriter.ReadHandle(rStorage, aruiKey); }

    const BSScript::IHandleReaderWriter& rHandleReaderWriter;
    const BSStorage& rStorage;
};

// src: PC_PDB_2019 0x1412fa740
bool GameScript_LoadMap(BSTHashMap<unsigned __int64, ListPtr>& aMapToLoad, const LoadKeyFunctor& aLoadKeyFunctor,
    const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSScript::IHandleReaderWriter& aHandleReaderWriter, const BSStorage& aStorage,
    bool& arDataValid)
{
    uint32_t uiCount = 0;
    bool bResult = aStorage.Read(uiCount) == BSStorageDefs::kErrorNone;
    aMapToLoad.Reserve(uiCount);
    unsigned __int64 key;
    for (uint32_t i = 0; bResult && i < uiCount; ++i) {
        bool entryValid = true;
        bResult = aLoadKeyFunctor(key);
        if (bResult) {
            GameScript::Internal::HitRegistrationList* pnewValue = new GameScript::Internal::HitRegistrationList;
            ListPtr spnewValue(pnewValue);
            bResult = pnewValue->Load(aSaveLoadInterface, aHandleReaderWriter, aStorage, entryValid);
            if (bResult && entryValid && !pnewValue->kMap.QEmpty())
                aMapToLoad.SetAt(key, spnewValue);
        }
        arDataValid = arDataValid && entryValid;
    }
    return bResult;
}
}   // namespace f4m_1412fa740

// @f4 0x1412fa9f0
// GameScript::LoadMap<unsigned __int64,GameScript::Internal::MagicEffectApplyRegistrationList,<lambda_f23f4b21db41f4456935e4761e2e3cbc> >   bgsgamescriptutils.h:221
namespace f4m_1412faa00 {
class BSStorage;

class TESForm;

namespace BSCRC32 {
void GenerateCRC(uint32_t& aruiCRC, unsigned __int64 auiData, uint32_t auiSeed);
}

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    explicit BSTSmartPointer(T* apPtr) : pPtr(apPtr)
    {
        if (pPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&pPtr->uiRefCount));
    }
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (arOther.pPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&arOther.pPtr->uiRefCount));
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& arOther);
    const BSTSmartPointer& operator=(T* apPtr)
    {
        if (pPtr != apPtr) {
            T* pOld = pPtr;
            if (apPtr)
                _InterlockedIncrement(reinterpret_cast<long*>(&apPtr->uiRefCount));
            pPtr = apPtr;
            if (pOld) {
                if (_InterlockedDecrement(reinterpret_cast<long*>(&pOld->uiRefCount)) == 0)
                    delete pOld;
            }
        }
        return *this;
    }
    ~BSTSmartPointer()
    {
        if (pPtr) {
            if (_InterlockedDecrement(reinterpret_cast<long*>(&pPtr->uiRefCount)) == 0)
                delete pPtr;
        }
    }
    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

// @f4-second-body 0x141300020
template <class T, class RefManager>
const BSTSmartPointer<T, RefManager>& BSTSmartPointer<T, RefManager>::operator=(const BSTSmartPointer& arOther)
{
    if (arOther.pPtr != pPtr) {
        T* pOld = pPtr;
        T* pNew = arOther.pPtr;
        if (pNew)
            _InterlockedIncrement(reinterpret_cast<long*>(&pNew->uiRefCount));
        pPtr = pNew;
        if (pOld) {
            if (_InterlockedDecrement(reinterpret_cast<long*>(&pOld->uiRefCount)) == 0)
                delete pOld;
        }
    }
    return *this;
}

struct BSTScatterTableDefaultKVStorage;
template <class K>
struct BSTScatterTableDefaultHashPolicy;
template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    BSTScatterTableEntry(const K& arKey, const V& arValue, BSTScatterTableEntry* apNext) : kKey(arKey), kValue(arValue), pNext(apNext) {}

    K kKey;
    V kValue;
    BSTScatterTableEntry* pNext;
};
template <class Entry>
struct BSTScatterTableHeapAllocator;
template <class K, class V, class Storage, class Hash, class Allocator, int N>
struct BSTScatterTableTraits {
    typedef K key_type;
    typedef V mapped_type;
    typedef BSTScatterTableEntry<K, V, Storage> entry_type;
};

extern const uint32_t DAT_14380b520;

template <class Traits>
class BSTScatterTableKernel {
public:
    struct NoOpPreviousValueFunctor {
        void operator()(const typename Traits::mapped_type&) const {}
    };
    typedef typename Traits::entry_type entry_type;

    BSTScatterTableKernel() : uiSize(0), uiFree(0), uiGood(0), pSentinel(reinterpret_cast<const entry_type*>(&DAT_14380b520)) {}

    template <class Functor>
    bool SetAt(entry_type* apEntries, uint32_t auiHash, const typename Traits::key_type& arKey,
        const typename Traits::mapped_type& arValue, Functor& arFunctor);
    entry_type* GetNewEntry(entry_type* apEntries);
    static void ConstructEntry(entry_type* apEntry, entry_type* apNext, const typename Traits::key_type& arKey,
        const typename Traits::mapped_type& arValue)
    {
        new (apEntry) entry_type(arKey, arValue, apNext);
    }

    entry_type* GetAt(entry_type* apEntries, uint32_t auiHash, const typename Traits::key_type& arKey) const
    {
        entry_type* pFound = 0;
        if (apEntries) {
            entry_type* pEntry = &apEntries[auiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->kKey == arKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiGood;
    const entry_type* pSentinel;
};

// Q14: stand-in for the table's hash policy
inline uint32_t HashKey(unsigned __int64 auiKey)
{
    // Q14: align(8) is shaping: the game keeps this 4-byte hash in its own 8-byte stack unit (rsp+0x40)
    __declspec(align(8)) uint32_t uiHash;
    BSCRC32::GenerateCRC(uiHash, auiKey, 0);
    return uiHash;
}

// @f4-second-body 0x1412fc550
template <class Traits>
template <class Functor>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apEntries, uint32_t auiHash, const typename Traits::key_type& arKey,
    const typename Traits::mapped_type& arValue, Functor& arFunctor)
{
    if (!apEntries)
        return false;
    entry_type* pEntry = &apEntries[auiHash & (uiSize - 1)];
    if (!pEntry->pNext) {
        ConstructEntry(pEntry, const_cast<entry_type*>(pSentinel), arKey, arValue);
        --uiFree;
        return true;
    }
    entry_type* pFound = pEntry;
    do {
        if (pFound->kKey == arKey) {
            arFunctor(pFound->kValue);
            pFound->kValue = arValue;
            return true;
        }
        pFound = pFound->pNext;
    } while (pFound != pSentinel);
    entry_type* pNew = GetNewEntry(apEntries);
    if (pNew) {
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, pEntry->kKey, 0);
        entry_type* pHome = &apEntries[uiHash & (uiSize - 1)];
        if (pEntry == pHome) {
            ConstructEntry(pNew, pEntry->pNext, arKey, arValue);
            pEntry->pNext = pNew;
        } else {
            while (pHome->pNext != pEntry)
                pHome = pHome->pNext;
            memcpy_s(pNew, sizeof(entry_type), pEntry, sizeof(entry_type));
            pHome->pNext = pNew;
            ConstructEntry(pEntry, const_cast<entry_type*>(pSentinel), arKey, arValue);
        }
        return true;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
    typedef typename Traits::entry_type entry_type;
    typedef typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor NoOpPreviousValueFunctor;

    BSTScatterTableBase() : pEntries(0) {}

    void Reserve(uint32_t auiCount) { ReserveImpl(auiCount); }

    bool GetAtImpl(const typename Traits::key_type& arKey, typename Traits::mapped_type& arValue) const
    {
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey, 0);
        const entry_type* pEntry = this->GetAt(pEntries, uiHash, arKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->kValue;
        return bFound;
    }

    // The hash is a by-value parameter here: that keeps it in a register across the Rehash loop
    __forceinline void SetAtHash(uint32_t auiHash, const typename Traits::key_type& arKey, const typename Traits::mapped_type& arValue)
    {
        NoOpPreviousValueFunctor functor;
        while (!BSTScatterTableKernel<Traits>::SetAt(pEntries, auiHash, arKey, arValue, functor))
            Rehash();
    }
    __forceinline void SetAtImpl(const typename Traits::key_type& arKey, const typename Traits::mapped_type& arValue)
    {
        SetAtHash(HashKey(arKey), arKey, arValue);
    }

    void* unk18;
    entry_type* pEntries;

protected:
    void ReserveImpl(uint32_t auiCount);

private:
    void Rehash();
};

// Q14: stand-in for BSTHashMap, with only the two calls this function has inline
template <class K, class V>
class BSTHashMap {
public:
    typedef BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> >
        table_type;

    bool GetAt(const K& arKey, V& arValue) const { return kTable.GetAtImpl(arKey, arValue); }
    void SetAt(const K& arKey, const V& arValue) { kTable.SetAtImpl(arKey, arValue); }
    void Reserve(uint32_t auiCount) { kTable.Reserve(auiCount); }

    void* unk00;
    table_type kTable;
};

namespace BSStorageDefs {
enum ErrorCode {
    kErrorNone = 0
};
}

class BSStorage {
public:
    virtual ~BSStorage();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual BSStorageDefs::ErrorCode Read(unsigned __int64 auiSize, void* apBuffer) const;

    template <class T>
    BSStorageDefs::ErrorCode Read(T& arValue) const
    {
        // Q14: align(8) is shaping: the game keeps this 4-byte temporary in its own 8-byte stack unit (rsp+0x38)
        __declspec(align(8)) T temp;
        BSStorageDefs::ErrorCode eError = Read(sizeof(T), &temp);
        if (eError == BSStorageDefs::kErrorNone)
            arValue = temp;
        return eError;
    }
};

namespace BSScript {
class Object;
class IVMSaveLoadInterface;
struct IHandleReaderWriter {
    virtual ~IHandleReaderWriter();
    virtual void Unk01();
    virtual void Unk02();
    virtual bool ReadHandle(const BSStorage& arStorage, unsigned __int64& aruiHandle) const;
};
}
typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr;

extern __declspec(thread) int32_t etMemContextS;

struct MemoryContextScope {
    MemoryContextScope(int32_t aiContext)
    {
        iPrevious = etMemContextS;
        etMemContextS = aiContext;
    }
    ~MemoryContextScope() { etMemContextS = iPrevious; }

    int32_t iPrevious;
};

struct Unknown1412f9d00Entry;
class Unknown1412f9d00SharedPtr;
void BSTScatterTableKernel_NoOpFunctor_6(Unknown1412f9d00Entry* apEntry, Unknown1412f9d00SharedPtr* apValue);

// Q14: stand-in for the scatter table of BSTHashMap<BSTSmartPointer<BSScript::Object>, BSTSmartPointer<MagicEffectApplyFilterSet>>
class Unknown1412f9d00Table {
public:
    Unknown1412f9d00Table() : uiSize(0), uiFree(0), uiGood(0), pSentinel(&DAT_14380b520), pEntries(0) {}
    void Clear(void (*apFunction)(Unknown1412f9d00Entry*, Unknown1412f9d00SharedPtr*), bool abFree);
    bool QEmpty() const { return (uiSize - uiFree) == 0; }

    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiGood;
    const void* pSentinel;
    void* unk18;
    Unknown1412f9d00Entry* pEntries;
};

// Q14: stand-in for that hash map
class FilterSetMap {
public:
    ~FilterSetMap() { kTable.Clear(BSTScatterTableKernel_NoOpFunctor_6, true); }
    bool QEmpty() const { return kTable.QEmpty(); }

    void* unk00;
    Unknown1412f9d00Table kTable;
};

// Q14: stand-in for the key-loading closure LoadMap is given by MagicEffectApplyRegistrationList::Load
struct LoadObjectFunctor {
    LoadObjectFunctor(const BSStorage& arStorage, const BSScript::IVMSaveLoadInterface& arSaveLoadInterface) :
        rStorage(arStorage), rSaveLoadInterface(arSaveLoadInterface)
    {
    }

    const BSStorage& rStorage;
    const BSScript::IVMSaveLoadInterface& rSaveLoadInterface;
};

// Q14: noalias on this out-of-line callee is shaping. The game's compiler knew the callee does not keep the address of
// entryValid, so it stores entryValid = true after the key reader's vtable load, right before the call. Without it
// Visual C++ 2012 places that store before the vtable load.
__declspec(noalias) bool GameScript_LoadMap_5(FilterSetMap& aMapToLoad, const LoadObjectFunctor& aLoadKeyFunctor, const BSScript::IVMSaveLoadInterface& aSaveLoadInterface,
    const BSScript::IHandleReaderWriter& aHandleReaderWriter, const BSStorage& aStorage, bool& arDataValid);

namespace GameScript {
namespace Internal {
class MagicEffectApplyRegistrationList {
public:
    MagicEffectApplyRegistrationList() : uiRefCount(0) {}

    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    bool Load(const BSScript::IVMSaveLoadInterface& arSaveLoadInterface, const BSScript::IHandleReaderWriter& arHandleReaderWriter,
        const BSStorage& arStorage, bool& arDataValid)
    {
        MemoryContextScope context(0x12);
        return GameScript_LoadMap_5(kMap, LoadObjectFunctor(arStorage, arSaveLoadInterface), arSaveLoadInterface, arHandleReaderWriter, arStorage,
            arDataValid);
    }

    uint32_t uiRefCount;
    FilterSetMap kMap;
};
}
}

typedef BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList, BSTSmartPointerIntrusiveRefCount> ListPtr;

// Q14: stand-in for the key-loading closure
struct LoadKeyFunctor {
    bool operator()(unsigned __int64& aruiKey) const { return rHandleReaderWriter.ReadHandle(rStorage, aruiKey); }

    const BSScript::IHandleReaderWriter& rHandleReaderWriter;
    const BSStorage& rStorage;
};

// src: PC_PDB_2019 0x1412faa00
bool GameScript_LoadMap_2(BSTHashMap<unsigned __int64, ListPtr>& aMapToLoad, const LoadKeyFunctor& aLoadKeyFunctor,
    const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSScript::IHandleReaderWriter& aHandleReaderWriter, const BSStorage& aStorage,
    bool& arDataValid)
{
    uint32_t uiCount = 0;
    bool bResult = aStorage.Read(uiCount) == BSStorageDefs::kErrorNone;
    aMapToLoad.Reserve(uiCount);
    unsigned __int64 key;
    for (uint32_t i = 0; bResult && i < uiCount; ++i) {
        bool entryValid = true;
        bResult = aLoadKeyFunctor(key);
        if (bResult) {
            GameScript::Internal::MagicEffectApplyRegistrationList* pnewValue = new GameScript::Internal::MagicEffectApplyRegistrationList;
            ListPtr spnewValue(pnewValue);
            bResult = pnewValue->Load(aSaveLoadInterface, aHandleReaderWriter, aStorage, entryValid);
            if (bResult && entryValid && !pnewValue->kMap.QEmpty())
                aMapToLoad.SetAt(key, spnewValue);
        }
        arDataValid = arDataValid && entryValid;
    }
    return bResult;
}
}   // namespace f4m_1412faa00
