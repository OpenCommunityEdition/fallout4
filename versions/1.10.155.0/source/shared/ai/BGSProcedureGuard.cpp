#include "game/ai/actor.h"
#include "game/ai/aiprocess.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "shared/ai/bgsprocedureguard.h"
#include "shared/ai/bgsprocesscontext.h"
#include "shared/ai/iaiworldlocation.h"

unsigned int BGSProcedureGuard::GetNumParamsExpected() const {
    return 5;
}

void BGSProcedureGuard::ProcessLow(BGSProcessContext &arContext) const {}

unsigned int BGSProcedureGuardArea::GetNumParamsExpected() const {
    return 5;
}

void BGSProcedureGuardArea::ProcessLow(BGSProcessContext &arContext) const {}

void BGSProcedureGuardExecState::InitLoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    const IAIWorldLocation *pIAIWorldLocation = pWarnAndAttackArea;
    if (pIAIWorldLocation)
        const_cast<IAIWorldLocation *>(pIAIWorldLocation)->InitLoadGame(apLoadGameBuffer);
    const IAIWorldLocation *pOtherIAIWorldLocation = pWarnFromLoc;
    if (pOtherIAIWorldLocation)
        const_cast<IAIWorldLocation *>(pOtherIAIWorldLocation)->InitLoadGame(apLoadGameBuffer);
    const IAIWorldLocation *pNewIAIWorldLocation = pWarnOnlyArea;
    if (pNewIAIWorldLocation)
        const_cast<IAIWorldLocation *>(pNewIAIWorldLocation)->InitLoadGame(apLoadGameBuffer);
    const IAIWorldLocation *pNextIAIWorldLocation = pAttackImmediatelyArea;
    if (pNextIAIWorldLocation)
        const_cast<IAIWorldLocation *>(pNextIAIWorldLocation)->InitLoadGame(apLoadGameBuffer);
}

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
