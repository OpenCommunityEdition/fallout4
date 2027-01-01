#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "shared/ai/bgsprocedureeat.h"

unsigned int BGSProcedureEat::GetNumParamsExpected() const {
    return 2;
}

void BGSProcedureEatExecState::Init(bool abCreateFakeFood) {
    bAteRealFood = false;
    bCreateFakeFood = abCreateFakeFood;
    pTargetFoodObject = 0;
    uiTargetFoodType = 15;
}

void BGSProcedureEatExecState::InitLoadGame(BGSLoadFormBuffer *) {
}

BGSProcedureEatExecState::~BGSProcedureEatExecState() {
    pTargetFoodObject = 0;
}

void BGSProcedureEatExecState::RecycleChildren() {
    pTargetFoodObject = 0;
}
