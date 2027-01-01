#include "bsmain/bspointerhandle.h"
#include "game/ai/actor.h"
#include "game/ai/custompackages/escortpackage.h"

void EscortActorPackageData::RemoveEscortedActor(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor) {
    EscortedActors.Remove(ahActor, 0, 0);
}
