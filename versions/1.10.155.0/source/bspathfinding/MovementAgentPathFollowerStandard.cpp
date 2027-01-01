#include <float.h>
#include "bscore/bscoremath.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bspathfinding/bsnavmeshmath.h"
#include "bspathfinding/bspathingfacetarget.h"
#include "bspathfinding/bspathinggoal.h"
#include "bspathfinding/bspathinglocation.h"
#include "bspathfinding/bspathingnode.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathingsolution.h"
#include "bspathfinding/imovementparameters.h"
#include "bspathfinding/imovementquerypathfollowing.h"
#include "bspathfinding/imovementregisteragent.h"
#include "bspathfinding/imovementselectidle.h"
#include "bspathfinding/imovementsetpathfollowing.h"
#include "bspathfinding/imovementstate.h"
#include "bspathfinding/ipathfolloweraction.h"
#include "bspathfinding/ipathfollowerstate.h"
#include "bspathfinding/movementagentpathfollowerstandard.h"
#include "bspathfinding/movementagentpathfollowerstandard.local.h"
#include "bspathfinding/movementhandleragentupdatedata.h"
#include "bspathfinding/movementhandleroutputdata.h"
#include "bspathfinding/movementmessage.h"
#include "bspathfinding/movementplannerupdatedata.h"
#include "bspathfinding/movementtweeneragentoutputdata.h"
#include "bspathfinding/pathfollowerstatefollowtoparameter.h"
#include "bspathfinding/pathfollowerstatekeeplastdirection.h"
#include "bspathfinding/pathfollowerstateshortcut.h"
#include "bspathfinding/pathfollowerstateturntoangle.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#ifdef BETAVERSION
#include "bscore/bsautolock.h"
#include "bscore/bsreadwritelock.h"
#include "bspathfinding/imovementdebugrenderinginterface.h"
#endif

extern SettingT<INISettingCollection> fRotateTowardsPathThreshold;
extern const float DEG_30;
extern const float DEG_120;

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
const float MaxAllowableStrafingAngleErrorSC = DEG_30;
const float MaxAngleToConsiderFacingPathWhileMovingSC = DEG_120;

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

const BSFixedString IMovementSetPathFollowing::TypeString("IMovementSetPathFollowing");
const BSFixedString IMovementQueryPathFollowing::TypeString("IMovementQueryPathFollowing");

IPathFollowerAction::~IPathFollowerAction() {}

bool IPathFollowerAction::Init(const PathFollowerStateUpdateData &arPathFollowerStateUpdateData, float afValue, float &arValue) {
    return false;
}

void MovementAgentPathFollowerStandard::UnregisterWithController() {
    if (pRegisterInterface) {
        pRegisterInterface->UnregisterInterface(IMovementQueryPathFollowing::TypeString);
        pRegisterInterface->UnregisterInterface(IMovementSetPathFollowing::TypeString);
        pRegisterInterface = 0;
    }
}

#ifdef BETAVERSION
IMovementDebugRenderingInterface *MovementAgentPathFollowerStandard::GetDebugRenderingInterface() {
    if (this)
        return this;
    return 0;
}
#endif

const BSFixedString &MovementAgentPathFollowerStandard::GetAgentType() const {
    static BSFixedString typeString("Path Follower");
    return typeString;
}

const BSFixedString &MovementAgentPathFollowerStandard::QClassAgentType() {
    static BSFixedString typeString("Path Follower");
    return typeString;
}

unsigned char MovementAgentPathFollowerStandard::GetAgentSaveType() const {
    return 13;
}

unsigned char MovementAgentPathFollowerStandard::QClassAgentSaveType() {
    return 13;
}

void MovementAgentPathFollowerStandard::StartLoadedPathCompleteState() {
    KeepLastDirectionState.Init(LastMovementEuler, spRequest->QGoal().QNormalizedSpeedAtGoal(), StoppedMovingFunctor);
    pCurrentState = &KeepLastDirectionState;
    eState = LOADED_PATH_COMPLETE;
}

void MovementAgentPathFollowerStandard::StartWaitingForFullStopState() {
    KeepLastDirectionState.Init(LastMovementEuler, 0.0f, StoppedMovingFunctor);
    pCurrentState = &KeepLastDirectionState;
    eState = WAITING_FOR_FULL_STOP;
}

void MovementAgentPathFollowerStandard::StartRotatingTowardsGoal() {
    BSPathingFaceTarget kPathingFaceTarget;
    kPathingFaceTarget.eType = BSPathingFaceTarget::FACE_TARGET_NONE;
    kPathingFaceTarget.Point = NiPoint3::INFINITY_POINT3;
    kPathingFaceTarget.fAngle = 0.0f;
    kPathingFaceTarget.fAngleToleranceCCW = FLT_MAX;
    kPathingFaceTarget.fAngleToleranceCW = FLT_MAX;
    GetCurrentGoalFaceTarget(kPathingFaceTarget);
    TurnToAngleState.Init(kPathingFaceTarget);
    pCurrentState = &TurnToAngleState;
    eState = ROTATE_AFTER_MOVING;
}

void MovementAgentPathFollowerStandard::StartRotateDuringPathState(const PathFollowerStateUpdateData &arUpdateData) {
    NiPoint3A pathDirection;
    pathDirection = NiPoint3::ZERO;
    PathFollowerStateFollowPathToParameter::ComputeCurrentMovementDirection(arUpdateData, pathDirection);
    float frotateTowardsPathThresholdC = DEG_TO_RAD * fRotateTowardsPathThreshold.uValue.f;
    float ffaceTargetZAngle = pathDirection.x == 0.0f
        && pathDirection.y == 0.0f ? arUpdateData.CurrentEuler.z : pathDirection.GetZAngleFromVector();
    BSPathingFaceTarget faceTarget;
    faceTarget.eType = BSPathingFaceTarget::FACE_TARGET_ANGLE;
    faceTarget.Point = NiPoint3::INFINITY_POINT3;
    faceTarget.fAngle = ffaceTargetZAngle;
    faceTarget.fAngleToleranceCCW = frotateTowardsPathThresholdC;
    faceTarget.fAngleToleranceCW = frotateTowardsPathThresholdC;
    PathFollowerStateTurnToAngle *turnState = &TurnToAngleState;
    turnState->Init(faceTarget);
    int nextState = eState != FOLLOWING_PATH_FIRST_HALF ? 17 : 16;
    pCurrentState = turnState;
    eState = static_cast<PATH_FOLLOWER_STATE>(nextState);
}

void MovementAgentPathFollowerStandard::StartShortcut() {
    eState = DOING_SHORTCUT;
    pCurrentState = &ShortcutState;
}

void MovementAgentPathFollowerStandard::StartMovingOnPathAfterRotation() {
    eState = eState == ROTATE_WHILE_MOVING_FIRST_HALF ? FOLLOWING_PATH_FIRST_HALF : FOLLOWING_PATH_SECOND_HALF;
    FollowPathToParameterState.Init();
    pCurrentState = &FollowPathToParameterState;
}

void MovementAgentPathFollowerStandard::StartPathCompleteState() {
    eState = PATH_COMPLETE;
    pCurrentState = 0;
}

void MovementAgentPathFollowerStandard::StartPathInterruptedState() {
    KeepLastDirectionState.Init(LastMovementEuler, 0.0f, StoppedMovingFunctor);
    pCurrentState = &KeepLastDirectionState;
    eState = PATH_INTERRUPTED;
}

void MovementAgentPathFollowerStandard::StartWaitForPathUpdateState() {
    KeepLastDirectionState.Init(LastMovementEuler, 0.0f, StoppedMovingFunctor);
    pCurrentState = &KeepLastDirectionState;
    eState = WAITING_FOR_PATH_UPDATE;
}

void MovementAgentPathFollowerStandard::StartWaitingToPlayStartIdle() {
    eState = WAITING_TO_PLAY_PATH_START_IDLE;
    pCurrentState = 0;
}

void MovementAgentPathFollowerStandard::UpdateLargeDelta(const MovementPlannerUpdateDataLargeDelta &arMovementPlannerUpdateDataLargeDelta) {}

const BSFixedString &MovementAgentPathFollowerStandard::GetTweenerAgentType() const {
    return GetAgentType();
}

void MovementAgentPathFollowerStandard::Update(const MovementHandlerOutputDataSmallDelta &arMovementHandlerOutputDataSmallDelta,
                                               MovementTweenerAgentOutputData &arMovementTweenerAgentOutputData) {
    arMovementTweenerAgentOutputData = TweenerOutput;
}

float MovementAgentPathFollowerStandard::QCurrentPathParameter() const {
    return fLastParameter;
}

#ifdef BETAVERSION
void MovementAgentPathFollowerStandard::EnableDebugRendering() {
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> autoLock(Lock);
    if (spPath && spRequest) {
        ClearPathDebugGeometry();
        CreatePathDebugGeometry();
    }
}
#endif

float MovementAgentPathFollowerStandard::ComputePointOnGoalRadiusParameter() const {
    float fpointOnRadiusParameter = 0.0f;
    if (spPath.GetPtr() && spRequest.GetPtr()) {
        float fdistFromLastNodeToPointOnRadius = spPath->GetNodeCount() - 1;
        float fzdelta = 10.0f;
        NiPoint3 goalLocation;
        if (GetCurrentGoalAndRadius(goalLocation, fzdelta) && fzdelta > 0.0f) {
            NiPoint3 ignorePoint = NiPoint3::ZERO;
            fzdelta -= 1.0f;
            float fhalfHeight = 0.0f;
            if (!spPath->GetLastNode()->GetLocation().QClientByteMasked(0x10))
                fhalfHeight = spRequest->GetGoalZDelta();
            if (!spPath->FindPointOnPathOnCylinder(goalLocation, fzdelta, fhalfHeight, fdistFromLastNodeToPointOnRadius, false,
                fpointOnRadiusParameter, ignorePoint, 1.0f))
                fpointOnRadiusParameter = BSNavmeshMath::SqrLengthFromVerticalSegment(spPath->GetFirstNode()->GetLocation().GetLocation(), goalLocation, fhalfHeight) < fzdelta * fzdelta ? 0.0f : fdistFromLastNodeToPointOnRadius;
        }
    }
    return fpointOnRadiusParameter;
}

namespace {

CheckEndReachedFunctorMapper::~CheckEndReachedFunctorMapper() {}

const ICheckEndReachedFunctor *CheckEndReachedFunctorMapper::GetCheckEndReachedFunctorFromIndex(unsigned int auiIndex) const {
    if (auiIndex < FunctorsA.QSize())
        return FunctorsA[auiIndex];
    return 0;
}

}  // namespace

bool MovementAgentPathFollowerStandard::IsReadyToPlayStartIdle() const {
    return eCannedTurnState == ALLOW_CANNED_TURNS;
}

float MovementAgentPathFollowerStandard::GetCurrentNormalizedSpeedAtGoal() const {
    bool bResult = (eState == PATH_START || eState == PLAYING_START_IDLE || eState == ROTATE_BEFORE_MOVING
        || eState == FOLLOWING_PATH_FIRST_HALF || eState == PLAYING_END_IDLE || eState == ROTATE_AFTER_MOVING
        || eState == WAITING_FOR_FULL_STOP || eState == FOLLOWING_PATH_SECOND_HALF || eState == DOING_SHORTCUT
        || eState == ROTATE_WHILE_MOVING_FIRST_HALF || eState == ROTATE_WHILE_MOVING_SECOND_HALF) && spPath.GetPtr()
        && spPath->GetNodeCount();
    if (bResult) {
        const BSPathingNode *plastNode = spPath->GetLastNode();
        if (plastNode && (spPath->IsIncomplete() || spPath->GetLastLoadedVirtualNodeIndex() != spPath->GetVirtualNodeCount() - 1
            || const_cast<BSPathingNode *>(plastNode)->IsTeleportDoorNode()))
            return 0.0f;
        return spRequest->QNormalizedSpeedAtGoal();
    }
    return 0.0f;
}

bool MovementAgentPathFollowerStandard::IsNextNodeWithActionGoal() const {
    return !spPath || uiNextNodeWithAction >= spPath->GetNodeCount() - 1;
}

void MovementAgentPathFollowerStandard::PlayActionAtCurrentGoal(const PathFollowerStateUpdateData &arUpdateData) {
    PlayActionAtNode(arUpdateData, spPath->GetNodeCount() - 1);
}

void MovementAgentPathFollowerStandard::OnPlayIdleResult(unsigned int aIdleFormID, bool abResult) {
    PlayIdleState.OnPlayIdleResult(aIdleFormID, abResult);
}

const BSFixedString &MovementAgentPathFollowerStandard::GetHandlerAgentType() const {
    return GetAgentType();
}

const BSFixedString &MovementAgentPathFollowerStandard::GetPlannerAgentType() const {
    return GetAgentType();
}

const BSFixedString &MovementAgentPathFollowerStandard::GetPathManagerAgentType() const {
    return GetAgentType();
}

void MovementAgentPathFollowerStandard::UpdateLargeDelta(MovementHandlerAgentUpdateDataLargeDelta &arMovementHandlerAgentUpdateDataLargeDelta) {}

void MovementAgentPathFollowerStandard::RecalculateNextActionNode(float aParameter) {
    if (spPath->GetNodeCount() != 0) {
        uiNextNodeWithAction = static_cast<unsigned int>(static_cast<__int64>(aParameter));
        SetNextActionParameter();
        fNextActionSpeed = spPath && uiNextNodeWithAction < spPath->GetNodeCount() - 1 ? spRequest->QDefaultParameters()->GetMaxSpeed() :
            GetCurrentNormalizedSpeedAtGoal();
        bNextActionNormalized = true;
    }
}

CheckParameterReachedFunctor::CheckParameterReachedFunctor() : fParameter(0.0f) {}

CheckParameterReachedFunctor::~CheckParameterReachedFunctor() {}

void CheckParameterReachedFunctor::SetParameter(float afParameter) {
    fParameter = afParameter;
}

CheckGoalReachedFunctor::CheckGoalReachedFunctor() : fPointOnRadiusParameter(0.0f) {}

CheckGoalReachedFunctor::~CheckGoalReachedFunctor() {}

void CheckGoalReachedFunctor::SetPointOnRadiusParameter(float afPointOnRadiusParameter) {
    fPointOnRadiusParameter = afPointOnRadiusParameter;
}

CheckStoppedMovingFunctor::CheckStoppedMovingFunctor() {}

CheckStoppedMovingFunctor::~CheckStoppedMovingFunctor() {}

bool CheckStoppedMovingFunctor::IsEndReached(const PathFollowerStateUpdateData &arUpdateData) const {
    return !(arUpdateData.rMovementState.GetMovementSpeed() >= 5.0f);
}
