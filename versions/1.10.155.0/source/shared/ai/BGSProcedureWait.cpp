#include "game/ai/custompackages/custompackage.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "game/savegame/buffers/bgssaveloadbuffer.h"
#include "shared/ai/bgsprocedurewait.h"

unsigned int BGSProcedureWait::GetNumParamsExpected() const {
    return 2;
}

void BGSProcedureWaitExecState::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer, CustomActorPackageData *) {
    apSaveGameBuffer->SaveData(&fDelayTimer, 4, 0);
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
