#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "BSTArray_inst.h"
#include "BSTSingletonSDM.h"
#include "NiPointer_NiTexture.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x141710db0
// BSSubBehaviorGraphSingleton::RemoveSubGraph   bssubbehaviorgraphsingleton.cpp:398
namespace f4m_141710dc0 {
// src: PC_PDB_2019 0x141710dc0
struct SubgraphHandle
{
    unsigned __int64 ulHandle;
};

inline bool operator==(const SubgraphHandle& arLeft, const SubgraphHandle& arRight)
{
    return arLeft.ulHandle == arRight.ulHandle;
}

enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_HIGH = 2
};

namespace BSCRC32
{
// src: PC_PDB_2019 0x141b10830
void GenerateCRC(unsigned int& arOutCRC, unsigned __int64 aKey, unsigned int aSeed);
}

// src: PC_PDB_2019 0x141ca4bd0
class IOTask
{
public:
    IOTask(IO_TASK_PRIORITY aePriority, bool abPausable);
    virtual ~IOTask();

    unsigned int IncRefCount() { return _InterlockedIncrement(&iRefCount); }
    unsigned int DecRefCount()
    {
        unsigned int uiCount = _InterlockedDecrement(&iRefCount);
        if (uiCount == 0)
            delete this;
        return uiCount;
    }

private:
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    long iRefCount;
    uint32_t unk34;
    bool bPausable;
};

// src: PC_PDB_2019 0x141713200
class BSSubBehaviorGraphSingletonData : public IOTask
{
public:
    virtual ~BSSubBehaviorGraphSingletonData();

    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    void* pQueuedHandles;
    BSTArray<BSFixedString, BSTArrayHeapAllocator> unk160;
    BSTArray<BSFixedString, BSTArrayHeapAllocator> unk178;
    BSFixedString unk190;
    uint64_t unk198;
    unsigned __int16 usUseCount;
    unsigned char ucID;
    bool bFinishedLoading;
    bool unk1A4;
};

template <>
class NiPointer<BSSubBehaviorGraphSingletonData>
{
public:
    NiPointer(BSSubBehaviorGraphSingletonData* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        m_pObject = apObject;
    }

    NiPointer(const NiPointer& arOther)
    {
        m_pObject = arOther.m_pObject;
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    NiPointer() : m_pObject(nullptr) {}

    ~NiPointer()
    {
        BSSubBehaviorGraphSingletonData* pObject = m_pObject;
        if (pObject)
            pObject->DecRefCount();
    }

    NiPointer& operator=(BSSubBehaviorGraphSingletonData* apObject)
    {
        BSSubBehaviorGraphSingletonData* pOldObject = m_pObject;
        if (pOldObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOldObject)
                pOldObject->DecRefCount();
        }
        return *this;
    }

    BSSubBehaviorGraphSingletonData* operator->() const { return m_pObject; }

    BSSubBehaviorGraphSingletonData* m_pObject;
};

// src: PC_PDB_2019 0x142dc1fc8
class BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask : public IOTask
{
public:
    BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask(const NiPointer<BSSubBehaviorGraphSingletonData>& arData);

    virtual ~BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask();

    NiPointer<BSSubBehaviorGraphSingletonData> spDataToDelete;
};

template <>
class NiPointer<BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask>
{
public:
    NiPointer(BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        m_pObject = apObject;
    }

    NiPointer() : m_pObject(nullptr) {}

    ~NiPointer()
    {
        BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask* pObject = m_pObject;
        if (pObject)
            pObject->DecRefCount();
    }

    BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask* m_pObject;
};

namespace
{
// src: PC_PDB_2019 0x141711380
void AddSubBehaviorGraphSingletonDataToQueue(NiPointer<BSSubBehaviorGraphSingletonData> apData);
}

// src: PC_PDB_2019 0x141ca3220, 0x141ca3420
class IOManager
{
public:
    bool AddTask(IOTask* apTask);
    void CancelTask(IOTask* apTask, void* apUserData);
};

extern "C"
{
extern IOManager* pIOManager;
}

template <class K, class V>
struct BSTDefaultScatterTable
{
    struct Entry
    {
        K Key;
        V Value;
        Entry* pNext;
    };

    uint64_t unk00;
    uint32_t unk08;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pTerminator;
    uint64_t unk20;
    Entry* pTable;
};

template <class K, class V, class Table>
struct BSTHashMapTraits
{
    typedef K key_type;
    typedef V mapped_type;
    typedef Table table_type;
};

template <class Traits>
class BSTHashMapBase : public Traits::table_type
{
public:
    typedef typename Traits::key_type K;
    typedef typename Traits::mapped_type V;
    typedef typename Traits::table_type::Entry Entry;

    // src: PC_PDB_2019 0x141716e50
    bool Remove(const K& arKey);
};

template <>
class BSTArray<unsigned char, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019 0x141714fc0
    unsigned int Add(const unsigned char& arItem);
};

// src: PC_PDB_2019 0x141710dc0
class BSSubBehaviorGraphSingleton
    : public BSTSingletonSDM<BSSubBehaviorGraphSingleton, BSTSingletonSDMOpStaticBuffer>
{
public:
    void RemoveSubGraph(const SubgraphHandle& arHandleC);

private:
    typedef BSTHashMapBase<BSTHashMapTraits<
        SubgraphHandle,
        NiPointer<BSSubBehaviorGraphSingletonData>,
        BSTDefaultScatterTable<SubgraphHandle, NiPointer<BSSubBehaviorGraphSingletonData> > > >
        MapType;

    bool FindData(unsigned int uiHash, const SubgraphHandle& arKey, NiPointer<BSSubBehaviorGraphSingletonData>& arValue);

    MapType SubBehaviorMap;
    BSTArray<unsigned char, BSTArrayHeapAllocator> SubBehaviorIDSetA;
    BSSpinLock InternalsLock;
};

void BSSubBehaviorGraphSingleton::RemoveSubGraph(const SubgraphHandle& arHandleC)
{
    BSAutoLock<BSSpinLock> autoLock(InternalsLock);

    // Q14: folded branch before first read of arHandleC keeps arHandleC$ reserved for rbp spill
    bool bSkip = false;
    if (bSkip)
        return;

    unsigned int uiHash;
    BSCRC32::GenerateCRC(uiHash, arHandleC.ulHandle, 0);

    NiPointer<BSSubBehaviorGraphSingletonData> spData;
    bool bFoundEntry = FindData(uiHash, arHandleC, spData);
    if (bFoundEntry)
    {
        if (spData.m_pObject != nullptr)
        {
            if (--spData->usUseCount == 0)
            {
                if (!spData->bFinishedLoading)
                    pIOManager->CancelTask(spData.m_pObject, nullptr);

                SubBehaviorMap.Remove(arHandleC);
                SubBehaviorIDSetA.Add(spData->ucID);

                if (pIOManager != nullptr)
                {
                    NiPointer<BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask> spTask(
                        new BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask(spData));
                    pIOManager->AddTask(spTask.m_pObject);
                }
                else
                {
                    AddSubBehaviorGraphSingletonDataToQueue(spData.m_pObject);
                }
            }
        }
    }
}

inline bool BSSubBehaviorGraphSingleton::FindData(
    unsigned int uiHash,
    const SubgraphHandle& arKey,
    NiPointer<BSSubBehaviorGraphSingletonData>& arValue)
{
    MapType::Entry* pEntry = nullptr;
    MapType::Entry* pTable = SubBehaviorMap.pTable;
    if (pTable != nullptr)
    {
        MapType::Entry* pCandidate = &pTable[uiHash & (SubBehaviorMap.uiSize - 1)];
        if (pCandidate != nullptr && pCandidate->pNext != nullptr)
        {
            do
            {
                if (pCandidate->Key == arKey)
                {
                    pEntry = pCandidate;
                    break;
                }
                pCandidate = pCandidate->pNext;
            } while (pCandidate != nullptr && pCandidate != SubBehaviorMap.pTerminator);
        }
    }
    bool bFoundEntry = (pEntry != nullptr);
    if (bFoundEntry)
        arValue = pEntry->Value.m_pObject;
    return bFoundEntry;
}

inline BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask::BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask(
    const NiPointer<BSSubBehaviorGraphSingletonData>& arData)
    : IOTask(IO_TASK_PRIORITY_HIGH, true)
    , spDataToDelete(arData)
{
    // Q14: the game re-stores the member after the copy constructor's refcount increment
    spDataToDelete.m_pObject = arData.m_pObject;
}
}   // namespace f4m_141710dc0
