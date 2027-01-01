#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "BSIntrusiveRefCounted.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include "NiAVObject.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <windows.h>
#include "Setting.h"
#include <string.h>

// @f4 0x141ac9110
// BSAudioManager::SyncedPlaybackManager::HandlePlayStart   bsaudiomanager.cpp:4299
namespace f4m_141ac9120 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x141ac9120 (function name, parameters and the locals)
// src: PDB 1.10.155 (namespace, class, struct, enumeration, member, method and layout of the stand-in types; untouched
// ranges are gaps named by their offset)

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

class BSISoundCategory;
class NiPoint3;

// src: PDB 1.10.155 (class template, member, the destructor, the comparison, the dereference and the increment)
template <class T>
class BSTArrayConstIterator
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    BSTArrayConstIterator(const T* apItem) : pCurrent(apItem) {}

    const T* pCurrent;
};

// src: PC_PDB_2019 0x141b11be0 (Deallocate); src: PDB 1.10.155 (members, Initialize, QAllocSize and QBuffer, with the bodies of the
// game's own copies)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Initialize()
    {
        uiAllocSize = 0;
        uiUsingInternalBuffer = 1;
    }

    unsigned int QAllocSize() const { return uiAllocSize; }

    void* QBuffer() { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }
    const void* QBuffer() const { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }

    void Deallocate();

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// src: PDB 1.10.155 (the buffer union, the constructor, QAllocSize, QBuffer and Deallocate); the union's byte view is not used here
template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    BSTSmallArrayHeapAllocator() { ExtendedBuffer.Core.Initialize(); }

    unsigned int QAllocSize() const { return ExtendedBuffer.Core.QAllocSize(); }
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }
    const void* QBuffer() const { return ExtendedBuffer.Core.QBuffer(); }
    void Deallocate() { ExtendedBuffer.Core.Deallocate(); }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        uint8_t unknown000[BufferBytes + 0x8];
    } ExtendedBuffer;
};

// src: PDB 1.10.155 (class template BSTArray over the kit's allocator and base: QSize, operator[], AddUninitialized, Add, begin, end and the
// member template ForEach)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    // BSTArrayBase's QSize in the PDB, which the shared header does not declare
    unsigned int QSize() const { return size; }

    ~BSTArray()
    {
        if (this->QBuffer())
        {
            TAllocator::Deallocate();
            size = 0;
        }
    }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }

    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<TAllocator>(this), this->QAllocSize(), sizeof(T));
    }

    unsigned int Add(const T& arItem)
    {
        BSTArrayAllocatorFunctor<TAllocator> kFunctor(this);
        unsigned int uiIndex;
        if (arItem & 1)
        {
            uiIndex = BSTArrayBase::AddUninitialized(kFunctor, this->QAllocSize(), sizeof(T));
            if (uiIndex != 0xffffffff) new (&(*this)[uiIndex]) T(arItem);
        }
        else
        {
            uiIndex = BSTArrayBase::AddUninitialized(kFunctor, this->QAllocSize(), sizeof(T));
            if (uiIndex != 0xffffffff) new (&(*this)[uiIndex]) T(arItem);
        }
        return uiIndex;
    }

    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer())); }
    BSTArrayConstIterator<T> end() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer()) + size);
    }

    template <class TFunctor>
    BSContainer::ForEachResult ForEach(const TFunctor& arFunctor);
};

// src: PDB 1.10.155 (the base, the default constructor); the allocator's buffer holds the array's first items
template <class T, unsigned int ItemCount>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * ItemCount> >
{
public:
    BSTSmallArray() {}
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: the members, QKey and QValue)
template <class TLookupKey, class TMappedValue>
struct BSTScatterTableDefaultKVStorage
{
    const TLookupKey& QKey() const { return Key; }
    const TMappedValue& QValue() const { return Value; }

    TLookupKey Key;
    TMappedValue Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: the protected key-value storage base, pNext, QKey and QValue)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : public TStorage<TLookup, TStored>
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

namespace BSCRC32
{
    // src: PC_PDB_2019 0x141b107a0
    void GenerateCRC(unsigned int& aiCRC, unsigned int auiData, unsigned int aInitialValue);
}

// src: PDB 1.10.155 (struct template BSIntToType)
template <int TypeValue>
struct BSIntToType
{
};

namespace BSCRC32
{
    // src: PDB 1.10.155 (function templates CRC: the four-byte form, the eight-byte form and the one that picks by size)
    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue, BSIntToType<4>)
    {
        unsigned int uiCRC;
        GenerateCRC(uiCRC, aData, aInitialValue);
        return uiCRC;
    }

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

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& aKey) const { return BSCRC32::CRC(aKey, 0); }
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; the typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator, unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases, the members and the two GetAt)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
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

    struct NoOpPreviousValueFunctor
    {
    };

    template <class TPreviousValueFunctor>
    bool SetAt(EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey, const ValueType& aValue, TPreviousValueFunctor& arPreviousValueHandler);

    template <class TResult>
    bool GetAt(const EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey, TResult& aValue) const
    {
        const EntryType* pEntry = GetAt(apTable, auiHashValue, aKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            aValue = pEntry->QValue();
        return bFound;
    }

public:
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases, the table and GetAtImpl)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;

protected:
    bool GetAtImpl(const KeyType& aKey, ValueType& aValue) const { return this->GetAt(pTable, this->Hash(aKey), aKey, aValue); }

    bool SetAtImpl(const KeyType& aKey, const ValueType& aValue)
    {
        const unsigned int uiHash = this->Hash(aKey);
        typename BSTScatterTableKernel<TTraits>::NoOpPreviousValueFunctor functor;
        while (!this->SetAt(pTable, uiHash, aKey, aValue, functor))
            Rehash();
        return true;
    }

private:
    void Rehash();

    typename TTraits::EntryType* pTable;
};

// src: PC_PDB_2019 0x141ada0b0
// @f4-second-body 0x141ada0b0
template <class TTraits>
template <class TPreviousValueFunctor>
bool BSTScatterTableKernel<TTraits>::SetAt(EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey, const ValueType& aValue, TPreviousValueFunctor& arPreviousValueHandler)
{
    if (!apTable)
        return false;
    EntryType* pBucket = &apTable[auiHashValue & (uiSize - 1)];
    if (!pBucket->pNext)
    {
        new (&pBucket->Key) KeyType(aKey);
        new (&pBucket->Value) ValueType(aValue);
        pBucket->pNext = pTerminator;
        --uiFree;
        return true;
    }
    EntryType* pCurr = pBucket;
    do
    {
        if (pCurr->Key == aKey)
        {
            pCurr->Value = aValue;
            return true;
        }
        pCurr = pCurr->pNext;
    } while (pCurr != pTerminator);
    if (!uiFree)
        return false;
    EntryType* pFree = 0;
    for (;;)
    {
        uiLastFree = (uiLastFree + 1) & (uiSize - 1);
        pFree = &apTable[uiLastFree];
        if (!pFree->pNext)
            break;
    }
    --uiFree;
    EntryType* pHome = &apTable[this->Hash(pBucket->Key) & (uiSize - 1)];
    if (pHome == pBucket)
    {
        new (&pFree->Key) KeyType(aKey);
        new (&pFree->Value) ValueType(aValue);
        pFree->pNext = pBucket->pNext;
        pBucket->pNext = pFree;
    }
    else
    {
        EntryType* pPrev = pHome;
        while (pPrev->pNext != pBucket)
            pPrev = pPrev->pNext;
        memcpy(pFree, pBucket, sizeof(EntryType));
        pPrev->pNext = pFree;
        new (&pBucket->Key) KeyType(aKey);
        new (&pBucket->Value) ValueType(aValue);
        pBucket->pNext = pTerminator;
    }
    return true;
}

// src: PC_PDB_2019 0x141ae6cb0
// @f4-second-body 0x141ae6cb0
template <class TTraits>
void BSTScatterTableBase<TTraits>::Rehash()
{
    typedef typename TTraits::EntryType EntryType;
    const unsigned int uiOldSize = this->uiSize;
    const unsigned int uiNewSize = uiOldSize ? uiOldSize * 2 : 8;
    EntryType* pOld = pTable;
    EntryType* pNew = static_cast<EntryType*>(MemoryManager::Instance().Allocate(uiNewSize * sizeof(EntryType), 0, false));
    if (!pNew)
        return;
    for (unsigned int i = 0; i < uiNewSize; ++i)
        pNew[i].pNext = 0;
    this->uiSize = uiNewSize;
    this->uiFree = uiNewSize;
    this->uiLastFree = 0;
    pTable = pNew;
    if (pOld)
    {
        typename BSTScatterTableKernel<TTraits>::NoOpPreviousValueFunctor functor;
        for (unsigned int i = 0; i < uiOldSize; ++i)
        {
            if (pOld[i].pNext)
                this->SetAt(pTable, this->Hash(pOld[i].Key), pOld[i].Key, pOld[i].Value, functor);
        }
        MemoryManager::Instance().Deallocate(pOld, false);
    }
}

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

// src: PDB 1.10.155 (struct template BSTHashMapTraits; the typedef names are ours)
template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TTable TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase: the bases and GetAt)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    bool GetAt(const typename TTraits::KeyType& aKey, typename TTraits::ValueType& aValue) const { return this->GetAtImpl(aKey, aValue); }
    bool SetAt(const typename TTraits::KeyType& aKey, const typename TTraits::ValueType& aValue) { return this->SetAtImpl(aKey, aValue); }
};

// src: PDB 1.10.155 (class template BSTHashMap: base)
template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

// src: PDB 1.10.155 (struct template BSTSmartPointerIntrusiveRefCount: Acquire, Release)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apPtr) { _InterlockedIncrement(reinterpret_cast<long*>(&apPtr->uiRefCount)); }
    static unsigned int Release(T* apPtr) { return _InterlockedDecrement(reinterpret_cast<long*>(&apPtr->uiRefCount)); }
};

// src: PDB 1.10.155 (class template BSTSmartPointer)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (pPtr) RefCountPolicy<T>::Acquire(pPtr);
    }
    ~BSTSmartPointer()
    {
        if (pPtr && RefCountPolicy<T>::Release(pPtr) == 0) delete pPtr;
    }

    __forceinline BSTSmartPointer& operator=(T* apPtr)
    {
        if (apPtr != pPtr)
        {
            if (apPtr) RefCountPolicy<T>::Acquire(apPtr);
            T* pOld = pPtr;
            pPtr = apPtr;
            if (pOld && RefCountPolicy<T>::Release(pOld) == 0) delete pOld;
        }
        return *this;
    }

    __forceinline BSTSmartPointer& operator=(const BSTSmartPointer& arOther) { if (arOther.pPtr != pPtr) { T* p = arOther.pPtr; if (p) RefCountPolicy<T>::Acquire(p); T* pOld = pPtr; pPtr = p; if (pOld && RefCountPolicy<T>::Release(pOld) == 0) delete pOld; } return *this; }

    T* operator->() const { return pPtr; }

    T* pPtr;
};

// src: PDB 1.10.155 (class BSGameSound: the members at their offsets, the flag accessors the code uses and the size, 0xc8;
// untouched ranges are gaps named by their offset)
class BSGameSound
{
public:
    virtual ~BSGameSound();
    virtual void OutputModelChangedImpl();
    virtual bool IsSeeking() const = 0;
    virtual unsigned int GetCurrentPlaybackPosition() const = 0;
    virtual bool PriorityTest(BSGameSound* apToCompare) const;
    virtual bool SyncOpen() = 0;
    virtual bool StartAsyncOpen() = 0;
    virtual bool TestAsyncOpenReady() = 0;
    virtual bool FinishAsyncOpen() = 0;
    virtual bool HandleExternalOpen() = 0;
    virtual bool Prepare() = 0;
    virtual void Copy(BSGameSound* apToCopy, bool);
    virtual void UpdateEmitterPosition() = 0;
    virtual bool Update();
    virtual void DoApplyFrequency();
    virtual void Seek(unsigned int) = 0;
    virtual void WaitForSyncedSeek() = 0;
    virtual void SeekForClone(const BSGameSound&) = 0;
    virtual void PlayImpl() = 0;
    virtual void PauseImpl() = 0;
    virtual void StopImpl(bool) = 0;
    virtual void StartSyncedPlaybackImpl(BSGameSound&) = 0;
    virtual void StopSyncedPlaybackImpl(BSGameSound&) = 0;
    virtual void SetVolumeImpl() = 0;
    virtual void RecalcAttenuationCurveImpl() = 0;
    virtual void DoApplyEffectChain() = 0;
    virtual void DoApplyReverbIndex() = 0;
    virtual void SetEmitterPositionImpl(const NiPoint3&) = 0;
    virtual void GetEmitterPositionImpl(NiPoint3&) const = 0;

    bool IsPlaying() const { return (uiStateFlags >> 7) & 1; }
    bool IsPaused() const { return (uiStateFlags >> 9) & 1; }
    bool QExplicitPause() const { return (uiStateFlags >> 19) & 1; }
    bool QPositionSet() const { return (uiStateFlags >> 5) & 1; }
    bool QOwnsStream() const { return (uiStateFlags >> 18) & 1; }
    void SetOwnsStream(bool abIn)
    {
        if (abIn)
            uiStateFlags |= (1u << 18);
        else
            uiStateFlags &= ~(1u << 18);
    }
    float GetLastDistanceToListener() const { return fDistanceToListener; }
    bool IsInCategory(const BSISoundCategory* apCategory, bool abExclusive) const;
    void SetVolume(float afNewVolume);

    // src: PC_PDB_2019 0x141aef450, 0x141aef480
    void Pause(bool abFromCategory);
    void UnPause(bool abFromCategory);

    // BSGameSound::StartSyncedPlayback (src: PDB 1.10.155): the shared map has no name at this address.
    void BSGameSound_StartSyncedPlayback(BSGameSound& arSound);

    unsigned char unknown008[0x88];
    unsigned int uiSoundID;              // 90
    unsigned int uiSoundTypeFlags;       // 94
    unsigned int uiStateFlags;           // 98
    unsigned int uiSourceID;             // 9c
    unsigned int uiAlternateID;          // a0
    float fCurrentVolume;                // a4
    float fDistanceToListener;           // a8
    float fInitialFrequencyMult;         // ac
    float fCurrentFreqModifier;          // b0
    unsigned short usStaticAttenuation;  // b4
    unsigned short usSystemAttenuation;  // b6
    unsigned short usDistanceAttenuation;  // b8
    unsigned short usFaderAttenuation;   // ba
    unsigned char ucFreqBase;            // bc
    unsigned char ucFreqVariance;        // bd
    unsigned char ucPriority;            // be
    unsigned char ucMaxDistCoeff;        // bf
    unsigned char ucReverbIndex;         // c0
    unsigned char unknown0c1[0x7];
};

namespace
{
    // src: PDB 1.10.155 (base, member, the constructor with its parameter; the size, 0x20)
    class SyncedSeekInfo : public BSIntrusiveRefCounted
    {
    public:
        SyncedSeekInfo(unsigned int auiAllocSize);

        BSTArray<unsigned int, BSTArrayHeapAllocator> WaitingSoundsA;
    };
}

// the seek-info map of this file (src: PDB 1.10.155): the shared map does not name it.
extern BSTHashMap<unsigned int, BSTSmartPointer<SyncedSeekInfo, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> DAT_143841b50;

// src: PDB 1.10.155 (class BSAudioManager; the nested class SyncedPlaybackManager)
class BSAudioManager
{
public:
    class SyncedPlaybackManager;

    static BSAudioManager& QInstance();

    unsigned char unknown000[0x28];
    BSTHashMap<unsigned int, BSGameSound*, BSTDefaultScatterTable> SoundMap;  // 28
    unsigned char unknown058[0x1e0];
};

// a .data global with no name in the shared map: the manager instance (src: PDB 1.10.155)
extern BSAudioManager* DAT_145b0d208;

// src: PC_PDB_2019 0x141ac9a70
inline BSAudioManager& BSAudioManager::QInstance()
{
    return *DAT_145b0d208;
}

// The lambda of GetSyncFamily, written out as the closure the compiler generates (its captures and its call operator),
// because the checker binds only placeholders.
// The function is BSAudioManager::SyncedPlaybackManager::GetSyncFamily.
// src: PDB 1.10.155 (the lambda type lambda_5c0da07845efcd8ae3b243489e475e74: its captures pfamily and auiSoundID in order)
class lambda_5c0da07845efcd8ae3b243489e475e74
{
public:
    BSContainer::ForEachResult operator()(BSTSmallArray<unsigned int, 2>* apFamily) const;

    BSTSmallArray<unsigned int, 2>*& pfamily;
    unsigned int auiSoundID;

    lambda_5c0da07845efcd8ae3b243489e475e74(BSTSmallArray<unsigned int, 2>*& _Pfamily, unsigned int _AuiSoundID)
        : pfamily(_Pfamily), auiSoundID(_AuiSoundID)
    {
    }
};

// src: PDB 1.10.155 (class BSAudioManager::SyncedPlaybackManager: its member and the methods GetSyncFamily, GetSoundForID and
// HandlePauseUnpause; the size, 0x18)
class BSAudioManager::SyncedPlaybackManager
{
    BSTSmallArray<unsigned int, 2>* GetSyncFamily(unsigned int auiSoundID);
    BSGameSound* GetSoundForID(unsigned int auiSoundID);

public:
    bool HandlePlayStart(BSGameSound& arSound);
    bool HandlePauseUnpause(BSGameSound& arSound, bool abPausing, bool abFromCategory);

    BSTArray<BSTSmallArray<unsigned int, 2>*, BSTArrayHeapAllocator> SyncFamilies;  // 00
};

// the search both the lambda and HandlePlayStart write out
inline int FindSoundIndex(BSTSmallArray<unsigned int, 2>& arFamily, unsigned int auiSoundID)
{
    int iIndex = -1;
    for (unsigned int uiIndex = 0; uiIndex < arFamily.QSize() && iIndex == -1; ++uiIndex)
    {
        if (arFamily[uiIndex] == auiSoundID) iIndex = uiIndex;
    }
    return iIndex;
}

inline BSContainer::ForEachResult lambda_5c0da07845efcd8ae3b243489e475e74::operator()(BSTSmallArray<unsigned int, 2>* apFamily) const
{
    if (FindSoundIndex(*apFamily, auiSoundID) != -1)
    {
        pfamily = apFamily;
        return BSContainer::Stop;
    }
    return BSContainer::Continue;
}

// src: PC_PDB_2019 0x141ad7260
// @f4-second-body 0x141ad7260
template <class T, class TAllocator>
template <class TFunctor>
BSContainer::ForEachResult BSTArray<T, TAllocator>::ForEach(const TFunctor& arFunctor)
{
    for (BSTArrayConstIterator<T> it = begin(), e = end(); it != e; ++it)
    {
        if (arFunctor(*it) != BSContainer::Continue) return BSContainer::Stop;
    }
    return BSContainer::Continue;
}

// src: PC_PDB_2019 0x141ac8b60
// @f4-second-body 0x141ac8b60
BSTSmallArray<unsigned int, 2>* BSAudioManager::SyncedPlaybackManager::GetSyncFamily(unsigned int auiSoundID)
{
    BSTSmallArray<unsigned int, 2>* pfamily = 0;
    lambda_5c0da07845efcd8ae3b243489e475e74 kLambda(pfamily, auiSoundID);
    if (SyncFamilies.size & 1) SyncFamilies.ForEach(kLambda); else SyncFamilies.ForEach(kLambda);
    return pfamily;
}

// src: PC_PDB_2019 0x141ac8ba0
// @f4-second-body 0x141ac8ba0
BSGameSound* BSAudioManager::SyncedPlaybackManager::GetSoundForID(unsigned int auiSoundID)
{
    BSGameSound* pSound = 0;
    BSAudioManager::QInstance().SoundMap.GetAt(auiSoundID, pSound);
    return pSound;
}

// src: PC_PDB_2019 0x141ac9120
bool BSAudioManager::SyncedPlaybackManager::HandlePlayStart(BSGameSound& arSound)
{
    const unsigned int uiSoundID = arSound.uiSoundID;
    BSTSmallArray<unsigned int, 2>* pfamily = GetSyncFamily(uiSoundID);
    if (pfamily)
    {
    int iBossIndex = FindSoundIndex(*pfamily, uiSoundID);
    if (iBossIndex == 0) return false;
    unsigned int uibossID = (*pfamily)[0];
    BSGameSound* pNewBoss = GetSoundForID(uibossID);
    if (pNewBoss->IsSeeking())
    {
            BSTSmartPointer<SyncedSeekInfo, BSTSmartPointerIntrusiveRefCount> info;
            if (!DAT_143841b50.GetAt(uibossID, info))
            {
                info = new SyncedSeekInfo(pfamily->QSize() - 1);
                DAT_143841b50.SetAt(uibossID, info);
            }
            arSound.WaitForSyncedSeek();
            info->WaitingSoundsA.Add(uiSoundID);
        return false;
    }
    if (!pNewBoss->IsPlaying() && !pNewBoss->IsPaused())
    {
        // make the new sound the family's boss: swap it with the first entry
        unsigned int& rA = (*pfamily)[0];
        unsigned int& rB = (*pfamily)[iBossIndex];
        unsigned int a = rA;
        unsigned int t = rB;
        if (iBossIndex & 1)
            rB = a;
        else
            rB = a;
        rA = t;
        return false;
    }
        arSound.BSGameSound_StartSyncedPlayback(*pNewBoss);
        if (pNewBoss->IsPaused()) arSound.Pause(!pNewBoss->QExplicitPause());
    return true;
    }
    return false;
}
}   // namespace f4m_141ac9120

// @f4 0x141ac9aa0
// BSAudioManager::InitSDM   bsaudiomanager.cpp:1117
namespace f4m_141ac9ab0 {
extern __declspec(thread) int32_t etMemContextS;
struct MemoryContextScope {
    MemoryContextScope(int32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    int32_t saved;
};

class MemoryManager {
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
protected:
    static void UpdateInitState(char* mgr, unsigned int* state);
public:
    friend class BSAudioManager;
};

extern char DAT_1438cc980;
extern unsigned int DAT_1438cce00;
void BSAudioAPIInitializer_InitSDM();

class BSAudio {};
class BSNullImplAudio : public BSAudio {};
extern BSNullImplAudio DAT_145b0d220;

class BSAudioManager {
public:
    BSAudioManager() throw();
    static void InitSDM();
    static void* operator new(size_t size) {
        if (DAT_1438cce00 != 2)
            MemoryManager::UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return ((MemoryManager*)&DAT_1438cc980)->Allocate(size, 0, false);
    }
    char pad[568];
};
extern BSAudioManager* DAT_145b0d208;
extern BSAudio* DAT_145b0d210;

// src: PC_PDB_2019 0x141ac9ab0
void BSAudioManager::InitSDM()
{
    MemoryContextScope scope(0x2e);
    BSAudioAPIInitializer_InitSDM();
    DAT_145b0d208 = new BSAudioManager();
    DAT_145b0d210 = &DAT_145b0d220;
}
}   // namespace f4m_141ac9ab0

// @f4 0x141ac9b50
// BSAudioManager::KillSDM   bsaudiomanager.cpp:1126
namespace f4m_141ac9b60 {
extern __declspec(thread) uint32_t etMemContextS;

struct ScopedMemContext {
    explicit ScopedMemContext(uint32_t auiContext) : uiSaved(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemContext() { etMemContextS = uiSaved; }
    uint32_t uiSaved;
};

class BSFixedString;

class BSAudio {
public:
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual const BSFixedString& vf28();
};

template <class T>
struct IBSTCreator {
    virtual void vf00();
    virtual void vf08();
    virtual void Destroy(T* apObject) const = 0;
};

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager {
public:
    const Creator* GetFactory(const Key& arKey);
};

namespace BSAudioAPIInitializer {
void KillSDM();
}

class MemoryManager {
public:
    void Deallocate(void* apMem, bool abAligned);
protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
    friend class BSAudioManager;
};

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern BSAudio* DAT_145b0d210;
extern BSAudio DAT_145b0d220;

class BSAudioManager {
public:
    static void KillSDM();
protected:
    ~BSAudioManager();
};

extern BSAudioManager* DAT_145b0d208;

// src: PC_PDB_2019 0x141ac9b60
void BSAudioManager::KillSDM()
{
    ScopedMemContext kContext(0x2e);

    BSAudio* pPlatform = DAT_145b0d210;
    if (pPlatform && pPlatform != &DAT_145b0d220) {
        const BSFixedString& rName = pPlatform->vf28();
        typedef BSTFactoryManager<BSFixedString, IBSTCreator<BSAudio>, 4, BSTSingletonImplicit> FactoryMgr;
        const IBSTCreator<BSAudio>* pFactory = BSTSingletonImplicit<FactoryMgr>::QInstance().GetFactory(rName);
        if (pFactory) {
            pFactory->Destroy(pPlatform);
        }
    }

    DAT_145b0d210 = 0;
    BSAudioAPIInitializer::KillSDM();

    BSAudioManager* pManager = DAT_145b0d208;
    if (pManager) {
        pManager->~BSAudioManager();
        if (DAT_1438cce00 != 2) {
            MemoryManager::UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Deallocate(pManager, false);
    }
    DAT_145b0d208 = 0;
}
}   // namespace f4m_141ac9b60

// @f4 0x141aca5c0
// BSAudioManager::GetSoundHandle   bsaudiomanager.cpp:3704
namespace f4m_141aca5d0 {
struct BSAudioManager;

struct BSSoundHandle
{
    uint32_t iSoundID;
    bool bAssumeSuccess;
    unsigned char eState;
};

struct BSISoundDescriptor
{
    struct ExtraResolutionData
    {
        uint32_t uiTypeID;
        unsigned char pad04[4];
        void* pPayload;
    };

    struct Resolution;

    virtual ~BSISoundDescriptor();
    virtual bool Resolve(Resolution& resolution, float distance, ExtraResolutionData* data) const = 0;
    virtual void FUN_10() const = 0;
    virtual void FUN_18() const = 0;
    virtual bool IsMultisound() const = 0;
};

struct SoundResourceID
{
    uint32_t file;
    uint32_t directory;
    uint32_t extension;
};

struct SmallArrayStorage
{
    uint32_t capacity : 31;
    uint32_t localStorage : 1;
    uint32_t allocationSize;
    void* allocation;
    uint64_t inlineItems[2];
};

void BSResource_ID_ctor(SoundResourceID* id, const char* path);
void BSTArrayBase_ctor(BSTArrayBase* array);
void BSTArrayBase_dtor(BSTArrayBase* array);
void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallArrayStorage* allocator);

struct BSISoundDescriptor::Resolution
{
    SoundResourceID resource;
    uint32_t playbackFlags;
    uint32_t volume;
    uint32_t frequency;
    uint64_t distanceRange;
    __m128i outputCharacteristics;
    SmallArrayStorage storage;
    BSTArrayBase array;

    void Init(const char* path)
    {
        BSResource_ID_ctor(&resource, path);
        storage.capacity = 0;
        playbackFlags = 0;
        volume = 0;
        frequency = 0;
        distanceRange = 0;
        outputCharacteristics = _mm_setzero_si128();
        storage.localStorage = 1;
        BSTArrayBase_ctor(&array);
    }

    void Clear()
    {
        if (storage.localStorage || storage.allocation)
        {
            BSTSmallArrayHeapAllocatorCore_Deallocate(&storage);
            array.size = 0;
        }
        BSTArrayBase_dtor(&array);
    }
};

extern BSFixedString DAT_1458d4170;
extern unsigned int DAT_1458d4178;
extern const char DAT_142c4bb83[];
extern __declspec(thread) unsigned int etMemContextS;
struct AutoCtx { unsigned int prev; AutoCtx() : prev(etMemContextS) { etMemContextS = 0x2f; } ~AutoCtx() { etMemContextS = prev; } };
void QEmptyString_2_destroy_empty();
extern "C" int atexit_f(void (*func)());
void BSFixedString_ctor(BSFixedString* string, const char* text);
const char* BSFixedString_QString(const BSFixedString* string);
bool BSAudioManager_GetMultisoundHandle(BSAudioManager* manager, BSSoundHandle& handle, const BSISoundDescriptor& descriptor,
                   float distance, uint32_t flags, BSISoundDescriptor::ExtraResolutionData* data);
bool BSAudioManager_GetSoundHandleFromResolution(BSAudioManager* manager, BSSoundHandle& handle, const BSISoundDescriptor::Resolution& resolution, uint32_t flags);

struct BSAudioManager
{
    bool GetSoundHandle(BSSoundHandle& arHandle, const BSISoundDescriptor& arDescriptor, float afDistance,
                        unsigned int auiUsageFlags, BSISoundDescriptor::ExtraResolutionData* apData);
};

// src: PC_PDB_2019 0x141aca5d0
bool BSAudioManager::GetSoundHandle(BSSoundHandle& arHandle, const BSISoundDescriptor& arDescriptor, float afDistance,
                                    unsigned int auiUsageFlags, BSISoundDescriptor::ExtraResolutionData* apData)
{
    AutoCtx ctx;
    bool res = false;

    unsigned int initFlags = DAT_1458d4178;
    if ((initFlags & 1) == 0)
    {
        DAT_1458d4178 = initFlags | 1;
        BSFixedString_ctor(&DAT_1458d4170, DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }

    BSISoundDescriptor::Resolution resolution;
    resolution.Init(BSFixedString_QString(&DAT_1458d4170));

    arHandle.iSoundID = static_cast<uint32_t>(-1);
    *reinterpret_cast<uint16_t*>(reinterpret_cast<char*>(&arHandle) + 4) = 0;

    if (arDescriptor.IsMultisound())
    {
        res = BSAudioManager_GetMultisoundHandle(this, arHandle, arDescriptor, afDistance, auiUsageFlags, apData);
    }
    else if (arDescriptor.Resolve(resolution, afDistance, apData))
    {
        res = BSAudioManager_GetSoundHandleFromResolution(this, arHandle, resolution, auiUsageFlags);
    }

    resolution.Clear();
    return res;
}
}   // namespace f4m_141aca5d0

// @f4 0x141aca9b0
// BSAudioManager::KillAll   bsaudiomanager.cpp:1804
namespace f4m_141aca9c0 {
extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
};
class BSSoundMessage {
public:
  NiPoint3 position;
  unsigned reserved;
  void *payload[5];
  unsigned id, type;
};
class SoundMessageStack {
public:
  BSSoundMessage *Pop();
};
class SoundMessageList {
public:
  void *head;
  void *tail;
  void AddTail(BSSoundMessage *apMsg);
  bool IsEmpty() const { return !head && !tail; }
};
struct SoundMapKernel {
  void *allocator;
  unsigned state, capacity, freeCount, freeIndex;
  void *sentinel;
  void *storage;
  void *entries;
  bool empty() const { return capacity - freeCount == 0; }
};
extern SoundMapKernel DAT_143841af0;
extern BSSpinLock DAT_145b0d300;
extern __declspec(thread) unsigned etMemContextS;
extern NiPoint3 NiPoint3_ZERO;

struct MemoryContext {
  unsigned previous;
  MemoryContext() : previous(etMemContextS) { etMemContextS = 0x2e; }
  ~MemoryContext() { etMemContextS = previous; }
};
class BSAudioManager {
public:
  int iMessageListIndex, iMessageProcessingListIndex;
  SoundMessageList *pMessages[2];
  SoundMessageStack *pFreeMessages, *pGarbageMessages;
  SoundMapKernel SoundMap;
  char rest[0x20c - 0x58];
  unsigned uiStateFlags;
  void KillAll(bool abWait, unsigned __int64 auiTimeout);
};

// src: PC_PDB_2019 0x141aca9c0
void BSAudioManager::KillAll(bool abWait, unsigned __int64 auiTimeout) {
  unsigned uiSpin = 0;
  if (uiStateFlags & 1) {
    BSAutoLock<BSSpinLock> locker(DAT_145b0d300);
    BSSoundMessage *msg;
    {
      MemoryContext context;
      BSAutoLock<BSSpinLock> innerLocker(DAT_145b0d300);
      msg = pFreeMessages->Pop();
    }
    if (msg) {
      for (unsigned i = 0; i < 5; ++i)
        msg->payload[i] = 0;
      msg->id = 0;
      msg->type = 26;
      msg->position = NiPoint3_ZERO;
    }
    pMessages[iMessageListIndex]->AddTail(msg);
  }
  unsigned __int64 uiStart = GetTickCount64();
  if (abWait) {
    while (!SoundMap.empty() || !DAT_143841af0.empty() ||
           (pMessages[0] && !pMessages[0]->IsEmpty()) ||
           (pMessages[1] && !pMessages[1]->IsEmpty())) {
      if (uiSpin < 10000) {
        ++uiSpin;
        Sleep(0);
      } else {
        Sleep(1);
      }
      if (GetTickCount64() - uiStart >= auiTimeout)
        break;
    }
  }
}
}   // namespace f4m_141aca9c0

// @f4 0x141acad80
// BSAudioManager::SetOPMFrequencyOverride   bsaudiomanager.cpp:4522
namespace f4m_141acad90 {
class BSISoundOutputModel;
class NiAVObject;

enum MEM_CONTEXT { kAudioMemory = 0x2E };
extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previous(etMemContextS) {
        etMemContextS = context;
    }
    ~AutoMemContext() { etMemContextS = previous; }

private:
    MEM_CONTEXT previous;
};

enum SOUND_MSG { kOutputModelFrequency = 0x31 };

class BSSoundMessage {
public:
    void SetFrequencyOverride(const BSISoundOutputModel* model) {
        iData = 0;
        pData = model;
        spData = nullptr;
        pNext = nullptr;
        pPrev = nullptr;
        uiID = 0;
        message = kOutputModelFrequency;
        vector[1] = vector[2] = 0.0f;
    }

    void SetFrequency(float frequency) {
        vector[0] = frequency;
    }

private:
    float vector[3];
    __int64 iData;
    const void* pData;
    NiAVObject* spData;
    BSSoundMessage* pNext;
    BSSoundMessage* pPrev;
    uint32_t uiID;
    SOUND_MSG message;
};

class SoundMessageStack {
public:
    BSSoundMessage* Pop();
};

class SoundMessageList {
public:
    void AddTail(BSSoundMessage* message);
};

extern BSSpinLock DAT_145b0d300;

class BSAudioManager {
public:
    void SetOPMFrequencyOverride(const BSISoundOutputModel* model, float frequency);

private:

    int32_t writeQueue;
    SoundMessageList* queues[2];
    SoundMessageStack* freeMessages;
    char audioState[0x20C - 0x20];
    uint32_t flags;
};

// src: PC_PDB_2019 0x141acad90
void BSAudioManager::SetOPMFrequencyOverride(const BSISoundOutputModel* model, float frequency) {
    if (model && (flags & 1)) {
        BSAutoLock<BSSpinLock> lock(DAT_145b0d300);
        BSSoundMessage* message;
        {
            AutoMemContext context(kAudioMemory);
            BSAutoLock<BSSpinLock> freeListLock(DAT_145b0d300);
            message = freeMessages->Pop();
        }
        if (message) {
            message->SetFrequencyOverride(model);
            message->SetFrequency(frequency);
        }
        queues[writeQueue]->AddTail(message);
    }
}
}   // namespace f4m_141acad90

// @f4 0x141acb3d0
// BSAudioManager::FadeTo   bsaudiomanager.cpp:1657
namespace f4m_141acb3e0 {
class BSSoundMessage {
public:
  NiPoint3 position;
  unsigned reserved;
  unsigned __int64 payload[5];
  unsigned id, type;
};
class SoundMessageStack {
public:
  BSSoundMessage *Pop();
};
class SoundMessageList {
public:
  void *head;
  void *tail;
  void AddTail(BSSoundMessage *apMsg);
};
extern BSSpinLock DAT_145b0d300;
extern __declspec(thread) unsigned etMemContextS;

struct MemoryContext {
  unsigned previous;
  MemoryContext() : previous(etMemContextS) { etMemContextS = 0x2e; }
  ~MemoryContext() { etMemContextS = previous; }
};
class BSAudioManager {
public:
  int iMessageListIndex, iMessageProcessingListIndex;
  SoundMessageList *pMessages[2];
  SoundMessageStack *pFreeMessages, *pGarbageMessages;
  char rest[0x20c - 0x28];
  unsigned uiStateFlags;
  void FadeTo(unsigned auiID, unsigned short ausTargetAttenuation, unsigned short ausMilliseconds,
              unsigned auiFollowUpAction);
};

// src: PC_PDB_2019 0x141acb3e0
void BSAudioManager::FadeTo(unsigned auiID, unsigned short ausTargetAttenuation, unsigned short ausMilliseconds,
                            unsigned auiFollowUpAction) {
  unsigned uiPacked = (ausTargetAttenuation << 16) | ausMilliseconds;
  float fFollowUp = static_cast<float>(auiFollowUpAction);
  if (uiStateFlags & 1) {
    BSAutoLock<BSSpinLock> locker(DAT_145b0d300);
    BSSoundMessage *msg;
    {
      MemoryContext context;
      BSAutoLock<BSSpinLock> innerLocker(DAT_145b0d300);
      msg = pFreeMessages->Pop();
    }
    if (msg) {
      msg->payload[1] = 0;
      msg->payload[0] = uiPacked;
      for (unsigned i = 2; i < 5; ++i)
        msg->payload[i] = 0;
      msg->id = auiID;
      msg->type = 0x12;
      msg->position.x = fFollowUp;
      msg->position.y = 0.0f;
      msg->position.z = 0.0f;
    }
    pMessages[iMessageListIndex]->AddTail(msg);
  }
}
}   // namespace f4m_141acb3e0

// @f4 0x141acb720
// BSAudioManager::IsPaused   bsaudiomanager.cpp:1722
namespace f4m_141acb730 {
class BSReadWriteLock { unsigned int lockState[2];public: void LockForRead();void UnlockRead(); };
template<class T> struct ReadLockPolicy {
 static void Lock(T& lock) { lock.LockForRead(); }
 static void Unlock(T& lock) { lock.UnlockRead(); }
};
extern BSReadWriteLock DAT_145b0d280;
namespace BSCRC32 { void GenerateCRC(unsigned int&,unsigned int,unsigned int); }
class BSSoundInfo { unsigned char soundState[37];public: bool bIsPaused; };
template<class Key,class Value> class BSTDefaultScatterTable {};
template<class Key,class Value,template<class,class>class Table=BSTDefaultScatterTable> class BSTHashMap {
 unsigned char policyState[12];
 unsigned int uiSize,uiFree,uiLastFree;
public:
 struct Entry { Key key;Value value;Entry* next; };
 struct Iterator { const Entry* pEntry; explicit Iterator(const Entry* entry):pEntry(entry) {} };
 Entry* pTerminator;
 void* allocatorState;
 Entry* pTable;
 Iterator Find(const Key& key) const {
  unsigned int hash;
  BSCRC32::GenerateCRC(hash,key,0);
  if(pTable) {
   Entry* entry=pTable+(hash&(uiSize-1));
   if(entry && entry->next) {
    do {
     if(entry->key==key) return Iterator(entry);
     entry=entry->next;
    } while(entry && entry!=pTerminator);
   }
  }
  return Iterator(0);
 }
};
class BSAudioManager {
 unsigned char audioState[88];
 BSTHashMap<unsigned int,BSSoundInfo*> SoundStateMap;
protected: unsigned int GetMultisoundMasterID(unsigned int) const;
public: bool IsPaused(unsigned int) const;
};
// src: PC_PDB_2019 0x141acb730
bool BSAudioManager::IsPaused(unsigned int auiSoundID) const {
 unsigned int masterID=GetMultisoundMasterID(auiSoundID);
 BSAutoLock<BSReadWriteLock,ReadLockPolicy> lock(DAT_145b0d280);
 BSTHashMap<unsigned int,BSSoundInfo*>::Iterator iterator=SoundStateMap.Find(masterID);
 const BSTHashMap<unsigned int,BSSoundInfo*>::Entry* entry=iterator.pEntry;
 if(!entry || !entry->value || !entry->value->bIsPaused) return false;
 return true;
}
}   // namespace f4m_141acb730

// @f4 0x141acb9e0
// BSAudioManager::CategoryAttenOverride   bsaudiomanager.cpp:1772
namespace f4m_141acb9f0 {
namespace BSCRC32 { void GenerateCRC(unsigned&, unsigned, unsigned); }

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void Deallocate(void* pMemory, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};
inline void operator delete(void* p) { MemoryManager::GetSingleton().Deallocate(p, false); }

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* p = 0) : pPtr(p) { if (pPtr) _InterlockedIncrement(&pPtr->uiRefCount); }
    ~BSTSmartPointer()
    {
        if (pPtr && _InterlockedDecrement(&pPtr->uiRefCount) == 0)
            delete pPtr;
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* pNew = other.pPtr;
        if (pPtr != pNew) {
            T* pOld = pPtr;
            pPtr = pNew;
            if (pNew) _InterlockedIncrement(&pNew->uiRefCount);
            if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
                delete pOld;
        }
        return *this;
    }
    T* pPtr;
};

namespace {
class CategoryChangeCrossfade
{
public:
    long uiRefCount;
};
}
// `anonymous namespace'::CategoryChangeCrossfade::GetCurrentAttenuation (no bindable symbol)
unsigned short CategoryChangeCrossfade_GetCurrentAttenuation(CategoryChangeCrossfade* pCrossfade);

struct NiPoint3 { float fX, fY, fZ; };
struct BSISoundCategory;
struct BSISoundOutputModel;
struct BSIAudioEffectChain;
class BSAudioDataSrcBase;
struct BSGameSoundMonitors { uint64_t uiUnknown0, uiUnknown1, uiUnknown2, uiUnknown3, uiUnknown4; };
struct BSGameSoundID { uint64_t uiUnknown0, uiUnknown1; };

class BSGameSound
{
public:
    virtual ~BSGameSound();
    BSGameSoundMonitors MonitorsA;
    NiPoint3 vBeamEnd;
    NiPoint3 BackupPosition;
    BSGameSoundID File;
    BSGameSoundID QueuedMessages;
    BSAudioDataSrcBase* spSource;
    const BSISoundCategory* pCategory;
    const BSISoundOutputModel* pOutputModel;
    const BSIAudioEffectChain* pEffectChain;
    uint64_t uiLastPositionSetTime;
    unsigned int uiSoundID;
};

struct CrossfadeEntry
{
    unsigned int Key;
    BSTSmartPointer<CategoryChangeCrossfade> Value;
    CrossfadeEntry* pNext;
};

// Stands in for BSTHashMap<unsigned int, BSTSmartPointer<CategoryChangeCrossfade>> (no shared header).
struct CrossfadeMap
{
    unsigned int uiUnknown00;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    CrossfadeEntry* pTerminator;
    uint64_t uiUnknown18;
    CrossfadeEntry* pTable;

    bool GetAt(unsigned int uiKey, unsigned int uiHash, BSTSmartPointer<CategoryChangeCrossfade>& arValue) const
    {
        const CrossfadeEntry* pFound = 0;
        if (pTable) {
            const CrossfadeEntry* pEntry = &pTable[uiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->Key == uiKey) {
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
};
extern CrossfadeMap DAT_143841b28;

class BSAudioManager
{
public:
    bool CategoryAttenOverride(const BSGameSound& arSound, unsigned short& arusAttenuation);
};

// src: PC_PDB_2019 0x141acb9f0
bool BSAudioManager::CategoryAttenOverride(const BSGameSound& arSound, unsigned short& arusAttenuation)
{
    unsigned int uiSoundID = arSound.uiSoundID;
    BSTSmartPointer<CategoryChangeCrossfade> spCrossfade;
    unsigned int uiHash;
    BSCRC32::GenerateCRC(uiHash, uiSoundID, 0);
    if (DAT_143841b28.GetAt(uiSoundID, uiHash, spCrossfade)) {
        arusAttenuation = CategoryChangeCrossfade_GetCurrentAttenuation(spCrossfade.pPtr);
        return true;
    }
    return false;
}
}   // namespace f4m_141acb9f0

// @f4 0x141acbd90
// BSAudioManager::FadeVolume   bsaudiomanager.cpp:1574
namespace f4m_141acbda0 {
extern BSSpinLock DAT_145b0d300;
enum MEM_CONTEXT { kAudio = 0x2e };
extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext {
public:
    AutoMemContext(MEM_CONTEXT context, bool, const char*, int) : previousContext(etMemContextS) {
        etMemContextS = context;
    }

    ~AutoMemContext() { etMemContextS = previousContext; }

private:
    MEM_CONTEXT previousContext;
};

enum SOUND_MSG { kFadeVolume = 0xe };

class BSSoundMessage {
public:
    NiPoint3 position;
    int64_t value;
    void* data;
    NiAVObject* object;
    BSSoundMessage* next;
    BSSoundMessage* previous;
    unsigned int soundID;
    SOUND_MSG type;
};

class SoundMessageList {
public:
    void AddTail(BSSoundMessage* message);
};

class SoundMessageStack {
public:
    BSSoundMessage* Pop();
};

class BSAudioManager {
public:
    void FadeVolume(unsigned int soundID, float volume, unsigned short delay, unsigned short fadeIn,
                    unsigned short fadeOut);

protected:
    BSSoundMessage* AcquireMessage(SOUND_MSG type, unsigned int soundID, int64_t value, void* data,
                                   NiAVObject* object, const NiPoint3& position) {
        BSSoundMessage* message;
        {
            AutoMemContext context(kAudio, false, 0, 0);
            BSAutoLock<BSSpinLock> lock(DAT_145b0d300);
            message = freeMessages->Pop();
        }
        if (message) {
            message->data = data;
            int64_t& messageValue = message->value;
            messageValue = value;
            message->object = object;
            if (object) {
                object->IncRefCount();
            }
            message->next = 0;
            message->previous = 0;
            message->soundID = soundID;
            message->type = static_cast<SOUND_MSG>(type & 0x7fffffff);
            float& x = message->position.x;
            float& y = message->position.y;
            float& z = message->position.z;
            x = position.x;
            y = position.y;
            z = position.z;
        }
        return message;
    }

private:
    int activeQueue;
    SoundMessageList* queues[2];
    SoundMessageStack* freeMessages;
    unsigned char reserved[0x1ec];
    unsigned char state;
};

// src: PC_PDB_2019 0x141acbda0
void BSAudioManager::FadeVolume(unsigned int soundID, float volume, unsigned short delay, unsigned short fadeIn,
                                unsigned short fadeOut) {
    volume = volume > 1.0f ? 1.0f : (volume >= 0.0f ? volume : 0.0f);
    NiPoint3 position;
    position.x = volume;
    position.y = static_cast<float>(fadeIn);
    position.z = static_cast<float>(fadeOut);
    if (state & 1) {
        BSAutoLock<BSSpinLock> lock(DAT_145b0d300);
        queues[activeQueue]->AddTail(AcquireMessage(kFadeVolume, soundID, delay, 0, 0, position));
    }
}
}   // namespace f4m_141acbda0

// @f4 0x141acc090
// BSAudioManager::SetFrequency   bsaudiomanager.cpp:1505
namespace f4m_141acc0a0 {
class NiAVObject;
class BSSoundMessage;
enum SOUND_MSG { SOUND_MSG_DUMMY };

extern NiPoint3 NiPoint3_ZERO;      // NiPoint3::ZERO
extern float DAT_142c54438;     // 1000.0f
extern BSSpinLock DAT_145b0d300;    // MessageSpinLock

class SoundMessageList
{
public:
    void AddTail(BSSoundMessage* apMessage);
};

class BSAudioManager
{
public:
    void SetFrequency(unsigned int auiSoundID, float afNewFrequency);
protected:
    BSSoundMessage* AcquireMessage(SOUND_MSG aeType, unsigned int auiSoundID, __int64 aiData, void* apData, NiAVObject* apObject, const NiPoint3& arLocation);

public:
    int iMessageListIndex;
    int iMessageProcessingListIndex;
    SoundMessageList* pMessages[16];
    char pad88[0x20c - 0x88];
    unsigned int uiStateFlags;
};

// src: PC_PDB_2019 0x141acc0a0
void BSAudioManager::SetFrequency(unsigned int auiSoundID, float afNewFrequency)
{
    if (uiStateFlags & 1)
    {
        BSAutoLock<BSSpinLock> lock(DAT_145b0d300);
        afNewFrequency *= DAT_142c54438;
        BSSoundMessage* msg = AcquireMessage((SOUND_MSG)15, auiSoundID, (int)afNewFrequency, 0, 0, NiPoint3_ZERO);
        pMessages[iMessageListIndex]->AddTail(msg);
    }
}
}   // namespace f4m_141acc0a0

// @f4 0x141acc9f0
// BSAudioManager::SetAtListener   bsaudiomanager.cpp:1634
namespace f4m_141acca00 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

inline void UnlockSpinLock(BSSpinLock* lock) {
    uint32_t count = lock->lockCount;
    uint32_t newCount = count - 1;
    if (newCount == 0) {
        lock->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock->lockCount, newCount, count);
    } else {
        _InterlockedDecrement((long*)&lock->lockCount);
    }
}

// Holds a spin lock for a scope.  src: modding community (BSAutoLock)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock* lock) : lock(lock) {
        if (lock) {
            BSSpinLock_Lock(lock, 0);
        }
    }
    ~BSAutoLock() {
        if (lock) {
            UnlockSpinLock(lock);
        }
    }

    BSSpinLock* lock;
};

struct LockGuard {
    __forceinline explicit LockGuard(BSSpinLock* lock) : lock(lock) {
        BSSpinLock_Lock(lock, 0);
    }
    __forceinline ~LockGuard() {
        if (lock) {
            UnlockSpinLock(lock);
        }
    }

    BSSpinLock* lock;
};

extern BSSpinLock DAT_145b0d300;
extern uint8_t NiPoint3_ZERO[];

struct MessageQueue;
void SoundMessageList_AddTail(MessageQueue* queue, void* message);

struct AudioSystem {
    void* BSAudioManager_AcquireMessage(uint32_t type, uint32_t id, uint32_t flag, void* a, void* b, void* context);
    void BSAudioManager_SetAtListener(uint32_t id, bool flag);

    int32_t current;
    uint32_t pad04;
    MessageQueue* queues[0x40];
    uint32_t unk208;
    uint32_t flags;
};

// Posts message 0x26 for the id when the system is running.
void AudioSystem::BSAudioManager_SetAtListener(uint32_t id, bool flag) {
    if (flags & 1) {
        LockGuard guard(&DAT_145b0d300);
        void* message = BSAudioManager_AcquireMessage(0x26, id, flag, 0, 0, NiPoint3_ZERO);
        SoundMessageList_AddTail(queues[current], message);
    }
}
}   // namespace f4m_141acca00

// @f4 0x141accc30
// BSAudioManager::CloneSound   bsaudiomanager.cpp:1821
namespace f4m_141accc40 {
class NiAVObject;
enum SOUND_MSG {};
struct RenderCommand {};
class BSSoundMessage : public RenderCommand {};

class RenderCommandList {
public:
    void PushBack(RenderCommand* a_command);
};

extern BSSpinLock DAT_145b0d300;
extern NiPoint3 NiPoint3_ZERO;

class BSAudioManager {
public:
    void CloneSound(unsigned int auiSourceID, unsigned int auiDestID);

protected:
    BSSoundMessage* AcquireMessage(SOUND_MSG a_type, uint32_t a_id, int64_t a_value, void* a_data, NiAVObject* a_object, const NiPoint3& a_position);

public:
    int32_t current;                    // +0x00
    uint32_t unk04;
    RenderCommandList* lists[0x40];     // +0x08
    uint32_t unk208;
    uint32_t flags;                     // +0x20c
};

// src: PC_PDB_2019 0x141accc40
// When the manager is running: queues a clone message (type 0x30) from the source sound to the destination.
void BSAudioManager::CloneSound(unsigned int auiSourceID, unsigned int auiDestID)
{
    if (flags & 1) {
        BSAutoLock<BSSpinLock> guard(DAT_145b0d300);
        BSSoundMessage* message = AcquireMessage(static_cast<SOUND_MSG>(0x30), auiSourceID, auiDestID, 0, 0, NiPoint3_ZERO);
        lists[current]->PushBack(message);
    }
}
}   // namespace f4m_141accc40

// @f4 0x141acd1d0
// BSAudioManager::Precache   bsaudiomanager.cpp:2015
namespace f4m_141acd1e0 {
extern __declspec(thread) uint32_t etMemContextS;

// Switches the thread's memory context for the lifetime of the scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }

    uint32_t saved;
};

class BSISoundDescriptor
{
public:
    struct ExtraResolutionData;
};

struct BSAudioCallbacks
{
    void* pCallback00;
    bool (*pGetSoundDescriptor)(const char* apName, BSISoundDescriptor** appDescriptor);
    void* pCallback10;
};

class BSAudioManager
{
public:
    void Precache(const char* apToCache, float afDistance, unsigned int auiFlags);
    void PrecacheDescriptor(const BSISoundDescriptor& arDescriptor, float afDistance, unsigned int auiFlags, BSISoundDescriptor::ExtraResolutionData* apExtraData);

    uint8_t unk000[0x220];
    BSAudioCallbacks AudioCallbacks;
};

// src: PC_PDB_2019 0x141acd1e0
void BSAudioManager::Precache(const char* apToCache, float afDistance, unsigned int auiFlags)
{
    MemoryContextScope scope(0x2f);
    BSISoundDescriptor* pdescriptor = 0;
    if (AudioCallbacks.pGetSoundDescriptor && AudioCallbacks.pGetSoundDescriptor(apToCache, &pdescriptor) && pdescriptor)
    {
        PrecacheDescriptor(*pdescriptor, afDistance, auiFlags, 0);
    }
}
}   // namespace f4m_141acd1e0

// @f4 0x141acdef0
// BSAudioManager::ProcessMessages   bsaudiomanager.cpp:2066
namespace f4m_141acdf00 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

class BSSafeSleep {
  unsigned uiCounter;

public:
  BSSafeSleep() : uiCounter(0) {}
  void Sleep() {
    if (uiCounter < 10000) {
      ++uiCounter;
      ::Sleep(0);
    } else {
      ::Sleep(1);
    }
  }
};

class BSSoundMessage;
enum PROCESS_AUDIO_MESSAGE_RESULT { RecycleMessage, KeepMessage, StopProcessing };
class SoundMessageList {
public:
  BSSoundMessage *pHead, *pTail;
  SoundMessageList() : pHead(0), pTail(0) {}
  ~SoundMessageList();
  bool IsEmpty() const;
  BSSoundMessage *RemoveHead();
  void SwapContents(SoundMessageList &);
};
class SoundMessageStack {
public:
  void Push(BSSoundMessage *&);
  BSSoundMessage *Pop();
};
class BSGameSound {
public:
  char playbackState[0xa4];
  float fCurrentVolume;
  void SetVolume(float);
};
class BSAudioManager {
public:
  int iMessageListIndex, iMessageProcessingListIndex;
  SoundMessageList *pMessages[2];
  SoundMessageStack *pFreeMessages, *pGarbageMessages;

protected:
  void ProcessMessages();
  PROCESS_AUDIO_MESSAGE_RESULT ProcessMessage(BSSoundMessage *);
  void FreeMessage(BSSoundMessage *);
};
// The drained local list still has a cleanup call at scope exit.
extern void SoundMessageList_dtor(SoundMessageList *);
inline SoundMessageList::~SoundMessageList() { SoundMessageList_dtor(this); }
extern SoundMessageList DAT_145b0d238;
extern BSSpinLock DAT_145b0d300;
enum MEM_CONTEXT { MC_AUDIO = 47 };
extern __declspec(thread) MEM_CONTEXT etMemContextS;
extern unsigned DAT_145b0d490;
extern uint64_t uilastUpdateTime;

struct SoundNode {
  BSGameSound *entries[6];
  SoundNode *children[7];
  unsigned count;
};
class ScrapHeap;
struct BSTObjectArenaScrapAllocBase {
  ScrapHeap *pScrapHeap;
};
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {
  void *Allocate(unsigned) const;
};
struct SoundSet : BSTObjectArenaScrapAlloc {
  unsigned size, capacity;
  SoundNode *root;
  void *arena;
};
struct FadeTable;
struct UpdateFade {
  BSAudioManager *manager;
  uint64_t *elapsed;
};
struct UpdateCategory {
  uint64_t *elapsed;
  BSAudioManager *manager;
  SoundSet *sounds;
};
struct RefreshSoundVolume {};
struct RefreshEach {
  const RefreshSoundVolume *functor;
};
extern FadeTable DAT_143841ac8, DAT_143841af8, DAT_143841b28;
// Each fade table receives a callback with references to its update state.
extern void BSTScatterTableBase_ConditionalRemoveImpl(FadeTable *, const UpdateFade &);
// The arena initializes its heap before the root allocation.
extern void BSTObjectArenaScrapAllocBase_ctor(BSTObjectArenaScrapAllocBase *);
extern void BSTScatterTableBase_ConditionalRemoveImpl_2(FadeTable *, const UpdateCategory &);
extern void BSTScatterTableBase_ConditionalRemoveImpl_3(FadeTable *, const UpdateCategory &);
// The child visitor returns one to continue.
extern int BSTBTreePolicy_IterateNode(const SoundNode *, const RefreshEach &);
// Both traversal exits destroy the same set.
extern void BSTBTreePolicy_dtor(SoundSet *);

class AutoMemContext {
public:
  MEM_CONTEXT iOldMemContext;
  AutoMemContext(MEM_CONTEXT memContext, bool overridable = true, const char *apFile = 0,
                 int aiLine = 0) {
    Enter(memContext, overridable, apFile, aiLine);
  }
  void Enter(MEM_CONTEXT memContext, bool, const char *, int) {
    iOldMemContext = etMemContextS;
    etMemContextS = memContext;
  }
  ~AutoMemContext() { Leave(); }
  void Leave() { etMemContextS = iOldMemContext; }
};
// src: PC_PDB_2019 0x141acdf00
void BSAudioManager::ProcessMessages() {
  AutoMemContext context(MC_AUDIO);
  bool stop = false;
  BSSoundMessage *pmsg = 0;
  SoundMessageList *messages = pMessages[iMessageProcessingListIndex];
  if (DAT_145b0d238.pHead || DAT_145b0d238.pTail) {
    SoundMessageList localDeferredMessages;
    DAT_145b0d238.SwapContents(localDeferredMessages);
    while (localDeferredMessages.pHead || localDeferredMessages.pTail) {
      pmsg = localDeferredMessages.RemoveHead();
      if (ProcessMessage(pmsg) == RecycleMessage)
        pGarbageMessages->Push(pmsg);
    }
  }
  if (messages) {
    while (!messages->IsEmpty() && !stop) {
      pmsg = messages->RemoveHead();
      PROCESS_AUDIO_MESSAGE_RESULT result = ProcessMessage(pmsg);
      stop = result == StopProcessing;
      if (result == RecycleMessage)
        pGarbageMessages->Push(pmsg);
    }
    if (!stop) {
      unsigned thread = GetCurrentThreadId();
      if (DAT_145b0d300.owningThread == thread) {
        _InterlockedIncrement((long *)&DAT_145b0d300.lockCount);
      } else {
        BSSafeSleep waiter;
        while (_InterlockedCompareExchange((long *)&DAT_145b0d300.lockCount, 1, 0)) {
          waiter.Sleep();
        }
        DAT_145b0d300.owningThread = thread;
        _mm_mfence();
      }
      iMessageListIndex = (iMessageListIndex - 1) & 1;
      iMessageProcessingListIndex = (iMessageListIndex - 1) & 1;
      DAT_145b0d300.Unlock();
      while ((pmsg = pGarbageMessages->Pop()) != 0)
        FreeMessage(pmsg);
    }
  }
  if (!(DAT_145b0d490 & 1)) {
    DAT_145b0d490 |= 1;
    uilastUpdateTime = GetTickCount64();
  }
  uint64_t now = GetTickCount64();
  uint64_t uideltaMS = now - uilastUpdateTime;
  uilastUpdateTime = now;
  UpdateFade fade = {this, &uideltaMS};
  BSTScatterTableBase_ConditionalRemoveImpl(&DAT_143841ac8, fade);
  SoundSet soundsToTouch;
  BSTObjectArenaScrapAllocBase_ctor(&soundsToTouch);
  soundsToTouch.size = 0;
  soundsToTouch.capacity = 6;
  soundsToTouch.root = 0;
  soundsToTouch.arena = 0;
  SoundNode *node = static_cast<SoundNode *>(soundsToTouch.Allocate(128));
  node->count = 0;
  node->children[0] = 0;
  soundsToTouch.root = node;
  UpdateCategory category = {&uideltaMS, this, &soundsToTouch};
  BSTScatterTableBase_ConditionalRemoveImpl_2(&DAT_143841af8, category);
  UpdateCategory sound = {&uideltaMS, this, &soundsToTouch};
  BSTScatterTableBase_ConditionalRemoveImpl_3(&DAT_143841b28, sound);
  const RefreshSoundVolume refresh = {};
  RefreshEach visitor = {&refresh};
  node = soundsToTouch.root;
  if (node && node->count) {
    unsigned remaining = node->count;
    BSGameSound **entry = node->entries;
    SoundNode **child = node->children;
    do {
      if (*child && BSTBTreePolicy_IterateNode(*child, visitor) != 1)
        goto finishedRefresh; // A stopped visitor skips the last child but still releases the tree.
      (*entry)->SetVolume((*entry)->fCurrentVolume);
      ++entry;
      ++child;
    } while (--remaining);
    if (*child)
      BSTBTreePolicy_IterateNode(*child, visitor);
  }
finishedRefresh:
  BSTBTreePolicy_dtor(&soundsToTouch);
}
}   // namespace f4m_141acdf00

// @f4 0x141ad0b10
// BSAudioManager::ProcessSoundUpdates   bsaudiomanager.cpp:2234
namespace f4m_141ad0b20 {
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContextScope {
  unsigned previous;
  MemoryContextScope() : previous(etMemContextS) { etMemContextS = 0x2f; }
  ~MemoryContextScope() { etMemContextS = previous; }
};
class BSTObjectArenaScrapAllocBase {
  void *scrapHeap;

public:
  BSTObjectArenaScrapAllocBase();
};
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {};

template <class T, class Alloc, unsigned N> class BSTObjectArena : public Alloc {
public:
  struct Page {
    T values[N];
    Page *next;
  };
  Page *head, **next, *tail, *free;
  T *endValue, *firstValue;
  unsigned size;
  BSTObjectArena() : head(0), next(&head), tail(0), free(0), endValue(0), firstValue(0), size(0) {}
  ~BSTObjectArena() throw();
  void Add(const T &value) {
    T *entry = static_cast<T *>(Reserve());
    if (entry)
      *entry = value;
  }

private:
  void *Reserve() throw();

public:
  struct Iterator {
    T *value;
    Page *page;
    Iterator(T *v, Page *p) : value(v), page(p) {}
    void advance() {
      ++value;
      if (value >= page->values + N) {
        page = page->next;
        if (page)
          value = page->values;
      }
    }
  };
  Iterator end() const {
    T *v = endValue;
    if (tail && v >= tail->values + N && tail->next)
      v = tail->next->values;
    return Iterator(v, 0);
  }
  Iterator begin() const {
    return firstValue == endValue ? end() : Iterator(head ? firstValue : 0, head);
  }
};

class BSAudioDataSrcBase {
public:
  virtual ~BSAudioDataSrcBase();
  virtual unsigned GetStorageSize() const;
  virtual unsigned GetDurationMS() const;
  unsigned state, flags;
};
class BSGameSound {
public:
  virtual void OutputModelChangedImpl();
  virtual ~BSGameSound();
  virtual bool IsSeeking() const;
  virtual unsigned GetCurrentPlaybackPosition() const;
  virtual bool PriorityTest(BSGameSound *) const;
  virtual bool SyncOpen();
  virtual bool StartAsyncOpen();
  virtual bool TestAsyncOpenReady();
  virtual bool FinishAsyncOpen();
  char playbackState[0x60];
  BSAudioDataSrcBase *spSource;
  char categoryAndOutput[0x20];
  unsigned uiSoundID, uiSoundTypeFlags, uiStateFlags;
  char fadeState[8];
  float fCurrentVolume;
  char attenuationState[0x14];
  unsigned char ucFreqBase;
  unsigned GetDurationMS() const {
    return spSource && (spSource->flags & 0x3000000) ? spSource->GetDurationMS() : 0;
  }
  bool flagClear(unsigned n) const { return ((~(uiStateFlags >> n)) & 1) != 0; }
  bool HasFlag(unsigned bit) const { return (uiStateFlags >> bit) & 1; }
};
struct BSSoundInfo {
  BSSoundInfo *next;
  unsigned __int64 durationMS;
  float baseFrequency, currentVolume;
  unsigned soundKey, typeFlags, playbackPosition;
  bool looping, paused;
  void update(unsigned position, unsigned soundID, float pitch, float level, unsigned type,
              unsigned duration, bool loopValue, bool pauseValue) {
    typeFlags = type;
    soundKey = soundID;
    baseFrequency = pitch;
    currentVolume = level;
    durationMS = duration;
    playbackPosition = position;
    looping = loopValue;
    paused = pauseValue;
  }
};
struct AudioSystem {
  virtual void Slot0();
  virtual void Slot1();
  virtual void Slot2();
  virtual void Slot3();
  virtual void Slot4();
  virtual void Slot5();
  virtual void Slot6();
  virtual void Slot7();
  virtual void Update();
  void *listener;
};
extern AudioSystem *DAT_145b0d210;
struct SoundInfoPool {
  BSSoundInfo *head;
  void put(BSSoundInfo *p) {
    p->soundKey = 0;
    p->next = head;
    head = p;
  }
};
extern SoundInfoPool *DAT_145b0d200;
class BSReadWriteLock {
public:
  unsigned state[2];
  void LockForWrite() throw();
  void UnlockWrite() throw();
};
extern BSReadWriteLock DAT_145b0d280;
extern void BSCRC32_GenerateCRC(unsigned &, unsigned, unsigned) throw();
template <class T> struct SoundTable {
  struct Entry {
    unsigned key;
    T value;
    Entry *next;
  };
  void *allocator;
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocation;
  Entry *entries;
  Entry *end() const { return entries ? entries + capacity : 0; }
  struct Iterator {
    Entry *current;
    Entry *limit;
    ~Iterator() {}
    bool operator!=(const Iterator &other) const { return current != other.current; }
    static bool empty(Entry *p, Entry *lim) { return p < lim && !p->next; }
    void operator++() {
      do {
        ++current;
      } while (empty(current, limit));
    }
  };
  Iterator begin() const {
    Iterator it = {0, 0};
    if (entries) {
      it.current = entries;
      it.limit = entries + capacity;
      while (Iterator::empty(it.current, it.limit))
        ++it.current;
    }
    return it;
  }
  Iterator finish() const {
    Entry *last = end();
    Iterator it = {last, last};
    return it;
  }
  __forceinline bool find(unsigned key, Entry *&found) const {
    unsigned hash;
    BSCRC32_GenerateCRC(hash, key, 0);
    found = 0;
    if (entries) {
      Entry *entry = &entries[hash & (capacity - 1)];
      if (entry && entry->next) {
        do {
          if (entry->key == key) {
            found = entry;
            break;
          }
          entry = entry->next;
        } while (entry && entry != sentinel);
      }
    }
    return found != 0;
  }
  __forceinline bool get(unsigned key, T &value) const {
    Entry *entry;
    bool found = find(key, entry);
    if (found)
      value = entry->value;
    return found;
  }
  __forceinline T remove(unsigned key) {
    unsigned hash;
    BSCRC32_GenerateCRC(hash, key, 0);
    if (!entries)
      return 0;
    Entry *e = &entries[hash & (capacity - 1)];
    if (!e->next)
      return 0;
    Entry *previous = 0;
    do {
      if (e->key == key) {
        T value = e->value;
        Entry *next = e->next;
        if (next == sentinel) {
          if (previous)
            previous->next = sentinel;
          e->next = 0;
        } else {
          e->next = 0;
          memcpy_s(e, sizeof(*e), next, sizeof(*next));
          next->next = 0;
        }
        ++freeCount;
        return value;
      }
      previous = e;
      e = e->next;
    } while (e != sentinel);
    return 0;
  }
};
class BSAudioManager {
public:
  char messageLists[0x28];
  SoundTable<BSGameSound *> SoundMap;
  SoundTable<BSSoundInfo *> SoundStateMap;
  struct {
    void *allocator;
    char buckets[40];
  } MovingRefrMap;

protected:
  bool UpdateSound(BSGameSound &) throw();
  void DeleteSound(unsigned) throw();
  void UpdateMultisounds() throw();
  void ProcessSoundUpdates();
};
extern void BSTScatterTableBase_ConditionalRemoveImpl_4(void *, BSAudioManager **) throw();
typedef BSTObjectArena<unsigned, BSTObjectArenaScrapAlloc, 32> KeyArena;
typedef BSTObjectArena<BSGameSound *, BSTObjectArenaScrapAlloc, 32> UpdateArena;

// src: PC_PDB_2019 0x141ad0b20
void BSAudioManager::ProcessSoundUpdates() {
  MemoryContextScope context;
  KeyArena forDeletionA;
  UpdateArena forStateUpdateA;
  typedef SoundTable<BSGameSound *>::Iterator SoundIter;
  for (SoundIter cur = SoundMap.begin(), end = SoundMap.finish(); cur != end; ++cur) {
    SoundTable<BSGameSound *>::Entry *it = cur.current;
    BSGameSound *sound = it->value;
    unsigned key = it->key;
    bool update = sound->flagClear(0);
    if (!update && sound->HasFlag(1) && sound->TestAsyncOpenReady() && sound->FinishAsyncOpen()) {
      if (sound->spSource && (sound->spSource->flags & 0x3000000))
        sound->spSource->GetStorageSize();
      update = true;
    }
    if (!update)
      continue;
    if (UpdateSound(*sound)) {
      forStateUpdateA.Add(sound);
    } else {
      forDeletionA.Add(key);
    }
  }
  DAT_145b0d280.LockForWrite();
  for (UpdateArena::Iterator i = forStateUpdateA.begin(), e = forStateUpdateA.end();
       i.value != e.value; i.advance()) {
    BSSoundInfo *info;
    if (SoundStateMap.get((*i.value)->uiSoundID, info)) {
      BSGameSound *&sound = *i.value;
      info->update(sound->GetCurrentPlaybackPosition(), sound->uiSoundID, sound->ucFreqBase * 0.01f,
                   sound->fCurrentVolume, sound->uiSoundTypeFlags, sound->GetDurationMS(),
                   sound->HasFlag(7), sound->HasFlag(9));
    }
  }
  DAT_145b0d280.UnlockWrite();
  DAT_145b0d210->Update();
  if (forDeletionA.size) {
    for (KeyArena::Iterator i = forDeletionA.begin(), e = forDeletionA.end(); i.value != e.value;
         i.advance())
      DeleteSound(*i.value);
    DAT_145b0d280.LockForWrite();
    for (KeyArena::Iterator i = forDeletionA.begin(), e = forDeletionA.end(); i.value != e.value;
         i.advance()) {
      BSSoundInfo *removed = SoundStateMap.remove(*i.value);
      if (removed) {
        DAT_145b0d200->put(removed);
      }
    }
    DAT_145b0d280.UnlockWrite();
  }
  {
    MemoryContextScope nested;
    if (DAT_145b0d210->listener) {
      BSAudioManager *manager = this;
      BSTScatterTableBase_ConditionalRemoveImpl_4(MovingRefrMap.buckets, &manager);
    }
  }
  UpdateMultisounds();
}
}   // namespace f4m_141ad0b20

// @f4 0x141ad1ea0
// BSAudioManager::GetFreeMessage   bsaudiomanager.cpp:1397
namespace f4m_141ad1eb0 {
extern __declspec(thread) uint32_t etMemContextS;

struct MemoryContextScope_141ad1eb0 {
    explicit MemoryContextScope_141ad1eb0(uint32_t a_context) : saved(etMemContextS) { etMemContextS = a_context; }
    ~MemoryContextScope_141ad1eb0() { etMemContextS = saved; }
    uint32_t saved;
};

class BSSoundMessage {
public:
    const BSSoundMessage& operator=(const BSSoundMessage& a_other);
};

class SoundMessageStack {
public:
    BSSoundMessage* Pop();
};

class BSAudioManager {
protected:
    BSSoundMessage* GetFreeMessage(BSSoundMessage* apInitializer);

public:
    uint8_t unk00[0x18];
    SoundMessageStack* stack;   // +0x18
};

extern BSSpinLock DAT_145b0d300;

// src: PC_PDB_2019 0x141ad1eb0
// Takes a free message off the stack under the global lock (memory context 0x2e) and copies the initializer into it.
BSSoundMessage* BSAudioManager::GetFreeMessage(BSSoundMessage* apInitializer)
{
    MemoryContextScope_141ad1eb0 context(0x2e);
    BSAutoLock<BSSpinLock> guard(DAT_145b0d300);
    BSSoundMessage* message = stack->Pop();
    if (apInitializer) {
        *message = *apInitializer;
    }
    return message;
}
}   // namespace f4m_141ad1eb0

// @f4 0x141ad2070
// BSAudioManager::AcquireMessage   bsaudiomanager.cpp:1444
namespace f4m_141ad2080 {
enum SOUND_MSG
{
    SOUND_MSG_NONE = 0
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

class NiAVObject : public NiRefObject
{
};

class BSSoundMessage
{
public:
    union
    {
        float vector3[3];
        unsigned short curve[5];
    };
    int64_t iData;
    void* pData;
    NiPointer<NiAVObject> spData;
    BSSoundMessage* pNext;
    BSSoundMessage* pPrev;
    unsigned int uiID;
    unsigned int uiMessage : 31;
    unsigned int bitForwarded : 1;
};

class SoundMessageList;

class SoundMessageStack
{
public:
    BSSoundMessage* Pop();
};

class BSAudioManager
{
protected:
    BSSoundMessage* AcquireMessage(
        SOUND_MSG aMsg,
        unsigned int aID,
        __int64 aIntData,
        void* apPointerData,
        NiAVObject* apAVObjData,
        const NiPoint3& arVector);

    int iMessageListIndex;
    int iMessageProcessingListIndex;
    SoundMessageList* pMessages[2];
    SoundMessageStack* pFreeMessages;
    SoundMessageStack* pGarbageMessages;
};

extern BSSpinLock DAT_145b0d300;
extern __declspec(thread) unsigned int etMemContextS;

struct AutoMemContext
{
    unsigned int uiPrev;

    explicit AutoMemContext(unsigned int auiContext) : uiPrev(etMemContextS)
    {
        etMemContextS = auiContext;
    }

    ~AutoMemContext()
    {
        etMemContextS = uiPrev;
    }
};

// src: PC_PDB_2019 0x141ad2080
BSSoundMessage* BSAudioManager::AcquireMessage(
    SOUND_MSG aMsg,
    unsigned int aID,
    __int64 aIntData,
    void* apPointerData,
    NiAVObject* apAVObjData,
    const NiPoint3& arVector)
{
    BSSoundMessage* pMsg;
    {
        AutoMemContext ctx(0x2e);
        BSAutoLock<BSSpinLock> lock(DAT_145b0d300);
        pMsg = pFreeMessages->Pop();
    }

    if (pMsg)
    {
        pMsg->iData = aIntData;
        pMsg->pData = apPointerData;
        pMsg->spData.m_pObject = apAVObjData;
        if (apAVObjData)
        {
            apAVObjData->IncRefCount();
        }
        pMsg->pNext = 0;
        pMsg->pPrev = 0;
        pMsg->uiID = aID;
        pMsg->uiMessage = static_cast<unsigned int>(aMsg);
        pMsg->bitForwarded = 0;
        pMsg->vector3[0] = arVector.x;
        pMsg->vector3[1] = arVector.y;
        pMsg->vector3[2] = arVector.z;
    }

    return pMsg;
}
}   // namespace f4m_141ad2080

// @f4 0x141ad2220
// BSAudioManager::StopAudioThread   bsaudiomanager.cpp:1359
namespace f4m_141ad2230 {
class NiPoint3 {
public:
    NiPoint3& operator=(const NiPoint3& point)
    {
        x = point.x;
        y = point.y;
        z = point.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

extern const NiPoint3 NiPoint3_ZERO;
extern BSSpinLock DAT_145b0d300;
extern __declspec(thread) unsigned int etMemContextS;

class MemoryContext {
public:
    explicit MemoryContext(unsigned int context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContext() { etMemContextS = previous; }

private:
    unsigned int previous;
};

class NiAVObject;
template <class T>
class NiPointer {
public:
    NiPointer() : object(nullptr) {}
    ~NiPointer();

private:
    T* object;
};

enum SOUND_MSG { kStopAudioThread = 2 };

class BSSoundMessage {
public:
    BSSoundMessage(SOUND_MSG type, const NiPoint3& position)
        : iData(0), pData(nullptr), spData(), pNext(nullptr), pPrev(nullptr), uiID(0), uiMessage(type), bitForwarded(0)
    {
        vector3 = position;
    }

private:
    NiPoint3 vector3;
    __int64 iData;
    void* pData;
    NiPointer<NiAVObject> spData;
    BSSoundMessage* pNext;
    BSSoundMessage* pPrev;
    unsigned int uiID;
    unsigned int uiMessage : 31;
    unsigned int bitForwarded : 1;
};

class SoundMessageList {
public:
    void AddTail(BSSoundMessage* message);
};

class SoundMessageStack {
public:
    BSSoundMessage* Pop();
};

class BSThread {
public:
    virtual ~BSThread();
    virtual unsigned int ThreadProc();
    void Close();

private:
    CRITICAL_SECTION criticalSection;
    HANDLE thread;
    HANDLE creatorThread;
    DWORD threadID;
    DWORD creatorThreadID;
    bool initialized;
};

class BSAudioManagerThread : public BSThread {
public:
    void Signal()
    {
        if (hasSemaphore)
            ReleaseSemaphore(semaphore, 1, nullptr);
    }

    HANDLE semaphore;
    HANDLE handle;
    bool threadStateFlag;
    bool hasSemaphore;
};

class BSAudioManager {
protected:
    void StopAudioThread();

    int writeQueue;
    SoundMessageList* messages[2];
    SoundMessageStack* freeMessages;
    unsigned char managerState[0x180];
    BSAudioManagerThread* audioThread;
};

// src: PC_PDB_2019 0x141ad2230
void BSAudioManager::StopAudioThread()
{
    if (!audioThread)
        return;

    audioThread->Signal();
    {
        BSAutoLock<BSSpinLock> queueLock(DAT_145b0d300);
        BSSoundMessage* message;
        {
            MemoryContext memoryContext(0x2e);
            BSAutoLock<BSSpinLock> messageLock(DAT_145b0d300);
            message = freeMessages->Pop();
        }
        if (message)
            new (message) BSSoundMessage(kStopAudioThread, NiPoint3_ZERO);
        messages[writeQueue]->AddTail(message);
    }
    WaitForSingleObject(audioThread->handle, INFINITE);
    audioThread->Close();
}
}   // namespace f4m_141ad2230

// @f4 0x141ad2d40
// BSAudioManager::ClearCache   bsaudiomanager.cpp:1975
namespace f4m_141ad2d50 {
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(etMemContextS))
    {
        etMemContextS = eContext;
    }
    ~AutoMemContext() { etMemContextS = eOldContext; }

    MEM_CONTEXT eOldContext;
};
extern char DAT_1438cc980[];          // cbuffer
extern unsigned int DAT_1438cce00;    // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void Deallocate(void* pBlock, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

class BSGameSound;
class BSMultisound;
class BSSoundInfo;
class BSISoundOutputModel;
class NiAVObject;
class NiPoint3;
template <class T> class NiPointer;
class SoundMessageList;
class SoundMessageStack;
namespace BSResource { struct ID; }

class BSAudio
{
public:
    virtual ~BSAudio();
    virtual bool UnknownVirtual08() = 0;
    virtual void UnknownVirtual10() = 0;
    virtual BSGameSound* UnknownVirtual18(const BSResource::ID& arID) = 0;
    virtual void UnknownVirtual20(BSGameSound* apSound) = 0;
};

extern BSAudio* DAT_145b0d210;  // _tPlatformInstanceS
extern BSSpinLock DAT_145b0d380;  // CacheSpinLock

template <class K, class V> struct BSTScatterTableDefaultKVStorage;
template <class K, class V, template <class, class> class S> struct BSTScatterTableEntry;
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class E> struct BSTScatterTableHeapAllocator {};
template <class K, class V, template <class, class> class S, class H, class A, unsigned int N>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<K,V,S> entry_type;
    typedef H hash_policy_type;
    typedef A allocator_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    typename Traits::entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
    typename Traits::entry_type* pTable;
};

template <class K, class V>
struct BSTDefaultScatterTable : BSTScatterTableBase<BSTScatterTableTraits<K,V,BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<K>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<K,V,BSTScatterTableDefaultKVStorage> >,8> > {};
template <class K, class V, class T> struct BSTHashMapTraits {};
template <class K, class V, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapTraits<K,V,Table<K,V> >, public Table<K,V> {};

template <class T, class A> class BSTArray : public A, public BSTArrayBase {};
template <class T, unsigned int N> class BSTSmallArray;

template <class T>
struct BSTListNode
{
    BSTListNode* pNext;
    BSTListNode* pPrev;
    T value;
};

template <class T>
struct BSTListIterator
{
    explicit BSTListIterator(BSTListNode<T>* apNode) : pNode(apNode) {}
    BSTListIterator(const BSTListIterator& arOther) : pNode(arOther.pNode) {}
    BSTListIterator& operator=(const BSTListIterator& arOther)
    {
        if (this != &arOther)
            pNode = arOther.pNode;
        return *this;
    }
    bool operator!=(BSTListIterator arOther) const { return pNode != arOther.pNode; }
    T& operator*() const { return pNode->value; }
    BSTListNode<T>* pNode;
};

class BSTListHeapAllocator
{
};

template <class T, class A>
class BSTList : public A
{
public:
    typedef BSTListIterator<T> iterator;
    iterator begin() const { return iterator(pSentinel ? pSentinel->pNext : 0); }
    iterator end() const { return iterator(pSentinel); }
    BSTListNode<T>* pSentinel;
};

class BSAudioManager
{
protected:
    void ClearCache();
    int iMessageListIndex;
    int iMessageProcessingListIndex;
    SoundMessageList* pMessages[2];
    SoundMessageStack* pFreeMessages;
    SoundMessageStack* pGarbageMessages;
    BSTHashMap<unsigned int, BSGameSound*> SoundMap;
    BSTHashMap<unsigned int, BSSoundInfo*> SoundStateMap;
    BSTHashMap<unsigned int, NiPointer<NiAVObject> > MovingRefrMap;
    BSTHashMap<const NiAVObject*, const BSISoundOutputModel*> OutputOverrideMap;
    BSTHashMap<const BSISoundOutputModel*, float> OPMFrequencyOverrideMap;
    BSTHashMap<unsigned int, BSMultisound*> MultisoundMap;
    BSTHashMap<const NiAVObject*, NiPoint3> LocationOverrideMap;
    class SyncedPlaybackManager
    {
        BSTArray<BSTSmallArray<unsigned int, 2>*, BSTArrayHeapAllocator> families;
    } SyncManager;
    BSTList<BSGameSound*, BSTListHeapAllocator> CachedSoundList;
    unsigned int uiCurrentCacheSize;
};

// src: PC_PDB_2019 0x141ad2d50
void BSAudioManager::ClearCache()
{
    AutoMemContext context(static_cast<MEM_CONTEXT>(47), false, 0, 0);
    BSAutoLock<BSSpinLock> lock(DAT_145b0d380);
    BSTListIterator<BSGameSound*> iter = CachedSoundList.begin();
    while (iter != CachedSoundList.end()) {
        BSGameSound* sound = *iter;
        BSTListNode<BSGameSound*>* node = iter.pNode;
        BSTListNode<BSGameSound*>* next = node->pNext;
        node->pPrev->pNext = next;
        node->pNext->pPrev = node->pPrev;
        node->pPrev = 0;
        node->pNext = 0;
        MemoryManager::GetSingleton().Deallocate(node, false);
        iter = BSTListIterator<BSGameSound*>(next);
        DAT_145b0d210->UnknownVirtual20(sound);
    }
    uiCurrentCacheSize = 0;
}
}   // namespace f4m_141ad2d50

// @f4 0x141ad3190
// BSAudioManager::GetForwardingList   bsaudiomanager.cpp:3760
namespace f4m_141ad31a0 {
// src: PC_PDB_2019 (class name)
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
};

// src: PC_PDB_2019 (class name)
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() { pLock->UnlockRead(); }

    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (namespace and function names)
namespace BSCRC32 {
    void GenerateCRC(unsigned int& arCRC, unsigned int auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (class name).  Reasoned layout.
class BSScrapArrayAllocator {
public:
    void Deallocate();

    void* pScrapHeap;       // 00
    void* pBuffer;          // 08
    unsigned int uiCapacity;// 10
};

// src: PC_PDB_2019 (class name)
template <class T>
class BSScrapArray : public BSScrapArrayAllocator {
public:
    void clear()
    {
        if (pBuffer) {
            Deallocate();
            uiSize = 0;
        }
    }

    unsigned int uiSize;    // 18
};

// src: PC_PDB_2019 (class and member names)
class BSMultisound {
public:
    void GetForwardingList(unsigned int auiSoundID, BSScrapArray<unsigned int>& arListToFill) const;
};

// src: PC_PDB_2019 (class name).  Reasoned layout: capacity +0x0c, end sentinel +0x18, entries +0x28.
template <class K, class V>
class BSTHashMap {
public:
    struct Entry {
        K key;          // 00
        V value;        // 08
        Entry* pNext;   // 10
    };

    Entry* Find(const K& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, akKey, 0);
        Entry* pFound = nullptr;
        if (pEntries) {
            Entry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->key == akKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool GetAt(const K& akKey, V& arValue) const
    {
        Entry* pEntry = Find(akKey);
        const bool bFound = pEntry != nullptr;
        if (bFound)
            arValue = pEntry->value;
        return bFound;
    }

    uint8_t pad00[0x0c];
    unsigned int uiCapacity;  // 0C
    uint8_t pad10[0x18 - 0x10];
    Entry* pSentinel;         // 18
    uint8_t pad20[0x28 - 0x20];
    Entry* pEntries;          // 28
};

extern BSReadWriteLock DAT_145b0d480;  // the multisound map lock

// src: PC_PDB_2019 (class and member names)
class BSAudioManager {
public:
    void GetForwardingList(unsigned int auiSoundID, BSScrapArray<unsigned int>& arListToFill) const;

    uint8_t pad000[0x118];
    BSTHashMap<unsigned int, BSMultisound*> MultisoundMap;  // 118
};

// src: PC_PDB_2019 0x141ad31a0
void BSAudioManager::GetForwardingList(unsigned int auiSoundID, BSScrapArray<unsigned int>& arListToFill) const
{
    arListToFill.clear();
    BSAutoReadLock kLock(&DAT_145b0d480);
    BSMultisound* pMultisound;
    if (MultisoundMap.GetAt(auiSoundID, pMultisound) && pMultisound) {
        pMultisound->GetForwardingList(auiSoundID, arListToFill);
    }
}
}   // namespace f4m_141ad31a0

// @f4 0x141ad3320
// BSAudioManager::UpdateMultisounds   bsaudiomanager.cpp:2365
namespace f4m_141ad3330 {
class BSTObjectArenaScrapAllocBase {
  void *scrapHeap;

public:
  BSTObjectArenaScrapAllocBase() throw();
};
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {};

template <class T, class Alloc, unsigned N>
class BSTObjectArena : private Alloc {
public:
  struct Page {
    T entries[N];
    Page *next;
  };
  Page *head;
  Page **next;
  Page *tail;
  Page *freePages;
  T *endPos;
  T *beginPos;
  unsigned size;
  BSTObjectArena()
      : head(0), next(&head), tail(0), freePages(0), endPos(0), beginPos(0),
        size(0) {}
  ~BSTObjectArena() throw();
};

class BSReadWriteLock {
public:
  void LockForRead();
  void UnlockRead();
  void LockForWrite();
  void UnlockWrite();
};
extern BSReadWriteLock DAT_145b0d480;

class BSMultisound;
class BSAudioManager;

struct MultisoundEntry {
  unsigned int key;
  BSMultisound *value;
  MultisoundEntry *next;
};

struct MultisoundMapType {
  unsigned int pad00, capacity, freeList, freeCount;
  void *sentinel;
  void *allocator;
  MultisoundEntry *entries;
};

struct MultisoundCollector {
  BSAudioManager *pManager;
  BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32> *pDeadKeys;
};
struct MultisoundRemover {
  BSAudioManager *pManager;
};
extern int lambda_1be2ce7b_op_call(MultisoundCollector *self, unsigned int key,
                         BSMultisound *value);
extern void BSTObjectArena_ForEach(
    BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32> *self,
    MultisoundRemover *arFunctor);

static inline bool IsEmptySlot(const MultisoundEntry *cur, const MultisoundEntry *end) {
  return cur < end && cur->next == 0;
}

class BSAudioManager {
public:
  void UpdateMultisounds();

  char pad00[0x120];
  MultisoundMapType MultisoundMap;
};

// src: PC_PDB_2019 0x141ad3330
void BSAudioManager::UpdateMultisounds() {
  BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32> deadKeys;
  DAT_145b0d480.LockForRead();
  MultisoundCollector collector = {this, &deadKeys};
  MultisoundEntry *pEnd = 0;
  MultisoundEntry *pEntry = 0;
  MultisoundEntry *pLast = 0;
  if (MultisoundMap.entries) {
    pEntry = MultisoundMap.entries;
    pLast = MultisoundMap.entries + MultisoundMap.capacity;
    while (IsEmptySlot(pEntry, pLast))
      ++pEntry;
  }
  if (MultisoundMap.entries)
    pEnd = MultisoundMap.entries + MultisoundMap.capacity;
  int eResult = 1;
  while (pEntry != pEnd && eResult == 1) {
    eResult = lambda_1be2ce7b_op_call(&collector, pEntry->key, pEntry->value);
    do {
      ++pEntry;
    } while (pEntry < pLast && !pEntry->next);
  }
  DAT_145b0d480.UnlockRead();
  DAT_145b0d480.LockForWrite();
  MultisoundRemover remover = {this};
  BSTObjectArena_ForEach(&deadKeys, &remover);
  DAT_145b0d480.UnlockWrite();
}
}   // namespace f4m_141ad3330

// @f4 0x141ad3790
// `anonymous namespace'::TrackPendingIO   bsaudiomanager.cpp:780
namespace f4m_141ad37a0 {
class BSTSmallArrayHeapAllocatorCore {
public:
  unsigned uiAllocSize : 31;
  unsigned uiUsingInternalBuffer : 1;
  union {
    void *heap;
    unsigned char local[sizeof(void *)];
  } Buffer;

  void Deallocate();
  void *GetBuffer() {
    return uiUsingInternalBuffer ? Buffer.local : Buffer.heap;
  }
};

template <unsigned N> class BSTSmallArrayHeapAllocator {
public:
  union {
    BSTSmallArrayHeapAllocatorCore allocator;
    unsigned char storage[N + sizeof(void *)];
  } ExtendedBuffer;

  void *GetData() { return ExtendedBuffer.allocator.GetBuffer(); }
  BSTSmallArrayHeapAllocator() {
    ExtendedBuffer.allocator.uiAllocSize = 0;
    ExtendedBuffer.allocator.uiUsingInternalBuffer = 1;
  }
};

extern void BSTSmallArrayHeapAllocatorCore_Deallocate(void *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  __forceinline T *beginN(unsigned n) {
    if (!n)
      return 0;
    return (T *)this->GetData();
  }
  __forceinline T *endN(unsigned n) {
    if (!n)
      return 0;
    return (T *)this->GetData() + n;
  }
  ~BSTArray() {
    if (this->GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
};

class BSGameSound {
public:
  unsigned char prefix[0x48];
  struct FileID {
    unsigned uiFile, uiExt, uiDir;
  } File;
  unsigned char playback[0x48];
  unsigned uiSourceID;
};

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *, const void *, unsigned,
                          unsigned) throw();
extern void BSTArray_ctor(void *, const void *) throw();
extern char DAT_142c62ea8[], DAT_142c496c8[], DAT_142c4a948[];
struct AllocatorRef {
  const void *table;
  void *allocator;
  BSTArrayBase::IAllocatorFunctor &get() {
    return *reinterpret_cast<BSTArrayBase::IAllocatorFunctor *>(this);
  }
};
namespace {
struct PendingAudioIO {
  unsigned long long key;
  unsigned handle;
  unsigned pad;
  PendingAudioIO(unsigned long long id, unsigned source)
      : key(id), handle(source) {}
  BSTArray<BSGameSound *, BSTSmallArrayHeapAllocator<32>> sounds;
};
} // namespace

class PendingIterBase {
public:
  ~PendingIterBase() {}
};

struct PendingIter : PendingIterBase {
  PendingAudioIO *ptr;
  PendingIter(PendingAudioIO *p) : ptr(p) {}
  PendingAudioIO *operator->() const { return ptr; }
  PendingIter &operator++() {
    ++ptr;
    return *this;
  }
  bool operator!=(const PendingIter &o) const { return ptr != o.ptr; }
};

struct PendingList : public BSTArrayHeapAllocator, public BSTArrayBase {
  __forceinline PendingIter begin() {
    if (!size)
      return PendingIter(0);
    return PendingIter(static_cast<PendingAudioIO *>(data));
  }
  __forceinline PendingIter end() {
    return PendingIter(!size ? 0 : static_cast<PendingAudioIO *>(data) + size);
  }
};

extern PendingList DAT_145b0d288;

// src: PC_PDB_2019 0x141ad37a0
bool TrackPendingIO(BSGameSound *apSound) {
  PendingList &list = DAT_145b0d288;
  unsigned handle = apSound->uiSourceID;
  unsigned idHigh = apSound->File.uiDir;
  unsigned idLow = apSound->File.uiFile;
  bool found = false;
  PendingIter it = list.begin();
  while (!found && it != list.end()) {
    if ((((unsigned long long)idHigh << 32) | idLow) == it->key ||
        (handle && it->handle == handle))
      found = true;
    else
      ++it;
  }
  if (found) {
    BSTArray<BSGameSound *, BSTSmallArrayHeapAllocator<32>> &sounds =
        it->sounds;
    const unsigned capacity = it->sounds.ExtendedBuffer.allocator.uiAllocSize;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<32>> functor(&sounds);
    unsigned index =
        sounds.AddUninitialized(functor, capacity, sizeof(apSound));
    if (index != ~0u)
      new (static_cast<BSGameSound **>(sounds.GetData()) + index)
          BSGameSound *(apSound);
  } else {
    PendingAudioIO entry(
        (static_cast<unsigned long long>(idHigh) << 32) | idLow, handle);

    BSTArrayBase_ctor(&entry.sounds);
    AllocatorRef initial = {DAT_142c62ea8, &entry.sounds};
    BSTArrayBase_InitialReserve(&entry.sounds, &initial, 4, sizeof(apSound));
    initial.table = DAT_142c496c8;
    unsigned index;
    {
      AllocatorRef outer = {DAT_142c4a948, &list};
      index = list.AddUninitialized(outer.get(), list.capacity, sizeof(entry));
      outer.table = DAT_142c496c8;
    }
    PendingAudioIO *dest = static_cast<PendingAudioIO *>(list.data) + index;
    if (dest) {
      dest->key = entry.key;
      dest->handle = entry.handle;
      BSTArray_ctor(&dest->sounds, &entry.sounds);
    }
  }
  return found;
}
}   // namespace f4m_141ad37a0

// @f4 0x141ad39c0
// `anonymous namespace'::PendingIOComplete   bsaudiomanager.cpp:799
namespace f4m_141ad39d0 {
// The small-buffer block of a BSTSmallArray; bit 31 of the capacity marks the local buffer.
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    uint32_t capacity;  // 00
};

template <uint32_t BUFFER_SIZE>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetData() { return (capacity & 0x80000000) ? static_cast<void*>(local) : heap; }

    union {
        void* heap;
        char local[BUFFER_SIZE];
    };  // 08
};

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : item(item) {}
    ~BSTArrayIterator() {}

    T& operator*() const { return *item; }
    T* operator->() const { return item; }
    BSTArrayIterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

void BSTArrayBase_dtor(BSTArrayBase* base);

template <class T, uint32_t N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<N * sizeof(T)>, public BSTArrayBase
{
public:
    ~BSTSmallArray()
    {
        if (this->GetData()) {
            this->Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    typedef BSTArrayIterator<T> iterator;

    T* GetItems() { return static_cast<T*>(this->GetData()); }
    iterator begin() { return iterator(!size ? nullptr : GetItems()); }
    iterator end() { return iterator(!size ? nullptr : GetItems() + size); }
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    T* GetItems() const { return static_cast<T*>(data); }
    iterator begin() { return iterator(!size ? nullptr : GetItems()); }
    iterator end() { return iterator(!size ? nullptr : GetItems() + size); }

    void RemoveFast(uint32_t index, uint32_t count)
    {
        uint32_t tail = size - index - count;
        uint32_t moveCount = tail < count ? tail : count;
        T* items = GetItems();
        for (uint32_t i = 0; i < count; ++i) {
            items[index + i].~T();
        }
        MoveItems(data, index, size - moveCount, moveCount, sizeof(T));
        size -= count;
    }
};

class SoundParams
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Apply(void* source, bool immediate);  // 58
};

struct SoundRequest;

class BSGameSound
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Apply(SoundParams* params, bool immediate);  // 58

protected:
    bool OpenResult(bool success);

    friend void PendingIOComplete_f(SoundRequest* request, bool apply);
};

struct SoundPoolKey;

class SoundParamsPool
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual SoundParams* Acquire(SoundPoolKey* key);  // 18
    virtual void Release(SoundParams* params);        // 20
};

struct SoundEntry
{
    uint64_t key;                           // 00
    uint32_t id;                            // 08
    BSTSmallArray<BSGameSound*, 4> sounds;  // 10
};

struct SoundRequest
{
    char pad00[0x48];
    uint32_t keyLow;  // 48
    uint32_t pad4C;
    uint32_t keyHigh;  // 50
    char pad54[0x9C - 0x54];
    uint32_t id;  // 9C
};

extern SoundParamsPool* DAT_145b0d210;
extern SoundPoolKey DAT_145b0d248;
extern BSTArray<SoundEntry> DAT_145b0d288;

void OverrideCacheValues(BSGameSound* sound, SoundParams* params);

void PendingIOComplete_f(SoundRequest* request, bool apply)
{
    BSTArray<SoundEntry>& entries = DAT_145b0d288;
    uint32_t id = request->id;
    uint32_t keyHigh = request->keyHigh;
    uint32_t keyLow = request->keyLow;
    bool found = false;
    BSTArray<SoundEntry>::iterator it = entries.begin();
    while (!found && it != entries.end()) {
        if (((static_cast<uint64_t>(keyHigh) << 32) | keyLow) == it->key || (id && it->id == id)) {
            found = true;
        } else {
            ++it;
        }
    }
    if (found) {
        SoundEntry& entry = *it;
        if (apply) {
            for (BSGameSound* sound : entry.sounds) {
                SoundParams* params = DAT_145b0d210->Acquire(&DAT_145b0d248);
                params->Apply(request, false);
                OverrideCacheValues(sound, params);
                sound->Apply(params, false);
                DAT_145b0d210->Release(params);
            }
        } else {
            for (BSGameSound* sound : entry.sounds) {
                sound->OpenResult(false);
            }
        }
        entries.RemoveFast(static_cast<uint32_t>(it.item - entries.GetItems()), 1);
    }
}
}   // namespace f4m_141ad39d0

// @f4 0x141ad4010
// AudioLoadToCacheTask::Cancel   bsaudiomanager.cpp:4009
namespace f4m_141ad4020 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

inline void UnlockSpinLock(BSSpinLock* lock) {
    uint32_t count = lock->lockCount;
    uint32_t newCount = count - 1;
    if (newCount == 0) {
        lock->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock->lockCount, newCount, count);
    } else {
        _InterlockedDecrement((long*)&lock->lockCount);
    }
}

// Holds a spin lock for a scope.  src: modding community (BSAutoLock)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock* lock) : lock(lock) {
        if (lock) {
            BSSpinLock_Lock(lock, 0);
        }
    }
    ~BSAutoLock() {
        if (lock) {
            UnlockSpinLock(lock);
        }
    }

    BSSpinLock* lock;
};

extern NiPoint3 NiPoint3_ZERO;
extern BSSpinLock DAT_145b0d300;

struct Sound;
struct SoundList;
void BSGameSound_OpenResult(Sound* sound, uint64_t flags);
void* BSAudioManager_AcquireMessage(struct AudioManager* manager, uint32_t type, uint64_t a, uint64_t b, Sound* sound, uint64_t c, const NiPoint3* position);
void SoundMessageList_AddTail(SoundList* list, void* message);

struct AudioManager {
    int32_t current;
    uint32_t unk04;
    SoundList* lists[0x40];
    uint8_t unk208[4];
    uint8_t flags;
};

extern AudioManager* DAT_145b0d208;

struct AudioLoadToCacheTask {
    void AudioLoadToCacheTask_Cancel();

    uint8_t unk00[0x60];
    Sound* sound;
};

// Loads the sound into the cache and queues a notification when the manager is running.
void AudioLoadToCacheTask::AudioLoadToCacheTask_Cancel() {
    BSGameSound_OpenResult(sound, 0);
    Sound* current = sound;
    AudioManager* manager = DAT_145b0d208;
    if (manager->flags & 1) {
        BSAutoLock lock(&DAT_145b0d300);
        void* message = BSAudioManager_AcquireMessage(manager, 0x1b, 0, 0, current, 0, &NiPoint3_ZERO);
        SoundMessageList_AddTail(manager->lists[manager->current], message);
    }
}
}   // namespace f4m_141ad4020

// @f4 0x141ad41d0
// <lambda_1c3be51a521af226b955b19dcd9141ec>::operator()   bsaudiomanager.cpp:2134
namespace f4m_141ad41e0 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

template <class K, class V>
struct BSTScatterTableEntry {
    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K, class V>
class BSTHashMap {
public:
    typedef BSTScatterTableEntry<K, V> Entry;

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const K& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                    if (!entry)
                        break;
                } while (entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const K& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    bool GetAt(const K& key, V& value) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return GetAt(entries, hash, key, value);
    }

    uint64_t unk00;
    uint32_t unk08;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
    uint64_t unk20;
    Entry* entries;
};

class BSISoundCategory;
class BSISoundOutputModel;
class BSIAudioEffectChain;

class BSGameSound {
public:
    virtual ~BSGameSound();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    NiPoint3 vBeamEnd;
    NiPoint3 BackupPosition;
    uint32_t fileId0;
    uint32_t fileId1;
    uint32_t fileId2;
    uint32_t fileId3;
    void* pQueuedMessagesHead;
    void* pQueuedMessagesTail;
    void* spSource;
    const BSISoundCategory* pCategory;
    const BSISoundOutputModel* pOutputModel;
    const BSIAudioEffectChain* pEffectChain;
    uint64_t uiLastPositionSetTime;
    uint32_t uiSoundID;
    uint32_t uiSoundTypeFlags;
    uint32_t uiStateFlags;

    void SetVolume(float afVolume);
    bool GetStateFlag(unsigned int auiBit) const { return ((uiStateFlags >> auiBit) & 1) != 0; }
};

namespace {
class VolumeFadeDesc : public BSIntrusiveRefCounted {
public:
    uint32_t uiPad04;
    uint64_t uiElapsed;
    float fStartVolume;
    float fTargetVolume;
    float fEndVolume;
    uint32_t uiFadeInTime;
    uint32_t uiHoldEndTime;
    uint32_t uiTotalEndTime;

    float CalcCurrentVolume();
};
}

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* apObject)
    {
        if (apObject)
            _InterlockedIncrement(reinterpret_cast<long*>(&apObject->uiRefCount));
    }

    static void Release(T* apObject)
    {
        if (apObject && _InterlockedDecrement(reinterpret_cast<long*>(&apObject->uiRefCount)) == 0)
            MemoryManager::Instance().Deallocate(apObject, false);
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr) { RefManager<T>::Acquire(pPtr); }
    ~BSTSmartPointer() { RefManager<T>::Release(pPtr); }

    T* operator->() const { return pPtr; }

    T* pPtr;
};

namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class BSAudioManager {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    BSTHashMap<unsigned int, BSGameSound*> soundMap;
};

// Functor representing BSAudioManager's volume-fade update lambda.
// src: PC_PDB_2019 0x141ad41e0
struct lambda_1c3be51a521af226b955b19dcd9141ec {
    BSAudioManager* pThis;
    uint64_t* pElapsed;

    BSContainer::ForEachResult operator()(unsigned int auiSoundID, BSTSmartPointer<VolumeFadeDesc> aspFadeDesc, bool& arbRemove) const;
};

// src: PC_PDB_2019 0x141ad41e0
BSContainer::ForEachResult lambda_1c3be51a521af226b955b19dcd9141ec::operator()(
    unsigned int auiSoundID, BSTSmartPointer<VolumeFadeDesc> aspFadeDesc, bool& arbRemove) const
{
    uint64_t bRemove = 0; // Q14: 64-bit flag with low-byte test keeps the zeroed register live in edi/dil across the volume calls
    BSGameSound* pSound = 0;
    if (pThis->soundMap.GetAt(auiSoundID, pSound)) {
        if (pSound->GetStateFlag(7)) {
            aspFadeDesc->uiElapsed += *pElapsed;
            pSound->SetVolume(aspFadeDesc->CalcCurrentVolume());
            if (aspFadeDesc->uiHoldEndTime > 0)
                bRemove = aspFadeDesc->uiElapsed > aspFadeDesc->uiTotalEndTime;
            else
                bRemove = aspFadeDesc->uiElapsed > aspFadeDesc->uiFadeInTime;
        }
    } else {
        bRemove = 1;
    }
    if (!static_cast<uint8_t>(bRemove)) // Q14: low-byte test matches test dil, dil and restores r8 for the table pointer
        return BSContainer::kContinue;
    arbRemove = true;
    return BSContainer::kContinue;
}
}   // namespace f4m_141ad41e0

// @f4 0x141ad53b0
// `anonymous namespace'::SetInitialMapEntry   bsaudiomanager.cpp:3610
namespace f4m_141ad53c0 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();

    unsigned int uiWriterThread;
    volatile unsigned int uiLock;
};

class BSAutoWriteLock {
public:
    BSAutoWriteLock(BSReadWriteLock& target) : lock(&target) { lock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

class BSSoundInfo {
public:
    uint64_t unk00;
    uint64_t unk08;
    float unk10;
    float unk14;
    unsigned int unk18;
    unsigned int unk1c;
    unsigned int unk20;
    uint16_t unk24;
};

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        entry.second = value;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                    if (!entry)
                        break;
                } while (entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        if (entry) {
            value = entry->second;
            return true;
        }
        return false;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x141ad9bc0
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry();
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    void SetAt(const K& key, const V& value) { table.SetAt(key, value); }
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

extern "C" void* DAT_145b0d200;
extern "C" BSSoundInfo* FreeSoundInfoStack_Pop(void* stack);

namespace {

// src: PC_PDB_2019 0x141ad53c0
void SetInitialMapEntry(unsigned int auiID, unsigned int auiFlags, BSReadWriteLock& arRWLock, BSTHashMap<unsigned int, BSSoundInfo*, BSTDefaultScatterTable>& arMap)
{
    BSAutoWriteLock lock(arRWLock);
    BSSoundInfo* psoundInfo = FreeSoundInfoStack_Pop(DAT_145b0d200);
    psoundInfo->unk08 = 0;
    psoundInfo->unk20 = 0;
    psoundInfo->unk24 = 0;
    BSSoundInfo* entry = psoundInfo;
    entry->unk18 = auiID;
    entry->unk10 = 1.0f;
    entry->unk14 = 1.0f;
    entry->unk1c = auiFlags;
    arMap.SetAt(auiID, psoundInfo);
}

}
}   // namespace f4m_141ad53c0

// @f4 0x141adaa90
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject const *,NiPoint3,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject const *>,BSTScatterTableHeapAllocator<BSTScatterTabl   bstscattertable.h:438
namespace f4m_141adaaa0 {
struct Vec3_141adaaa0 {
    float x;
    float y;
    float z;
    Vec3_141adaaa0(const Vec3_141adaaa0& o) : x(o.x), y(o.y), z(o.z) {}
    Vec3_141adaaa0& operator=(const Vec3_141adaaa0& o) {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
};

struct ScatterEntry_141adaaa0 {
    const void* key;
    Vec3_141adaaa0 value;
    uint32_t unk14;
    ScatterEntry_141adaaa0* next;

    ScatterEntry_141adaaa0(const void* newKey, const Vec3_141adaaa0& newVal, ScatterEntry_141adaaa0* nextEntry)
        : key(newKey), value(newVal), next(nextEntry) {}
};

struct ScatterTable_141adaaa0;
extern "C" ScatterEntry_141adaaa0* BSTScatterTableKernel_GetNewEntry(ScatterTable_141adaaa0* table, ScatterEntry_141adaaa0* entries);
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_141adaaa0 {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_141adaaa0* sentinel;

    bool SetAt(ScatterEntry_141adaaa0* entries, uint32_t hash, const void* const* key, const Vec3_141adaaa0* val);
};

// src: PC_PDB_2019 0x141adaaa0
bool ScatterTable_141adaaa0::SetAt(ScatterEntry_141adaaa0* entries, uint32_t hash, const void* const* key, const Vec3_141adaaa0* val) {
    bool result = false;
    if (entries) {
        ScatterEntry_141adaaa0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_141adaaa0(*key, *val, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_141adaaa0* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *val;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_141adaaa0* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, reinterpret_cast<uint64_t>(entry->key), 0);
                    ScatterEntry_141adaaa0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_141adaaa0(*key, *val, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_141adaaa0), entry, sizeof(ScatterEntry_141adaaa0));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_141adaaa0(*key, *val, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141adaaa0

// @f4 0x141ae5b90
// `anonymous namespace'::FreeSoundInfoStack::Pop   bsaudiomanager.cpp:281
namespace f4m_141ae5ba0 {
class MemoryManager {friend MemoryManager& GetMemoryManager();protected:static void UpdateInitState(char*,unsigned int*);public:void* Allocate(size_t,unsigned int,bool);};
extern char DAT_1438cc980[];extern unsigned int DAT_1438cce00;
inline MemoryManager& GetMemoryManager(){if(DAT_1438cce00!=2)MemoryManager::UpdateInitState(DAT_1438cc980,&DAT_1438cce00);return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);}
struct BSSoundInfo {
 BSSoundInfo* pNext;unsigned __int64 uiDuration;float fFrequency,fVolume;unsigned int iID,uiSoundType,uiPlaybackPositionMS;bool bIsPlaying,bIsPaused;
 BSSoundInfo():pNext(0),uiDuration(0),fFrequency(0),fVolume(0),iID(0),uiSoundType(0),uiPlaybackPositionMS(0),bIsPlaying(false),bIsPaused(false){}
 static void* operator new(size_t size){return GetMemoryManager().Allocate(size,0,false);}
};
namespace {
struct FreeSoundInfoStack {BSSoundInfo* pTop;BSSoundInfo* Pop();};
// src: PC_PDB_2019 0x141ae5ba0
BSSoundInfo* FreeSoundInfoStack::Pop(){
 BSSoundInfo* node=pTop;
 if(node){pTop=node->pNext;node->pNext=0;}else node=new BSSoundInfo;return node;
}
}

}   // namespace f4m_141ae5ba0

// @f4 0x142bfcbe0
// `anonymous namespace'::`dynamic atexit destructor for 'NullMessageC''
namespace f4m_142bfcbf0 {
// Reference-counted pointer to a NiRefObject-derived object.
template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    NiPointer(const NiPointer& arOther) : m_pObject(arOther.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    // Q14: the object is read into a local before the test. With the member tested directly, the release of
    // a pointer that is already empty is dropped before the registers are assigned, and the function loses
    // the rbx save and the second test of the old object that the game has.
    ~NiPointer()
    {
        T* pObject = m_pObject;
        if (pObject)
            pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (apObject)
                apObject->IncRefCount();
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;   // 0x0
};

class NiObjectGarbage
{
public:
    static bool Add(const NiPointer<NiRefObject>& arObject);
};

// A pointer whose object is handed to the garbage list when the pointer goes away.
class NiGarbagePointer : public NiPointer<NiRefObject>
{
public:
    ~NiGarbagePointer()
    {
        if (m_pObject)
        {
            NiObjectGarbage::Add(NiPointer<NiRefObject>(m_pObject));
            *static_cast<NiPointer<NiRefObject>*>(this) = 0;
        }
    }
};

// NullMessageC, a constant of the audio manager's file (anonymous namespace).
extern NiGarbagePointer DAT_145b0d2c0;

// src: PC_PDB_2019 0x142bfcbf0
// `anonymous namespace'::`dynamic atexit destructor for 'NullMessageC'': the exit-time destructor of the
// pointer above. The compiler writes this function for the definition of the object; it is spelled out
// here because the object is only declared.
void destroy_NullMessageC()
{
    DAT_145b0d2c0.~NiGarbagePointer();
}
}   // namespace f4m_142bfcbf0
