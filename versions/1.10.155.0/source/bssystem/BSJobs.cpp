#include "bssystem/bsjobs.h"
#include "bssystem/bsjobs.local.h"

namespace BSJobs { bool GetCPUInfo(BSJobs::cpuInfo_t & cpuInfo); }

namespace BSJobs {

unsigned int CountSetBits(unsigned __int64 bitMask) {
    unsigned int bitSetCount = 0;
    unsigned __int64 bitTest = 0x8000000000000000;
    for (int i = 0; i < 64; ++i) {
        bitSetCount += (bitMask &bitTest) != 0;
        bitTest >>= 1;
    }
    return bitSetCount;
}

void GetCPUCount(int &arLogicalNum, int &arCoreNum, int &arPackageNum) {
    BSJobs::cpuInfo_t cpuInfo;
    BSJobs::GetCPUInfo(cpuInfo);
    arCoreNum = cpuInfo.processorCoreCount;
    arLogicalNum = cpuInfo.logicalProcessorCount;
    int iValue = cpuInfo.processorPackageCount;
    arPackageNum = iValue;
}

}  // namespace BSJobs

void BSJobs::JobListLocal::Nop(void *__formal) {
}

unsigned int BSJobs::JobThread::ActivateNextAvail() {
    unsigned int result = NextAvailStateIndex;
    unsigned int listLeft = LinkA[result][0];
    NextAvailStateIndex = listLeft;
    if (ActiveStateList == 0xFFFFFFFF) {
        LinkA[result][1] = result;
        LinkA[result][0] = result;
        ActiveStateList = result;
        return result;
    }
    unsigned int tailPrev = LinkA[ActiveStateList][1];
    LinkA[result][0] = ActiveStateList;
    LinkA[result][1] = tailPrev;
    LinkA[tailPrev][0] = result;
    LinkA[ActiveStateList][1] = result;
    return result;
}

void BSJobs::JobList::InsertSyncPoint(BSJobs::SyncType aeSyncType) {
    pJob->InsertSyncPoint(aeSyncType);
}

void BSJobs::JobList::Wait() {
    if (pJob)
        pJob->Wait();
}

void BSJobs::JobList::Reset() {
    if (pJob)
        pJob->Reset();
}

bool BSJobs::JobList::TryWait() {
    BSJobs::JobListLocal * state = pJob;
    if (state)
        return state->TryWait();
    return true;
}

void BSJobs::JobList::Submit(BSJobs::JobList *apWaitForJobList, bool abSingleThreaded) {
    pJob->Submit(apWaitForJobList ? apWaitForJobList->pJob : 0, abSingleThreaded);
}

namespace BSJobs {

void ShutdownSystem() {
    BSJobs::JobThread::ShutDown();
}

}  // namespace BSJobs
