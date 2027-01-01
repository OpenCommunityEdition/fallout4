#include "bscore/bstarray.h"
#include "bspathfinding/bspathingrequest.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "shared/ai/bgsprocedurestayaway.h"

unsigned int BGSProcedureStayAway::GetNumParamsExpected() const {
    return 6;
}

bool BGSProcedureStayAway::GetCanSucceed() const {
    return false;
}

bool BGSProcedureStayAway::GetMentalOnly() const {
    return true;
}

BGSProcedureStayAwayExecState::BGSProcedureStayAwayExecState() : fStayAwayDist(512.0f), fDestinationRadius(256.0f),
    fAvoidNodeRadius(256.0f), AvoidRefsA(4), bQuiet(false), bFaceTarget(false) {
}

void BGSProcedureStayAwayExecState::InitLoadGame(BGSLoadFormBuffer *) {
}

void BGSProcedureStayAwayExecState::RecycleChildren() {
    AvoidRefsA.Clear(true);
}
