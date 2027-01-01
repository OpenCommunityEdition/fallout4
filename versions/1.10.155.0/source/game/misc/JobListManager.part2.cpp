#include "f4_common.h"
#define _VARIADIC_MAX 10
#include "NiPoint3.h"
#include <stdint.h>
#include "BSFixedString.h"

// @f4 0x140cbe1a0
// JobListManager::UpdatePartialBGSTerrainManager   joblistmanager.cpp:1324
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_140cbe1b0 {
#define _VARIADIC_MAX 10

// src: PC_PDB_2019 0x140cbe1b0
//
// The job that refreshes the terrain around the camera while the world is being streamed:
// it hides the terrain when the camera cell does not resolve, skips the refresh in the
// first-person favored cases, and otherwise updates the terrain manager with the camera
// position.

class BGSTerrainManager;

class TESWorldSpace
{
public:
	BGSTerrainManager* GetTerrainManager(bool abArg);

	char pad_0000[0x88];
	unsigned char uiFlags88;   // 0x88
};

class TESObjectCELL
{
public:
	char pad_0000[8];
};

class TES
{
public:
	TESWorldSpace* GetWorldSpace() const;
	TESObjectCELL* GetCurrentCell();

	char pad_0000[0x58];
	void* m_pField58;   // 0x58
};

class PlayerCamera
{
public:
	char pad_0000[8];
};

class BGSTerrainManager
{
public:
	enum UPDATE_TYPE
	{
		UPDATE_TYPE_NONE = 0,
		UPDATE_TYPE_PARTIAL = 1
	};

	void Update(const NiPoint3& arPos, const UPDATE_TYPE& arType, bool abArg);
	static void Hide();
};

extern TES* tes_f;
extern PlayerCamera* DAT_1458ceb28;

void* ResolveEffectiveObjectReference(void* apObject);

bool PlayerCamera_QCameraEquals(PlayerCamera* apCamera, unsigned int auiCamera);
bool PlayerCamera_GetCameraPosition(PlayerCamera* apCamera, NiPoint3& arPos, bool abArg);

class JobListManager
{
public:
	static void UpdatePartialBGSTerrainManager(void* __formal);
};

void JobListManager::UpdatePartialBGSTerrainManager(void* __formal)
{
	bool bSkip = false;
	if (!tes_f->m_pField58)
	{
		TESWorldSpace* pWorldSpace = tes_f->GetWorldSpace();
		if (pWorldSpace && (pWorldSpace->uiFlags88 & 0x40) != 0)
			bSkip = true;
	}

	TESObjectCELL* pCell = tes_f->GetCurrentCell();
	TESWorldSpace* pWorld = static_cast<TESWorldSpace*>(ResolveEffectiveObjectReference(pCell));
	if (pWorld)
	{
		if (PlayerCamera_QCameraEquals(DAT_1458ceb28, 3) || bSkip)
			return;

		BGSTerrainManager* pManager = pWorld->GetTerrainManager(false);
		NiPoint3 cameraPos;
		PlayerCamera_GetCameraPosition(DAT_1458ceb28, cameraPos, true);
		BGSTerrainManager::UPDATE_TYPE eType = BGSTerrainManager::UPDATE_TYPE_PARTIAL;
		pManager->Update(cameraPos, eType, false);
	}
	else
	{
		BGSTerrainManager::Hide();
	}
}
}   // namespace f4m_140cbe1b0
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x140cbe5c0
// JobListManager::FillDynamicJobList   joblistmanager.cpp:1550
namespace f4m_140cbe5d0 {
// addr: 0x140cbe5d0
// src: reasoned from the 2019 symbol name JobListManager::FillDynamicJobList
extern "C" unsigned int JobListManager_DynamicJobListIndex;
extern "C" void** JobListManager_pJobListA;
extern "C" float Main_fFrameAnimTime;
struct RunAnimationsParams_140cbe5d0 {
    float fTime;
    float fZero;
    void* pUnk;
    void* pJobList;
};
extern "C" void BSJobs_JobList_InsertSyncPoint(void* jobList, int syncType);
extern "C" void QueueDeferredCells(const RunAnimationsParams_140cbe5d0& params);
extern "C" void CELLJobs_BuildParticleUpdateJobList(void* jobList);
extern "C" void JobListManager_BuildClothJobs(void* jobList);
// JobListManager::FillDynamicJobList
void JobListManager_FillDynamicJobList(void*) {
    void* job = JobListManager_pJobListA[JobListManager_DynamicJobListIndex];
    BSJobs_JobList_InsertSyncPoint(job, 1);
    {
        RunAnimationsParams_140cbe5d0 params;
        params.pUnk = 0;
        params.fZero = 0.0f;
        params.fTime = Main_fFrameAnimTime;
        params.pJobList = job;
        QueueDeferredCells(params);
    }
    BSJobs_JobList_InsertSyncPoint(job, 2);
    CELLJobs_BuildParticleUpdateJobList(job);
    JobListManager_BuildClothJobs(job);
}
}   // namespace f4m_140cbe5d0

// @f4 0x140cbe660
// <lambda_edb63c29c91c7529cb0f6df6ea9a212b>::operator()   joblistmanager.cpp:1753
namespace f4m_140cbe670 {
// <lambda_edb63c29c91c7529cb0f6df6ea9a212b>::operator()  // src: PC_PDB_2019 0x140cbe670
// Counts the entries of a job table (a sig-sync job needs one extra slot, a
// signal job one, a sync job a sync point), creates the job list with its
// wake-up event, then fills it from the table up to the JobListEnd marker.

typedef void* HANDLE;

extern "C" __declspec(dllimport) HANDLE __stdcall CreateEventA(void* lpEventAttributes, int bManualReset,
                                                               int bInitialState, const char* lpName);

typedef void (*JOBFUNC)(void*);

extern const char JobListManager_JOBFUNC_JobListEnd[];    // "JobListEnd"  // src: PDB 1.10.155
extern unsigned char DAT_1438cc980[]; // MemoryManager instance buffer  // src: PDB 1.10.155
extern unsigned int DAT_1438cce00;    // MemoryManager init fence  // src: PDB 1.10.155

// Table markers: SigSync, Signal, Sync.  // src: PDB 1.10.155
extern "C" void JobListManager_JOBFUNC_SigSync(void*);
extern "C" void JobListManager_JOBFUNC_Signal(void*);
extern "C" void JobListManager_JOBFUNC_Sync(void*);

class BSEventFlag;

// One table row: the job function and its name.  // src: PDB 1.10.155
struct JobEntry
{
    JOBFUNC job;      // +0
    const char* name; // +8
};

// BSJobs::JobList, the members this builder touches.  // src: PDB 1.10.155
struct JobList
{
    void* vftable;    // +0
    HANDLE wakeEvent; // +8
    const JobEntry* end; // +0x10
};

enum SyncType
{
    SYNC_SIGNAL = 1,
    SYNC_SYNCHRONIZE = 2
};

extern "C" void MemoryManager_UpdateInitState(char* buffer, unsigned int* fence); // MemoryManager::UpdateInitState
extern "C" void* MemoryManager_Allocate(void* buffer, unsigned long long size, unsigned int alignment,
                               bool aligned);                            // MemoryManager::Allocate
extern "C" void BSFixedString_ctor(BSFixedString* name, const char* text);    // BSFixedString::BSFixedString
extern "C" void BSFixedString_dtor(BSFixedString* name);                      // BSFixedString::~BSFixedString
extern "C" void BSJobs_JobList_ctor(JobList* list, const BSFixedString* name,
                              unsigned char numThreads, unsigned int numThreads2, unsigned int maxJobs,
                              unsigned int maxSyncs, bool syncEvents, BSEventFlag* wakeEvent,
                              bool flag);                                  // BSJobs::JobList::JobList
extern "C" void BSJobs_JobList_AddJob(JobList* list, JOBFUNC job, JOBFUNC next,
                              const char* name);                           // BSJobs::JobList::AddJob
extern "C" void BSJobs_JobList_InsertSyncPoint(JobList* list, SyncType syncType);         // BSJobs::JobList::InsertSyncPoint

void* lambda_edb63c29_op_call(void* apJobA, const JobEntry* apName, const char* aPriority, unsigned char aNumThreads,
                    unsigned int aNumThreadsa)
{
    unsigned int maxJobs = 1;
    unsigned int maxSyncs = 1;
    const JobEntry* entry = apName;
    JOBFUNC job = entry->job;

    while (job != nullptr)
    {
        if (job == JobListManager_JOBFUNC_SigSync)
        {
            ++maxJobs;
            ++maxSyncs;
        }
        else if (job == JobListManager_JOBFUNC_Signal)
        {
            ++maxJobs;
        }
        else if (job == JobListManager_JOBFUNC_Sync)
        {
            ++maxSyncs;
        }
        else if (entry->name == JobListManager_JOBFUNC_JobListEnd)
        {
            break;
        }
        ++entry;
        ++maxJobs;
        job = entry->job;
    }

    BSFixedString name;
    BSFixedString_ctor(&name, aPriority);

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState((char*)DAT_1438cc980, &DAT_1438cce00);

    void* const memory = MemoryManager_Allocate(DAT_1438cc980, 0x18, 0, false);
    JobList* list = (JobList*)memory;
    if (memory != nullptr)
    {
        void** wakeEvent = (void**)&list->wakeEvent;
        BSJobs_JobList_ctor(list, &name, aNumThreads, aNumThreadsa, maxJobs, maxSyncs, true,
                      (BSEventFlag*)wakeEvent, false);
        *wakeEvent = CreateEventA(nullptr, false, false, nullptr);
        list->end = nullptr;
    }
    else
    {
        list = nullptr;
    }

    for (entry = apName; entry->job != nullptr; ++entry)
    {
        if (entry->job == JobListManager_JOBFUNC_SigSync)
        {
            BSJobs_JobList_InsertSyncPoint(list, SYNC_SIGNAL);
            BSJobs_JobList_InsertSyncPoint(list, SYNC_SYNCHRONIZE);
        }
        else if (entry->job == JobListManager_JOBFUNC_Signal)
        {
            BSJobs_JobList_InsertSyncPoint(list, SYNC_SIGNAL);
        }
        else if (entry->job == JobListManager_JOBFUNC_Sync)
        {
            BSJobs_JobList_InsertSyncPoint(list, SYNC_SYNCHRONIZE);
        }
        else if (entry->name == JobListManager_JOBFUNC_JobListEnd)
        {
            list->end = entry;
            break;
        }
        else
        {
            BSJobs_JobList_AddJob(list, entry->job, nullptr, entry->name);
        }
    }

    BSFixedString_dtor(&name);
    return list;
}
}   // namespace f4m_140cbe670

// @f4 0x140cbe840
// <lambda_edb63c29c91c7529cb0f6df6ea9a212b>::<helper_func_cdecl>   joblistmanager.cpp:1823
namespace f4m_140cbe850 {
extern "C" void lambda_edb63c29_op_call(uint32_t aMode, void* aFirst, void* aSecond, uint8_t aFlag, uint32_t aValue);

// Forwards the call with the mode set to zero.  src: reasoned name
void InvokeWithDefaultMode(void* aFirst, void* aSecond, uint8_t aFlag, uint32_t aValue)
{
    lambda_edb63c29_op_call(0, aFirst, aSecond, aFlag, aValue);
}
}   // namespace f4m_140cbe850
