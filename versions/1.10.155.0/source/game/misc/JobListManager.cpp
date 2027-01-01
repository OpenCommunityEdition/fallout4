#include "bscore/bstarray.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bsjobs.h"
#include "game/misc/joblistmanager.h"
#include "game/misc/joblistmanager.local.h"

namespace JobListManager { extern unsigned int ActorProcessJobListIndex; }
namespace JobListManager { extern BSTArray<ManagerJL *, BSTArrayHeapAllocator> pJobListA; }

namespace JobListManager {

bool ServingThread::CheckState(RUNNING_STATE aeState) {
    if (aeState == RS_NONE)
        return eState != RS_NONE;
    return eState == aeState;
}

void JOBFUNC::operator()(void *apValue) const {
    pFunc(apValue);
}

bool JOBFUNC::IsPostRunFunc() {
    return pName == JobListEnd;
}

void ManagerJL::SetEndFunc(const JOBFUNC *apEnd) {
    pEndFunc = apEnd;
}

SettingT<INISettingCollection> bMultiThreadMovement("bMultiThreadMovement:General", true);

bool QInitialized() {
    return &ServingThread::QInstance() != 0;
}

void SkinnedDecals(void *apBuffer) {}

BSJobs::JobList *GetUpdateUIJobList() {
    return pJobListA[ActorProcessJobListIndex];
}

}  // namespace JobListManager
