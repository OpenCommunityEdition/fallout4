#include "bsmain/bspointerhandle.h"
#include "game/ai/actor.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/bgsdynamicpersistencemanager.h"
#include "shared/misc/bgsdynamicpersistencemanager.local.h"
#include "shared/tesforms/world/bgslocation.h"

QueuedPromoteReferencesTask::~QueuedPromoteReferencesTask() {}

void QueuedPromoteReferencesTask::AddReference(const UnloadedRefData &arUnloadedRefData) {
    RefDataArray.Add(arUnloadedRefData);
}

BGSDynamicPersistenceManager::~BGSDynamicPersistenceManager() {}

namespace {

QueuedDemote::QueuedDemote(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor, TESForm *apOwner) : hActor(ahActor),
                           pOwner(apOwner) {}

}  // namespace
