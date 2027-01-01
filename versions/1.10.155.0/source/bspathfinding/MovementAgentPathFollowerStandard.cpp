#include "bsmain/xinisetting.h"

SettingT<INISettingCollection> fShortPathRadiusMult("fShortPathRadiusMult:Pathfinding", 2.0f);
SettingT<INISettingCollection> fRotateTowardsPathThreshold("fRotateTowardsPathThreshold:Pathfinding", 5.0f);
SettingT<INISettingCollection> fMaxDistFromPathRadiusMult("fMaxDistFromPathRadiusMult:Pathfinding", 5.0f);
SettingT<INISettingCollection> fTeleportNodeAngleToleranceSC("fTeleportNodeAngleTolerance:Pathfinding", 5.0f);
SettingT<INISettingCollection> uiMaxFailedUpdatesWaitingForPath("uiMaxFailedUpdatesWaitingForPath:Pathfinding", 60u);

namespace {

SettingT<INISettingCollection> fAvoidanceDistanceRadiusMultS("fAvoidanceDistanceRadiusMult:Pathfinding", 1.0f);
SettingT<INISettingCollection> fPathEndIdlePickLocationDistanceMultS("fPathEndIdlePickLocationDistanceMult:Pathfinding", 2.0f);
SettingT<INISettingCollection> bShouldTurnBackToPathDuringFollowS("bShouldTurnBackToPathDuringFollow:Pathfinding", true);
SettingT<INISettingCollection> bShouldTryPathEndIdlesS("bShouldTryPathEndIdles:Pathfinding", true);

}  // namespace
