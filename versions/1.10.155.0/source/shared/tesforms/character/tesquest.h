#pragma once
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/character/bgsquestobjective.h"
#include "shared/tesforms/character/tesqueststage.h"
#include "bscore/bsttuple.h"
#include "bscore/bstscattertable.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstsmallindexscattertable.h"
#include "bsmain/bspointerhandle.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/tescondition.h"
#include "shared/formcomponents/tesfullname.h"
#include "shared/radiant_story/bgsstorymanagertreeform.h"
#include "shared/radiant_story/bgsstorymanagertreevisitor.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/character/testopicdef.h"

class BGSBaseAlias;
class BGSDialogueBranch;
class BGSInstancedQuestObjective;
class BGSKeyword;
class BGSLoadFormBuffer;
class BGSLoadGameBuffer;
class BGSLocAlias;
class BGSLocation;
class BGSQuestInstanceText;
class BGSQuestObjective;
class BGSRefAlias;
class BGSRefCollectionAlias;
class BGSSaveFormBuffer;
class BGSSaveGameBuffer;
class BGSScene;
class BGSStoryEvent;
class BSTArrayHeapAllocator;
class PeriodicUpdateTimer;
class QuestTargetArray;
class QueuedPromoteQuestTask;
class TESFile;
class TESForm;
class TESGlobal;
class TESObjectREFR;
class TESQuest;
class TESQuestStage;
class TESQuestStageItem;
class TESQuestTarget;
class TESTopic;
class TESTopicInfo;
struct BSTObjectArenaScrapAlloc;
struct QUEST_DATA;
struct SpecialRefData;
template <class T, class U, int V> class BSTObjectArena;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T, class U> struct BSTSmallIndexScatterTableTraits;
template <class T, class U> struct BSTTuple;
template <class T, int U> class BSTSmallArray;
template <class T, int U> class DynamicMemoryManagementPol;
template <class T> class BSScrapArray;
template <class T> class BSSimpleList;
template <int T, int U> class BSUntypedPointerHandle;
namespace BSJobs { class JobList; }

namespace QuestStatus {

struct Event {
    Event(const TESQuest *apQuest, QuestStatus::Status aeStatus) : eStatus(aeStatus), pQuest(apQuest) {}
    QuestStatus::Status eStatus;
    const TESQuest *pQuest;
};

}  // namespace QuestStatus

namespace TESQuestEvent {

struct Event {
    Event(TESQuestEvent::Type aChangeType, TESQuest *apQuest) : ChangeType(aChangeType), pQuest(apQuest) {}
    TESQuestEvent::Type ChangeType;
    TESQuest *pQuest;
};

}  // namespace TESQuestEvent

enum QUEST_TYPE {
    QTYPE_NONE,
    QTYPE_MAINQUEST,
    QTYPE_BROTHERHOOD,
    QTYPE_INSTITUTE,
    QTYPE_MINUTEMEN,
    QTYPE_RAILROAD,
    QTYPE_MISCELLANEOUS,
    QTYPE_SIDEQUESTS,
    QTYPE_DLC01,
    QTYPE_DLC02,
    QTYPE_DLC03,
    QTYPE_COUNT,
};

struct QUEST_DATA {
    QUEST_DATA() : fQuestDelayTime(0.0f), usFlags(0), ucPriority(0), ucQuestType(0) {}
    float fQuestDelayTime;
    unsigned short usFlags;
    unsigned char ucPriority;
    unsigned char ucQuestType;
};

template <>
struct BSTScatterTableDefaultHashPolicy<const TESQuest *> {
    BSTScatterTableDefaultHashPolicy() {}
    ~BSTScatterTableDefaultHashPolicy() {}
    // Forms are big and aligned: the address itself is the hash.
    unsigned int Hash(const TESQuest *apInfo) const { return static_cast<unsigned int>(reinterpret_cast<size_t>(apInfo) >> 3); }
};

class TESQuest : public BGSStoryManagerTreeForm, public TESFullName {
public:
    class HasHellosFunctor {
    public:
        HasHellosFunctor() : bHello(false) {}
        BSContainer::ForEachResult operator()(TESTopic *apTopic);
        bool bHello;
    };
    class HasGreetingsFunctor {
    public:
        HasGreetingsFunctor() : bGreeting(false) {}
        BSContainer::ForEachResult operator()(TESTopic *apTopic);
        bool bGreeting;
    };
    class ResetAllSpeechChallengesFunctor {
    public:
        ResetAllSpeechChallengesFunctor() {}
        BSContainer::ForEachResult operator()(BGSScene *apScene);
    };
    class OnStartUpShutDownFunctor {
    public:
        OnStartUpShutDownFunctor() : bActive(false) {}
        BSContainer::ForEachResult operator()(BGSScene *apScene);
        bool bActive;
    };
    class RunActiveSceneFunctor {
    public:
        RunActiveSceneFunctor() : pQuest(0) {}
        BSContainer::ForEachResult operator()(BGSScene *apScene);
        TESQuest *pQuest;
    };
    class CompleteREFSceneActionFunctor {
    public:
        CompleteREFSceneActionFunctor() : pQuest(0) {}
        BSContainer::ForEachResult operator()(BGSScene *apScene);
        TESQuest *pQuest;
        TESObjectREFR *pRef;
    };
    class RestartSceneActionsOnForcedAliasRefFunctor {
    public:
        RestartSceneActionsOnForcedAliasRefFunctor() : iAliasID(0) {}
        BSContainer::ForEachResult operator()(BGSScene *apScene);
        unsigned int iAliasID;
    };
    class GetAllMatchingInfosFunctor {
    public:
        GetAllMatchingInfosFunctor()
            : pDialogueTopicInfoArray(0), hActor(BSUntypedPointerHandle<21, 5>::hNull), hTarget(BSUntypedPointerHandle<21, 5>::hNull), bIsConversation(false), pPrevTopic(0), pInfo(0), bDipFailure(false), eType(DIALOGUE_TYPE_COUNT), eSubtype(DST_COUNT), pBranch(0), pKeyword(0), bDone(false) {}
        BSContainer::ForEachResult operator()(TESTopic *apTopic);
        BSTArray<TESTopicInfo *, BSTArrayHeapAllocator> *pDialogueTopicInfoArray;
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hActor;
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;
        bool bIsConversation;
        TESTopic *pPrevTopic;
        TESTopicInfo *pInfo;
        bool bDipFailure;
        DIALOGUE_TYPE eType;
        DIALOGUE_SUBTYPE eSubtype;
        BGSDialogueBranch *pBranch;
        BGSKeyword *pKeyword;
        bool bDone;
    };
    template <class T>
    class ForEachTopicFunctor {
        ForEachTopicFunctor(const TESQuest::ForEachTopicFunctor<T> &arFunctor);
    public:
        ForEachTopicFunctor(T &arFunctor) : rFunctor(arFunctor) {}
        BSContainer::ForEachResult operator()(BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *apArray) const {
            if (apArray)
                apArray->ForEach(rFunctor);
            return BSContainer::Continue;
        }
    private:
        TESQuest::ForEachTopicFunctor<T> &operator=(const TESQuest::ForEachTopicFunctor<T> &);
        T &rFunctor;
    };
    struct ListStagesAccess {
        static unsigned int QKeyHash(const BSTArray<TESQuestStage *, BSTArrayHeapAllocator> &arListStages, unsigned int auiIndex) {
            return arListStages[auiIndex]->GetIndex();
        }
    };
    struct ListObjectivesAccess {
        static unsigned int QKeyHash(const BSTArray<BGSQuestObjective *, BSTArrayHeapAllocator> &arListObjectives, unsigned int auiIndex) {
            return arListObjectives[auiIndex]->QIndex();
        }
    };
    struct AliasesAccess {
        static unsigned int QKeyHash(const BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator> &arAliases, unsigned int auiIndex) {
            return arAliases[auiIndex]->QID();
        }
    };
    class ClearAllSaidOnceInfosFunctor {
    public:
        BSContainer::ForEachResult operator()(TESTopic *apTopic);
    };
    class ClearArraysFunctor {
    public:
        ClearArraysFunctor() {}
        BSContainer::ForEachResult operator()(BGSDialogueBranch *apBranch, BSTArray<TESTopic *, BSTArrayHeapAllocator> *apArray) const;
    };
    class ContainsDialogueOfSubtypeFunctor {
    public:
        ContainsDialogueOfSubtypeFunctor(BGSDialogueBranch *apBranch, DIALOGUE_SUBTYPE aeSubtype)
            : pResult(0), pBranch(apBranch), eSubtype(aeSubtype) {}
        ContainsDialogueOfSubtypeFunctor();
        BSContainer::ForEachResult operator()(TESTopic *apTopic);
        TESTopic *pResult;
        BGSDialogueBranch *pBranch;
        DIALOGUE_SUBTYPE eSubtype;
    };
    typedef BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<TESQuestStage *, BSTArrayHeapAllocator>, TESQuest::ListStagesAccess> > StageTableType;
    typedef BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<BGSQuestObjective *, BSTArrayHeapAllocator>, TESQuest::ListObjectivesAccess> > ObjectiveTableType;
    typedef BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator>, TESQuest::AliasesAccess> > AliasesTableType;
    TESQuest();
    virtual ~TESQuest();
    virtual void InitializeData();
    virtual void ClearData();
    static void InitSDM();
    static void KillSDM();
    virtual bool Load(TESFile *apFile);
    virtual bool LoadPartial(TESFile *apFile);
    virtual TESFile *GetRevertFile() const;
    TESFile *GetQuestDataFile() const;
    virtual void InitItemImpl();
    virtual bool IsParentForm();
    virtual bool IsFormTypeChild(unsigned char aeType);
    static bool IsFormTypeQuestChild(unsigned char aeType);
    virtual bool FindInFileFast(TESFile *apFile);
    unsigned int GetOffsetForFile(TESFile *apFile) const;
    void SetOffsetForFile(TESFile *apFile, unsigned int aOffset);
    const QUEST_DATA &GetData() const;
    bool GetHasStage(unsigned short ausIndex) const;
    BGSQuestObjective *GetObjective(unsigned int aiIndex);
    void OnObjectiveDisplayed();
    void SetAllObjectivesComplete();
    void SetAllObjectivesFailed();
    void GetObjectiveORBlock(BSTObjectArena<BGSQuestObjective *, BSTObjectArenaScrapAlloc, 32> &arArray, BGSQuestObjective *apObjective);
    void ResetAllSpeechChallenges();
    void AddScene(BGSScene *apScene);
    void RemoveScene(BGSScene *apScene);
    const BSTArray<BGSScene *, BSTArrayHeapAllocator> &QScenes() const;
    unsigned int GetPriority() const { return data.ucPriority; }
    void SetPriority(unsigned char);
    bool QWaitingOnStage() const { return (data.usFlags >> 7) & 1; }
    void SetWaitingOnStage(bool abVal) {
        if (abVal)
            data.usFlags |= 0x80;
        else
            data.usFlags &= ~0x80;
    }
    bool QWaitingOnPromote() const { return spPromoteTask != 0; }
    bool QIsStarting() const { return QEnabled() && (QWaitingOnStage() || QWaitingOnPromote()); }
    bool QIsStopping() const { return !QEnabled() && QWaitingOnStage(); }
    bool QIsStopped() const { return !QEnabled() && !QWaitingOnStage(); }
    bool QRunning() const { return QEnabled() && !QWaitingOnStage() && !QWaitingOnPromote(); }
    bool QEnabled() const { return data.usFlags & 1; }
    void SetEnabled(bool abEnabled);
    bool QAddIdleToHello() const { return (data.usFlags >> 2) & 1; }
    void SetAddIdleToHello(bool);
    bool QWantDormant() const { return (data.usFlags >> 14) & 1; }
    bool QHasDialogueData() const { return (data.usFlags & 0x8000) != 0; }
    void SetHasDialogueData(bool abVal) {
        if (abVal)
            data.usFlags |= 0x8000;
        else
            data.usFlags &= ~0x8000;
    }
    void SetWantDormant(bool abVal);
    bool GetFailed() const { return (data.usFlags >> 6) & 1; }
    void SetFailed(bool abFailed);
    bool QKeepInstance() const { return (data.usFlags >> 13) & 1; }
    void SetKeepInstance(bool abVal);
    void CalcKeepInstance();
    bool GetCompleted() const { return (data.usFlags >> 1) & 1; }
    void SetCompleted(bool abCompleted);
    bool GetActive() const;
    void SetActive(bool abActive);
    bool GetAllowRepeatStages() const { return (data.usFlags >> 3) & 1; }
    void SetAllowRepeatStages(bool);
    bool GetStartsEnabled() const { return (data.usFlags >> 4) & 1; }
    void SetStartsEnabled(bool abVal) {
        if (abVal)
            data.usFlags |= 0x10;
        else
            data.usFlags &= ~0x10;
    }
    bool GetDisplayedQuestStarted() const { return (data.usFlags >> 5) & 1; }
private:
    void SetDisplayedQuestStarted(bool abVal) {
        if (abVal)
            data.usFlags |= 0x20;
        else
            data.usFlags &= ~0x20;
    }
public:
    bool QRepeatsConditions() const { return (data.usFlags >> 12) & 1; }
    void SetRepeatsConditions(bool abVal) {
        if (abVal)
            data.usFlags |= 0x1000;
        else
            data.usFlags &= ~0x1000;
    }
    void CheckForRepeatConditions();
    QUEST_TYPE QQuestType() const { return static_cast<QUEST_TYPE>(data.ucQuestType); }
    void SetQuestType(QUEST_TYPE);
    bool QRunOnce() const { return (data.usFlags >> 8) & 1; }
    void SetRunOnce(bool abVal) {
        if (abVal)
            data.usFlags |= 0x100;
        else
            data.usFlags &= ~0x100;
    }
    bool QExcludedFromExport() const;
    void SetExcludedFromExport(bool);
    bool QWarnOnAliasFillFailure() const { return (data.usFlags >> 10) & 1; }
    void SetWarnOnAliasFillFailure(bool);
    void CompleteREFSceneAction(TESObjectREFR *apRef);
    virtual TESCondition *QConditions() { return &objConditions; }
    const TESCondition &QConditionsConst() const { return objConditions; }
    void SetConditions(TESCondition *apCond);
    TESCondition *QStoryManagerConditions() { return &StoryManagerConditions; }
    const TESCondition &QStoryManagerConditionsConst() const;
    void SetStoryManagerConditions(TESCondition *apCond);
    unsigned short GetStageIndexForStageItem(TESQuestStageItem *apStageItem);
    float GetScriptProcessingDelay() const { return data.fQuestDelayTime; }
    void SetScriptProcessingDelay(float afVal) { data.fQuestDelayTime = afVal; }
    static int SortOnQuestPriority(TESQuest *const &apPtr1, TESQuest *const &apPtr2);
    const BSFixedString &QSWFFile() const { return cSWFFile; }
    void SetSWFFile(const char *);
    void RunStartUpStage();
    void RunShutDownStage();
    void RestartSceneActionsOnForcedAliasRef(unsigned int aiAliasID);
    bool EnsureQuestStarted(bool &abOutStartDelayed, bool abImmediate);
    bool SetStage(unsigned short ausIndex);
    void FindCurrentStage();
    bool IsStageDone(unsigned short ausIndex);
    static void GetQuestLog(BSSimpleList<TESQuestStageItem *> *apListToFill, TESQuest *apQuest, bool abShowCompleted, bool abNewestFirst, bool abShowAll);
    unsigned int GetCurrentStage();
    void ResetQuest();
    void StartEnabledScenes();
    void StopAllScenes();
    void UpdateQuest();
    void AddQuestUpdateJob(BSJobs::JobList &arJobList);
    bool HasHellos();
    bool HasGreetings();
protected:
    void StartOrEndScenes();
    void RunActiveScenes();
public:
    virtual BGSStoryManagerTreeVisitor::VisitControl AcceptVisitor(BGSStoryManagerTreeVisitor &aVisitor);
    void UpdateCurrentTargets(BSScrapArray<TESQuestTarget *> &arTargetArray, const BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator> &arPlayerObjectives, bool abRepath);
    void UpdateCurrentTargets(QuestTargetArray &arTargetArray, const BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator> &arPlayerObjectives, bool abRepath);
#ifndef BETAVERSION
    virtual unsigned int GetFormEditorIDLength() const { return cFormEditorID.QLength(); }
    virtual const char *GetFormEditorID() const { return cFormEditorID.QString() ? cFormEditorID.QString() : ""; }
    virtual bool SetFormEditorID(const char *apEditorID);
#endif
    TESQuestStage *GetStage(unsigned short ausIndex) const;
    virtual void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    virtual void FinishLoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    virtual void Revert(BGSLoadFormBuffer *apLoadGameBuffer);
    static void PostLoadGame();
    static void ClearUnneededChildData();
    static void SaveGameStaticData(BGSSaveGameBuffer *apSaveGameBuffer);
    static void LoadGameStaticData(BGSLoadGameBuffer *apLoadGameBuffer);
    static void RevertStaticData(BGSLoadGameBuffer *apLoadGameBuffer);
    static void ClearPartialQuestData();
    int GetDialogLinesCount();
    BGSLocation *QNonDormantLocation() const { return pNonDormantLocation; }
    unsigned int QScopeEvent() const { return uiEventID; }
    void SetScopeEvent(unsigned int);
    const BGSStoryEvent *QStartingEventData() const { return pStartEventData; }
    bool UpdateCurrentInstanceGlobal(TESGlobal *apGlobal);
    void FreeCurrentInstanceData();
    void ClearCachedTextDataOnAliases();
    BGSBaseAlias *GetAlias(const BSFixedString &aiAliasID) const;
    BGSBaseAlias *GetAlias(unsigned int aiAliasID) const;
    BGSRefAlias *GetRefAlias(unsigned int aiAliasID) const;
    BGSLocAlias *GetLocAlias(unsigned int aiAliasID) const;
    bool IsAliasForcedTo(unsigned int auiAliasID) const;
    void UpdateAliasForcedFromFlags();
    void StartUp();
    void ShutDown();
    bool FillAliases(const BGSStoryEvent *apTriggerEvent, PeriodicUpdateTimer *apTimer, bool *apOutTimeOut);
    void ClearAliases();
    void ClearPartialAliasFill();
    void ClearRefAlias(const BGSRefAlias *apAlias);
    void StoreRefHandleInAlias(unsigned int auiAliasID, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    void ForceRefIntoAlias(unsigned int auiAliasID, TESObjectREFR *apRef);
    void ClearRefCollectionAlias(const BGSRefCollectionAlias &arAlias);
    void AddRefToCollectionAlias(const BGSRefCollectionAlias &arAlias, TESObjectREFR &arRef);
    void RemoveRefFromCollectionAlias(const BGSRefCollectionAlias &arAlias, TESObjectREFR &arRef);
    unsigned int GetRefCollectionCount(const BGSRefCollectionAlias &arAlias);
    void GetAtRefCollection(const BGSRefCollectionAlias &arAlias, unsigned int auiIndex, NiPointer<TESObjectREFR> &arpOutRef);
    unsigned int FindRefInCollectionAlias(const BGSRefCollectionAlias &arAlias, TESObjectREFR &arRef);
    void ClearLocAlias(const BGSLocAlias *apAlias);
    void ForceLocIntoAlias(unsigned int auiAliasID, BGSLocation *apLoc);
    static bool CanLocBeAlias(BGSLocation *apLoc, bool abAllowReserved, bool abAllowCleared);
    static bool CanRefBeAlias(const SpecialRefData &apRef, bool abAllowDead, bool abAllowDisabled, bool abAllowReserved, bool abAllowDestroyed);
    static bool CanRefBeAlias(TESObjectREFR *apRef, bool abAllowDead, bool abAllowDisabled, bool abAllowReserved, bool abAllowDestroyed);
    static bool IsFormReserved(unsigned int auiFormID);
    static void ReleaseAllReservedForms();
    void ReserveAliasedForms(bool abReserve) const;
    BGSLocation *FindLocForAlias(BGSLocAlias *apAlias, const BGSStoryEvent *apTriggerEvent) const;
    void OutputAliases();
    bool QPartiallyFilled() const { return this == pCurrPartialQuest; }
    bool QAlreadyRun() const { return bAlreadyRun; }
    void SetAlreadyRun(bool abRun) { bAlreadyRun = abRun; }
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetAliasCollectionRef(unsigned int auiAliasID, int aiIndex) const;
    void SwapAliasedRefs(BGSRefAlias &arAlias, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahOldRef, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahNewRef);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetAliasedRef(unsigned int aiAliasID) const;
    bool IsAliasedRef(unsigned int auiAliasID, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef) const;
    BGSLocation *GetAliasedLoc(unsigned int aiAliasID) const;
    unsigned int GetFormIDAliasID(unsigned int aiFormID) const;
    static TESObjectREFR *GetAliasTestCharacter();
    static NiPointer<TESObjectREFR> GetGoodLocationsTestCharacter();
    static BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetAliasTestCharacterHandle();
    static void DestroyAliasTestCharacter();
    static void ClearConditionalAliasStateData();
    const BGSQuestInstanceText *GetInstanceData(unsigned int auiInstanceID) const;
    BGSQuestInstanceText *GetInstanceData(unsigned int auiInstanceID);
    unsigned int QCurrentInstanceID() const { return uiCurrentInstanceID; }
    bool HasJournalEntry() const;
    void SetCurrentJournalText(unsigned short ausStage, unsigned char aucStageItem);
    void GetCurrentJournalText(BSStringT<char, -1, DynamicMemoryManagementPol> &arOutString) const;
    void GetJournalTextForInstance(BSStringT<char, -1, DynamicMemoryManagementPol> &arOutString, unsigned int auiInstance) const;
    void GetJournalTextForStageItem(BSStringT<char, -1, DynamicMemoryManagementPol> &arOutString, unsigned short ausStage, unsigned char aucStageItem) const;
    bool GetAllMatchingInfos(TESQuest::GetAllMatchingInfosFunctor &arMatcher);
    bool GetAllMatchingInfos(DIALOGUE_TYPE aeType, DIALOGUE_SUBTYPE aeSubtype, TESObjectREFR *apActor, TESObjectREFR *apTarget, BSTArray<TESTopicInfo *, BSTArrayHeapAllocator> *apTopicInfoArray, bool abIsConversation, TESTopic *apPrevTopic, BGSDialogueBranch *apBranch, BGSKeyword *apKeyword);
    static void LoadAllChildDataForAllQuests();
    void LoadAllChildData();
    void LoadAllChildDataFromFile(TESFile *apFile, BSScrapArray<TESForm *> &arLoadedFormsA);
    void FreeAllChildData(bool abForce);
    void FinishedLoadingQuestReferences();
    bool IsSafeToFreeInfos();
    void AddTopic(TESTopic *apTopic);
    void RemoveTopic(TESTopic *apTopic);
    void AddBranch(DIALOGUE_TYPE aeType, BGSDialogueBranch *apBranch);
    void RemoveBranch(DIALOGUE_TYPE aeType, BGSDialogueBranch *apBranch);
    BSTArray<TESTopic *, BSTArrayHeapAllocator> *GetTopicArray(DIALOGUE_TYPE aeType, BGSDialogueBranch *apBranch);
    const BSTHashMap<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, BSTDefaultScatterTable> &QBranchedDialogue(DIALOGUE_TYPE) const;
    TESTopic *GetContainsDialogueOfSubtype(DIALOGUE_SUBTYPE aeSubtype, BGSDialogueBranch *apBranch);
    TESTopic *GetContainsKeywordDialogue(BGSKeyword *apKeyword, BGSDialogueBranch *apBranch);
    float QCompletionXP() const;
protected:
    void ClearAliasFromRef(const BGSRefAlias &arAlias, TESObjectREFR &arRef);
    void AddAliasToRef(const BGSRefAlias &arAlias, TESObjectREFR &arRef);
    void ClearStageList();
    void ClearObjectiveList();
    void ClearAliasArray();
    void CollectInstanceData();
public:
    void InitSearchTables();
private:
    void AddObjectiveSorted(BGSQuestObjective *apObjective);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > FindRefsForAlias(BGSRefAlias *apAlias, BSTSmallArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, 1> *apOutRefCollA, const BGSStoryEvent *apTriggerEvent, PeriodicUpdateTimer *apTimer, bool &arbTimedOut) const;
    bool CheckIsRefAlreadyAliased(unsigned int auiFormID) const;
    bool CheckIsLocAlreadyAliased(BGSLocation *apLoc) const;
    unsigned int GetAliasIndex(const BGSBaseAlias &auiAliasID) const;
    unsigned int GetAliasIndex(unsigned int auiAliasID) const;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > DoGetAliasedRef(unsigned int auiAliasID) const;
    BGSRefAlias *GetRefAliasAt(unsigned int auiAliasIndex) const;
    BGSRefCollectionAlias *GetRefCollAliasAt(unsigned int) const;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetAliasedRefAt(unsigned int auiAliasIndex, unsigned int auiIndex) const;
    void RemoveAliasedRefAt(unsigned int auiAliasIndex, unsigned int auiIndex);
    void RemoveAliasedRefAtFast(unsigned int auiAliasIndex, unsigned int auiIndex);
    bool RemoveAliasedRefAtIfExist(unsigned int auiAliasIndex, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    void AddAliasedRefAt(unsigned int auiAliasIndex, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    bool AddUniqueAliasedRefAt(unsigned int auiAliasIndex, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    void ReplaceAliasedRefAt(unsigned int auiAliasIndex, unsigned int auiIndex, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    void ClearAliasAtIndex(unsigned int auiAliasIndex);
    void OnLocAliasRemoved(BGSLocation *apLoc, const BGSLocAlias &arAlias);
    void SwapAliasedRefsAt(unsigned int auiAliasIndex, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahOldRef, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahNewRef);
public:
    template <class Functor>
    void ForEachTextGlobal(Functor &arFunc) const {
        if (pTextGlobalA)
            pTextGlobalA->ForEach(arFunc);
    }
    template <class Functor>
    void ForEachAlias(Functor &arkFunctor) { pAliasesA.ForEach(arkFunctor); }
    template <class Functor>
    void ForEachAlias(const Functor &arkFunctor) { pAliasesA.ForEach(arkFunctor); }
    template <class Functor>
    void ForEachAlias(Functor &arkFunctor) const { pAliasesA.ForEach(arkFunctor); }
    template <class Functor>
    void ForEachAlias(const Functor &arkFunctor) const { pAliasesA.ForEach(arkFunctor); }
    template <class Functor>
    void ForEachScene(const Functor &arkFunctor) { ScenesA.ForEach(arkFunctor); }

    // Calls arFunc(alias ID, reference) for the references of all aliases.
    template <class Functor>
    void ForEachAliasedRef(const Functor &arFunc) const {
        BSContainer::ForEachResult eresult = BSContainer::Continue;
        for (unsigned int ui = 0; ui < pAliasesA.QSize() && eresult == BSContainer::Continue; ++ui) {
            unsigned int uiid = pAliasesA[ui]->QID();
            const BSTSmallArray<BSPointerHandle<TESObjectREFR>, 1> &rarray = hAliasedHandlesA[ui];
            for (unsigned int uj = 0; uj < rarray.QSize() && eresult == BSContainer::Continue; ++uj)
                eresult = arFunc(uiid, rarray[uj]);
        }
    }

    template <class Functor>
    void ForEachRefInCollection(const Functor &arFunc, unsigned int auiAliasID) const {
        unsigned int uiindex = GetAliasIndex(auiAliasID);
        if (uiindex != 0xFFFFFFFF) {
            const BGSRefCollectionAlias *pretalias = BGSRefCollectionAlias::IsRefCollectionAlias(pAliasesA[uiindex]);
            if (pretalias)
                hAliasedHandlesA[uiindex].ForEach(arFunc);
        }
    }

    template <class Functor>
    void ForEachRefInAlias(const Functor &arFunc, unsigned int auiAliasID) const {
        unsigned int uiindex = GetAliasIndex(auiAliasID);
        if (uiindex != 0xFFFFFFFF)
            hAliasedHandlesA[uiindex].ForEach(arFunc);
    }

    // Calls functor(branch, topics) for the topics of every branch and then for those that have none.
    template <class Functor>
    void ForEachTopicArray(const Functor &functor) {
        for (unsigned int i = 0; i < BRANCHED_DIALOGUE_TYPE_COUNT; ++i)
            BranchedDialogueA[i].ForEach(functor);
        for (unsigned int i = 0; i < 6; ++i)
            functor(0, &TopicsA[i]);
    }

    template <class Functor>
    BSContainer::ForEachResult ForEachTopicInfo(const Functor &arFunctor) const {
        BSContainer::ForEachResult eresult = BSContainer::Continue;
        for (unsigned int i = 0; eresult == BSContainer::Continue && i < BRANCHED_DIALOGUE_TYPE_COUNT; ++i) {
            BranchedDialogueA[i].ForEach(
                [&](BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *apArray) -> BSContainer::ForEachResult {
                    if (apArray) {
                        apArray->ForEach([&](TESTopic *apTopic) -> BSContainer::ForEachResult {
                            eresult = apTopic->VisitTopicInfos(arFunctor);
                            return eresult;
                        });
                    }
                    return eresult;
                });
        }
        for (unsigned int i = 0; eresult == BSContainer::Continue && i < 6; ++i) {
            TopicsA[i].ForEach([&](TESTopic *apTopic) -> BSContainer::ForEachResult {
                eresult = apTopic->VisitTopicInfos(arFunctor);
                return eresult;
            });
        }
        return eresult;
    }

    template <class Functor>
    void ForEachStage(const Functor &arFunctor) const { m_listStages.ForEach(arFunctor); }
    template <class Functor>
    void ForEachObjective(const Functor &arFunctor) const { m_listObjectives.ForEach(arFunctor); }
public:
    static BGSRefAlias *pPlayerDefaultAlias;
protected:
    static BSTHashMap<unsigned int, unsigned int, BSTDefaultScatterTable> ReservedFormMap;
    static NiPointer<TESObjectREFR> pLocationsTestCharacter;
    static TESObjectREFR *pAliasTestCharacter;
    static BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hAliasTestCharacter;
    static TESQuest *pCurrPartialQuest;
    static unsigned int uiCurrPartialAliasIdx;
public:
    static const unsigned int uiTypeID = QUST_ID;
protected:
    BSTArray<BGSQuestInstanceText *, BSTArrayHeapAllocator> InstanceDataA;
    unsigned int uiCurrentInstanceID;
    BSTArray<BSTTuple<TESFile *, unsigned int>, BSTArrayHeapAllocator> FileOffsetA;
    BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator> pAliasesA;
    BSTHashMap<unsigned int, BGSLocation *, BSTDefaultScatterTable> pAliasedLocMap;
    BSTArray<BSTSmallArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, 1>, BSTArrayHeapAllocator> hAliasedHandlesA;
    BSReadWriteLock AliasAccessLock;
    BGSLocation *pNonDormantLocation;
    TESGlobal *pQuestCompleteXPGlobal;
    BSFixedString cSWFFile;
private:
    QUEST_DATA data;
    unsigned int uiEventID;
    BSTArray<TESQuestStage *, BSTArrayHeapAllocator> m_listStages;
    BSTArray<BGSQuestObjective *, BSTArrayHeapAllocator> m_listObjectives;
    BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<TESQuestStage *, BSTArrayHeapAllocator>, TESQuest::ListStagesAccess> > StageTable;
    BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<BGSQuestObjective *, BSTArrayHeapAllocator>, TESQuest::ListObjectivesAccess> > ObjectiveTable;
    BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator>, TESQuest::AliasesAccess> > AliasesTable;
    TESCondition objConditions;
    TESCondition StoryManagerConditions;
    BSTHashMap<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, BSTDefaultScatterTable> BranchedDialogueA[2];
    BSTArray<TESTopic *, BSTArrayHeapAllocator> TopicsA[6];
    BSTArray<BGSScene *, BSTArrayHeapAllocator> ScenesA;
    BSTArray<TESGlobal *, BSTArrayHeapAllocator> *pTextGlobalA;
    unsigned int uiTotalRefsAliased;
    unsigned short usCurrentStage;
    bool bAlreadyRun;
#ifndef BETAVERSION
    BSStringT<char, -1, DynamicMemoryManagementPol> cFormEditorID;
#endif
    const BGSStoryEvent *pStartEventData;
    NiPointer<QueuedPromoteQuestTask> spPromoteTask;
    BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> PromotedRefsArray;
};

struct QUEST_DATA_PERSIST {
    QUEST_DATA_PERSIST(const QUEST_DATA &);
    QUEST_DATA_PERSIST() {}
    unsigned short usFlags;
    unsigned char ucPriority;
    float fQuestDelayTime;
    QUEST_TYPE eQuestType;
};
