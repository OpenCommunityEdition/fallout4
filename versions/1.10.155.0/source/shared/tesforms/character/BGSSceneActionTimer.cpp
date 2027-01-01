#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "shared/formulas/combatformulas.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/character/bgsscene.h"
#include "shared/tesforms/character/bgssceneaction.h"
#include "shared/tesforms/character/bgssceneactiontimer.h"
#include "shared/tesforms/character/bgssceneactiontimer.local.h"
#include "shared/tesforms/character/tesqueststage.h"
#include "shared/tesforms/world/tesobjectrefr_events.h"

namespace {

SceneActionResultsCallBack::SceneActionResultsCallBack() : uiSceneFormID(0), uiActionId(0) {}

SceneActionResultsCallBack::SceneActionResultsCallBack(unsigned int auiSceneFormID, unsigned int auiActionID) :
                                                       uiSceneFormID(auiSceneFormID), uiActionId(auiActionID) {}

const BSFixedString &SceneActionResultsCallBack::GetType() const {
    return sCallbackTypeC;
}

}  // namespace

BGSSceneActionTimer::~BGSSceneActionTimer() {}

void BGSSceneActionTimer::ClearData() {
    BGSSceneAction::ClearData();
    SetQuestStage(TESQuestStage::usInvalidStageIndexC);
}

void BGSSceneActionTimer::ResetActionData(BGSScene *apParentScene) {
    fTimer = 0.0f;
    bScriptEndRun = false;
    bRunEnd = false;
    BGSSceneAction::ResetActionData(apParentScene);
}

void BGSSceneActionTimer::LoadGame(BGSScene *apParentScene, BGSLoadFormBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadDataEndian(&fTimer, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&bRunEnd, 1, 1);
    apLoadGameBuffer->LoadDataEndian(&bScriptEndRun, 1, 1);
    BGSSceneAction::LoadGame(apParentScene, apLoadGameBuffer);
    apLoadGameBuffer->LoadDataEndian(&fCurrentSeconds, 4, 4);
}

void BGSSceneActionTimer::Revert(BGSLoadFormBuffer *apLoadGameBuffer) {
    fTimer = 0.0f;
    bScriptEndRun = false;
    bRunEnd = false;
    fCurrentSeconds = 0.0f;
    BGSSceneAction::Revert(apLoadGameBuffer);
}

SCENE_ACTION_TYPE BGSSceneActionTimer::GetActionType() const {
    return SAT_TIMER;
}

void BGSSceneActionTimer::Copy(BGSSceneAction *apCopy) {
    BGSSceneAction::Copy(apCopy);
    fSeconds = static_cast<BGSSceneActionTimer *>(apCopy)->fSeconds;
    SetQuestStage(static_cast<BGSSceneActionTimer *>(apCopy)->GetQuestStage());
    fMinSeconds = static_cast<BGSSceneActionTimer *>(apCopy)->fMinSeconds;
}

void BGSSceneActionTimer::ComputeSeconds() {
    fCurrentSeconds = fSeconds;
    if (fSeconds != fMinSeconds)
        fCurrentSeconds = CombatFormulas::GetRandomBetween(fMinSeconds, fSeconds);
}
