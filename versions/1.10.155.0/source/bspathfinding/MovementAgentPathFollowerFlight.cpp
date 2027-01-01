#include "bsmain/xinisetting.h"
#include "bspathfinding/bspathinggoal.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/movementagentpathfollowerflight.h"

SettingT<INISettingCollection> fFlightPathFaceTargetDistScaleC("fFlightPathFaceTargetDistScale:Pathfinding", 1.5f);
SettingT<INISettingCollection> fFlightSpeedGainC("fFlightSpeedGain:Pathfinding", 0.03f);
SettingT<INISettingCollection> fFlightTweenGainC("fFlightTweenGain:Pathfinding", 0.1f);
SettingT<INISettingCollection> fFlightDistToStopGoalForEaseInC("fFlightDistToStopGoalForEaseIn:Pathfinding", 400.0f);
SettingT<INISettingCollection> fFlightStopGoalEaseInScaleC("fFlightStopGoalEaseInScale:Pathfinding", 0.1f);
SettingT<INISettingCollection> fFlightStopGoalEaseInGainC("fFlightStopGoalEaseInGain:Pathfinding", 0.1f);
SettingT<INISettingCollection> fFlightBankScaleC("fFlightBankScale:Pathfinding", 1.0f);

bool MovementAgentPathFollowerFlight::GetStopAtGoal() const {
    return spRequest != 0 && 0.0f == spRequest->QGoal().QNormalizedSpeedAtGoal();
}
