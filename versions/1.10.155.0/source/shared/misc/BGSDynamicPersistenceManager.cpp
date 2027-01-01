#include "bsmain/bspointerhandle.h"
#include "game/ai/actor.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/bgsdynamicpersistencemanager.local.h"

namespace {

QueuedDemote::QueuedDemote(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor, TESForm *apOwner) : hActor(ahActor), pOwner(apOwner) {}

}  // namespace
