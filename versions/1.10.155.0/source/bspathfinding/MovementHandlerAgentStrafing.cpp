#include "bspathfinding/movementhandleragentstrafing.h"
#include "bspathfinding/movementhandleragentupdatedata.h"
#include "bssystem/bsfixedstring.h"

MovementHandlerAgentStrafing::MovementHandlerAgentStrafing() {}

const BSFixedString &MovementHandlerAgentStrafing::GetAgentType() const {
    static BSFixedString typeString("Strafing Controller");
    return typeString;
}

const BSFixedString &MovementHandlerAgentStrafing::QClassAgentType() {
    static BSFixedString typeString("Strafing Controller");
    return typeString;
}

unsigned char MovementHandlerAgentStrafing::GetAgentSaveType() const {
    return 8;
}

unsigned char MovementHandlerAgentStrafing::QClassAgentSaveType() {
    return 8;
}

void MovementHandlerAgentStrafing::UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta &arMovementHandlerAgentUpdateDataSmallDelta) {}

void MovementHandlerAgentStrafing::UpdateLargeDelta(MovementHandlerAgentUpdateDataLargeDelta &arMovementHandlerAgentUpdateDataLargeDelta) {}
