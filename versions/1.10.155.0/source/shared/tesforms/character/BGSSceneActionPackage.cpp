#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "game/ai/actor.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "shared/ai/package.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/character/bgsscene.h"
#include "shared/tesforms/character/bgssceneaction.h"
#include "shared/tesforms/character/bgssceneactionpackage.h"

void BGSSceneActionPackage::CalculateCurrentScenePackage(BGSScene *apParentScene, Actor *apActor) {
    CalculateCurrentScenePackageFunctor func;
    func.iIndex = 0;
    func.pActor = apActor;
    TESPackage **pData = PackagesA.QEmpty() ? 0 : &PackagesA.GetFirst();
    TESPackage **pOtherData = PackagesA.QEmpty() ? 0 : &(&PackagesA.GetFirst())[PackagesA.QSize()];
    for (TESPackage **package = pData; package != pOtherData; ++package) {
        if (func(*package) != BSContainer::Continue)
            break;
    }
    unsigned int index = func.iIndex;
    if (index < PackagesA.QSize()) {
        iCurrentPackIndex = index;
    } else {
        EndAction(apParentScene);
        if (PackagesA.QSize())
            iCurrentPackIndex = PackagesA.QSize() - 1;
        else
            iCurrentPackIndex = 0;
    }
}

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
