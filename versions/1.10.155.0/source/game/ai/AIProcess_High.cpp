#include "bsmain/xinisetting.h"

SettingT<INISettingCollection> fMotionFeedbackMinSpeedDelta("fMotionFeedbackMinSpeedDelta:Animation", 25.0f);
SettingT<INISettingCollection> fMotionFeedbackMinAngleDelta("fMotionFeedbackMinAngleDelta:Animation", 20.0f);
SettingT<INISettingCollection> fMotionFeedbackMinSpeed("fMotionFeedbackMinSpeed:Animation", 5.0f);
SettingT<INISettingCollection> fMotionFeedbackMinTime("fMotionFeedbackMinTime:Animation", 0.5f);
SettingT<INISettingCollection> bAllowQueuedEventsSentS("bAllowQueuedEventsSent:Animation", true);
SettingT<INISettingCollection> fINIDetectDoorsForPathingTime("fINIDetectDoorsForPathingTime:Pathing", 0.5f);
SettingT<INISettingCollection> fDeathForceCleared("fDeathForceCleared:Combat", 1.0f);
SettingT<INISettingCollection> fActivateDoorFailedTimer("fActivateDoorFailedTimer:Pathing", 5.0f);
SettingT<INISettingCollection> fFlightLandingSearchStartDist("fFlightLandingSearchStartDist:Pathfinding", 0.0f);
SettingT<INISettingCollection> iFlightLandingSearchMaxAttempts("iFlightLandingSearchMaxAttempts:Pathfinding", 5);

namespace {

SettingT<INISettingCollection> fSpecialIdlePickTime("fSpecialIdlePickTime:Animation", 250.0f);

}  // namespace
