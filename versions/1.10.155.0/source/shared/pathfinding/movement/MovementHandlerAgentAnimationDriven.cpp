#include "shared/pathfinding/movement/movementhandleragentanimationdriven.h"

MovementHandlerAgentAnimationDriven::~MovementHandlerAgentAnimationDriven() {
    if (pRegisterInterface)
        pRegisterInterface = 0;
}
