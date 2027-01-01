#include "bscore/bstarray.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/character/bgsscene.h"
#include "shared/tesforms/character/bgssceneaction.h"
#include "shared/tesforms/character/bgssceneactionpackage.h"

void BGSSceneActionPackage::LoadGame(BGSScene *apParentScene, BGSLoadFormBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadDataEndian(&iCurrentPackIndex, 4, 4);
    if (iCurrentPackIndex >= PackagesA.QSize())
        iCurrentPackIndex = PackagesA.QSize() - 1;
    BGSSceneAction::LoadGame(apParentScene, apLoadGameBuffer);
}

void BGSSceneActionPackage::Revert(BGSLoadFormBuffer *apLoadGameBuffer) {
    iCurrentPackIndex = 0;
    BGSSceneAction::Revert(apLoadGameBuffer);
}

SCENE_ACTION_TYPE BGSSceneActionPackage::GetActionType() const {
    return SAT_PACKAGE;
}
