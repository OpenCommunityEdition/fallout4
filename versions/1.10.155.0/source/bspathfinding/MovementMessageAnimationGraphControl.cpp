#include "bspathfinding/movementmessage.h"
#include "bspathfinding/movementmessageanimationgraphcontrol.h"
#include "bssystem/bstsmartpointer.h"

MovementMessageFreezeDirection::MovementMessageFreezeDirection() : eFreeze(MMFD_BLEND), fDirection(0.0f) {}

MovementMessageFreezeDirection::MovementMessageFreezeDirection(MovementMessageFreezeDirection::FreezeMessageType aeFreeze,
                                                               float afDirection) : eFreeze(aeFreeze), fDirection(afDirection) {}

MovementMessageFreezeDirection::~MovementMessageFreezeDirection() {}
