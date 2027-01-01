#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/iomanager.h"
#include "game/ai/actor.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/bgsdynamicpersistencemanager.h"
#include "shared/misc/bgsdynamicpersistencemanager.local.h"
#include "shared/tesforms/world/bgslocation.h"

extern IOManager *pIOManager;
namespace { extern BSSpinLock PromoteLock; }

QueuedPromoteReferencesTask::~QueuedPromoteReferencesTask() {}

void QueuedPromoteReferencesTask::AddReference(const UnloadedRefData &arUnloadedRefData) {
    RefDataArray.Add(arUnloadedRefData);
}

BGSDynamicPersistenceManager::~BGSDynamicPersistenceManager() {}

namespace {

QueuedDemote::QueuedDemote(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor, TESForm *apOwner) : hActor(ahActor),
                           pOwner(apOwner) {}

}  // namespace

void BGSDynamicPersistenceManager::QueuePausedTasks() {
    TaskArrayLock.Lock();
    for (unsigned int i = 0; i < TaskArray.QSize(); ++i) {
        QueuedPromoteReferencesTask *pQueuedPromoteReferencesTask = TaskArray[i];
        if (pQueuedPromoteReferencesTask)
            pQueuedPromoteReferencesTask->IncRefCount();
        if (pQueuedPromoteReferencesTask->GetState() == BS_TASK_STATE_PENDING)
            pIOManager->AddTask(pQueuedPromoteReferencesTask);
        pQueuedPromoteReferencesTask->DecRefCount();
    }
    TaskArrayLock.Unlock();
}

BGSDynamicPersistenceManager::RefPromoteAutoLock::~RefPromoteAutoLock() {
    PromoteLock.Unlock();
}
