#include <intrin.h>
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/win32/bscoremath_win32.inl"
#include "bsmain/bspointerhandle.h"
#include "bsmain/iomanager.h"
#include "game/ai/actor.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/bgsdynamicpersistencemanager.h"
#include "shared/misc/bgsdynamicpersistencemanager.local.h"
#include "shared/tesforms/world/bgslocation.h"

extern IOManager *pIOManager;
namespace { extern BSSpinLock PromoteLock; }

namespace {

BSSpinLock PromoteLock;

}  // namespace

QueuedPromoteReferencesTask::~QueuedPromoteReferencesTask() {}

void QueuedPromoteReferencesTask::AddReference(const UnloadedRefData &arUnloadedRefData) {
    RefDataArray.Add(arUnloadedRefData);
}

void QueuedPromoteReferencesTask::QueueMe() {
    BGSDynamicPersistenceManager::QInstance().QueueTask(this);
}

BGSDynamicPersistenceManager::~BGSDynamicPersistenceManager() {}

namespace {

QueuedDemote::QueuedDemote(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor, TESForm *apOwner) : hActor(ahActor),
                           pOwner(apOwner) {}

BSTArray<QueuedDemote, BSTArrayHeapAllocator> QueuedActorDemoteA;

}  // namespace

void BGSDynamicPersistenceManager::Resume() {
    if (!BSAtomicDecrement(iPauseCount))
        QueuePausedTasks();
}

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
