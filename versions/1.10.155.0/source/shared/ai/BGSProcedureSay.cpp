#include "game/ai/custompackages/custompackage.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "shared/ai/bgsproceduresay.h"

unsigned int BGSProcedureSay::GetNumParamsExpected() const {
    return 5;
}

void BGSProcedureSayExecState::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer, CustomActorPackageData *) {
    apLoadGameBuffer->LoadData(&bBeganSpeaking, 1);
}

void BGSProcedureSayExecState::InitLoadGame(BGSLoadFormBuffer *) {
}

BGSProcedureSayExecState::~BGSProcedureSayExecState() {
}

void BGSProcedureSayExecState::RecycleChildren() {
}
