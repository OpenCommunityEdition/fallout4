#pragma once
#include "bscore/bscoremath.h"
#include "bscore/bseventflags.h"
#include "bscore/bstarray.h"
#include "bscore/bsthread.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bsjobs.h"

class BSNonReentrantSpinLock;
class BSSemaphore;
class BSTArrayHeapAllocator;
namespace BSJobs { class JobList; class JobListLocal; class JobThread; struct SubmitJobDesc; struct ThreadJobListState; struct ThreadProperties; }

namespace BSJobs {

enum LOGICAL_PROCESSOR_RELATIONSHIP_LOCAL {
    localRelationProcessorCore,
    localRelationNumaNode,
    localRelationCache,
    localRelationProcessorPackage,
};

struct cpuInfo_t {
    struct cacheInfo_t {
        int count;
        int associativity;
        int lineSize;
        int size;
    };
    int processorPackageCount;
    int processorCoreCount;
    int logicalProcessorCount;
    int numaNodeCount;
    cacheInfo_t cacheLevel[3];
};

struct ThreadJobListState {
    ThreadJobListState(int aVersion, bool abSingleThreaded);
    ThreadJobListState(bool abSingleThreaded);
    JobListLocal *pJobList;
    int Version;
    unsigned int SignalIndex;
    unsigned int LastJobIndex;
    unsigned int NextJobIndex;
    bool bSingleThreaded;
    unsigned char Priority;
};

struct SubmitJobDesc {
    SubmitJobDesc(JobListLocal *apJobList, unsigned int aJobIndexStart, unsigned int aSignalIndexStart, int aVersion);
    SubmitJobDesc();
    JobListLocal *pJobList;
    unsigned int JobIndexStart;
    unsigned int SignalIndexStart;
    int Version;
};

#ifdef BETAVERSION
// How long the jobs of a list took, and on which threads.
struct ThreadTracking {
    unsigned __int64 ulSubmitTime;
    unsigned __int64 ulStartTime;
    unsigned __int64 ulEndTime;
    unsigned __int64 ulWaitTime;
    unsigned __int64 ulThreadExecTimeA[33];
    unsigned __int64 ulThreadTotalTimeA[33];
    unsigned int uiNumExecutedJobs;
    unsigned int uiNumExecutedSyncs;
};
#endif

class JobListLocal {
public:
    enum BSJOBS_FLAGS {
        BJ_THREADED = 1,
        BJ_DONE,
        BJ_HAS_SIGNAL = 4,
        BJ_TERMINATOR_ADDED = 8,
        BJ_STATIC = 16,
        BJ_ALLOW_SECONDARY = 64,
    };
    enum runResult_t {
        RUN_OK,
        RUN_PROGRESS,
        RUN_DONE,
        RUN_STALLED = 4,
        RUN_SYNC_SIGNALED = 16,
        RUN_DONE_STALE = 32,
    };
    struct JobInstance {
        void (*Function)(void *);
        void *pData;
        const char *pName;
    };
    JobListLocal(const BSFixedString &arName, unsigned char aPriority, unsigned int aNumThreads, unsigned int auiMaxJobs, unsigned int auiMaxSyncs, BSEventFlag *apEventFlag, bool abFavorSecondaryIfAvailable);
    ~JobListLocal();
    unsigned int QNumUsedThreads() const;
    bool GetSingleThreaded() const;
    void AddJob(void (*aFunction)(void *), void *apData, const char *apName);
    void InsertSyncPoint(SyncType aeSyncType);
    void Submit(JobListLocal *apWaitForJobList, bool abSingleThreaded);
    void Wait();
    void Reset();
    bool TryWait();
    bool QSubmitted() const;
    int QVersion() const;
    unsigned char GetPriority(unsigned int) const;
    const BSFixedString &QName() const;
    static unsigned int QNumJobLists();
    bool WaitForOtherJobList() const;
    int RunJobs(unsigned int auiThreadNum, ThreadJobListState &arState, bool abSingleJob);
    void ThreadSignUp(__int64 aNumThreads);
    void ThreadSignUp();
    void ThreadSignOff();
    void SetStatic(bool abTF);
    bool QStatic() const;
    bool QThreaded() const;
    bool QDone() const;
    unsigned int QNumJobs() const;
    unsigned int QNumSignals() const;
    static void Register(JobList *apJobList);
    static void Free(JobList *apJobList);
    void InitThreadState(ThreadJobListState &arState, unsigned int aJobIndexStart, unsigned int aSignalIndexStart, int aVersion);
    unsigned int QStalledCount(unsigned int aWhichSync) const;
    bool QAllowSecondary() const;
    void SetConcurrencyParameters(unsigned char aPriority, unsigned int aNumThreads);
private:
    int RunJobsInternal(unsigned int auiThreadNum, ThreadJobListState &arState, bool abSingleJob);
    static void Nop(void *);
    bool IsFlagSet(unsigned int aFlags) const;
    unsigned int GetFlag(unsigned int aFlags) const;
    void MarkFlag(unsigned int aFlags);
    void ClearFlag(unsigned int aFlags);
    void SetFlag(unsigned int aFlags, bool abMark);
    void SetThreaded(bool abTF);
    void SetDone(bool abTF);
    void SetHasSignal(bool abTF);
    bool QHasSignal() const;
    void SetTerminatorAdded(bool abTF);
    bool QTerminatorAdded() const;
    void AddTerminator();
    static const unsigned int SyncResubmitedC;
    static const unsigned int NUM_DONE_GUARDS;
    static BSNonReentrantSpinLock RegisterLock;
    static int JOB_SIGNAL;
    static int JOB_SYNCHRONIZE;
    static int JOB_LIST_DONE;
    static BSTArray<JobList *, BSTArrayHeapAllocator> JobListA;
    BSTArray<JobInstance, BSTArrayHeapAllocator> JobA;
    BSTArray<BSTAtomicValue<__int64>, BSTArrayHeapAllocator> SignalJobCountA;
    BSTArray<BSTAtomicValue<__int64>, BSTArrayHeapAllocator> SignalJobCountAStatic;
    BSTArray<BSTAtomicValue<unsigned int>, BSTArrayHeapAllocator> StalledJobCountA;
    BSFixedString Name;
    BSEventFlag ThreadSignOffEvent;
    BSTAtomicValue<__int64> lDoneGuards[4];
    BSTAtomicValue<__int64> CurrentJob;
    BSTAtomicValue<__int64> lNumThreadsSignedUp;
    BSTAtomicValue<__int64> lVersion;
    BSTAtomicValue<__int64> *lpWaitForGuard;
    BSEventFlag *pEventFlag;
    unsigned int NumSyncs;
    unsigned int LastSignalJob;
    unsigned int CurrentDoneGuard;
    unsigned int UsedThreads;
    unsigned int Flags;
    unsigned char OverallPriority;
#ifdef BETAVERSION
    ThreadTracking DeferredThreadStats;
    ThreadTracking ThreadStats;
#endif
#ifdef BETAVERSION
public:
    unsigned int GetNumExecutedJobs() const;
    unsigned int GetNumSyncs() const;
    unsigned __int64 GetSubmitTimeMicroSec() const;
    unsigned __int64 GetStartTimeMicroSec() const;
    unsigned __int64 GetFinishTimeMicroSec() const;
    unsigned __int64 GetWaitTimeMicroSec() const;
    unsigned __int64 GetTotalProcessingTimeMicroSec() const;
    unsigned __int64 GetTotalWastedTimeMicroSec() const;
    unsigned __int64 GetUnitProcessingTimeMicroSec(int aiUnit) const;
    unsigned __int64 GetUnitWastedTimeMicroSec(int aiUnit) const;
    void SetCheckSyncs(bool abTF);
    bool QCheckSyncs() const;
#endif
};

class JobThread : public BSThread {
public:
    class SubmitRingBuffer {
    public:
        struct Desc : public SubmitJobDesc {
            Desc(JobListLocal *, unsigned int, unsigned int, int, int);
            Desc(const SubmitJobDesc &arRhs, int aToConsume);
            Desc(Desc &&);
            Desc();
            BSTAtomicValue<int> ToConsume;
            BSTAtomicValue<int> ToConsumeCommit;
        };
        static unsigned __int64 RingIndex(unsigned __int64 aValue);
        Desc &BufferAt(unsigned __int64 aValue);
        const Desc &BufferAt(unsigned __int64 aValue) const;
        SubmitRingBuffer();
        ~SubmitRingBuffer();
        void AdvanceCursor();
        bool TrySubmit(const SubmitJobDesc &arDesc, int aToConsume);
        SubmitJobDesc *Next(unsigned __int64 &arLocalCursor);
        static bool TryConsume(SubmitJobDesc *apDesc);
        void CommitConsume(SubmitJobDesc *apDesc);
        static const unsigned __int64 BufferCountC;
        static const unsigned __int64 BufferCountMaskC;
        Desc BufferA[256];
        BSTAtomicValue<volatile unsigned __int64> Cursor;
        volatile unsigned __int64 Committed;
        BSTAtomicValue<unsigned __int64> Claimed;
    };
    JobThread();
    void Start(BSThread::StackSize aeStackSize, int aiCore, int aiPriority, unsigned int aThreadNum);
    static void OnSubmit(JobListLocal *apJobList);
    void OnResubmit(const ThreadJobListState &arState);
    void SetShutDown();
    bool QShutDown() const;
    static unsigned int QNumJobThreads();
    void StopThread();
    static void InitThreads(ThreadProperties *apThreadProperties, unsigned int auiNumProperties, unsigned int auiThreads);
    static void ShutDown();
    static const JobThread *QJobThread(unsigned int auiIndex);
private:
    bool QStateAvail() const;
    void RemoveFrom(unsigned int &arList, unsigned int aState);
    void PushTo(unsigned int &arList, unsigned int aState);
    unsigned int ActivateNextAvail();
    void Deactivate(unsigned int aState);
    void RunJob();
    virtual unsigned int ThreadProc();
    static const unsigned int LinkNull;
    static SubmitRingBuffer PrimaryRingBuffer;
    static BSSemaphore PrimaryNewWorkSema;
    static SubmitRingBuffer SecondaryRingBuffer;
    static BSSemaphore SecondaryNewWorkSema;
    static JobThread ThreadA[32];
    static unsigned int uiNumJobThreads;
    ThreadJobListState StateA[64];
    unsigned int LinkA[64][2];
    BSSemaphore *pSemaphore;
    SubmitRingBuffer *pRingBuffer;
    unsigned __int64 NextRingFetch;
    unsigned int NextAvailStateIndex;
    unsigned int ActiveStateList;
    unsigned int ThreadNum;
    volatile bool bShutDown;
};

}
