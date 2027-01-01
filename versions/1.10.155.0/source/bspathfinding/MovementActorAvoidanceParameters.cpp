#include "bscore/bstarray.h"
#include "bscore/bstsmallarray.h"
#include "bspathfinding/movementactoravoidanceparameters.h"

MovementActorAvoidanceParameters::MovementActorAvoidanceParameters() : uiFlags(12) {}

MovementActorAvoidanceParameters::~MovementActorAvoidanceParameters() {}

void MovementActorAvoidanceParameters::CopyTo(MovementActorAvoidanceParameters &arOther) const {
    Actors.CopyTo(arOther.Actors);
    arOther.uiFlags = uiFlags;
}
