#include "bspathfinding/imovementregisteragent.h"
#include "bspathfinding/movementhandleragentupdatedata.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/movement/movementhandleragentdirectcontrol.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

MovementHandlerAgentDirectControl::~MovementHandlerAgentDirectControl() {
    if (pRegisterInterface)
        pRegisterInterface = 0;
}

void MovementHandlerAgentDirectControl::RegisterWithController(IMovementControllerRegisterInterface &arRegisterInterface) {
    pRegisterInterface = &arRegisterInterface;
}

void MovementHandlerAgentDirectControl::UnregisterWithController() {
    if (pRegisterInterface)
        pRegisterInterface = 0;
}

const BSFixedString &MovementHandlerAgentDirectControl::GetAgentType() const {
    static BSFixedString typeString("Direct Control");
    return typeString;
}

const BSFixedString &MovementHandlerAgentDirectControl::QClassAgentType() {
    static BSFixedString typeString("Direct Control");
    return typeString;
}

unsigned char MovementHandlerAgentDirectControl::GetAgentSaveType() const {
    return 132;
}

unsigned char MovementHandlerAgentDirectControl::QClassAgentSaveType() {
    return 132;
}

void MovementHandlerAgentDirectControl::UpdateLargeDelta(MovementHandlerAgentUpdateDataLargeDelta &arMovementHandlerAgentUpdateDataLargeDelta) {}

void MovementHandlerAgentDirectControl::ClearForcedMovement() {
    State.MovementDirectionEuler = NiPoint3::ZERO;
    State.fMovementSpeedMult = 0.0f;
    State.MovementRotationSpeedMult = NiPoint3::ZERO;
    TargetMovementDirectionEuler = NiPoint3::ZERO;
    fTargetMovementSpeedMult = 0.0f;
    TargetMovementRotationSpeedMult = NiPoint3::ZERO;
    State.fMovementDirectionEulerTimeLeft = 0.0f;
    State.fMovementSpeedMultTimeLeft = 0.0f;
    State.fMovementRotationSpeedMultTimeLeft = 0.0f;
}
