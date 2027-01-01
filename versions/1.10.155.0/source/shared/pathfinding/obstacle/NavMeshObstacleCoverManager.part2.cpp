#include "f4_common.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <intrin.h>
#include "BSTArray_inst.h"
#include "BSTSingletonImplicit.h"
#include <new>
#include "NiPoint3.h"

// @f4 0x1402868d0
// NavMeshObstacleCoverManager::NavMeshObstacleCoverManager   navmeshobstaclecovermanager.cpp:25
namespace f4m_1402868e0 {
class TESForm
{
public:
	TESForm();
	virtual ~TESForm();
	virtual void SetFormID(unsigned int auiID, bool abUpdateFile);

	unsigned char pad08[0x1a - 8];
	unsigned char cFormType;
	unsigned char pad1b[0x20 - 0x1b];
};

template <class T>
class BSTSingletonImplicit
{
};

template <class T>
class NiPointer
{
public:
	T* m_pObject;
};

class BSNavmeshObstacleCoverDataArray;

// The shared end-of-chain sentinel for scatter tables (no symbol yet).
extern const void* const g_1436df0f4;

// Layout of BSTHashMap<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, BSTDefaultScatterTable>.
class ObstacleCoverMap
{
public:
	ObstacleCoverMap() :
		uiSize(0),
		uiFree(0),
		uiLastFree(0),
		pSentinel(&g_1436df0f4),
		pTable(0)
	{
	}

	unsigned __int64 pad00;
	unsigned int pad08;
	unsigned int uiSize;
	unsigned int uiFree;
	unsigned int uiLastFree;
	const void* pSentinel;
	unsigned __int64 pad20;
	void* pTable;
};

class NavMeshObstacleCoverManager : public TESForm, public BSTSingletonImplicit<NavMeshObstacleCoverManager>
{
public:
	NavMeshObstacleCoverManager();

	ObstacleCoverMap ObstacleCoverMap;
};

// src: PC_PDB_2019 0x1402868e0
NavMeshObstacleCoverManager::NavMeshObstacleCoverManager()
{
	cFormType = 0x9a;
	SetFormID(0x26, true);
}
}   // namespace f4m_1402868e0

// @f4 0x140286e80
// NavMeshObstacleCoverManager::GetObstacleCoverData   navmeshobstaclecovermanager.cpp:130
namespace f4m_140286e90 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

class BSNavmeshCoverEdge
{
public:
    unsigned short usVertexArray[2];   
    unsigned int uiData;               
};


template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(Acquire(apObject)) {}
    NiPointer(const NiPointer& arOther) : m_pObject(Acquire(arOther.m_pObject)) {}
    ~NiPointer() { Release(m_pObject); }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            Release(m_pObject);
            m_pObject = apObject;
            if (m_pObject) m_pObject->IncRefCount();
        }
        return *this;
    }

    NiPointer& operator=(const NiPointer& arOther) { return operator=(arOther.m_pObject); }

    operator T*() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }
    T* operator->() const { return m_pObject; }
    T* getPtr() const { return m_pObject; }

protected:
    static T* Acquire(T* apObject)
    {
        if (apObject) apObject->IncRefCount();
        return apObject;
    }

    static void Release(T* apObject)
    {
        if (apObject) apObject->DecRefCount();
    }

    T* m_pObject;   
};


template <class T, class TAllocator>
class BSTArrayRefCounted : public BSTArray<T, TAllocator>
{
public:
    const T& operator[](unsigned int index) const { return static_cast<const T*>(this->QBuffer())[index]; }
    unsigned int QSize() const { return this->size; }
    BSTArrayRefCounted();
    BSTArrayRefCounted(unsigned int auiInitialSize, unsigned int auiGrowSize);
    ~BSTArrayRefCounted();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }

    void DecRefCount()
    {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) == 0)
            delete this;
    }

    unsigned int m_uiRefCount;   
};

class BSNavmeshObstacleCoverData;

class BSNavmeshObstacleCoverDataArray : public BSTArrayRefCounted<NiPointer<BSNavmeshObstacleCoverData>, BSTArrayHeapAllocator>
{
};

class BSNavmeshObstacleCoverData : public NiRefObject
{
public:
    BSTArray<BSNavmeshCoverEdge, BSTArrayHeapAllocator> CoverEdgeArray;   
    unsigned int uiFlags;                                                 
};

template <class TLookupKey, class TMappedValue>
struct BSTScatterTableDefaultKVStorage
{
    const TLookupKey& QKey() const { return Key; }
    const TMappedValue& QValue() const { return Value; }

private:
    TLookupKey Key;
    TMappedValue Value;
};

template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    const TLookup& QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }

    BSTScatterTableEntry* pNext;
};

template <class TEntry>
struct BSTScatterTableHeapAllocator
{
};

namespace BSCRC32
{

void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
}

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

template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator, unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::EntryType EntryType;

    const EntryType* GetAt(const EntryType* apTable, unsigned int aHashValue, const KeyType& aKey) const
    {
        const EntryType* pFound = 0;
        if (apTable)
        {
            const EntryType* pEntry = &apTable[aHashValue & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->QKey().pData == aKey.pData)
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

    template <class TResult>
    bool GetAt(const EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey, TResult& aValue) const
    {
        const EntryType* pEntry = GetAt(apTable, auiHashValue, aKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            aValue = pEntry->QValue();
        return bFound;
    }

protected:
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;

protected:
    bool GetAtImpl(const KeyType& aKey, ValueType& aValue) const { return this->GetAt(pTable, this->Hash(aKey), aKey, aValue); }

private:
    typename TTraits::EntryType* pTable;
};

template <class TLookup, class TStored, template <class, class> class TStorage, template <class> class THashPolicy, template <class> class TAllocator, unsigned int CHUNK>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TStorage, THashPolicy<TLookup>, TAllocator<BSTScatterTableEntry<TLookup, TStored, TStorage> >, CHUNK> >
{
};

template <class TLookup, class TStored>
struct BSTDefaultScatterTable : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>
{
};

template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TTable TableType;
};

template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    bool GetAt(const typename TTraits::KeyType& aKey, typename TTraits::ValueType& aValue) const { return this->GetAtImpl(aKey, aValue); }
};

template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};


class NavMeshObstacleCoverManager : public TESForm, public BSTSingletonImplicit<NavMeshObstacleCoverManager>
{
public:
    virtual ~NavMeshObstacleCoverManager();

    BSNavmeshObstacleCoverData* NavMeshObstacleCoverManager_GetObstacleCoverData(const BSFixedString& arModel, unsigned int auiIndex) const;

    BSTHashMap<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, BSTDefaultScatterTable> ObstacleCoverMap;   
};

BSNavmeshObstacleCoverData* NavMeshObstacleCoverManager::NavMeshObstacleCoverManager_GetObstacleCoverData(const BSFixedString& arModel, unsigned int auiIndex) const
{
    NiPointer<BSNavmeshObstacleCoverDataArray> spArray;
    return ObstacleCoverMap.GetAt(arModel, spArray) && auiIndex < spArray->QSize()
        ? NiPointer<BSNavmeshObstacleCoverData>((*spArray)[auiIndex])
        : NiPointer<BSNavmeshObstacleCoverData>();
}
}   // namespace f4m_140286e90

// @f4 0x140288190
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,NiPointer<BSNavmeshObstacleCoverDataArray>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeap   bstscattertable.h:209
namespace f4m_1402881a0 {
// An interned string handle.  src: modding community (BSFixedString)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    void* data;
};

struct CountedObject {
    uint8_t unk00[0x18];
    volatile long refCount;
};

struct CountedPtr {
    CountedPtr(const CountedPtr& other) : object(other.object) {
        CountedObject* held = other.object;
        if (held) {
            _InterlockedIncrement(&held->refCount);
        }
        object = held;
    }

    CountedObject* object;
};

struct NamedBinding {
    NamedBinding(const BSFixedString& name, const CountedPtr& target, void* value) : name(name), target(target), value(value) {}

    BSFixedString name;
    CountedPtr target;
    void* value;
};

// Constructs a binding in place.
void BSTScatterTableKernel_ConstructEntry(NamedBinding* where, void* value, const BSFixedString& name, const CountedPtr& target) {
    if (where) {
        new (where) NamedBinding(name, target, value);
    }
}
}   // namespace f4m_1402881a0
