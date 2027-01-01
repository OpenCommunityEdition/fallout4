#include "bsmain/xinisetting.h"
#include "bspathfinding/imovementregisteragent.h"
#include "bspathfinding/imovementsettweener.h"
#include "bspathfinding/movementcorrection.h"
#include "bspathfinding/movementtweeneragenttargetposandvel.h"
#include "bssystem/bsfixedstring.h"

extern const float TWOPI;

namespace {

const float fMaxTweeningRotSpeedSC = TWOPI;
SettingT<INISettingCollection> bContinueTweeningAfterTweenerEndS("bContinueTweeingAfterTweenerEnd:Pathfinding", true);

}  // namespace

MovementTweenerAgentTargetPosAndVel::~MovementTweenerAgentTargetPosAndVel() {
    if (pRegisterInterface) {
        pRegisterInterface->UnregisterInterface(IMovementSetCorrectionData::TypeString);
        pRegisterInterface->UnregisterInterface(IMovementQueryTweenerState::TypeString);
        pRegisterInterface = 0;
    }
}

void MovementTweenerAgentTargetPosAndVel::UnregisterWithController() {
    if (pRegisterInterface) {
        pRegisterInterface->UnregisterInterface(IMovementSetCorrectionData::TypeString);
        pRegisterInterface->UnregisterInterface(IMovementQueryTweenerState::TypeString);
        pRegisterInterface = 0;
    }
}

const BSFixedString &MovementTweenerAgentTargetPosAndVel::GetAgentType() const {
    static BSFixedString typeString("Target Pos and Vel");
    return typeString;
}

const BSFixedString &MovementTweenerAgentTargetPosAndVel::QClassAgentType() {
    static BSFixedString typeString("Target Pos and Vel");
    return typeString;
}

unsigned char MovementTweenerAgentTargetPosAndVel::GetAgentSaveType() const {
    return 20;
}

unsigned char MovementTweenerAgentTargetPosAndVel::QClassAgentSaveType() {
    return 20;
}

void MovementTweenerAgentTargetPosAndVel::SetCorrectionData(const MovementCorrectionData &arCorrection) {
    SetCorrection(arCorrection.TargetLocation, arCorrection.TargetRotation, arCorrection.EndVelocity, arCorrection.EndRotSpeed,
        arCorrection.fCorrectionStartTime, arCorrection.fCorrectionEndTime, arCorrection.fCorrectionStartRotateTime,
        arCorrection.fCorrectionEndRotateTime, arCorrection.fTotalTime);
}

bool MovementTweenerAgentTargetPosAndVel::GetTweenerActive() const {
    return State.fCurrentTime >= fStartTime && State.fCurrentTime < fEndTime;
}

float MovementTweenerAgentTargetPosAndVel::GetTweenerTimeRemaining() const {
    if (fEndTime - State.fCurrentTime <= 0.0f)
        return 0.0f;
    return fEndTime - State.fCurrentTime;
}
