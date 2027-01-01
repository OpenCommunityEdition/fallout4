#include "game/ai/aitimer.h"
#include "game/ai/custompackages/custompackage.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "shared/ai/bgsprocedureheadtrack.h"

unsigned int BGSProcedureHeadtrack::GetNumParamsExpected() const {
    return 5;
}

void BGSProcedureHeadtrackExecState::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer, CustomActorPackageData *) {
    TimeToPickNewTarget.LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadData(&bInitialized, 1);
}

void BGSProcedureHeadtrackExecState::InitLoadGame(BGSLoadFormBuffer *) {
}

BGSProcedureHeadtrackExecState::BGSProcedureHeadtrackExecState() : bInitialized(false) {}

BGSProcedureHeadtrackExecState::~BGSProcedureHeadtrackExecState() {
}

void BGSProcedureHeadtrackExecState::RecycleChildren() {
}
