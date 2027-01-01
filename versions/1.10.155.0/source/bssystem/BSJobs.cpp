#include "bscore/bsassert.h"
#include "bscore/bssemaphore.h"
#include "bscore/bstarray.h"
#include "bscore/bsthread.h"
#include "bscore/memorymanager.h"
#include "bscore/win32/bsstring_win32.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bsjobs.h"
#include "bssystem/bsjobs.local.h"

namespace BSJobs { bool GetCPUInfo(BSJobs::cpuInfo_t &cpuInfo); }
namespace BSJobs { extern void (*pInitCallback)(const BSThread *, unsigned int); }
namespace BSJobs { extern void (*pThreadEntryCallback)(const BSThread *); }
namespace BSJobs { extern BSJobs::ThreadProperties DefaultThreadPropertiesA[32]; }
extern bool bPrioritize;
#undef BS_FILE
#define BS_FILE "BSJobs.cpp"
namespace BSJobs { extern BSThread::StackSize DefaultThreadStackSize; }

#ifdef BETAVERSION
extern bool bRecordLongJobTrace;
#endif

namespace BSJobs {

ThreadProperties DefaultThreadPropertiesA[] = {
    { DefaultThreadStackSize, 0, 0 },
    { DefaultThreadStackSize, 0, 0 },
    { DefaultThreadStackSize, 0, 0 },
    { DefaultThreadStackSize, 0, 0 },
    { DefaultThreadStackSize, 0, 0 },
    { DefaultThreadStackSize, 0, 0 },
    { BSThread::SS_32K, 0, 0 },
    { BSThread::SS_32K, 0, 0 },
    { BSThread::SS_32K, 0, 0 },
    { BSThread::SS_32K, 0, 0 },
    { BSThread::SS_32K, 0, 0 },
    { BSThread::SS_32K, 0, 0 },
    { BSThread::SS_32K, 0, 0 },
    { BSThread::SS_32K, 0, 0 },
    { BSThread::SS_32K, 0, 0 },
    { BSThread::SS_32K, 0, 0 },
    { BSThread::SS_32K, 0, 0 },
    { BSThread::SS_32K, 0, 0 },
    { BSThread::SS_32K, 0, 0 },
    { BSThread::SS_32K, 0, 0 },
    { BSThread::SS_32K, 0, 0 },
    { BSThread::SS_32K, 0, 0 },
    { BSThread::SS_32K, 0, 0 },
    { BSThread::SS_32K, 0, 0 },
    { BSThread::SS_32K, 0, 0 },
    { BSThread::SS_32K, 0, 0 },
    { BSThread::SS_32K, 0, 0 },
    { BSThread::SS_32K, 0, 0 },
    { BSThread::SS_32K, 0, 0 },
    { BSThread::SS_32K, 0, 0 },
    { BSThread::SS_32K, 0, 0 },
    { BSThread::SS_32K, 0, 0 },
};

unsigned int CountSetBits(unsigned __int64 bitMask) {
    unsigned int bitSetCount = 0;
    unsigned __int64 bitTest = 0x8000000000000000;
    for (int i = 0; i < 64; ++i) {
        bitSetCount += (bitMask & bitTest) != 0;
        bitTest >>= 1;
    }
    return bitSetCount;
}

void GetCPUCount(int &arLogicalNum, int &arCoreNum, int &arPackageNum) {
    cpuInfo_t cpuInfo;
    GetCPUInfo(cpuInfo);
    arCoreNum = cpuInfo.processorCoreCount;
    arLogicalNum = cpuInfo.logicalProcessorCount;
    arPackageNum = cpuInfo.processorPackageCount;
}

#ifdef BETAVERSION
void SetRecordLongJobTrace(bool abTF) {
    bRecordLongJobTrace = abTF;
}
#endif

ThreadJobListState::ThreadJobListState(bool abSingleThreaded) : pJobList(0), Version(-1), SignalIndex(0), LastJobIndex(0), NextJobIndex(0),
                                       bSingleThreaded(abSingleThreaded), Priority(0) {}

ThreadJobListState::ThreadJobListState(int aVersion, bool abSingleThreaded) : pJobList(0), Version(aVersion), SignalIndex(0),
                                       LastJobIndex(0), NextJobIndex(0), bSingleThreaded(abSingleThreaded), Priority(0) {}

SubmitJobDesc::SubmitJobDesc() : pJobList(0), JobIndexStart(0), SignalIndexStart(0), Version(-1) {}

SubmitJobDesc::SubmitJobDesc(JobListLocal *apJobList, unsigned int aJobIndexStart, unsigned int aSignalIndexStart, int aVersion) :
                             pJobList(apJobList), JobIndexStart(aJobIndexStart), SignalIndexStart(aSignalIndexStart), Version(aVersion) {}

unsigned int JobListLocal::QNumUsedThreads() const {
    return UsedThreads;
}

bool JobListLocal::GetSingleThreaded() const {
    return UsedThreads == 0;
}

const BSFixedString &JobListLocal::QName() const {
    return Name;
}

unsigned int JobListLocal::QNumJobLists() {
    return JobListA.QSize();
}

#ifdef BETAVERSION
unsigned int JobListLocal::GetNumExecutedJobs() const {
    return ThreadStats.uiNumExecutedJobs;
}

unsigned int JobListLocal::GetNumSyncs() const {
    return ThreadStats.uiNumExecutedSyncs;
}

unsigned __int64 JobListLocal::GetSubmitTimeMicroSec() const {
    return ThreadStats.ulSubmitTime;
}

unsigned __int64 JobListLocal::GetStartTimeMicroSec() const {
    return ThreadStats.ulStartTime;
}

unsigned __int64 JobListLocal::GetFinishTimeMicroSec() const {
    return ThreadStats.ulEndTime;
}

unsigned __int64 JobListLocal::GetWaitTimeMicroSec() const {
    return ThreadStats.ulWaitTime;
}

unsigned __int64 JobListLocal::GetUnitProcessingTimeMicroSec(int aiUnit) const {
    if (aiUnit >= 0 && static_cast<unsigned int>(aiUnit) < 32)
        return ThreadStats.ulThreadExecTimeA[aiUnit];
    return 0;
}

unsigned __int64 JobListLocal::GetUnitWastedTimeMicroSec(int aiUnit) const {
    if (aiUnit >= 0 && static_cast<unsigned int>(aiUnit) < 32)
        return ThreadStats.ulThreadTotalTimeA[aiUnit] - ThreadStats.ulThreadExecTimeA[aiUnit];
    return 0;
}
#endif

int JobListLocal::RunJobs(unsigned int auiThreadNum, ThreadJobListState &arState, bool abSingleJob) {
    return RunJobsInternal(auiThreadNum, arState, abSingleJob);
}

void JobListLocal::SetStatic(bool abTF) {
    if (abTF)
        Flags |= 0x10;
    else
        Flags &= ~0x10;
}

bool JobListLocal::QStatic() const {
    return ((Flags >> 4) & 1) != 0;
}

#ifdef BETAVERSION
void JobListLocal::SetCheckSyncs(bool abTF) {
    if (abTF)
        Flags |= 0x20;
    else
        Flags &= ~0x20;
}
#endif

bool JobListLocal::QDone() const {
    return ((Flags >> 1) & 1) != 0;
}

unsigned int JobListLocal::QNumJobs() const {
    return JobA.QSize();
}

void JobListLocal::InitThreadState(ThreadJobListState &arState, unsigned int aJobIndexStart, unsigned int aSignalIndexStart, int aVersion) {
    arState.pJobList = this;
    arState.SignalIndex = aSignalIndexStart;
    arState.NextJobIndex = aJobIndexStart;
    arState.LastJobIndex = aJobIndexStart;
    arState.Version = aVersion;
    arState.Priority = OverallPriority;
}

bool JobListLocal::QAllowSecondary() const {
    return ((Flags >> 6) & 1) != 0;
}

void JobListLocal::SetConcurrencyParameters(unsigned char aPriority, unsigned int aNumThreads) {
    OverallPriority = aPriority;
    UsedThreads = aNumThreads < 32 ? aNumThreads : 32;
}

}  // namespace BSJobs

void BSJobs::JobListLocal::Nop(void *) {
}

namespace BSJobs {

bool JobListLocal::IsFlagSet(unsigned int aFlags) const {
    return (Flags & aFlags) != 0;
}

unsigned int JobListLocal::GetFlag(unsigned int aFlags) const {
    return Flags & aFlags;
}

void JobListLocal::MarkFlag(unsigned int aFlags) {
    Flags |= aFlags;
}

void JobListLocal::ClearFlag(unsigned int aFlags) {
    Flags &= ~aFlags;
}

void JobListLocal::SetFlag(unsigned int aFlags, bool abMark) {
    if (abMark)
        Flags |= aFlags;
    else
        Flags &= ~aFlags;
}

void JobListLocal::SetThreaded(bool abTF) {
    if (abTF)
        Flags |= 1;
    else
        Flags &= ~0x1;
}

void JobListLocal::SetDone(bool abTF) {
    if (abTF)
        Flags |= 2;
    else
        Flags &= ~0x2;
}

void JobListLocal::SetHasSignal(bool abTF) {
    if (abTF)
        Flags |= 4;
    else
        Flags &= ~0x4;
}

bool JobListLocal::QHasSignal() const {
    return ((Flags >> 2) & 1) != 0;
}

void JobListLocal::SetTerminatorAdded(bool abTF) {
    if (abTF)
        Flags |= BJ_TERMINATOR_ADDED;
    else
        Flags &= ~BJ_TERMINATOR_ADDED;
}

bool JobListLocal::QTerminatorAdded() const {
    return ((Flags >> 3) & 1) != 0;
}

void SetPrioritize(bool abTF) {
    bPrioritize = abTF;
}

void SetCallback(void (*aFunc)(const BSThread *, unsigned int)) {
    pInitCallback = aFunc;
}

void SetThreadEntryCallback(void (*aFunc)(const BSThread *)) {
    pThreadEntryCallback = aFunc;
}

unsigned __int64 JobThread::SubmitRingBuffer::RingIndex(unsigned __int64 aValue) {
    return static_cast<unsigned char>(aValue);
}

JobThread::SubmitRingBuffer::~SubmitRingBuffer() {}

}  // namespace BSJobs

void BSJobs::JobThread::Start(BSThread::StackSize aeStackSize, int aiCore, int aiPriority, unsigned int aThreadNum) {
    char threadNameA[32];
    ThreadNum = aThreadNum;
    BSsprintf(&threadNameA[0], 32, "JobThread%u", aThreadNum);
    void (*fn)(const BSThread *, unsigned int) = BSJobs::pInitCallback;
    if (fn)
        fn(this, aThreadNum);
    if (aThreadNum >= 6) {
        pRingBuffer = &SecondaryRingBuffer;
        pSemaphore = &SecondaryNewWorkSema;
    } else {
        pRingBuffer = &PrimaryRingBuffer;
        pSemaphore = &PrimaryNewWorkSema;
    }
    Initialize(aeStackSize, &threadNameA[0]);
    SetThreadPriority(aiPriority);
}

namespace BSJobs {

void JobThread::SetShutDown() {
    bShutDown = true;
}

bool JobThread::QShutDown() const {
    return bShutDown;
}

unsigned int JobThread::QNumJobThreads() {
    return uiNumJobThreads;
}

void JobThread::StopThread() {
    if (!bShutDown)
        bShutDown = true;
}

}  // namespace BSJobs

void BSJobs::JobThread::InitThreads(BSJobs::ThreadProperties *apThreadProperties, unsigned int auiNumProperties, unsigned int auiThreads) {
    uiNumJobThreads = auiThreads;
    for (unsigned int i = 0; i < uiNumJobThreads; ++i) {
        BSJobs::ThreadProperties *src = i < auiNumProperties ? &apThreadProperties[i] : &BSJobs::DefaultThreadPropertiesA[i];
        ThreadA[i].Start(src->eStackSize, src->uiAffinity, src->iPriority, i);
    }
}

namespace BSJobs {

const JobThread *JobThread::QJobThread(unsigned int auiIndex) {
    return &ThreadA[auiIndex];
}

bool JobThread::QStateAvail() const {
    return NextAvailStateIndex != 0xFFFFFFFF;
}

void JobThread::RemoveFrom(unsigned int &arList, unsigned int aState) {
    unsigned int uiValue = LinkA[aState][0];
    if (uiValue == aState) {
        arList = 0xFFFFFFFF;
    } else {
        unsigned int uiValue2 = LinkA[aState][1];
        if (arList == aState)
            arList = uiValue;
        LinkA[uiValue][1] = uiValue2;
        LinkA[uiValue2][0] = uiValue;
    }
}

void JobThread::PushTo(unsigned int &arList, unsigned int aState) {
    if (arList == 0xFFFFFFFF) {
        LinkA[aState][1] = aState;
        LinkA[aState][0] = aState;
        arList = aState;
    } else {
        unsigned int uiValue = LinkA[arList][1];
        LinkA[aState][0] = arList;
        LinkA[aState][1] = uiValue;
        LinkA[uiValue][0] = aState;
        LinkA[arList][1] = aState;
    }
}

}  // namespace BSJobs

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

namespace BSJobs {

void JobThread::Deactivate(unsigned int aState) {
    unsigned int uiValue = LinkA[aState][0];
    if (uiValue == aState) {
        ActiveStateList = 0xFFFFFFFF;
    } else {
        unsigned int uiValue2 = LinkA[aState][1];
        if (ActiveStateList == aState)
            ActiveStateList = uiValue;
        LinkA[uiValue][1] = uiValue2;
        LinkA[uiValue2][0] = uiValue;
    }
    unsigned int uiNextAvailStateIndex = NextAvailStateIndex;
    LinkA[aState][1] = 0xFFFFFFFF;
    LinkA[aState][0] = uiNextAvailStateIndex;
    NextAvailStateIndex = aState;
}

JobList::~JobList() {
    JobListLocal::Free(this);
    JobListLocal *pJob2 = pJob;
    delete pJob2;
}

}  // namespace BSJobs

void BSJobs::JobList::InsertSyncPoint(BSJobs::SyncType aeSyncType) {
    pJob->InsertSyncPoint(aeSyncType);
}

namespace BSJobs {

void JobList::SetConcurrencyParameters(unsigned char aPriority, unsigned int aNumThreads) {
    pJob->SetConcurrencyParameters(aPriority, aNumThreads);
}

bool JobList::GetSingleThreaded() const {
    BSASSERT(1996, pJob != 0, "Null pJob");
    return pJob->QNumUsedThreads() == 0;
}

unsigned int JobList::GetNumPendingJobsInList() const {
    BSASSERT(2003, pJob != 0, "Null pJob");
    return pJob->QNumJobs();
}

unsigned int JobList::GetNumUsedThreads() const {
    BSASSERT(2012, pJob != 0, "Null pJob");
    return pJob->QNumUsedThreads();
}

}  // namespace BSJobs

void BSJobs::JobList::Wait() {
    if (pJob)
        pJob->Wait();
}

void BSJobs::JobList::Reset() {
    if (pJob)
        pJob->Reset();
}

bool BSJobs::JobList::TryWait() {
    BSJobs::JobListLocal *state = pJob;
    if (state)
        return state->TryWait();
    return true;
}

void BSJobs::JobList::Submit(BSJobs::JobList *apWaitForJobList, bool abSingleThreaded) {
    pJob->Submit(apWaitForJobList ? apWaitForJobList->pJob : 0, abSingleThreaded);
}

namespace BSJobs {

#ifdef BETAVERSION
unsigned __int64 JobList::GetTotalWastedTimeMicroSec() const {
    BSASSERT(2104, pJob != 0, "Null pJob");
    return pJob->GetTotalWastedTimeMicroSec();
}
#endif

void ShutdownSystem() {
    JobThread::ShutDown();
}

unsigned int GetNumJobThreads() {
    return JobThread::QNumJobThreads();
}

}  // namespace BSJobs
