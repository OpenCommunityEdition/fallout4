#include "bsmain/bspointerhandle.h"
#include "bspathfinding/bspathingrequest.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "shared/ai/bgsproceduredialogueactivate.h"
#include "shared/ai/bgsprocesscontext.h"
#include "shared/ai/iaiworldlocation.h"

unsigned int BGSProcedureDialogueActivate::GetNumParamsExpected() const {
    return 3;
}

BGSProcedureDialogueActivateExecState::BGSProcedureDialogueActivateExecState() : pWaitLocation(0), pTargetTriggerLocation(0),
                                                                             fEventWaitTimer(-1.0f), pDialogueExecState(0),
                                                                             bHeadTrackTarget(false), bSceneRequested(false),
                                                                             bScenePlaying(false) {}

BGSProcedureDialogueActivateExecState::~BGSProcedureDialogueActivateExecState() {
    BGSProcedureDialogueActivateExecState::RecycleChildren();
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
