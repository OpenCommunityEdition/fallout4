#include "bsmain/xinisetting.h"

namespace {

SettingT<INISettingCollection> fMaxAngleDeltaToTurnInPlaceS("fMaxAngleDeltaToTurnInPlace:Pathfinding", 15.0f);

SettingT<INISettingCollection> fMaxAngleToConsiderFacingAndDirectionAlignedS("fMaxAngleToConsiderFacingAndDirectionAligned:Pathfinding",
    0.75f);

SettingT<INISettingCollection> fMaxAngleToCrossBlendS("fMaxAngleToCrossBlend:Pathfinding", 45.0f);
SettingT<INISettingCollection> bTweenToFullRotationSpeedS("bTweenToFullRotationSpeed:Pathfinding", false);
SettingT<INISettingCollection> bAttemptTurnToRunAnimationsS("bAttemptTurnToRunAnimations:Pathfinding", true);
SettingT<INISettingCollection> bAttemptMovementTransitionAnimationsS("bAttemptMovementTransitionAnimations:Pathfinding", true);

}  // namespace
