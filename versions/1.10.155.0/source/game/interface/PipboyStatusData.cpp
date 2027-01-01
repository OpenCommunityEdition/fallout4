#include "game/interface/pipboyarray.h"
#include "game/interface/pipboystatusdata.h"

void PipboyStatusData::AddMinigameFormId(PipboyArray &arFormIdArray, unsigned int aMinigameFormId) {
    arFormIdArray.CreateElement(aMinigameFormId);
}
