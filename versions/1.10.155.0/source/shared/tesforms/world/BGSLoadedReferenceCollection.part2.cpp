#include "f4_common.h"
#include "NiRefObject.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <string.h>

// @f4 0x140379a60
// LoadedReferenceMap::AddReference   bgsloadedreferencecollection.cpp:46
namespace f4m_140379a70 {
// LoadedReferenceMap::AddReference
// src: PC_PDB_2019 0x140379a70
// src: New Vegas twin LoadedReferenceMap::AddReference (fnv_decomp fallout_shared/bgsloadedreferencecollection.cpp), CC0

class HandleManager;

class BSHandleRefObject : public NiRefObject
{
public:
	uint32_t QRefCount() const { return m_uiRefCount & 0x3FF; }
};

class TESForm
{
public:
	virtual ~TESForm();
	uint32_t GetFormID() const { return formID; }

	uint8_t pad08[0xc];
	uint32_t formID;   // 14
	uint8_t pad18[0x8];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
	uint32_t iBits;
};

extern const BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_hNull;   // the invalid handle

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
	BSPointerHandle() {}
	BSPointerHandle(const Handle& a) : hUntyped(a) {}

	Handle hUntyped;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
	static BSPointerHandle<T> CreateHandle(T* apPtr);
};

template <class T>
inline BSPointerHandle<T> GetHandle(T* apPtr)
{
	if (apPtr && !apPtr->QRefCount())
		return BSPointerHandle<T>(BSUntypedPointerHandle_hNull);
	return BSPointerHandleManagerInterface<T, HandleManager>::CreateHandle(apPtr);
}

namespace BSCRC32
{
	void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (class BSReadWriteLock, 8 bytes: the writing thread's id, then the lock count).
class BSReadWriteLock
{
public:
	void LockForWrite();
	void UnlockWrite();

	uint32_t uiWriterThread;
	volatile uint32_t uiLockCount;
};

template <class T>
struct BSAutoLockWriteLockPolicy
{
	static void Lock(T& arLock) { arLock.LockForWrite(); }
	static void Unlock(T& arLock) { arLock.UnlockWrite(); }
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry
{
	Key key;
	Value value;
	BSTScatterTableEntry* pNext;
};

template <class Key, class Value>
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

template <class Entry>
struct BSTScatterTableHeapAllocator
{
	unsigned __int64 uiPad;
	Entry* pEntries;
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
	typedef Key KeyType;
	typedef Value ValueType;
	typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
	typedef HashPolicy HashPolicyType;
	typedef Allocator AllocatorType;
};

template <class Traits>
class BSTScatterTableBase : public Traits::HashPolicyType
{
	template <class, class> friend class BSTHashMap;

private:
	void Rehash();

public:
	unsigned int uiPad08;
	unsigned int uiCapacity;
	unsigned int uiFree;
	unsigned int uiGood;
	const typename Traits::EntryType* pSentinel;
	typename Traits::AllocatorType kAllocator;
};

template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
	typedef typename Traits::KeyType Key;
	typedef typename Traits::ValueType Value;
	typedef typename Traits::EntryType Entry;

	struct NoOpPreviousValueFunctor
	{
	};

	template <class Functor>
	bool SetAt(Entry* apEntries, unsigned int auiHash, const Key& akKey, const Value& arValue, Functor& arFunctor);
};

template <class Key, class Value>
class BSTHashMap : public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
	BSTScatterTableDefaultHashPolicy<Key>,
	BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{
public:
	typedef typename BSTHashMap::NoOpPreviousValueFunctor NoOpPreviousValueFunctor;

	void SetAt(Key akKey, const Value& arValue)
	{
		unsigned int uiHash = this->GetHash(akKey);
		NoOpPreviousValueFunctor kFunctor;
		while (!BSTHashMap::BSTScatterTableKernel::SetAt(this->kAllocator.pEntries, uiHash, akKey, arValue, kFunctor))
			this->Rehash();
	}
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

class LoadedReferenceMap
{
public:
	void AddReference(TESObjectREFR* apRef);

	BSReadWriteLock kLock;      // 00
	unsigned __int64 uiPad08;
	BSTHashMap<unsigned int, ObjectRefHandle> kReferences;    // 10
};

void LoadedReferenceMap::AddReference(TESObjectREFR* apRef)
{
	BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> kAutoLock(kLock);
	ObjectRefHandle hRef = GetHandle(apRef);
	kReferences.SetAt(apRef->GetFormID(), hRef);
}
}   // namespace f4m_140379a70

// @f4 0x140379b40
// LoadedReferenceMap::RemoveReference   bgsloadedreferencecollection.cpp:56
namespace f4m_140379b50 {
void BSReadWriteLock_LockForWrite(void*);
void BSCRC32_GenerateCRC(void*, int, int);
void BSReadWriteLock_UnlockWrite(void*);
extern "C" __declspec(dllimport) int __stdcall memcpy_s(void*, size_t, const void*, size_t);

struct BSReadWriteLock
{
    uint32_t writerThread;
    uint32_t locks;
    void LockForWrite() { BSReadWriteLock_LockForWrite(this); }
    void UnlockWrite() { BSReadWriteLock_UnlockWrite(this); }
};

template <class T>
struct BSAutoWriteLockPolicy
{
    static void Lock(T& lock) { lock.LockForWrite(); }
    static void Unlock(T& lock) { lock.UnlockWrite(); }
};

struct Entry
{
    uint32_t key;
    uint32_t pad;
    Entry* next;
};

struct HashMap
{
    uint8_t pad[0x0c];
    uint32_t mask;
    uint32_t freeCount;
    Entry* sentinel;
    uint8_t pad2[0x08];
    Entry* table;

    __forceinline bool Remove(uint32_t key)
    {
        uint32_t crc;
        BSCRC32_GenerateCRC(&crc, key, 0);
        Entry* curTable = table;
        bool result = false;
        if (curTable != 0)
        {
            Entry* cur = &curTable[crc & (mask - 1)];
            if (cur->next != 0)
            {
                Entry* prev = 0;
            loop:
                if (cur->key != key)
                {
                    prev = cur;
                    cur = cur->next;
                    if (cur != sentinel)
                        goto loop;
                    goto done;
                }
                Entry* next = cur->next;
                Entry* sent = sentinel;
                result = true;
                if (next == sent)
                {
                    if (prev != 0)
                    {
                        prev->next = sent;
                    }
                    cur->next = 0;
                }
                else
                {
                    cur->next = 0;
                    memcpy_s(cur, 16, next, 16);
                    next->next = 0;
                }
                freeCount += 1;
            }
        }
    done:
        return result;
    }
};

struct LoadedReferenceMap
{
    BSReadWriteLock Lock;
    HashMap ReferenceMap;

    bool LoadedReferenceMap_RemoveReference(void* apRef);
};

bool LoadedReferenceMap::LoadedReferenceMap_RemoveReference(void* apRef)
{
    BSAutoLock<BSReadWriteLock, BSAutoWriteLockPolicy> lock(Lock);
    return ReferenceMap.Remove(*(uint32_t*)((uint8_t*)apRef + 0x14));
}
}   // namespace f4m_140379b50
