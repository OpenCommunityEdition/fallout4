#include "bsmain/xinisetting.h"
#include "game/ai/movement/movementplanneragentwarp.h"

namespace {

SettingT<INISettingCollection> bWarpOnConsecutiveFailuresSC("bWarpOnConsecutiveFailures:Pathfinding", true);
SettingT<INISettingCollection> iWarpMaxPathFailureCountSC("iWarpMaxPathFailureCount:Pathfinding", 3);
SettingT<INISettingCollection> fWarpRequestActorRadiusSC("fWarpRequestActorRadius:Pathfinding", 5.0f);
SettingT<INISettingCollection> fWarpPathOffsetSC("fWarpPathOffset:Pathfinding", 100.0f);
SettingT<INISettingCollection> fWarpMaxTimeSC("fWarpMaxTime:Pathfinding", 4.0f);
SettingT<INISettingCollection> fMinFailureDistanceSC("fMinFailureDistance:Pathfinding", 50.0f);

}  // namespace

IMovementSetWarp::~IMovementSetWarp() {}
