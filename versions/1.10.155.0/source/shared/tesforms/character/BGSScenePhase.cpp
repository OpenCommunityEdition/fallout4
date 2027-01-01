#include "bscore/memorydefs.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/playercharacter.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/tescondition.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/character/bgsscene.h"
#include "shared/tesforms/character/bgsscenephase.h"
#include "shared/tesforms/character/bgsscenephase.local.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/character/tesqueststage.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesobjectrefr_events.h"

extern MEM_CONTEXT etMemContextS;
extern NiPointer<PlayerCharacter> pPlayer;

namespace {

ScenePhaseResultsCallBack::ScenePhaseResultsCallBack() : uiSceneFormID(0), uiPhaseID(0) {}

ScenePhaseResultsCallBack::ScenePhaseResultsCallBack(unsigned int auiSceneFormID, unsigned int auiPhaseID) : uiSceneFormID(auiSceneFormID),
                                                     uiPhaseID(auiPhaseID) {}

const BSFixedString &ScenePhaseResultsCallBack::GetType() const {
    return sCallbackTypeC;
}

}  // namespace

BGSScenePhase::BGSScenePhase() {
    MEM_CONTEXT eEtMemContext = etMemContextS;
    iPhaseFlags = 0;
    bScriptEndRun = false;
    bRunEnd = false;
    bActive = false;
    etMemContextS = eEtMemContext;
}

BGSScenePhase::~BGSScenePhase() {}

void BGSScenePhase::ClearData() {
    StartConditions.ClearAllConditionItems();
    CompletionConditions.ClearAllConditionItems();
    iPhaseFlags = 0;
    SetQuestStages(TESQuestStage::usInvalidStageIndexC, TESQuestStage::usInvalidStageIndexC);
}

bool BGSScenePhase::CheckStartConditions(BGSScene *apParent) const {
    ConditionCheckParams kConditionCheckParams(pPlayer, 0, apParent ? apParent->QParentQuest() : 0);
    return StartConditions.IsTrue(kConditionCheckParams);
}

void BGSScenePhase::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadDataEndian(&bRunEnd, 1, 1);
    apLoadGameBuffer->LoadDataEndian(&bScriptEndRun, 1, 1);
    apLoadGameBuffer->LoadDataEndian(&bActive, 1, 1);
}

void BGSScenePhase::Revert(BGSLoadFormBuffer *apLoadFormBuffer) {
    bScriptEndRun = false;
    bRunEnd = false;
    bActive = false;
}
