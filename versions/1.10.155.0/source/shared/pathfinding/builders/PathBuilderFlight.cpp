#include "bsmain/xinisetting.h"

SettingT<INISettingCollection> fFlightLandingSearchRadiusBaseDefault("fFlightLandingSearchRadiusBaseDefault:Pathfinding", 550.0f);

namespace {

SettingT<INISettingCollection> bFlightFavorXYCorrectionOnPathFailure("bFlightFavorXYCorrectionOnPathFailure:Pathfinding", true);

}  // namespace
