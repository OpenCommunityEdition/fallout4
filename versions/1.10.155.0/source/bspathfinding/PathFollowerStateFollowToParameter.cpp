#include "bsmain/xinisetting.h"

namespace {

SettingT<INISettingCollection> fDistFromPathForFollowingRadiusMultSC("fDistFromPathForFollowingRadiusMult:Pathfinding", 4.0f);
SettingT<INISettingCollection> bPathFollowerTweenBackToPathCenter("bPathFollowerTweenBackToPathCenter:Pathfinding", true);

}  // namespace
