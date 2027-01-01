#pragma once
#include "bscore/bstscattertable.h"
#include "bscore/bsthashmap.h"
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bsmain/bspointerhandle.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/ai/tescondition.h"
#include "shared/formcomponents/ikeywordformbase.h"
#include "shared/formcomponents/tesform.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/character/testopicdef.h"
#ifdef BETAVERSION
class IDebugText;
#endif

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
template <class T> class BSScrapArray;

struct FindInfosForSceneFunctor {
    FindInfosForSceneFunctor(const FindInfosForSceneFunctor &);
    FindInfosForSceneFunctor(BSScrapArray<TESTopicInfo *> &, unsigned int, DIALOGUE_SUBTYPE, BGSKeyword *);
    BSContainer::ForEachResult operator()(TESTopic *);
    FindInfosForSceneFunctor &operator=(const FindInfosForSceneFunctor &);
    BSScrapArray<TESTopicInfo *> &rInfosA;
    unsigned int uiSceneID;
    DIALOGUE_SUBTYPE eSubtype;
    BGSKeyword *pKeyword;
};

struct SCENE_QUESTSTAGEDATA {
    SCENE_QUESTSTAGEDATA();
    unsigned short usBeginStageID;
    unsigned short usEndStageID;
};

extern SettingT<GameSettingCollection> fAIInDialogueModeWithPlayerDistance;

extern SettingT<GameSettingCollection> fAIInDialogueModeWithPlayerDistance;

class BGSScene : public TESForm, public IKeywordFormBase {
public:
#ifdef BETAVERSION
    class PrintActorInfoFunctor {
    public:
        PrintActorInfoFunctor() : pScene(0) {}
        BSContainer::ForEachResult operator()(unsigned int auiAliasID);
        BGSScene *pScene;
    };
#endif
#ifdef BETAVERSION
    class PrintActiveActionsFunctor {
    public:
        PrintActiveActionsFunctor(BGSScene *apParent) : pParentScene(apParent), pRef(0), pDebugText(0) {}
        BSContainer::ForEachResult operator()(BGSSceneAction *apAction);
        BGSScene *pParentScene;
        TESObjectREFR *pRef;
        IDebugText *pDebugText;
    };
#endif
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
        ResetSpeechChallengeInfosFunctor() {}
        BSContainer::ForEachResult operator()(BGSSceneAction *apAction);
    };
    class SetCurrentActionCompleteFunctor {
    public:
        SetCurrentActionCompleteFunctor(BGSScene *apParent) : pParentScene(apParent), pRef(0), eType(SAT_DIALOGUE) {}
        BSContainer::ForEachResult operator()(BGSSceneAction *apAction);
        BGSScene *pParentScene;
        TESObjectREFR *pRef;
        SCENE_ACTION_TYPE eType;
    };
    class RestartAllCurrentPhaseActionsFunctor {
    public:
        RestartAllCurrentPhaseActionsFunctor(BGSScene *apScene) : pParentScene(apScene) {}
        BSContainer::ForEachResult operator()(BGSSceneAction *apAction);
        BGSScene *pParentScene;
    };
    class ResetAllSceneActionsFunctor {
    public:
        ResetAllSceneActionsFunctor(BGSScene *apScene) : pParentScene(apScene) {}
        BSContainer::ForEachResult operator()(BGSSceneAction *apAction);
        BGSScene *pParentScene;
    };
    class CompleteAllActionsFunctor {
    public:
        CompleteAllActionsFunctor(BGSScene *apScene) : pParentScene(apScene), iPhase(0) {}
        BSContainer::ForEachResult operator()(BGSSceneAction *apAction);
        BGSScene *pParentScene;
        unsigned int iPhase;
    };
    class AddorRemoveSceneOnActorsFunctor {
    public:
        AddorRemoveSceneOnActorsFunctor() : pScene(0), bAdd(false) {}
        BSContainer::ForEachResult operator()(unsigned int auiAliasID);
        BGSScene *pScene;
        bool bAdd;
    };
    class UpdateCurrentPhaseActionsFunctor {
    public:
        UpdateCurrentPhaseActionsFunctor(BGSScene *apParentScene) : pParentScene(apParentScene), iphase(0), bActionsDone(true) {}
        BSContainer::ForEachResult operator()(BGSSceneAction *apAction);
        BGSScene *pParentScene;
        unsigned int iphase;
        bool bActionsDone;
    };
    class StopAllActionsFunctor {
    public:
        StopAllActionsFunctor(BGSScene *apParentScene) : pParentScene(apParentScene) {}
        BSContainer::ForEachResult operator()(BGSSceneAction *apAction);
        BGSScene *pParentScene;
    };
    class SetInputActionsFunctor {
    public:
        SetInputActionsFunctor(BGSScene *apParentScene) : pParentScene(apParentScene), pCurrent(0), pNext(0) {}
        BSContainer::ForEachResult operator()(BGSSceneAction *apAction);
        BGSScene *pParentScene;
        BGSSceneActionPlayerDialogue *pCurrent;
        BGSSceneActionPlayerDialogue *pNext;
    };
    class CanActorsRunSceneFunctor {
    public:
        CanActorsRunSceneFunctor() : pScene(0) {
            bCanRun = true;
            bInHigh = false;
            bEndInterrupt = false;
        }
        BSContainer::ForEachResult operator()(unsigned int auiAliasID);
        BGSScene *pScene;
        bool bCanRun;
        bool bInHigh;
        bool bEndInterrupt;
    };
    class RestartActionFunctor {
    public:
        RestartActionFunctor(BGSScene *apParentScene) : pParentScene(apParentScene), iAliasID(0), iCurrentPhase(0) {}
        BSContainer::ForEachResult operator()(BGSSceneAction *apAction);
        BGSScene *pParentScene;
        unsigned int iAliasID;
        int iCurrentPhase;
    };
    class AllowFaceTargetFunctor {
    public:
        AllowFaceTargetFunctor(BGSScene *apParent) : pParentScene(apParent), pRef(0), bFace(false) {}
        BSContainer::ForEachResult operator()(BGSSceneAction *apAction);
        BGSScene *pParentScene;
        TESObjectREFR *pRef;
        bool bFace;
    };
    class IsScenePackageActionActiveFunctor {
    public:
        IsScenePackageActionActiveFunctor(BGSScene *apParent) : pParentScene(apParent), pPackage(0), bActive(false), pActor(0) {}
        BSContainer::ForEachResult operator()(BGSSceneAction *apAction);
        BGSScene *pParentScene;
        TESPackage *pPackage;
        bool bActive;
        Actor *pActor;
    };
    class IsDialogueWaitFunctor {
    public:
        IsDialogueWaitFunctor() : pScene(0), pSpeaker(0), pTarget(0), bResult(true) {}
        BSContainer::ForEachResult operator()(unsigned int auiAliasID);
        BGSScene *pScene;
        Actor *pSpeaker;
        Actor *pTarget;
        bool bResult;
    };
    class DisplaySpeechChallengeFunctor {
    public:
        DisplaySpeechChallengeFunctor(unsigned int auiPhase) : pScene(0), bFoundtext(false), uiPhase(auiPhase) {}
        BSContainer::ForEachResult operator()(BGSSceneAction *apAction);
        BGSScene *pScene;
        bool bFoundtext;
        unsigned int uiPhase;
    };
    class StartSceneActionsOnEarlyExit {
    public:
        StartSceneActionsOnEarlyExit(BGSScene *apParentScene) : pParentScene(apParentScene) {}
        BSContainer::ForEachResult operator()(BGSSceneAction *apAction);
        BGSScene *pParentScene;
    };
    class SetSoundForRadioActionFunctor {
    public:
        SetSoundForRadioActionFunctor(BGSScene *apParentScene, TESObjectREFR *apRef)
            : pRef(apRef), pParentScene(apParentScene), iID(0xFFFFFFFF) {}
        BSContainer::ForEachResult operator()(BGSSceneAction *apAction);
        TESObjectREFR *pRef;
        BGSScene *pParentScene;
        BGSSoundDescriptorForm *pSound;
        unsigned int iID;
    };
    class FindCenterPointFunctor {
    public:
        FindCenterPointFunctor(BGSScene *apParentScene)
            : pParentScene(apParentScene), MinLocation(FLT_MAX, FLT_MAX, FLT_MAX), MaxLocation(FLT_MIN, FLT_MIN, FLT_MIN), usCount(0),
              bIgnoreParentScene(false) {}
        BSContainer::ForEachResult operator()(unsigned int auiAliasID);
        BGSScene *pParentScene;
        NiPoint3 MinLocation;
        NiPoint3 MaxLocation;
        unsigned short usCount;
        bool bIgnoreParentScene;
    };
    class GetOnlyStartSceneActionActiveInPhaseFunctor {
    public:
        GetOnlyStartSceneActionActiveInPhaseFunctor(BGSScene *apParentScene, BGSSceneActionStartScene *apAction)
            : pParentScene(apParentScene), pAction(apAction), bOnlyAction(true) {}
        BSContainer::ForEachResult operator()(BGSSceneAction *apAction);
        BGSScene *pParentScene;
        BGSSceneActionStartScene *pAction;
        bool bOnlyAction;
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
    void SetBit(bool bVal, unsigned int uMask) { m_uFlags.SetBit(bVal, uMask); }
    bool GetBit(unsigned int uMask) const { return m_uFlags.GetBit(uMask); }
public:
    BGSScene();
    virtual ~BGSScene();
    static void KillSDM();
    void AddActorAlias(unsigned int aiAliasID);
    void RemoveActorAlias(unsigned int aiAliasID);
    void AddPhase(BGSScenePhase *apPhase, unsigned int auiBeforePosition);
    void RemovePhase(BGSScenePhase *apPhase);
    void AddAction(BGSSceneAction *apAction);
    void RemoveAction(BGSSceneAction *apAction, bool abMarkAllChildrenDeleted);
    virtual bool HasKeyword(const BGSKeyword *apKeyword, const TBO_InstanceData *apData) const;
    virtual void CollectAllKeywords(BSScrapArray<const BGSKeyword *> &arOutKeywordA, const TBO_InstanceData *apData) const;
    virtual bool Load(TESFile *apFile);
    virtual void InitItemImpl();
    virtual void ClearData();
    virtual void SetAltered(bool abVal);
    virtual bool BelongsInGroup(FORM *apGroupFORM, bool abAllowParentGroups, bool abCurrentOnly);
    virtual void CreateGroupData(FORM *apOutGroupFORM, FORM_GROUP *apParentGroup);
    void SetSceneProgressionType(unsigned int aiAliasID, ACTOR_ACTION_TYPE aeAction, SCENE_PROGRESSION_TYPE aeProgression);
    SCENE_PROGRESSION_TYPE GetSceneProgressionType(unsigned int aiAliasID, ACTOR_ACTION_TYPE aeAction) const;
    bool GetSceneActorFlagValue(unsigned int aiAliasID, SCENE_ACTOR_FLAG aeFlag) const;
    void SetSceneActorFlagValue(unsigned int aiAliasID, SCENE_ACTOR_FLAG aeFlag, bool abValue);
    bool GetUsesAlias(unsigned int aiID) const;
    BGSSceneAction *GetActionFromID(unsigned int aiUniqueID) const;
    bool ComputeSceneActorFlagValue(const TESObjectREFR *apRef, SCENE_ACTOR_FLAG aeFlag) const;
    const BSTArray<BGSScenePhase *> &QPhases() const { return PhasesA; }
    BGSScenePhase *QPhase(unsigned int auiIndex) const { return auiIndex < PhasesA.QSize() ? PhasesA[auiIndex] : 0; }
    const BSTArray<BGSSceneAction *> &QActions() const { return ActionsA; }
    TESQuest *QParentQuest() const { return pParentQuest; }
    void SetParentQuest(TESQuest *apQuest) { pParentQuest = apQuest; }
    BGSScene *QTemplateScene() const { return pTemplateScene; }
    void SetTemplateScene(BGSScene *);
    void CopyInheritedPhasesAndActions();
    const BSTArray<unsigned int> &GetActors() const;
    unsigned int GetActorCount() const;
    const BSTArray<unsigned int> &GetActorFlags() const;
    const BSTArray<unsigned int> &GetActorProgressionFlags() const;
    bool QFlagIsSet(BGSScene::Flag aeFlag) const { return uiFlags & (1 << aeFlag); }
    void SetFlag(BGSScene::Flag aeFlag, bool abValue) {
        if (abValue)
            uiFlags |= 1 << aeFlag;
        else
            uiFlags &= ~(1 << aeFlag);
    }
    bool QStartsEnabled() const { return (uiFlags & (1 << BeginOnQuestStart)) ? true : false; }
    bool QStopsQuest() const { return (uiFlags & (1 << StopQuestOnEnd)) ? true : false; }
    bool QShowAllTextInEditor() const;
    bool QSceneRepeats() const { return (uiFlags & (1 << Repeats)) ? true : false; }
    bool QSceneInterruptible() const { return (uiFlags & (1 << Interruptible)) ? true : false; }
    bool QPlayerDialogueScene() const {
        return pTemplateScene ? pTemplateScene->QPlayerDialogueScene() : ((uiFlags & (1 << PlayerDialogue)) ? true : false);
    }
    bool QNoPlayerDialogueExit() const {
        return pTemplateScene ? ((pTemplateScene->uiFlags & (1 << NoPlayerExitDialogue)) ? true : false)
               : ((uiFlags & (1 << NoPlayerExitDialogue)) ? true : false);
    }
    bool QRadioStationActive() const { return (uiFlags & (1 << PlayerRadioStation)) ? true : false; }
    bool QBroadCastScene() const { return (uiFlags & (1 << BroadCastScene)) ? true : false; }
    bool QPauseActorsCurrentSceneinDialogue() const;
    bool QAllowDialogueCamera() const {
        return QPlayerDialogueScene() ? !((uiFlags & (1 << AllowDialogueCamera)) ? true : false)
               : ((uiFlags & (1 << AllowDialogueCamera)) ? true : false);
    }
    bool QNoFollowerIdleChatter() const { return (uiFlags & (1 << NoFollowerIdleChatter)) ? true : false; }
    bool QLookAhead() const { return (uiFlags & (1 << LookAhead)) ? true : false; }
    void SetLookAhead(bool abFlag) {
        if (abFlag)
            uiFlags |= (1 << LookAhead);
        else
            uiFlags &= ~(1 << LookAhead);
    }
    void SetSceneInterruptible(bool abFlag) {
        if (abFlag)
            uiFlags |= (1 << Interruptible);
        else
            uiFlags &= ~(1 << Interruptible);
    }
    void SetRadioStationActive(bool abFlag) {
        if (abFlag)
            uiFlags |= (1 << PlayerRadioStation);
        else
            uiFlags &= ~(1 << PlayerRadioStation);
    }
    void SetBroadCastScene(bool abFlag) {
        if (abFlag)
            uiFlags |= (1 << BroadCastScene);
        else
            uiFlags &= ~(1 << BroadCastScene);
    }
    void SetPauseActorsCurrentSceneinDialogue(bool);
    void SetAllowDialogueCamera(bool);
    void SetNoFollowerIdleChatter(bool);
    float GetDialogueCameraDistance();
    void SetDialogueCameraDistance(float afDistance) {
        if (afDistance <= 0.0f)
            DialogueCameraDistanceOverrideMap.Remove(this);
        else
            DialogueCameraDistanceOverrideMap.SetAt(this, afDistance);
    }
    float GetMaxDialogueDistanceRaw() {
        float fdistance = 0.0f;
        PlayerDialogueDistanceOverrideMap.GetAt(this, fdistance);
        return fdistance;
    }
    float GetMaxDialogueDistance() {
        BGSScene *pscene = pTemplateScene ? pTemplateScene : this;
        float fdistance = pscene->GetMaxDialogueDistanceRaw();
        if (fdistance == 0.0f)
            fdistance = fAIInDialogueModeWithPlayerDistance.Float();
        return fdistance;
    }
    void SetMaxDialogueDistance(float afDistance) {
        if (afDistance <= 0.0f)
            PlayerDialogueDistanceOverrideMap.Remove(this);
        else
            PlayerDialogueDistanceOverrideMap.SetAt(this, afDistance);
    }
    float GetMaxDialogueFOV(float &afChangeRate) {
        float ffov = 0.0f;
        if (QPlayerDialogueScene()) {
            PlayerDialogueFOVOverrideMap.GetAt(this, ffov);
            if (ffov < 20.0f)
                ffov = 0.0f;
        } else {
            ffov = GetDialogueActionPlayerFOV(afChangeRate);
        }
        return ffov;
    }
    void SetMaxDialogueFOV(float afFOV) {
        if (afFOV <= 0.0f)
            PlayerDialogueFOVOverrideMap.Remove(this);
        else
            PlayerDialogueFOVOverrideMap.SetAt(this, afFOV);
    }
    void GetQuestStages(unsigned short &arusBeginStage, unsigned short &arusEndStage) const;
    void SetQuestStages(unsigned short ausBeginStage, unsigned short ausEndStage);
    void ValidateQuestStage(unsigned short ausStageIndex, const char *asStageErrorName) const;
    void StartOrEndScene();
    void RunScene();
    void InterruptScene();
    bool CanActorsRunScene();
    bool AllowFaceTarget(TESObjectREFR *apRef);
    void CheckforScenePackage(Actor *apActor);
    float GetDialogueActionPlayerFOV(float &afChange);
    void CompleteActionforRef(TESObjectREFR *apRef);
    void EvaluateOutsideActorAction(const TESObjectREFR *apRef, ACTOR_ACTION_TYPE aeAction, bool abActionDone);
    void EvaluateProgressionFlag(SCENE_PROGRESSION_TYPE aeType, bool abActionDone, ACTOR_ACTION_TYPE aeAction);
    void SetSceneActive(bool abFlag);
    bool QSceneActive() const { return GetBit(0x1); }
    void SetQueueSceneInactive(bool abFlag) { SetBit(abFlag, 0x100000); }
    bool QQueueSceneInactive() const { return GetBit(0x100000); }
    void ForceSceneStart();
    bool QCombatPause() const { return GetBit(0x40); }
    void SetCombatPause(bool abFlag) { SetBit(abFlag, 0x40); }
    bool QDialoguePause() const { return GetBit(0x80); }
    void SetDialoguePause(bool abFlag) { SetBit(abFlag, 0x80); }
    bool QGamePause() const { return GetBit(0x400000); }
    void SetGamePause(bool abFlag) { SetBit(abFlag, 0x400000); }
    bool QObserveCombatPause() const { return GetBit(0x100); }
    void SetObserveCombatPause(bool abFlag) { SetBit(abFlag, 0x100); }
    void SetScenePaused(bool abFlag) { SetBit(abFlag, 0x4); }
    bool QScenePaused() const { return GetBit(0x4); }
    void SetSceneRandomDialoguePack();
    void RestartActiveActionForAlias(unsigned int auiID);
    void SetCurrentActionComplete(TESObjectREFR *apRef, SCENE_ACTION_TYPE aeType);
    bool GetSceneActionComplete(unsigned int auiID) const;
    float GetSceneActionPercent(unsigned int auiID) const;
    bool QNeedsToEnd() const { return GetBit(0x10); }
    void SetNeedsToEnd(bool abFlag) { SetBit(abFlag, 0x10); }
    bool QPhaseActionsDone() const { return GetBit(0x2); }
    void SetPhaseActionsDone(bool abFlag) { SetBit(abFlag, 0x2); }
    void SetSceneScriptFinished(bool abFlag) { SetBit(abFlag, 0x8); }
    bool QSceneScriptFinished() const { return GetBit(0x8); }
    void SetSceneJumpActive(bool);
    bool QSceneJumpActive() const;
    static void ScriptCallback(unsigned int auiSceneId);
    unsigned int QCurrentPhase() const { return iCurrentActivePhase; }
    BSPointerHandle<TESObjectREFR> GetLastSpeaker();
    void SetLastSpeakerID(unsigned int aiValue);
    BSPointerHandle<TESObjectREFR> GetLastTarget();
    void SetLastTarget(TESObjectREFR *apRef) {
        if (QAllowDialogueCamera() || QPlayerDialogueScene())
            hTargetRef = apRef->GetHandle();
    }
    bool IsScenePackageActionActive(TESPackage *apPackage, Actor *apActor);
    virtual void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    virtual void Revert(BGSLoadFormBuffer *apLoadGameBuffer);
    virtual void InitLoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    bool QSceneRandom() const { return GetBit(0x20); }
    void SetSceneRandom(bool abFlag) { SetBit(abFlag, 0x20); }
    bool QPlayerWalkedAway() const { return GetBit(0x200); }
    void SetPlayerWalkAway(bool abFlag);
    bool QNoUpdate() const { return GetBit(0x400); }
    void SetNoUpdate(bool abFlag) { SetBit(abFlag, 0x400); }
    bool ShouldNotRotateToTrack();
    void SetNotShouldRotateToTrack(bool abRotate) { bShouldNotRotateToTrack = abRotate; }
    void StartWalkAway();
    void ResetSpeechChallengeInfos();
    void ResetAllSceneActions();
    void CompleteAllActions(unsigned int auiPhase);
    void EndAllSceneDialogue();
    void SetSoundForRadioAction(TESObjectREFR *apRef, BGSSoundDescriptorForm *apSound, unsigned int aiID);
    bool GetOnlyStartSceneActionActiveInPhase(BGSSceneActionStartScene *apAction);
    NiPoint3 FindSceneCenterPoint(bool abIgnoreParentScene);
    float CalcClosestActorDistSq() const;
    unsigned int GetReferencesSceneID(const TESObjectREFR *apRef) const;
    bool DisplayPlayerSpeechChallenge();
    float QMaxRefCenterDistance() { return fMaxREFDistanceCenter; }
    static void SaveGameStaticData(BGSSaveGameBuffer *apSaveGameBuffer);
    static void LoadGameStaticData(BGSLoadGameBuffer *apLoadGameBuffer);
    static void RevertStaticData(BGSLoadGameBuffer *);
    void SetInputActionsScene();
    void SetStartPhase(unsigned int aiStart) { iStartPhase = aiStart; }
    void RestartAllCurrentPhaseActions();
protected:
    void UpdateCurrentPhaseActions();
    void StopAllActions();
    void AddorRemoveSceneOnActors(bool abAdd);
    void SetPausedAction(ACTOR_ACTION_TYPE aeAction, bool abValue);
public:
    static const unsigned int uiTypeID = SCEN_ID;
protected:
    static BSTHashMap<BGSScene *, float> DialogueCameraDistanceOverrideMap;
    static BSTHashMap<BGSScene *, float> PlayerDialogueDistanceOverrideMap;
    static BSTHashMap<BGSScene *, float> PlayerDialogueFOVOverrideMap;
    static BSTHashMap<const BGSScene *, BGSKeywordForm *> AllKeywordDataMap;
    static BSTHashMap<const BGSScene *, SCENE_QUESTSTAGEDATA> AllQuestStageDataMap;
    NiTFlags<unsigned int, BGSScene> m_uFlags;
    BSTArray<BGSScenePhase *> PhasesA;
    BSTArray<unsigned int> ActorsA;
    BSTArray<unsigned int> ActorFlagsA;
    BSTArray<unsigned int> ActorProgressionFlagsA;
    BSTArray<BGSSceneAction *> ActionsA;
    TESQuest *pParentQuest;
    BGSScene *pTemplateScene;
    unsigned int uiFlags;
    TESCondition RepeatConditions;
    unsigned int iSpeakerID;
    unsigned int iCurrentActivePhase;
    unsigned int iStartPhase;
    float fRandomSceneTimer;
    float fMaxREFDistanceCenter;
    BSPointerHandle<TESObjectREFR> hTargetRef;
    bool bShouldNotRotateToTrack;
#ifdef BETAVERSION   // only for the debug pages
public:
    void PrintActiveActionsForActor(TESObjectREFR *, IDebugText *);
    static BGSScene *pDebugScene;
#endif
#ifdef BETAVERSION
public:
    void PrintActorInfo();
#endif
};
