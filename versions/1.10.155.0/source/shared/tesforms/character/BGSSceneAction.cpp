#include "game/ai/actor.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "shared/ai/package.h"
#include "shared/tesforms/character/bgsscene.h"
#include "shared/tesforms/character/bgssceneaction.h"

void BGSSceneAction::ClearData() {
    iFlags = 0;
}

void BGSSceneAction::StartAction(BGSScene *apScene) {
    bActive = true;
}

void BGSSceneAction::EndAction(BGSScene *apScene) {
    bActive = false;
    if (!QIsLooping())
        bActionComplete = true;
}

bool BGSSceneAction::GetInPhaseRange(unsigned int aiNum) {
    bool bResult = false;
    if (aiNum >= iStartPhase && aiNum <= iEndPhase)
        bResult = true;
    return bResult;
}

void BGSSceneAction::ResetActionData(BGSScene *apParentScene) {
    bActive = false;
    bActionComplete = false;
    CleanUpActionActor(apParentScene);
}

void BGSSceneAction::Revert(BGSLoadFormBuffer *apLoadFormBuffer) {
    bActive = false;
    bActionComplete = false;
}

bool BGSSceneAction::IsPackageActive(BGSScene *apScene, TESPackage *apPackage, Actor *apActor) const {
    return false;
}

void BGSSceneAction::InitLoadGame(BGSScene *apScene, BGSLoadFormBuffer *apLoadFormBuffer) {}

void BGSSceneAction::CleanUpActionActor(BGSScene *apScene) {}

void BGSSceneAction::UpdateAction(BGSScene *apScene) {}

bool BGSSceneAction::QFaceHeadTrackTarget(const BGSScene *apScene) const {
    return true;
}

bool BGSSceneAction::QIsLooping() const {
    return false;
}

void BGSSceneAction::Copy(BGSSceneAction *apCopy) {
    iActorID = apCopy->iActorID;
    iStartPhase = apCopy->iStartPhase;
    iEndPhase = apCopy->iEndPhase;
    iFlags = apCopy->iFlags;
}
