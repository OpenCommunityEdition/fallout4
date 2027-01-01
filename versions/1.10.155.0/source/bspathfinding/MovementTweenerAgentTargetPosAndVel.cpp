#include "bsmain/xinisetting.h"
#include "bspathfinding/imovementregisteragent.h"
#include "bspathfinding/imovementsettweener.h"
#include "bspathfinding/movementtweeneragenttargetposandvel.h"
#include "bssystem/bsfixedstring.h"

namespace {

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
