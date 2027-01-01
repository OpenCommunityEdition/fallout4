#pragma once
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/queue/hkqueue.h"
#include "havok/source/common/base/thread/criticalsection/hkcriticalsection.h"
#include "havok/source/common/base/types/hkbasetypes.h"

class hkExternalJobProfiler;
class hkJobQueue;
class hkSemaphore;
class hkSpuThreadPool;
struct hkContainerHeapAllocator;
struct hkJob;
struct hkJobQueueCinfo;
template <class T> class hkArrayBase;

enum hkJobType {
    HK_JOB_TYPE_DYNAMICS,
    HK_JOB_TYPE_COLLIDE,
    HK_JOB_TYPE_COLLISION_QUERY,
    HK_JOB_TYPE_RAYCAST_QUERY,
    HK_JOB_TYPE_ANIMATION_SAMPLE_AND_COMBINE,
    HK_JOB_TYPE_ANIMATION_SAMPLE_AND_BLEND,
    HK_JOB_TYPE_ANIMATION_MAPPING,
    HK_JOB_TYPE_BEHAVIOR,
    HK_JOB_TYPE_CLOTH,
    HK_JOB_TYPE_DESTRUCTION,
    HK_JOB_TYPE_UNIT_TEST,
    HK_JOB_TYPE_CHARACTER_PROXY,
    HK_JOB_TYPE_VEHICLE,
    HK_JOB_TYPE_COLLIDE_STATIC_COMPOUND,
    HK_JOB_TYPE_HAVOK_MAX,
    HK_JOB_TYPE_USER_0 = 14,
    HK_JOB_TYPE_MAX,
};

enum hkJobSpuType {
    HK_JOB_SPU_TYPE_INVALID,
    HK_JOB_SPU_TYPE_ENABLED,
    HK_JOB_SPU_TYPE_DISABLED,
};

struct hkJob {
    hkJob();
    hkJob(hkJobType, unsigned int, unsigned short, hkJobSpuType);
    unsigned char m_jobSubType;  // 0x0
    hkEnum<hkJobType, unsigned char> m_jobType;  // 0x1
    hkEnum<hkJobSpuType, unsigned char> m_jobSpuType;  // 0x2
    unsigned short m_size;  // 0x4
    short m_threadAffinity;  // 0x6
};

class hkExternalJobProfiler {
public:
    virtual ~hkExternalJobProfiler();
    virtual void onStartJob(hkJobType, unsigned int) = 0;
    virtual void onEndJob(hkJobType) = 0;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
};

struct hkJobQueueHwSetup {
    enum SpuSchedulePolicy {
        SEMAPHORE_WAIT_OR_SWITCH_ELF,
        RULE_BASED_QUIT_OR_TIMEOUT,
    };
    enum CellRules {
        PPU_CAN_TAKE_SPU_TASKS,
        PPU_CANNOT_TAKE_SPU_TASKS,
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkJobQueueHwSetup();
    hkJobQueueHwSetup::CellRules m_cellRules;  // 0x0
    hkBool m_noSpu;  // 0x4
    hkJobQueueHwSetup::SpuSchedulePolicy m_spuSchedulePolicy;  // 0x8
    int m_numCpuThreads;  // 0xc
    hkArray<hkArray<int, hkContainerHeapAllocator>, hkContainerHeapAllocator> m_threadIdsSharingCaches;  // 0x10
};

struct hkJobQueueCinfo {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkJobQueueCinfo();
    hkJobQueueHwSetup m_jobQueueHwSetup;  // 0x0
    int m_maxNumJobTypes;  // 0x20
};

class hkJobQueue {
public:
    enum WaitPolicy {
        WAIT_UNTIL_ALL_WORK_COMPLETE,
        WAIT_INDEFINITELY,
    };
    enum JobPriority {
        JOB_HIGH_PRIORITY,
        JOB_LOW_PRIORITY,
    };
    enum JobPopFuncResult {
        POP_QUEUE_ENTRY,
        DO_NOT_POP_QUEUE_ENTRY,
    };
    enum JobCreationStatus {
        JOB_CREATED,
        NO_JOB_CREATED,
    };
    enum JobStatus {
        JOB_INVALID = -1,
        GOT_NEXT_JOB,
        NO_JOBS_AVAILABLE,
        ALL_JOBS_FINISHED,
        JOBS_AVAILABLE_BUT_NOT_FOR_CURRENT_ELF,
        SPU_QUIT_ELF,
    };
    struct JobQueueEntry : public hkJob {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        JobQueueEntry();
        unsigned char m_data[240];  // 0x10
    };
    struct JobTypeSpuStats {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        JobTypeSpuStats();
        hkPadSpu<int> m_runningTasks;  // 0x0
        hkPadSpu<int> m_waitingTasks;  // 0x4
        hkPadSpu<int> m_timeSinceLastTask;  // 0x8
    };
    struct DynamicData {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        short m_numActiveJobs[15];  // 0x0
        int m_masterThreadFinishingFlags;  // 0x20
        hkJobQueue::WaitPolicy m_waitPolicy;  // 0x24
        hkBool m_outOfMemory;  // 0x28
        unsigned short m_numThreadsWaiting[5];  // 0x2a
        hkQueue<hkJobQueue::JobQueueEntry> m_jobQueue[20];  // 0x38
    };
    enum WaitStatus {
        WAIT_FOR_NEXT_JOB,
        DO_NOT_WAIT_FOR_NEXT_JOB,
    };
    struct JobQueueEntryInput {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hkPadSpu<unsigned int> m_jobPriority;  // 0x0
        hkJobQueue::JobQueueEntry m_job;  // 0x10
    };
    struct hkJobHandlerFuncs {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        void initProcessJobFuncs(hkJobQueue::JobStatus (**)(hkJobQueue &, hkJobQueue::JobQueueEntry &), int);
        void registerProcessJobFunc(unsigned char, hkJobQueue::JobStatus (*)(hkJobQueue &, hkJobQueue::JobQueueEntry &));
        hkJobQueue::JobStatus (** m_processJobFuncs)(hkJobQueue &, hkJobQueue::JobQueueEntry &);  // 0x0
        int m_numProcessJobFuncs;  // 0x8
        hkJobQueue::JobPopFuncResult (*m_popJobFunc)(hkJobQueue &, hkJobQueue::DynamicData *, hkJobQueue::JobQueueEntry &, hkJobQueue::JobQueueEntry &);  // 0x10
        hkJobQueue::JobCreationStatus (*m_finishJobFunc)(hkJobQueue &, hkJobQueue::DynamicData *, const hkJobQueue::JobQueueEntry &, hkJobQueue::JobQueueEntryInput &);  // 0x18
    };
    enum FinishJobFlag {
        FINISH_FLAG_NORMAL,
        FINISH_FLAG_JUST_CALL_FINISH_CALLBACK,
    };
    struct CustomJobType {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hkJobType m_jobType;  // 0x0
        unsigned char m_jobSubType;  // 0x4
        unsigned char m_queueId;  // 0x5
    };
    struct CustomJobTypeSetup {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hkJobType m_jobType;  // 0x0
        unsigned char m_jobSubType;  // 0x4
        int m_threadId;  // 0x8
    };
    typedef int QueueIndex;
    typedef hkQueue<hkJobQueue::JobQueueEntry> Queue;
    typedef hkJobQueue::JobPopFuncResult (*JobPopFunc)(hkJobQueue &, hkJobQueue::DynamicData *, hkJobQueue::JobQueueEntry &, hkJobQueue::JobQueueEntry &);
    typedef hkJobQueue::JobCreationStatus (*FinishJobFunc)(hkJobQueue &, hkJobQueue::DynamicData *, const hkJobQueue::JobQueueEntry &, hkJobQueue::JobQueueEntryInput &);
    typedef hkJobQueue::JobStatus (*ProcessJobFunc)(hkJobQueue &, hkJobQueue::JobQueueEntry &);
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkJobQueue::JobStatus findJobInternal(int, hkJobQueue::DynamicData *, hkJobQueue::WaitStatus, hkJobQueue::JobQueueEntry &);
    void getFinishingFlags(hkJobQueue::DynamicData *, bool &, bool &);
    hkJobQueue(const hkJobQueueCinfo &);
    ~hkJobQueue();
    void registerJobWithCpuThread(hkJobType, unsigned char, int);
    void addJobBatch(const hkArrayBase<hkJob *> &, hkJobQueue::JobPriority);
    void updateJobQueryRules();
    void setWaitPolicy(hkJobQueue::WaitPolicy);
    hkJobQueue::WaitPolicy getWaitPolicy();
    int getMasterThreadFinishingFlags();
    void setMasterThreadFinishingFlags(int);
    void setQueueCapacityForJobType(hkJobType, int);
    void setQueueCapacityForCpuCache(int);
    hkJobQueue::JobStatus processAllJobs(bool);
    void spawnSpuTasks(hkJobQueue::DynamicData *);
    void * getNextElfToLoad();
    void registerJobHandler(hkJobType, hkJobQueue::hkJobHandlerFuncs);
    void addJob(hkJobQueue::JobQueueEntry &, hkJobQueue::JobPriority);
    void addJob(hkJob &, hkJobQueue::JobPriority);
    void addJobQueueLocked(hkJobQueue::DynamicData *, const hkJobQueue::JobQueueEntry &, hkJobQueue::JobPriority);
    hkJobQueue::JobStatus getNextJob(hkJobQueue::JobQueueEntry &, hkJobQueue::WaitStatus);
    void finishJob(const hkJobQueue::JobQueueEntry *, hkJobQueue::FinishJobFlag);
    hkJobQueue::JobStatus finishJobAndGetNextJob(const hkJobQueue::JobQueueEntry *, hkJobQueue::JobQueueEntry &, hkJobQueue::WaitStatus);
    hkJobQueue::JobStatus finishAddAndGetNextJob(hkJobType, hkJobQueue::JobPriority, hkJobQueue::JobQueueEntry &, hkJobQueue::WaitStatus);
    void setNumRunningSpus(int);
    hkJobQueueHwSetup::SpuSchedulePolicy setSpuSchedulingPolicy(hkJobQueueHwSetup::SpuSchedulePolicy);
    void setExternalProfiler(hkExternalJobProfiler *);
    void releaseOneWaitingThread(hkJobQueue::DynamicData *);
    void checkQueueAndReleaseOneWaitingThread(int, hkJobQueue::DynamicData *);
    void releaseWaitingThreads(hkJobQueue::DynamicData *);
    int findNextJob(hkJobQueue::JobQueueEntry &, hkJobQueue::DynamicData *);
    int getQueueIndexForJob(const hkJob &);
    hkBool allQueuesEmpty(hkJobQueue::DynamicData *);
    hkJobQueue::DynamicData * lockQueue(char *);
    void unlockQueue(hkJobQueue::DynamicData *);
    int getSemaphoreIndex(int);
    hkCriticalSection m_criticalSection;  // 0x0
    hkJobQueue::DynamicData * m_data;  // 0x28
    hkJobQueue::JobPopFuncResult (*m_popJobFunc)(hkJobQueue &, hkJobQueue::DynamicData *, hkJobQueue::JobQueueEntry &, hkJobQueue::JobQueueEntry &);  // 0x30
    hkJobQueue::JobCreationStatus (*m_finishJobFunc)(hkJobQueue &, hkJobQueue::DynamicData *, const hkJobQueue::JobQueueEntry &, hkJobQueue::JobQueueEntryInput &);  // 0x38
    const int m_numJobTypes;  // 0x40
    int m_cpuCacheQueuesBegin;  // 0x44
    int m_cpuCustomQueuesBegin;  // 0x48
    int m_cpuTypesQueuesBegin;  // 0x4c
    int m_numJobQueues;  // 0x50
    hkJobQueue::CustomJobType m_customJobs[2];  // 0x54
    int m_numCustomJobs;  // 0x64
    int m_cpuSemaphoreBegin;  // 0x68
    int m_directMapSemaphoreEnd;  // 0x6c
    int m_masterThreadQueue;  // 0x70
    hkJobQueueHwSetup m_hwSetup;  // 0x78
    hkBool m_queryRulesAreUpdated;  // 0x98
    hkSemaphore * m_queueSemaphores[5];  // 0xa0
    int m_numQueueSemaphores;  // 0xc8
    signed char m_nextQueueToGet[5][22];  // 0xcc
    signed char m_cpuThreadIndexToSemaphoreIndex[12];  // 0x13a
    hkJobQueue::hkJobHandlerFuncs m_jobFuncs[15];  // 0x148
    hkSpuThreadPool * m_threadPool;  // 0x328
    hkArray<hkJobQueue::CustomJobTypeSetup, hkContainerHeapAllocator> m_customJobSetup;  // 0x330
    hkExternalJobProfiler * m_externalJobProfiler;  // 0x340
};
