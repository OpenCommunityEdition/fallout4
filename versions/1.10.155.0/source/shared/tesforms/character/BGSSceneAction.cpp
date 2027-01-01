#include "game/ai/actor.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "shared/ai/package.h"
#include "shared/fileio/tesfile.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/character/bgsscene.h"
#include "shared/tesforms/character/bgssceneaction.h"
#include "shared/tesforms/character/tesquest.h"

bool BGSSceneAction::Load(TESFile *apFile) {
    bool bsuccess = true;
    bool bres = false;
    while (!bres && bsuccess) {
        apFile->NextChunk();
        switch (apFile->GetTESChunk()) {
        case ENAM_ID: {
            unsigned int iid;
            bsuccess = apFile->GetChunkData(&iid, 4);
            SetEndPhase(iid);
            bres = true;
            break;
        }
        case NAM0_ID:
            break;
        case ALID_ID: {
            unsigned int iphase;
            bsuccess = apFile->GetChunkData(&iphase, 4);
            SetActor(iphase);
            break;
        }
        case FNAM_ID:
            apFile->GetChunkData(&iFlags, 4);
            break;
        case INAM_ID: {
            unsigned int iuniqueIDTemp;
            bsuccess = apFile->GetChunkData(&iuniqueIDTemp, 4);
            iUniqueID = iuniqueIDTemp;
            break;
        }
        case SNAM_ID: {
            unsigned int phase;
            bsuccess = apFile->GetChunkData(&phase, 4);
            SetStartPhase(phase);
            break;
        }
        default:
            bsuccess = false;
            break;
        }
    }
    return bsuccess;
}

void BGSSceneAction::InitItem(BGSScene *apParentScene) {
    unsigned int uiActorID = iActorID;
    BGSBaseAlias *pAlias = apParentScene->QParentQuest()->GetAlias(uiActorID);
    iActorID = pAlias ? uiActorID : -1;
}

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

void BGSSceneAction::LoadGame(BGSScene *, BGSLoadFormBuffer *apLoadGameBuffer) {
    bool btemp;
    apLoadGameBuffer->LoadData(&btemp, 1);
    bActive = btemp;
    apLoadGameBuffer->LoadData(&btemp, 1);
    bActionComplete = btemp;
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
