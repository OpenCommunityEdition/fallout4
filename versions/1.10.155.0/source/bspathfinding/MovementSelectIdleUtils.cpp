#include "bsmain/xinisetting.h"

namespace {

SettingT<INISettingCollection> fPathToAnimLengthMaxMultiplierSC("fPathToAnimLengthMaxMultiplier:Pathfinding", 2.0f);
SettingT<INISettingCollection> fMaxOffsetFromPathToIgnoreSqrSC("fMaxOffsetFromPathToIgnoreSqr:Pathfinding", 400.0f);
SettingT<INISettingCollection> fMaxPercentDesiredOrientationAngleToTweenS("fMaxPercentDesiredOrientationAngleToTween:Pathfinding", 1.0f);
SettingT<INISettingCollection> fMaxAcceptablePercentDesiredSpeedS("fMaxAcceptablePercentDesiredSpeed:Pathfinding", 2.0f);
SettingT<INISettingCollection> fMaxAcceptablePercentStartSpeedS("fMaxAcceptablePercentStartSpeed:Pathfinding", 2.0f);
SettingT<INISettingCollection> fWeightOfOrientationPercentageToTiesS("fWeightOfOrientationPercentageToTies:Pathfinding", 0.5f);
SettingT<INISettingCollection> fWeightOfMovementAnglePercentageToTiesS("fWeightOfMovementAnglePercentageToTies:Pathfinding", 0.3f);
SettingT<INISettingCollection> fWeightOfSpeedPercentageToTiesS("fWeightOfSpeedPercentageToTies:Pathfinding", 0.2f);
SettingT<INISettingCollection> fWrongRotationalDirectionAdditiveToTiesS("fWrongRotationalDirectionAdditiveToTies:Pathfinding", 0.2f);

}  // namespace
