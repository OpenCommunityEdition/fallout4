#include "bsmain/xinisetting.h"
#include "bspathfinding/imovementregisteragent.h"
#include "bspathfinding/movementhandleragentstandard.h"
#include "bspathfinding/movementhandleragentupdatedata.h"
#include "bspathfinding/movementhandleroutputdata.h"
#include "bspathfinding/movementtweeneragentoutputdata.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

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

void MovementHandlerAgentStandard::UpdateLargeDelta(MovementHandlerAgentUpdateDataLargeDelta &arMovementHandlerAgentUpdateDataLargeDelta) {}

void MovementHandlerAgentStandard::Update(const MovementHandlerOutputDataSmallDelta &arMovementHandlerOutputDataSmallDelta,
                                          MovementTweenerAgentOutputData &arMovementTweenerAgentOutputData) {
    arMovementTweenerAgentOutputData.DeltaRotation.x = State.TweenedRotationDelta.x;
    arMovementTweenerAgentOutputData.DeltaRotation.y = State.TweenedRotationDelta.y;
    arMovementTweenerAgentOutputData.DeltaRotation.z = State.TweenedRotationDelta.z;
    arMovementTweenerAgentOutputData.DeltaVector = NiPoint3::ZERO;
}
