#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "shared/ai/bgsprocedureflightgrab.h"

unsigned int BGSProcedureFlightGrab::GetNumParamsExpected() const {
    return 2;
}

void BGSProcedureFlightGrabExecState::InitLoadGame(BGSLoadFormBuffer *) {
}

void BGSProcedureFlightGrabExecState::RecycleChildren() {
}
