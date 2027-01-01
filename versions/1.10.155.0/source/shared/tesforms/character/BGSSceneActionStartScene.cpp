#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "havok/common/serialize/copier/hkdeepcopier.local.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/character/bgsscene.h"
#include "shared/tesforms/character/bgssceneaction.h"
#include "shared/tesforms/character/bgssceneactionstartscene.h"
#include "shared/tesforms/character/tesquest.h"

void BGSSceneActionStartScene::EndAction(BGSScene *apParentScene) {
    pScene = 0;
    usSceneStartPhase = 0;
    BGSSceneAction::EndAction(apParentScene);
}

void BGSSceneActionStartScene::ResetActionData(BGSScene *apParentScene) {
    BGSSceneAction::ResetActionData(apParentScene);
}

void BGSSceneActionStartScene::Revert(BGSLoadFormBuffer *apLoadGameBuffer) {
    pScene = 0;
    usSceneStartPhase = 0;
    BGSSceneAction::Revert(apLoadGameBuffer);
}

SCENE_ACTION_TYPE BGSSceneActionStartScene::GetActionType() const {
    return SAT_START_SCENE;
}

void STARTSCENEACTIONDATA::Copy(STARTSCENEACTIONDATA *apCopy) {
    pScene = apCopy->pScene;
    usSceneStartPhase = apCopy->usSceneStartPhase;
    TESQuest *pParentQuest2 = apCopy->pParentQuest;
    pParentQuest = pParentQuest2;
    SceneConditions.Copy(&apCopy->SceneConditions, pParentQuest2);
}
