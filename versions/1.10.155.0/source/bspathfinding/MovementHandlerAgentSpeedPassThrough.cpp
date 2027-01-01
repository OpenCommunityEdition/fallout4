#include "bspathfinding/movementhandleragentspeedpassthrough.h"
#include "bspathfinding/movementhandleragentupdatedata.h"
#include "bspathfinding/movementhandleroutputdata.h"
#include "bspathfinding/movementhandlerupdatedata.h"
#include "bspathfinding/movementtypes.h"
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

void MovementHandlerAgentSpeedPassThrough::UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta &arUpdateData) {
    arUpdateData.rOutputDataSoFar.fMovementSpeed = arUpdateData.rUpdateData.Translation.QSpeed();
}

void MovementHandlerAgentSpeedPassThrough::UpdateLargeDelta(MovementHandlerAgentUpdateDataLargeDelta &arMovementHandlerAgentUpdateDataLargeDelta) {}
