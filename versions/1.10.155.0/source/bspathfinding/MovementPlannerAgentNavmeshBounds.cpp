#include "bsmain/xinisetting.h"
#include "bspathfinding/movementplanneragentnavmeshbounds.local.h"

SettingT<INISettingCollection> fNavmeshBoundsMinTimeOfImpactSC("fNavmeshBoundsMinTimeOfImpact:Pathfinding", 0.0333f);

namespace {

SettingT<INISettingCollection> fNavmeshBoundsActorRadiusMultiplierSC("fNavmeshBoundsActorRadiusMultiplier:Pathfinding", 1.0f);

bool CheckPathAgainstPolygonFunctor::QIntersects() const {
    return bResult;
}

}  // namespace
