#include "bsmain/xinisetting.h"

namespace {

SettingT<INISettingCollection> fMaxDistanceFromNavmeshMultSC("fMaxDistanceFromNavmeshMult:Pathfinding", 0.25f);
SettingT<INISettingCollection> fSmoothingStepHeight("fSmoothingStepHeight:Pathfinding", 25.0f);

}  // namespace
