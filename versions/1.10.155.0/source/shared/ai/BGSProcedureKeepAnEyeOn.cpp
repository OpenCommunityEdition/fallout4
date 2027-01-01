#include "bscore/bstsingleton.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "game/ai/custompackages/custompackage.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "game/savegame/buffers/bgssaveloadbuffer.h"
#include "shared/ai/bgsprocedurekeepaneyeon.h"
#include "shared/ai/bgsprocesscontext.h"
#include "shared/ai/iaiworldlocation.h"

unsigned int BGSProcedureKeepAnEyeOn::GetNumParamsExpected() const {
    return 3;
}

void BGSProcedureKeepAnEyeOn::ProcessLow(BGSProcessContext &arProcessContext) const {}

void BGSProcedureKeepAnEyeOnExecState::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer, CustomActorPackageData *) {
    bool bobservationLoc = pObservationLoc != 0;
    if (1 == 1)
        apSaveGameBuffer->SaveData(&bobservationLoc, 1, 0);
    else
        apSaveGameBuffer->SaveDataEndian(&bobservationLoc, 1, 1, 0);
    if (bobservationLoc) {
        apSaveGameBuffer->SaveString(const_cast<IAIWorldLocation *>(pObservationLoc)->QType().QString(), 0);
        const_cast<IAIWorldLocation *>(pObservationLoc)->SaveGame(apSaveGameBuffer);
    }
    bool bendPursuitLoc = pEndPursuitLoc != 0;
    if (1 == 1)
        apSaveGameBuffer->SaveData(&bendPursuitLoc, 1, 0);
    else
        apSaveGameBuffer->SaveDataEndian(&bendPursuitLoc, 1, 1, 0);
    if (bendPursuitLoc) {
        apSaveGameBuffer->SaveString(const_cast<IAIWorldLocation *>(pEndPursuitLoc)->QType().QString(), 0);
        const_cast<IAIWorldLocation *>(pEndPursuitLoc)->SaveGame(apSaveGameBuffer);
    }
}

void BGSProcedureKeepAnEyeOnExecState::InitLoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    const IAIWorldLocation *a = pObservationLoc;
    if (a)
        const_cast<IAIWorldLocation *>(a)->InitLoadGame(apLoadGameBuffer);
    const IAIWorldLocation *b = pEndPursuitLoc;
    if (b)
        const_cast<IAIWorldLocation *>(b)->InitLoadGame(apLoadGameBuffer);
}

BGSProcedureKeepAnEyeOnExecState::~BGSProcedureKeepAnEyeOnExecState() {
    BGSProcedureKeepAnEyeOnExecState::RecycleChildren();
}

void BGSProcedureKeepAnEyeOnExecState::RecycleChildren() {
    const IAIWorldLocation *pObservationLoc2 = pObservationLoc;
    if (pObservationLoc2) {
        const BSFixedString &kType = pObservationLoc2->QType();
        const IBSTCreator<IAIWorldLocation> *pFactory = BSTSingletonImplicit<BSTFactoryManager<BSFixedString,
            IBSTCreator<IAIWorldLocation>, 16, BSTSingletonImplicit> >::QInstance().GetFactory(kType);
        if (pFactory)
            pFactory->Destroy(pObservationLoc2);
    }
    const IAIWorldLocation *pEndPursuitLoc2 = pEndPursuitLoc;
    if (pEndPursuitLoc2) {
        const BSFixedString &kType2 = pEndPursuitLoc2->QType();
        const IBSTCreator<IAIWorldLocation> *pFactory2 = BSTSingletonImplicit<BSTFactoryManager<BSFixedString,
            IBSTCreator<IAIWorldLocation>, 16, BSTSingletonImplicit> >::QInstance().GetFactory(kType2);
        if (pFactory2)
            pFactory2->Destroy(pEndPursuitLoc2);
    }
    pObservationLoc = 0;
    pEndPursuitLoc = 0;
}
