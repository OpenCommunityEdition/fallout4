#include "bscore/bsassert.h"
#include "bspathfinding/movementhandleragentstrafing.h"
#include "bspathfinding/movementhandleragentupdatedata.h"
#include "bssystem/bsfixedstring.h"

#undef BS_FILE
#define BS_FILE "MovementHandlerAgentStrafing.cpp"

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

void MovementHandlerAgentStrafing::UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta &arMovementHandlerAgentUpdateDataSmallDelta) {
    BSASSERT(63, false, "This handler is no longer supported and only here for save/load purposes.");
}

void MovementHandlerAgentStrafing::UpdateLargeDelta(MovementHandlerAgentUpdateDataLargeDelta &arMovementHandlerAgentUpdateDataLargeDelta) {}
