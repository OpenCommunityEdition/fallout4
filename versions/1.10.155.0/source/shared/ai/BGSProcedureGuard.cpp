#include "game/ai/actor.h"
#include "game/ai/aiprocess.h"
#include "shared/ai/bgsprocedureguard.h"
#include "shared/ai/bgsprocesscontext.h"

unsigned int BGSProcedureGuard::GetNumParamsExpected() const {
    return 5;
}

void BGSProcedureGuard::ProcessLow(BGSProcessContext &arContext) const {}

unsigned int BGSProcedureGuardArea::GetNumParamsExpected() const {
    return 5;
}

void BGSProcedureGuardArea::ProcessLow(BGSProcessContext &arContext) const {}

void BGSProcedureGuardExecState::CleanUp(BGSProcedureCleanUpContext &arContext) {
    AIProcess *pproc = arContext.QActor().GetCurrentAIProcess();
    if (pproc)
        pproc->SetHostileGuard(false);
}

BGSProcedureGuardExecState::BGSProcedureGuardExecState() {
    pWarnOnlyArea = 0;
    pWarnAndAttackArea = 0;
    pAttackImmediatelyArea = 0;
    pWarnFromLoc = 0;
    pSuspiciousOf = 0;
}

BGSProcedureGuardExecState::~BGSProcedureGuardExecState() {
    BGSProcedureGuardExecState::RecycleChildren();
}
