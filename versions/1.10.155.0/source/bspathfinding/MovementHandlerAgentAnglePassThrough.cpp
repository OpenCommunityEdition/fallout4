#include "bspathfinding/movementhandleragentanglepassthrough.h"
#include "bspathfinding/movementhandleragentupdatedata.h"
#include "bssystem/bsfixedstring.h"

MovementHandlerAgentAnglePassThrough::MovementHandlerAgentAnglePassThrough() {}

const BSFixedString &MovementHandlerAgentAnglePassThrough::GetAgentType() const {
    static BSFixedString typeString("Angle Pass Through");
    return typeString;
}

const BSFixedString &MovementHandlerAgentAnglePassThrough::QClassAgentType() {
    static BSFixedString typeString("Angle Pass Through");
    return typeString;
}

unsigned char MovementHandlerAgentAnglePassThrough::GetAgentSaveType() const {
    return 4;
}

unsigned char MovementHandlerAgentAnglePassThrough::QClassAgentSaveType() {
    return 4;
}

void MovementHandlerAgentAnglePassThrough::UpdateLargeDelta(MovementHandlerAgentUpdateDataLargeDelta &arMovementHandlerAgentUpdateDataLargeDelta) {}
