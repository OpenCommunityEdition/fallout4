#include "bscore/bstsmallarray.h"
#include "bspathfinding/movementactoravoidanceparameters.h"

void MovementActorAvoidanceParameters::CopyTo(MovementActorAvoidanceParameters &arOther) const {
    Actors.CopyTo(arOther.Actors);
    arOther.uiFlags = uiFlags;
}
