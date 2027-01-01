#include "bsmain/xinisetting.h"

SettingT<INISettingCollection> fNavmeshBoundsMinTimeOfImpactSC("fNavmeshBoundsMinTimeOfImpact:Pathfinding", 0.0333f);

namespace {

SettingT<INISettingCollection> fNavmeshBoundsActorRadiusMultiplierSC("fNavmeshBoundsActorRadiusMultiplier:Pathfinding", 1.0f);

}  // namespace
