#include "bsmain/xinisetting.h"
#include "bspathfinding/bspathingsolution.h"
#include "bspathfinding/ipathfollowerstate.h"
#include "bspathfinding/movementagentpathfollowerstandard.h"
#include "bspathfinding/pathfollowerstateshortcut.h"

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

void MovementAgentPathFollowerStandard::StartShortcut() {
    eState = DOING_SHORTCUT;
    pCurrentState = &ShortcutState;
}

void MovementAgentPathFollowerStandard::StartPathCompleteState() {
    eState = PATH_COMPLETE;
    pCurrentState = 0;
}

void MovementAgentPathFollowerStandard::StartWaitingToPlayStartIdle() {
    eState = WAITING_TO_PLAY_PATH_START_IDLE;
    pCurrentState = 0;
}

bool MovementAgentPathFollowerStandard::IsReadyToPlayStartIdle() const {
    return eCannedTurnState == ALLOW_CANNED_TURNS;
}

bool MovementAgentPathFollowerStandard::IsNextNodeWithActionGoal() const {
    return !spPath || uiNextNodeWithAction >= spPath->GetNodeCount() - 1;
}

void MovementAgentPathFollowerStandard::PlayActionAtCurrentGoal(const PathFollowerStateUpdateData &arUpdateData) {
    PlayActionAtNode(arUpdateData, spPath->GetNodeCount() - 1);
}

CheckParameterReachedFunctor::~CheckParameterReachedFunctor() {}

void CheckParameterReachedFunctor::SetParameter(float afParameter) {
    fParameter = afParameter;
}

CheckGoalReachedFunctor::~CheckGoalReachedFunctor() {}

void CheckGoalReachedFunctor::SetPointOnRadiusParameter(float afPointOnRadiusParameter) {
    fPointOnRadiusParameter = afPointOnRadiusParameter;
}

CheckStoppedMovingFunctor::~CheckStoppedMovingFunctor() {}
