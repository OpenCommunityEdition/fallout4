#include "f4_common.h"
#include "MemoryManager.h"
#include "Setting.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x14059f050
// BGSScenePhase::RunEndScript   bgsscenephase.cpp:386
namespace f4m_14059f060 {
// The thread's memory context, set for the length of a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apObject) : pPtr(apObject)
    {
        if (pPtr)
            pPtr->IncRefCount();
    }
    ~BSTSmartPointer()
    {
        T* p = pPtr;
        if (p && p->DecRefCount() == 0)
            delete p;
    }

    T* pPtr;
};

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    void IncRefCount() { _InterlockedIncrement((long*)&uiRefCount); }
    unsigned int DecRefCount() { return _InterlockedDecrement((long*)&uiRefCount); }

    unsigned int uiRefCount;    // 0x8
};

namespace REFREventCallbacks
{
    class IEventCallback : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IEventCallback() {}
        virtual void Call() = 0;

        static void* operator new(size_t aSize) { return MemoryManager::Instance().Allocate(aSize, 0, false); }
        static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
    };
}

struct TESScenePhaseEvent
{
    enum ScenePhaseEventType
    {
        SCENE_PHASE_BEGIN = 0,
        SCENE_PHASE_END = 1
    };
};

namespace TESObjectREFR_Events
{
    void SendScenePhase(unsigned int auiSceneID, unsigned int auiPhaseIndex, TESScenePhaseEvent::ScenePhaseEventType aeType,
                        unsigned short ausStage, const BSTSmartPointer<REFREventCallbacks::IEventCallback>& aspCallback);
}

namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, unsigned __int64 aulValue, unsigned int auiSeed);
}

namespace
{
    class ScenePhaseResultsCallBack : public REFREventCallbacks::IEventCallback
    {
    public:
        ScenePhaseResultsCallBack(unsigned int auiSceneID, unsigned int auiPhaseIndex)
            : uiSceneID(auiSceneID), uiPhaseIndex(auiPhaseIndex) {}
        virtual void Call();

        unsigned int uiSceneID;      // 0x10
        unsigned int uiPhaseIndex;   // 0x14
    };
}

struct SCENE_QUESTSTAGEDATA
{
    SCENE_QUESTSTAGEDATA();

    unsigned int uiData;   // 0x0
};

class BGSScenePhase;

// One entry of the phase table (BSTScatterTable<const BGSScenePhase*, SCENE_QUESTSTAGEDATA>).
struct PhaseTableEntry
{
    const BGSScenePhase* pKey;     // 0x0
    SCENE_QUESTSTAGEDATA kValue;   // 0x8
    PhaseTableEntry* pNext;        // 0x10
};

extern unsigned int DAT_143714c14;        // bucket count
extern PhaseTableEntry* DAT_143714c20;    // end-of-chain sentinel
extern PhaseTableEntry* DAT_143714c30;    // entries

class TESCondition
{
public:
    void* pHead;
};

class TESForm
{
public:
    virtual ~TESForm();
    void* pSourceFiles;      // 0x8
    unsigned int iFormFlags; // 0x10
    unsigned int iFormID;    // 0x14
};

class BGSScene : public TESForm
{
};

class BGSScenePhase
{
public:
    void RunEndScript(BGSScene* apParent, unsigned int auiPhaseIndex);

    TESCondition StartConditions;        // 0x0
    TESCondition CompletionConditions;   // 0x8
    unsigned short iPhaseFlags;          // 0x10
    bool bActive;                        // 0x12
    bool bScriptEndRun;                  // 0x13
    bool bRunEnd;                        // 0x14
};

__forceinline PhaseTableEntry* FindPhaseEntry(const BGSScenePhase* apKey)
{
    unsigned int uiHash;
    BSCRC32::GenerateCRC(uiHash, (unsigned __int64)apKey, 0);
    if (!DAT_143714c30)
        return 0;
    PhaseTableEntry* pEntry = &DAT_143714c30[uiHash & (DAT_143714c14 - 1)];
    if (!pEntry || !pEntry->pNext)
        return 0;
    PhaseTableEntry* pEnd = DAT_143714c20;
    PhaseTableEntry* pResult = 0;
    do
    {
        if (pEntry->pKey == apKey)
        {
            pResult = pEntry;
            break;
        }
        pEntry = pEntry->pNext;
        if (!pEntry)
            break;
    } while (pEntry != pEnd);
    return pResult;
}

// src: PC_PDB_2019 0x14059f060
void BGSScenePhase::RunEndScript(BGSScene* apParent, unsigned int auiPhaseIndex)
{
    MemoryContextScope kScope(0x6b);

    bRunEnd = false;

    BSTSmartPointer<REFREventCallbacks::IEventCallback> spcallback(new ScenePhaseResultsCallBack(apParent->iFormID, auiPhaseIndex));

    SCENE_QUESTSTAGEDATA kStageData;
    PhaseTableEntry* pEntry = FindPhaseEntry(this);
    if (pEntry)
        kStageData = pEntry->kValue;

    TESObjectREFR_Events::SendScenePhase(apParent->iFormID, auiPhaseIndex, TESScenePhaseEvent::SCENE_PHASE_END,
                                         (unsigned short)(kStageData.uiData >> 16), spcallback);

    bScriptEndRun = true;
}
}   // namespace f4m_14059f060

// @f4 0x14059f430
// BGSScenePhase::StartPhase   bgsscenephase.cpp:307
namespace f4m_14059f440 {
// src: PDB 1.10.155 (the game's global new over the memory manager)
inline void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }

class TESFile;
struct TESFileContainer { TESFile** pFiles; };
class TESForm
{
public:
    virtual ~TESForm();
    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};
class IKeywordFormBase { public: virtual ~IKeywordFormBase(); };
template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};
template<class T, class Owner>
struct NiTFlags { T Flags; };
class TESObjectREFR;
class TESQuest : public TESForm {};
class BGSStoryEvent;
class Actor;
class BGSPackageDataList;
class BGSSceneAction;
namespace BGSMod { namespace Template { class Item; } }
struct TESConditionItem;
class TESCondition
{
    TESConditionItem* pHead; // name inferred
public:
    bool IsTrue(struct ConditionCheckParams& arParams) const;
};
class BGSScenePhase;
class BGSScene : public TESForm, public IKeywordFormBase
{
public:
    NiTFlags<unsigned int, BGSScene> m_uFlags;
    BSTArray<BGSScenePhase*> PhasesA;
    BSTArray<unsigned int> ActorsA;
    BSTArray<unsigned int> ActorFlagsA;
    BSTArray<unsigned int> ActorProgressionFlagsA;
    BSTArray<BGSSceneAction*> ActionsA;
    TESQuest* pParentQuest;
};
struct ConditionCheckParams
{
    ConditionCheckParams(TESObjectREFR* apActionRef, TESObjectREFR* apTargetRef, const TESForm* apForm);
    TESObjectREFR* pActionRef;
    TESObjectREFR* pTargetRef;
    const TESQuest* pScopeQuest;
    const BGSStoryEvent* pScopeEvent;
    Actor* pScopeActor;
    const BGSPackageDataList* pRunningPackageData;
    BGSMod::Template::Item* pObjectTemplateItem;
    const TESForm* pExtraForms[5]; // fixed array of extra forms, as in the pdb layout
    unsigned int uiExtraFormCount;
    bool bOutDispFailure;
};
extern TESObjectREFR* pPlayer; // the player
class BGSScenePhase
{
    TESCondition StartConditions;
    TESCondition CompletionConditions;
    unsigned short iPhaseFlags;
    bool bActive;
    bool bScriptEndRun;
    bool bRunEnd;
public:
    bool StartPhase(BGSScene* apParent, unsigned int auiPhaseIndex);
};

struct BSIntrusiveRefCounted
{
    BSIntrusiveRefCounted() : uiRefCount(0) {}
    long uiRefCount;
};

namespace REFREventCallbacks
{
    class IEventCallback : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IEventCallback();
    };
}

namespace
{
    class ScenePhaseResultsCallBack : public REFREventCallbacks::IEventCallback
    {
        unsigned uiSceneID;    // field names inferred
        unsigned uiPhaseIndex;
    public:
        ScenePhaseResultsCallBack(unsigned scene, unsigned phase) : uiSceneID(scene), uiPhaseIndex(phase) {}
    };
}

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
    T* pPtr;
public:
    BSTSmartPointer(T* p) : pPtr(p) { if (pPtr) _InterlockedIncrement(&pPtr->uiRefCount); }
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && _InterlockedDecrement(&pObject->uiRefCount) == 0)
            delete pObject;
    }
};

struct SCENE_QUESTSTAGEDATA
{
    SCENE_QUESTSTAGEDATA();
    unsigned short usStartStage, usEndStage; // names inferred
};

// Hash map entry; field names inferred.
struct BSTScatterTableDefaultKVStorage {};
template<class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};
typedef BSTScatterTableEntry<const BGSScenePhase*, SCENE_QUESTSTAGEDATA, BSTScatterTableDefaultKVStorage> PhaseEntry;

// Fields of a static phase-to-stages hash map: entries, capacity, end sentinel.
extern PhaseEntry* DAT_143714c30;
extern unsigned DAT_143714c14;
extern PhaseEntry* DAT_143714c20;

namespace BSCRC32 { void GenerateCRC(unsigned&, uint64_t, unsigned); }
struct TESScenePhaseEvent { enum ScenePhaseEventType { kBegin = 0, kEnd = 1 }; };
namespace TESObjectREFR_Events
{
    void SendScenePhase(unsigned, unsigned, TESScenePhaseEvent::ScenePhaseEventType, unsigned short,
                        const BSTSmartPointer<REFREventCallbacks::IEventCallback>&);
}

// Lookup helper name inferred.
static inline PhaseEntry* FindPhase(const BGSScenePhase* phase, unsigned hash)
{
    PhaseEntry* found = 0;
    if (DAT_143714c30)
    {
        PhaseEntry* entry = DAT_143714c30 + (hash & (DAT_143714c14 - 1));
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == phase)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != DAT_143714c20);
        }
    }
    return found;
}

// src: PC_PDB_2019 0x14059f440
bool BGSScenePhase::StartPhase(BGSScene* apParent, unsigned auiPhaseIndex)
{
    bool bStarted = false;
    if (!bActive)
    {
        ConditionCheckParams conditionParams(pPlayer, 0, apParent ? apParent->pParentQuest : 0);
        if (StartConditions.IsTrue(conditionParams) && !bScriptEndRun)
        {
            bRunEnd = false;
            SCENE_QUESTSTAGEDATA stages;
            unsigned hash;
            BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(this), 0);
            if (PhaseEntry* entry = FindPhase(this, hash))
                stages = entry->value;
            BSTSmartPointer<REFREventCallbacks::IEventCallback> spcallback(
                new ScenePhaseResultsCallBack(apParent->iFormID, auiPhaseIndex));
            TESObjectREFR_Events::SendScenePhase(apParent->iFormID, auiPhaseIndex, TESScenePhaseEvent::kBegin,
                                                stages.usStartStage, spcallback);
            bScriptEndRun = true;
        }
        else if (bRunEnd)
        {
            bScriptEndRun = false;
            bRunEnd = false;
            bActive = true;
            bStarted = true;
        }
    }
    return bStarted;
}
}   // namespace f4m_14059f440
