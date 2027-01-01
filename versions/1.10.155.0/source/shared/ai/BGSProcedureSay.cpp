#include "game/ai/custompackages/custompackage.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "game/savegame/buffers/bgssaveloadbuffer.h"
#include "shared/ai/bgsproceduresay.h"

unsigned int BGSProcedureSay::GetNumParamsExpected() const {
    return 5;
}

void BGSProcedureSayExecState::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer, CustomActorPackageData *) {
    apSaveGameBuffer->SaveData(&bBeganSpeaking, 1, 0);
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
