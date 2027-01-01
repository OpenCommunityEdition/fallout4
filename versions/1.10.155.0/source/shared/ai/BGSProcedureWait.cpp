#include "game/ai/custompackages/custompackage.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "shared/ai/bgsprocedurewait.h"

unsigned int BGSProcedureWait::GetNumParamsExpected() const {
    return 2;
}

void BGSProcedureWaitExecState::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer, CustomActorPackageData *) {
    apLoadGameBuffer->LoadData(reinterpret_cast<int *>(&fDelayTimer), 4);
}

void BGSProcedureWaitExecState::InitLoadGame(BGSLoadFormBuffer *) {
}

BGSProcedureWaitExecState::~BGSProcedureWaitExecState() {
}

void BGSProcedureWaitExecState::RecycleChildren() {
}
