#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/character/bgsscene.h"
#include "shared/tesforms/character/bgsscene.local.h"
#include "shared/tesforms/world/tesobjectrefr_events.h"

namespace {

SceneResultsCallBack::SceneResultsCallBack() : uiSceneFormID(0) {}

SceneResultsCallBack::SceneResultsCallBack(unsigned int auiSceneFormID) : uiSceneFormID(auiSceneFormID) {}

}  // namespace

CalculateActorScenePackageFunctor::CalculateActorScenePackageFunctor(BGSScene *apParentScene) : pParentScene(apParentScene), pActor(0) {}

CalculateDialogueActionPlayerFOVFunctor::CalculateDialogueActionPlayerFOVFunctor(BGSScene *apParentScene) : pParentScene(apParentScene), fFOV(0.0f) {}

CompleteReferenceCurrentActionFunctor::CompleteReferenceCurrentActionFunctor(BGSScene *apParentScene) : pParentScene(apParentScene), pRef(0) {}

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
