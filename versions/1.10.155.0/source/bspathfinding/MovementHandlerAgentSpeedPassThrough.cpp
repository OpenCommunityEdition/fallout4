#include "bspathfinding/movementhandleragentspeedpassthrough.h"
#include "bspathfinding/movementhandleragentupdatedata.h"
#include "bssystem/bsfixedstring.h"

MovementHandlerAgentSpeedPassThrough::MovementHandlerAgentSpeedPassThrough() {}

const BSFixedString &MovementHandlerAgentSpeedPassThrough::GetAgentType() const {
    static BSFixedString typeString("Speed Pass Through");
    return typeString;
}

const BSFixedString &MovementHandlerAgentSpeedPassThrough::QClassAgentType() {
    static BSFixedString typeString("Speed Pass Through");
    return typeString;
}

unsigned char MovementHandlerAgentSpeedPassThrough::GetAgentSaveType() const {
    return 7;
}

unsigned char MovementHandlerAgentSpeedPassThrough::QClassAgentSaveType() {
    return 7;
}

void MovementHandlerAgentSpeedPassThrough::UpdateLargeDelta(MovementHandlerAgentUpdateDataLargeDelta &arMovementHandlerAgentUpdateDataLargeDelta) {}
