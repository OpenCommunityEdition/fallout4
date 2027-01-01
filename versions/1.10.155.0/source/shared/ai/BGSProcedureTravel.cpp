#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "shared/ai/bgsproceduretravel.h"
#include "shared/ai/iaiworldlocation.h"
#include "shared/pathfinding/pathing/pathingrequest.h"

unsigned int BGSProcedureTravel::GetNumParamsExpected() const {
    return 8;
}

bool BGSProcedureTravel::GetContinueWhenDone() const {
    return true;
}

BGSProcedureTravelExecState::BGSProcedureTravelExecState() : pDestination(0), pPackLocData(0), bNewPackage(true),
                                                         bDoneClothesChange(false), bPreferPreferredPath(false), bAtDestination(false),
                                                         bForceSoftRadius(false), bForceHardRadius(false), bIgnoreHeading(false),
                                                         bSearchForLandingSite(false), bAllowWarpingInDialogue(false),
                                                         bTriggeredLandingProcedure(false) {}

void BGSProcedureTravelExecState::Init(const IAIWorldLocation *apDestination) {
    IAIWorldLocation *pResult = const_cast<IAIWorldLocation *>(apDestination)->Clone();
    pPackLocData = 0;
    bNewPackage = true;
    bDoneClothesChange = false;
    bPreferPreferredPath = false;
    bAtDestination = false;
    bForceSoftRadius = false;
    bForceHardRadius = false;
    bIgnoreHeading = false;
    bSearchForLandingSite = false;
    pDestination = pResult;
    bAllowWarpingInDialogue = false;
    bTriggeredLandingProcedure = false;
}

bool BGSProcedureTravelExecState::GetUseSoftRadius() const {
    return bForceHardRadius ? false : bForceSoftRadius || !pDestination
        || const_cast<IAIWorldLocation *>(pDestination)->GetPreferSoftPathing();
}

void BGSProcedureTravelExecState::InitLoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    if (pDestination)
        const_cast<IAIWorldLocation *>(pDestination)->InitLoadGame(apLoadGameBuffer);
}

BGSProcedureTravelExecState::~BGSProcedureTravelExecState() {
    BGSProcedureTravelExecState::RecycleChildren();
}
