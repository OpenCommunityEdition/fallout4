#include "f4_common.h"
#include <windows.h>
#include <cstdint>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x1418eef10
// hkJobQueueHwSetup::hkJobQueueHwSetup   hkjobqueue.cpp:71
namespace f4m_1418eef20 {
struct hkHardwareInfo_145b07260
{
    char pad00[0x10];
    int m_numThreads;   // 0x10
};

extern hkHardwareInfo_145b07260* hkSingleton_s_instance;

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = (char)b; }
    hkBool& operator=(bool e) { m_bool = (char)e; return *this; }
    char m_bool;
};

template <class T>
struct hkArray
{
    hkArray() throw() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkJobQueueHwSetup
{
    enum CellRules { THREAD_TO_PPU = 1 };
    enum SpuSchedulePolicy { SCHEDULE_NORMAL = 0 };

    hkJobQueueHwSetup() throw();

    CellRules m_cellRules;                         // 0x00
    hkBool m_noSpu;                                  // 0x04
    SpuSchedulePolicy m_spuSchedulePolicy;         // 0x08
    int m_numCpuThreads;                           // 0x0c
    hkArray<hkArray<int> > m_threadIdsSharingCaches;   // 0x10
};

// src: PC_PDB_2019 0x1418eef20
hkJobQueueHwSetup::hkJobQueueHwSetup() throw()
{
    m_cellRules = THREAD_TO_PPU;
    m_numCpuThreads = hkSingleton_s_instance->m_numThreads;
    m_spuSchedulePolicy = SCHEDULE_NORMAL;
    m_noSpu = true;
}
}   // namespace f4m_1418eef20

// @f4 0x1418f0000
// hkJobQueue::getNextJob   hkjobqueue.cpp:718
namespace f4m_1418f0010 {
void hkJobQueue_finishJobAndGetNextJob(void*, int, void*, int);

void hkJobQueue_getNextJob(void* apArg1, void* apArg2, int apArg3)
{
    hkJobQueue_finishJobAndGetNextJob(apArg1, 0, apArg2, apArg3);
}
}   // namespace f4m_1418f0010

// @f4 0x1418f0180
// hkJobQueue::finishJobAndGetNextJob   hkjobqueue.cpp:1309
namespace f4m_1418f0190 {
// src: Havok (hkMonitorStream, the fields the timer macros use)
class hkMonitorStream
{
public:
    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : public Command
    {
        void setTime() { m_time0 = (hkUint32)__rdtsc(); }

        hkUint32 m_time0;
    };

    char* m_start;              // 00
    char* m_end;                // 08
    char* m_capacity;           // 10
    char* m_capacityMinus16;    // 18
};

// hkMonitorStream::m_instance: the thread's monitor stream
extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream_m_instance;

extern const char DAT_142c630d0[];   // "Et": the timer-end command

enum hkJobType
{
    HK_JOB_TYPE_MAX = 28
};

// src: Havok (hkJob)
struct hkJob
{
    hkUint8 m_jobSubType;    // 00
    hkUint8 m_jobType;       // 01
    hkUint16 m_size;         // 02
};

// src: Havok (hkQueue)
template <class T>
class hkQueue
{
public:
    void enqueue(const T& element);
    void enqueueInFront(const T& element);

    T* m_data;
    int m_capacity;
    int m_head;
    int m_tail;
    int m_elementsInUse;
};

// src: Windows SDK (winnt.h RTL_CRITICAL_SECTION)
typedef struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned __int64 SpinCount;
} CRITICAL_SECTION;

// src: Havok (hkCriticalSection, Win32 build)
class hkCriticalSection
{
public:
    CRITICAL_SECTION m_section;   // 00
};

// src: PC_PDB_2019 (hkJobQueue, the members this function needs)
class hkJobQueue
{
public:
    enum JobStatus
    {
        JOB_INVALID = -1
    };

    enum JobPriority
    {
        JOB_HIGH_PRIORITY,
        JOB_LOW_PRIORITY
    };

    enum WaitStatus
    {
        WAIT_FOR_NEXT_JOB,
        DO_NOT_WAIT_FOR_NEXT_JOB
    };

    enum JobCreationStatus
    {
        JOB_CREATED,
        NO_JOB_CREATED
    };

    struct JobQueueEntry : public hkJob
    {
        __declspec(align(16)) unsigned char m_data[240];   // 10
    };

    struct JobQueueEntryInput
    {
        JobPriority m_jobPriority;   // 00
        JobQueueEntry m_job;         // 10
    };

    struct DynamicData
    {
        short m_numActiveJobs[HK_JOB_TYPE_MAX];   // 00
        hkQueue<JobQueueEntry> m_jobQueue[20];     // 38
    };

    typedef JobCreationStatus (*FinishJobFunc)(hkJobQueue& queue, DynamicData* data, const JobQueueEntry& jobIn,
                                               JobQueueEntryInput& newJobCreated);
    typedef JobStatus (*PopJobFunc)(hkJobQueue& queue, DynamicData* data, JobQueueEntry& jobIn, JobQueueEntry& jobOut);

    DynamicData* lockQueue(char* dynamicDataStorage);
    int getQueueIndexForJob(const hkJob& job);
    JobStatus findJobInternal(int queueIndexOfNewJob, DynamicData* data, WaitStatus waitStatus, JobQueueEntry& jobOut);

    JobStatus finishJobAndGetNextJob(const JobQueueEntry* oldJob, JobQueueEntry& jobOut, WaitStatus waitStatus);

    hkCriticalSection m_criticalSection;   // 00
    DynamicData* m_data;                   // 28
    PopJobFunc m_popJobFunc;               // 30
    FinishJobFunc m_finishJobFunc;         // 38
};

// src: PC_PDB_2019 0x1418f0190 (Havok/Common/Base/Thread/JobQueue/hkJobQueue.cpp)
// Finishes the old job (queueing any job it creates) and fetches the next job to run.
hkJobQueue::JobStatus hkJobQueue::finishJobAndGetNextJob(const JobQueueEntry* oldJob, JobQueueEntry& jobOut,
                                                         WaitStatus waitStatus)
{
    hkMonitorStream* mStream = hkMonitorStream_m_instance.getData();
    if (mStream->m_end < mStream->m_capacityMinus16)
    {
        hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream->m_end);
        h->m_commandAndMonitor = "TtGetNextJob";
        h->setTime();
        mStream->m_end = reinterpret_cast<char*>(h + 1);
    }

    __declspec(align(16)) char dynamicDataStorage[0x220];
    while (1)
    {
        DynamicData* data = lockQueue(dynamicDataStorage);
        int queueIndexOfNewJob = -1;
        if (oldJob)
        {
            JobQueueEntryInput createdJob;
            JobCreationStatus status = m_finishJobFunc(*this, data, *oldJob, createdJob);
            if (status == JOB_CREATED)
            {
                queueIndexOfNewJob = getQueueIndexForJob(createdJob.m_job);
                hkQueue<JobQueueEntry>& queue = data->m_jobQueue[queueIndexOfNewJob];
                if (createdJob.m_jobPriority == JOB_HIGH_PRIORITY)
                    queue.enqueueInFront(createdJob.m_job);
                else
                    queue.enqueue(createdJob.m_job);
            }
            data->m_numActiveJobs[oldJob->m_jobType]--;
            oldJob = 0;
        }
        JobStatus result = findJobInternal(queueIndexOfNewJob, data, waitStatus, jobOut);
        if (result != JOB_INVALID)
        {
            if (mStream->m_end < mStream->m_capacityMinus16)
            {
                hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream->m_end);
                h->m_commandAndMonitor = DAT_142c630d0;
                h->setTime();
                mStream->m_end = reinterpret_cast<char*>(h + 1);
            }
            return result;
        }
    }
}
}   // namespace f4m_1418f0190

// @f4 0x1418f02e0
// hkJobQueue::finishAddAndGetNextJob   hkjobqueue.cpp:1424
namespace f4m_1418f02f0 {
// src: Havok (hkMonitorStream, the fields the timer macros use)
class hkMonitorStream
{
public:
    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : public Command
    {
        void setTime() { m_time0 = (hkUint32)__rdtsc(); }

        hkUint32 m_time0;
    };

    char* m_start;              // 00
    char* m_end;                // 08
    char* m_capacity;           // 10
    char* m_capacityMinus16;    // 18
};

// hkMonitorStream::m_instance: the thread's monitor stream
extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream_m_instance;

extern const char DAT_142c630d0[];   // "Et": the timer-end command

enum hkJobType
{
    HK_JOB_TYPE_MAX = 28
};

// src: Havok (hkJob)
struct hkJob
{
    unsigned short m_jobSubType;
    unsigned char m_jobType;
};

// src: Havok (hkQueue)
template <class T>
class hkQueue
{
public:
    void enqueue(const T& element);
    void enqueueInFront(const T& element);

    T* m_data;
    int m_capacity;
    int m_head;
    int m_tail;
    int m_elementsInUse;
};

// src: PC_PDB_2019 (hkJobQueue, the members this function needs)
class hkJobQueue
{
public:
    enum JobStatus
    {
        JOB_INVALID = -1
    };

    enum JobPriority
    {
        JOB_HIGH_PRIORITY,
        JOB_LOW_PRIORITY
    };

    enum WaitStatus
    {
        WAIT_FOR_NEXT_JOB,
        DO_NOT_WAIT_FOR_NEXT_JOB
    };

    struct JobQueueEntry : public hkJob
    {
        unsigned char m_data[240];
    };

    struct DynamicData
    {
        short m_numActiveJobs[HK_JOB_TYPE_MAX];   // 00
        hkQueue<JobQueueEntry> m_jobQueue[20];             // 38
    };

    DynamicData* lockQueue(char* dynamicDataStorage);
    int getQueueIndexForJob(const hkJob& job);
    JobStatus findJobInternal(int queueIndexOfNewJob, DynamicData* data, WaitStatus waitStatus, JobQueueEntry& jobOut);

    JobStatus finishAddAndGetNextJob(hkJobType oldJobType, JobPriority priority, JobQueueEntry& jobInOut,
                                     WaitStatus waitStatus);
};

// src: PC_PDB_2019 0x1418f02f0 (Havok/Common/Base/Thread/JobQueue/hkJobQueue.cpp)
// Puts the job back on its queue (it was split or continued) and fetches the next job to run.
hkJobQueue::JobStatus hkJobQueue::finishAddAndGetNextJob(hkJobType oldJobType, JobPriority priority,
                                                         JobQueueEntry& jobInOut, WaitStatus waitStatus)
{
    hkMonitorStream* mStream = hkMonitorStream_m_instance.getData();
    if (mStream->m_end < mStream->m_capacityMinus16)
    {
        hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream->m_end);
        h->m_commandAndMonitor = "TtGetNextJob";
        h->setTime();
        mStream->m_end = reinterpret_cast<char*>(h + 1);
    }

    __declspec(align(16)) char dynamicDataStorage[0x220];
    bool jobNeedsAdding = true;
    while (1)
    {
        DynamicData* data = lockQueue(dynamicDataStorage);
        int queueIndex = -1;
        if (jobNeedsAdding)
        {
            data->m_numActiveJobs[oldJobType]--;
            queueIndex = getQueueIndexForJob(jobInOut);
            hkQueue<JobQueueEntry>& queue = data->m_jobQueue[queueIndex];
            if (priority == JOB_HIGH_PRIORITY)
                queue.enqueueInFront(jobInOut);
            else
                queue.enqueue(jobInOut);
            jobNeedsAdding = false;
        }
        JobStatus result = findJobInternal(queueIndex, data, waitStatus, jobInOut);
        if (result != JOB_INVALID)
        {
            if (mStream->m_end < mStream->m_capacityMinus16)
            {
                hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream->m_end);
                h->m_commandAndMonitor = DAT_142c630d0;
                h->setTime();
                mStream->m_end = reinterpret_cast<char*>(h + 1);
            }
            return result;
        }
    }
}
}   // namespace f4m_1418f02f0

// @f4 0x1418f0460
// hkJobQueue::releaseOneWaitingThread   hkjobqueue.cpp:723
namespace f4m_1418f0470 {
class hkSemaphore;
void hkSemaphore_release(hkSemaphore* semaphore, int count);   // hkSemaphore::release

struct hkJobQueueEntryQueue
{
    char pad00[0x14];
    int m_numElements;                  // 0x14
    bool isEmpty() const { return m_numElements == 0; }
};

class hkJobQueue
{
public:
    struct DynamicData
    {
        char pad00[0x2a];
        unsigned short m_numThreadsWaiting[7];      // 0x2a
        hkJobQueueEntryQueue m_jobQueue[20];        // 0x38
    };

    void releaseOneWaitingThread(DynamicData* data);

    char pad00[0x50];
    int m_numJobQueues;                 // 0x50
    char pad54[0x68 - 0x54];
    int m_cpuSemaphoreBegin;            // 0x68
    int m_directMapSemaphoreEnd;        // 0x6c
    char pad70[0xa0 - 0x70];
    hkSemaphore* m_queueSemaphores[5];  // 0xa0
    int m_numQueueSemaphores;           // 0xc8
};

// src: PC_PDB_2019 0x1418f0470
void hkJobQueue::releaseOneWaitingThread(DynamicData* data)
{
    int i = m_cpuSemaphoreBegin;
    bool jobsAvailable = false;

    for (; i < m_directMapSemaphoreEnd; ++i)
    {
        if (!data->m_jobQueue[i].isEmpty())
        {
            jobsAvailable = true;
            if (data->m_numThreadsWaiting[i])
                goto release;
        }
    }
    for (; i < m_numJobQueues; ++i)
    {
        if (!data->m_jobQueue[i].isEmpty())
        {
            jobsAvailable = true;
            break;
        }
    }
    if (!jobsAvailable)
        return;

    for (i = m_cpuSemaphoreBegin; i < m_numQueueSemaphores; ++i)
    {
        if (data->m_numThreadsWaiting[i])
            goto release;
    }
    return;

release:
    data->m_numThreadsWaiting[i]--;
    hkSemaphore_release(m_queueSemaphores[i], 1);
}
}   // namespace f4m_1418f0470

// @f4 0x1418f0570
// hkJobQueue::checkQueueAndReleaseOneWaitingThread   hkjobqueue.cpp:802
namespace f4m_1418f0580 {
extern void hkSemaphore_release(uint64_t, uint64_t);
extern void hkJobQueue_releaseOneWaitingThread(uint64_t, uint64_t);

void hkJobQueue_checkQueueAndReleaseOneWaitingThread(int64_t argument1,int argument2,int64_t argument3)
{
  int64_t value1;
  short value2;

  if (argument2 < *(int *)(argument1 + 200)) {
    value1 = argument3 + (int64_t)argument2 * 2;
    value2 = *(short *)(value1 + 0x2a);
    if (value2 != 0) {
      *(short *)(value1 + 0x2a) = value2 + -1;
      hkSemaphore_release((uint64_t)(*(uint64_t *)(argument1 + 0xa0 + (int64_t)argument2 * 8)), (uint64_t)(1));
      return;
    }
  }
  hkJobQueue_releaseOneWaitingThread((uint64_t)(argument1), (uint64_t)(argument3));
  return;
}
}   // namespace f4m_1418f0580

// @f4 0x1418f05b0
// hkJobQueue::releaseWaitingThreads   hkjobqueue.cpp:1467
namespace f4m_1418f05c0 {
extern "C" void hkSemaphore_release(void*, int);

class hkJobQueue
{
public:
    struct DynamicData
    {
        char pad00[42];
        uint16_t m_numThreadsWaiting[10];
    };

    void releaseWaitingThreads(DynamicData* data);

private:
    char pad00[160];
    void* m_queueSemaphores[40];
    int m_numQueueSemaphores;
    char pad0cc[276];
};

// src: PC_PDB_2019 0x1418f05c0
void hkJobQueue::releaseWaitingThreads(DynamicData* data)
{
    int index = 0;
    if (*(int*)((uint8_t*)this + 0xc8) <= 0)
        return;

    uint16_t* counts = data->m_numThreadsWaiting;
    void** semaphores = m_queueSemaphores;
    do
    {
        int count = *counts;
        *counts = 0;
        if (count > 0)
        {
            do
            {
                hkSemaphore_release(*semaphores, 1);
                --count;
            } while (count > 0);
        }
        ++index;
        ++counts;
        ++semaphores;
    } while (index < *(int*)((uint8_t*)this + 0xc8));
}
}   // namespace f4m_1418f05c0

// @f4 0x1418f0650
// hkJobQueue::getQueueIndexForJob   hkjobqueue.cpp:644
namespace f4m_1418f0660 {
struct LookupTable_1418f0660 {
    uint8_t unk00[0x4c];
    int32_t base;          
    uint8_t unk50[0x08];
    uint8_t entries[0x0c]; 
    int32_t count;         
};

int32_t hkJobQueue_getQueueIndexForJob(LookupTable_1418f0660* table, const uint8_t* key)
{
    int64_t count = table->count;
    int32_t index = 0;
    int64_t i = 0;
    if (count > 0) {
        uint8_t* entry = table->entries;
        uint8_t key1 = key[1];
        do {
            if (key1 == entry[-4] && key[0] == entry[0])
                return table->entries[index * 8 + 1];
            ++i;
            ++index;
            entry += 8;
        } while (i < count);
    }
    return key[1] + table->base;
}
}   // namespace f4m_1418f0660

// @f4 0x1418f06b0
// hkJobQueue::lockQueue   hkjobqueue.cpp:682
namespace f4m_1418f06c0 {
// src: PC_PDB_2019 0x1418f06c0
extern "C" __declspec(dllimport) void EnterCriticalSection(void*);
void* hkJobQueue_lockQueue(void* self) {
    EnterCriticalSection(self);
    return *(void**)((char*)self + 0x28);
}
}   // namespace f4m_1418f06c0

// @f4 0x1418f06d0
// hkJobQueue::unlockQueue   hkjobqueue.cpp:702
namespace f4m_1418f06e0 {
extern void (*imp_LeaveCriticalSection)(void);

void hkJobQueue_unlockQueue(void)
{
    imp_LeaveCriticalSection();
    return;
}
}   // namespace f4m_1418f06e0

// @f4 0x1418f06e0
// defaultPopDispatchFunc   hkjobqueue.cpp:84
namespace f4m_1418f06f0 {
// addr: 0x1418f06f0
// src: reasoned from table dispatch on the job type byte; handler entries are 32 bytes

enum JobPopFuncResult_1418f06f0 { POP_OK_1418f06f0 = 0 };
enum JobType_1418f06f0 { JOB_TYPE_MAX_1418f06f0 = 256 };

class JobQueue_1418f06f0;
struct DynamicData_1418f06f0;

struct JobQueueEntry_1418f06f0
{
    unsigned char m_jobSubType;
    unsigned char m_jobType;
};

typedef JobPopFuncResult_1418f06f0 (*PopJobFunc_1418f06f0)(JobQueue_1418f06f0&, DynamicData_1418f06f0*,
                                                          JobQueueEntry_1418f06f0&, JobQueueEntry_1418f06f0&);

struct JobTypeFuncs_1418f06f0
{
    PopJobFunc_1418f06f0 m_popJobFunc;
    void* m_other[3];
};

class JobQueue_1418f06f0
{
public:
    unsigned char m_prefix[0x158];
    JobTypeFuncs_1418f06f0 m_jobFuncs[JOB_TYPE_MAX_1418f06f0];
};

JobPopFuncResult_1418f06f0 defaultPopDispatchFunc_f(JobQueue_1418f06f0& queue, DynamicData_1418f06f0* data,
                                         JobQueueEntry_1418f06f0& jobIn, JobQueueEntry_1418f06f0& jobOut)
{
    JobType_1418f06f0 type = (JobType_1418f06f0)jobIn.m_jobType;
    return queue.m_jobFuncs[type].m_popJobFunc(queue, data, jobIn, jobOut);
}
}   // namespace f4m_1418f06f0

// @f4 0x1418f0700
// defaultFinishDispatchFunc   hkjobqueue.cpp:89
namespace f4m_1418f0710 {
// addr: 0x1418f0710
// src: REASONED (no name in the shared symbol map; table dispatch on the entry's sub type)

struct JobQueue_1418f0710;
struct DynamicData_1418f0710;
struct JobQueueEntryInput_1418f0710;

struct JobQueueEntry_1418f0710
{
    unsigned char m_jobType;      // 0x00
    unsigned char m_jobSubType;   // 0x01
};

typedef int (*FinishJobFunc_1418f0710)(JobQueue_1418f0710& queue, DynamicData_1418f0710* data,
                                       const JobQueueEntry_1418f0710& jobIn,
                                       JobQueueEntryInput_1418f0710* newJobCreatedOut,
                                       void* userData);

// One 32-byte handler record per job sub type.
struct JobHandlerSlot_1418f0710
{
    FinishJobFunc_1418f0710 m_finishJobFunc;   // 0x00
    void* m_reserved[3];                       // 0x08
};

struct JobQueue_1418f0710
{
    JobHandlerSlot_1418f0710 m_slots[32];   // 0x00
};

// Forwards the finished job to the handler registered for its sub type.
int defaultFinishDispatchFunc_f(JobQueue_1418f0710& queue, DynamicData_1418f0710* data,
                  const JobQueueEntry_1418f0710& jobIn,
                  JobQueueEntryInput_1418f0710* newJobCreatedOut, void* userData)
{
    unsigned __int64 slot = jobIn.m_jobSubType;
    return queue.m_slots[slot + 11].m_finishJobFunc(queue, data, jobIn, newJobCreatedOut, userData);
}
}   // namespace f4m_1418f0710

// @f4 0x1418f0720
// hkDefaultPopJobFunc   hkjobqueue.cpp:98
namespace f4m_1418f0730 {
int hkDefaultPopJobFunc_f()
{
    return 0;
}
}   // namespace f4m_1418f0730

// @f4 0x1418f0730
// hkDefaultFinishJobFunc   hkjobqueue.cpp:107
namespace f4m_1418f0740 {
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int hkDefaultFinishJobFunc_f()
{
    return 1;
}
}   // namespace f4m_1418f0740

// @f4 0x1418f0740
// hkArrayUtil::construct<hkJobQueue::CustomJobTypeSetup>   hkarrayutil.inl:15
namespace f4m_1418f0750 {
namespace hkJobQueue {
// src: PC_PDB_2019 (hkJobQueue::CustomJobTypeSetup), 12 bytes
struct CustomJobTypeSetup {
    uint8_t m_data[12];
};
}

namespace hkTrait {
// src: PC_PDB_2019 (hkTrait::TraitBool<b>)
template <bool b>
struct TraitBool {
};
}

template <class T>
struct TraitValue {
    enum { value = 0 };
};

// src: PC_PDB_2019 (hkArrayUtil), static members
struct hkArrayUtil {
    template <class T>
    static void construct(T* t, int n, hkTrait::TraitBool<TraitValue<T>::value>);
};

template <class T>
void hkArrayUtil::construct(T* t, int n, hkTrait::TraitBool<TraitValue<T>::value>)
{
}

// src: PC_PDB_2019 0x1418f0750
template void hkArrayUtil::construct<hkJobQueue::CustomJobTypeSetup>(hkJobQueue::CustomJobTypeSetup* t, int n, hkTrait::TraitBool<false>);
}   // namespace f4m_1418f0750

// @f4 0x1418f0850
// hkAllocateChunk<hkJobQueue::JobQueueEntry>   hkmemoryrouter.h:320
namespace f4m_1418f0860 {
// src: PC_PDB_2019 0x1418f0860

// The per-thread allocator index and the allocator interface it hands out.
extern unsigned long hkMemoryRouter_s_memoryRouter;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkChunkAllocator
{
public:
    virtual void* Alloc(int numBytes, int alignment);
    virtual void* AllocateChunk(int numBytes);
};

struct hkThreadLocalAllocator
{
    unsigned char m_unk000[0x58];   // 0x00
    hkChunkAllocator* m_allocator;  // 0x58
};

namespace hkJobQueue
{

struct JobQueueEntry
{
    unsigned char m_unk000[0x10];  // 0x000
    unsigned char m_data[240];     // 0x010
};

}  // namespace hkJobQueue

template <typename T>
T* hkAllocateChunk(int numberOfObjects, int chunkLimit)
{
    hkThreadLocalAllocator* tls = (hkThreadLocalAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    return (T*)tls->m_allocator->AllocateChunk(numberOfObjects * (int)sizeof(T));
}

template hkJobQueue::JobQueueEntry* hkAllocateChunk<hkJobQueue::JobQueueEntry>(int numberOfObjects,
                                                                               int chunkLimit);
}   // namespace f4m_1418f0860

// @f4 0x1418f0880
// hkDeallocateChunk<hkJobQueue::JobQueueEntry>   hkmemoryrouter.h:327
namespace f4m_1418f0890 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class hkJobQueue
{
public:
    struct JobQueueEntry;
};

class Allocator
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(void* memory, uint32_t size);
};

struct ThreadStorage
{
    uint8_t unknown000[0x58];
    Allocator* allocator;
};

extern uint32_t hkMemoryRouter_s_memoryRouter;

void hkDeallocateChunk_f(hkJobQueue::JobQueueEntry* ptr, int numberOfObjects, int cl)
{
    ThreadStorage* storage = (ThreadStorage*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    storage->allocator->unknown010(ptr, numberOfObjects << 8);
}
}   // namespace f4m_1418f0890

// @f4 0x1418f08c0
// hkArray<int,hkContainerHeapAllocator>::hkArray<int,hkContainerHeapAllocator>   hkarray.inl:564
namespace f4m_1418f08d0 {
typedef uint8_t hkUint8;
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;
typedef uint64_t hkUint64;

class hkPlacementNewArg;
inline void* operator new(size_t, hkPlacementNewArg* p) throw() { return p; }
inline void operator delete(void*, hkPlacementNewArg*) throw() {}

namespace hkTrait
{
    template<bool B>
    struct TraitBool
    {
    };
}

class hkBool
{
public:
    char m_bool;
};

template<typename BITS, typename STORAGE>
class hkFlags
{
public:
    STORAGE m_storage;
};

template<typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    TYPE m_value;
};

class hkVector4f
{
public:
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }

    __m128 m_quad;
};

class hkQuaternionf
{
public:
    void operator=(const hkQuaternionf& q) { m_vec = q.m_vec; }

    hkVector4f m_vec;
};

class hkStringPtr
{
public:
    hkStringPtr();
    hkStringPtr(const hkStringPtr& strRef);
    ~hkStringPtr();
    hkStringPtr& operator=(const hkStringPtr& string);

    const char* m_stringAndFlag;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void addReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue + 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
        }
    }

    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    hkRefPtr() : m_pntr(0) {}

    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline hkRefPtr(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
        {
            rp.m_pntr->addReference();
        }
        m_pntr = rp.m_pntr;
    }

    __forceinline void operator=(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
        {
            rp.m_pntr->addReference();
        }
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
    }

    T* m_pntr;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template<typename T>
    T* _bufAlloc(int& reqNumInOut)
    {
        const int SIZE_ELEM = sizeof(T);
        int n = reqNumInOut * SIZE_ELEM;
        void* p = bufAlloc(n);
        reqNumInOut = n / SIZE_ELEM;
        return static_cast<T*>(p);
    }
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }

    // hkContainerHeapAllocator::s_alloc
    static Allocator hkContainerHeapAllocator_s_alloc;
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    int getSize() const { return m_size; }

    static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
        }
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
protected:
    // Copies a: allocates exactly a's size (nothing for an empty array) and copies the elements.
    // src: PC_PDB_2019 0x1418f08d0
    hkArray(const hkArray& a) : hkArrayBase<T>()
    {
        int n = a.getSize();
        const int size = n;
        T* p = n ? Allocator::get(this).template _bufAlloc<T>(n) : 0;
        this->m_data = p;
        this->m_size = size;
        this->m_capacityAndFlags = n ? n : int(hkArrayBase<T>::DONT_DEALLOCATE_FLAG);
        hkArrayBase<T>::copy(p, a.m_data, size);
    }
};


template hkArray<int, hkContainerHeapAllocator>::hkArray(const hkArray<int, hkContainerHeapAllocator>& a);
}   // namespace f4m_1418f08d0

// @f4 0x1418f09e0
// hkQueue<hkJobQueue::JobQueueEntry>::hkQueue<hkJobQueue::JobQueueEntry>   hkqueue.inl:16
namespace f4m_1418f09f0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};


Object* hkQueue_ctor(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    return apArg1;
}
}   // namespace f4m_1418f09f0

// @f4 0x1418f0a00
// hkThreadLocalData<int>::hkThreadLocalData<int>   hkthreadlocaldata.h:87
namespace f4m_1418f0a10 {
// src: PC_PDB_2019 0x1418f0a10
extern "C" __declspec(dllimport) unsigned long TlsAlloc();
void* hkThreadLocalData_ctor(void* self) {
    unsigned long slot = TlsAlloc();
    *(unsigned long*)self = slot;
    return self;
}
}   // namespace f4m_1418f0a10

// @f4 0x1418f0a20
// hkJobQueue::DynamicData::DynamicData
namespace f4m_1418f0a30 {
struct Element_1418f0a30
{
    uint8_t unk00[0x18];                 
};

void hkQueue_ctor(Element_1418f0a30* element);

struct Object_1418f0a30
{
    uint8_t unk00[0x38];                 
    Element_1418f0a30 elements[0x14];    
};

Object_1418f0a30* hkJobQueue_DynamicData_ctor(Object_1418f0a30* self)
{
    Element_1418f0a30* cursor = self->elements;

    for (int i = 0x13; i >= 0; --i)
    {
        hkQueue_ctor(cursor);
        ++cursor;
    }

    return self;
}
}   // namespace f4m_1418f0a30

// @f4 0x1418f0aa0
// hkArray<hkJobQueue::CustomJobTypeSetup,hkContainerHeapAllocator>::~hkArray<hkJobQueue::CustomJobTypeSetup,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_1418f0ab0 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1418f0ab0)

struct hkMemoryAllocator_1418f0ab0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1418f0ab0 {
    uint32_t f[3];
};

template <typename T>
struct hkArray_1418f0ab0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_1418f0ab0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1418f0ab0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1418f0ab0<Elem_1418f0ab0>;
}   // namespace f4m_1418f0ab0

// @f4 0x1418f0b10
// hkQueue<hkJobQueue::JobQueueEntry>::~hkQueue<hkJobQueue::JobQueueEntry>   hkqueue.inl:34
namespace f4m_1418f0b20 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern uint32_t hkMemoryRouter_s_memoryRouter;

struct JobQueueEntry
{
    uint8_t unknown000[0x10];
};

struct Queue
{
    JobQueueEntry* entries;
    uint32_t count;
};

struct Allocator
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(void* memory, uint32_t bytes);
};

struct ThreadData
{
    uint8_t unknown000[0x58];
    Allocator* allocator;
};

void hkQueue_dtor(Queue* queue)
{
    uint32_t count = queue->count;
    if (count != 0)
    {
        JobQueueEntry* entries = queue->entries;
        ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        uint32_t bytes = count << 8;
        Allocator* allocator = data->allocator;
        allocator->unknown010(entries, bytes);
    }
}
}   // namespace f4m_1418f0b20

// @f4 0x1418f0b60
// hkJobQueue::DynamicData::~DynamicData
namespace f4m_1418f0b70 {
struct Handle_1418f0b70 {
    uint8_t unk00[0x18];
};

void hkQueue_dtor(Handle_1418f0b70* handle);

struct Owner_1418f0b70 {
    uint8_t unk00[0x218];
};

void hkJobQueue_DynamicData_dtor(Owner_1418f0b70* owner)
{
    Handle_1418f0b70* cursor = (Handle_1418f0b70*)((char*)owner + 0x218);
    int index = 0x13;
    do {
        cursor -= 1;
        hkQueue_dtor(cursor);
        --index;
    } while (index >= 0);
}
}   // namespace f4m_1418f0b70

// @f4 0x1418f0ba0
// hkJobQueueHwSetup::~hkJobQueueHwSetup
namespace f4m_1418f0bb0 {
class MemoryAllocator_1418f0bb0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t size);
};

struct ItemList_1418f0bb0 {
    void* data;             
    uint32_t size;          
    uint32_t capacity;      
};

struct ListArray_1418f0bb0 {
    uint64_t unk00;             
    uint64_t unk08;             
    ItemList_1418f0bb0* data;   
    uint32_t size;              
    uint32_t capacity;          
};

extern uint64_t hkContainerHeapAllocator_s_alloc;

static inline MemoryAllocator_1418f0bb0* Allocator_1418f0bb0()
{
    return reinterpret_cast<MemoryAllocator_1418f0bb0*>(reinterpret_cast<uint8_t*>(&hkContainerHeapAllocator_s_alloc));
}

void hkJobQueueHwSetup_dtor(ListArray_1418f0bb0* array)
{
    ItemList_1418f0bb0* items = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        ItemList_1418f0bb0& entry = items[index];
        uint32_t capacity = entry.capacity;
        entry.size = 0;
        if ((int)capacity >= 0)
            Allocator_1418f0bb0()->unk20(entry.data, (capacity & 0x3fffffff) * 4);
        entry.data = 0;
        entry.capacity = 0x80000000;
    }
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        Allocator_1418f0bb0()->unk20(array->data, (capacity & 0x3fffffff) * 16);
    array->data = 0;
    array->capacity = 0x80000000;
}
}   // namespace f4m_1418f0bb0

// @f4 0x1418f0c60
// hkJobQueue::DynamicData::operator new   hkjobqueue.h:201
namespace f4m_1418f0c70 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkJobQueue_DynamicData_op_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x220));
  return;
}
}   // namespace f4m_1418f0c70

// @f4 0x1418f0c90
// hkSemaphore::operator new   hksemaphore.h:43
namespace f4m_1418f0ca0 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkSemaphore_op_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(8));
  return;
}
}   // namespace f4m_1418f0ca0

// @f4 0x1418f0cc0
// hkJobQueue::DynamicData::operator delete   hkjobqueue.h:201
namespace f4m_1418f0cd0 {
extern "C" __declspec(dllimport) void* TlsGetValue(unsigned long dwTlsIndex);

extern unsigned hkMemoryRouter_s_memoryRouter;

struct hkSemaphore  // src: PDB 1.10.155
{
    void* m_semaphore;
    static void operator delete(void* p, unsigned __int64 size);
};

struct Alloc_1418f0cd0
{
    virtual ~Alloc_1418f0cd0();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, unsigned __int64 size);
};

void hkSemaphore::operator delete(void* p, unsigned __int64 size)  // src: PC_PDB_2019 0x1418f0cd0
{
    if (p != nullptr)
    {
        void** router = (void**)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        Alloc_1418f0cd0* allocator = (Alloc_1418f0cd0*)router[11];
        allocator->blockFree(p, 0x220);
    }
}
}   // namespace f4m_1418f0cd0

// @f4 0x1418f0d00
// hkSemaphore::operator delete   hksemaphore.h:43
namespace f4m_1418f0d10 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkSemaphore_op_delete(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return;
}
}   // namespace f4m_1418f0d10

// @f4 0x1418f12c0
// hkJobQueue::DynamicData::`scalar deleting destructor'
namespace f4m_1418f12d0 {
struct Handle_1418f0b70;

struct Object_1418f12d0;

struct Node_1418f12d0 {
    uint8_t unk00[0x18];                  
};

struct Manager_1418f12d0 {
    virtual void unk00();                 
    virtual void unk08();                 
    virtual void unk10(Object_1418f12d0* object, uint32_t size); 
};

struct Object_1418f12d0 {
    uint8_t unk00[0x38];                  
    Node_1418f12d0 nodes[20];             
};

struct ThreadState_1418f12d0 {
    uint8_t unk00[0x58];                  
    Manager_1418f12d0* manager;           
};

extern DWORD hkMemoryRouter_s_memoryRouter;
void hkQueue_dtor(Handle_1418f0b70*);

Object_1418f12d0* hkJobQueue_DynamicData_scalar_deleting_destructor(Object_1418f12d0* object, uint32_t flags)
{
    Node_1418f12d0* node = object->nodes + 20;
    for (int i = 19; i >= 0; --i)
        hkQueue_dtor(reinterpret_cast<Handle_1418f0b70*>(--node));

    if ((flags & 1) && object) {
        ThreadState_1418f12d0* state = (ThreadState_1418f12d0*)TlsGetValue((*reinterpret_cast<uint32_t*>(&hkMemoryRouter_s_memoryRouter)));
        state->manager->unk10(object, 0x220);
    }

    return object;
}
}   // namespace f4m_1418f12d0

// @f4 0x1418f1350
// hkSemaphore::`scalar deleting destructor'
namespace f4m_1418f1360 {
extern uint32_t hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

class hkMemoryRouter {
public:
    uint64_t pad00[11];
    hkMemoryAllocator* m_heap;
};

class hkSemaphore {
public:
    void* m_semaphore;

    ~hkSemaphore();

    static void operator delete(void* p) {
        if (p) {
            hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
            router->m_heap->blockFree(p, sizeof(hkSemaphore));
        }
    }
};

// src: PC_PDB_2019 0x1418f1360
void* hkSemaphore_scalar_deleting_destructor(hkSemaphore* self, unsigned int flags) {
    self->~hkSemaphore();
    if (flags & 1) {
        hkSemaphore::operator delete(self);
    }
    return self;
}
}   // namespace f4m_1418f1360

// @f4 0x1418f13a0
// hkArrayBase<hkJobQueue::CustomJobTypeSetup>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1418f13b0 {
// src: PC_PDB_2019 0x1418f13b0

struct hkMemoryAllocator_1418f13b0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase_1418f13b0 {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target_1418f13b0(hkArrayBase_1418f13b0* self, hkMemoryAllocator_1418f13b0* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 12u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace f4m_1418f13b0

// @f4 0x1418f13f0
// hkArrayBase<hkJobQueue::CustomJobTypeSetup>::_expandOne   hkarray.inl:361
namespace f4m_1418f1400 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    T& _expandOne(hkMemoryAllocator& alloc);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
class hkJobQueue { public: struct CustomJobTypeSetup { int a, b, c; }; };

// src: PC_PDB_2019 0x1418f1400
template <>
hkJobQueue::CustomJobTypeSetup& hkArrayBase<hkJobQueue::CustomJobTypeSetup>::_expandOne(hkMemoryAllocator& alloc) {
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, sizeof(hkJobQueue::CustomJobTypeSetup));
    return m_data[m_size++];
}
}   // namespace f4m_1418f1400

// @f4 0x1418f1450
// hkArray<hkJobQueue::CustomJobTypeSetup,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1418f1460 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1418f1460)

struct hkMemoryAllocator_1418f1460 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1418f1460 {
    uint32_t f[3];
};

template <typename T>
struct hkArray_1418f1460 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_1418f1460() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1418f1460*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1418f1460<Elem_1418f1460>;
}   // namespace f4m_1418f1460

// @f4 0x1418f14b0
// hkArrayBase<hkArray<int,hkContainerHeapAllocator> >::copy   hkarray.inl:99
namespace f4m_1418f14c0 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template<typename T>
    T* _bufAlloc(int& reqNumInOut)
    {
        const int SIZE_ELEM = sizeof(T);
        int n = reqNumInOut * SIZE_ELEM;
        void* p = bufAlloc(n);
        reqNumInOut = n / SIZE_ELEM;
        return static_cast<T*>(p);
    }

    template<typename T>
    void _bufFree(void* p, int numElem)
    {
        bufFree(p, numElem * int(sizeof(T)));
    }
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }

    // hkContainerHeapAllocator::s_alloc
    static Allocator hkContainerHeapAllocator_s_alloc;
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Element-wise assignment of n objects.
    // src: PC_PDB_2019 0x1418f14c0
    static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
        }
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline hkArray& operator=(const hkArray& a)
    {
        if (this->getCapacity() < a.getSize())
        {
            if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
                Allocator::get(this).template _bufFree<T>(this->m_data, this->getCapacity());
            int n = a.getSize();
            this->m_data = Allocator::get(this).template _bufAlloc<T>(n);
            this->m_capacityAndFlags = n;
        }
        this->m_size = a.getSize();
        hkArrayBase<T>::copy(this->m_data, a.m_data, this->m_size);
        return *this;
    }
};

template void hkArrayBase<hkArray<int, hkContainerHeapAllocator> >::copy(hkArray<int, hkContainerHeapAllocator>* dst, const hkArray<int, hkContainerHeapAllocator>* src, int n);
}   // namespace f4m_1418f14c0

// @f4 0x1418f1830
// hkQueue<hkJobQueue::JobQueueEntry>::dequeue   hkqueue.inl:192
namespace f4m_1418f1840 {
struct hkJob
{
    __declspec(align(16)) uint16_t m_jobSubType;
    uint8_t m_jobType;
    uint8_t m_jobSpuType;
    uint16_t m_size;
    int16_t m_threadAffinity;
    uint64_t m_cellRules;
};

class hkJobQueue
{
public:
    struct JobQueueEntry : public hkJob
    {
        uint8_t m_data[240];
    };
};

template <class T>
class hkQueue
{
public:
    void dequeue(T& data);

    T* m_data;
    int m_capacity;
    int m_head;
    int m_tail;
    int m_elementsInUse;
};

// src: PC_PDB_2019 0x1418f1840
template <>
void hkQueue<hkJobQueue::JobQueueEntry>::dequeue(hkJobQueue::JobQueueEntry& data)
{
    data = m_data[m_head];
    m_head++;
    if (m_head == m_capacity)
    {
        m_head = 0;
    }
    m_elementsInUse--;
}
}   // namespace f4m_1418f1840

// @f4 0x1418f18f0
// hkQueue<hkJobQueue::JobQueueEntry>::enqueue   hkqueue.inl:154
namespace f4m_1418f1900 {
struct hkJob
{
    uint64_t m_unk00;
    uint64_t m_unk08;
};

class hkJobQueue
{
public:
    struct JobQueueEntry : public hkJob
    {
        unsigned char m_data[240];
    };
};

template <class T>
class hkQueue
{
public:
    void setCapacity(int n);
    void enqueue(const T& element);

    T* m_data;
    int m_capacity;
    int m_head;
    int m_tail;
    int m_elementsInUse;
};

// src: PC_PDB_2019 0x1418f1900
template <>
void hkQueue<hkJobQueue::JobQueueEntry>::enqueue(const hkJobQueue::JobQueueEntry& element)
{
    if (m_elementsInUse >= m_capacity)
    {
        if (m_capacity == 0)
        {
            setCapacity(8);
        }
        else
        {
            setCapacity(m_capacity * 2);
        }
    }

    if (m_tail == m_capacity)
    {
        m_tail = 0;
    }

    m_data[m_tail] = element;
    ++m_tail;
    ++m_elementsInUse;
}
}   // namespace f4m_1418f1900

// @f4 0x1418f19d0
// hkQueue<hkJobQueue::JobQueueEntry>::enqueueInFront   hkqueue.inl:174
namespace f4m_1418f19e0 {
struct hkJob
{
    __declspec(align(16)) uint16_t m_jobSubType;
    uint8_t m_jobType;
    uint8_t m_jobSpuType;
    uint16_t m_size;
    int16_t m_threadAffinity;
    uint64_t m_cellRules;
};

class hkJobQueue
{
public:
    struct JobQueueEntry : public hkJob
    {
        uint8_t m_data[240];
    };
};

template <class T>
class hkQueue
{
public:
    void enqueueInFront(const T& element);
    void setCapacity(int capacity);

    T* m_data;
    int m_capacity;
    int m_head;
    int m_tail;
    int m_elementsInUse;
};

// src: PC_PDB_2019 0x1418f19e0
template <>
void hkQueue<hkJobQueue::JobQueueEntry>::enqueueInFront(const hkJobQueue::JobQueueEntry& element)
{
    if (m_elementsInUse >= m_capacity)
    {
        if (m_capacity == 0)
        {
            setCapacity(8);
        }
        else
        {
            setCapacity(m_capacity * 2);
        }
    }
    if (m_head == 0)
    {
        m_head = m_capacity;
    }
    m_head--;
    m_data[m_head] = element;
    m_elementsInUse++;
}
}   // namespace f4m_1418f19e0

// @f4 0x1418f1aa0
// hkArray<hkJobQueue::CustomJobTypeSetup,hkContainerHeapAllocator>::expandOne   hkarray.h:351
namespace f4m_1418f1ab0 {
// addr: 0x1414b88f0
// src: reasoned

struct Elem12_1414b88f0
{
    float v[3];
};

struct Array_1414b88f0
{
    Elem12_1414b88f0* m_data;
    int m_size;
    int m_capacityAndFlags;
};

extern uint8_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(uint8_t& alloc, void* array, int sizeElem);

Elem12_1414b88f0* hkArray_expandOne(Array_1414b88f0* array)
{
    if (array->m_size == (array->m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, array, sizeof(Elem12_1414b88f0));
    return &array->m_data[array->m_size++];
}
}   // namespace f4m_1418f1ab0

// @f4 0x1418f1ef0
// hkJobQueue::findNextJob   hkjobqueue.cpp:941
namespace f4m_1418f1f00 {
extern uint32_t hkThreadNumber;

struct JobQueue_1418f1f00;

struct JobQueueEntry_1418f1f00
{
    uint8_t unk00;      
    uint8_t unk01;      
    uint64_t unk08;     
    uint64_t unk10;     
    uint64_t unk18;     
    uint64_t unk20;     
    uint64_t unk28;     
    uint64_t unk30;     
    uint64_t unk38;     
    uint64_t unk40;     
    uint64_t unk48;     
    uint64_t unk50;     
    uint64_t unk58;     
    uint64_t unk60;     
    uint64_t unk68;     
    uint64_t unk70;     
    uint64_t unk78;     
    uint64_t unk80;     
    uint64_t unk88;     
    uint64_t unk90;     
    uint64_t unk98;     
    uint64_t unka0;     
    uint64_t unka8;     
    uint64_t unkb0;     
    uint64_t unkb8;     
    uint64_t unkc0;     
    uint64_t unkc8;     
    uint64_t unkd0;     
    uint64_t unkd8;     
    uint64_t unke0;     
    uint64_t unke8;     
    uint64_t unkf0;     
    uint64_t unkf8;     
};

struct JobQueueStorage_1418f1f00
{
    uint8_t* unk00;     
};

struct QueueSlot_1418f1f00
{
    JobQueueStorage_1418f1f00 unk00;  
    int32_t unk08;                    
    int32_t unk0c;                    
    uint32_t unk10;                   
    int32_t pendingCount;             
};

struct DynamicData_1418f1f00
{
    uint16_t unk00[0x1c];             
    QueueSlot_1418f1f00 unk38[0x16];  
};

struct QueueOrder_1418f1f00
{
    int8_t unk00[0x16];               
};

typedef int (*PopJobFunc_1418f1f00)(JobQueue_1418f1f00* queue, DynamicData_1418f1f00* data,
                                    JobQueueEntry_1418f1f00* job, void* jobOut);

struct JobQueue_1418f1f00
{
    uint64_t unk00;                   
    uint64_t unk08;                   
    uint64_t unk10;                   
    uint64_t unk18;                   
    uint64_t unk20;                   
    uint64_t unk28;                   
    PopJobFunc_1418f1f00 unk30;       
    uint64_t unk38;                   
    int32_t unk40;                    
    int32_t unk44;                    
    int32_t unk48;                    
    int32_t unk4c;                    
    int32_t unk50;                    
    int32_t unk54;                    
    int32_t unk58;                    
    int32_t unk5c;                    
    int32_t unk60;                    
    int32_t unk64;                    
    int32_t unk68;                    
    int32_t unk6c;                    
    int32_t unk70;                    
    int32_t unk74;                    
    uint64_t unk78;                   
    uint64_t unk80;                   
    uint64_t unk88;                   
    uint64_t unk90;                   
    uint64_t unk98;                   
    uint64_t unka0;                   
    uint64_t unka8;                   
    uint64_t unkb0;                   
    uint64_t unkb8;                   
    uint64_t unkc0;                   
    int32_t unkc8;                    
    QueueOrder_1418f1f00 unkcc[5];    
    int8_t unk13a[12];                
};

void hkQueue_enqueueInFront(JobQueueStorage_1418f1f00* queue, const JobQueueEntry_1418f1f00& job);
void hkJobQueue_checkQueueAndReleaseOneWaitingThread(JobQueue_1418f1f00* queue, int32_t queueIndex, DynamicData_1418f1f00* data);

// src: PC_PDB_2019 0x1418f1f00
int hkJobQueue_findNextJob(JobQueue_1418f1f00* queue, void* jobOut, DynamicData_1418f1f00* data)
{
    int32_t tlsThread = (int32_t)(uintptr_t)TlsGetValue(hkThreadNumber);
    int32_t threadIndex;
    if (tlsThread == 0)
        threadIndex = queue->unk70;
    else
    {
        int32_t tlsIndex = (int32_t)(uintptr_t)TlsGetValue(hkThreadNumber);
        threadIndex = queue->unk13a[tlsIndex];
    }

    const QueueOrder_1418f1f00* orders = queue->unkcc;
    const int8_t* cursor = orders[threadIndex].unk00;
    int32_t queueIndex = cursor[0];

    while (queueIndex >= 0)
    {
        ++cursor;

        QueueSlot_1418f1f00* slot = &data->unk38[queueIndex];
        if (slot->pendingCount != 0)
        {
            int32_t current = slot->unk0c;
            JobQueueEntry_1418f1f00 job;
            uint8_t* source = slot->unk00.unk00 + (static_cast<int64_t>(current) << 8);
            memcpy(&job, source, 0x100);

            int32_t next = current + 1;
            if (next == slot->unk08)
                next = 0;
            --slot->pendingCount;
            slot->unk0c = next;

            int32_t result = queue->unk30(queue, data, &job, jobOut);
            if (result == 1)
            {
                hkQueue_enqueueInFront(&slot->unk00, job);
                hkJobQueue_checkQueueAndReleaseOneWaitingThread(queue, queueIndex, data);
            }

            uint32_t counter = job.unk01;
            ++data->unk00[counter];
            return queueIndex;
        }

        queueIndex = cursor[0];
    }

    return -1;
}
}   // namespace f4m_1418f1f00
