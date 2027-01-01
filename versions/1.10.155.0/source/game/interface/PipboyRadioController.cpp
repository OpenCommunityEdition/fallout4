#include <float.h>
#include "bsmain/xinisetting.h"
#include "game/interface/pipboyradiocontroller.h"

SettingT<INISettingCollection> fRadioStaticBurstFreq("fRadioStaticBurstFreq:Pipboy", 0.05f);
SettingT<INISettingCollection> fRadioStationChaseSpeed("fRadioStationChaseSpeed:Pipboy", 1.0f);

PipboyRadioController::PipboyRadioController() : fChaseStation(FLT_MAX) {}
