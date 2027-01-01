#include "bspathfinding/movementagentdatatracker.h"
#include "bspathfinding/movementpathmanagerarbiter.h"

void MovementPathManagerArbiter::SetDataTracker(IMovementPathManagerDataTracker &arTracker) {
    pDataTracker = &arTracker;
}
