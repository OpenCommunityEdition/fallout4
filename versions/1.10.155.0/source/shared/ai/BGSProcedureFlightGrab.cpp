#include "bsmain/bspointerhandle.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "shared/ai/bgsprocedureflightgrab.h"
#include "shared/pathfinding/pathing/pathingrequest.h"

unsigned int BGSProcedureFlightGrab::GetNumParamsExpected() const {
    return 2;
}

BGSProcedureFlightGrabExecState::BGSProcedureFlightGrabExecState() : bInitInFlight(false), bGrabStarted(false) {}

void BGSProcedureFlightGrabExecState::InitLoadGame(BGSLoadFormBuffer *) {
}

BGSProcedureFlightGrabExecState::~BGSProcedureFlightGrabExecState() {}

void BGSProcedureFlightGrabExecState::RecycleChildren() {
}
