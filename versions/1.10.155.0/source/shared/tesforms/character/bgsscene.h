#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bsmain/bspointerhandle.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/ai/tescondition.h"
#include "shared/formcomponents/ikeywordformbase.h"
#include "shared/formcomponents/tesform.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/character/testopicdef.h"

class Actor;
class BGSKeyword;
class BGSKeywordForm;
class BGSLoadFormBuffer;
class BGSLoadGameBuffer;
class BGSSaveFormBuffer;
class BGSSaveGameBuffer;
class BGSScene;
class BGSSceneAction;
class BGSSceneActionPlayerDialogue;
class BGSSceneActionStartScene;
class BGSScenePhase;
class BGSSoundDescriptorForm;
class BSTArrayHeapAllocator;
class TBO_InstanceData;
class TESFile;
class TESObjectREFR;
class TESPackage;
class TESQuest;
class TESTopic;
class TESTopicInfo;
struct FORM;
struct FORM_GROUP;
struct FindInfosForSceneFunctor;
struct SCENE_QUESTSTAGEDATA;
template <class T, class U, template <class, class> class V> class BSTHashMap;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T> class BSScrapArray;
template <int T, int U> class BSUntypedPointerHandle;

struct FindInfosForSceneFunctor {
    FindInfosForSceneFunctor(const FindInfosForSceneFunctor &);
    FindInfosForSceneFunctor(BSScrapArray<TESTopicInfo *> &, unsigned int, DIALOGUE_SUBTYPE, BGSKeyword *);
    BSContainer::ForEachResult operator()(TESTopic *);
    FindInfosForSceneFunctor & operator=(const FindInfosForSceneFunctor &);
    BSScrapArray<TESTopicInfo *> & rInfosA;  // 0x0
    unsigned int uiSceneID;  // 0x8
    DIALOGUE_SUBTYPE eSubtype;  // 0xc
    BGSKeyword * pKeyword;  // 0x10
};

struct SCENE_QUESTSTAGEDATA {
    SCENE_QUESTSTAGEDATA();
    unsigned short usBeginStageID;  // 0x0
    unsigned short usEndStageID;  // 0x2
};

class BGSScene : public TESForm, public IKeywordFormBase {
public:
    enum Flag {
        BeginOnQuestStart,
        StopQuestOnEnd,
        ShowAllTextInEditor,
        Repeats,
        Interruptible,
        PlayerDialogue,
        NoPlayerExitDialogue,
        PlayerRadioStation,
        BroadCastScene,
        PauseActorsCurrentSceneinDialogue,
        LookAhead,
        AllowDialogueCamera,
        NoFollowerIdleChatter,
    };
    class ResetSpeechChallengeInfosFunctor {
    public:
        ResetSpeechChallengeInfosFunctor();
        BSContainer::ForEachResult operator()(BGSSceneAction * apAction);
    };
    class SetCurrentActionCompleteFunctor {
    public:
        SetCurrentActionCompleteFunctor(BGSScene * apParent);
        BSContainer::ForEachResult operator()(BGSSceneAction * apAction);
        BGSScene * pParentScene;  // 0x0
        TESObjectREFR * pRef;  // 0x8
        SCENE_ACTION_TYPE eType;  // 0x10
    };
    class RestartAllCurrentPhaseActionsFunctor {
    public:
        RestartAllCurrentPhaseActionsFunctor(BGSScene * apScene);
        BSContainer::ForEachResult operator()(BGSSceneAction * apAction);
        BGSScene * pParentScene;  // 0x0
    };
    class ResetAllSceneActionsFunctor {
    public:
        ResetAllSceneActionsFunctor(BGSScene * apScene);
        BSContainer::ForEachResult operator()(BGSSceneAction * apAction);
        BGSScene * pParentScene;  // 0x0
    };
    class CompleteAllActionsFunctor {
    public:
        CompleteAllActionsFunctor(BGSScene * apScene);
        BSContainer::ForEachResult operator()(BGSSceneAction * apAction);
        BGSScene * pParentScene;  // 0x0
        unsigned int iPhase;  // 0x8
    };
    class AddorRemoveSceneOnActorsFunctor {
    public:
        AddorRemoveSceneOnActorsFunctor();
        BSContainer::ForEachResult operator()(unsigned int auiAliasID);
        BGSScene * pScene;  // 0x0
        bool bAdd;  // 0x8
    };
    class UpdateCurrentPhaseActionsFunctor {
    public:
        UpdateCurrentPhaseActionsFunctor(BGSScene * apParentScene);
        BSContainer::ForEachResult operator()(BGSSceneAction * apAction);
        BGSScene * pParentScene;  // 0x0
        unsigned int iphase;  // 0x8
        bool bActionsDone;  // 0xc
    };
    class StopAllActionsFunctor {
    public:
        StopAllActionsFunctor(BGSScene * apParentScene);
        BSContainer::ForEachResult operator()(BGSSceneAction * apAction);
        BGSScene * pParentScene;  // 0x0
    };
    class SetInputActionsFunctor {
    public:
        SetInputActionsFunctor(BGSScene * apParentScene);
        BSContainer::ForEachResult operator()(BGSSceneAction * apAction);
        BGSScene * pParentScene;  // 0x0
        BGSSceneActionPlayerDialogue * pCurrent;  // 0x8
        BGSSceneActionPlayerDialogue * pNext;  // 0x10
    };
    class CanActorsRunSceneFunctor {
    public:
        CanActorsRunSceneFunctor();
        BSContainer::ForEachResult operator()(unsigned int auiAliasID);
        BGSScene * pScene;  // 0x0
        bool bCanRun;  // 0x8
        bool bInHigh;  // 0x9
        bool bEndInterrupt;  // 0xa
    };
    class RestartActionFunctor {
    public:
        RestartActionFunctor(BGSScene * apParentScene);
        BSContainer::ForEachResult operator()(BGSSceneAction * apAction);
        BGSScene * pParentScene;  // 0x0
        unsigned int iAliasID;  // 0x8
        int iCurrentPhase;  // 0xc
    };
    class AllowFaceTargetFunctor {
    public:
        AllowFaceTargetFunctor(BGSScene * apParent);
        BSContainer::ForEachResult operator()(BGSSceneAction * apAction);
        BGSScene * pParentScene;  // 0x0
        TESObjectREFR * pRef;  // 0x8
        bool bFace;  // 0x10
    };
    class IsScenePackageActionActiveFunctor {
    public:
        IsScenePackageActionActiveFunctor(BGSScene * apParent);
        BSContainer::ForEachResult operator()(BGSSceneAction * apAction);
        BGSScene * pParentScene;  // 0x0
        TESPackage * pPackage;  // 0x8
        bool bActive;  // 0x10
        Actor * pActor;  // 0x18
    };
    class IsDialogueWaitFunctor {
    public:
        IsDialogueWaitFunctor();
        BSContainer::ForEachResult operator()(unsigned int auiAliasID);
        BGSScene * pScene;  // 0x0
        Actor * pSpeaker;  // 0x8
        Actor * pTarget;  // 0x10
        bool bResult;  // 0x18
    };
    class DisplaySpeechChallengeFunctor {
    public:
        DisplaySpeechChallengeFunctor(unsigned int auiPhase);
        BSContainer::ForEachResult operator()(BGSSceneAction * apAction);
        BGSScene * pScene;  // 0x0
        bool bFoundtext;  // 0x8
        unsigned int uiPhase;  // 0xc
    };
    class StartSceneActionsOnEarlyExit {
    public:
        StartSceneActionsOnEarlyExit(BGSScene * apParentScene);
        BSContainer::ForEachResult operator()(BGSSceneAction * apAction);
        BGSScene * pParentScene;  // 0x0
    };
    class SetSoundForRadioActionFunctor {
    public:
        SetSoundForRadioActionFunctor(BGSScene * apParentScene, TESObjectREFR * apRef);
        BSContainer::ForEachResult operator()(BGSSceneAction * apAction);
        TESObjectREFR * pRef;  // 0x0
        BGSScene * pParentScene;  // 0x8
        BGSSoundDescriptorForm * pSound;  // 0x10
        unsigned int iID;  // 0x18
    };
    class FindCenterPointFunctor {
    public:
        FindCenterPointFunctor(BGSScene * apParentScene);
        BSContainer::ForEachResult operator()(unsigned int auiAliasID);
        BGSScene * pParentScene;  // 0x0
        NiPoint3 MinLocation;  // 0x8
        NiPoint3 MaxLocation;  // 0x14
        unsigned short usCount;  // 0x20
        bool bIgnoreParentScene;  // 0x22
    };
    class GetOnlyStartSceneActionActiveInPhaseFunctor {
    public:
        GetOnlyStartSceneActionActiveInPhaseFunctor(BGSScene * apParentScene, BGSSceneActionStartScene * apAction);
        BSContainer::ForEachResult operator()(BGSSceneAction * apAction);
        BGSScene * pParentScene;  // 0x0
        BGSSceneActionStartScene * pAction;  // 0x8
        bool bOnlyAction;  // 0x10
    };
    enum BOOL_BITS {
        BOOL_ACTIVE = 1,
        BOOL_PHASEACTIONDONE,
        BOOL_PAUSE_SCENE = 4,
        BOOL_SCENE_SCRIPT_FINISHED = 8,
        BOOL_NEEDS_TO_END = 16,
        BOOL_RANDOM = 32,
        BOOL_COMBAT_PAUSE = 64,
        BOOL_DIALOGUE_PAUSE = 128,
        BOOL_OBSERVE_COMBAT_PAUSE = 256,
        BOOL_PLAYER_WALKED_AWAY = 512,
        BOOL_NO_UPDATE = 0x400,
        BOOL_INHERITED_PHASES = 0x800,
        BOOL_QUEUE_ACTIVE = 0x100000,
        BOOL_SCENE_JUMP_ACTIVE = 0x200000,
        BOOL_GAME_PAUSE = 0x400000,
    };
protected:
    void SetField(unsigned int, unsigned int, unsigned int);
    unsigned int GetField(unsigned int, unsigned int) const;
    void SetBit(bool bVal, unsigned int uMask);
    bool GetBit(unsigned int uMask) const;
public:
    BGSScene();
    virtual ~BGSScene();
    static void KillSDM();
    void AddActorAlias(unsigned int aiAliasID);
    void RemoveActorAlias(unsigned int aiAliasID);
    void AddPhase(BGSScenePhase * apPhase, unsigned int auiBeforePosition);
    void RemovePhase(BGSScenePhase * apPhase);
    void AddAction(BGSSceneAction * apAction);
    void RemoveAction(BGSSceneAction * apAction, bool abMarkAllChildrenDeleted);
    virtual bool HasKeyword(const BGSKeyword * apKeyword, const TBO_InstanceData * apData) const;
    virtual void CollectAllKeywords(BSScrapArray<const BGSKeyword *> & arOutKeywordA, const TBO_InstanceData * apData) const;
    virtual bool Load(TESFile * apFile);
    virtual void InitItemImpl();
    virtual void ClearData();
    virtual void SetAltered(bool abVal);
    virtual bool BelongsInGroup(FORM * apGroupFORM, bool abAllowParentGroups, bool abCurrentOnly);
    virtual void CreateGroupData(FORM * apOutGroupFORM, FORM_GROUP * apParentGroup);
    void SetSceneProgressionType(unsigned int aiAliasID, ACTOR_ACTION_TYPE aeAction, SCENE_PROGRESSION_TYPE aeProgression);
    SCENE_PROGRESSION_TYPE GetSceneProgressionType(unsigned int aiAliasID, ACTOR_ACTION_TYPE aeAction) const;
    bool GetSceneActorFlagValue(unsigned int aiAliasID, SCENE_ACTOR_FLAG aeFlag) const;
    void SetSceneActorFlagValue(unsigned int aiAliasID, SCENE_ACTOR_FLAG aeFlag, bool abValue);
    bool GetUsesAlias(unsigned int aiID) const;
    BGSSceneAction * GetActionFromID(unsigned int aiUniqueID) const;
    bool ComputeSceneActorFlagValue(const TESObjectREFR * apRef, SCENE_ACTOR_FLAG aeFlag) const;
    const BSTArray<BGSScenePhase *, BSTArrayHeapAllocator> & QPhases() const;
    BGSScenePhase * QPhase(unsigned int auiIndex) const;
    const BSTArray<BGSSceneAction *, BSTArrayHeapAllocator> & QActions() const;
    TESQuest * QParentQuest() const;
    void SetParentQuest(TESQuest * apQuest);
    BGSScene * QTemplateScene() const;
    void SetTemplateScene(BGSScene *);
    void CopyInheritedPhasesAndActions();
    const BSTArray<unsigned int, BSTArrayHeapAllocator> & GetActors() const;
    unsigned int GetActorCount() const;
    const BSTArray<unsigned int, BSTArrayHeapAllocator> & GetActorFlags() const;
    const BSTArray<unsigned int, BSTArrayHeapAllocator> & GetActorProgressionFlags() const;
    bool QFlagIsSet(BGSScene::Flag aeFlag) const;
    void SetFlag(BGSScene::Flag aeFlag, bool abValue);
    bool QStartsEnabled() const;
    bool QStopsQuest() const;
    bool QShowAllTextInEditor() const;
    bool QSceneRepeats() const;
    bool QSceneInterruptible() const;
    bool QPlayerDialogueScene() const;
    bool QNoPlayerDialogueExit() const;
    bool QRadioStationActive() const;
    bool QBroadCastScene() const;
    bool QPauseActorsCurrentSceneinDialogue() const;
    bool QAllowDialogueCamera() const;
    bool QNoFollowerIdleChatter() const;
    bool QLookAhead() const;
    void SetLookAhead(bool abFlag);
    void SetSceneInterruptible(bool abFlag);
    void SetRadioStationActive(bool abFlag);
    void SetBroadCastScene(bool abFlag);
    void SetPauseActorsCurrentSceneinDialogue(bool);
    void SetAllowDialogueCamera(bool);
    void SetNoFollowerIdleChatter(bool);
    float GetDialogueCameraDistance();
    void SetDialogueCameraDistance(float afDistance);
    float GetMaxDialogueDistanceRaw();
    float GetMaxDialogueDistance();
    void SetMaxDialogueDistance(float afDistance);
    float GetMaxDialogueFOV(float & afChangeRate);
    void SetMaxDialogueFOV(float afFOV);
    void GetQuestStages(unsigned short & arusBeginStage, unsigned short & arusEndStage) const;
    void SetQuestStages(unsigned short ausBeginStage, unsigned short ausEndStage);
    void ValidateQuestStage(unsigned short ausStageIndex, const char * asStageErrorName) const;
    void StartOrEndScene();
    void RunScene();
    void InterruptScene();
    bool CanActorsRunScene();
    bool AllowFaceTarget(TESObjectREFR * apRef);
    void CheckforScenePackage(Actor * apActor);
    float GetDialogueActionPlayerFOV(float & afChange);
    void CompleteActionforRef(TESObjectREFR * apRef);
    void EvaluateOutsideActorAction(const TESObjectREFR * apRef, ACTOR_ACTION_TYPE aeAction, bool abActionDone);
    void EvaluateProgressionFlag(SCENE_PROGRESSION_TYPE aeType, bool abActionDone, ACTOR_ACTION_TYPE aeAction);
    void SetSceneActive(bool abFlag);
    bool QSceneActive() const;
    void SetQueueSceneInactive(bool abFlag);
    bool QQueueSceneInactive() const;
    void ForceSceneStart();
    bool QCombatPause() const;
    void SetCombatPause(bool abFlag);
    bool QDialoguePause() const;
    void SetDialoguePause(bool abFlag);
    bool QGamePause() const;
    void SetGamePause(bool abFlag);
    bool QObserveCombatPause() const;
    void SetObserveCombatPause(bool abFlag);
    void SetScenePaused(bool abFlag);
    bool QScenePaused() const;
    void SetSceneRandomDialoguePack();
    void RestartActiveActionForAlias(unsigned int auiID);
    void SetCurrentActionComplete(TESObjectREFR * apRef, SCENE_ACTION_TYPE aeType);
    bool GetSceneActionComplete(unsigned int auiID) const;
    float GetSceneActionPercent(unsigned int auiID) const;
    bool QNeedsToEnd() const;
    void SetNeedsToEnd(bool abFlag);
    bool QPhaseActionsDone() const;
    void SetPhaseActionsDone(bool abFlag);
    void SetSceneScriptFinished(bool abFlag);
    bool QSceneScriptFinished() const;
    void SetSceneJumpActive(bool);
    bool QSceneJumpActive() const;
    static void ScriptCallback(unsigned int auiSceneId);
    unsigned int QCurrentPhase() const;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetLastSpeaker();
    void SetLastSpeakerID(unsigned int aiValue);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetLastTarget();
    void SetLastTarget(TESObjectREFR * apRef);
    bool IsScenePackageActionActive(TESPackage * apPackage, Actor * apActor);
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void Revert(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void InitLoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    bool QSceneRandom() const;
    void SetSceneRandom(bool abFlag);
    bool QPlayerWalkedAway() const;
    void SetPlayerWalkAway(bool abFlag);
    bool QNoUpdate() const;
    void SetNoUpdate(bool abFlag);
    bool ShouldNotRotateToTrack();
    void SetNotShouldRotateToTrack(bool abRotate);
    void StartWalkAway();
    void ResetSpeechChallengeInfos();
    void ResetAllSceneActions();
    void CompleteAllActions(unsigned int auiPhase);
    void EndAllSceneDialogue();
    void SetSoundForRadioAction(TESObjectREFR * apRef, BGSSoundDescriptorForm * apSound, unsigned int aiID);
    bool GetOnlyStartSceneActionActiveInPhase(BGSSceneActionStartScene * apAction);
    NiPoint3 FindSceneCenterPoint(bool abIgnoreParentScene);
    float CalcClosestActorDistSq() const;
    unsigned int GetReferencesSceneID(const TESObjectREFR * apRef) const;
    bool DisplayPlayerSpeechChallenge();
    float QMaxRefCenterDistance();
    static void SaveGameStaticData(BGSSaveGameBuffer * apSaveGameBuffer);
    static void LoadGameStaticData(BGSLoadGameBuffer * apLoadGameBuffer);
    static void RevertStaticData(BGSLoadGameBuffer *);
    void SetInputActionsScene();
    void SetStartPhase(unsigned int aiStart);
    void RestartAllCurrentPhaseActions();
protected:
    void UpdateCurrentPhaseActions();
    void StopAllActions();
    void AddorRemoveSceneOnActors(bool abAdd);
    void SetPausedAction(ACTOR_ACTION_TYPE aeAction, bool abValue);
public:
    static const unsigned int uiTypeID;
protected:
    static BSTHashMap<BGSScene *, float, BSTDefaultScatterTable> DialogueCameraDistanceOverrideMap;
    static BSTHashMap<BGSScene *, float, BSTDefaultScatterTable> PlayerDialogueDistanceOverrideMap;
    static BSTHashMap<BGSScene *, float, BSTDefaultScatterTable> PlayerDialogueFOVOverrideMap;
    static BSTHashMap<const BGSScene *, BGSKeywordForm *, BSTDefaultScatterTable> AllKeywordDataMap;
    static BSTHashMap<const BGSScene *, SCENE_QUESTSTAGEDATA, BSTDefaultScatterTable> AllQuestStageDataMap;
    NiTFlags<unsigned int, BGSScene> m_uFlags;  // 0x28
    BSTArray<BGSScenePhase *, BSTArrayHeapAllocator> PhasesA;  // 0x30
    BSTArray<unsigned int, BSTArrayHeapAllocator> ActorsA;  // 0x48
    BSTArray<unsigned int, BSTArrayHeapAllocator> ActorFlagsA;  // 0x60
    BSTArray<unsigned int, BSTArrayHeapAllocator> ActorProgressionFlagsA;  // 0x78
    BSTArray<BGSSceneAction *, BSTArrayHeapAllocator> ActionsA;  // 0x90
    TESQuest * pParentQuest;  // 0xa8
    BGSScene * pTemplateScene;  // 0xb0
    unsigned int uiFlags;  // 0xb8
    TESCondition RepeatConditions;  // 0xc0
    unsigned int iSpeakerID;  // 0xc8
    unsigned int iCurrentActivePhase;  // 0xcc
    unsigned int iStartPhase;  // 0xd0
    float fRandomSceneTimer;  // 0xd4
    float fMaxREFDistanceCenter;  // 0xd8
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTargetRef;  // 0xdc
    bool bShouldNotRotateToTrack;  // 0xe0
};
