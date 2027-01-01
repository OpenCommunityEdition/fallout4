#include "bsmain/bspointerhandle.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "shared/ai/bgsprocedureplayidle.h"
#include "shared/ai/bgsprocesscontext.h"

namespace TESObjectREFR_Events { void RegisterForPickNewIdleEvent(BSTEventSink<TESPickNewIdleEvent> *apSink); }
namespace TESObjectREFR_Events { void UnregisterForPickNewIdleEvent(BSTEventSink<TESPickNewIdleEvent> *apSink); }

unsigned int BGSProcedurePlayIdle::GetNumParamsExpected() const {
    return 1;
}

void BGSProcedurePlayIdle::InitExecState(BGSProcessContext &arContext) const {
}

void BGSProcedurePlayIdle::InitActorLocation(BGSProcessContext &arContext, BGSVisitProceduresInitActorLocation &arVisitor) const {
}

void BGSProcedurePlayIdleExecState::InitLoadGame(BGSLoadFormBuffer *) {
}

BGSProcedurePlayIdleExecState::BGSProcedurePlayIdleExecState() {
    hActorRef.SetViaFormIDAndConvertLater(0);
    pCurrentIdle = 0;
    uiIdlesPlayed = 0;
    TESObjectREFR_Events::RegisterForPickNewIdleEvent(this);
}

BGSProcedurePlayIdleExecState::~BGSProcedurePlayIdleExecState() {
    TESObjectREFR_Events::UnregisterForPickNewIdleEvent(this);
}

void BGSProcedurePlayIdleExecState::RecycleChildren() {
}
