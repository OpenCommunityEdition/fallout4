#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSSpinLock.h"
#include "BSTSingletonSDM.h"
#include "NiPointer.h"
#include <intrin.h>
#include <new>
#include <string.h>
#include "NiPointer_NiTexture.h"
#include "MemoryManager.h"
#include "hkPlanarPrelude.h"

// @f4 0x141710ad0
// BSSubBehaviorGraphSingleton::LoadSubGraph   bssubbehaviorgraphsingleton.cpp:340
namespace f4m_141710ae0 {
template <class T> inline T PassValue(T value) { return value; }


// The thread's memory-context id (.tls + 0x9c0).
extern "C" __declspec(thread) unsigned int etMemContextS;

// src: PC_PDB_2019 IO_TASK_PRIORITY
enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_CRITICAL,
    IO_TASK_PRIORITY_VERY_HIGH,
    IO_TASK_PRIORITY_HIGH,
    IO_TASK_PRIORITY_MID,
    IO_TASK_PRIORITY_LOW,
    IO_TASK_PRIORITY_VERY_LOW
};

// src: PC_PDB_2019 SubgraphIdentifier
struct SubgraphIdentifier
{
    unsigned __int64 ulIdentifier;
};

// src: PC_PDB_2019 SubgraphHandle
struct SubgraphHandle
{
    unsigned __int64 ulHandle;
};

// src: PC_PDB_2019 BSTObjectArenaScrapAlloc
struct BSTObjectArenaScrapAlloc
{
    void* pScrapHeap;
};

// src: PC_PDB_2019 BSTObjectArena<BSFixedString,BSTObjectArenaScrapAlloc,32>
template <class T, class Alloc, unsigned int PAGE_SIZE>
class BSTObjectArena : public Alloc
{
public:
    struct Page;

    Page* pHead;          // 0x08
    Page** ppTail;        // 0x10
    Page* pCurr;          // 0x18
    Page* pAvail;         // 0x20
    char* pCurrAddPos;    // 0x28
    char* pCurrHeadPos;   // 0x30
    unsigned int Size;    // 0x38
};

typedef BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> FixedStringArena;

// src: PC_PDB_2019 IOTask
class IOTask
{
public:
    virtual ~IOTask();

    void IncRefCount() { _InterlockedIncrement(&iRefCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&iRefCount) == 0)
            delete this;
    }

    unsigned __int64 iKey;              // 0x08
    IOTask* pLeft;                      // 0x10
    IOTask* pRight;                     // 0x18
    IOTask** ppRoot;                    // 0x20
    unsigned __int64 uiParentAndBlack;  // 0x28
    volatile long iRefCount;            // 0x30
    int eState;                         // 0x34
    bool bPausable;                     // 0x38
};

void* AllocateDefaultAlignedBytes(size_t auiSize);

// src: PC_PDB_2019 IOManager
class IOManager
{
public:
    bool AddTask(IOTask* apTask);
};

extern "C" IOManager* pIOManager;

// src: PC_PDB_2019 BSSubBehaviorGraphSingletonData (fields used here; the rest of the 0x1a8 bytes are its own)
class BSSubBehaviorGraphSingletonData : public IOTask
{
public:
    BSSubBehaviorGraphSingletonData(IO_TASK_PRIORITY aePriority, const BSFixedString& arSubRootBehaviorC,
                                    const FixedStringArena& arAnimationPathAC, unsigned char aucID,
                                    const SubgraphIdentifier& arIdentifierC);
    void RequestAdditionalFiles(const FixedStringArena& arAdditionalFilesC);

    static void* operator new(size_t auiSize) { return AllocateDefaultAlignedBytes(auiSize); }

    char SharedData[0x118];                                             // 0x040 SharedBehaviorGraphData
    void* spSubBehaviorHandles;                                         // 0x158
    BSTArray<BSFixedString, BSTArrayHeapAllocator> LoadedBehaviorFileA; // 0x160
    BSTArray<BSFixedString, BSTArrayHeapAllocator> AnimationPathA;      // 0x178
    BSFixedString GraphNameC;                                           // 0x190
    SubgraphIdentifier IdentifierC;                                     // 0x198
    unsigned short usUseCount;                                          // 0x1a0
    unsigned char ucID;                                                 // 0x1a2
    bool bFinishedLoading;                                              // 0x1a3
    bool bFoundSubgraphFilenames;                                       // 0x1a4
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, unsigned __int64 aulValue, unsigned int auiStart);
}

namespace BSSubBehaviorUtils
{
    bool CreateID(const char* apGraphName, const FixedStringArena& arAnimationPathAC, SubgraphIdentifier& arIdentifier);
}

namespace BSBehaviorGraphSwapUtils
{
    bool ConvertFromSubGraphIDToHandle(const SubgraphIdentifier& arIdentifierC, SubgraphHandle& arHandle);
}

// SubgraphIdentifier::SubgraphIdentifier()
void SubgraphIdentifier_ctor(SubgraphIdentifier* apIdentifier);

// BSTHashMap<SubgraphHandle,NiPointer<BSSubBehaviorGraphSingletonData>,BSTDefaultScatterTable>
struct SubgraphMapEntry
{
    SubgraphHandle key;                                  // 0x00
    NiPointer<BSSubBehaviorGraphSingletonData> value;    // 0x08
    SubgraphMapEntry* pNext;                             // 0x10
};

struct SubgraphMapTraits
{
};

struct SubgraphMapHashPolicy
{
};

struct NoOpPreviousValueFunctor
{
};

struct SubgraphMapKernel : public SubgraphMapTraits, public SubgraphMapHashPolicy
{
    // BSTScatterTableKernel::SetAt<NoOpPreviousValueFunctor>
    bool BSTScatterTableKernel_SetAt(SubgraphMapEntry* apTable, unsigned int auiHash, const SubgraphHandle& arKey,
                       const NiPointer<BSSubBehaviorGraphSingletonData>& arValue, NoOpPreviousValueFunctor& arFunctor);

    // BSTScatterTableKernel::GetNewEntry
    SubgraphMapEntry* BSTScatterTableKernel_GetNewEntry(SubgraphMapEntry* apTable);

    unsigned int uiSize;            // 0x04
    unsigned int uiFree;            // 0x08
    unsigned int uiLastFree;        // 0x0c
    SubgraphMapEntry* pTerminator;  // 0x10
};

struct SubgraphMapAllocator
{
};

struct SubgraphScatterTable : public SubgraphMapKernel, public SubgraphMapAllocator
{
    // BSTScatterTableBase::Rehash
    void BSTScatterTableBase_Rehash();

    static unsigned int Hash(const SubgraphHandle& arKey)
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, arKey.ulHandle, 0);
        return uiCRC;
    }

    __forceinline SubgraphMapEntry* Find(const SubgraphHandle& arKey)
    {
        unsigned int uiHash = Hash(arKey);
        SubgraphMapEntry* pFound = 0;
        if (pTable)
        {
            SubgraphMapEntry* pEntry = &pTable[uiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key.ulHandle == arKey.ulHandle)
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

    __forceinline bool GetAt(const SubgraphHandle& arKey, NiPointer<BSSubBehaviorGraphSingletonData>& arValue)
    {
        SubgraphMapEntry* pEntry = Find(arKey);
        bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->value;
        return bFound;
    }

    __forceinline void SetAt(const SubgraphHandle& arKey, const NiPointer<BSSubBehaviorGraphSingletonData>& arValue)
    {
        unsigned int uiHash = Hash(arKey);
        NoOpPreviousValueFunctor functor;
        while (!BSTScatterTableKernel_SetAt(pTable, uiHash, arKey, arValue, functor))
            BSTScatterTableBase_Rehash();
    }

    SubgraphMapEntry* pTable;       // 0x20
};

struct SubgraphHashMapTraits
{
};

struct SubgraphMap : public SubgraphHashMapTraits, public SubgraphScatterTable
{
};

// @f4-second-body 0x141712540
// BSTScatterTableKernel::SetAt<NoOpPreviousValueFunctor>: puts the key's value in its slot, moving a squatter
// from another chain out of the way. False when there is no table or no free entry, so the caller grows it.
bool SubgraphMapKernel::BSTScatterTableKernel_SetAt(SubgraphMapEntry* apTable, unsigned int auiHash, const SubgraphHandle& arKey,
                                      const NiPointer<BSSubBehaviorGraphSingletonData>& arValue, NoOpPreviousValueFunctor& arFunctor)
{
    if (!apTable)
        return false;

    SubgraphMapEntry* pEntry = &apTable[auiHash & (uiSize - 1)];
    if (!pEntry->pNext)
    {
        pEntry->key = arKey;
        new (&pEntry->value) NiPointer<BSSubBehaviorGraphSingletonData>(arValue);
        pEntry->pNext = pTerminator;
        --uiFree;
        return true;
    }

    for (SubgraphMapEntry* pCurr = pEntry; pCurr != pTerminator; pCurr = pCurr->pNext)
    {
        if (pCurr->key.ulHandle == arKey.ulHandle)
        {
            pCurr->value = arValue;
            return true;
        }
    }

    SubgraphMapEntry* pFree = BSTScatterTableKernel_GetNewEntry(apTable);
    if (!pFree)
        return false;

    unsigned int uiHomeHash = SubgraphScatterTable::Hash(pEntry->key);
    SubgraphMapEntry* pHome = &apTable[uiHomeHash & (uiSize - 1)];
    if (pHome == pEntry)
    {
        pFree->key = arKey;
        new (&pFree->value) NiPointer<BSSubBehaviorGraphSingletonData>(arValue);
        pFree->pNext = pEntry->pNext;
        pEntry->pNext = pFree;
    }
    else
    {
        SubgraphMapEntry* pPrev = pHome;
        while (pPrev->pNext != pEntry)
            pPrev = pPrev->pNext;
        memcpy_s(pFree, sizeof(SubgraphMapEntry), pEntry, sizeof(SubgraphMapEntry));
        pPrev->pNext = pFree;
        pEntry->key = arKey;
        new (&pEntry->value) NiPointer<BSSubBehaviorGraphSingletonData>(arValue);
        pEntry->pNext = pTerminator;
    }
    return true;
}

// The last item of a heap array.
template <class T>
inline T& LastItem(BSTArray<T, BSTArrayHeapAllocator>& arArray)
{
    return static_cast<T*>(arArray.data)[arArray.size - 1];
}

// Saves the thread's memory context, sets a new one and puts the old one back at scope exit.
struct MemoryContextScope
{
    explicit MemoryContextScope(unsigned int auiContext) : uiSaved(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiSaved; }

    unsigned int uiSaved;
};

class BSSubBehaviorGraphSingleton : public BSTSingletonSDM<BSSubBehaviorGraphSingleton, BSTSingletonSDMOpStaticBuffer>
{
public:
    bool LoadSubGraph(const BSFixedString& arGraphFilenameC, const FixedStringArena& arAnimationPathAC,
                      const FixedStringArena& arAddtionalFileToRequestAC, const IO_TASK_PRIORITY& arePriorityC,
                      SubgraphHandle& arHandle);


    SubgraphMap SubBehaviorMap;                                       // 0x08
    BSTArray<unsigned char, BSTArrayHeapAllocator> SubBehaviorIDSetA; // 0x38
    BSSpinLock InternalsLock;                                         // 0x50
};

// src: PC_PDB_2019 0x141710ae0
bool BSSubBehaviorGraphSingleton::LoadSubGraph(const BSFixedString& arGraphFilenameC, const FixedStringArena& arAnimationPathAC,
                                               const FixedStringArena& arAddtionalFileToRequestAC, const IO_TASK_PRIORITY& arePriorityC,
                                               SubgraphHandle& arHandle)
{
    MemoryContextScope context(0x73);
    bool bResult = false;
    SubgraphIdentifier identifier;
    SubgraphIdentifier_ctor(&identifier);
    if (arAnimationPathAC.Size != 0
        && BSSubBehaviorUtils::CreateID(PassValue(arGraphFilenameC.QString()), arAnimationPathAC, identifier)
        && BSBehaviorGraphSwapUtils::ConvertFromSubGraphIDToHandle(identifier, arHandle))
    {
        NiPointer<BSSubBehaviorGraphSingletonData> spsubGraphData;
        bool bNewGraph = false;
        {
            BSAutoLock<BSSpinLock> lock(InternalsLock);
            if (SubBehaviorMap.GetAt(arHandle, spsubGraphData))
            {
                if (spsubGraphData)
                    ++spsubGraphData->usUseCount;
            }
            else
            {
                spsubGraphData = new BSSubBehaviorGraphSingletonData(arePriorityC, arGraphFilenameC, arAnimationPathAC,
                    LastItem(SubBehaviorIDSetA), identifier);
                --SubBehaviorIDSetA.size;
                SubBehaviorMap.SetAt(arHandle, spsubGraphData);
                bNewGraph = true;
            }
        }
        if (bNewGraph)
        {
            spsubGraphData->RequestAdditionalFiles(arAddtionalFileToRequestAC);
            pIOManager->AddTask(spsubGraphData);
        }
        bResult = true;
    }
    return bResult;
}
}   // namespace f4m_141710ae0

// @f4 0x141710f90
// BSSubBehaviorGraphSingleton::GetDataIfLoaded   bssubbehaviorgraphsingleton.cpp:431
namespace f4m_141710fa0 {
namespace BSCRC32
{
void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiValue, unsigned int auiStart);
}

// src: PC_PDB_2019 (IO_TASK_PRIORITY)
enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_INVALID = 7
};

// src: PC_PDB_2019 (IOTask: vtable, the scheduling key at 0x08, the count at 0x30)
class IOTask
{
public:
    virtual ~IOTask();
    virtual void GetDescription();
    virtual void Process();
    virtual void Run() = 0;
    virtual void Cancel();
    virtual void PostProcess();
    virtual void PostProcess2();
    virtual void Requeue(IO_TASK_PRIORITY aePriority);   // slot 7

    // The priority is the top byte of the scheduling key.
    IO_TASK_PRIORITY GetPriority() const { return static_cast<IO_TASK_PRIORITY>(iKey >> 56); }

    void IncRefCount() { _InterlockedIncrement(&iRefCount); }
    void DecRefCount()
    {
        if (!_InterlockedDecrement(&iRefCount))
            delete this;
    }

    unsigned __int64 iKey;              // 0x08
    IOTask* pLeft;                      // 0x10
    IOTask* pRight;                     // 0x18
    IOTask** ppRoot;                    // 0x20
    unsigned __int64 uiParentAndBlack;  // 0x28
    long iRefCount;                     // 0x30
    int eState;                         // 0x34
    bool bPausable;                     // 0x38
};

template <class T>
struct ArrayLayout : BSTArrayHeapAllocator, BSTArrayBase {};

// src: PC_PDB_2019 (SharedBehaviorGraphData)
struct SharedBehaviorGraphData
{
    // Only the layout of the embedded containers is needed here.
    struct MapStorage
    {
        unsigned __int64 allocator;
        unsigned int reserved, capacity, freeCount, lastFree;
        void* sentinel;
        unsigned __int64 allocatorState;
        void* entries;
    };
    MapStorage AnimationBindingMap;
    MapStorage mNameToEventID;
    MapStorage mNameToVariableID;
    MapStorage mNameToCharacterPropertyID;
    class hkbBehaviorGraph* pRootSubGraph;
    unsigned char LoadedSubBehaviorA[0x18];
    MapStorage StateMachineTemplateMap;
    class BShkbGlobalTransitionData* spGlobalTransitionData;
};

// src: PC_PDB_2019 (BSSubBehaviorGraphSingletonData)
class BSSubBehaviorGraphSingletonData : public IOTask
{
public:
    SharedBehaviorGraphData SharedData;   // 0x40
    class QueuedSubBehaviorHandles* spSubBehaviorHandles;
    ArrayLayout<BSFixedString> LoadedBehaviorFileA;
    ArrayLayout<BSFixedString> AnimationPathA;
    const BSFixedString GraphNameC;
    const unsigned __int64 IdentifierC;
    unsigned short usUseCount;
    unsigned char ucID;
    bool bFinishedLoading;                // 0x1a3
    bool bFoundSubgraphFilenames;
};

// src: PC_PDB_2019 (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(const NiPointer& arOther)
    {
        T* pOld = m_pObject;
        if (pOld != arOther.m_pObject)
        {
            m_pObject = arOther.m_pObject;
            if (m_pObject)
                m_pObject->IncRefCount();
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (SubgraphHandle)
struct SubgraphHandle
{
    unsigned __int64 ulHandle;
};

// src: PC_PDB_2019 (BSTScatterTableEntry<SubgraphHandle,NiPointer<BSSubBehaviorGraphSingletonData>,BSTScatterTableDefaultKVStorage>)
struct SubBehaviorEntry
{
    SubgraphHandle key;                              // 0x00
    NiPointer<BSSubBehaviorGraphSingletonData> value;   // 0x08
    SubBehaviorEntry* pNext;                         // 0x10
};

// src: PC_PDB_2019 (BSTScatterTableKernel: the capacity at 0x04, the sentinel at 0x10)
class SubBehaviorKernel
{
public:
    // src: PC_PDB_2019 (BSTScatterTableKernel<...>::GetAt<NiPointer<BSSubBehaviorGraphSingletonData> >, kept copy 0x141711ef0)
    bool GetAt(const SubBehaviorEntry* apTable, unsigned int auiHashValue, const SubgraphHandle& aKey,
        NiPointer<BSSubBehaviorGraphSingletonData>& aValue) const
    {
        const SubBehaviorEntry* pFound = 0;
        if (apTable)
        {
            const SubBehaviorEntry* pEntry = &apTable[auiHashValue & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                const SubgraphHandle key = aKey; // Q14: Copy the search key once before walking the chain.
                do
                {
                    if (pEntry->key.ulHandle == key.ulHandle)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        const bool bFound = pFound != 0;
        if (bFound)
            aValue = pFound->value;
        return bFound;
    }

    unsigned int uiPad00;                // 0x00
    unsigned int uiCapacity;             // 0x04
    unsigned int uiFree;                 // 0x08
    unsigned int uiLastFree;             // 0x0c
    SubBehaviorEntry* pSentinel;         // 0x10
};

// src: PC_PDB_2019 (BSTHashMap<SubgraphHandle,NiPointer<BSSubBehaviorGraphSingletonData>,BSTDefaultScatterTable>)
class SubBehaviorMap
{
public:
    bool GetAt(const SubgraphHandle& aKey, NiPointer<BSSubBehaviorGraphSingletonData>& aValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aKey.ulHandle, 0);
        return kKernel.GetAt(pEntries, uiHash, aKey, aValue);
    }

    unsigned __int64 uiPad00;            // 0x00
    SubBehaviorKernel kKernel;           // 0x08
    unsigned __int64 uiAllocatorPad;     // 0x20
    SubBehaviorEntry* pEntries;          // 0x28
};

// src: PC_PDB_2019 (BSSubBehaviorGraphSingleton)
class BSSubBehaviorGraphSingleton
{
public:
    const SharedBehaviorGraphData* GetDataIfLoaded(const SubgraphHandle& arHandleC, const IO_TASK_PRIORITY& arePriorityC) const;

    unsigned __int64 uiSingletonPad;     // 0x00
    SubBehaviorMap SubBehaviorMap;       // 0x08
    ArrayLayout<unsigned char> ucIDSetA;
    mutable BSSpinLock InternalsLock;    // 0x50
};

// src: PC_PDB_2019 0x141710fa0
const SharedBehaviorGraphData* BSSubBehaviorGraphSingleton::GetDataIfLoaded(const SubgraphHandle& arHandleC,
    const IO_TASK_PRIORITY& arePriorityC) const
{
    const SharedBehaviorGraphData* pData = 0;
    BSAutoLock<BSSpinLock> kLock(InternalsLock);
    NiPointer<BSSubBehaviorGraphSingletonData> spData;
    if (SubBehaviorMap.GetAt(arHandleC, spData))
    {
        // Q14: Select the loaded data or null before checking priority.
        pData = spData && spData->bFinishedLoading ? &spData->SharedData : 0;
        if (!pData && spData && arePriorityC != IO_TASK_PRIORITY_INVALID && spData->GetPriority() > arePriorityC)
            spData->Requeue(arePriorityC);
    }
    return pData;
}
}   // namespace f4m_141710fa0

// @f4 0x141711370
// `anonymous namespace'::AddSubBehaviorGraphSingletonDataToQueue   bssubbehaviorgraphsingleton.cpp:257
namespace f4m_141711380 {
// src: PC_PDB_2019 0x141711380 (function name, parameter and the iterator local)
// src: PDB 1.10.155 (class, struct, member, method and layout names of the stand-in types; untouched ranges are gaps named by their offset; template parameter and typedef names are ours)

// src: PDB 1.10.155 (enumeration IO_TASK_PRIORITY)
enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_CRITICAL = 0,
    IO_TASK_PRIORITY_VERY_HIGH = 1,
    IO_TASK_PRIORITY_HIGH = 2,
    IO_TASK_PRIORITY_MID = 3,
    IO_TASK_PRIORITY_LOW = 4,
    IO_TASK_PRIORITY_VERY_LOW = 5,
    IO_TASK_PRIORITY_COUNT = 6,
    IO_TASK_PRIORITY_INVALID = 7,
    IO_TASK_PRIORITY_HIGHEST = 0,
    IO_TASK_PRIORITY_LOWEST = 5
};

// src: PDB 1.10.155 (enumeration BS_TASK_STATE)
enum BS_TASK_STATE
{
    BS_TASK_STATE_PENDING = 0,
    BS_TASK_STATE_QUEUED = 1,
    BS_TASK_STATE_MOVING = 2,
    BS_TASK_STATE_RUNNING = 3,
    BS_TASK_STATE_FINISHED = 4,
    BS_TASK_STATE_COMPLETED = 5,
    BS_TASK_STATE_CANCELED = 6,
    BS_TASK_STATE_POST_PROCESSING = 7,
    BS_TASK_STATE_FORCE_DWORD = 0x7fffffff
};

class hkbBehaviorGraph;
class hkbStateMachine;
class BShkbGlobalTransitionData;

// src: PDB 1.10.155 (struct template: Acquire and Release with their parameter, over the Havok reference count)
template <class T>
struct BSTSmartPointerHavokRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr)
            apPtr->addReference();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr)
            apPtr->removeReference();
    }
};

// src: PDB 1.10.155 (class template: the member, the constructors, the destructor, the assignments, GetPtr and the dereference)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(RefCountPolicy<T>::Acquire(arspOther.pPtr)) {}
    BSTSmartPointer(T* apPtr) : pPtr(RefCountPolicy<T>::Acquire(apPtr)) {}
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(const BSTSmartPointer& arspOther)
    {
        if (arspOther.pPtr != pPtr)
        {
            T* pOldPtr = pPtr;
            pPtr = RefCountPolicy<T>::Acquire(arspOther.pPtr);
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    const BSTSmartPointer& operator=(T* apPtr)
    {
        if (apPtr != pPtr)
        {
            T* pOldPtr = pPtr;
            pPtr = RefCountPolicy<T>::Acquire(apPtr);
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    T* GetPtr() const { return pPtr; }
    T* operator->() const { return pPtr; }
    bool operator!() const { return pPtr == 0; }

    T* pPtr;
};

// src: PDB 1.10.155 (class hkaAnimationBinding: base, the size 0x58; untouched members are a gap named by their offset)
class hkaAnimationBinding : public hkReferencedObject
{
public:
    uint8_t unknown010[0x48];
};

// src: PDB 1.10.155 (class hkbAnimationBindingWithTriggers: base, the binding member at its offset, the size 0x30; the untouched tail is a gap named by its offset)
class hkbAnimationBindingWithTriggers : public hkReferencedObject
{
public:
    hkRefPtr<hkaAnimationBinding> m_binding;
    uint8_t unknown018[0x18];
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

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: the protected key-value storage base, the link, the destructor, QKey and QValue)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    ~BSTScatterTableEntry() { pNext = 0; }

    const TLookup& QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }

    BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155 (struct template BSTScatterTableHeapAllocator: Deallocate)
template <class TEntry>
struct BSTScatterTableHeapAllocator
{
    void Deallocate(TEntry* apBlock) const { MemoryManager::Instance().Deallocate(apBlock, false); }
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& aKey) const;
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; the typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator, unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TLookup LookupType;
    typedef TStored StoredType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases, the members, NoOpFunctor, IsEmptySlot and GetOccupied)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::EntryType EntryType;

    // BSTScatterTableKernel<...>::NoOpFunctor for the state-machine map (src: PDB 1.10.155): the shared map names a sibling instance at this address, so this instance names its placeholder.
    static void BSTScatterTableKernel_NoOpFunctor(const typename TTraits::LookupType&, const typename TTraits::StoredType&);
    // src: PDB 1.10.155 (BSTScatterTableKernel<...>::NoOpFunctor: the static member that does nothing)
    static void NoOpFunctor(const typename TTraits::LookupType&, const typename TTraits::StoredType&);

    static bool IsEmptySlot(EntryType* apCurr, const EntryType* apEnd)
    {
        return apCurr < apEnd && apCurr->pNext == 0;
    }

    static EntryType* GetOccupied(EntryType* apBegin, const EntryType* apEnd)
    {
        while (IsEmptySlot(apBegin, apEnd))
            ++apBegin;
        return apBegin;
    }

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases, the table, the nested iterators, BeginImpl, EndImpl, GetValueImpl, ClearImpl and KillTable)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::EntryType EntryType;

    struct ConstIterator
    {
        ConstIterator() : pCurr(0), pEnd(0) {}
        ConstIterator(EntryType* apCurr, const EntryType* apEnd) : pCurr(apCurr), pEnd(apEnd) {}
        ~ConstIterator() {}

        bool IsEmptySlot() const { return pCurr < pEnd && pCurr->pNext == 0; }
        bool operator!=(const ConstIterator& arOther) const { return pCurr != arOther.pCurr; }
        ConstIterator& operator++()
        {
            do { ++pCurr; } while (IsEmptySlot());
            return *this;
        }

        EntryType* pCurr;
        const EntryType* pEnd;
    };

    struct Iterator : public ConstIterator
    {
        Iterator() : ConstIterator() {}
        Iterator(EntryType* apCurr, const EntryType* apEnd) : ConstIterator(apCurr, apEnd) {}

        Iterator& operator++()
        {
            ConstIterator::operator++();
            return *this;
        }
    };

protected:
    Iterator BeginImpl()
    {
        EntryType* pCurr = 0;
        const EntryType* pEnd = 0;
        if (pTable)
        {
            pEnd = &pTable[this->uiSize];
            pCurr = this->GetOccupied(pTable, pEnd);
        }
        return Iterator(pCurr, pEnd);
    }

    Iterator EndImpl()
    {
        EntryType* pEnd = pTable ? &pTable[this->uiSize] : 0;
        return Iterator(pEnd, pEnd);
    }

    void GetValueImpl(const ConstIterator& arIterator, typename TTraits::ValueType& aValue) const
    {
        if (arIterator.pCurr)
            aValue = arIterator.pCurr->QValue();
    }

    void ClearImpl(bool abFreeMemory) { KillTable(BSTScatterTableKernel<TTraits>::NoOpFunctor, abFreeMemory); }

private:
    template <class TFunctor>
    void KillTable(TFunctor& aFunctor, bool abFreeMemory)
    {
        EntryType* pEntry = pTable;
        if (pEntry)
        {
            unsigned int uiCount = this->uiSize;
            while (uiCount--)
            {
                if (pEntry->pNext)
                {
                    aFunctor(pEntry->QKey(), pEntry->QValue());
                    pEntry->~EntryType();
                }
                ++pEntry;
            }
            if (abFreeMemory)
            {
                this->Deallocate(pTable);
                this->uiSize = 0;
                pTable = 0;
            }
        }
        else
        {
            this->uiSize = 0;
        }
        this->uiFree = this->uiSize;
        this->uiLastFree = this->uiSize;
    }

public:
    EntryType* pTable;
};

// src: PDB 1.10.155 (class template BSTScatterTable: the base)
template <class TLookup, class TStored, template <class, class> class TStorage, template <class> class THashPolicy,
          template <class> class TAllocator, unsigned int CHUNK>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TStorage, THashPolicy<TLookup>,
                                                                              TAllocator<BSTScatterTableEntry<TLookup, TStored, TStorage> >, CHUNK> >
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
    typedef TLookup LookupType;
    typedef TStored StoredType;
    typedef TTable TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase: the bases, Clear, begin, end and GetValue)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    typedef typename TTraits::TableType::Iterator Iterator;
    typedef typename TTraits::TableType::ConstIterator ConstIterator;

    void Clear(bool abFreeMemory) { this->ClearImpl(abFreeMemory); }

    Iterator begin() { return this->BeginImpl(); }
    Iterator end() { return this->EndImpl(); }

    void GetValue(const ConstIterator& arIterator, typename TTraits::StoredType& aValue) const
    {
        this->GetValueImpl(arIterator, aValue);
    }
};

// src: PDB 1.10.155 (class template BSTHashMap: base)
template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

// src: PDB 1.10.155 (class IOTask: virtual slots, members at their offsets, the size 0x40, IncRefCount and DecRefCount)
class IOTask
{
public:
    IOTask(IO_TASK_PRIORITY aePriority, bool abPausable);
    virtual ~IOTask();
    virtual bool GetDescription(char* apDescription, unsigned int aiSize) const;
    virtual void Run();
    virtual void Finish() = 0;
    virtual void Cancel(BS_TASK_STATE aeState, void* apTaskOwner);
    virtual bool Process();
    virtual void PostProcess();
    virtual void Requeue(IO_TASK_PRIORITY aeNewPriority);
    virtual void GenerateKey();
    virtual bool TryCompleteTask();

    void IncRefCount() { _InterlockedIncrement((long*)&iRefCount); }
    void DecRefCount()
    {
        long lRefCount = _InterlockedDecrement((long*)&iRefCount);   // Q14: the decrement result, kept for the bytes (the PDB lists no such local); 630 B with it (exact), 630 B without it with 6 bytes differing
        if (lRefCount == 0)
            delete this;
    }

    unsigned __int64 iKey;
    uint8_t unknown010[0x20];
    volatile int iRefCount;
    BS_TASK_STATE eState;
    const bool bPausable;
    uint8_t unknown039[7];
};

// src: PDB 1.10.155 (class template NiPointer: the member, the constructors, the destructor, the assignments, the conversion and the dereference)
template <class TObject>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(TObject* apObject) : m_pObject(apObject) { if (apObject) apObject->IncRefCount(); }
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { m_pObject = Acquire(arPtr.m_pObject); }
    ~NiPointer() { Release(m_pObject); }

    NiPointer& operator=(const NiPointer& arPtr)
    {
        if (m_pObject != arPtr.m_pObject)
        {
            TObject* pOldObject = m_pObject;
            m_pObject = Acquire(arPtr.m_pObject);
            Release(pOldObject);
        }
        return *this;
    }

    NiPointer& operator=(TObject* apObject)
    {
        if (m_pObject != apObject)
        {
            TObject* pOldObject = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOldObject);
        }
        return *this;
    }

    operator TObject*() const { return m_pObject; }
    TObject* operator->() const { return m_pObject; }
    TObject& operator*() const { return *m_pObject; }
    TObject* getPtr() const { return m_pObject; }
    bool operator!() const { return m_pObject == 0; }

protected:
    TObject* Acquire(TObject* apObject) { if (apObject) apObject->IncRefCount(); return apObject; }
    void Release(TObject* apObject) { if (apObject) apObject->DecRefCount(); }

    TObject* m_pObject;
};

namespace
{
// src: PDB 1.10.155 (class QueuedSubBehaviorHandles: base IOTask through its collection bases, the size 0xe8; untouched members are a gap named by their offset)
class QueuedSubBehaviorHandles : public IOTask
{
public:
    uint8_t unknown040[0xa8];
};
}

// src: PDB 1.10.155 (struct template BSTArray over the kit's allocator and base: Clear with its parameter)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    void Clear(bool abFreeMemory);
};

// src: PDB 1.10.155 (class BSTSmallArrayHeapAllocatorCore: members, Initialize, QAllocSize, QBuffer and the buffer union)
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

    void Deallocate();

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// src: PDB 1.10.155 (class template BSTSmallArrayHeapAllocator: the buffer union, the constructor, QBuffer and QAllocSize)
template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    BSTSmallArrayHeapAllocator() { ExtendedBuffer.Core.Initialize(); }

    unsigned int QAllocSize() const { return ExtendedBuffer.Core.QAllocSize(); }
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }
    void Deallocate() { ExtendedBuffer.Core.Deallocate(); }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        uint8_t unknown000[BufferBytes + 0x8];
    } ExtendedBuffer;
};

// src: PDB 1.10.155 (class template BSTSmallArray: base, the default constructor)
template <class T, unsigned int ItemCount>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * ItemCount> >
{
public:
    BSTSmallArray() {}
};

// src: PDB 1.10.155 (struct LoadedBehavior: the member)
struct LoadedBehavior
{
    BSTSmartPointer<hkbBehaviorGraph, BSTSmartPointerHavokRefCount> spLoadedBehavior;
};

// src: PDB 1.10.155 (struct SubgraphIdentifier: the member)
struct SubgraphIdentifier
{
    unsigned __int64 ulIdentifier;
};

// src: PDB 1.10.155 (struct SharedBehaviorGraphData: members at their offsets, the size 0x118)
struct SharedBehaviorGraphData
{
    BSTHashMap<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers, BSTSmartPointerHavokRefCount>, BSTDefaultScatterTable> AnimationBindingMap;
    BSTHashMap<BSFixedString, int, BSTDefaultScatterTable> mNameToEventID;
    BSTHashMap<BSFixedString, int, BSTDefaultScatterTable> mNameToVariableID;
    BSTHashMap<BSFixedString, int, BSTDefaultScatterTable> mNameToCharacterPropertyID;
    hkbBehaviorGraph* pRootSubGraph;
    BSTSmallArray<LoadedBehavior, 1> LoadedSubBehaviorA;
    BSTHashMap<unsigned short, hkbStateMachine*, BSTDefaultScatterTable> StateMachineTemplateMap;
    BSTSmartPointer<BShkbGlobalTransitionData, BSTSmartPointerHavokRefCount> spGlobalTransitionData;
};

// src: PDB 1.10.155 (class BSSubBehaviorGraphSingletonData: base, virtual overrides, members at their offsets, the size 0x1a8)
class BSSubBehaviorGraphSingletonData : public IOTask
{
public:
    virtual ~BSSubBehaviorGraphSingletonData();
    virtual void Run();
    virtual void Finish();
    virtual void Cancel(BS_TASK_STATE aeState, void* apTaskOwner);

    SharedBehaviorGraphData SharedData;
    NiPointer<QueuedSubBehaviorHandles> spSubBehaviorHandles;
    BSTArray<BSFixedString, BSTArrayHeapAllocator> LoadedBehaviorFileA;
    BSTArray<BSFixedString, BSTArrayHeapAllocator> AnimationPathA;
    const BSFixedString GraphNameC;
    const SubgraphIdentifier IdentifierC;
    unsigned short usUseCount;
    unsigned char ucID;
    bool bFinishedLoading;
    bool bFoundSubgraphFilenames;
    uint8_t unknown1a5[3];
};

// The state-machine map's instance of the kernel's NoOpFunctor has no shared-map name, so this instance's ClearImpl
// names its placeholder (src: PDB 1.10.155 for ClearImpl and NoOpFunctor).
template <>
inline void BSTScatterTableBase<BSTScatterTableTraits<unsigned short, hkbStateMachine*, BSTScatterTableDefaultKVStorage,
                                                       BSTScatterTableDefaultHashPolicy<unsigned short>,
                                                       BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, hkbStateMachine*, BSTScatterTableDefaultKVStorage> >,
                                                       8> >::ClearImpl(bool abFreeMemory)
{
    KillTable(BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, hkbStateMachine*, BSTScatterTableDefaultKVStorage,
                                                           BSTScatterTableDefaultHashPolicy<unsigned short>,
                                                           BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, hkbStateMachine*, BSTScatterTableDefaultKVStorage> >,
                                                           8> >::BSTScatterTableKernel_NoOpFunctor,
              abFreeMemory);
}

namespace UniqueBehaviorServer
{
// src: PC_PDB_2019 0x141717990 (ReturnBehaviors with its parameter)
void ReturnBehaviors(const BSTSmallArray<LoadedBehavior, 1>& arBehaviorToReturnA);
}

template <class TQueuePolicy>
class DoNothingCleanupPolicy;
template <class TQueuePolicy>
class DoNothingProcessPolicy;
template <class TQueuePolicy>
class DoNothingPostCleanupPolicy;

namespace
{
// src: PDB 1.10.155 (struct BSSubBehaviorGraphSingletonDataQueuePolicy: the item type and the queue size)
struct BSSubBehaviorGraphSingletonDataQueuePolicy
{
    typedef NiPointer<BSSubBehaviorGraphSingletonData> ItemType;
    enum { QueueSizeC = 64 };
};
}

// src: PDB 1.10.155 (class template CleanupQueue: the size 0xf80; untouched members are a gap named by their offset)
template <class TQueuePolicy, template <class> class CleanupPolicy, template <class> class ProcessPolicy,
          template <class> class PostCleanupPolicy>
class CleanupQueue
{
public:
    uint8_t unknown000[0xf80];
};

typedef CleanupQueue<BSSubBehaviorGraphSingletonDataQueuePolicy, DoNothingCleanupPolicy, DoNothingProcessPolicy,
                     DoNothingPostCleanupPolicy> SubBehaviorCleanupQueue;

class IDDQueueCollection;

// The IDDQueueCollection singleton's instance pointer, read at its use through its placeholder because the checker binds only
// placeholders: the zero-initialised static of its QInstancePtr (src: PDB 1.10.155).
extern IDDQueueCollection* DAT_145a73d10;
// The cleanup queue singleton's instance pointer, read at its use through its placeholder for the same reason (src: PDB 1.10.155).
extern SubBehaviorCleanupQueue* DAT_145b04780;

// src: PDB 1.10.155 (class IDDQueueCollection: the virtual slot, the size 0x20; the member template AddToQueue with its parameters)
class IDDQueueCollection
{
public:
    virtual bool IsDeletingDefferred() const = 0;

    template <class T, class TQueue>
    void AddToQueue(const T& aObject, TQueue& aQueue);

    uint8_t unknown008[0x18];
};

namespace
{
// src: PC_PDB_2019 0x141711380
void AddSubBehaviorGraphSingletonDataToQueue(NiPointer<BSSubBehaviorGraphSingletonData> aspSubBehaviorData)
{
    if (aspSubBehaviorData)
    {
        if (aspSubBehaviorData->bFinishedLoading)
            UniqueBehaviorServer::ReturnBehaviors(aspSubBehaviorData->SharedData.LoadedSubBehaviorA);
        aspSubBehaviorData->SharedData.LoadedSubBehaviorA.Clear(true);
        aspSubBehaviorData->SharedData.StateMachineTemplateMap.Clear(false);
        aspSubBehaviorData->SharedData.pRootSubGraph = 0;
        BSTHashMap<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers, BSTSmartPointerHavokRefCount>, BSTDefaultScatterTable>::Iterator itbinding = aspSubBehaviorData->SharedData.AnimationBindingMap.begin();
        for (; itbinding != aspSubBehaviorData->SharedData.AnimationBindingMap.end(); ++itbinding)
        {
            BSTSmartPointer<hkbAnimationBindingWithTriggers, BSTSmartPointerHavokRefCount> spBinding;
            aspSubBehaviorData->SharedData.AnimationBindingMap.GetValue(itbinding, spBinding);
            if (spBinding.GetPtr())
                spBinding->m_binding = 0;
        }
        aspSubBehaviorData->spSubBehaviorHandles = 0;
        if (DAT_145a73d10)
            DAT_145a73d10->AddToQueue(aspSubBehaviorData, *DAT_145b04780);
    }
}
}
}   // namespace f4m_141711380

// @f4 0x141711820
// BSTArray<BSFixedString,BSTArrayHeapAllocator>::BSTArray<BSFixedString,BSTArrayHeapAllocator><BSFixedString,BSTObjectArenaScrapAlloc,32>   bstarray.inl:140
namespace f4m_141711830 {
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x141711830 (function name, parameter)
// src: PDB 1.10.155 (class, struct, member, method and layout names of the stand-in types; template parameter names are ours)

// src: PDB 1.10.155 (class ScrapHeap, only as declared here)
class ScrapHeap;

// src: PDB 1.10.155 (struct BSTObjectArenaScrapAllocBase: member, the constructors, the size 0x8)
struct BSTObjectArenaScrapAllocBase
{
    BSTObjectArenaScrapAllocBase(ScrapHeap* apScrapHeap);
    BSTObjectArenaScrapAllocBase();
    ~BSTObjectArenaScrapAllocBase();

    ScrapHeap* pScrapHeap;
};

// src: PDB 1.10.155 (struct BSTObjectArenaScrapAlloc: base, the constructors, the assignment, the size 0x8)
struct BSTObjectArenaScrapAlloc : private BSTObjectArenaScrapAllocBase
{
    BSTObjectArenaScrapAlloc(const BSTObjectArenaScrapAlloc&);
    BSTObjectArenaScrapAlloc();
    ~BSTObjectArenaScrapAlloc();
    const BSTObjectArenaScrapAlloc& operator=(const BSTObjectArenaScrapAlloc&);
};

// src: PDB 1.10.155 (class template BSTObjectArena: base, the nested Page and Iterator, members at their offsets, the size 0x40)
template <class T, class TAllocator, unsigned int PageItems>
class BSTObjectArena : protected TAllocator
{
public:
    struct Page
    {
        char cBuffer[256];
        Page* pNext;
    };

    struct Iterator
    {
        Iterator(T* apCurrPos, Page* apCurrPage) : pCurrPos(apCurrPos), pCurrPage(apCurrPage) {}
        bool operator!=(const Iterator& arOther) const { return pCurrPos != arOther.pCurrPos; }
        T& operator*() const { return *pCurrPos; }
        Iterator& operator++()
        {
            ++pCurrPos;
            if (pCurrPos >= reinterpret_cast<T*>(pCurrPage->cBuffer + 256))
            {
                pCurrPage = pCurrPage->pNext;
                if (pCurrPage)
                    pCurrPos = reinterpret_cast<T*>(pCurrPage->cBuffer);
            }
            return *this;
        }

        T* pCurrPos;
        Page* pCurrPage;
    };

    Iterator begin() const
    {
        return pCurrHeadPos == pCurrAddPos ? end() : Iterator(pHead ? reinterpret_cast<T*>(pCurrHeadPos) : 0, pHead);
    }

    Iterator end() const
    {
        T* pPos = reinterpret_cast<T*>(pCurrAddPos);
        if (pCurr && pPos >= reinterpret_cast<T*>(pCurr->cBuffer + 256) && pCurr->pNext)
            pPos = reinterpret_cast<T*>(pCurr->pNext);
        return Iterator(pPos, 0);
    }

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

// src: PDB 1.10.155 (class template BSTArray over the kit's allocator and base: the arena constructor declared, InitialReserve, AddUninitialized, operator[])
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    template <class TArenaElement, class TArenaAllocator, unsigned int ArenaPageItems>
    BSTArray(const BSTObjectArena<TArenaElement, TArenaAllocator, ArenaPageItems>& aCopy);

    bool InitialReserve(unsigned int aiReserveSize)
    {
        return BSTArrayBase::InitialReserve(BSTArrayAllocatorFunctor<TAllocator>(this), aiReserveSize, sizeof(T));
    }

    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<TAllocator>(this), this->QAllocSize(), sizeof(T));
    }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
};

// src: PC_PDB_2019 0x141711830
template <class T, class TAllocator>
template <class TArenaElement, class TArenaAllocator, unsigned int ArenaPageItems>
BSTArray<T, TAllocator>::BSTArray(const BSTObjectArena<TArenaElement, TArenaAllocator, ArenaPageItems>& aCopy)
{
    InitialReserve(aCopy.Size);
    for (typename BSTObjectArena<TArenaElement, TArenaAllocator, ArenaPageItems>::Iterator iter = aCopy.begin(), iterEnd = aCopy.end(); iter != iterEnd; ++iter)
    {
        const unsigned int uiIndex = AddUninitialized();
        if (uiIndex != 0xffffffff)
        {
            BSFixedString* pItem = &(*this)[uiIndex];
            if (pItem)
                new (pItem) BSFixedString(*iter);
        }
    }
}

template BSTArray<BSFixedString, BSTArrayHeapAllocator>::BSTArray(const BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>&);
}   // namespace f4m_141711830

// @f4 0x141712160
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<hkbAnimationBindingWithTriggers,BSTSmartPointerHavokRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<B   bstscattertable.h:962
namespace f4m_141712170 {
extern void BSFixedString_dtor(void* str);
extern void MemoryManager_UpdateInitState(void* mgr, uint32_t* initState);
extern void MemoryManager_Deallocate(void* mgr, void* ptr, bool aligned);

extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

__forceinline void BSFree_141712170(void* p) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, p, false);
}

struct FixedStr_141712170 {
    uint64_t data;
    __forceinline ~FixedStr_141712170() {
        BSFixedString_dtor(this);
    }
};

struct HkObj_141712170 {
    virtual ~HkObj_141712170();
    virtual void vf1();
    virtual void vf2();
    virtual void OnZeroRef();
    union {
        struct {
            uint16_t refCount;
            uint16_t memSizeAndFlags;
        };
        volatile long memAndRef;
    };
};

struct HkPtr_141712170 {
    HkObj_141712170* ptr;

    __forceinline ~HkPtr_141712170() {
        HkObj_141712170* p = ptr;
        if (p && p->memSizeAndFlags != 0) {
            long prev;
            long nextVal;
            do {
                prev = p->memAndRef;
                nextVal = prev ^ ((prev ^ (prev - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&p->memAndRef, nextVal, prev) != prev);
            if ((uint16_t)nextVal == 0) {
                p->OnZeroRef();
            }
        }
    }
};

struct ScatterEntry_141712170 {
    FixedStr_141712170 key;
    HkPtr_141712170 value;
    ScatterEntry_141712170* next;

    __forceinline ~ScatterEntry_141712170() {
        next = 0;
    }
};

typedef void (*Callback_141712170)(const FixedStr_141712170&, const HkPtr_141712170&);

struct ScatterTableBase_141712170 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_141712170* sentinel;
    uint64_t unk18;
    ScatterEntry_141712170* entries;

    void KillTable(Callback_141712170 fn, bool freeMem);
};

// src: PC_PDB_2019 0x141712170
void ScatterTableBase_141712170::KillTable(Callback_141712170 fn, bool freeMem) {
    ScatterEntry_141712170* cur = entries;
    if (cur) {
        uint32_t rem = capacity;
        while (rem) {
            --rem;
            if (cur->next) {
                fn(cur->key, cur->value);
                cur->~ScatterEntry_141712170();
            }
            ++cur;
        }
        if (freeMem) {
            BSFree_141712170(entries);
            capacity = 0;
            entries = 0;
        }
    } else {
        capacity = 0;
    }
    freeCount = capacity;
    lastFreeIndex = capacity;
}
}   // namespace f4m_141712170

// @f4 0x141712700
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<hkbAnimationBindingWithTriggers,BSTSmartPointerHavokRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy   bstscattertable.h:438
namespace f4m_141712710 {
struct FixedStr_141712710 { void* pData; };
struct ValPtr_141712710 { void* ptr; };
struct ScatterEntry_141712710;

extern "C" {
void BSTScatterTableEntry_ctor(ScatterEntry_141712710* dst, ScatterEntry_141712710* next, const FixedStr_141712710* key, const ValPtr_141712710* value);
void BSTSmartPointer_op_assign(ValPtr_141712710* dst, const ValPtr_141712710* src);
}

struct ScatterEntry_141712710 {
    FixedStr_141712710 key;
    ValPtr_141712710 value;
    ScatterEntry_141712710* next;
    __forceinline ScatterEntry_141712710(ScatterEntry_141712710* nextEntry, const FixedStr_141712710& newKey, const ValPtr_141712710& newValue) {
        BSTScatterTableEntry_ctor(this, nextEntry, &newKey, &newValue);
    }
};

struct ScatterTable_141712710;
extern ScatterEntry_141712710* BSTScatterTableKernel_GetNewEntry_2(ScatterTable_141712710* table, ScatterEntry_141712710* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable_141712710 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_141712710* sentinel;
    bool SetAt(ScatterEntry_141712710* entries, uint32_t hash, const FixedStr_141712710* key, const ValPtr_141712710* value);
};

// src: PC_PDB_2019 0x141712710
bool ScatterTable_141712710::SetAt(ScatterEntry_141712710* entries, uint32_t hash, const FixedStr_141712710* key, const ValPtr_141712710* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_141712710* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_141712710(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_141712710* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    BSTSmartPointer_op_assign(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_141712710* freeEntry = BSTScatterTableKernel_GetNewEntry_2(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key.pData, 0);
                    ScatterEntry_141712710* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_141712710(entry->next, *key, *value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_141712710), entry, sizeof(ScatterEntry_141712710));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_141712710(sentinel, *key, *value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141712710

// @f4 0x141713770
// BSTScatterTableDefaultKVStorage<BSFixedString,BSTSmartPointer<hkbAnimationBindingWithTriggers,BSTSmartPointerHavokRefCount> >::~BSTScatterTableDefaultKVStorage<BSFixedString,BSTSmartPointer<hkbAnimati
namespace f4m_141713780 {
// src: PC_PDB_2019 0x141713780
// A BSFixedString owns a string-table entry released by the engine's destructor.
class BSFixedString {
public:
    ~BSFixedString();
};

// Havok reference-counted objects keep a 16-bit count and a 16-bit flag word together.
class hkbAnimationBindingWithTriggers {
public:
    void** vftable;
    unsigned short refCount;
    unsigned short flags;
};

struct BSTSmartPointerHavokRefCount {};

template <class T, class Policy>
class BSTSmartPointer {
public:
    T* ptr;
};

template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage {
    Key Key;
    Value Value;
    ~BSTScatterTableDefaultKVStorage();
};

// The storage releases its value before the string key is destroyed.
template <class Key, class Value>
BSTScatterTableDefaultKVStorage<Key, Value>::~BSTScatterTableDefaultKVStorage()
{
    hkbAnimationBindingWithTriggers* value = (hkbAnimationBindingWithTriggers*)this->Value.ptr;
    if (value && value->flags) {
        unsigned long current, updated;
        do {
            current = *(unsigned long*)&value->refCount;
            updated = current ^ (((unsigned short)(current - 1) ^ current) & 0xfffful);
        } while (_InterlockedCompareExchange((long*)&value->refCount, (long)updated, (long)current) != (long)current);
        if ((unsigned short)updated == 0)
            ((void(__fastcall**)(hkbAnimationBindingWithTriggers*))value->vftable)[3](value);
    }
}

template struct BSTScatterTableDefaultKVStorage<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers, BSTSmartPointerHavokRefCount> >;
}   // namespace f4m_141713780

// @f4 0x141713ae0
// QueueWithOverflow<NiPointer<BSSubBehaviorGraphSingletonData>,64>::~QueueWithOverflow<NiPointer<BSSubBehaviorGraphSingletonData>,64>
namespace f4m_141713af0 {
// src: PC_PDB_2019 (BSSubBehaviorGraphSingletonData: deleted through its virtual destructor when the
// reference count at +0x30 drops to zero)
class BSSubBehaviorGraphSingletonData
{
public:
    virtual ~BSSubBehaviorGraphSingletonData();

    long& RefCount() { return *(long*)((char*)this + 0x30); }

    void DecRefCount()
    {
        long count = _InterlockedDecrement(&RefCount());
        if (count == 0)
            delete this;
    }
};

// src: modding community (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        T* pObject = m_pObject;
        if (pObject)
            pObject->DecRefCount();
    }

    T* m_pObject;
};

struct BSTObjectArenaHeapAlloc;

template <class T, class ALLOC, unsigned int PAGE_SIZE>
class BSTObjectArena
{
public:
    ~BSTObjectArena();
};

namespace BSTLocklessQueue
{
// src: PC_PDB_2019 (ObjMultiProdCons: the item slots come first)
template <class T, unsigned int SIZE, unsigned int FLAGS>
class ObjMultiProdCons
{
public:
    T Items[SIZE];
};
}

// src: PC_PDB_2019 (ItemQueue at +0, OverflowA at +0xe08)
template <class T, unsigned int SIZE>
class QueueWithOverflow
{
public:
    ~QueueWithOverflow();

    typedef BSTObjectArena<T, BSTObjectArenaHeapAlloc, 256> OverflowArena;
    OverflowArena& GetOverflowA() { return *(OverflowArena*)((char*)this + 0xe08); }

    BSTLocklessQueue::ObjMultiProdCons<T, SIZE, 0> ItemQueue;   // 00
};

// src: PC_PDB_2019 0x141713af0
template <class T, unsigned int SIZE>
QueueWithOverflow<T, SIZE>::~QueueWithOverflow()
{
    GetOverflowA().~OverflowArena();
}

template class QueueWithOverflow<NiPointer<BSSubBehaviorGraphSingletonData>, 64>;
}   // namespace f4m_141713af0

// @f4 0x141713d20
// SharedBehaviorGraphData::~SharedBehaviorGraphData
namespace f4m_141713d30 {
class hkbAnimationBindingWithTriggers;
class hkbStateMachine;
class hkbBehaviorGraph;
class BShkbGlobalTransitionData : public hkReferencedObject {};
struct BSTSmartPointerHavokRefCount {
    template<class T> static void Release(T* pointer) { pointer->removeReference(); }
};
template<class T,class RefPolicy> class BSTSmartPointer {
public:
    ~BSTSmartPointer() { if(pointer) RefPolicy::Release(pointer); }
    T* pointer;
};
typedef BSTSmartPointer<hkbAnimationBindingWithTriggers,BSTSmartPointerHavokRefCount> AnimationPointer;
void BSTScatterTableKernel_NoOpFunctor_2(const BSFixedString&,const AnimationPointer&);
struct BSTScatterTableDefaultKVStorage {};
template<class Key> struct BSTScatterTableDefaultHashPolicy {};
template<class Key,class Value,class Storage> struct BSTScatterTableEntry {};
template<class Entry> struct BSTScatterTableHeapAllocator {};
template<class Key,class Value,class Storage,class Hash,class Allocator,unsigned int Alignment> struct BSTScatterTableTraits {};
template<class Key,class Value> struct ScatterTraitsFor {
    typedef BSTScatterTableDefaultKVStorage Storage;
    typedef BSTScatterTableTraits<Key,Value,Storage,BSTScatterTableDefaultHashPolicy<Key>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key,Value,Storage> >,8> Type;
};
template<class Traits> class BSTScatterTableBase {
protected:
    ~BSTScatterTableBase();
    unsigned char tableState[40];
private:
    template<class F> void KillTable(F& callback,bool freeMemory);
};
typedef ScatterTraitsFor<BSFixedString,AnimationPointer>::Type AnimationTraits;
template<> inline BSTScatterTableBase<AnimationTraits>::~BSTScatterTableBase() { KillTable(BSTScatterTableKernel_NoOpFunctor_2,true); }
template<class Key,class Value> struct ScatterStorage : BSTScatterTableBase<typename ScatterTraitsFor<Key,Value>::Type> {};
template<class Key,class Value> struct BehaviorMap {
    unsigned char traits[8];
    ScatterStorage<Key,Value> table;
};
template<unsigned int Bytes> class BSTSmallArrayHeapAllocator {
public:
    unsigned int capacity;
    union { void* heap; unsigned char local[Bytes]; } storage;
};
void BSTArrayBase_dtor(BSTArrayBase*);
struct LoadedBehavior;
template<class T,class Allocator> class BSTArray : public Allocator {
public:
    void Clear(bool freeMemory);
    ~BSTArray() { Clear(true); BSTArrayBase_dtor(&base); }
    BSTArrayBase base;
};
struct SharedBehaviorGraphData {
    ~SharedBehaviorGraphData();
    BehaviorMap<BSFixedString,AnimationPointer> AnimationBindingMap;
    BehaviorMap<BSFixedString,int> mNameToEventID,mNameToVariableID,mNameToCharacterPropertyID;
    hkbBehaviorGraph* pRootSubGraph;
    BSTArray<LoadedBehavior,BSTSmallArrayHeapAllocator<8> > LoadedSubBehaviorA;
    BehaviorMap<unsigned short,hkbStateMachine*> StateMachineTemplateMap;
    BSTSmartPointer<BShkbGlobalTransitionData,BSTSmartPointerHavokRefCount> spGlobalTransitionData;
};
// src: PC_PDB_2019 0x141713d30
SharedBehaviorGraphData::~SharedBehaviorGraphData() {}
}   // namespace f4m_141713d30

// @f4 0x141715410
// CleanupQueue<`anonymous namespace'::BSSubBehaviorGraphSingletonDataQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::CleanupNow   ideferreddeleter.h:553
namespace f4m_141715420 {
typedef uint64_t vfunc_t(...);

extern __declspec(thread) uint32_t etMemContextS;


class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
void CleanupQueue_CleanupNow(uint64_t a1,int64_t *a2)
{
    int *v1;
    uint64_t *v3;

    MemoryContextScope ctx0(0x73);
    v3 = (uint64_t *)*a2;
    if (v3 != (uint64_t *)0x0) {
        _InterlockedIncrement((long *)&*(int *)(v3 + 6));
        v1 = (int *)(v3 + 6);
        if (_InterlockedDecrement((long *)&*v1) == 0) {
            (*(vfunc_t *)(*(vfunc_t **)*v3))(v3,1);
        }
    }
    return;
}
}   // namespace f4m_141715420

// @f4 0x141715f10
// BSTSingletonSDM<BSSubBehaviorGraphSingleton,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_141715f20 {
// addr: 0x141715fb0
// src: public symbol names (singleton teardown)

extern void BSTArrayBase_dtor(BSTArrayBase*) throw();
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*) throw();
extern void BSTScatterTableBase_dtor(void*) throw();

struct Table_141715fb0
{
    ~Table_141715fb0() { BSTScatterTableBase_dtor(this); }
    uint8_t unk00[0x28];
};

struct AllocHolder_141715fb0 : BSTArrayHeapAllocator
{
    ~AllocHolder_141715fb0() { BSTArrayHeapAllocator_dtor(this); }
};

struct BaseHolder_141715fb0 : BSTArrayBase
{
    ~BaseHolder_141715fb0() { BSTArrayBase_dtor(this); }
};

struct Array_141715fb0 : AllocHolder_141715fb0, BaseHolder_141715fb0
{
    ~Array_141715fb0()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

struct Singleton_141715fb0
{
    uint8_t unk00[0x10];
    Table_141715fb0 table;
    Array_141715fb0 array;
};

extern Singleton_141715fb0* DAT_145b03590;

void BSTSingletonSDM_KillSDM()
{
    Singleton_141715fb0* instance = DAT_145b03590;
    if (instance)
    {
        instance->~Singleton_141715fb0();
        DAT_145b03590 = 0;
    }
}
}   // namespace f4m_141715f20

// @f4 0x141715fa0
// BSTSingletonSDMBase<BSTSDMTraits<BSSubBehaviorGraphSingleton,BSTSingletonSDMOpStaticBuffer<BSSubBehaviorGraphSingleton> > >::KillSDM   bstsingleton.h:128
namespace f4m_141715fb0 {
// addr: 0x141715fb0
// src: public symbol names (singleton teardown)

extern void BSTArrayBase_dtor(BSTArrayBase*) throw();
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*) throw();
extern void BSTScatterTableBase_dtor(void*) throw();

struct Table_141715fb0
{
    ~Table_141715fb0() { BSTScatterTableBase_dtor(this); }
    uint8_t unk00[0x28];
};

struct AllocHolder_141715fb0 : BSTArrayHeapAllocator
{
    ~AllocHolder_141715fb0() { BSTArrayHeapAllocator_dtor(this); }
};

struct BaseHolder_141715fb0 : BSTArrayBase
{
    ~BaseHolder_141715fb0() { BSTArrayBase_dtor(this); }
};

struct Array_141715fb0 : AllocHolder_141715fb0, BaseHolder_141715fb0
{
    ~Array_141715fb0()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

struct Singleton_141715fb0
{
    uint8_t unk00[0x10];
    Table_141715fb0 table;
    Array_141715fb0 array;
};

extern Singleton_141715fb0* DAT_145b03590;

void BSTSingletonSDMBase_KillSDM()
{
    Singleton_141715fb0* instance = DAT_145b03590;
    if (instance)
    {
        instance->~Singleton_141715fb0();
        DAT_145b03590 = 0;
    }
}
}   // namespace f4m_141715fb0

// @f4 0x1417166d0
// QueueWithOverflow<NiPointer<BSSubBehaviorGraphSingletonData>,64>::Pop   ideferreddeleter.h:294
namespace f4m_1417166e0 {
class MemoryManager {
protected:
    static void UpdateInitState(char* apMem, uint32_t* apState);
public:
    void Deallocate(void* apMem, bool abAligned);
    static __forceinline MemoryManager* GetSingleton();
};

extern "C" char DAT_1438cc980[];
extern "C" uint32_t DAT_1438cce00;

__forceinline MemoryManager* MemoryManager::GetSingleton() {
    if (DAT_1438cce00 != 2) {
        UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

namespace BSTLocklessQueue {

template <class T, uint32_t SIZE, uint32_t UNKNOWN>
class PtrMultiProdCons {
public:
    uint8_t unk00[((SIZE * 8 + 0x7f) & ~0x7f) + 0x200];
    T* Next();
    void Add(T* apData);
};

} // namespace BSTLocklessQueue

class BSTObjectArenaHeapAlloc {
public:
    void Deallocate(void* apMem) const;
};

template <class T, uint32_t PAGE_SIZE = 256>
class BSTObjectArena : public BSTObjectArenaHeapAlloc {
public:
    struct Page {
        T aData[PAGE_SIZE];
        Page* pNext;
    };

    Page* pFirstPage;
    Page** ppLastPageNext;
    Page* pLastPage;
    uint64_t unk18;
    T* pEnd;
    T* pCur;
    uint32_t uiCount;

    __forceinline void PopFront() {
        pCur->~T();
        Page* pPage = pFirstPage;
        pCur++;
        if (pCur >= &pPage->aData[PAGE_SIZE]) {
            Page* pNext = pPage->pNext;
            if (pPage == pLastPage) {
                pEnd = 0;
                pCur = 0;
                ppLastPageNext = &pFirstPage;
                pLastPage = 0;
            } else {
                pCur = pNext->aData;
            }
            Deallocate(pPage);
            pFirstPage = pNext;
        }
        --uiCount;
    }
};

template <class T, uint32_t N>
class QueueWithOverflow {
public:
    uint8_t m_aStorage[(sizeof(T) * N + 0x7f) & ~0x7f];
    BSTLocklessQueue::PtrMultiProdCons<T, N * 2, 0> m_kQueue;
    BSTLocklessQueue::PtrMultiProdCons<T, N * 2, 0> m_kFree;
    BSSpinLock m_kLock;
    BSTObjectArena<T, 256> m_kOverflow;

    bool Pop(T& arOut);
};

class NiRefObjectVDel {
public:
    virtual ~NiRefObjectVDel();
    uint8_t unk08[0x28];
    volatile long m_uiRefCount;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
    __forceinline NiPointer() : m_pObject(0) {}
    __forceinline ~NiPointer() {
        T* p = m_pObject;
        if (p) {
            long c = _InterlockedExchangeAdd(&p->m_uiRefCount, -1) - 1;
            if (c == 0) {
                delete p;
            }
        }
    }
    __forceinline NiPointer& operator=(T* p) {
        if (m_pObject != p) {
            T* old = m_pObject;
            if (p) {
                _InterlockedIncrement(&p->m_uiRefCount);
            }
            m_pObject = p;
            if (old) {
                long c = _InterlockedExchangeAdd(&old->m_uiRefCount, -1) - 1;
                if (c == 0) {
                    delete old;
                }
            }
        }
        return *this;
    }
    __forceinline NiPointer& operator=(const NiPointer& o) {
        T* old = m_pObject;
        T* p = o.m_pObject;
        if (old != p) {
            if (p) {
                _InterlockedIncrement(&p->m_uiRefCount);
            }
            m_pObject = p;
            if (old) {
                long c = _InterlockedExchangeAdd(&old->m_uiRefCount, -1) - 1;
                if (c == 0) {
                    delete old;
                }
            }
        }
        return *this;
    }
};
class BSSubBehaviorGraphSingletonData : public NiRefObjectVDel {};

typedef QueueWithOverflow<NiPointer<BSSubBehaviorGraphSingletonData>, 64> TargetQueue;

// src: PC_PDB_2019 0x1417166e0
template <>
bool TargetQueue::Pop(NiPointer<BSSubBehaviorGraphSingletonData>& arOut)
{
    bool bPopped = false;
    NiPointer<BSSubBehaviorGraphSingletonData>* pItem = m_kQueue.Next();
    if (pItem) {
        arOut = *pItem;
        *pItem = 0;
        m_kFree.Add(pItem);
        bPopped = true;
    } else {
        BSAutoLock<BSSpinLock> lock(m_kLock);
        if (m_kOverflow.uiCount != 0) {
            arOut = *m_kOverflow.pCur;
            m_kOverflow.PopFront();
            bPopped = true;
        }
    }
    return bPopped;
}
}   // namespace f4m_1417166e0

// @f4 0x141716900
// CleanupQueue<`anonymous namespace'::BSSubBehaviorGraphSingletonDataQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::PumpQueue   ideferreddeleter.h:567
namespace f4m_141716910 {
// addr: 0x140d33590
// src: public symbols, PC_PDB_2019 0x140d33590
// CleanupQueue<QueuedFileQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::PumpQueue

extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext_140d33590
{
    explicit ScopedMemoryContext_140d33590(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_140d33590() throw() { etMemContextS = saved; }

    uint32_t saved;
};

class QueuedFile_140d33590
{
public:
    virtual void* DeleteThis(unsigned int flags);
    char pad[0x28];
    volatile long m_uiRefCount;
};

inline long AtomicDecrement_140d33590(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

template <class T>
class NiPointer_140d33590
{
public:
    NiPointer_140d33590() throw() : m_pObject(0) {}
    ~NiPointer_140d33590() throw()
    {
        if (m_pObject && AtomicDecrement_140d33590(&m_pObject->m_uiRefCount) == 0)
            m_pObject->DeleteThis(1);
    }
    T* m_pObject;
};

struct Queue_140d33590 { char data[0xf00]; };
bool QueueWithOverflow_Pop(Queue_140d33590* q, NiPointer_140d33590<QueuedFile_140d33590>& out) throw();

struct CleanupQueue_140d33590
{
    char pad[0x80];
    Queue_140d33590 ItemQueue;

    // Pops one queued entry; the entry is released when it leaves scope.
    bool PopItem()
    {
        NiPointer_140d33590<QueuedFile_140d33590> item;
        return QueueWithOverflow_Pop(&ItemQueue, item);
    }

    bool CleanupQueue_PumpQueue();
};

bool CleanupQueue_140d33590::CleanupQueue_PumpQueue()
{
    ScopedMemoryContext_140d33590 scope(0x73);
    if (PopItem())
        return true;
    return false;
}
}   // namespace f4m_141716910

// @f4 0x141716f90
// BSSubBehaviorGraphSingletonData::RequestAdditionalFiles   bssubbehaviorgraphsingleton.cpp:96
namespace f4m_141716fa0 {
class MemoryManager {
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
protected:
    static void UpdateInitState(char* buffer, uint32_t* fence);
public:
    static MemoryManager& GetSingleton();
};

extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton() {
    if (DAT_1438cce00 != 2)
        UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

enum IO_TASK_PRIORITY {
    IO_TASK_PRIORITY_CRITICAL,
    IO_TASK_PRIORITY_VERY_HIGH,
    IO_TASK_PRIORITY_HIGH,
    IO_TASK_PRIORITY_MID,
    IO_TASK_PRIORITY_LOW,
    IO_TASK_PRIORITY_VERY_LOW
};

class IOTask {
public:
    virtual ~IOTask();

    uint32_t uiState;
    uint8_t pad0C[3];
    uint8_t ePriority;
    uint8_t pad10[0x20];
    volatile long iRefCount;
    uint8_t pad34[0xc];
};

class QueuedFile : public IOTask {
public:
    void DeleteThis() { delete this; }
    uint32_t DecRefCount() {
        uint32_t uiCount = _InterlockedDecrement(&iRefCount);
        if (uiCount == 0)
            DeleteThis();
        return uiCount;
    }
    void QueueMe();
};

struct BSTSmartPointerGamebryoRefCount {
    template <class T> static void Acquire(T* apObject) { _InterlockedIncrement(&apObject->iRefCount); }
    template <class T> static void Release(T* apObject) {
        apObject->DecRefCount();
    }
};

template <class T, class RefManager = BSTSmartPointerGamebryoRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer() {
        T* p = pObject;
        if (p)
            RefManager::Release(p);
    }
    BSTSmartPointer& operator=(T* apRhs) {
        if (apRhs != pObject) {
            T* pOld = pObject;
            if (apRhs)
                RefManager::Acquire(apRhs);
            pObject = apRhs;
            if (pOld)
                RefManager::Release(pOld);
        }
        return *this;
    }
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

    T* pObject;
};

template <class T>
class NiPointer {
public:
    operator T*() const { return pObject; }

    T* pObject;
};

namespace BShkbHkxDB {
    class QueuedHandles : public QueuedFile {
    public:
        QueuedHandles(IO_TASK_PRIORITY aePriority, QueuedFile* apParent);
        bool AddhkxRequestExtensionFixed(const char* apName);

        uint8_t pad40[0x40];
        bool bFlag80;
        uint8_t pad81[0x5f];
    };
}

template <class T>
class BSAutoQueuedResourceCollection {
public:
    BSAutoQueuedResourceCollection(IO_TASK_PRIORITY aePriority, QueuedFile* apParent)
        : pParent(apParent), ePriority(aePriority) {}
    virtual ~BSAutoQueuedResourceCollection() {
        if (spQueue)
            spQueue->QueueMe();
    }
    const BSTSmartPointer<T>& operator->();

    BSTSmartPointer<T> spQueue;
    QueuedFile* pParent;
    IO_TASK_PRIORITY ePriority;
};

template <class T>
inline const BSTSmartPointer<T>& BSAutoQueuedResourceCollection<T>::operator->() {
    if (!spQueue) {
        void* pMemory = MemoryManager::GetSingleton().Allocate(sizeof(T), 0, false);
        spQueue = pMemory ? new (pMemory) T(ePriority, pParent) : 0;
    }
    return spQueue;
}

struct BSTObjectArenaScrapAlloc {
    void* pAllocator;
};

template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    struct Page {
        char aData[N * sizeof(T)];
        Page* pNext;
    };

    class const_iterator {
    public:
        const_iterator(T* apCurr, Page* apPage) : pCurr(apCurr), pPage(apPage) {}
        const T* operator->() const { return pCurr; }
        bool operator!=(const const_iterator& aRhs) const { return pCurr != aRhs.pCurr; }
        const_iterator& operator++() {
            ++pCurr;
            if ((char*)pCurr >= pPage->aData + sizeof(pPage->aData)) {
                pPage = pPage->pNext;
                if (pPage)
                    pCurr = (T*)pPage->aData;
            }
            return *this;
        }

        T* pCurr;
        Page* pPage;
    };

    char* GetAddPos() const {
        char* pPos = pCurrAddPos;
        if (pCurr && pPos >= pCurr->aData + sizeof(pCurr->aData) && pCurr->pNext)
            pPos = pCurr->pNext->aData;
        return pPos;
    }
    const_iterator begin() const {
        return pCurrHeadPos == pCurrAddPos ? end() : const_iterator(pHead ? (T*)pCurrHeadPos : 0, pHead);
    }
    const_iterator end() const { return const_iterator((T*)GetAddPos(), 0); }

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    uint32_t Size;
};

namespace {
    class QueuedSubBehaviorHandles : public QueuedFile {
    };
}

class SharedBehaviorGraphData {
public:
    uint8_t aData[0x118];
};

template <class T, class Allocator>
class BSTArray {
public:
    T* pData;
    uint32_t uiCapacity;
    uint32_t pad0C;
    uint32_t uiSize;
    uint32_t pad14;
};

struct SubgraphIdentifier {
    uint64_t uiIdentifier;
};

class BSSubBehaviorGraphSingletonData : public IOTask {
public:
    void RequestAdditionalFiles(const BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>& arAddtionalFileToRequestAC);

    SharedBehaviorGraphData SharedData;
    NiPointer<QueuedSubBehaviorHandles> spSubBehaviorHandles;
    BSTArray<BSFixedString, BSTArrayHeapAllocator> LoadedBehaviorFileA;
    BSTArray<BSFixedString, BSTArrayHeapAllocator> AnimationPathA;
    const BSFixedString GraphNameC;
    const SubgraphIdentifier IdentifierC;
    uint16_t usUseCount;
    uint8_t ucID;
    bool bFinishedLoading;
    bool bFoundSubgraphFilenames;
};

// src: PC_PDB_2019 0x141716fa0
void BSSubBehaviorGraphSingletonData::RequestAdditionalFiles(const BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>& arAddtionalFileToRequestAC)
{
    if (arAddtionalFileToRequestAC.Size) {
        BSAutoQueuedResourceCollection<BShkbHkxDB::QueuedHandles> autoQueue((IO_TASK_PRIORITY)ePriority, spSubBehaviorHandles);
        autoQueue->bFlag80 = false;
        BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>::const_iterator it = arAddtionalFileToRequestAC.begin();
        BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>::const_iterator itEnd = arAddtionalFileToRequestAC.end();
        for (; it != itEnd; ++it) {
            const char* pName = it->QString();
            autoQueue->AddhkxRequestExtensionFixed(pName);
        }
    }
}
}   // namespace f4m_141716fa0
