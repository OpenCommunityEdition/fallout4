#include <windows.h>
#include "bscore/bseventflags.h"
#include "bscore/bstarray.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bsjobs.h"
#include "bssystem/bsthreadstages.h"
#include "game/interface/companionapp/pipboycompanionservice.h"
#include "game/misc/joblistmanager.h"
#include "game/misc/joblistmanager.local.h"
#include "game/misc/main.h"

namespace JobListManager { extern unsigned int ActorProcessJobListIndex; }
namespace JobListManager { extern BSTArray<ManagerJL *, BSTArrayHeapAllocator> pJobListA; }
extern Main *appMain;
namespace JobListManager { void ActorAndCellUpdates(void *); }

namespace JobListManager {

ServingThread::~ServingThread() {}

void ServingThread::SetWorkToDo() {
    NewWork.Signal();
}

bool ServingThread::CheckState(RUNNING_STATE aeState) {
    if (aeState == RS_NONE)
        return eState != RS_NONE;
    return eState == aeState;
}

void ServingThread::Start(RUNNING_STATE aeState) {
    if (eState == RS_NONE) {
        eState = aeState;
        NewWork.Signal();
    }
}

void JOBFUNC::operator()(void *apValue) const {
    pFunc(apValue);
}

bool JOBFUNC::IsPostRunFunc() {
    return pName == JobListEnd;
}

bool JOBFUNC::IsSignal() {
    return pFunc == Signal;
}

bool JOBFUNC::IsSync() {
    return pFunc == Sync;
}

bool JOBFUNC::IsSigSync() {
    return pFunc == SigSync;
}

void JOBFUNC::Signal(void *apBuffer) {}

void JOBFUNC::Sync(void *apBuffer) {}

void JOBFUNC::SigSync(void *apBuffer) {}

void ManagerJL::SetEndFunc(const JOBFUNC *apEnd) {
    pEndFunc = apEnd;
}

SettingT<INISettingCollection> bMultiThreadMovement("bMultiThreadMovement:General", true);

bool QInitialized() {
    return &ServingThread::QInstance() != 0;
}

void SkinnedDecals(void *apBuffer) {}

void AllRenderEndJob(void *apBuffer) {
    appMain->StartOfFrameUpdate();
    ActorAndCellUpdates(0);
    BSThreadStagesManager::WaitOnThreadStage(1, 6);
}

void SerializePipboyChanges(void *apBuffer) {
    if (&PipboyCompanionService::QInstance())
        PipboyCompanionService::QInstance().SendDataUpdate();
}

BSJobs::JobList *GetUpdateUIJobList() {
    return pJobListA[ActorProcessJobListIndex];
}

}  // namespace JobListManager
