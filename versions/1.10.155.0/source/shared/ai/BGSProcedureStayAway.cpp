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

void BGSProcedureStayAwayExecState::InitLoadGame(BGSLoadFormBuffer *) {
}
