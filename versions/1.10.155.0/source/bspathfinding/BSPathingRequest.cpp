#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/ipathbuilder.h"
#include "bspathfinding/movementactoravoidanceparameters.h"

const MovementActorAvoidanceParameters &BSPathingRequest::QActorAvoidanceParameters() const {
    return ActorAvoidanceParameters;
}

void BSPathingRequest::SetPathBuilderTracker(IPathBuilderTracker &arBuilderTracker) {}
