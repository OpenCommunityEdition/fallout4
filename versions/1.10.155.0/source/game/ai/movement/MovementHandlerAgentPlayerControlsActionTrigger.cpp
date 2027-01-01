#include "bsmain/bspointerhandle.h"
#include "bspathfinding/movementagent.h"
#include "bspathfinding/movementhandleragentupdatedata.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/movement/movementhandleragentplayercontrolsactiontrigger.h"
#include "game/ai/movement/playercontrols.h"

namespace {

AutoRegisterMovementAgentCreator<MovementHandlerAgentPlayerControlsActionTrigger> autoRegisterMovementHandlerAgentPlayerControlsActionTrigger(MovementHandlerAgentPlayerControlsActionTrigger::QClassAgentType(), MovementHandlerAgentPlayerControlsActionTrigger::QClassAgentSaveType());

}  // namespace

MovementHandlerAgentPlayerControlsActionTrigger::MovementHandlerAgentPlayerControlsActionTrigger() {}

MovementHandlerAgentPlayerControlsActionTrigger::~MovementHandlerAgentPlayerControlsActionTrigger() {}

void MovementHandlerAgentPlayerControlsActionTrigger::Deactivate() {
    if (MyHandle != BSUntypedPointerHandle<21, 5>::hNull) {
        BSUntypedPointerHandle<21, 5> spNull = BSUntypedPointerHandle<21, 5>::hNull;
        if (&PlayerControls::QInstance()) {
            PlayerControls::QInstance().UnregisterActor(MyHandle);
            spNull = BSUntypedPointerHandle<21, 5>::hNull;
        }
        MyHandle = spNull;
    }
}

const BSFixedString &MovementHandlerAgentPlayerControlsActionTrigger::GetAgentType() const {
    static BSFixedString typeString("Player Controls Actions Trigger");
    return typeString;
}

const BSFixedString &MovementHandlerAgentPlayerControlsActionTrigger::QClassAgentType() {
    static BSFixedString typeString("Player Controls Actions Trigger");
    return typeString;
}

unsigned char MovementHandlerAgentPlayerControlsActionTrigger::GetAgentSaveType() const {
    return 133;
}

unsigned char MovementHandlerAgentPlayerControlsActionTrigger::QClassAgentSaveType() {
    return 133;
}

void MovementHandlerAgentPlayerControlsActionTrigger::UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta &arMovementHandlerAgentUpdateDataSmallDelta) {}

void MovementHandlerAgentPlayerControlsActionTrigger::UpdateLargeDelta(MovementHandlerAgentUpdateDataLargeDelta &arMovementHandlerAgentUpdateDataLargeDelta) {}
