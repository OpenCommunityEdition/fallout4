#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/queue/hkqueue.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/thread/criticalsection/hkcriticalsection.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkJobQueue;
class hkSemaphore;
class hkSpuThreadPool;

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

struct __declspec(align(16)) hkJob {
    hkJob() {}
    hkJob(hkJobType type, unsigned int subType, unsigned short size, hkJobSpuType spuType);
    unsigned char m_jobSubType;
    hkEnum<hkJobType, unsigned char> m_jobType;
    hkEnum<hkJobSpuType, unsigned char> m_jobSpuType;
    unsigned short m_size;
    short m_threadAffinity;
};

class hkExternalJobProfiler {
public:
    virtual ~hkExternalJobProfiler();
    virtual void onStartJob(hkJobType, unsigned int) = 0;
    virtual void onEndJob(hkJobType) = 0;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkExternalJobProfiler);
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
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkJobQueueHwSetup);
    hkJobQueueHwSetup();
    CellRules m_cellRules;
    hkBool m_noSpu;
    SpuSchedulePolicy m_spuSchedulePolicy;
    int m_numCpuThreads;
    hkArray<hkArray<int, hkContainerHeapAllocator>, hkContainerHeapAllocator> m_threadIdsSharingCaches;
};

struct hkJobQueueCinfo {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkJobQueueCinfo);
    hkJobQueueCinfo() : m_maxNumJobTypes(HK_JOB_TYPE_MAX) {}
    hkJobQueueHwSetup m_jobQueueHwSetup;
    int m_maxNumJobTypes;
};

class __declspec(align(16)) hkJobQueue {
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
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(JobQueueEntry);
        JobQueueEntry() {}
        unsigned char m_data[240];
    };
    struct JobTypeSpuStats {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(JobTypeSpuStats);
        JobTypeSpuStats();
        hkPadSpu<int> m_runningTasks;
        hkPadSpu<int> m_waitingTasks;
        hkPadSpu<int> m_timeSinceLastTask;
    };
    struct __declspec(align(16)) DynamicData {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(DynamicData);
        short m_numActiveJobs[15];
        int m_masterThreadFinishingFlags;
        WaitPolicy m_waitPolicy;
        hkBool m_outOfMemory;
        unsigned short m_numThreadsWaiting[5];
        hkQueue<JobQueueEntry> m_jobQueue[20];
    };
    enum WaitStatus {
        WAIT_FOR_NEXT_JOB,
        DO_NOT_WAIT_FOR_NEXT_JOB,
    };
    struct JobQueueEntryInput {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(JobQueueEntryInput);
        hkPadSpu<unsigned int> m_jobPriority;
        JobQueueEntry m_job;
    };
    struct hkJobHandlerFuncs {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkJobHandlerFuncs);

        void initProcessJobFuncs(JobStatus (**processJobFuncs)(hkJobQueue &, JobQueueEntry &), int numProcessJobFuncs) {
            m_processJobFuncs = processJobFuncs;
            m_numProcessJobFuncs = numProcessJobFuncs;
        }

        void registerProcessJobFunc(unsigned char jobSubType, JobStatus (*processJobFunc)(hkJobQueue &, JobQueueEntry &)) {
            m_processJobFuncs[jobSubType] = processJobFunc;
        }

        JobStatus (**m_processJobFuncs)(hkJobQueue &, JobQueueEntry &);
        int m_numProcessJobFuncs;
        JobPopFuncResult (*m_popJobFunc)(hkJobQueue &, DynamicData *, JobQueueEntry &, JobQueueEntry &);
        JobCreationStatus (*m_finishJobFunc)(hkJobQueue &, DynamicData *, const JobQueueEntry &, JobQueueEntryInput &);
    };
    enum FinishJobFlag {
        FINISH_FLAG_NORMAL,
        FINISH_FLAG_JUST_CALL_FINISH_CALLBACK,
    };
    struct CustomJobType {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(CustomJobType);
        hkJobType m_jobType;
        unsigned char m_jobSubType;
        unsigned char m_queueId;
    };
    struct CustomJobTypeSetup {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(CustomJobTypeSetup);
        hkJobType m_jobType;
        unsigned char m_jobSubType;
        int m_threadId;
    };
    typedef int QueueIndex;
    typedef hkQueue<JobQueueEntry> Queue;
    typedef JobPopFuncResult (*JobPopFunc)(hkJobQueue &, DynamicData *, JobQueueEntry &, JobQueueEntry &);
    typedef JobCreationStatus (*FinishJobFunc)(hkJobQueue &, DynamicData *, const JobQueueEntry &, JobQueueEntryInput &);
    typedef JobStatus (*ProcessJobFunc)(hkJobQueue &, JobQueueEntry &);
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkJobQueue);
    JobStatus findJobInternal(int, DynamicData *, WaitStatus, JobQueueEntry &);
    void getFinishingFlags(DynamicData *, bool &, bool &);
    hkJobQueue(const hkJobQueueCinfo &);
    ~hkJobQueue();
    void registerJobWithCpuThread(hkJobType, unsigned char, int);
    void addJobBatch(const hkArrayBase<hkJob *> &, JobPriority);
    void updateJobQueryRules();
    void setWaitPolicy(WaitPolicy);
    WaitPolicy getWaitPolicy();
    int getMasterThreadFinishingFlags();
    void setMasterThreadFinishingFlags(int);
    void setQueueCapacityForJobType(hkJobType, int);
    void setQueueCapacityForCpuCache(int);
    JobStatus processAllJobs(bool);
    void spawnSpuTasks(DynamicData *);
    void *getNextElfToLoad();
    void registerJobHandler(hkJobType, hkJobHandlerFuncs);
    void addJob(JobQueueEntry &, JobPriority);
    void addJob(hkJob &, JobPriority);
    void addJobQueueLocked(DynamicData *, const JobQueueEntry &, JobPriority);
    JobStatus getNextJob(JobQueueEntry &, WaitStatus);
    void finishJob(const JobQueueEntry *, FinishJobFlag);
    JobStatus finishJobAndGetNextJob(const JobQueueEntry *, JobQueueEntry &, WaitStatus);
    JobStatus finishAddAndGetNextJob(hkJobType, JobPriority, JobQueueEntry &, WaitStatus);
    void setNumRunningSpus(int);
    hkJobQueueHwSetup::SpuSchedulePolicy setSpuSchedulingPolicy(hkJobQueueHwSetup::SpuSchedulePolicy);
    void setExternalProfiler(hkExternalJobProfiler *);
    void releaseOneWaitingThread(DynamicData *);
    void checkQueueAndReleaseOneWaitingThread(int, DynamicData *);
    void releaseWaitingThreads(DynamicData *);
    int findNextJob(JobQueueEntry &, DynamicData *);
    int getQueueIndexForJob(const hkJob &);
    hkBool allQueuesEmpty(DynamicData *);
    DynamicData *lockQueue(char *);
    void unlockQueue(DynamicData *);
    int getSemaphoreIndex(int);
    hkCriticalSection m_criticalSection;
    DynamicData *m_data;
    JobPopFuncResult (*m_popJobFunc)(hkJobQueue &, DynamicData *, JobQueueEntry &, JobQueueEntry &);
    JobCreationStatus (*m_finishJobFunc)(hkJobQueue &, DynamicData *, const JobQueueEntry &, JobQueueEntryInput &);
    const int m_numJobTypes;
    int m_cpuCacheQueuesBegin;
    int m_cpuCustomQueuesBegin;
    int m_cpuTypesQueuesBegin;
    int m_numJobQueues;
    CustomJobType m_customJobs[2];
    int m_numCustomJobs;
    int m_cpuSemaphoreBegin;
    int m_directMapSemaphoreEnd;
    int m_masterThreadQueue;
    hkJobQueueHwSetup m_hwSetup;
    hkBool m_queryRulesAreUpdated;
    hkSemaphore *m_queueSemaphores[5];
    int m_numQueueSemaphores;
    signed char m_nextQueueToGet[5][22];
    signed char m_cpuThreadIndexToSemaphoreIndex[12];
    hkJobHandlerFuncs m_jobFuncs[15];
    hkSpuThreadPool *m_threadPool;
    hkArray<CustomJobTypeSetup, hkContainerHeapAllocator> m_customJobSetup;
    hkExternalJobProfiler *m_externalJobProfiler;
};

#include "havok/common/base/thread/jobqueue/hkjobqueue.inl"
