#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bsmain/bspointerhandle.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bsstorage.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/savegame/bgssaveloadstructs.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/character/bgsscene.h"
#include "shared/tesforms/character/bgsscene.local.h"
#include "shared/tesforms/character/bgssceneaction.h"
#include "shared/tesforms/character/bgssceneactionplayerdialogue.h"
#include "shared/tesforms/character/bgsscenephase.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/character/tesqueststage.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesobjectrefr_events.h"

extern bool bRandomscenerunning;
extern float fAnotherRandomSceneTimer;
extern BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hPlayer;

namespace {

SceneResultsCallBack::SceneResultsCallBack() : uiSceneFormID(0) {}

SceneResultsCallBack::SceneResultsCallBack(unsigned int auiSceneFormID) : uiSceneFormID(auiSceneFormID) {}

bool SceneResultsCallBack::Save(BSStorage &arkStorage) const {
    bool bSave = REFREventCallbacks::IEventCallback::Save(arkStorage);
    BGSNumericIDIndex kNumericIDIndex;
    kNumericIDIndex.SetNumericID(uiSceneFormID);
    return bSave && arkStorage.Write(3, &kNumericIDIndex.cData1) == BSStorageDefs::NONE;
}

const BSFixedString &SceneResultsCallBack::GetType() const {
    return sCallbackTypeC;
}

}  // namespace

CalculateActorScenePackageFunctor::CalculateActorScenePackageFunctor(BGSScene *apParentScene) : pParentScene(apParentScene), pActor(0) {}

CalculateDialogueActionPlayerFOVFunctor::CalculateDialogueActionPlayerFOVFunctor(BGSScene *apParentScene) : pParentScene(apParentScene),
                                                                                 fFOV(0.0f) {}

CompleteReferenceCurrentActionFunctor::CompleteReferenceCurrentActionFunctor(BGSScene *apParentScene) : pParentScene(apParentScene),
                                                                             pRef(0) {}

SCENE_QUESTSTAGEDATA::SCENE_QUESTSTAGEDATA() : usBeginStageID(TESQuestStage::usInvalidStageIndexC),
                                           usEndStageID(TESQuestStage::usInvalidStageIndexC) {}

BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > BGSScene::GetLastSpeaker() {
    if (iSpeakerID == 0xFFFFFFFE)
        return BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >(hPlayer);
    return pParentQuest->GetAliasedRef(iSpeakerID);
}

BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > BGSScene::GetLastTarget() {
    return hTargetRef;
}

BSContainer::ForEachResult BGSScene::ResetSpeechChallengeInfosFunctor::operator()(BGSSceneAction *apAction) {
    if (apAction->GetActionType() == SAT_PLAYER_DIALOGUE)
        static_cast<BGSSceneActionPlayerDialogue *>(apAction)->ResetSpeechChallengeInfo();
    return BSContainer::Continue;
}

BSContainer::ForEachResult BGSScene::IsScenePackageActionActiveFunctor::operator()(BGSSceneAction *apAction) {
    if (apAction && apAction->QActive())
        bActive = apAction->IsPackageActive(pParentScene, pPackage, pActor);
    return static_cast<BSContainer::ForEachResult>(!bActive);
}

BSContainer::ForEachResult BGSScene::RestartAllCurrentPhaseActionsFunctor::operator()(BGSSceneAction *apAction) {
    if (apAction && apAction->QActive() && !apAction->QComplete() && apAction->GetActionType() != SAT_DIALOGUE &&
        apAction->GetActionType() != SAT_PLAYER_DIALOGUE && apAction->GetActionType() != SAT_NPC_RESPONSE_DIALOGUE)
        apAction->StartAction(pParentScene);
    return BSContainer::Continue;
}

BSContainer::ForEachResult BGSScene::ResetAllSceneActionsFunctor::operator()(BGSSceneAction *apAction) {
    if (apAction)
        apAction->Revert(0);
    return BSContainer::Continue;
}

float BGSScene::GetSceneActionPercent(unsigned int auiID) const {
    BGSSceneAction *pActionFromID = GetActionFromID(auiID);
    if (pActionFromID)
        return pActionFromID->GetActionPercentDone(this);
    return 0.0f;
}

void BGSScene::LoadGameStaticData(BGSLoadGameBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadDataEndian(&bRandomscenerunning, 1, 1);
    apLoadGameBuffer->LoadDataEndian(&fAnotherRandomSceneTimer, 4, 4);
}

void BGSScene::RevertStaticData(BGSLoadGameBuffer *apLoadGameBuffer) {
    bRandomscenerunning = false;
    fAnotherRandomSceneTimer = 0.0f;
}

void BGSScene::InterruptScene() {
    m_uFlags.SetBit(true, 0x100000);
}

void BGSScene::InitLoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    for (unsigned int i = 0; i < ActionsA.QSize(); ++i)
        ActionsA[i]->InitLoadGame(this, apLoadGameBuffer);
}

void BGSScene::EvaluateOutsideActorAction(const TESObjectREFR *apRef, ACTOR_ACTION_TYPE aeAction, bool abActionDone) {
    if (apRef) {
        unsigned int uiReferencesSceneID = GetReferencesSceneID(apRef);
        if (uiReferencesSceneID != 0xFFFFFFFF)
            EvaluateProgressionFlag(GetSceneProgressionType(uiReferencesSceneID, aeAction), abActionDone, aeAction);
    }
}

void BGSScene::SetPausedAction(ACTOR_ACTION_TYPE aeAction, bool abValue) {
    switch (aeAction) {
    case ACTOR_ACTION_OBSERVE_COMBAT:
        m_uFlags.SetBit(abValue, 256);
        break;
    case ACTOR_ACTION_PLAYER_DIALOGUE:
        m_uFlags.SetBit(abValue, 128);
        break;
    case ACTOR_ACTION_COMBAT:
        m_uFlags.SetBit(abValue, 64);
        break;
    }
}

void BGSScene::StartWalkAway() {
    while (iCurrentActivePhase < PhasesA.QSize()) {
        if (PhasesA[iCurrentActivePhase]->QWalkAwayPhase())
            return;
        ++iCurrentActivePhase;
    }
}

void BGSScene::ValidateQuestStage(unsigned short ausStageIndex, const char *asStageErrorName) const {
    if (ausStageIndex != TESQuestStage::usInvalidStageIndexC && pParentQuest)
        pParentQuest->GetHasStage(ausStageIndex);
}
