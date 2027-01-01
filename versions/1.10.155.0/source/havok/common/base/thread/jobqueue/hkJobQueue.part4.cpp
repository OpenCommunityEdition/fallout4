#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1418ef9a0
// hkJobQueue::setMasterThreadFinishingFlags   hkjobqueue.cpp:921
namespace f4m_1418ef9b0 {
// Windows critical section (the kit has no windows.h)
struct _RTL_CRITICAL_SECTION
{
	void* DebugInfo;
	long LockCount;
	long RecursionCount;
	void* OwningThread;
	void* LockSemaphore;
	unsigned __int64 SpinCount;
};

// Windows kernel32 (winbase.h)
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);

// Havok 2014.1 hkCriticalSection.h
class hkCriticalSection
{
public:
	inline void enter();
	inline void leave();

protected:
	_RTL_CRITICAL_SECTION m_section;
};

// Havok 2014.1 hkWin32CriticalSection.inl
inline void hkCriticalSection::enter()
{
	EnterCriticalSection(&m_section );
}

inline void hkCriticalSection::leave()
{
	LeaveCriticalSection(&m_section );
}

// Havok 2014.1 hkSemaphore.h, hkSemaphoreBusyWait.h
class hkSemaphore;
typedef hkSemaphore hkSemaphoreBusyWait;
void hkSemaphore_release(hkSemaphoreBusyWait* semaphore, int count);   // hkSemaphore::release

// Havok 2014.1 hkQueue.h
template <typename T>
class hkQueue
{
protected:
	T* m_data;
	int m_capacity;
	int m_head;
	int m_tail;
	int m_elementsInUse;
};

// Havok 2014.1 hkJobQueue.h
enum hkJobType
{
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
	HK_JOB_TYPE_USER_0 = HK_JOB_TYPE_HAVOK_MAX,
	HK_JOB_TYPE_MAX
};

struct hkJobQueueHwSetup
{
	enum CellRules
	{
		PPU_CAN_TAKE_SPU_TASKS,
		PPU_CANNOT_TAKE_SPU_TASKS
	};
	CellRules m_cellRules;
	hkBool m_noSpu;
	enum SpuSchedulePolicy
	{
		SEMAPHORE_WAIT_OR_SWITCH_ELF,
		RULE_BASED_QUIT_OR_TIMEOUT
	};
	SpuSchedulePolicy m_spuSchedulePolicy;
	int m_numCpuThreads;
	hkArray< hkArray<int> > m_threadIdsSharingCaches;
};

class hkJobQueue
{
public:
	enum
	{
		CUSTOM_JOB_TYPE_MAX = 2,
		MAX_NUM_THREAD_TYPES = CUSTOM_JOB_TYPE_MAX + 2 + 1,
		MAX_NUM_CPU_THREADS = 12,
		MAX_NUM_QUEUES = MAX_NUM_THREAD_TYPES + HK_JOB_TYPE_MAX
	};

	struct JobQueueEntry;
	typedef hkQueue<JobQueueEntry> Queue;

	enum WaitPolicy
	{
		WAIT_UNTIL_ALL_WORK_COMPLETE,
		WAIT_INDEFINITELY
	};

	struct DynamicData
	{
		__declspec(align(16)) hkInt16 m_numActiveJobs[HK_JOB_TYPE_MAX];
		int m_masterThreadFinishingFlags;
		WaitPolicy m_waitPolicy;
		hkBool m_outOfMemory;
		hkUint16 m_numThreadsWaiting[MAX_NUM_THREAD_TYPES];
		Queue m_jobQueue[MAX_NUM_QUEUES];
	};

	typedef void* JobPopFunc;
	typedef void* FinishJobFunc;

	void setMasterThreadFinishingFlags(int flags);
	DynamicData* lockQueue(char* dynamicDataStorage);
	void unlockQueue(DynamicData* dynamicDataStorage);

	__declspec(align(16)) hkCriticalSection m_criticalSection;
	DynamicData* m_data;
	JobPopFunc m_popJobFunc;
	FinishJobFunc m_finishJobFunc;
	const int m_numJobTypes;
	int m_cpuCacheQueuesBegin;
	int m_cpuCustomQueuesBegin;
	int m_cpuTypesQueuesBegin;
	int m_numJobQueues;

	struct CustomJobType
	{
		hkJobType m_jobType;
		hkUint8 m_jobSubType;
		hkUint8 m_queueId;
	};
	CustomJobType m_customJobs[CUSTOM_JOB_TYPE_MAX];
	int m_numCustomJobs;
	int m_cpuSemaphoreBegin;
	int m_directMapSemaphoreEnd;
	int m_masterThreadQueue;
	hkJobQueueHwSetup m_hwSetup;
	hkBool m_queryRulesAreUpdated;
	hkSemaphoreBusyWait* m_queueSemaphores[MAX_NUM_THREAD_TYPES];
	int m_numQueueSemaphores;
	hkInt8 m_nextQueueToGet[MAX_NUM_THREAD_TYPES][MAX_NUM_QUEUES + 2];
	hkInt8 m_cpuThreadIndexToSemaphoreIndex[MAX_NUM_CPU_THREADS];
};

// src: PC_PDB_2019 0x1418ef9b0
void hkJobQueue::setMasterThreadFinishingFlags(int flags)
{
	__declspec(align(16)) char dynamicDataStorage[sizeof(DynamicData)];
	DynamicData* data = lockQueue(dynamicDataStorage);
	m_data->m_masterThreadFinishingFlags = flags;
	if (data->m_numThreadsWaiting[m_cpuThreadIndexToSemaphoreIndex[0]])
	{
		data->m_numThreadsWaiting[m_cpuThreadIndexToSemaphoreIndex[0]]--;
		hkSemaphore_release(m_queueSemaphores[m_cpuThreadIndexToSemaphoreIndex[0]], 1);
	}
	unlockQueue(data);
}

// hkJobQueue.cpp
hkJobQueue::DynamicData* hkJobQueue::lockQueue(char* dynamicDataStorage)
{
	m_criticalSection.enter();
	return m_data;
}

void hkJobQueue::unlockQueue(DynamicData* dynamicDataStorage)
{
	m_criticalSection.leave();
}
}   // namespace f4m_1418ef9b0

