#include "game/ai/movement/movementhandleragentdirectcontrol.h"

MovementHandlerAgentDirectControl::~MovementHandlerAgentDirectControl() {
    if (pRegisterInterface)
        pRegisterInterface = 0;
}
