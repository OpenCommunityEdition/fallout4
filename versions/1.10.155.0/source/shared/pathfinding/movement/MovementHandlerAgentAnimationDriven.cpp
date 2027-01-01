#include "bsmain/bspointerhandle.h"
#include "bspathfinding/imovementregisteragent.h"
#include "bspathfinding/movementhandleragentupdatedata.h"
#include "bssystem/bsfixedstring.h"
#include "shared/pathfinding/movement/movementhandleragentanimationdriven.h"

MovementHandlerAgentAnimationDriven::MovementHandlerAgentAnimationDriven() : pRegisterInterface(0) {}

MovementHandlerAgentAnimationDriven::~MovementHandlerAgentAnimationDriven() {
    if (pRegisterInterface)
        pRegisterInterface = 0;
}

void MovementHandlerAgentAnimationDriven::RegisterWithController(IMovementControllerRegisterInterface &arRegisterInterface) {
    pRegisterInterface = &arRegisterInterface;
}

void MovementHandlerAgentAnimationDriven::UnregisterWithController() {
    if (pRegisterInterface)
        pRegisterInterface = 0;
}

const BSFixedString &MovementHandlerAgentAnimationDriven::GetAgentType() const {
    static BSFixedString typeString("Animation Driven Handler Agent");
    return typeString;
}

const BSFixedString &MovementHandlerAgentAnimationDriven::QClassAgentType() {
    static BSFixedString typeString("Animation Driven Handler Agent");
    return typeString;
}

unsigned char MovementHandlerAgentAnimationDriven::GetAgentSaveType() const {
    return 130;
}

unsigned char MovementHandlerAgentAnimationDriven::QClassAgentSaveType() {
    return 130;
}

void MovementHandlerAgentAnimationDriven::UpdateLargeDelta(MovementHandlerAgentUpdateDataLargeDelta &arMovementHandlerAgentUpdateDataLargeDelta) {}
