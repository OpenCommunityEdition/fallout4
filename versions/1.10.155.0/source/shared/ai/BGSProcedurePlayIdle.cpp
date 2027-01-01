#include <intrin.h>
#include "bscore/bstevent.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/bgsprocedureplayidle.h"
#include "shared/ai/bgsprocesscontext.h"
#include "shared/misc/handlemanager.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesobjectrefr_events.h"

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

BSEventNotifyControl BGSProcedurePlayIdleExecState::ProcessEvent(const TESPickNewIdleEvent &arEvt, BSTEventSource<TESPickNewIdleEvent> *) {
    NiPointer<TESObjectREFR> spactor;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hActorRef, spactor);
    if (spactor) {
        if (spactor == arEvt.spSubject) {
            ++uiIdlesPlayed;
            pCurrentIdle = 0;
        }
    }
    return Continue;
}

void BGSProcedurePlayIdleExecState::RecycleChildren() {
}
