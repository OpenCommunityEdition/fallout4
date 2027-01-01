#include "bsmain/xinisetting.h"
#include "bspathfinding/imovementregisteragent.h"
#include "bspathfinding/movementhandleragentstandard.h"
#include "bspathfinding/movementhandleragentupdatedata.h"
#include "bspathfinding/movementhandleroutputdata.h"
#include "bspathfinding/movementtweeneragentoutputdata.h"
#include "bspathfinding/movementtypes.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

namespace MovementUtils { float LimitAngularVelocityComponent(float afRequestedAngularVelocityC, float afFrameDeltaTimeC, float afMaxAccelerationC, float afAngularDistanceC); }
namespace MovementUtils { bool ComputeSpeedForDistanceAndTargetSpeed(float afAcceleration, float afDeceleration, float afCurrentSpeed, float afTargetSpeed, float afDistance, float &arfOutTime, float &arfOutSpeed, bool abValidateAcceleration); }

namespace {

SettingT<INISettingCollection> fMaxAngleDeltaToTurnInPlaceS("fMaxAngleDeltaToTurnInPlace:Pathfinding", 15.0f);

SettingT<INISettingCollection> fMaxAngleToConsiderFacingAndDirectionAlignedS("fMaxAngleToConsiderFacingAndDirectionAligned:Pathfinding",
    0.75f);

SettingT<INISettingCollection> fMaxAngleToCrossBlendS("fMaxAngleToCrossBlend:Pathfinding", 45.0f);
SettingT<INISettingCollection> bTweenToFullRotationSpeedS("bTweenToFullRotationSpeed:Pathfinding", false);
SettingT<INISettingCollection> bAttemptTurnToRunAnimationsS("bAttemptTurnToRunAnimations:Pathfinding", true);
SettingT<INISettingCollection> bAttemptMovementTransitionAnimationsS("bAttemptMovementTransitionAnimations:Pathfinding", true);

}  // namespace

MovementHandlerAgentStandard::~MovementHandlerAgentStandard() {}

const BSFixedString &MovementHandlerAgentStandard::GetAgentType() const {
    static BSFixedString typeString("Standard Handler Agent");
    return typeString;
}

const BSFixedString &MovementHandlerAgentStandard::QClassAgentType() {
    static BSFixedString typeString("Standard Handler Agent");
    return typeString;
}

unsigned char MovementHandlerAgentStandard::GetAgentSaveType() const {
    return 22;
}

unsigned char MovementHandlerAgentStandard::QClassAgentSaveType() {
    return 22;
}

const BSFixedString &MovementHandlerAgentStandard::GetHandlerAgentType() const {
    return GetAgentType();
}

const BSFixedString &MovementHandlerAgentStandard::GetTweenerAgentType() const {
    return GetAgentType();
}

void MovementHandlerAgentStandard::RegisterWithController(IMovementControllerRegisterInterface &arRegisterInterface) {
    pRegisterInterface = &arRegisterInterface;
}

void MovementHandlerAgentStandard::UnregisterWithController() {
    if (pRegisterInterface)
        pRegisterInterface = 0;
}

namespace {

void DampenFacingVelocity(float aCurrentYawVelocityC, float aYawDistanceRemainingC, float afTimeDelta, float aMaxVelocityCCW,
    float aMaxVelocityCW, float afMaxAngularAcceleration, float &arDampedYawVelocity) {
    if (afTimeDelta > 1e-05f) {
        float desiredYawAcceleration = 1.0f / afTimeDelta;
        float clampedDesiredYawAcceleration = (MovementUtils::LimitAngularVelocityComponent(desiredYawAcceleration * aYawDistanceRemainingC, afTimeDelta, afMaxAngularAcceleration, aYawDistanceRemainingC) - aCurrentYawVelocityC) * desiredYawAcceleration;
        float deltaYawVelocity = -afMaxAngularAcceleration;
        float finalYawVelocity = (clampedDesiredYawAcceleration > afMaxAngularAcceleration ? afMaxAngularAcceleration : clampedDesiredYawAcceleration < deltaYawVelocity ? deltaYawVelocity : clampedDesiredYawAcceleration) * afTimeDelta + aCurrentYawVelocityC;
        arDampedYawVelocity = finalYawVelocity > aMaxVelocityCW ? aMaxVelocityCW : finalYawVelocity < aMaxVelocityCCW ? aMaxVelocityCCW : finalYawVelocity;
    } else {
        arDampedYawVelocity = aCurrentYawVelocityC;
    }
}

bool ShouldReduceSpeedForRemainingDistanceToGoal(float aGoalSpeedC, float aGoalDistanceC, float aTimeDeltaC, bool abSoftGoalRadius,
    const MovementVector &arInOutVector, float aAccelAndDeceleration) {
    if (aGoalDistanceC <= 0.0f && aGoalSpeedC < 5.0f)
        return true;
    float fgoalSpeed = 5.0f;
    if (!abSoftGoalRadius && aGoalSpeedC < fgoalSpeed)
        aGoalSpeedC = fgoalSpeed;
    float ftimeToReachTarget = 0.0f;
    float fspeedToReachTarget = arInOutVector.QSpeed();
    float rem = aGoalDistanceC - fspeedToReachTarget * aTimeDeltaC;
    if (rem <= 0.0f)
        rem = 0.0f;
    MovementUtils::ComputeSpeedForDistanceAndTargetSpeed(aAccelAndDeceleration, aAccelAndDeceleration, fspeedToReachTarget, aGoalSpeedC,
        rem, ftimeToReachTarget, fspeedToReachTarget, true);
    float now = arInOutVector.QSpeed();
    if (now > aGoalSpeedC) {
        if (now > fspeedToReachTarget)
            return true;
    }
    if (now < aGoalSpeedC) {
        if (now < fspeedToReachTarget)
            return true;
    }
    return false;
}

}  // namespace

void MovementHandlerAgentStandard::UpdateLargeDelta(MovementHandlerAgentUpdateDataLargeDelta &arMovementHandlerAgentUpdateDataLargeDelta) {}

void MovementHandlerAgentStandard::Update(const MovementHandlerOutputDataSmallDelta &arMovementHandlerOutputDataSmallDelta,
                                          MovementTweenerAgentOutputData &arMovementTweenerAgentOutputData) {
    arMovementTweenerAgentOutputData.DeltaRotation.x = State.TweenedRotationDelta.x;
    arMovementTweenerAgentOutputData.DeltaRotation.y = State.TweenedRotationDelta.y;
    arMovementTweenerAgentOutputData.DeltaRotation.z = State.TweenedRotationDelta.z;
    arMovementTweenerAgentOutputData.DeltaVector = NiPoint3::ZERO;
}
