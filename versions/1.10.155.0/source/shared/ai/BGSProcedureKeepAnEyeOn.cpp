#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "shared/ai/bgsprocedurekeepaneyeon.h"
#include "shared/ai/bgsprocesscontext.h"
#include "shared/ai/iaiworldlocation.h"

unsigned int BGSProcedureKeepAnEyeOn::GetNumParamsExpected() const {
    return 3;
}

void BGSProcedureKeepAnEyeOn::ProcessLow(BGSProcessContext &arProcessContext) const {}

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
