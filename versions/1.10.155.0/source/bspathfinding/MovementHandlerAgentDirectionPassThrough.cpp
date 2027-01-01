#include "bspathfinding/movementhandleragentdirectionpassthrough.h"
#include "bspathfinding/movementhandleragentupdatedata.h"
#include "bssystem/bsfixedstring.h"

MovementHandlerAgentDirectionPassThrough::MovementHandlerAgentDirectionPassThrough() {}

const BSFixedString &MovementHandlerAgentDirectionPassThrough::GetAgentType() const {
    static BSFixedString typeString("Direction Pass Through");
    return typeString;
}

const BSFixedString &MovementHandlerAgentDirectionPassThrough::QClassAgentType() {
    static BSFixedString typeString("Direction Pass Through");
    return typeString;
}

unsigned char MovementHandlerAgentDirectionPassThrough::GetAgentSaveType() const {
    return 5;
}

unsigned char MovementHandlerAgentDirectionPassThrough::QClassAgentSaveType() {
    return 5;
}

void MovementHandlerAgentDirectionPassThrough::UpdateLargeDelta(MovementHandlerAgentUpdateDataLargeDelta &arMovementHandlerAgentUpdateDataLargeDelta) {}
