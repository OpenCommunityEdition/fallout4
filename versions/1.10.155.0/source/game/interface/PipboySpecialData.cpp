#include "game/interface/pipboyarray.h"
#include "game/interface/pipboydatagroup.h"
#include "game/interface/pipboyspecialdata.h"
#include "game/interface/pipboythrottlemanager.h"

PipboySpecialData::PipboySpecialData(PipboyThrottleManager &arThrottleManager, PipboyArray &arSpecialsArray) :
                                     PipboyDataGroup(arThrottleManager, arSpecialsArray), rSpecialsArray(arSpecialsArray) {}

void PipboySpecialData::DoClearData() {
    rSpecialsArray.Clear();
}
