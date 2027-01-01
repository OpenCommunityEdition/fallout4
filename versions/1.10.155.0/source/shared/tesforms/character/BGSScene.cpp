#include "bscore/bscoretypes.h"
#include "bssystem/bstsmartpointer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/character/bgsscene.h"
#include "shared/tesforms/character/bgsscene.local.h"
#include "shared/tesforms/character/bgssceneaction.h"
#include "shared/tesforms/character/bgssceneactionplayerdialogue.h"
#include "shared/tesforms/world/tesobjectrefr_events.h"

extern bool bRandomscenerunning;
extern float fAnotherRandomSceneTimer;

namespace {

SceneResultsCallBack::SceneResultsCallBack() : uiSceneFormID(0) {}

SceneResultsCallBack::SceneResultsCallBack(unsigned int auiSceneFormID) : uiSceneFormID(auiSceneFormID) {}

}  // namespace

CalculateActorScenePackageFunctor::CalculateActorScenePackageFunctor(BGSScene *apParentScene) : pParentScene(apParentScene), pActor(0) {}

CalculateDialogueActionPlayerFOVFunctor::CalculateDialogueActionPlayerFOVFunctor(BGSScene *apParentScene) : pParentScene(apParentScene),
                                                                                 fFOV(0.0f) {}

CompleteReferenceCurrentActionFunctor::CompleteReferenceCurrentActionFunctor(BGSScene *apParentScene) : pParentScene(apParentScene),
                                                                             pRef(0) {}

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
