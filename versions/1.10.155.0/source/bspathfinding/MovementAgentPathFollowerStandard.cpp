#include "bsmain/xinisetting.h"
#include "bspathfinding/bspathinglocation.h"
#include "bspathfinding/bspathingnode.h"
#include "bspathfinding/bspathingsolution.h"
#include "bspathfinding/imovementquerypathfollowing.h"
#include "bspathfinding/imovementselectidle.h"
#include "bspathfinding/ipathfolloweraction.h"
#include "bspathfinding/ipathfollowerstate.h"
#include "bspathfinding/movementagentpathfollowerstandard.h"
#include "bspathfinding/movementmessage.h"
#include "bspathfinding/pathfollowerstateshortcut.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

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

IMovementQueryPathFollowing::~IMovementQueryPathFollowing() {}

bool IMovementQueryPathFollowing::CalculateAnticipatedLocation(float afValue, NiPoint3 &arPoint3) const {
    return false;
}

bool IMovementQueryPathFollowing::CalculateAnticipatedLocationAndDirection(float afValue, NiPoint3 &arPoint3, NiPoint3 &arPoint32) const {
    return false;
}

bool IMovementQueryPathFollowing::CalculateMaximumSpeedToFollowPath(float afValue, float afValue2, float afValue3, float afValue4,
                                                                    float afValue5, float afValue6, float &arValue) const {
    return false;
}

bool IMovementQueryPathFollowing::FindPointOnPath(float afValue, NiPoint3A &arPoint3A) const {
    return false;
}

bool IMovementQueryPathFollowing::FindPointOnPath(float afValue, NiPoint3A &arPoint3A, NiPoint3A &arPoint3A2, float &arValue) const {
    return false;
}

bool IMovementQueryPathFollowing::FindClosestPointOnPath(const NiPoint3A &arPoint3A, float &arValue, NiPoint3A &arPoint3A2,
                                                         NiPoint3A &arPoint3A3) const {
    return false;
}

bool IMovementQueryPathFollowing::HasCurrentGoalAngle() const {
    return false;
}

bool IMovementQueryPathFollowing::GetDistanceToParameter(float afValue, float &arValue) const {
    return false;
}

bool IMovementQueryPathFollowing::GetDistanceToStoppingPoint(float &arValue) const {
    return false;
}

bool IMovementQueryPathFollowing::GetStoppingPoint(NiPoint3A &arPoint3A, float &arValue) const {
    return false;
}

bool IMovementQueryPathFollowing::GetNextAction(BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount> &arTSmartPointer,
                                                float &arValue, BSPathingLocation &arPathingLocation) const {
    return false;
}

bool IMovementQueryPathFollowing::IterateOverNextNodes(IMovementQueryPathFollowing::INodeVisitor &arINodeVisitor) const {
    return false;
}

bool IMovementQueryPathFollowing::GetCurrentPathDirection(NiPoint3A &arPoint3A) const {
    return false;
}

int IMovementQueryPathFollowing::GetNumNodesRemaining() const {
    return -1;
}

const BSPathingNode *IMovementQueryPathFollowing::GetNextNode() const {
    return 0;
}

const BSPathingNode *IMovementQueryPathFollowing::GetLastNode() const {
    return 0;
}

unsigned int IMovementQueryPathFollowing::GetLastNodeIndex() const {
    return 0;
}

IMovementQueryPathFollowing::PATH_FOLLOWER_TURN_IN_PLACE_RESULT IMovementQueryPathFollowing::IsPathFollowerTurningInPlace() const {
    return TIPR_NOT_TURNING;
}

IMovementQueryPathFollowing::INodeVisitor::~INodeVisitor() {}

IMovementSelectIdle::~IMovementSelectIdle() {}

IPathFollowerAction::~IPathFollowerAction() {}

bool IPathFollowerAction::Init(const PathFollowerStateUpdateData &arPathFollowerStateUpdateData, float afValue, float &arValue) {
    return false;
}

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
