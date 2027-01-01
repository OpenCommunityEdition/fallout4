#include "bscore/bstevent.h"
#include "bsmain/bspointerhandle.h"
#include "game/ai/aitimer.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "shared/ai/bgsprocedureuseidlemarker.h"
#include "shared/pathfinding/pathing/pathingrequest.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesobjectrefr_events.h"

namespace TESObjectREFR_Events { void RegisterForPickNewIdleEvent(BSTEventSink<TESPickNewIdleEvent> *); }
namespace TESObjectREFR_Events { void UnregisterForPickNewIdleEvent(BSTEventSink<TESPickNewIdleEvent> *); }

unsigned int BGSProcedureUseIdleMarker::GetNumParamsExpected() const {
    return 1;
}

void BGSProcedureUseIdleMarkerExecState::InitLoadGame(BGSLoadFormBuffer *) {
}

BGSProcedureUseIdleMarkerExecState::BGSProcedureUseIdleMarkerExecState() : bNewPackage(true),
                                                                       hTarget(BSUntypedPointerHandle<21, 5>::hNull), pCurrentIdle(0),
                                                                       iPackageIdleNumber(-1), PathingFailedCounter(0),
                                                                       bSkipMovement(false) {
    TESObjectREFR_Events::RegisterForPickNewIdleEvent(this);
}

void BGSProcedureUseIdleMarkerExecState::Init(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTarget,
                                              bool abSkipMovement) {
    bNewPackage = true;
    hTarget = ahTarget;
    iPackageIdleNumber = -1;
    pCurrentIdle = 0;
    spPathRequest = 0;
    PathingFailedCounter = 0;
    bSkipMovement = abSkipMovement;
}

BGSProcedureUseIdleMarkerExecState::~BGSProcedureUseIdleMarkerExecState() {
    TESObjectREFR_Events::UnregisterForPickNewIdleEvent(this);
}

void BGSProcedureUseIdleMarkerExecState::RecycleChildren() {
}
