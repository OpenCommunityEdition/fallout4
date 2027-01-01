#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "shared/ai/bgsproceduredialogueactivate.h"
#include "shared/ai/bgsprocesscontext.h"
#include "shared/ai/iaiworldlocation.h"

unsigned int BGSProcedureDialogueActivate::GetNumParamsExpected() const {
    return 3;
}

void BGSProcedureDialogueActivateExecState::InitLoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    const IAIWorldLocation *a = pWaitLocation;
    if (a)
        const_cast<IAIWorldLocation *>(a)->InitLoadGame(apLoadGameBuffer);
    const IAIWorldLocation *b = pTargetTriggerLocation;
    if (b)
        const_cast<IAIWorldLocation *>(b)->InitLoadGame(apLoadGameBuffer);
}

void BGSProcedureDialogueActivateExecState::CleanUp(BGSProcedureCleanUpContext &arContext) {
}
