#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "shared/ai/bgsprocedureholdposition.h"
#include "shared/ai/iaiworldlocation.h"

unsigned int BGSProcedureHoldPosition::GetNumParamsExpected() const {
    return 3;
}

void BGSProcedureHoldPositionExecState::InitLoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    if (pHoldLocation)
        const_cast<IAIWorldLocation *>(pHoldLocation)->InitLoadGame(apLoadGameBuffer);
    if (pHoldPreferredLocation)
        const_cast<IAIWorldLocation *>(pHoldPreferredLocation)->InitLoadGame(apLoadGameBuffer);
    if (pHoldUntilEngagedLocation)
        const_cast<IAIWorldLocation *>(pHoldUntilEngagedLocation)->InitLoadGame(apLoadGameBuffer);
}

BGSProcedureHoldPositionExecState::~BGSProcedureHoldPositionExecState() {
    BGSProcedureHoldPositionExecState::RecycleChildren();
}
