#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSTEventSource.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <type_traits>
#include <windows.h>
#include <stdint.h>
#include <algorithm>
#include "BSTArray_inst.h"
#include "BSScrapArray.h"
#include "Setting.h"
#include "hkbContext.h"
#include "hkbGeneratorOutput.h"
#include "MemoryManager.h"
#include <string.h>
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <new>
#include <emmintrin.h>
#include <stddef.h>
#include <atomic>
#include <cstdint>
#include <locale.h>

// @f4 0x14162d240
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedLookAtModifierData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAlloca   bstscattertable.h:438
namespace f4m_14162d250 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiKey, unsigned int auiSeed);
}

class BSFixedString {
public:
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }
    void* pData;
};
struct BoneArray {
    void* data[4];
    void BSTArray_CopyTo(BoneArray& arDest) const;
};
struct ValueT {
    bool bPrevLookAtTarget;
    bool bTargetOutsideLimits;
    bool bUseCustomRefPose;
    float fRefPoseGain;
    bool bSnapToTarget;
    BoneArray bonesA;
    BoneArray eyeBonesA;
    __forceinline ValueT& operator=(const ValueT& arOther) {
        bPrevLookAtTarget = arOther.bPrevLookAtTarget;
        bTargetOutsideLimits = arOther.bTargetOutsideLimits;
        bUseCustomRefPose = arOther.bUseCustomRefPose;
        fRefPoseGain = arOther.fRefPoseGain;
        bSnapToTarget = arOther.bSnapToTarget;
        arOther.bonesA.BSTArray_CopyTo(bonesA);
        arOther.eyeBonesA.BSTArray_CopyTo(eyeBonesA);
        return *this;
    }
};
struct HandleEntry {
    BSFixedString key;
    ValueT value;
    HandleEntry* next;
    void BSTScatterTableEntry_ctor(HandleEntry* apNext, const BSFixedString& aKey, const ValueT& aValue);
};
struct NoOpFunctor {};

class HandleKernel {
public:
    char pad00[4];
    unsigned int uiCapacity;
    unsigned int uiFreeCount;
    unsigned int uiFreeIndex;
    HandleEntry* pSentinel;

    HandleEntry* BSTScatterTableKernel_GetNewEntry_6(HandleEntry* apEntries);
    bool BSTScatterTableKernel_SetAt_5(HandleEntry* apTable, unsigned int auiHashValue, const BSFixedString& aKey, const ValueT& aValue, NoOpFunctor& arFunctor);
};

// src: PC_PDB_2019 0x14162d250
bool HandleKernel::BSTScatterTableKernel_SetAt_5(HandleEntry* apTable, unsigned int auiHashValue, const BSFixedString& aKey, const ValueT& aValue, NoOpFunctor&)
{
    bool bResult = false;
    if (apTable) {
        HandleEntry* pEntry = &apTable[auiHashValue & (uiCapacity - 1)];
        if (!pEntry->next) {
            HandleEntry* pSent = pSentinel;
            pEntry->BSTScatterTableEntry_ctor(pSentinel, aKey, aValue);
            --uiFreeCount;
            bResult = true;
        } else {
            HandleEntry* pIter = pEntry;
            bool bFound = false;
            do {
                if (pIter->key == aKey) {
                    pIter->value = aValue;
                    bFound = true;
                    break;
                }
                pIter = pIter->next;
            } while (pIter != pSentinel);
            if (bFound) {
                bResult = true;
            } else {
                HandleEntry* pFree = BSTScatterTableKernel_GetNewEntry_6(apTable);
                if (pFree) {
                    unsigned int uiHash;
                    BSCRC32::GenerateCRC(uiHash, *reinterpret_cast<const unsigned __int64*>(&pEntry->key), 0);
                    HandleEntry* pHome = &apTable[uiHash & (uiCapacity - 1)];
                    if (pEntry == pHome) {
                        pFree->BSTScatterTableEntry_ctor(pEntry->next, aKey, aValue);
                        pEntry->next = pFree;
                    } else {
                        HandleEntry* pPrev = pHome;
                        while (pPrev->next != pEntry)
                            pPrev = pPrev->next;
                        memcpy_s(pFree, sizeof(HandleEntry), pEntry, sizeof(HandleEntry));
                        pPrev->next = pFree;
                        pEntry->BSTScatterTableEntry_ctor(pSentinel, aKey, aValue);
                    }
                    bResult = true;
                }
            }
        }
    }
    return bResult;
}
}   // namespace f4m_14162d250

// @f4 0x14162d700
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedStateMachineData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocato   bstscattertable.h:438
namespace f4m_14162d710 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiKey, unsigned int auiSeed);
}

class BSFixedString {
public:
    BSFixedString(const BSFixedString& arOther);
    BSFixedString& operator=(const BSFixedString& arOther);
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }
    void* pData;
};
struct ValueT {
    BSFixedString ActiveStateName;
    unsigned __int64 ActiveSubgraphIdentifier;
    int iActiveStateID;
    unsigned short us[4];
    __forceinline ValueT& operator=(const ValueT& arOther) {
        ActiveStateName = arOther.ActiveStateName;
        ActiveSubgraphIdentifier = arOther.ActiveSubgraphIdentifier;
        iActiveStateID = arOther.iActiveStateID;
        us[0] = arOther.us[0];
        us[1] = arOther.us[1];
        us[2] = arOther.us[2];
        us[3] = arOther.us[3];
        return *this;
    }
};
struct HandleEntry {
    BSFixedString key;
    ValueT value;
    HandleEntry* next;
    void BSTScatterTableEntry_ctor_2(HandleEntry* apNext, const BSFixedString& aKey, const ValueT& aValue);
};
struct NoOpFunctor {};

class HandleKernel {
public:
    char pad00[4];
    unsigned int uiCapacity;
    unsigned int uiFreeCount;
    unsigned int uiFreeIndex;
    HandleEntry* pSentinel;

    HandleEntry* BSTScatterTableKernel_GetNewEntry_8(HandleEntry* apEntries);
    bool BSTScatterTableKernel_SetAt_7(HandleEntry* apTable, unsigned int auiHashValue, const BSFixedString& aKey, const ValueT& aValue, NoOpFunctor& arFunctor);
};

// src: PC_PDB_2019 0x14162d710
bool HandleKernel::BSTScatterTableKernel_SetAt_7(HandleEntry* apTable, unsigned int auiHashValue, const BSFixedString& aKey, const ValueT& aValue, NoOpFunctor&)
{
    bool bResult = false;
    if (apTable) {
        HandleEntry* pEntry = &apTable[auiHashValue & (uiCapacity - 1)];
        if (!pEntry->next) {
            HandleEntry* pSent = pSentinel;
            pEntry->BSTScatterTableEntry_ctor_2(pSentinel, aKey, aValue);
            --uiFreeCount;
            bResult = true;
        } else {
            HandleEntry* pIter = pEntry;
            bool bFound = false;
            do {
                if (pIter->key == aKey) {
                    pIter->value = aValue;
                    bFound = true;
                    break;
                }
                pIter = pIter->next;
            } while (pIter != pSentinel);
            if (bFound) {
                bResult = true;
            } else {
                HandleEntry* pFree = BSTScatterTableKernel_GetNewEntry_8(apTable);
                if (pFree) {
                    unsigned int uiHash;
                    BSCRC32::GenerateCRC(uiHash, *reinterpret_cast<const unsigned __int64*>(&pEntry->key), 0);
                    HandleEntry* pHome = &apTable[uiHash & (uiCapacity - 1)];
                    if (pEntry == pHome) {
                        pFree->BSTScatterTableEntry_ctor_2(pEntry->next, aKey, aValue);
                        pEntry->next = pFree;
                    } else {
                        HandleEntry* pPrev = pHome;
                        while (pPrev->next != pEntry)
                            pPrev = pPrev->next;
                        memcpy_s(pFree, sizeof(HandleEntry), pEntry, sizeof(HandleEntry));
                        pPrev->next = pFree;
                        pEntry->BSTScatterTableEntry_ctor_2(pSentinel, aKey, aValue);
                    }
                    bResult = true;
                }
            }
        }
    }
    return bResult;
}
}   // namespace f4m_14162d710

// @f4 0x14162daa0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedTweenerModifierData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAlloc   bstscattertable.h:438
namespace f4m_14162dab0 {
namespace BSCRC32
{
void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (BSFixedString: one BSStringPool::Entry pointer; copy constructor 0x141b41d70)
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arString);
    bool operator==(const BSFixedString& arString) const { return pData == arString.pData; }

    void* pData;
};

namespace BShkbUtils
{
// src: PC_PDB_2019 (BShkbUtils::SavedHavokQsTransform: translation, rotation, scale as 12 floats)
struct SavedHavokQsTransform
{
    float afData[12];
};

// src: PC_PDB_2019 (BShkbUtils::SavedTweenerModifierData, 0x68 bytes)
struct SavedTweenerModifierData
{
    SavedHavokQsTransform CurrentTransform;   // 0x00
    SavedHavokQsTransform StartTransform;     // 0x30
    float fDuration;                          // 0x60
    float fTime;                              // 0x64
};
}

// src: PC_PDB_2019 (BSTScatterTableDefaultKVStorage<Key, Value>: the entry's key and value; its constructor 0x1416318e0
// for this table is kept out of line)
template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    BSTScatterTableDefaultKVStorage(const Key& akKey, const Value& akValue) throw();   // Q14: declared nothrow so the /EHsc build constructs entries with no exception frame, as the game does

    Key key;
    Value value;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : public Storage<Key, Value>
{
    BSTScatterTableEntry(const Key& akKey, const Value& akValue, BSTScatterTableEntry* apNext) : Storage<Key, Value>(akKey, akValue), pNext(apNext) {}

    BSTScatterTableEntry* pNext;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(akKey.pData), 0);
        return uiHash;
    }
};

template <class Entry>
class BSTScatterTableScrapAllocator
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

    struct NoOpPreviousValueFunctor
    {
        void operator()(const Value&) {}
    };

    static void ConstructEntry(Entry* apEntry, Entry* apNext, const Key& akKey, const Value& akValue)
    {
        new (apEntry) Entry(akKey, akValue, apNext);
    }
    Entry* GetNewEntry(Entry* apEntries);

    template <class Functor>
    bool SetAt(Entry* apTable, unsigned int auiHashValue, const Key& aKey, const Value& aValue, Functor& arPreviousValueHandler)
    {
        bool bResult = false;
        if (apTable)
        {
            Entry* pEntry = &apTable[auiHashValue & (uiCapacity - 1)];
            if (!pEntry->pNext)
            {
                ConstructEntry(pEntry, const_cast<Entry*>(pSentinel), aKey, aValue);
                --uiFree;
                bResult = true;
            }
            else
            {
                Entry* pCurrent = pEntry;
                do
                {
                    if (pCurrent->key == aKey)
                    {
                        arPreviousValueHandler(pCurrent->value);
                        pCurrent->value = aValue;
                        bResult = true;
                        break;
                    }
                    pCurrent = pCurrent->pNext;
                } while (pCurrent != pSentinel);
                if (!bResult)
                {
                    Entry* pFree = GetNewEntry(apTable);
                    if (pFree)
                    {
                        Entry* pHome = &apTable[(*this)(pEntry->key) & (uiCapacity - 1)];
                        if (pEntry == pHome)
                        {
                            ConstructEntry(pFree, pEntry->pNext, aKey, aValue);
                            pEntry->pNext = pFree;
                        }
                        else
                        {
                            while (pHome->pNext != pEntry)
                                pHome = pHome->pNext;
                            memcpy_s(pFree, sizeof(Entry), pEntry, sizeof(Entry));
                            pHome->pNext = pFree;
                            ConstructEntry(pEntry, const_cast<Entry*>(pSentinel), aKey, aValue);
                        }
                        bResult = true;
                    }
                }
            }
        }
        return bResult;
    }

    unsigned int uiPad00;       // 0x00
    unsigned int uiCapacity;    // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiGood;        // 0x0c
    const Entry* pSentinel;     // 0x10
};

typedef BSTScatterTableTraits<BSFixedString, BShkbUtils::SavedTweenerModifierData, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>,
                              BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedTweenerModifierData, BSTScatterTableDefaultKVStorage> >, 8>
    TweenerMapTraits_t;
typedef BSTScatterTableKernel<TweenerMapTraits_t> TweenerMapKernel_t;

// src: PC_PDB_2019 0x14162dab0
template bool TweenerMapKernel_t::SetAt<TweenerMapKernel_t::NoOpPreviousValueFunctor>(
    TweenerMapKernel_t::Entry* apTable, unsigned int auiHashValue, const TweenerMapKernel_t::Key& aKey, const TweenerMapKernel_t::Value& aValue,
    TweenerMapKernel_t::NoOpPreviousValueFunctor& arPreviousValueHandler);
}   // namespace f4m_14162dab0
