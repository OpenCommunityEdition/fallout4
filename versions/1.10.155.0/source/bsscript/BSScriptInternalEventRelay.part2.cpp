#include "f4_common.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <string.h>
#include <new>

// @f4 0x142795020
// BSScript::Internal::EventRelay::AddRelay   bsscriptinternaleventrelay.cpp:192
namespace f4m_142795030 {
namespace BSCRC32
{
	void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiData, unsigned int auiSeed);

	// BSFixedString keys hash by their pool entry pointer.
	inline void GenerateCRC(unsigned int& aruiCRC, const BSFixedString& akString, unsigned int auiSeed)
	{
		GenerateCRC(aruiCRC, *(const unsigned __int64*)&akString, auiSeed);
	}
}

// The scatter tables' end-of-chain marker (pack data_names: deadbeef).
extern char DAT_14380b50c;

// src: PC_PDB_2019 (BSIntrusiveRefCounted: one volatile 32-bit count)
class BSIntrusiveRefCounted
{
public:
	BSIntrusiveRefCounted() : uiRefCount(0) {}
	unsigned int IncRef() { return _InterlockedIncrement((long*)&uiRefCount); }
	unsigned int DecRef() { return _InterlockedDecrement((long*)&uiRefCount); }

	unsigned int uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount
{
	template <class T>
	static void Acquire(T* apPtr) { apPtr->IncRef(); }
	template <class T>
	static __forceinline void Release(T* apPtr)
	{
		if (apPtr->DecRef() == 0)
			delete apPtr;
	}
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
	BSTSmartPointer() : pPtr(0) {}
	BSTSmartPointer(const BSTSmartPointer& arRHS) : pPtr(arRHS.pPtr)
	{
		if (pPtr)
			RefManager::Acquire(pPtr);
	}
	~BSTSmartPointer()
	{
		if (pPtr)
			RefManager::Release(pPtr);
	}
	BSTSmartPointer& operator=(T* apRHS)
	{
		if (pPtr != apRHS)
		{
			if (apRHS)
				RefManager::Acquire(apRHS);
			T* pOld = pPtr;
			pPtr = apRHS;
			if (pOld)
				RefManager::Release(pOld);
		}
		return *this;
	}
	BSTSmartPointer& operator=(const BSTSmartPointer& arRHS)
	{
		if (pPtr != arRHS.pPtr)
		{
			T* pNew = arRHS.pPtr;
			if (pNew)
				RefManager::Acquire(pNew);
			T* pOld = pPtr;
			pPtr = pNew;
			if (pOld)
				RefManager::Release(pOld);
		}
		return *this;
	}
	T* operator->() const { return pPtr; }
	T& operator*() const { return *pPtr; }
	bool operator!() const { return pPtr == 0; }

	T* pPtr;
};

namespace BSScript
{
	class Object;
}

typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr;

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
	BSTScatterTableEntry(const Key& akKey, const Value& akValue, BSTScatterTableEntry* apNext) : key(akKey), value(akValue), pNext(apNext) {}
	Key key;
	Value value;
	BSTScatterTableEntry* pNext;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
	unsigned int GetHash(const Key& akKey) const
	{
		unsigned int uiHash;
		BSCRC32::GenerateCRC(uiHash, akKey, 0);
		return uiHash;
	}
};

inline bool operator==(const BSFixedString& akLHS, const BSFixedString& akRHS)
{
	return akLHS.pData == akRHS.pData;
}

template <class Entry>
struct BSTScatterTableHeapAllocator
{
	BSTScatterTableHeapAllocator() : pEntries(0) {}
	unsigned __int64 uiPad;
	Entry* pEntries;
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
	typedef Key KeyType;
	typedef Value ValueType;
	typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
	typedef HashPolicy HashPolicyType;
	typedef Allocator AllocatorType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::HashPolicyType
{
public:
	typedef typename Traits::KeyType Key;
	typedef typename Traits::ValueType Value;
	typedef typename Traits::EntryType Entry;

	struct NoOpPreviousValueFunctor
	{
		void operator()(const Value&) {}
	};

	BSTScatterTableKernel() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((const Entry*)&DAT_14380b50c) {}

	template <class Functor>
	bool SetAt(Entry* apEntries, unsigned int auiHash, const Key& akKey, const Value& akValue, Functor& arFunctor)
	{
		if (!apEntries)
			return false;
		Entry* pEntry = &apEntries[auiHash & (uiCapacity - 1)];
		if (!pEntry->pNext)
		{
			new (pEntry) Entry(akKey, akValue, const_cast<Entry*>(pSentinel));
			--uiFree;
			return true;
		}
		Entry* pCurrent = pEntry;
		do
		{
			if (pCurrent->key == akKey)
			{
				arFunctor(pCurrent->value);
				pCurrent->value = akValue;
				return true;
			}
			pCurrent = pCurrent->pNext;
		} while (pCurrent != pSentinel);

		Entry* pNew = GetNewEntry(apEntries);
		if (!pNew)
			return false;
		Entry* pHome = &apEntries[this->GetHash(pEntry->key) & (uiCapacity - 1)];
		if (pEntry == pHome)
		{
			new (pNew) Entry(akKey, akValue, pEntry->pNext);
			pEntry->pNext = pNew;
		}
		else
		{
			Entry* pPrev = pHome;
			while (pPrev->pNext != pEntry)
				pPrev = pPrev->pNext;
			memcpy_s(pNew, sizeof(Entry), pEntry, sizeof(Entry));
			pPrev->pNext = pNew;
			new (pEntry) Entry(akKey, akValue, const_cast<Entry*>(pSentinel));
		}
		return true;
	}

	Entry* GetNewEntry(Entry* apEntries);

	bool GetAt(const Key& akKey, Value& arValue) const
	{
		unsigned int uiHash = this->GetHash(akKey);
		const Entry* pFound = 0;
		if (kAllocator.pEntries)
		{
			const Entry* pEntry = &kAllocator.pEntries[uiHash & (uiCapacity - 1)];
			if (pEntry && pEntry->pNext)
			{
				do
				{
					if (pEntry->key == akKey)
					{
						pFound = pEntry;
						break;
					}
					pEntry = pEntry->pNext;
				} while (pEntry && pEntry != pSentinel);
			}
		}
		bool bFound = pFound != 0;
		if (bFound)
			arValue = pFound->value;
		return bFound;
	}

	unsigned int QSize() const { return uiCapacity - uiFree; }

	unsigned int uiPad08;
	unsigned int uiCapacity;
	unsigned int uiFree;
	unsigned int uiGood;
	const Entry* pSentinel;
	typename Traits::AllocatorType kAllocator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
public:
	typedef typename Traits::KeyType Key;
	typedef typename Traits::ValueType Value;

	__forceinline bool Insert(const Key& akKey, const Value& akValue)
	{
		return SetAt(akKey, akValue);
	}

	__forceinline bool SetAt(const Key& akKey, const Value& akValue)
	{
		return SetAtImpl(akKey, akValue);
	}

protected:
	__forceinline bool SetAtImpl(const Key& akKey, const Value& akValue)
	{
		unsigned int uiHash = this->GetHash(akKey);
		typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor kFunctor;
		while (!BSTScatterTableKernel<Traits>::SetAt(this->kAllocator.pEntries, uiHash, akKey, akValue, kFunctor))
			Rehash();
		return true;
	}

private:
	void Rehash();
};

template <class Key, class Value>
struct BSTDefaultScatterTable
{
	typedef BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
		BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > Table;
};

template <class Key, class Value, template <class, class> class Table>
class BSTHashMap
{
public:
	typedef typename Table<Key, Value>::Table TableType;

	unsigned __int64 uiPad;
	TableType kTable;
};

// The event relay's target list: script objects as both key and value.
struct ObjectSetTable
{
	ObjectSetTable() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel(&DAT_14380b50c), pEntries(0) {}

	unsigned int uiPad08;
	unsigned int uiCapacity;
	unsigned int uiFree;
	unsigned int uiGood;
	const void* pSentinel;
	unsigned __int64 uiPad18;
	void* pEntries;
};

struct ObjectSetMap
{
	unsigned __int64 uiPad;
	ObjectSetTable kTable;
};

// BSTScatterTableBase<object set>::SetAtImpl(const K&, const V&)
bool BSTScatterTableBase_SetAtImpl(ObjectSetTable* apTable, const ObjectPtr& akKey, const ObjectPtr& akValue);
// BSTScatterTableBase<object set>::KillTable<void (const K&, const V&)> and its do-nothing callback
void BSTScatterTableKernel_NoOpFunctor(const ObjectPtr& akKey, const ObjectPtr& akValue);
void BSTScatterTableBase_KillTable(ObjectSetTable* apTable, void (*apfnDestroy)(const ObjectPtr&, const ObjectPtr&), bool abFree);

namespace BSScript
{
	namespace Internal
	{
		// src: PC_PDB_2019 (the event relay of the script virtual machine)
		class EventRelay : public BSIntrusiveRefCounted
		{
		public:
			class TargetList;

			void AddRelay(const BSFixedString& asEventName, const ObjectPtr& apDestObj);

			BSTHashMap<BSFixedString, BSTSmartPointer<TargetList>, BSTDefaultScatterTable> kEvents;   // 0x08
		};

		// The objects a relayed event is sent to.
		// src: PC_PDB_2019
		class EventRelay::TargetList : public BSIntrusiveRefCounted
		{
		public:
			TargetList() {}
			~TargetList() { BSTScatterTableBase_KillTable(&kTargets.kTable, BSTScatterTableKernel_NoOpFunctor, true); }
			void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
			void operator delete(void* apPtr) { MemoryManager::Instance().Deallocate(apPtr, false); }

			void AddTarget(const ObjectPtr& apObject) { BSTScatterTableBase_SetAtImpl(&kTargets.kTable, apObject, apObject); }

			ObjectSetMap kTargets;   // 0x08
		};
	}
}

// src: PC_PDB_2019 0x142795030
void BSScript::Internal::EventRelay::AddRelay(const BSFixedString& asEventName, const ObjectPtr& apDestObj)
{
	BSTSmartPointer<TargetList> plist;
	if (!kEvents.kTable.GetAt(asEventName, plist) || !plist)
	{
		plist = new TargetList;
		kEvents.kTable.Insert(asEventName, plist);
	}
	plist->AddTarget(apDestObj);
}
}   // namespace f4m_142795030

// @f4 0x142795210
// BSScript::Internal::EventRelay::RemoveRelay   bsscriptinternaleventrelay.cpp:207
namespace f4m_142795220 {
// BSScript::Internal::EventRelay::RemoveRelay: stand-in layouts of the scatter table, the object set and the
// smart pointer it uses, then the function itself.

namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed);
    inline void GenerateCRC(unsigned int& auiCRC, const BSFixedString& arKey, unsigned int auiSeed) { GenerateCRC(auiCRC, *(const unsigned __int64*)&arKey, auiSeed); }
}

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}
    unsigned int IncRef() { return _InterlockedIncrement((long*)&uiRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement((long*)&uiRefCount); }

    unsigned int uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* apPtr) { apPtr->IncRef(); }
    template <class T>
    static void Release(T* apPtr)
    {
        if (apPtr->DecRef() == 0)
            delete apPtr;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        if (pPtr && pPtr->DecRef() == 0)
            delete pPtr;
    }
    BSTSmartPointer& operator=(T* apRHS)
    {
        T* pOld = pPtr;
        if (pOld != apRHS)
        {
            if (apRHS)
                RefManager::Acquire(apRHS);
            pPtr = apRHS;
            if (pOld && pOld->DecRef() == 0)
                delete pOld;
        }
        return *this;
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& arRHS)
    {
        return operator=(arRHS.pPtr);
    }
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }
    T* pPtr;
};

namespace BSScript
{
    class Object;
}

template <class K, class V>
struct BSTScatterTableEntry
{
    K Key;
    V Value;
    BSTScatterTableEntry* pNext;
};

// Scatter table kernel and storage layout.
template <class K, class V>
class BSTScatterTableBase
{
public:
    typedef BSTScatterTableEntry<K, V> Entry;

    ~BSTScatterTableBase();

    bool GetAtImpl(const K& arKey, V& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey, 0);
        const Entry* pFound = 0;
        if (pTable)
        {
            const Entry* pEntry = &pTable[uiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->Key.pData == arKey.pData)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        bool bFound = pFound != 0;
        if (bFound)
            arValue = pFound->Value;
        return bFound;
    }

    unsigned int uiUnknown00;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pTerminator;
    uint64_t uiAllocator;
    Entry* pTable;
};

template <class K, class V>
class BSTHashMapBase
{
public:
    bool GetAt(const K& arKey, V& arValue) const { return kTable.GetAtImpl(arKey, arValue); }
    bool Remove(const K& arKey);

    uint64_t uiUnknown00;
    BSTScatterTableBase<K, V> kTable;
};

// The target set of one event: BSTSet<BSTSmartPointer<BSScript::Object>> (table body at +8 of the set).
typedef BSTSmartPointer<BSScript::Object> ObjectPtr;
struct ObjectSetEntry
{
    ObjectPtr Key;
    ObjectPtr Value;
    ObjectSetEntry* pNext;
};
class ObjectSetTable
{
public:
    struct AlwaysMatchFunctor
    {
    };

    ~ObjectSetTable();
    bool ConditionalRemoveAt(ObjectSetEntry* apTable, unsigned int auiHash, const ObjectPtr& arKey, AlwaysMatchFunctor& arFunctor);
    bool RemoveAt(const ObjectPtr& arKey)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)arKey.pPtr, 0);
        AlwaysMatchFunctor kFunctor;
        return ConditionalRemoveAt(pTable, uiHash, arKey, kFunctor);
    }
    unsigned int QSize() const { return uiSize - uiFree; }

    unsigned int uiUnknown00;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    ObjectSetEntry* pTerminator;
    uint64_t uiAllocator;
    ObjectSetEntry* pTable;
};
class ObjectSet
{
public:
    bool Remove(const ObjectPtr& arObject) { return kTable.RemoveAt(arObject); }
    unsigned int QSize() const { return kTable.QSize(); }

    uint64_t uiUnknown00;
    ObjectSetTable kTable;
};

void BSTScatterTableKernel_NoOpFunctor(const ObjectPtr& arKey, const ObjectPtr& arValue);                                    // set entry killer
void BSTScatterTableBase_KillTable(ObjectSetTable* apTable, void (*apFunction)(const ObjectPtr&, const ObjectPtr&), bool abFree);  // KillTable
bool BSTScatterTableKernel_ConditionalRemoveAt(ObjectSetTable* apThis, ObjectSetEntry* apTable, unsigned int auiHash, const ObjectPtr& arKey,
                   ObjectSetTable::AlwaysMatchFunctor& arFunctor);                                         // kernel ConditionalRemoveAt

inline ObjectSetTable::~ObjectSetTable() { BSTScatterTableBase_KillTable(this, BSTScatterTableKernel_NoOpFunctor, true); }
inline bool ObjectSetTable::ConditionalRemoveAt(ObjectSetEntry* apTable, unsigned int auiHash, const ObjectPtr& arKey,
                                                AlwaysMatchFunctor& arFunctor)
{
    return BSTScatterTableKernel_ConditionalRemoveAt(this, apTable, auiHash, arKey, arFunctor);
}

// One event's destinations, and the relay that keeps them per event name.
namespace BSScript
{
    namespace Internal
    {
        // src: PC_PDB_2019 (class BSScript::Internal::EventRelay, 56 bytes)
        class EventRelay : public BSIntrusiveRefCounted
        {
        public:
            void RemoveRelay(const BSFixedString& asEventName, const BSTSmartPointer<BSScript::Object>& apDestObj);

            class TargetList;
            BSTHashMapBase<BSFixedString, BSTSmartPointer<TargetList> > kEvents;   // 0x8
        };

        // src: PC_PDB_2019 (class BSScript::Internal::EventRelay::TargetList, 56 bytes)
        class EventRelay::TargetList : public BSIntrusiveRefCounted
        {
        public:
            static void operator delete(void* pMemory) { MemoryManager::Instance().Deallocate(pMemory, false); }

            ObjectSet kTargets;   // 0x8
        };
    }
}

typedef BSTSmartPointer<BSScript::Internal::EventRelay::TargetList> TargetListPtr;
typedef BSTHashMapBase<BSFixedString, TargetListPtr> EventMap;
bool BSTHashMapBase_Remove(EventMap* apThis, const BSFixedString& arKey);   // the map's own Remove
template <>
inline bool EventMap::Remove(const BSFixedString& arKey) { return BSTHashMapBase_Remove(this, arKey); }

namespace BSScript
{
    namespace Internal
    {
        // Looks up the destination list of an event, takes the destination object out of it, and drops the event
        // again once its list is empty.
        // src: PC_PDB_2019 0x142795220
        void EventRelay::RemoveRelay(const BSFixedString& asEventName, const BSTSmartPointer<BSScript::Object>& apDestObj)
        {
            TargetListPtr pTargets;
            if (kEvents.GetAt(asEventName, pTargets) && pTargets)
            {
                pTargets->kTargets.Remove(apDestObj);

                if (pTargets->kTargets.QSize() == 0)
                    kEvents.Remove(asEventName);
            }
        }
    }
}
}   // namespace f4m_142795220

// @f4 0x1427953e0
// BSScript::Internal::EventRelay::RelayEvent   bsscriptinternaleventrelay.cpp:235
namespace f4m_1427953f0 {
// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x1427953f0 (function name, parameters and locals)
// src: PDB 1.10.155 (class, struct, member, enumeration, enumerator and layout of the stand-in types; untouched ranges are gaps named by their offset)

// deadbeef (src: PDB 1.10.155), the function-local static of the events map kernel's QTerminatorAddr: its terminator entry; the shared map does not name it.
extern unsigned int DAT_1438bec98;

namespace BSStringPool
{
    class Entry;
}

// src: PC_PDB_2019 0x141b41ca0, 0x141b41d40, 0x141b41e60, 0x141b41fe0; src: PDB 1.10.155 (its member)
class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const char* apString);
    ~BSFixedString();

    BSFixedString& operator=(const BSFixedString& arString);
    BSFixedString& operator=(const char* apString);
    const char* QString() const;


    BSStringPool::Entry* pData;
};

// not in the PDB: an always-inlined free operator leaves no record; the game compares the entry pointers (measured; operator const char* DIFFERs at its game copy)
inline bool operator==(const BSFixedString& a, const BSFixedString& b) { return a.pData == b.pData; }

// src: PC_PDB_2019 0x141b10830
namespace BSCRC32
{
    void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
}

// src: PDB 1.10.155 (struct template BSIntToType)
template <int TypeValue>
struct BSIntToType
{
};

// src: PDB 1.10.155 (function templates CRC: the eight-byte form and the one that picks it by size)
namespace BSCRC32
{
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

// src: PDB 1.10.155 (member, the default constructor, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (Acquire and Release with their parameter)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) apPtr->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (member, the constructors, the destructor, the assignments, the dereference and the conversions)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apRhs) : pPtr(apRhs) { RefCountPolicy<T>::Acquire(apRhs); }
    BSTSmartPointer(const BSTSmartPointer& aRhs) : pPtr(aRhs.pPtr) { RefCountPolicy<T>::Acquire(aRhs.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(T* apRhs)
    {
        T* pOldPtr = pPtr;
        if (apRhs != pOldPtr)
        {
            RefCountPolicy<T>::Acquire(apRhs);
            pPtr = apRhs;
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    const BSTSmartPointer& operator=(const BSTSmartPointer& aRhs)
    {
        if (aRhs.pPtr != pPtr)
        {
            T* pOldPtr = pPtr;
            pPtr = RefCountPolicy<T>::Acquire(aRhs.pPtr);
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    T* operator->() const { return pPtr; }
    bool operator!() const { return pPtr == 0; }
    T* GetPtr() const { return pPtr; }

    T* pPtr;
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& aKey) const { return BSCRC32::CRC(aKey, 0); }
};

// src: PDB 1.10.155 (struct templates: the entry storages, the entry, the heap allocator, the traits)
template <class TLookup, class TStored>
struct BSTScatterTableDefaultKVStorage
{
    const TLookup& QKey() const { return Key; }
    const TStored& QValue() const { return Value; }

    TLookup Key;
    TStored Value;
};

// src: PDB 1.10.155 (struct template BSTSetKeyValuePolicy: the stored value)
template <class TLookup, class TStored>
struct BSTSetKeyValuePolicy
{
    const TStored& QKey() const { return Value; }
    const TStored& QValue() const { return Value; }

    TStored Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: the key and value access and pNext)
template <class TLookup, class TStored, template <class, class> class TKVStorage>
struct BSTScatterTableEntry : protected TKVStorage<TLookup, TStored>
{
    const TLookup& QKey() const { return TKVStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TKVStorage<TLookup, TStored>::QValue(); }

    BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155 (struct template BSTScatterTableHeapAllocator)
template <class TEntry>
struct BSTScatterTableHeapAllocator
{
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits: the type names)
template <class TLookup, class TStored, template <class, class> class TKVStorage, class THashPolicy, class TAllocator, unsigned int uiMinSize>
struct BSTScatterTableTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef BSTScatterTableEntry<TLookup, TStored, TKVStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases, the members, the constructor, HashToIndex, GetAt and NoOpFunctor)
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

    // src: PDB 1.10.155 (static member NoOpFunctor with its parameters)
    static void NoOpFunctor(const KeyType& aKey, const ValueType& aValue);
    // NoOpFunctor of the registered-targets set (src: PDB 1.10.155): the shared map has no name at this address.
    static void BSTScatterTableKernel_NoOpFunctor(const KeyType& aKey, const ValueType& aValue);

    BSTScatterTableKernel()
        : uiSize(0), uiFree(0), uiLastFree(0), pTerminator(reinterpret_cast<EntryType*>(&DAT_1438bec98))
    {
    }

    unsigned int HashToIndex(unsigned int auiHash) const { return auiHash & (uiSize - 1); }

    const EntryType* GetAt(const EntryType* apTable, unsigned int aHashValue, const KeyType& aKey) const
    {
        const EntryType* pFound = 0;
        if (apTable)
        {
            const EntryType* pEntry = apTable + HashToIndex(aHashValue);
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

    template <class TFunctor>
    bool SetAt(EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey, const ValueType& aValue,
               TFunctor& arPreviousValueHandler);

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases, the table, GetAtImpl, SetAtImpl, ClearImpl, Rehash, KillTable and the destructor)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef BSTScatterTableKernel<TTraits> KernelType;
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    BSTScatterTableBase() : pTable(0) {}

protected:
    bool GetAtImpl(const KeyType& aKey, ValueType& aValue) const
    {
        const EntryType* pEntry = KernelType::GetAt(pTable, Hash(aKey), aKey);
        bool bFound = (pEntry != 0);
        if (bFound) aValue = pEntry->QValue();
        return bFound;
    }

    template <class TFunctor>
    bool SetAtImpl(const KeyType& aKey, const ValueType& aValue, TFunctor& arPreviousValue)
    {
        unsigned int uiHash = Hash(aKey);
        while (!KernelType::SetAt(pTable, uiHash, aKey, aValue, arPreviousValue))
            Rehash();
        return true;
    }

    bool SetAtImpl(const KeyType& aKey, const ValueType& aValue)
    {
        typename KernelType::NoOpPreviousValueFunctor functor;
        return SetAtImpl(aKey, aValue, functor);
    }

    void ClearImpl(bool abFreeMemory) { KillTable(KernelType::NoOpFunctor, abFreeMemory); }

    ~BSTScatterTableBase() { ClearImpl(true); }

private:
    void Rehash();

    template <class TFunctor>
    void KillTable(TFunctor& aFunctor, bool abFreeMemory);

public:
    EntryType* pTable;
};

// src: PDB 1.10.155 (class template BSTScatterTable over its traits)
template <class TLookup, class TStored, template <class, class> class TKVStorage, template <class> class THashPolicy,
          template <class> class TAllocator, unsigned int uiMinSize>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TKVStorage, THashPolicy<TLookup>,
                                                                             TAllocator<BSTScatterTableEntry<TLookup, TStored, TKVStorage> >, uiMinSize> >
{
};

// src: PDB 1.10.155 (struct template BSTDefaultScatterTable over the scatter table)
template <class TLookup, class TStored>
struct BSTDefaultScatterTable : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy,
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

// src: PDB 1.10.155 (class template BSTHashMapBase: the bases, GetAt and SetAt)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::TableType TableType;

    bool GetAt(const KeyType& aKey, ValueType& aValue) const { return GetAtImpl(aKey, aValue); }
    bool SetAt(const KeyType& aKey, const ValueType& aValue) { return SetAtImpl(aKey, aValue); }
};

// src: PDB 1.10.155 (class template BSTHashMap over its base)
template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

namespace BSScript
{
    class Variable;
    class IVirtualMachine;
    class Object;
    class ObjectTypeInfo;
    class IStackCallbackFunctor;

    // src: PDB 1.10.155 (class TypeInfo and its nested enumeration RawType)
    class TypeInfo
    {
    public:
        enum RawType
        {
            NONE = 0,
            OBJECT = 1,
            STRING = 2,
            INT = 3,
            FLOAT = 4,
            BOOL = 5,
            VAR = 6,
            STRUCT = 7,
            TYPE_MAX = 8,
            ARRAY_TYPE_START = 10,
            ARRAY_OBJECT = 11,
            ARRAY_STRING = 12,
            ARRAY_INT = 13,
            ARRAY_FLOAT = 14,
            ARRAY_BOOL = 15,
            ARRAY_VAR = 0x10,
            ARRAY_STRUCT = 0x11,
            ARRAY_TYPE_MAX = 0x12,
            RAWTYPE_FORCE_UINT32_SIZE = -1
        };
    };

    // src: PDB 1.10.155 (class IComplexType: base, virtual slot 1)
    class IComplexType : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IComplexType();
        virtual TypeInfo::RawType GetRawType() const = 0;
    };

    // src: PDB 1.10.155 (class ObjectTypeInfo: base, virtual slot 1, the name member at +0x10; the size, 0x58)
    class ObjectTypeInfo : public IComplexType
    {
    public:
        virtual ~ObjectTypeInfo();
        virtual TypeInfo::RawType GetRawType() const;

        BSFixedString sName;
        uint8_t unknown018[0x40];
    };

    // src: PDB 1.10.155 (class Variable: members; the size, 0x10)
    class Variable
    {
    public:
        TypeInfo VarType;
        unsigned __int64 uiValue;
    };

    // src: PDB 1.10.155 (class IStackCallbackFunctor: base, virtual slots 1 to 6; the size, 0x10)
    class IStackCallbackFunctor : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IStackCallbackFunctor();
        virtual void CallQueued() = 0;
        virtual void CallCanceled() = 0;
        virtual void StartMultiDispatch() = 0;
        virtual void EndMultiDispatch() = 0;
        virtual void operator()(Variable) = 0;
        virtual bool CanSave() const;
    };

    // src: PDB 1.10.155 (class Object: members at their offsets, IncRef, DecRef and the destructor; the size, 0x30)
    class Object
    {
    public:
        ~Object();

        void IncRef();
        unsigned int DecRef();

        unsigned int bConstructed : 1;
        unsigned int bInitialized : 1;
        unsigned int bValid : 1;
        unsigned int uiRemainingPropsToInit : 29;
        uint8_t unknown004[0x4];
        BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pType;
        BSFixedString sCurrentState;
        void* pLockStructure;
        unsigned __int64 hHandle;
        unsigned int uiRefCountAndHandleLock;
        uint8_t unknown02c[0x4];
    };
}

template <class T>
class BSScrapArray;

template <class T>
class BSTThreadScrapFunction;

namespace BSContainer
{
    // src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The function is BSScript::Internal::EventRelay::RelayEvent.
// src: PDB 1.10.155 (the captured locals' and parameters' names)
class lambda_abf463d387a6ff67dfaaf71451f5c192
{
public:
    const BSTThreadScrapFunction<bool(BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> const&)>& apFilter;
    BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& sprootType;
    BSScript::IVirtualMachine& arVM;
    unsigned __int64& aEventSource;
    const BSFixedString& aEventName;
    BSFixedString& fullEventName;
    BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& spsourceObject;
    const BSTThreadScrapFunction<bool(BSScrapArray<BSScript::Variable>&)>& aArguments;
    const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>& aspCallback;

    BSContainer::ForEachResult operator()(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& aspTargetObj) const;
};

// The registered-targets set's NoOpFunctor has no shared-map name, so this instance's ClearImpl names its placeholder
// BSTScatterTableKernel_NoOpFunctor (src: PDB 1.10.155).
template <>
inline void BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>,
    BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTSetKeyValuePolicy,
    BSTScatterTableDefaultHashPolicy<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> >,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>,
    BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTSetKeyValuePolicy> >, 8> >::ClearImpl(bool abFreeMemory)
{
    KillTable(BSTScatterTableKernel_NoOpFunctor, abFreeMemory);
}

// src: PDB 1.10.155 (struct template BSTSetTraits; the typedef names are ours)
template <class T, template <class> class THashPolicy, template <class> class TAllocator>
struct BSTSetTraits
{
    typedef T KeyType;
    typedef T ValueType;
    typedef BSTScatterTableEntry<T, T, BSTSetKeyValuePolicy> EntryType;
    typedef THashPolicy<T> HashPolicyType;
    typedef TAllocator<EntryType> AllocatorType;
    typedef BSTScatterTable<T, T, BSTSetKeyValuePolicy, THashPolicy, TAllocator, 8> TableType;
};

// src: PDB 1.10.155 (class template BSTSetBase: the bases, the member template ForEach with its parameter)
template <class TTraits>
class BSTSetBase : public TTraits, protected TTraits::TableType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::TableType TableType;

    template <class TFunctor>
    void ForEach(const TFunctor& arFunctor) const;

    // BSTSetBase::ForEach over the closure above (src: PDB 1.10.155): the one instance this unit calls; the shared map has no name for it.
    void BSTSetBase_ForEach(const lambda_abf463d387a6ff67dfaaf71451f5c192& arFunctor) const;
};

// src: PDB 1.10.155 (class template BSTSet over its base)
template <class T, template <class> class THashPolicy>
class BSTSet : public BSTSetBase<BSTSetTraits<T, THashPolicy, BSTScatterTableHeapAllocator> >
{
};

namespace BSScript
{
    namespace Internal
    {
        // src: PDB 1.10.155 (base, the nested target list, the constructor and the member; the size, 0x38)
        class EventRelay : public BSIntrusiveRefCounted
        {
        public:
            class TargetList : public BSIntrusiveRefCounted
            {
            public:
                BSTSet<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultHashPolicy> kTargets;
            };

            EventRelay() {}

            void RelayEvent(unsigned __int64 aEventSource, const BSFixedString& aEventName,
                            const BSTThreadScrapFunction<bool(BSScrapArray<BSScript::Variable>&)>& aArguments, IVirtualMachine& arVM,
                            const BSTThreadScrapFunction<bool(BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> const&)>& apFilter,
                            const BSTSmartPointer<IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>& aspCallback) const;

            BSTHashMap<BSFixedString, BSTSmartPointer<TargetList, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> kEvents;
        };
    }
}

// src: PC_PDB_2019 0x1427953f0
void BSScript::Internal::EventRelay::RelayEvent(unsigned __int64 aEventSource, const BSFixedString& aEventName,
                                                const BSTThreadScrapFunction<bool(BSScrapArray<BSScript::Variable>&)>& aArguments,
                                                IVirtualMachine& arVM,
                                                const BSTThreadScrapFunction<bool(BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> const&)>& apFilter,
                                                const BSTSmartPointer<IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>& aspCallback) const
{
    if (aspCallback.GetPtr())
        aspCallback->StartMultiDispatch();

    BSTSmartPointer<TargetList, BSTSmartPointerIntrusiveRefCount> spTargetList;
    if (kEvents.GetAt(aEventName, spTargetList) && spTargetList.GetPtr())
    {
        BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> sprootType;
        BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> spsourceObject;
        BSFixedString fullEventName;

        const lambda_abf463d387a6ff67dfaaf71451f5c192 visit = { apFilter, sprootType, arVM, aEventSource, aEventName, fullEventName, spsourceObject, aArguments, aspCallback };
        spTargetList->kTargets.BSTSetBase_ForEach(visit);
    }

    if (aspCallback.GetPtr())
        aspCallback->EndMultiDispatch();
}
}   // namespace f4m_1427953f0

// @f4 0x1427957f0
// BSScript::Internal::EventRelay::Load   bsscriptinternaleventrelay.cpp:389
namespace f4m_142795800 {
// Papyrus save game: reads a list of script names, each with the object type IDs
// that were bound to it, rebuilds a name -> type-set map and hands it to the caller.

class BSFixedString {
public:
    ~BSFixedString();
    void* data;
};

struct CachedString_FUN_141b41ca0 {
    CachedString_FUN_141b41ca0();
    BSFixedString str;
};

class ErrorMessageCore_FUN_14270a120 {
public:
    ErrorMessageCore_FUN_14270a120();
    virtual void Unk00();
};

class ErrorMessage_FUN_14270a140 : public ErrorMessageCore_FUN_14270a120 {
public:
    ~ErrorMessage_FUN_14270a140();
};

namespace BSScript {
namespace Internal {
template <class T>
class CachedErrorMessageImpl : public ErrorMessage_FUN_14270a140 {
public:
    CachedErrorMessageImpl(T m) : message(m) {}
    virtual void Unk00();
    T message;                              // +0x08
    CachedString_FUN_141b41ca0 cached;      // +0x10
};
}
}

extern "C" const char DAT_1430827f0[];
extern "C" const char DAT_142d8f538[];
int BSsprintf(char* buffer, size_t size, const char* format, ...);

class SaveStream {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual int Read(uint32_t size, void* out);
};

template <class T>
static inline bool ReadValue(SaveStream* stream, T& out)
{
    __declspec(align(8)) T value;
    int result = stream->Read(sizeof(T), &value);
    if (result == 0)
        out = value;
    return result == 0;
}

static inline void* HeapAllocate(size_t size)
{
    return MemoryManager::Instance().Allocate(size, 0, false);
}

static inline void HeapFree(void* p)
{
    MemoryManager::Instance().Deallocate(p, false);
}

__declspec(noalias) void BSCRC32_GenerateCRC(uint32_t* hash, const void* key, uint32_t seed);

struct ObjectTypeInfo;
void BSScript_Object_IncRef(ObjectTypeInfo* type);
int BSScript_Object_DecRef(ObjectTypeInfo* type);
void BSScript_Object_dtor(ObjectTypeInfo* type);

struct TypePtr {
    TypePtr() : ptr(0) {}
    TypePtr(const TypePtr& other) : ptr(other.ptr)
    {
        if (other.ptr)
            BSScript_Object_IncRef(other.ptr);
    }
    ~TypePtr()
    {
        ObjectTypeInfo* p = ptr;
        if (p && BSScript_Object_DecRef(p) == 0) {
            BSScript_Object_dtor(p);
            HeapFree(p);
        }
    }
    ObjectTypeInfo* ptr;
};

struct TypeEntry {
    TypePtr key;
    TypeEntry* next;                        // +0x08
};

extern char DAT_14380b50c[];
void BSTScatterTableKernel_NoOpFunctor(void* entry);

struct TypeSet_FUN_141318270 {
    __declspec(noalias) TypeSet_FUN_141318270(uint32_t count);
    TypeSet_FUN_141318270() : capacity(0), free(0), good(0), sentinel((TypeEntry*)DAT_14380b50c), entries(0) {}
    ~TypeSet_FUN_141318270();
    void Swap(TypeSet_FUN_141318270& other)
    {
        uint32_t c = capacity; capacity = other.capacity; other.capacity = c;
        uint32_t f = free; free = other.free; other.free = f;
        uint32_t g = good; good = other.good; other.good = g;
        TypeEntry* s = sentinel; sentinel = other.sentinel; other.sentinel = s;
        TypeEntry* e = entries; entries = other.entries; other.entries = e;
    }
    uint32_t unk00;
    uint32_t capacity;                      // +0x04
    uint32_t free;                          // +0x08
    uint32_t good;                          // +0x0c
    TypeEntry* sentinel;                    // +0x10
    uint64_t allocator;                     // +0x18
    TypeEntry* entries;                     // +0x20
};

__declspec(noalias) void BSTScatterTableBase_KillTable(TypeSet_FUN_141318270* set, void (*release)(void*), bool freeMemory);
void BSTScatterTableBase_Rehash(TypeSet_FUN_141318270* set)
{
    uint32_t oldCap = set->capacity;
    uint32_t newCap = oldCap ? (oldCap * 2) : 8;
    TypeEntry* oldEntries = set->entries;
    TypeEntry* newEntries = (TypeEntry*)HeapAllocate(sizeof(TypeEntry) * newCap);
    for (uint32_t i = 0; i < newCap; ++i)
        newEntries[i].next = 0;
    set->capacity = newCap;
    set->free = newCap;
    set->good = newCap;
    set->entries = newEntries;
    if (oldEntries) {
        for (uint32_t i = 0; i < oldCap; ++i) {
            if (oldEntries[i].next) {
                uint32_t h;
                BSCRC32_GenerateCRC(&h, oldEntries[i].key.ptr, 0);
                TypeEntry* e = &newEntries[h & (newCap - 1)];
                e->key.ptr = oldEntries[i].key.ptr;
                e->next = set->sentinel;
                --set->free;
            }
        }
        HeapFree(oldEntries);
    }
}

inline TypeSet_FUN_141318270::~TypeSet_FUN_141318270()
{
    BSTScatterTableBase_KillTable(this, BSTScatterTableKernel_NoOpFunctor, true);
}

struct TypeSet {
    TypeSet(uint32_t count) : base(count) {}
    TypeSet() {}
    uint64_t header;
    TypeSet_FUN_141318270 base;
};

struct TypeSetHolder {
    TypeSetHolder() : refCount(0) {}
    long refCount;
    uint32_t pad04;
    TypeSet set;                            // +0x08 (base at +0x10)
};

struct TypeSetPtr {
    TypeSetPtr(TypeSetHolder* p) : ptr(p)
    {
        if (p)
            _InterlockedIncrement(&p->refCount);
    }
    ~TypeSetPtr()
    {
        TypeSetHolder* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->set.base.~TypeSet_FUN_141318270();
            HeapFree(p);
        }
    }
    TypeSetHolder* operator->() const { return ptr; }
    TypeSetHolder* ptr;
};

struct MapEntry;
extern char DAT_1438bec98[];
void BSTScatterTableKernel_NoOpFunctor_2(void* entry);

struct TypeMap_FUN_142797c30 {
    __declspec(noalias) TypeMap_FUN_142797c30(uint32_t count);
    TypeMap_FUN_142797c30() : capacity(0), free(0), good(0), sentinel((MapEntry*)DAT_1438bec98), entries(0) {}
    ~TypeMap_FUN_142797c30();
    void Swap(TypeMap_FUN_142797c30& other)
    {
        uint32_t c = capacity; capacity = other.capacity; other.capacity = c;
        uint32_t f = free; free = other.free; other.free = f;
        uint32_t g = good; good = other.good; other.good = g;
        MapEntry* s = sentinel; sentinel = other.sentinel; other.sentinel = s;
        MapEntry* e = entries; entries = other.entries; other.entries = e;
    }
    uint32_t unk00;
    uint32_t capacity;                      // +0x04
    uint32_t free;                          // +0x08
    uint32_t good;                          // +0x0c
    MapEntry* sentinel;                     // +0x10
    uint64_t allocator;                     // +0x18
    MapEntry* entries;                      // +0x20
};

__declspec(noalias) void BSTScatterTableBase_KillTable_2(TypeMap_FUN_142797c30* map, void (*release)(void*), bool freeMemory);
struct MapEntry {
    BSFixedString key;
    TypeSetPtr value;
    MapEntry* next;
};
bool BSTScatterTableKernel_SetAt(TypeMap_FUN_142797c30* map, MapEntry* entries, uint32_t hash, const CachedString_FUN_141b41ca0* key, const TypeSetPtr* value, bool* inserted)
{
    if (!entries)
        return false;
    uint32_t mask = map->capacity - 1;
    MapEntry* e = &entries[hash & mask];
    if (!e->next) {
        e->key.data = key->str.data;
        e->value.ptr = value->ptr;
        if (value->ptr) _InterlockedIncrement(&value->ptr->refCount);
        e->next = map->sentinel;
        --map->free;
        return true;
    }
    MapEntry* p = e;
    do {
        if (p->key.data == key->str.data) {
            p->value.ptr = value->ptr;
            return true;
        }
        p = p->next;
    } while (p != map->sentinel);
    if (!map->free)
        return false;
    MapEntry* slot = 0;
    do {
        map->good = (map->good - 1) & mask;
        if (!entries[map->good].next)
            slot = &entries[map->good];
    } while (!slot);
    --map->free;
    uint32_t homeHash;
    BSCRC32_GenerateCRC(&homeHash, e->key.data, 0);
    MapEntry* home = &entries[homeHash & (map->capacity - 1)];
    if (e == home) {
        slot->key.data = key->str.data;
        slot->value.ptr = value->ptr;
        slot->next = e->next;
        e->next = slot;
    } else {
        MapEntry* prev = home;
        while (prev->next != e) prev = prev->next;
        memcpy_s(slot, sizeof(MapEntry), e, sizeof(MapEntry));
        prev->next = slot;
        e->key.data = key->str.data;
        e->value.ptr = value->ptr;
        e->next = map->sentinel;
    }
    return true;
}
__declspec(noalias) void BSTScatterTableBase_Rehash_2(TypeMap_FUN_142797c30* map);

inline TypeMap_FUN_142797c30::~TypeMap_FUN_142797c30()
{
    BSTScatterTableBase_KillTable_2(this, BSTScatterTableKernel_NoOpFunctor_2, true);
}

struct TypeMap {
    TypeMap(uint32_t count) : base(count) {}
    TypeMap() {}
    uint64_t header;
    TypeMap_FUN_142797c30 base;
};

struct TypeMapHolder {
    TypeMapHolder() : refCount(0) {}
    long refCount;
    uint32_t pad04;
    TypeMap map;                            // +0x08 (base at +0x10)
};

struct TypeMapPtr {
    void Assign(TypeMapHolder* p)
    {
        if (p)
            _InterlockedIncrement(&p->refCount);
        TypeMapHolder* old = ptr;
        if (old != p) {
            ptr = p;
            p = old;
        }
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->map.base.~TypeMap_FUN_142797c30();
            HeapFree(p);
        }
    }
    TypeMapHolder* ptr;
};

class StringTable;
bool Internal_ReadableStringTable_ReadString(StringTable* strings, SaveStream* stream, CachedString_FUN_141b41ca0* name);

class LoadContext {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V0a();
    virtual bool GetTypeInfo(uint64_t typeID, TypePtr* out);
    virtual void V0c(); virtual void V0d(); virtual void V0e(); virtual void V0f();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13();
    virtual void V14();
    virtual StringTable* GetStrings();
};

class ErrorLog {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V0a(); virtual void V0b();
    virtual void V0c(); virtual void V0d(); virtual void V0e(); virtual void V0f();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13();
    virtual void V14(); virtual void V15(); virtual void V16(); virtual void V17();
    virtual void V18(); virtual void V19(); virtual void V1a(); virtual void V1b();
    virtual void V1c(); virtual void V1d(); virtual void V1e(); virtual void V1f();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V2a(); virtual void V2b();
    virtual void V2c(); virtual void V2d(); virtual void V2e(); virtual void V2f();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33();
    virtual void V34(); virtual void V35(); virtual void V36(); virtual void V37();
    virtual void V38(); virtual void V39(); virtual void V3a(); virtual void V3b();
    virtual void V3c();
    virtual void PostError(const ErrorMessage_FUN_14270a140& error, int severity);
};

bool Internal_EventRelay_Load(SaveStream* stream, LoadContext* context, ErrorLog* log, bool* outOk, TypeMapPtr* outMap)
{
    uint32_t count = 0;
    bool ok = ReadValue(stream, count);
    TypeMap map(count);
    for (uint32_t i = 0; i < count; ++i) {
        if (!ok)
            break;
        CachedString_FUN_141b41ca0 name;
        uint32_t typeCount = 0;
        ok = Internal_ReadableStringTable_ReadString(context->GetStrings(), stream, &name) && ReadValue(stream, typeCount);
        TypeSet set(typeCount);
        uint32_t j = 0; uint32_t* apJ[1] = { &j }; for (; *apJ[0] < typeCount; ++(*apJ[0])) {
            if (!ok)
                break;
            uint64_t typeID = 0;
            ok = ReadValue(stream, typeID);
            if (ok) {
                TypePtr type;
                if (context->GetTypeInfo(typeID, &type)) {
                    uint32_t hash;
                    BSCRC32_GenerateCRC(&hash, type.ptr, 0);
                    for (;;) {
                        TypeEntry* entries = set.base.entries;
                        if (entries) {
                            uint32_t mask = set.base.capacity - 1;
                            TypeEntry* e = &entries[hash & mask];
                            if (!e->next) {
                                new (&e->key) TypePtr(type);
                                e->next = set.base.sentinel;
                                --set.base.free;
                                break;
                            }
                            TypeEntry* p = e;
                            do {
                                if (p->key.ptr == type.ptr)
                                    goto found;
                                p = p->next;
                            } while (p != set.base.sentinel);
                            TypeEntry* slot = 0;
                            if (set.base.free) {
                                do {
                                    set.base.good = (set.base.good - 1) & mask;
                                    TypeEntry* c = &entries[set.base.good];
                                    if (!c->next)
                                        slot = c;
                                } while (!slot);
                                --set.base.free;
                                uint32_t homeHash;
                                BSCRC32_GenerateCRC(&homeHash, e->key.ptr, 0);
                                TypeEntry* home = &entries[homeHash & (set.base.capacity - 1)];
                                if (e == home) {
                                    TypeEntry* next = e->next;
                                    new (&slot->key) TypePtr(type);
                                    slot->next = next;
                                    e->next = slot;
                                } else {
                                    TypeEntry* prev = home;
                                    while (prev->next != e)
                                        prev = prev->next;
                                    memcpy_s(slot, sizeof(TypeEntry), e, sizeof(TypeEntry));
                                    prev->next = slot;
                                    new (&e->key) TypePtr(type);
                                    e->next = set.base.sentinel;
                                }
                                break;
                            }
                        }
                        BSTScatterTableBase_Rehash(&set.base);
                    }
                found:;
                } else {
                    char buffer[0x400];
                    BSsprintf(buffer, 0x400, DAT_1430827f0, typeID);
                    log->PostError(BSScript::Internal::CachedErrorMessageImpl<char*>(buffer), 2);
                    *outOk = false;
                }
            }
        }
        if (ok) {
            if (set.base.capacity != set.base.free) {
                void* memory = HeapAllocate(sizeof(TypeSetHolder));
                TypeSetHolder* holder = memory ? new (memory) TypeSetHolder : 0;
                TypeSetPtr value(holder);
                set.base.Swap(value->set.base);
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, name.str.data, 0);
                bool inserted;
                while (!BSTScatterTableKernel_SetAt(&map.base, map.base.entries, hash, &name, &value, &inserted))
                    BSTScatterTableBase_Rehash_2(&map.base);
            }
        } else {
            log->PostError(BSScript::Internal::CachedErrorMessageImpl<const char*>(DAT_142d8f538), 2);
        }
    }
    if (ok && (map.base.capacity - map.base.free) != 0) {
        void* memory = HeapAllocate(sizeof(TypeMapHolder));
        TypeMapHolder* holder = memory ? new (memory) TypeMapHolder : 0;
        outMap->Assign(holder);
        map.base.Swap(outMap->ptr->map.base);
    }
    return ok;
}
}   // namespace f4m_142795800

// @f4 0x142796290
// BSScript::Internal::`anonymous namespace'::FindTypeForFunctionDefinition   bsscriptinternaleventrelay.cpp:108
namespace f4m_1427962a0 {
// The reference count shared by the engine's intrusively counted classes.
class BSIntrusiveRefCounted {
public:
    void IncRef() { _InterlockedIncrement(&iRefCount); }
    uint32_t DecRef() { return _InterlockedDecrement(&iRefCount); }

    volatile long iRefCount;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* object) { object->IncRef(); }
    template <class T>
    static void Release(T* object)
    {
        if (object->DecRef() == 0)
            delete object;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* object = pPtr;
        if (object)
            RefManager::Release(object);
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& rhs) { return *this = rhs.pPtr; }
    BSTSmartPointer& operator=(T* object)
    {
        T* old = pPtr;
        if (object != old) {
            if (object)
                RefManager::Acquire(object);
            pPtr = object;
            if (old)
                RefManager::Release(old);
        }
        return *this;
    }
    void Reset()
    {
        T* old = pPtr;
        if (old) {
            pPtr = 0;
            RefManager::Release(old);
        }
    }

    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

namespace BSScript {

// src: PC_PDB_2019 (vtable, then BSIntrusiveRefCounted at 8)
class IFunction : public BSIntrusiveRefCounted {
public:
    virtual ~IFunction();
};

// src: PC_PDB_2019 (vtable, BSIntrusiveRefCounted at 8, name, parent type)
class ObjectTypeInfo : public BSIntrusiveRefCounted {
public:
    virtual ~ObjectTypeInfo();

    ObjectTypeInfo* GetParent() const { return pParentTypeInfo; }
    bool GetStateFunction(const BSFixedString& asStateName, const BSFixedString& asFunctionName,
                          BSTSmartPointer<IFunction>& arFunction, bool abAllowParentStates) const;

    BSFixedString sName;
    ObjectTypeInfo* pParentTypeInfo;
};

}  // namespace BSScript

extern const BSFixedString sEmptyStateNameC;   // the empty state's name

namespace BSScript {
namespace Internal {
namespace {

// Finds the type in apSourceType's ancestry, topmost first, that defines asFunctionName.
// src: PC_PDB_2019 0x1427962a0
bool FindTypeForFunctionDefinition(const BSTSmartPointer<ObjectTypeInfo>& apSourceType, const BSFixedString& asFunctionName,
                                   BSTSmartPointer<ObjectTypeInfo>& arOutType)
{
    bool found = false;
    arOutType.Reset();
    if (apSourceType) {
        BSTSmartPointer<ObjectTypeInfo> pparentType;
        pparentType = apSourceType->GetParent();
        if (pparentType && FindTypeForFunctionDefinition(pparentType, asFunctionName, arOutType)) {
            found = true;
        } else {
            BSTSmartPointer<IFunction> pdummy;
            found = apSourceType->GetStateFunction(sEmptyStateNameC, asFunctionName, pdummy, true);
            if (found)
                arOutType = apSourceType;
        }
    }
    return found;
}

}  // namespace
}  // namespace Internal
}  // namespace BSScript
}   // namespace f4m_1427962a0

// @f4 0x142796b50
// <lambda_3a5d9d4ffdb182da59eac70a88bd4d9a>::operator()   bsscriptinternaleventrelay.cpp:469
namespace f4m_142796b60 {
// src: modding community (the engine's pooled string handle)
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const char* text);
    const char* QString() const;

    void* pData;
};

class FixedLengthMemoryManagementPol {};

// A string in a fixed buffer of N characters.  src: PC_PDB_2019 (BSStringT<char,1024,FixedLengthMemoryManagementPol>)
template <class T, int N, class MemoryPolicy>
class BSStringT : public MemoryPolicy {
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    ~BSStringT() { pString = 0; }

    int SPrintF(const char* format, ...);
    const T* QString() const { return pString ? pString : ""; }

private:
    T fixedBuffer[N];
    T* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

template <class T> class BSTSmartPointer;

namespace BSScript {

class Object {
public:
    void CastToString(char* buffer, uint32_t bufferSize, bool quoteStrings) const;
};

// src: modding community (vtable order: ConvertHandleToString is slot 15)
class IObjectHandlePolicy {
public:
    virtual ~IObjectHandlePolicy();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Unknown0C();
    virtual void Unknown0D();
    virtual void Unknown0E();
    virtual void ConvertHandleToString(uint64_t handle, BSFixedString& name) const = 0;
};

// src: modding community (vtable order: GetObjectHandlePolicy is slot 52); the earlier slots are not modelled yet
class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Unknown0C();
    virtual void Unknown0D();
    virtual void Unknown0E();
    virtual void Unknown0F();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void Unknown15();
    virtual void Unknown16();
    virtual void Unknown17();
    virtual void Unknown18();
    virtual void Unknown19();
    virtual void Unknown1A();
    virtual void Unknown1B();
    virtual void Unknown1C();
    virtual void Unknown1D();
    virtual void Unknown1E();
    virtual void Unknown1F();
    virtual void Unknown20();
    virtual void Unknown21();
    virtual void Unknown22();
    virtual void Unknown23();
    virtual void Unknown24();
    virtual void Unknown25();
    virtual void Unknown26();
    virtual void Unknown27();
    virtual void Unknown28();
    virtual void Unknown29();
    virtual void Unknown2A();
    virtual void Unknown2B();
    virtual void Unknown2C();
    virtual void Unknown2D();
    virtual void Unknown2E();
    virtual void Unknown2F();
    virtual void Unknown30();
    virtual void Unknown31();
    virtual void Unknown32();
    virtual void Unknown33();
    virtual IObjectHandlePolicy& GetObjectHandlePolicy() const = 0;
};

}  // namespace BSScript

template <class T>
class BSTSmartPointer {
public:
    T* pPtr;
};

// The lambda in BSScript/BSScriptInternalEventRelay.cpp that describes one registration: what it captures, in order.
class lambda_3a5d9d4ffdb182da59eac70a88bd4d9a {
public:
    void operator()(BSFixedString& arMessage) const;

private:
    const char* pPrefix;
    uint64_t aEventSource;
    const BSTSmartPointer<BSScript::Object>& spobject;
    const BSFixedString& aEventName;
    BSScript::IVirtualMachine& arVM;
};

// src: PC_PDB_2019 0x142796b60
void lambda_3a5d9d4ffdb182da59eac70a88bd4d9a::operator()(BSFixedString& arMessage) const
{
    char buffer[1024];
    spobject.pPtr->CastToString(buffer, 1024, false);

    BSFixedString objectName;
    arVM.GetObjectHandlePolicy().ConvertHandleToString(aEventSource, objectName);

    BSStringT<char, 1024, FixedLengthMemoryManagementPol> sourceObjString;
    sourceObjString.SPrintF("%s%s registered for %s from %s", pPrefix, buffer, aEventName.QString(), objectName.QString());
    arMessage = sourceObjString.QString();
}
}   // namespace f4m_142796b60

// @f4 0x142796f20
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::Internal::EventRelay::TargetList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefa   bstscattertable.h:1200
namespace f4m_142796f30 {
namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

namespace BSStringPool
{
class Entry;
}

// src: PC_PDB_2019 (BSFixedString: the pooled string entry; assignment bound in the symbol map)
class BSFixedString
{
public:
    BSFixedString& operator=(const BSFixedString& arRHS);

    BSStringPool::Entry* pData;
};

namespace BSCRC32
{
void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

template <class T>
struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer<T, RefManager>: one pointer; assignment bound in the symbol map)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    const BSTSmartPointer& operator=(const BSTSmartPointer& arRHS);
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

// src: PC_PDB_2019 (BSTScatterTable building blocks: an entry is the key/value storage, then the chain pointer)
template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    ~BSTScatterTableDefaultKVStorage();

    Key key;
    Value value;
};

template <class Key, class Value>
struct BSTSetKeyValuePolicy
{
    Key key;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : public Storage<Key, Value>
{
    ~BSTScatterTableEntry() { pNext = 0; }

    BSTScatterTableEntry* pNext;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy;

template <>
struct BSTScatterTableDefaultHashPolicy<BSFixedString>
{
    unsigned int operator()(const BSFixedString& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(akKey.pData), 0);
        return uiHash;
    }
};

template <class T>
struct BSTScatterTableDefaultHashPolicy<BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount> >
{
    unsigned int operator()(const BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(akKey.pPtr), 0);
        return uiHash;
    }
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::HashPolicyType
{
public:
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typedef typename Traits::EntryType Entry;

    struct AlwaysMatchFunctor
    {
    };

    unsigned int QSize() const { return uiCapacity - uiFree; }

    // src: reasoned name (an empty slot below the end)
    static bool IsUnoccupied(const Entry* apEntry, const Entry* apEnd) { return apEntry < apEnd && !apEntry->pNext; }
    // the first occupied slot at or after apEntry (kept copy e.g. 0x141735b20)
    // Q14: the condition in an inline call keeps the game's top-tested loop
    static Entry* GetOccupied(Entry* apEntry, const Entry* apEnd)
    {
        while (IsUnoccupied(apEntry, apEnd))
            ++apEntry;
        return apEntry;
    }
    static void DestructEntry(Entry* apEntry) { apEntry->~Entry(); }

    template <class Functor>
    bool ConditionalRemoveAt(Entry* apTable, unsigned int auiHashValue, const Key& akKey, Functor& aFunctor);

    unsigned int uiPad00;       // 0x00
    unsigned int uiCapacity;    // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiGood;        // 0x0c
    Entry* pSentinel;           // 0x10
};

// src: reasoned name (the iterators' common base with a user destructor)
// Q14: the destructor keeps the iterator in its home slot through the optimizer, as the game's code does (the remove
// path keeps its null test of the current entry)
class BSTIteratorBase
{
public:
    ~BSTIteratorBase() {}
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;
    typedef typename Kernel::Key Key;
    typedef typename Kernel::Entry Entry;

    // src: PC_PDB_2019 (BSTScatterTableBase<>::Iterator: the current slot and the end of the table)
    struct Iterator : public BSTIteratorBase
    {
        Iterator(Entry* apEntry, Entry* apEnd) : pEntry(apEntry), pEnd(apEnd) {}
        // Q14: member-wise assignment (the implicit one copies the removal result through a stack temporary)
        Iterator& operator=(const Iterator& arOther)
        {
            pEntry = arOther.pEntry;
            pEnd = arOther.pEnd;
            return *this;
        }
        Iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const Iterator& arOther) const { return pEntry != arOther.pEntry; }
        Entry* operator->() const { return pEntry; }

        Entry* pEntry;
        Entry* pEnd;
    };

    Iterator begin()
    {
        Entry* pEntry = 0;
        Entry* pEnd = 0;
        if (pTable)
        {
            pEntry = pTable;
            pEnd = pTable + this->uiCapacity;
            pEntry = Kernel::GetOccupied(pEntry, pEnd);
        }
        return Iterator(pEntry, pEnd);
    }
    Iterator end()
    {
        Entry* pEnd = pTable ? pTable + this->uiCapacity : 0;
        return Iterator(pEnd, pEnd);
    }

    bool RemoveImpl(const Key& akKey)
    {
        typename Kernel::AlwaysMatchFunctor kMatch;
        return Kernel::ConditionalRemoveAt(pTable, (*this)(akKey), akKey, kMatch);
    }

protected:
    // kept copies e.g. 0x14131ae90
    Iterator RemoveAtImpl(const Iterator& aIter)
    {
        Entry* pEntry = aIter.pEntry;
        if (pEntry)
        {
            Entry* pNext = pEntry->pNext;
            if (pNext)
            {
                if (pNext == this->pSentinel)
                {
                    Entry* pHome = &pTable[(*this)(pEntry->key) & (this->uiCapacity - 1)];
                    if (pHome != pEntry)
                    {
                        while (pHome->pNext != pEntry)
                            pHome = pHome->pNext;
                        pHome->pNext = this->pSentinel;
                    }
                    pNext = pEntry;
                    ++pEntry;
                }
                else
                {
                    pEntry->key = pNext->key;
                    pEntry->value = pNext->value;
                    pEntry->pNext = pNext->pNext;
                    if (pNext < pEntry)
                        ++pEntry;
                }
                Kernel::DestructEntry(pNext);
                ++this->uiFree;
            }
            pEntry = Kernel::GetOccupied(pEntry, aIter.pEnd);
        }
        return Iterator(pEntry, aIter.pEnd);
    }

    template <class Functor>
    void ConditionalRemoveImpl(Functor& aFunctor)
    {
        Iterator curr = begin();
        const Iterator last = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        while (curr != last && eResult == BSContainer::kContinue)
        {
            bool bshouldDelete = false;
            eResult = aFunctor(curr->key, curr->value, bshouldDelete);
            if (bshouldDelete)
                curr = RemoveAtImpl(curr);
            else
                ++curr;
        }
    }

public:
    void* pAllocatorPad;        // 0x18
    Entry* pTable;              // 0x20
};

namespace BSScript
{
class Object;
}
typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr;

// src: PC_PDB_2019 (a set of object pointers: BSTSetKeyValuePolicy entries)
typedef BSTScatterTableBase<BSTScatterTableTraits<ObjectPtr, ObjectPtr, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<ObjectPtr>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<ObjectPtr, ObjectPtr, BSTSetKeyValuePolicy> >, 8> > ObjectSet;

namespace BSScript
{
namespace Internal
{
namespace EventRelay
{
// src: PC_PDB_2019 (TargetList: a reference count, then the set of target objects at +0x10)
class TargetList
{
public:
    bool IsEmpty() const { return kObjects.QSize() == 0; }

    long uiRefCount;        // 0x00
    unsigned int uiPad04;   // 0x04
    void* pPad08;           // 0x08
    ObjectSet kObjects;     // 0x10
};

typedef BSTSmartPointer<TargetList, BSTSmartPointerIntrusiveRefCount> TargetListPtr;

// src: PC_PDB_2019 (RemoveObjectFunctor: pTargetObj at +0)
class RemoveObjectFunctor
{
public:
    BSContainer::ForEachResult operator()(const BSFixedString&, TargetListPtr& aspTargets, bool& abshouldDelete) const
    {
        abshouldDelete = !aspTargets;
        if (!abshouldDelete)
        {
            aspTargets->kObjects.RemoveImpl(pTargetObj);
            abshouldDelete = aspTargets->IsEmpty();
        }
        return BSContainer::kContinue;
    }

    ObjectPtr pTargetObj;
};
}
}
}

typedef BSTScatterTableTraits<BSFixedString, BSScript::Internal::EventRelay::TargetListPtr, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<BSFixedString>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::Internal::EventRelay::TargetListPtr, BSTScatterTableDefaultKVStorage> >, 8>
    TargetTableTraits;

// src: PC_PDB_2019 0x142796f30
template void BSTScatterTableBase<TargetTableTraits>::ConditionalRemoveImpl<BSScript::Internal::EventRelay::RemoveObjectFunctor>(
    BSScript::Internal::EventRelay::RemoveObjectFunctor& aFunctor);
}   // namespace f4m_142796f30
