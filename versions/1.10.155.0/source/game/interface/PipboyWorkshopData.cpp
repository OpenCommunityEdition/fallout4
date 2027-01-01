#include "bscore/bsthashmap.h"
#include "game/interface/pipboyarray.h"
#include "game/interface/pipboydatagroup.h"
#include "game/interface/pipboythrottlemanager.h"
#include "game/interface/pipboyworkshopdata.h"

PipboyWorkshopData::PipboyWorkshopData(PipboyThrottleManager &arThrottleManager, PipboyArray &arWorkshopArray) :
                                       PipboyDataGroup(arThrottleManager, arWorkshopArray), rWorkshopArray(arWorkshopArray) {}
