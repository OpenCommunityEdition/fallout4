#include "bscore/bstarray.h"
#include "bscore/bstsmallarray.h"
#include "bspathfinding/movementactoravoidanceparameters.h"

MovementActorAvoidanceParameters::MovementActorAvoidanceParameters() : uiFlags(12) {}

MovementActorAvoidanceParameters::~MovementActorAvoidanceParameters() {}

void MovementActorAvoidanceParameters::AddActor(unsigned int aiActorID) {
    unsigned int iindex = 0xFFFFFFFF;
    for (unsigned int i = 0; i < Actors.QSize() && iindex == 0xFFFFFFFF; ++i) {
        if (Actors[i] == aiActorID)
            iindex = i;
    }
    if (iindex == 0xFFFFFFFF)
        Actors.Add(aiActorID);
}

void MovementActorAvoidanceParameters::CopyTo(MovementActorAvoidanceParameters &arOther) const {
    Actors.CopyTo(arOther.Actors);
    arOther.uiFlags = uiFlags;
}
