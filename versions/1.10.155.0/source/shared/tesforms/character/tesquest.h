#pragma once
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
    Event(const TESQuest * apQuest, QuestStatus::Status aeStatus);
    QuestStatus::Status eStatus;  // 0x0
    const TESQuest * pQuest;  // 0x8
};

}  // namespace QuestStatus

namespace TESQuestEvent {

struct Event {
    Event(TESQuestEvent::Type aChangeType, TESQuest * apQuest);
    TESQuestEvent::Type ChangeType;  // 0x0
    TESQuest * pQuest;  // 0x8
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
    QUEST_DATA();
    float fQuestDelayTime;  // 0x0
    unsigned short usFlags;  // 0x4
    unsigned char ucPriority;  // 0x6
    unsigned char ucQuestType;  // 0x7
};

class TESQuest : public BGSStoryManagerTreeForm, public TESFullName {
public:
    class HasHellosFunctor {
    public:
        HasHellosFunctor();
        BSContainer::ForEachResult operator()(TESTopic * apTopic);
        bool bHello;  // 0x0
    };
    class HasGreetingsFunctor {
    public:
        HasGreetingsFunctor();
        BSContainer::ForEachResult operator()(TESTopic * apTopic);
        bool bGreeting;  // 0x0
    };
    class ResetAllSpeechChallengesFunctor {
    public:
        ResetAllSpeechChallengesFunctor();
        BSContainer::ForEachResult operator()(BGSScene * apScene);
    };
    class OnStartUpShutDownFunctor {
    public:
        OnStartUpShutDownFunctor();
        BSContainer::ForEachResult operator()(BGSScene * apScene);
        bool bActive;  // 0x0
    };
    class RunActiveSceneFunctor {
    public:
        RunActiveSceneFunctor();
        BSContainer::ForEachResult operator()(BGSScene * apScene);
        TESQuest * pQuest;  // 0x0
    };
    class CompleteREFSceneActionFunctor {
    public:
        CompleteREFSceneActionFunctor();
        BSContainer::ForEachResult operator()(BGSScene * apScene);
        TESQuest * pQuest;  // 0x0
        TESObjectREFR * pRef;  // 0x8
    };
    class RestartSceneActionsOnForcedAliasRefFunctor {
    public:
        RestartSceneActionsOnForcedAliasRefFunctor();
        BSContainer::ForEachResult operator()(BGSScene * apScene);
        unsigned int iAliasID;  // 0x0
    };
    class GetAllMatchingInfosFunctor {
    public:
        GetAllMatchingInfosFunctor();
        BSContainer::ForEachResult operator()(TESTopic * apTopic);
        BSTArray<TESTopicInfo *, BSTArrayHeapAllocator> * pDialogueTopicInfoArray;  // 0x0
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hActor;  // 0x8
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;  // 0xc
        bool bIsConversation;  // 0x10
        TESTopic * pPrevTopic;  // 0x18
        TESTopicInfo * pInfo;  // 0x20
        bool bDipFailure;  // 0x28
        DIALOGUE_TYPE eType;  // 0x2c
        DIALOGUE_SUBTYPE eSubtype;  // 0x30
        BGSDialogueBranch * pBranch;  // 0x38
        BGSKeyword * pKeyword;  // 0x40
        bool bDone;  // 0x48
    };
    template <class T>
    class ForEachTopicFunctor {
        ForEachTopicFunctor(const TESQuest::ForEachTopicFunctor<T> & arFunctor);
        // TODO ForEachTopicFunctor: void ForEachTopicFunctor(DEPENDENT &)
    public:
        BSContainer::ForEachResult operator()(BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *) const;
    private:
        TESQuest::ForEachTopicFunctor<T> & operator=(const TESQuest::ForEachTopicFunctor<T> &);
        // TODO rFunctor: its type differs between instantiations, such as ?
    };
    struct ListStagesAccess {
        static unsigned int QKeyHash(const BSTArray<TESQuestStage *, BSTArrayHeapAllocator> & arListStages, unsigned int auiIndex);
    };
    struct ListObjectivesAccess {
        static unsigned int QKeyHash(const BSTArray<BGSQuestObjective *, BSTArrayHeapAllocator> & arListObjectives, unsigned int auiIndex);
    };
    struct AliasesAccess {
        static unsigned int QKeyHash(const BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator> & arAliases, unsigned int auiIndex);
    };
    class ClearAllSaidOnceInfosFunctor {
    public:
        BSContainer::ForEachResult operator()(TESTopic * apTopic);
    };
    class ClearArraysFunctor {
    public:
        ClearArraysFunctor();
        BSContainer::ForEachResult operator()(BGSDialogueBranch * apBranch, BSTArray<TESTopic *, BSTArrayHeapAllocator> * apArray) const;
    };
    class ContainsDialogueOfSubtypeFunctor {
    public:
        ContainsDialogueOfSubtypeFunctor(BGSDialogueBranch * apBranch, DIALOGUE_SUBTYPE aeSubtype);
        ContainsDialogueOfSubtypeFunctor();
        BSContainer::ForEachResult operator()(TESTopic * apTopic);
        TESTopic * pResult;  // 0x0
        BGSDialogueBranch * pBranch;  // 0x8
        DIALOGUE_SUBTYPE eSubtype;  // 0x10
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
    virtual bool Load(TESFile * apFile);
    virtual bool LoadPartial(TESFile * apFile);
    virtual TESFile * GetRevertFile() const;
    TESFile * GetQuestDataFile() const;
    virtual void InitItemImpl();
    virtual bool IsParentForm();
    virtual bool IsFormTypeChild(unsigned char aeType);
    static bool IsFormTypeQuestChild(unsigned char aeType);
    virtual bool FindInFileFast(TESFile * apFile);
    unsigned int GetOffsetForFile(TESFile * apFile) const;
    void SetOffsetForFile(TESFile * apFile, unsigned int aOffset);
    const QUEST_DATA & GetData() const;
    bool GetHasStage(unsigned short ausIndex) const;
    BGSQuestObjective * GetObjective(unsigned int aiIndex);
    void OnObjectiveDisplayed();
    void SetAllObjectivesComplete();
    void SetAllObjectivesFailed();
    void GetObjectiveORBlock(BSTObjectArena<BGSQuestObjective *, BSTObjectArenaScrapAlloc, 32> & arArray, BGSQuestObjective * apObjective);
    void ResetAllSpeechChallenges();
    void AddScene(BGSScene * apScene);
    void RemoveScene(BGSScene * apScene);
    const BSTArray<BGSScene *, BSTArrayHeapAllocator> & QScenes() const;
    unsigned int GetPriority() const;
    void SetPriority(unsigned char);
    bool QWaitingOnStage() const;
    void SetWaitingOnStage(bool abVal);
    bool QWaitingOnPromote() const;
    bool QIsStarting() const;
    bool QIsStopping() const;
    bool QIsStopped() const;
    bool QRunning() const;
    bool QEnabled() const;
    void SetEnabled(bool abEnabled);
    bool QAddIdleToHello() const;
    void SetAddIdleToHello(bool);
    bool QWantDormant() const;
    bool QHasDialogueData() const;
    void SetHasDialogueData(bool abVal);
    void SetWantDormant(bool abVal);
    bool GetFailed() const;
    void SetFailed(bool abFailed);
    bool QKeepInstance() const;
    void SetKeepInstance(bool abVal);
    void CalcKeepInstance();
    bool GetCompleted() const;
    void SetCompleted(bool abCompleted);
    bool GetActive() const;
    void SetActive(bool abActive);
    bool GetAllowRepeatStages() const;
    void SetAllowRepeatStages(bool);
    bool GetStartsEnabled() const;
    void SetStartsEnabled(bool abVal);
    bool GetDisplayedQuestStarted() const;
private:
    void SetDisplayedQuestStarted(bool abVal);
public:
    bool QRepeatsConditions() const;
    void SetRepeatsConditions(bool abVal);
    void CheckForRepeatConditions();
    QUEST_TYPE QQuestType() const;
    void SetQuestType(QUEST_TYPE);
    bool QRunOnce() const;
    void SetRunOnce(bool abVal);
    bool QExcludedFromExport() const;
    void SetExcludedFromExport(bool);
    bool QWarnOnAliasFillFailure() const;
    void SetWarnOnAliasFillFailure(bool);
    void CompleteREFSceneAction(TESObjectREFR * apRef);
    virtual TESCondition * QConditions();
    const TESCondition & QConditionsConst() const;
    void SetConditions(TESCondition * apCond);
    TESCondition * QStoryManagerConditions();
    const TESCondition & QStoryManagerConditionsConst() const;
    void SetStoryManagerConditions(TESCondition * apCond);
    unsigned short GetStageIndexForStageItem(TESQuestStageItem * apStageItem);
    float GetScriptProcessingDelay() const;
    void SetScriptProcessingDelay(float afVal);
    static int SortOnQuestPriority(TESQuest * const & apPtr1, TESQuest * const & apPtr2);
    const BSFixedString & QSWFFile() const;
    void SetSWFFile(const char *);
    void RunStartUpStage();
    void RunShutDownStage();
    void RestartSceneActionsOnForcedAliasRef(unsigned int aiAliasID);
    bool EnsureQuestStarted(bool & abOutStartDelayed, bool abImmediate);
    bool SetStage(unsigned short ausIndex);
    void FindCurrentStage();
    bool IsStageDone(unsigned short ausIndex);
    static void GetQuestLog(BSSimpleList<TESQuestStageItem *> * apListToFill, TESQuest * apQuest, bool abShowCompleted, bool abNewestFirst, bool abShowAll);
    unsigned int GetCurrentStage();
    void ResetQuest();
    void StartEnabledScenes();
    void StopAllScenes();
    void UpdateQuest();
    void AddQuestUpdateJob(BSJobs::JobList & arJobList);
    bool HasHellos();
    bool HasGreetings();
protected:
    void StartOrEndScenes();
    void RunActiveScenes();
public:
    virtual BGSStoryManagerTreeVisitor::VisitControl AcceptVisitor(BGSStoryManagerTreeVisitor & aVisitor);
    void UpdateCurrentTargets(BSScrapArray<TESQuestTarget *> & arTargetArray, const BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator> & arPlayerObjectives, bool abRepath);
    void UpdateCurrentTargets(QuestTargetArray & arTargetArray, const BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator> & arPlayerObjectives, bool abRepath);
    virtual unsigned int GetFormEditorIDLength() const;
    virtual const char * GetFormEditorID() const;
    virtual bool SetFormEditorID(const char *);
    TESQuestStage * GetStage(unsigned short ausIndex) const;
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void FinishLoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void Revert(BGSLoadFormBuffer * apLoadGameBuffer);
    static void PostLoadGame();
    static void ClearUnneededChildData();
    static void SaveGameStaticData(BGSSaveGameBuffer * apSaveGameBuffer);
    static void LoadGameStaticData(BGSLoadGameBuffer * apLoadGameBuffer);
    static void RevertStaticData(BGSLoadGameBuffer * apLoadGameBuffer);
    static void ClearPartialQuestData();
    int GetDialogLinesCount();
    BGSLocation * QNonDormantLocation() const;
    unsigned int QScopeEvent() const;
    void SetScopeEvent(unsigned int);
    const BGSStoryEvent * QStartingEventData() const;
    bool UpdateCurrentInstanceGlobal(TESGlobal * apGlobal);
    void FreeCurrentInstanceData();
    void ClearCachedTextDataOnAliases();
    BGSBaseAlias * GetAlias(const BSFixedString & aiAliasID) const;
    BGSBaseAlias * GetAlias(unsigned int aiAliasID) const;
    BGSRefAlias * GetRefAlias(unsigned int aiAliasID) const;
    BGSLocAlias * GetLocAlias(unsigned int aiAliasID) const;
    bool IsAliasForcedTo(unsigned int auiAliasID) const;
    void UpdateAliasForcedFromFlags();
    void StartUp();
    void ShutDown();
    bool FillAliases(const BGSStoryEvent * apTriggerEvent, PeriodicUpdateTimer * apTimer, bool * apOutTimeOut);
    void ClearAliases();
    void ClearPartialAliasFill();
    void ClearRefAlias(const BGSRefAlias * apAlias);
    void StoreRefHandleInAlias(unsigned int auiAliasID, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    void ForceRefIntoAlias(unsigned int auiAliasID, TESObjectREFR * apRef);
    void ClearRefCollectionAlias(const BGSRefCollectionAlias & arAlias);
    void AddRefToCollectionAlias(const BGSRefCollectionAlias & arAlias, TESObjectREFR & arRef);
    void RemoveRefFromCollectionAlias(const BGSRefCollectionAlias & arAlias, TESObjectREFR & arRef);
    unsigned int GetRefCollectionCount(const BGSRefCollectionAlias & arAlias);
    void GetAtRefCollection(const BGSRefCollectionAlias & arAlias, unsigned int auiIndex, NiPointer<TESObjectREFR> & arpOutRef);
    unsigned int FindRefInCollectionAlias(const BGSRefCollectionAlias & arAlias, TESObjectREFR & arRef);
    void ClearLocAlias(const BGSLocAlias * apAlias);
    void ForceLocIntoAlias(unsigned int auiAliasID, BGSLocation * apLoc);
    static bool CanLocBeAlias(BGSLocation * apLoc, bool abAllowReserved, bool abAllowCleared);
    static bool CanRefBeAlias(const SpecialRefData & apRef, bool abAllowDead, bool abAllowDisabled, bool abAllowReserved, bool abAllowDestroyed);
    static bool CanRefBeAlias(TESObjectREFR * apRef, bool abAllowDead, bool abAllowDisabled, bool abAllowReserved, bool abAllowDestroyed);
    static bool IsFormReserved(unsigned int auiFormID);
    static void ReleaseAllReservedForms();
    void ReserveAliasedForms(bool abReserve) const;
    BGSLocation * FindLocForAlias(BGSLocAlias * apAlias, const BGSStoryEvent * apTriggerEvent) const;
    void OutputAliases();
    bool QPartiallyFilled() const;
    bool QAlreadyRun() const;
    void SetAlreadyRun(bool abRun);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetAliasCollectionRef(unsigned int auiAliasID, int aiIndex) const;
    void SwapAliasedRefs(BGSRefAlias & arAlias, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahOldRef, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahNewRef);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetAliasedRef(unsigned int aiAliasID) const;
    bool IsAliasedRef(unsigned int auiAliasID, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef) const;
    BGSLocation * GetAliasedLoc(unsigned int aiAliasID) const;
    unsigned int GetFormIDAliasID(unsigned int aiFormID) const;
    static TESObjectREFR * GetAliasTestCharacter();
    static NiPointer<TESObjectREFR> GetGoodLocationsTestCharacter();
    static BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetAliasTestCharacterHandle();
    static void DestroyAliasTestCharacter();
    static void ClearConditionalAliasStateData();
    const BGSQuestInstanceText * GetInstanceData(unsigned int auiInstanceID) const;
    BGSQuestInstanceText * GetInstanceData(unsigned int auiInstanceID);
    unsigned int QCurrentInstanceID() const;
    bool HasJournalEntry() const;
    void SetCurrentJournalText(unsigned short ausStage, unsigned char aucStageItem);
    void GetCurrentJournalText(BSStringT<char, -1, DynamicMemoryManagementPol> & arOutString) const;
    void GetJournalTextForInstance(BSStringT<char, -1, DynamicMemoryManagementPol> & arOutString, unsigned int auiInstance) const;
    void GetJournalTextForStageItem(BSStringT<char, -1, DynamicMemoryManagementPol> & arOutString, unsigned short ausStage, unsigned char aucStageItem) const;
    bool GetAllMatchingInfos(TESQuest::GetAllMatchingInfosFunctor & arMatcher);
    bool GetAllMatchingInfos(DIALOGUE_TYPE aeType, DIALOGUE_SUBTYPE aeSubtype, TESObjectREFR * apActor, TESObjectREFR * apTarget, BSTArray<TESTopicInfo *, BSTArrayHeapAllocator> * apTopicInfoArray, bool abIsConversation, TESTopic * apPrevTopic, BGSDialogueBranch * apBranch, BGSKeyword * apKeyword);
    static void LoadAllChildDataForAllQuests();
    void LoadAllChildData();
    void LoadAllChildDataFromFile(TESFile * apFile, BSScrapArray<TESForm *> & arLoadedFormsA);
    void FreeAllChildData(bool abForce);
    void FinishedLoadingQuestReferences();
    bool IsSafeToFreeInfos();
    void AddTopic(TESTopic * apTopic);
    void RemoveTopic(TESTopic * apTopic);
    void AddBranch(DIALOGUE_TYPE aeType, BGSDialogueBranch * apBranch);
    void RemoveBranch(DIALOGUE_TYPE aeType, BGSDialogueBranch * apBranch);
    BSTArray<TESTopic *, BSTArrayHeapAllocator> * GetTopicArray(DIALOGUE_TYPE aeType, BGSDialogueBranch * apBranch);
    const BSTHashMap<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, BSTDefaultScatterTable> & QBranchedDialogue(DIALOGUE_TYPE) const;
    TESTopic * GetContainsDialogueOfSubtype(DIALOGUE_SUBTYPE aeSubtype, BGSDialogueBranch * apBranch);
    TESTopic * GetContainsKeywordDialogue(BGSKeyword * apKeyword, BGSDialogueBranch * apBranch);
    float QCompletionXP() const;
protected:
    void ClearAliasFromRef(const BGSRefAlias & arAlias, TESObjectREFR & arRef);
    void AddAliasToRef(const BGSRefAlias & arAlias, TESObjectREFR & arRef);
    void ClearStageList();
    void ClearObjectiveList();
    void ClearAliasArray();
    void CollectInstanceData();
public:
    void InitSearchTables();
private:
    void AddObjectiveSorted(BGSQuestObjective * apObjective);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > FindRefsForAlias(BGSRefAlias * apAlias, BSTSmallArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, 1> * apOutRefCollA, const BGSStoryEvent * apTriggerEvent, PeriodicUpdateTimer * apTimer, bool & arbTimedOut) const;
    bool CheckIsRefAlreadyAliased(unsigned int auiFormID) const;
    bool CheckIsLocAlreadyAliased(BGSLocation * apLoc) const;
    unsigned int GetAliasIndex(const BGSBaseAlias & auiAliasID) const;
    unsigned int GetAliasIndex(unsigned int auiAliasID) const;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > DoGetAliasedRef(unsigned int auiAliasID) const;
    BGSRefAlias * GetRefAliasAt(unsigned int auiAliasIndex) const;
    BGSRefCollectionAlias * GetRefCollAliasAt(unsigned int) const;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetAliasedRefAt(unsigned int auiAliasIndex, unsigned int auiIndex) const;
    void RemoveAliasedRefAt(unsigned int auiAliasIndex, unsigned int auiIndex);
    void RemoveAliasedRefAtFast(unsigned int auiAliasIndex, unsigned int auiIndex);
    bool RemoveAliasedRefAtIfExist(unsigned int auiAliasIndex, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    void AddAliasedRefAt(unsigned int auiAliasIndex, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    bool AddUniqueAliasedRefAt(unsigned int auiAliasIndex, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    void ReplaceAliasedRefAt(unsigned int auiAliasIndex, unsigned int auiIndex, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    void ClearAliasAtIndex(unsigned int auiAliasIndex);
    void OnLocAliasRemoved(BGSLocation * apLoc, const BGSLocAlias & arAlias);
    void SwapAliasedRefsAt(unsigned int auiAliasIndex, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahOldRef, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahNewRef);
public:
    static BGSRefAlias * pPlayerDefaultAlias;
protected:
    static BSTHashMap<unsigned int, unsigned int, BSTDefaultScatterTable> ReservedFormMap;
    static NiPointer<TESObjectREFR> pLocationsTestCharacter;
    static TESObjectREFR * pAliasTestCharacter;
    static BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hAliasTestCharacter;
    static TESQuest * pCurrPartialQuest;
    static unsigned int uiCurrPartialAliasIdx;
public:
    static const unsigned int uiTypeID;
protected:
    BSTArray<BGSQuestInstanceText *, BSTArrayHeapAllocator> InstanceDataA;  // 0x38
    unsigned int uiCurrentInstanceID;  // 0x50
    BSTArray<BSTTuple<TESFile *, unsigned int>, BSTArrayHeapAllocator> FileOffsetA;  // 0x58
    BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator> pAliasesA;  // 0x70
    BSTHashMap<unsigned int, BGSLocation *, BSTDefaultScatterTable> pAliasedLocMap;  // 0x88
    BSTArray<BSTSmallArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, 1>, BSTArrayHeapAllocator> hAliasedHandlesA;  // 0xb8
    BSReadWriteLock AliasAccessLock;  // 0xd0
    BGSLocation * pNonDormantLocation;  // 0xd8
    TESGlobal * pQuestCompleteXPGlobal;  // 0xe0
    BSFixedString cSWFFile;  // 0xe8
private:
    QUEST_DATA data;  // 0xf0
    unsigned int uiEventID;  // 0xf8
    BSTArray<TESQuestStage *, BSTArrayHeapAllocator> m_listStages;  // 0x100
    BSTArray<BGSQuestObjective *, BSTArrayHeapAllocator> m_listObjectives;  // 0x118
    BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<TESQuestStage *, BSTArrayHeapAllocator>, TESQuest::ListStagesAccess> > StageTable;  // 0x130
    BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<BGSQuestObjective *, BSTArrayHeapAllocator>, TESQuest::ListObjectivesAccess> > ObjectiveTable;  // 0x150
    BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator>, TESQuest::AliasesAccess> > AliasesTable;  // 0x170
    TESCondition objConditions;  // 0x190
    TESCondition StoryManagerConditions;  // 0x198
    BSTHashMap<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, BSTDefaultScatterTable> BranchedDialogueA[2];  // 0x1a0
    BSTArray<TESTopic *, BSTArrayHeapAllocator> TopicsA[6];  // 0x200
    BSTArray<BGSScene *, BSTArrayHeapAllocator> ScenesA;  // 0x290
    BSTArray<TESGlobal *, BSTArrayHeapAllocator> * pTextGlobalA;  // 0x2a8
    unsigned int uiTotalRefsAliased;  // 0x2b0
    unsigned short usCurrentStage;  // 0x2b4
    bool bAlreadyRun;  // 0x2b6
    BSStringT<char, -1, DynamicMemoryManagementPol> cFormEditorID;  // 0x2b8
    const BGSStoryEvent * pStartEventData;  // 0x2c8
    NiPointer<QueuedPromoteQuestTask> spPromoteTask;  // 0x2d0
    BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> PromotedRefsArray;  // 0x2d8
};

struct QUEST_DATA_PERSIST {
    QUEST_DATA_PERSIST(const QUEST_DATA &);
    QUEST_DATA_PERSIST();
    unsigned short usFlags;  // 0x0
    unsigned char ucPriority;  // 0x2
    float fQuestDelayTime;  // 0x4
    QUEST_TYPE eQuestType;  // 0x8
};
