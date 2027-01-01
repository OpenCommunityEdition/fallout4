#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <string.h>
#include <new>
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSScrapArray.h"

// @f4 0x141312ba0
// GameScript::CustomEventHandler::PreSave   bgsgamescriptcustomeventhandler.cpp:500
namespace f4m_141312bb0 {
// src: PDB 1.10.155
extern "C" unsigned tls_index;
extern __declspec(thread) int etMemContextS;

namespace BSScript {
    class IVMSaveLoadInterface;
    class Object;
    class IVirtualMachine;
}

namespace GameScript {
    namespace Internal {
        class CustomEventRelay {
        public:
            void PreSave(BSScript::IVMSaveLoadInterface& arSaveLoadInterface) const;
        };
    }
}

template <class T>
struct BSTSmartPointer {
    T* pPtr;
};

struct ScatterEntry {
    BSTSmartPointer<BSScript::Object> Key;
    BSTSmartPointer<GameScript::Internal::CustomEventRelay> Value;
    ScatterEntry* pNext;
};

struct ScatterTable {
    char pad0[0x0c];
    unsigned int uiSize;
    char pad8[0x18];
    ScatterEntry* pTable;
};

struct MarkerScope {
    int saved;
    MarkerScope() : saved(etMemContextS) { etMemContextS = 18; }
    ~MarkerScope() { etMemContextS = saved; }
};

namespace GameScript {
    class CustomEventHandler {
    public:
        virtual ~CustomEventHandler();

        // src: PC_PDB_2019 0x141312bb0
        void PreSave(BSScript::IVMSaveLoadInterface& arSaveLoadInterface) const;

        char pad08[8];
        void* pVM;
        mutable BSSpinLock CustomEventLock;
        ScatterTable CustomEventRelays;
    };
}

void GameScript::CustomEventHandler::PreSave(BSScript::IVMSaveLoadInterface& arSaveLoadInterface) const
{
    MarkerScope guard;
    BSAutoLock<BSSpinLock> autoLock(CustomEventLock);

    ScatterEntry* pEntry = nullptr;
    ScatterEntry* pEnd = nullptr;
    ScatterEntry* pTable = this->CustomEventRelays.pTable;
    if (pTable != nullptr) {
        pEntry = this->CustomEventRelays.pTable;
        pEnd = &pTable[this->CustomEventRelays.uiSize];
        while (pEntry < pEnd ? pEntry->pNext == nullptr : false)
            ++pEntry;
    }
    ScatterEntry* pLast;
    if (this->CustomEventRelays.pTable != nullptr)
        pLast = &pTable[this->CustomEventRelays.uiSize];
    else
        pLast = nullptr;

    while (pEntry != pLast) {
        pEntry->Value.pPtr->PreSave(arSaveLoadInterface);
        do
            ++pEntry;
        while (pEntry < pEnd && pEntry->pNext == nullptr);
    }
}
}   // namespace f4m_141312bb0

// @f4 0x141312cb0
// GameScript::CustomEventHandler::SaveGame   bgsgamescriptcustomeventhandler.cpp:537
namespace f4m_141312cc0 {
// GameScript::CustomEventHandler::SaveGame: under CustomEventLock in the script memory context, saves the relay count
// (capacity - free), then walks the relay map with the out-of-line SaveGame lambda (0x141315ae0) until it stops.
// No exception frame in the game: builds without /EHsc. Same BSStorage::SaveData shape as LOSEventHandler::SaveGame.

enum MEM_CONTEXT { kScriptContext = 0x12 };
extern __declspec(thread) MEM_CONTEXT etMemContextS;
// src: PC_PDB_2019 (AutoMemContext)
class AutoMemContext {
    MEM_CONTEXT previous;
public:
    AutoMemContext(MEM_CONTEXT value) {
        previous = etMemContextS;
        etMemContextS = value;
    }
    ~AutoMemContext() { etMemContextS = previous; }
};

namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    T* pObject;
};

namespace BSStorageDefs {
enum ErrorCode { kSuccess = 0 };
struct StreamBuffer {
    char* pBuffer;
    unsigned __int64 uiSize;
    char* pCurrent;
};
}

// src: PC_PDB_2019 (class BSStorage, 0x20: BSIntrusiveRefCounted base at +8, upStreamBuffer +0x10, UseStreamBuffer +0x18)
class BSStorage {
public:
    virtual ~BSStorage();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual BSStorageDefs::ErrorCode Write(unsigned __int64 auiNumBytes, const char* apBytes) = 0;

    template <class T>
    BSStorageDefs::ErrorCode SaveData(const T& aData) {
        BSStorageDefs::ErrorCode eResult;
        if (UseStreamBuffer && pStreamBuffer) {
            eResult = PrepareStreamBuffer(sizeof(T));
            if (eResult == BSStorageDefs::kSuccess) {
                BSStorageDefs::StreamBuffer* pBuffer = pStreamBuffer;
                *reinterpret_cast<T*>(pBuffer->pCurrent) = aData;
                pBuffer->pCurrent += sizeof(T);
            }
        } else {
            eResult = Write(sizeof(T), reinterpret_cast<const char*>(&aData));
        }
        return eResult;
    }

    volatile unsigned int uiRefCount;
    BSStorageDefs::StreamBuffer* pStreamBuffer;
    bool UseStreamBuffer;
protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 auiSize);
};

// BSTHashMap<K, V, BSTDefaultScatterTable>: 8-byte head, then the scatter table (capacity +0x0c, free +0x10,
// entries +0x28; entry = key, value, pNext)
template <class K, class V>
class BSTHashMap {
public:
    struct Entry {
        K key;
        V value;
        Entry* pNext;
    };
    static bool IsEndOrValid(const Entry* p, const Entry* e) { return p >= e || p->pNext != 0; }
    unsigned int size() const { return uiCapacity - uiFree; }

    template <class Functor>
    BSContainer::ForEachResult ForEach(Functor& arFunctor) const {
        const Entry* pCurrent = 0;
        const Entry* pEnd = 0;
        if (pEntries) {
            pCurrent = pEntries;
            pEnd = pEntries + uiCapacity;
            while (!IsEndOrValid(pCurrent, pEnd))
                ++pCurrent;
        }
        const Entry* pStop = pEntries ? pEntries + uiCapacity : 0;
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        while (pCurrent != pStop && eResult == BSContainer::kContinue) {
            eResult = arFunctor(pCurrent->key, pCurrent->value);
            do {
                ++pCurrent;
            } while (pCurrent < pEnd && !pCurrent->pNext);
        }
        return eResult;
    }

    unsigned __int64 uiHead;
    unsigned int uiPad08;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    const Entry* pSentinel;
    unsigned __int64 uiAllocPad;
    Entry* pEntries;
};

namespace BSScript {
class IVMSaveLoadInterface;
class IVirtualMachine;
class Object;
}

namespace GameScript {
namespace Internal {
class CustomEventRelay;
}

class CustomEventHandler {
public:
    typedef BSTHashMap<BSTSmartPointer<BSScript::Object>, BSTSmartPointer<Internal::CustomEventRelay> > RelayMap;
    virtual ~CustomEventHandler();
    bool SaveGame(const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, BSStorage& arStorage) const;
private:
    uint64_t singleton;
    BSTSmartPointer<BSScript::IVirtualMachine> pVM;
    mutable BSSpinLock CustomEventLock;
    RelayMap CustomEventRelays;
};

// the SaveGame lambda's closure: [&bResult, &arStorage, &aSaveLoadInterface]; its operator() is out of line (0x141315ae0)
struct SaveGameClosure_141312cc0 {
    bool& rbResult;
    BSStorage& rStorage;
    const BSScript::IVMSaveLoadInterface& rSaveLoadInterface;
    BSContainer::ForEachResult lambda_a4d89a26_op_call(const BSTSmartPointer<BSScript::Object>& aspObject, const BSTSmartPointer<Internal::CustomEventRelay>& aspRelay) const;
    BSContainer::ForEachResult operator()(const BSTSmartPointer<BSScript::Object>& aspObject, const BSTSmartPointer<Internal::CustomEventRelay>& aspRelay) const {
        return lambda_a4d89a26_op_call(aspObject, aspRelay);
    }
};
}

// src: PC_PDB_2019 0x141312cc0
bool GameScript::CustomEventHandler::SaveGame(const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, BSStorage& arStorage) const {
    AutoMemContext kContext(kScriptContext);
    BSAutoLock<BSSpinLock> kLocker(CustomEventLock);
    bool bResult = arStorage.SaveData(CustomEventRelays.size()) == BSStorageDefs::kSuccess;
    if (bResult) {
        SaveGameClosure_141312cc0 kSaver = { bResult, arStorage, aSaveLoadInterface };
        CustomEventRelays.ForEach(kSaver);
    }
    return bResult;
}
}   // namespace f4m_141312cc0

// @f4 0x141313190
// GameScript::CustomEventHandler::CanReceiveCustomEvent   bgsgamescriptcustomeventhandler.cpp:634
namespace f4m_1413131a0 {
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const char* apString);
    const char* QString() const;

    void* pData;   // BSStringPool::Entry*
};

// Keeps the string in a buffer inside the object.
template <class T, int N>
class FixedLengthMemoryManagementPol
{
public:
    T cBuffer[N];   // name guessed
};

template <class T, int N, template <class, int> class MemoryPolicy>
class BSStringT : public MemoryPolicy<T, N>
{
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}

    int SPrintF(const char* apFormat, ...);

    operator const T*() const { return pString ? pString : ""; }

    T* pString;
    uint16_t sLen;      // name guessed
    uint16_t sMaxLen;   // name guessed
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* apPtr)
    {
        _InterlockedIncrement(&apPtr->iRefCount);
    }

    template <class T>
    static void Release(T* apPtr)
    {
        if (_InterlockedDecrement(&apPtr->iRefCount) == 0)
            delete apPtr;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arPointer) : pPtr(arPointer.pPtr)
    {
        if (pPtr)
            RefManager::Acquire(pPtr);
    }
    ~BSTSmartPointer()
    {
        T* pold = pPtr;
        if (pold)
            RefManager::Release(pold);
    }

    const BSTSmartPointer& operator=(const BSTSmartPointer& arPointer)
    {
        if (arPointer.pPtr != pPtr)
        {
            T* pold = pPtr;
            pPtr = arPointer.pPtr;
            if (pPtr)
                RefManager::Acquire(pPtr);
            if (pold)
                RefManager::Release(pold);
        }
        return *this;
    }

    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;
};

namespace BSScript {

class IFunction
{
public:
    virtual ~IFunction();

    volatile long iRefCount;
};

class ObjectTypeInfo
{
public:
    virtual ~ObjectTypeInfo();

    bool GetStateFunction(const BSFixedString& asStateName, const BSFixedString& asFunctionName,
                          BSTSmartPointer<IFunction>& arFunction, bool abVirtualOnly) const;

    volatile long iRefCount;
    BSFixedString sName;                                // name guessed
    BSTSmartPointer<ObjectTypeInfo> spParentTypeInfo;   // name guessed
};

class Object
{
public:
    uint64_t uiUnknown00;   // meaning unknown
    BSTSmartPointer<ObjectTypeInfo> spTypeInfo;   // name guessed
};

}

extern BSFixedString sEmptyStateNameC_f;   // sEmptyStateNameC

namespace GameScript {

class CustomEventHandler
{
public:
    bool CanReceiveCustomEvent(const BSTSmartPointer<BSScript::Object>& apObject,
                               const BSFixedString& asEventName) const;
};

// src: PC_PDB_2019 0x1413131a0
// An object can receive a custom event when its script, or a parent script, has a "::remote_<event>"
// function in the empty state.
bool CustomEventHandler::CanReceiveCustomEvent(const BSTSmartPointer<BSScript::Object>& apObject,
                                               const BSFixedString& asEventName) const
{
    BSFixedString sfunctionName;
    BSStringT<char, 1024, FixedLengthMemoryManagementPol> sbuffer;
    sbuffer.SPrintF("::remote_%s", asEventName.QString());
    sfunctionName = sbuffer;

    BSTSmartPointer<BSScript::ObjectTypeInfo> ptypeInfo;
    ptypeInfo = apObject->spTypeInfo;
    bool bfound = false;
    BSTSmartPointer<BSScript::IFunction> pfunction;
    while (ptypeInfo && !bfound)
    {
        bfound = ptypeInfo->GetStateFunction(sEmptyStateNameC_f, sfunctionName, pfunction, true) && pfunction;
        ptypeInfo = ptypeInfo->spParentTypeInfo;
    }
    return bfound;
}

}
}   // namespace f4m_1413131a0

// @f4 0x141313560
// GameScript::CustomEventHandler::UnregisterForCustomEvent   bgsgamescriptcustomeventhandler.cpp:677
namespace f4m_141313570 {
// GameScript::CustomEventHandler::UnregisterForCustomEvent. Builds on another contributor's best_2 (2026-11-30): same
// types, with the kit's MemoryManager.h, the combined `GetAt(..) && prelay` condition (puts the relay register's
// restore before the unlock) and a BSTSmartPointer::operator= that loads and increments the new pointer before it
// reads the old one (gives rbx to the lock and rdi to the relay). No exception frame in the game: builds without /EHsc.

namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

class BSFixedString
{
public:
    static const BSFixedString& QEmptyString();

    void* pData;   // BSStringPool::Entry*
};

struct BSIntrusiveRefCounted
{
    long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && _InterlockedDecrement(&pObject->uiRefCount) == 0)
            delete pObject;
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& arPointer)
    {
        if (arPointer.pPtr != pPtr)
        {
            T* pNew = arPointer.pPtr;
            if (pNew)
                _InterlockedIncrement(&pNew->uiRefCount);
            T* pOld = pPtr;
            pPtr = pNew;
            if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
                delete pOld;
        }
        return *this;
    }
    T* operator->() const { return pPtr; }
    T* pPtr;
};

// Entry field names are the real ones; table fields named uiUnknown are guesses. Offsets are the real ones.
template <class K, class V>
struct BSTScatterTableEntry
{
    K Key;
    V Value;
    BSTScatterTableEntry* pNext;
};

template <class K, class V>
class BSTScatterTableBase
{
public:
    typedef BSTScatterTableEntry<K, V> Entry;

    ~BSTScatterTableBase();

    bool GetAtImpl(const K& arKey, V& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)arKey.pPtr, 0);
        const Entry* pFound = 0;
        if (pTable)
        {
            const Entry* pEntry = &pTable[uiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->Key.pPtr == arKey.pPtr)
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

    unsigned int QSize() const { return uiSize - uiFree; }

    unsigned int uiUnknown00;   // meaning unknown
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pTerminator;
    uint64_t uiAllocator;       // meaning unknown (allocator state)
    Entry* pTable;
};

template <class K, class V>
struct BSTDefaultScatterTable;

template <class K, class V, class Table>
struct BSTHashMapTraits
{
    typedef K key_type;
    typedef V mapped_type;
};

template <class Traits>
class BSTHashMapBase
{
public:
    typedef typename Traits::key_type K;
    typedef typename Traits::mapped_type V;

    bool GetAt(const K& arKey, V& arValue) const { return kTable.GetAtImpl(arKey, arValue); }
    bool Remove(const K& arKey);
    unsigned int QSize() const { return kTable.QSize(); }

    uint64_t uiUnknown00;                // meaning unknown
    BSTScatterTableBase<K, V> kTable;    // name guessed
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<K, V, Table<K, V> > >
{
};

namespace BSScript
{
    class Object;
    class IVirtualMachine;
}

namespace
{
    class CustomEventTargets : public BSIntrusiveRefCounted
    {
    };
}

// The entry function the event map passes to KillTable (its real name is not in the symbol map).
void BSTScatterTableKernel_NoOpFunctor(const BSFixedString& asEventName, const BSTSmartPointer<CustomEventTargets>& apTargets);
void BSTScatterTableBase_KillTable(BSTScatterTableBase<BSFixedString, BSTSmartPointer<CustomEventTargets> >* apTable,
                   void (*apFunction)(const BSFixedString&, const BSTSmartPointer<CustomEventTargets>&), bool abFree);

template <>
inline BSTScatterTableBase<BSFixedString, BSTSmartPointer<CustomEventTargets> >::~BSTScatterTableBase()
{
    BSTScatterTableBase_KillTable(this, BSTScatterTableKernel_NoOpFunctor, true);
}

namespace GameScript
{
    namespace Internal
    {
        // src: PC_PDB_2019 (class GameScript::Internal::CustomEventRelay, 56 bytes)
        class CustomEventRelay : public BSIntrusiveRefCounted
        {
        public:
            static void operator delete(void* pMemory) { MemoryManager::Instance().Deallocate(pMemory, false); }

            void RemoveRelay(const BSFixedString& asEventName, const BSTSmartPointer<BSScript::Object>& apEventTarget);

            BSTHashMap<BSFixedString, BSTSmartPointer<CustomEventTargets>, BSTDefaultScatterTable> EventsMap;
        };
    }

    // src: PC_PDB_2019 (class GameScript::CustomEventHandler, 80 bytes)
    class CustomEventHandler
    {
    public:
        virtual ~CustomEventHandler();

        void UnregisterForCustomEvent(const BSTSmartPointer<BSScript::Object>& apEventSource,
                                      const BSFixedString& asEventName,
                                      const BSTSmartPointer<BSScript::Object>& apEventTarget);

        uint64_t uiUnknown08;   // meaning unknown (singleton base)
        BSTSmartPointer<BSScript::IVirtualMachine> pVM;
        BSSpinLock CustomEventLock;
        BSTHashMap<BSTSmartPointer<BSScript::Object>, BSTSmartPointer<Internal::CustomEventRelay>, BSTDefaultScatterTable>
            CustomEventRelays;
    };

    // src: PC_PDB_2019 0x141313570
    void CustomEventHandler::UnregisterForCustomEvent(const BSTSmartPointer<BSScript::Object>& apEventSource,
                                                      const BSFixedString& asEventName,
                                                      const BSTSmartPointer<BSScript::Object>& apEventTarget)
    {
        if (apEventSource.pPtr && apEventTarget.pPtr && asEventName.pData != BSFixedString::QEmptyString().pData)
        {
            BSAutoLock<BSSpinLock> kLock(CustomEventLock);
            BSTSmartPointer<Internal::CustomEventRelay> prelay;
            if (CustomEventRelays.GetAt(apEventSource, prelay) && prelay.pPtr)
            {
            prelay->RemoveRelay(asEventName, apEventTarget);
            if (prelay->EventsMap.QSize() == 0)
                CustomEventRelays.Remove(apEventSource);
            }
        }
    }
}
}   // namespace f4m_141313570

// @f4 0x141313bd0
// GameScript::Internal::CustomEventRelay::AddRelay   bgsgamescriptcustomeventhandler.cpp:103
namespace f4m_141313be0 {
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
		T* pOld = pPtr;
		if (pOld != apRHS)
		{
			if (apRHS)
				RefManager::Acquire(apRHS);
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

	// @f4-second-body 0x141317c50
	bool BSTScatterTableKernel_SetAt(Entry* apEntries, unsigned int auiHash, const Key& akKey, const Value& akValue, NoOpPreviousValueFunctor& arFunctor)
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
		while (!BSTScatterTableKernel<Traits>::BSTScatterTableKernel_SetAt(this->kAllocator.pEntries, uiHash, akKey, akValue, kFunctor))
			BSTScatterTableBase_Rehash();
		return true;
	}

private:
	void BSTScatterTableBase_Rehash();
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
void BSTScatterTableKernel_NoOpFunctor_2(const ObjectPtr& akKey, const ObjectPtr& akValue);
void BSTScatterTableBase_KillTable_2(ObjectSetTable* apTable, void (*apfnDestroy)(const ObjectPtr&, const ObjectPtr&), bool abFree);

namespace GameScript
{
	namespace Internal
	{
		// src: PC_PDB_2019 0x141313be0
		class CustomEventRelay : public BSIntrusiveRefCounted
		{
		public:
			class TargetList;

			void AddRelay(const BSFixedString& asEventName, const ObjectPtr& apDestObj);

			BSTHashMap<BSFixedString, BSTSmartPointer<TargetList>, BSTDefaultScatterTable> kEvents;   // 0x08
		};

		// The objects a relayed event is sent to.
		// src: PC_PDB_2019
		class CustomEventRelay::TargetList : public BSIntrusiveRefCounted
		{
		public:
			TargetList() {}
			~TargetList() { BSTScatterTableBase_KillTable_2(&kTargets.kTable, BSTScatterTableKernel_NoOpFunctor_2, true); }
			void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
			void operator delete(void* apPtr) { MemoryManager::Instance().Deallocate(apPtr, false); }

			void AddTarget(const ObjectPtr& apObject) { BSTScatterTableBase_SetAtImpl(&kTargets.kTable, apObject, apObject); }

			ObjectSetMap kTargets;   // 0x08
		};
	}
}

// src: PC_PDB_2019 0x141313be0
void GameScript::Internal::CustomEventRelay::AddRelay(const BSFixedString& asEventName, const ObjectPtr& apDestObj)
{
	BSTSmartPointer<TargetList> plist;
	if (!kEvents.kTable.GetAt(asEventName, plist) || !plist)
	{
		plist = new TargetList;
		kEvents.kTable.Insert(asEventName, plist);
	}
	plist->AddTarget(apDestObj);
}
}   // namespace f4m_141313be0

// @f4 0x141313dc0
// GameScript::Internal::CustomEventRelay::RemoveRelay   bgsgamescriptcustomeventhandler.cpp:118
namespace f4m_141313dd0 {
// GameScript::Internal::CustomEventRelay::RemoveRelay: looks up the target set for an event name,
// removes the destination object from it, and removes the event entry when the set becomes empty.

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

void BSTScatterTableKernel_NoOpFunctor_2(const ObjectPtr& arKey, const ObjectPtr& arValue);                                    // set entry killer
void BSTScatterTableBase_KillTable_2(ObjectSetTable* apTable, void (*apFunction)(const ObjectPtr&, const ObjectPtr&), bool abFree);  // KillTable
bool BSTScatterTableKernel_ConditionalRemoveAt(ObjectSetTable* apThis, ObjectSetEntry* apTable, unsigned int auiHash, const ObjectPtr& arKey,
                   ObjectSetTable::AlwaysMatchFunctor& arFunctor);                                         // kernel ConditionalRemoveAt

inline ObjectSetTable::~ObjectSetTable() { BSTScatterTableBase_KillTable_2(this, BSTScatterTableKernel_NoOpFunctor_2, true); }
inline bool ObjectSetTable::ConditionalRemoveAt(ObjectSetEntry* apTable, unsigned int auiHash, const ObjectPtr& arKey,
                                                AlwaysMatchFunctor& arFunctor)
{
    return BSTScatterTableKernel_ConditionalRemoveAt(this, apTable, auiHash, arKey, arFunctor);
}

namespace
{
    class CustomEventTargets : public BSIntrusiveRefCounted
    {
    public:
        static void operator delete(void* pMemory) { MemoryManager::Instance().Deallocate(pMemory, false); }

        ObjectSet Targets;   // 0x8
    };
}

typedef BSTHashMapBase<BSFixedString, BSTSmartPointer<CustomEventTargets> > EventMap;
bool BSTHashMapBase_Remove(EventMap* apThis, const BSFixedString& arKey);   // BSTHashMapBase::Remove

template <>
inline bool EventMap::Remove(const BSFixedString& arKey) { return BSTHashMapBase_Remove(this, arKey); }

namespace GameScript
{
    namespace Internal
    {
        // src: PC_PDB_2019 (class GameScript::Internal::CustomEventRelay, 56 bytes)
        class CustomEventRelay : public BSIntrusiveRefCounted
        {
        public:
            void RemoveRelay(const BSFixedString& asEventName, const BSTSmartPointer<BSScript::Object>& apDestObj);

            EventMap EventsMap;
        };

        // src: PC_PDB_2019 0x141313dd0
        void CustomEventRelay::RemoveRelay(const BSFixedString& asEventName, const BSTSmartPointer<BSScript::Object>& apDestObj)
        {
            BSTSmartPointer<CustomEventTargets> pTargets;
            if (EventsMap.GetAt(asEventName, pTargets) && pTargets)
            {
                pTargets->Targets.Remove(apDestObj);

                if (pTargets->Targets.QSize() == 0)
                    EventsMap.Remove(asEventName);
            }
        }
    }
}
}   // namespace f4m_141313dd0

// @f4 0x141313f30
// GameScript::Internal::CustomEventRelay::RelayEvent   bgsgamescriptcustomeventhandler.cpp:151
namespace f4m_141313f40 {
// src: PC_PDB_2019 0x141313f40 (GameScript::Internal::CustomEventRelay::RelayEvent; the name, the parameters and the
// locals)
// src: PDB 1.10.155 (class, struct, member and layout of the stand-in types; untouched ranges are gaps named by their offset)

namespace BSStringPool
{
    class Entry;
}

// BSFixedString stands in as a private copy of the shared header's class: this row needs its constructor and
// destructor, which the shared header does not declare yet (Q5 debt).
// src: PDB 1.10.155 (class BSFixedString: the member, the constructor and the destructor)
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    BSStringPool::Entry* pData;
};

// src: PDB 1.10.155 (operator== over two BSFixedString, the free function), with the body of the game's own copy
inline bool operator==(const BSFixedString& aLhs, const BSFixedString& aRhs)
{
    return aLhs.pData == aRhs.pData;
}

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

// src: PDB 1.10.155 (struct BSIntrusiveRefCounted: the member, the constructor, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (struct BSTSmartPointerIntrusiveRefCount: Acquire and Release)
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

// src: PDB 1.10.155 (class template BSTSmartPointer: the constructors, the destructor, the assignments and the
// dereference; the count is the pointed-to object's own reference count)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& aRhs)
    {
        pPtr = aRhs.pPtr;
        if (aRhs.pPtr)
            aRhs.pPtr->IncRef();
    }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(T* apRhs)
    {
        T* pOldPtr = pPtr;
        if (apRhs != pOldPtr)
        {
            pPtr = RefCountPolicy<T>::Acquire(apRhs);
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

    T* pPtr;
};

namespace BSScript
{
    class ObjectTypeInfo;

    // src: PDB 1.10.155 (class Object: the members and operator delete, with the body of the game's own copy; IncRef, DecRef and
    // the destructor are declared only, where the game's copies are)
    class Object
    {
    public:
        static void operator delete(void* apMem)
        {
            if (apMem)
                MemoryManager::Instance().Deallocate(apMem, false);
        }

        ~Object();
        void IncRef();
        unsigned int DecRef();

        unsigned int bConstructed : 1;   // bit 0
        unsigned int bInitialized : 1;   // bit 1
        unsigned int bValid : 1;   // bit 2
        unsigned int uiRemainingPropsToInit : 29;   // bit 3
        BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pType;   // 8
        BSFixedString sCurrentState;   // 10
        void* pLockStructure;   // 18
        unsigned __int64 hHandle;   // 20
        unsigned int uiRefCountAndHandleLock;   // 28
    };

    // src: PDB 1.10.155 (class IComplexType: the base, the virtual destructor and the reference count; the other
    // virtuals are declared only, where the game's copies are)
    class IComplexType : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IComplexType();
        virtual unsigned int GetRawType() const = 0;
    };

    // src: PDB 1.10.155 (class ObjectTypeInfo: the base; its members are untouched by this function)
    class ObjectTypeInfo : public IComplexType
    {
    };
}

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& aKey) const { return BSCRC32::CRC(aKey, 0); }
};

// src: PDB 1.10.155 (struct template BSTSetKeyValuePolicy: the item, QKey and QValue)
template <class TLookup, class TStored>
struct BSTSetKeyValuePolicy
{
    ~BSTSetKeyValuePolicy() {}

    const TLookup& QKey() const { return Item; }
    const TStored& QValue() const { return Item; }

    TLookup Item;
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: the key, the value, QKey and QValue)
template <class TLookupKey, class TMappedValue>
struct BSTScatterTableDefaultKVStorage
{
    const TLookupKey& QKey() const { return Key; }
    const TMappedValue& QValue() const { return Value; }

private:
    TLookupKey Key;
    TMappedValue Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: the protected key-value storage base and pNext)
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

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; the typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator,
    unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

namespace
{
    class CustomEventTargets;
}

// The traits of the set of registered event targets (CustomEventTargets::TargetsSet).
typedef BSTScatterTableTraits<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>,
    BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTSetKeyValuePolicy,
    BSTScatterTableDefaultHashPolicy<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> >,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSTSmartPointer<BSScript::Object,
        BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>,
        BSTSetKeyValuePolicy> >, 8> TargetSetTraits;

// The traits of the event name map (CustomEventRelay::EventsMap).
typedef BSTScatterTableTraits<BSFixedString, BSTSmartPointer<CustomEventTargets, BSTSmartPointerIntrusiveRefCount>,
    BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<CustomEventTargets,
    BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultKVStorage> >, 8> EventMapTraits;

namespace BSScript
{
    class IVirtualMachine;
    struct Variable;
}

template <class T>
class BSScrapArray;

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// The lambda of GameScript::Internal::CustomEventRelay::RelayEvent, written out as the closure the compiler generates
// (its captures and its call operator), because the checker binds only placeholders. Its call operator is declared
// only: it runs inside the ForEach instance the set walk calls.
// src: PDB 1.10.155 (the captures of RelayEvent::__l24::<lambda_b16fa4520795ed57f0ded420c2daaa9d>)
struct RelayEventVisit
{
    BSContainer::ForEachResult operator()(
        const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apEventTarget) const;

    BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& prootType;
    const BSFixedString& asEventName;
    BSFixedString& sfullEventName;
    BSScript::IVirtualMachine& arVM;
    const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apEventSource;
    BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& pcastedEventSource;
    const BSScrapArray<BSScript::Variable>& aArgsA;
};

// The scatter tables' shared empty terminator entry, kept at this address (no map name; the PDB's QTerminatorAddr returns it).
extern unsigned int DAT_14380b50c;

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases, the nested functors, the constructor, HashToIndex,
// HashToEntry and GetAt; SetAt and ConditionalRemoveAt are declared only, where the game's copies are)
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

    struct NoOpPreviousValueFunctor
    {
    };

    // src: PDB 1.10.155 (BSTScatterTableKernel<...>::NoOpFunctor for the registered-targets set; no map name)
    static void BSTScatterTableKernel_NoOpFunctor_2(const KeyType&, const ValueType&);
    static void NoOpFunctor(const KeyType&, const ValueType&);

    BSTScatterTableKernel()
        : uiSize(0), uiFree(0), uiLastFree(0), pTerminator(reinterpret_cast<EntryType*>(&DAT_14380b50c))
    {
    }

    unsigned int HashToIndex(unsigned int auiHashValue) const { return auiHashValue & (uiSize - 1); }
    const EntryType* HashToEntry(const EntryType* apTable, unsigned int auiHashValue) const
    {
        return &apTable[HashToIndex(auiHashValue)];
    }

    const EntryType* GetAt(const EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey) const
    {
        const EntryType* pFound = 0;
        if (apTable)
        {
            const EntryType* pEntry = HashToEntry(apTable, auiHashValue);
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

    template <class TPrevFunc>
    bool SetAt(EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey, const ValueType& aValue,
        TPrevFunc& arPreviousValueHandler);

    template <class TMatchFunctor>
    bool ConditionalRemoveAt(EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey,
        TMatchFunctor& aMatchFunctor);

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases, GetAtImpl, ClearImpl and the table; Rehash,
// SetAtImpl and KillTable are declared only, where the game's copies are)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    ~BSTScatterTableBase() { ClearImpl(true); }

    void Rehash();

protected:
    bool GetAtImpl(const KeyType& aKey, ValueType& aValue) const
    {
        const EntryType* pEntry = this->GetAt(pTable, this->Hash(aKey), aKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            aValue = pEntry->QValue();
        return bFound;
    }

    void ClearImpl(bool abFreeMemory) { KillTable(NoOpFunctor, abFreeMemory); }

    bool SetAtImpl(const KeyType& aKey, const ValueType& aValue);

private:
    template <class TFunctor>
    void KillTable(TFunctor& aKillFunctor, bool abFree);

protected:
    EntryType* pTable;
};

// The registered-targets set's NoOpFunctor has no shared-map name, so this instance's ClearImpl names its placeholder
// BSTScatterTableKernel_NoOpFunctor_2 (src: PDB 1.10.155).
template <>
inline void BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,
    BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>,
    BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSTSmartPointer<BSScript::Object,
    BSTSmartPointerIntrusiveRefCount> >, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSTSmartPointer<BSScript::Object,
    BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>,
    BSTSetKeyValuePolicy> >, 8> >::ClearImpl(bool abFreeMemory)
{
    KillTable(BSTScatterTableKernel_NoOpFunctor_2, abFreeMemory);
}

// src: PDB 1.10.155 (class template BSTScatterTable: base)
template <class TLookup, class TStored, template <class, class> class TStorage, template <class> class THashPolicy,
    template <class> class TAllocator, unsigned int CHUNK>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TStorage,
    THashPolicy<TLookup>, TAllocator<BSTScatterTableEntry<TLookup, TStored, TStorage> >, CHUNK> >
{
};

// src: PDB 1.10.155 (struct template BSTDefaultScatterTable: base)
template <class TLookup, class TStored>
struct BSTDefaultScatterTable : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>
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

// src: PDB 1.10.155 (class template BSTHashMapBase: the bases, GetAt and SetAt; Remove is declared only, where the
// game's copy is)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    bool GetAt(const typename TTraits::KeyType& aKey, typename TTraits::ValueType& aValue) const
    {
        return this->GetAtImpl(aKey, aValue);
    }

    bool SetAt(const typename TTraits::KeyType& aKey, const typename TTraits::ValueType& aValue)
    {
        unsigned int auiHashValue = this->Hash(aKey);
        typename TTraits::TableType::NoOpPreviousValueFunctor aPreviousValueHandler;
        while (!this->SetAt(this->pTable, auiHashValue, aKey, aValue, aPreviousValueHandler))
        {
            this->Rehash();
        }
        return true;
    }

    bool Remove(const typename TTraits::KeyType& aKey);

    unsigned int QSize() const { return this->QSizeImpl(); }
};

// src: PDB 1.10.155 (class template BSTHashMap: base)
template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

// src: PDB 1.10.155 (struct template BSTSetTraits; the typedef names are ours)
template <class T, template <class> class THashPolicy, template <class> class TAllocator>
struct BSTSetTraits
{
    typedef T ValueType;
    typedef THashPolicy<T> HashPolicyType;
    typedef BSTScatterTable<T, T, BSTSetKeyValuePolicy, THashPolicy, TAllocator, 8> TableType;
};

// src: PDB 1.10.155 (class template BSTSetBase: the bases and QSize; ForEach is a member template whose instance over
// the relay event lambda has no map name, so it is reached through the non-template overload FUN_141316a40, the PDB
// name in the tagged comment)
template <class TTraits>
class BSTSetBase : public TTraits, protected TTraits::TableType
{
public:
    // src: PDB 1.10.155 0x141316a40 (BSTSetBase<...>::ForEach<<lambda_b16fa4520795ed57f0ded420c2daaa9d>>; the instance
    // has no shared-map name, so it is reached through the non-template overload FUN_141316a40)
    void FUN_141316a40(const RelayEventVisit& aFunctor);

    unsigned int QSize() const { return this->QSizeImpl(); }
};

// src: PDB 1.10.155 (class template BSTSet: base)
template <class T, template <class> class THashPolicy = BSTScatterTableDefaultHashPolicy>
class BSTSet : public BSTSetBase<BSTSetTraits<T, THashPolicy, BSTScatterTableHeapAllocator> >
{
};

namespace
{
    // src: PDB 1.10.155 (class CustomEventTargets: the base and the member set; the constructors are compiler-generated)
    class CustomEventTargets : public BSIntrusiveRefCounted
    {
    public:
        // 8
        BSTSet<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultHashPolicy>
            TargetsSet;
    };
}

namespace GameScript
{
    namespace Internal
    {
        // src: PC_PDB_2019 0x141313f40 (the class of the target); src: PDB 1.10.155 (the base and the member; size 0x38)
        class CustomEventRelay : public BSIntrusiveRefCounted
        {
        public:
            void RemoveRelay(const BSFixedString& asEventName,
                const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apDestObj);
            void AddRelay(const BSFixedString& asEventName,
                const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apDestObj);
            void RelayEvent(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apEventSource,
                const BSFixedString& asEventName, const BSScrapArray<BSScript::Variable>& aArgsA,
                BSScript::IVirtualMachine& arVM) const;

            // 8
            BSTHashMap<BSFixedString, BSTSmartPointer<CustomEventTargets, BSTSmartPointerIntrusiveRefCount>,
                BSTDefaultScatterTable> EventsMap;
        };
    }
}

// src: PC_PDB_2019 0x141313f40 (GameScript::Internal::CustomEventRelay::RelayEvent)
void GameScript::Internal::CustomEventRelay::RelayEvent(
    const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apEventSource,
    const BSFixedString& asEventName, const BSScrapArray<BSScript::Variable>& aArgsA,
    BSScript::IVirtualMachine& arVM) const
{
    BSTSmartPointer<CustomEventTargets, BSTSmartPointerIntrusiveRefCount> spTargets;
    if (EventsMap.GetAt(asEventName, spTargets) && spTargets.pPtr)
    {
        BSFixedString sfullEventName;
        BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> prootType;
        BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> pcastedEventSource(apEventSource);
        const RelayEventVisit visit = { prootType, asEventName, sfullEventName, arVM, apEventSource,
            pcastedEventSource, aArgsA };
        spTargets->TargetsSet.FUN_141316a40(visit);
    }
}
}   // namespace f4m_141313f40

// @f4 0x141314380
// GameScript::Internal::CustomEventRelay::Load   bgsgamescriptcustomeventhandler.cpp:333
namespace f4m_141314390 {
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

extern "C" const char DAT_142d8f538[];
extern const void* const DAT_142d8f6b0[];

void BSScript_ICachedErrorMessage_ctor(void* self);
void BSScript_ICachedErrorMessage_dtor(void* self);

struct LambdaCapture {
    const uint64_t& objHandle;
    LambdaCapture(const uint64_t& h) : objHandle(h) {}
};

struct LambdaErrorBase {
    void* vtable;
    __forceinline LambdaErrorBase() { BSScript_ICachedErrorMessage_ctor(this); }
    __forceinline ~LambdaErrorBase() { BSScript_ICachedErrorMessage_dtor(this); }
};

struct LambdaErrorHead : public LambdaErrorBase {
    const LambdaCapture* lambda;
    __forceinline LambdaErrorHead(const LambdaCapture& l)
    {
        vtable = (void*)DAT_142d8f6b0;
        lambda = &l;
    }
};

struct LambdaErrorMessage : public LambdaErrorHead {
    CachedString_FUN_141b41ca0 cached;
    __forceinline LambdaErrorMessage(const LambdaCapture& l)
        : LambdaErrorHead(l)
    {}
};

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
void BSTScatterTableKernel_NoOpFunctor_2(void* entry);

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

__declspec(noalias) void BSTScatterTableBase_KillTable_2(TypeSet_FUN_141318270* set, void (*release)(void*), bool freeMemory);
void BSTScatterTableBase_Rehash_2(TypeSet_FUN_141318270* set)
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
    BSTScatterTableBase_KillTable_2(this, BSTScatterTableKernel_NoOpFunctor_2, true);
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
extern char DAT_14380db24[];
void BSTScatterTableKernel_NoOpFunctor(void* entry);

struct TypeMap_FUN_141318370 {
    __declspec(noalias) TypeMap_FUN_141318370(uint32_t count);
    TypeMap_FUN_141318370() : capacity(0), free(0), good(0), sentinel((MapEntry*)DAT_14380db24), entries(0) {}
    ~TypeMap_FUN_141318370();
    void Swap(TypeMap_FUN_141318370& other)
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

__declspec(noalias) void BSTScatterTableBase_KillTable(TypeMap_FUN_141318370* map, void (*release)(void*), bool freeMemory);
struct MapEntry {
    BSFixedString key;
    TypeSetPtr value;
    MapEntry* next;
};
bool BSTScatterTableKernel_SetAt(TypeMap_FUN_141318370* map, MapEntry* entries, uint32_t hash, const CachedString_FUN_141b41ca0* key, const TypeSetPtr* value, bool* inserted)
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
__declspec(noalias) void BSTScatterTableBase_Rehash(TypeMap_FUN_141318370* map);

inline TypeMap_FUN_141318370::~TypeMap_FUN_141318370()
{
    BSTScatterTableBase_KillTable(this, BSTScatterTableKernel_NoOpFunctor, true);
}

struct TypeMap {
    TypeMap(uint32_t count) : base(count) {}
    TypeMap() {}
    uint64_t header;
    TypeMap_FUN_141318370 base;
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
            p->map.base.~TypeMap_FUN_141318370();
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

bool Internal_CustomEventRelay_Load(SaveStream* stream, LoadContext* context, ErrorLog* log, bool* outOk, TypeMapPtr* outMap)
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
        for (uint32_t j = 0; j < typeCount; ++j) {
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
                        BSTScatterTableBase_Rehash_2(&set.base);
                    }
                found:;
                } else {
                    LambdaCapture cap(typeID);
                    { LambdaErrorMessage msg(cap); log->PostError(*reinterpret_cast<const ErrorMessage_FUN_14270a140*>(&msg), 2); }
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
                    BSTScatterTableBase_Rehash(&map.base);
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
}   // namespace f4m_141314390

// @f4 0x141316630
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<`anonymous namespace'::CustomEventTargets,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefau   bstscattertable.h:1181
namespace f4m_141316640 {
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
    void ConditionalRemoveImpl(const Functor& aFunctor)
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

namespace
{
// src: PC_PDB_2019 (`anonymous namespace'::CustomEventTargets: a reference count, then the set of target objects at +0x10)
class CustomEventTargets
{
public:
    bool IsEmpty() const { return kObjects.QSize() == 0; }

    long uiRefCount;        // 0x00
    unsigned int uiPad04;   // 0x04
    void* pPad08;           // 0x08
    ObjectSet kObjects;     // 0x10
};
}

typedef BSTSmartPointer<CustomEventTargets, BSTSmartPointerIntrusiveRefCount> CustomEventTargetsPtr;

// The closure of the lambda that drops one object from every custom event's targets (captures the object by reference).
class lambda_285bdf1b3f721fb729a71508c0eda8dd
{
public:
    BSContainer::ForEachResult operator()(const BSFixedString&, CustomEventTargetsPtr& aspTargets, bool& abshouldDelete) const
    {
        abshouldDelete = !aspTargets;
        if (!abshouldDelete)
        {
            aspTargets->kObjects.RemoveImpl(spObject);
            abshouldDelete = aspTargets->IsEmpty();
        }
        return BSContainer::kContinue;
    }

    const ObjectPtr& spObject;
};

typedef BSTScatterTableTraits<BSFixedString, CustomEventTargetsPtr, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CustomEventTargetsPtr, BSTScatterTableDefaultKVStorage> >, 8>
    CustomEventTableTraits;

// src: PC_PDB_2019 0x141316640
template void BSTScatterTableBase<CustomEventTableTraits>::ConditionalRemoveImpl<lambda_285bdf1b3f721fb729a71508c0eda8dd>(
    const lambda_285bdf1b3f721fb729a71508c0eda8dd& aFunctor);
}   // namespace f4m_141316640

// @f4 0x141317910
// BSScript::ArrayWrapper<BSScript::Variable>::ReplaceArray<BSScrapArrayAllocator>   bsscriptarraywrapper.h:94
namespace f4m_141317920 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

template <class T0, template <class> class T1> class BSTSmartPointer;
template <class T0> struct BSTSmartPointerIntrusiveRefCount;

namespace BSScript {

// src: reasoned (Papyrus raw types: 6 = var, array types are 10 above their element type)
class TypeInfo {
public:
    enum RawType { kNone = 0, kVar = 6, kArrayStart = 10, kObjectArray = 11, kVarArray = 16, kArrayEnd = 18 };   // src: reasoned
    TypeInfo(RawType aType) { data = 0; rawType = aType; }   // src: reasoned (the game zeroes the whole word, then stores the raw type)
    bool IsPrimitiveArray() const { return uint32_t(rawType - kObjectArray) <= uint32_t(kVarArray - kObjectArray); }   // src: reasoned
    void SetArray(bool abArray)   // src: reasoned
    {
        if (abArray && !IsPrimitiveArray()) {
            if (rawType < kArrayEnd) {
                if (!IsPrimitiveArray())
                    rawType = RawType(rawType + kArrayStart);
            } else if (!(data & 1)) {
                data |= 1;
            }
        }
    }
    union {
        uint64_t data;    // src: reasoned
        RawType rawType;  // src: reasoned
    };
};

class Array;

class Variable {
public:
    Variable(const TypeInfo& aType) : varType(aType) { value = 0; }   // src: reasoned
    Variable(const Variable& aRhs) : varType(TypeInfo::kNone) { value = 0; Assign(aRhs); }   // src: reasoned (empty, then Assign)
    ~Variable() { Cleanup(); }
    Variable& operator=(Variable&& aRhs)   // src: reasoned (move by swap; the old value dies with the temporary)
    {
        TypeInfo t = aRhs.varType; aRhs.varType = varType; varType = t;   // Q14: the source's fields are written first, as in the game's store order
        uint64_t v = aRhs.value; aRhs.value = value; value = v;   // Q14: as above
        return *this;
    }
    void FromArray(const BSTSmartPointer<Array, BSTSmartPointerIntrusiveRefCount>& arArray);   // shared symbol map

private:
    void Cleanup();                      // shared symbol map
    void Assign(const Variable& aRhs);   // shared symbol map

    TypeInfo varType;   // src: reasoned (raw type at +0)
    uint64_t value;     // src: reasoned (value at +8)
};

// src: reasoned (Papyrus array object: reference count, element type, lock, elements at +0x18)
class Array {
public:
    ~Array();   // shared symbol map
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }   // src: reasoned (the game frees through the memory manager)
    Variable& operator[](uint32_t auiIndex) { return static_cast<Variable*>(elements.QBuffer())[auiIndex]; }   // src: reasoned

    uint32_t refCount;                                   // src: reasoned
    TypeInfo elementType;                                // src: reasoned
    BSSpinLock elementsLock;                             // src: reasoned
    BSTArray<Variable, BSTArrayHeapAllocator> elements;  // src: reasoned
};

}  // namespace BSScript

// src: PC_PDB_2019 class layout BSTSmartPointer (one pointer)
template <>
class BSTSmartPointer<BSScript::Array, BSTSmartPointerIntrusiveRefCount> {
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        BSScript::Array* p = pPtr;   // Q14: a local copy lets the delete skip its second null test, as the game does
        if (p && _InterlockedDecrement(reinterpret_cast<long*>(&p->refCount)) == 0)
            delete p;
    }
    BSScript::Array& operator*() const { return *pPtr; }   // src: reasoned

    BSScript::Array* pPtr;
};

namespace BSScript {

// src: exe vtable of VirtualMachine (slot 26 is CreateArray by raw type; slot 25 is its overload by type info, name reasoned)
class IVirtualMachine {
public:
    typedef bool (*CreateArrayFn)(IVirtualMachine*, const TypeInfo&, uint32_t, BSTSmartPointer<Array, BSTSmartPointerIntrusiveRefCount>&);   // src: reasoned
    void** vtable;   // src: reasoned (vtable pointer)
};

template <class T>
struct TypeTraits {
    static Variable CreateVarFromValue(T aValue, IVirtualMachine& aVM);   // shared symbol map
    static TypeInfo QTypeInfo(IVirtualMachine& aVM);   // src: reasoned (the element's script type)
};

template <class T>
class ArrayWrapper {
public:
    static TypeInfo QTypeInfo(IVirtualMachine& aVM);   // shared symbol map (other instances)
    template <class Allocator>
    void ReplaceArray(const BSTArray<T, Allocator>& arArray, IVirtualMachine& aVM);

    Variable wrappedVar;   // src: reasoned (the wrapped variable at +0)
};

template <>
inline TypeInfo TypeTraits<Variable>::QTypeInfo(IVirtualMachine&)
{
    return TypeInfo(TypeInfo::kVar);
}

template <>
inline TypeInfo ArrayWrapper<Variable>::QTypeInfo(IVirtualMachine& aVM)
{
    const TypeInfo& elementType = TypeTraits<Variable>::QTypeInfo(aVM);   // Q14: bound by reference, the element type keeps its own stack slot as in the game
    TypeInfo arrayType(elementType);
    arrayType.SetArray(true);
    return arrayType;
}

template <class T>
template <class Allocator>
void ArrayWrapper<T>::ReplaceArray(const BSTArray<T, Allocator>& arArray, IVirtualMachine& aVM)
{
    const TypeInfo& arrayType = QTypeInfo(aVM);   // Q14: bound by reference, as above (src: reasoned name)
    wrappedVar = Variable(arrayType);
    if (arArray.size) {
        BSTSmartPointer<Array, BSTSmartPointerIntrusiveRefCount> spArray;
        // Q14: virtual slot 25 called through the vtable (the interface's earlier slots are not modelled)
        if (reinterpret_cast<IVirtualMachine::CreateArrayFn>(aVM.vtable[25])(&aVM, QTypeInfo(aVM), arArray.size, spArray) && spArray.pPtr) {
            for (uint32_t i = 0; i < arArray.size; ++i)
                (*spArray)[i] = TypeTraits<T>::CreateVarFromValue(static_cast<const T*>(arArray.data)[i], aVM);
            wrappedVar.FromArray(spArray);
        }
    }
}

// src: PC_PDB_2019 0x141317920
template void ArrayWrapper<Variable>::ReplaceArray<BSScrapArrayAllocator>(const BSTArray<Variable, BSScrapArrayAllocator>&, IVirtualMachine&);

}  // namespace BSScript
}   // namespace f4m_141317920

// @f4 0x141319d60
// BSScript::TypeTraits<BSScript::Variable>::CreateVarFromValue   bsscripttypetraits.h:182
namespace f4m_141319d70 {
template <class T> inline void Swap_(T& a, T& b) { T t = a; a = b; b = t; }

namespace BSScript
{
    class IVirtualMachine;

    class TypeInfo
    {
    public:
        enum RawType { kNone = 0, kVar = 6 };
        TypeInfo() { qwValue = 0; eRawType = kNone; }
        TypeInfo(RawType t) { qwValue = 0; eRawType = t; }
        RawType GetRawType() const;
        union {
            RawType eRawType;
            unsigned __int64 qwValue;
        };
    };

    class Variable
    {
    public:
        Variable() : VarType(), uiValue(0) {}
        Variable(const TypeInfo& t) : VarType(t), uiValue(0) {}
        Variable(Variable&& r) : VarType(), uiValue(0) { Swap_(r.VarType, VarType); Swap_(r.uiValue, uiValue); }
        ~Variable() { Cleanup(); }
        void FromVar(const Variable& r);
        const TypeInfo& GetType() const { return VarType; }
    private:
        void Cleanup();
    public:
        TypeInfo VarType;
        unsigned __int64 uiValue;
    };

    template <class T> struct TypeTraits
    {
        static Variable CreateVarFromValue(Variable aValue, IVirtualMachine& arVM);
    };
}


// src: PC_PDB_2019 0x141319d70
BSScript::Variable BSScript::TypeTraits<BSScript::Variable>::CreateVarFromValue(BSScript::Variable aValue, BSScript::IVirtualMachine& arVM)
{
    if (aValue.GetType().GetRawType() == TypeInfo::kVar)
        return static_cast<Variable&&>(aValue);
    Variable kretVal((TypeInfo(TypeInfo::kVar)));
    kretVal.FromVar(aValue);
    return kretVal;
}
}   // namespace f4m_141319d70
