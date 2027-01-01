#include "game/ai/custompackages/custompackage.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "game/savegame/buffers/bgssaveloadbuffer.h"
#include "shared/ai/bgsprocedureeat.h"
#include "shared/tesforms/objects/tesobject.h"

unsigned int BGSProcedureEat::GetNumParamsExpected() const {
    return 2;
}

void BGSProcedureEatExecState::Init(bool abCreateFakeFood) {
    bAteRealFood = false;
    bCreateFakeFood = abCreateFakeFood;
    pTargetFoodObject = 0;
    uiTargetFoodType = 15;
}

void BGSProcedureEatExecState::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer, CustomActorPackageData *) {
    apSaveGameBuffer->SaveFormID(pTargetFoodObject, 0);
    apSaveGameBuffer->SaveData(&uiTargetFoodType, 4, 0);
    apSaveGameBuffer->SaveData(&bAteRealFood, 1, 0);
    apSaveGameBuffer->SaveData(&bCreateFakeFood, 1, 0);
}

void BGSProcedureEatExecState::InitLoadGame(BGSLoadFormBuffer *) {
}

BGSProcedureEatExecState::~BGSProcedureEatExecState() {
    pTargetFoodObject = 0;
}

void BGSProcedureEatExecState::RecycleChildren() {
    pTargetFoodObject = 0;
}
