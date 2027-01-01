#include "bscore/memorymanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/iomanager.h"
#include "bsmain/queuedfiles.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/objects/bgsartobject.h"

BGSArtObject::~BGSArtObject() {
    TESForm::ClearData();
}

void BGSArtObjectCloneTask::Create(NiPointer<BGSArtObjectCloneTask> &arspCloneTask, BGSArtObject *apArtObject) {
    arspCloneTask = new BGSArtObjectCloneTask(apArtObject);
    arspCloneTask->QueueMe();
}

bool BGSArtObjectCloneTask::PollAvailableState() const {
    return spClone && eState == BS_TASK_STATE_COMPLETED;
}
