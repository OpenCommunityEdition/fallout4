#include "bsmain/bspointerhandle.h"
#include "bspathfinding/bspathingnumericidvisitor.h"
#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/movementmessage.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/movement/movementmessageactorcollision.h"

MovementMessageActorCollision::MovementMessageActorCollision() {}

MovementMessageActorCollision::MovementMessageActorCollision(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahOtherActor) :
                                                             hOtherActor(ahOtherActor) {}

MovementMessageActorCollision::~MovementMessageActorCollision() {}

void MovementMessageActorCollision::Write(BSPathingStreamWrite &arPathingStreamWrite) const {}

void MovementMessageActorCollision::Read(BSPathingStreamRead &arPathingStreamRead) {}

void MovementMessageActorCollision::FixupNumericID(BSPathingNumericIDVisitor &arPathingNumericIDVisitor) {}
