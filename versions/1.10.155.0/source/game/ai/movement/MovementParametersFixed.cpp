#include "bsmain/bspointerhandle.h"
#include "game/ai/actor.h"
#include "game/ai/movement/movementparametersfixed.h"

void MovementParametersFixed::SetActorHandle(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor) {
    hActor = ahActor;
}
