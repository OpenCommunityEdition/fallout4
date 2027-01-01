#include "bspathfinding/imovementselectidle.h"
#include "bspathfinding/movementmessage.h"
#include "bspathfinding/movementmessageplayidle.h"
#include "bssystem/bstsmartpointer.h"

MovementMessagePlayIdle::MovementMessagePlayIdle() {
    spRequester = 0;
}

MovementMessagePlayIdle::~MovementMessagePlayIdle() {}
