#include "havok/common/serialize/copier/hkdeepcopier.local.h"
#include "shared/tesforms/character/bgssceneactionstartscene.h"
#include "shared/tesforms/character/tesquest.h"

void STARTSCENEACTIONDATA::Copy(STARTSCENEACTIONDATA *apCopy) {
    pScene = apCopy->pScene;
    usSceneStartPhase = apCopy->usSceneStartPhase;
    TESQuest *pParentQuest2 = apCopy->pParentQuest;
    pParentQuest = pParentQuest2;
    SceneConditions.Copy(&apCopy->SceneConditions, pParentQuest2);
}
