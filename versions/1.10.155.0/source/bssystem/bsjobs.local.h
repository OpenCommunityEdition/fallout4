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
        int count;  // 0x0
        int associativity;  // 0x4
        int lineSize;  // 0x8
        int size;  // 0xc
    };
    int processorPackageCount;  // 0x0
    int processorCoreCount;  // 0x4
    int logicalProcessorCount;  // 0x8
    int numaNodeCount;  // 0xc
    BSJobs::cpuInfo_t::cacheInfo_t cacheLevel[3];  // 0x10
};

struct ThreadJobListState {
    ThreadJobListState(int aVersion, bool abSingleThreaded);
    ThreadJobListState(bool abSingleThreaded);
    BSJobs::JobListLocal * pJobList;  // 0x0
    int Version;  // 0x8
    unsigned int SignalIndex;  // 0xc
    unsigned int LastJobIndex;  // 0x10
    unsigned int NextJobIndex;  // 0x14
    bool bSingleThreaded;  // 0x18
    unsigned char Priority;  // 0x19
};

struct SubmitJobDesc {
    SubmitJobDesc(BSJobs::JobListLocal * apJobList, unsigned int aJobIndexStart, unsigned int aSignalIndexStart, int aVersion);
    SubmitJobDesc();
    BSJobs::JobListLocal * pJobList;  // 0x0
    unsigned int JobIndexStart;  // 0x8
    unsigned int SignalIndexStart;  // 0xc
    int Version;  // 0x10
};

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
        void (*Function)(void *);  // 0x0
        void * pData;  // 0x8
        const char * pName;  // 0x10
    };
    JobListLocal(const BSFixedString & arName, unsigned char aPriority, unsigned int aNumThreads, unsigned int auiMaxJobs, unsigned int auiMaxSyncs, BSEventFlag * apEventFlag, bool abFavorSecondaryIfAvailable);
    ~JobListLocal();
    unsigned int QNumUsedThreads() const;
    bool GetSingleThreaded() const;
    void AddJob(void (*aFunction)(void *), void * apData, const char * apName);
    void InsertSyncPoint(BSJobs::SyncType aeSyncType);
    void Submit(BSJobs::JobListLocal * apWaitForJobList, bool abSingleThreaded);
    void Wait();
    void Reset();
    bool TryWait();
    bool QSubmitted() const;
    int QVersion() const;
    unsigned char GetPriority(unsigned int) const;
    const BSFixedString & QName() const;
    static unsigned int QNumJobLists();
    bool WaitForOtherJobList() const;
    int RunJobs(unsigned int auiThreadNum, BSJobs::ThreadJobListState & arState, bool abSingleJob);
    void ThreadSignUp(__int64 aNumThreads);
    void ThreadSignUp();
    void ThreadSignOff();
    void SetStatic(bool abTF);
    bool QStatic() const;
    bool QThreaded() const;
    bool QDone() const;
    unsigned int QNumJobs() const;
    unsigned int QNumSignals() const;
    static void Register(BSJobs::JobList * apJobList);
    static void Free(BSJobs::JobList * apJobList);
    void InitThreadState(BSJobs::ThreadJobListState & arState, unsigned int aJobIndexStart, unsigned int aSignalIndexStart, int aVersion);
    unsigned int QStalledCount(unsigned int aWhichSync) const;
    bool QAllowSecondary() const;
    void SetConcurrencyParameters(unsigned char aPriority, unsigned int aNumThreads);
private:
    int RunJobsInternal(unsigned int auiThreadNum, BSJobs::ThreadJobListState & arState, bool abSingleJob);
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
    static BSTArray<BSJobs::JobList *, BSTArrayHeapAllocator> JobListA;
    BSTArray<BSJobs::JobListLocal::JobInstance, BSTArrayHeapAllocator> JobA;  // 0x0
    BSTArray<BSTAtomicValue<__int64>, BSTArrayHeapAllocator> SignalJobCountA;  // 0x18
    BSTArray<BSTAtomicValue<__int64>, BSTArrayHeapAllocator> SignalJobCountAStatic;  // 0x30
    BSTArray<BSTAtomicValue<unsigned int>, BSTArrayHeapAllocator> StalledJobCountA;  // 0x48
    BSFixedString Name;  // 0x60
    BSEventFlag ThreadSignOffEvent;  // 0x68
    BSTAtomicValue<__int64> lDoneGuards[4];  // 0x70
    BSTAtomicValue<__int64> CurrentJob;  // 0x90
    BSTAtomicValue<__int64> lNumThreadsSignedUp;  // 0x98
    BSTAtomicValue<__int64> lVersion;  // 0xa0
    BSTAtomicValue<__int64> * lpWaitForGuard;  // 0xa8
    BSEventFlag * pEventFlag;  // 0xb0
    unsigned int NumSyncs;  // 0xb8
    unsigned int LastSignalJob;  // 0xbc
    unsigned int CurrentDoneGuard;  // 0xc0
    unsigned int UsedThreads;  // 0xc4
    unsigned int Flags;  // 0xc8
    unsigned char OverallPriority;  // 0xcc
};

class JobThread : public BSThread {
public:
    class SubmitRingBuffer {
    public:
        struct Desc : public BSJobs::SubmitJobDesc {
            Desc(BSJobs::JobListLocal *, unsigned int, unsigned int, int, int);
            Desc(const BSJobs::SubmitJobDesc & arRhs, int aToConsume);
            Desc(BSJobs::JobThread::SubmitRingBuffer::Desc &&);
            Desc();
            BSTAtomicValue<int> ToConsume;  // 0x18
            BSTAtomicValue<int> ToConsumeCommit;  // 0x1c
        };
        static unsigned __int64 RingIndex(unsigned __int64 aValue);
        BSJobs::JobThread::SubmitRingBuffer::Desc & BufferAt(unsigned __int64 aValue);
        const BSJobs::JobThread::SubmitRingBuffer::Desc & BufferAt(unsigned __int64 aValue) const;
        SubmitRingBuffer();
        ~SubmitRingBuffer();
        void AdvanceCursor();
        bool TrySubmit(const BSJobs::SubmitJobDesc & arDesc, int aToConsume);
        BSJobs::SubmitJobDesc * Next(unsigned __int64 & arLocalCursor);
        static bool TryConsume(BSJobs::SubmitJobDesc * apDesc);
        void CommitConsume(BSJobs::SubmitJobDesc * apDesc);
        static const unsigned __int64 BufferCountC;
        static const unsigned __int64 BufferCountMaskC;
        BSJobs::JobThread::SubmitRingBuffer::Desc BufferA[256];  // 0x0
        BSTAtomicValue<volatile unsigned __int64> Cursor;  // 0x4000
        volatile unsigned __int64 Committed;  // 0x4040
        BSTAtomicValue<unsigned __int64> Claimed;  // 0x4080
    };
    JobThread();
    void Start(BSThread::StackSize aeStackSize, int aiCore, int aiPriority, unsigned int aThreadNum);
    static void OnSubmit(BSJobs::JobListLocal * apJobList);
    void OnResubmit(const BSJobs::ThreadJobListState & arState);
    void SetShutDown();
    bool QShutDown() const;
    static unsigned int QNumJobThreads();
    void StopThread();
    static void InitThreads(BSJobs::ThreadProperties * apThreadProperties, unsigned int auiNumProperties, unsigned int auiThreads);
    static void ShutDown();
    static const BSJobs::JobThread * QJobThread(unsigned int auiIndex);
private:
    bool QStateAvail() const;
    void RemoveFrom(unsigned int & arList, unsigned int aState);
    void PushTo(unsigned int & arList, unsigned int aState);
    unsigned int ActivateNextAvail();
    void Deactivate(unsigned int aState);
    void RunJob();
    virtual unsigned int ThreadProc();
    static const unsigned int LinkNull;
    static BSJobs::JobThread::SubmitRingBuffer PrimaryRingBuffer;
    static BSSemaphore PrimaryNewWorkSema;
    static BSJobs::JobThread::SubmitRingBuffer SecondaryRingBuffer;
    static BSSemaphore SecondaryNewWorkSema;
    static BSJobs::JobThread ThreadA[32];
    static unsigned int uiNumJobThreads;
    BSJobs::ThreadJobListState StateA[64];  // 0x50
    unsigned int LinkA[64][2];  // 0x850
    BSSemaphore * pSemaphore;  // 0xa50
    BSJobs::JobThread::SubmitRingBuffer * pRingBuffer;  // 0xa58
    unsigned __int64 NextRingFetch;  // 0xa60
    unsigned int NextAvailStateIndex;  // 0xa68
    unsigned int ActiveStateList;  // 0xa6c
    unsigned int ThreadNum;  // 0xa70
    volatile bool bShutDown;  // 0xa74
};

}  // namespace BSJobs
