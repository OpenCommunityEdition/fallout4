#include "f4_common.h"
#define _VARIADIC_MAX 10
#include "NiPoint3.h"
#include <stdint.h>
#include "BSFixedString.h"

// @f4 0x140cbe120
// JobListManager::FinishClothStep   joblistmanager.cpp:1297
namespace f4m_140cbe130 {
extern "C" void* pPlayer;
extern "C" void* TESObjectCELL_GetbhkWorld(void* self);
extern "C" void bhkWorld_FinishClothStep(void* self);
extern "C" void BSClothJobs_Clear();

extern "C" void JobListManager_FinishClothStep()
{
    void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(pPlayer) + 0xB8);
    if (p != nullptr) {
        void* r = TESObjectCELL_GetbhkWorld(p);
        if (r != nullptr) {
            bhkWorld_FinishClothStep(r);
        }
    }
    BSClothJobs_Clear();
}
}   // namespace f4m_140cbe130

// @f4 0x140cbe160
// JobListManager::UpdateProcessListsGlobalEffects   joblistmanager.cpp:1309
namespace f4m_140cbe170 {
extern "C" {
    extern void* DAT_1458cee98;
    extern float DAT_145b5b6d0;
}

extern "C" void ProcessLists_UpdateGlobalEffects(void* rcx, float xmm1);

void JobListManager_UpdateProcessListsGlobalEffects() {
    void* rcx = DAT_1458cee98;
    float xmm1 = DAT_145b5b6d0;

    ProcessLists_UpdateGlobalEffects(rcx, xmm1);
}
}   // namespace f4m_140cbe170

// @f4 0x140cbe180
// JobListManager::UpdateProcessListsMagicEffects   joblistmanager.cpp:1318
namespace f4m_140cbe190 {
extern "C" {
    extern void* DAT_1458cee98;
    extern float DAT_145b5b6d0;
}

extern "C" void ProcessLists_UpdateMagicEffects(void* rcx, float xmm1);

void JobListManager_UpdateProcessListsMagicEffects() {
    void* rcx = DAT_1458cee98;
    float xmm1 = DAT_145b5b6d0;

    ProcessLists_UpdateMagicEffects(rcx, xmm1);
}
}   // namespace f4m_140cbe190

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

// @f4 0x140cbe280
// JobListManager::AudioUpdate   joblistmanager.cpp:1355
namespace f4m_140cbe290 {
extern void* appMain;
void Main_OnIdle_UpdateAudio(void*);

void JobListManager_AudioUpdate()
{
    Main_OnIdle_UpdateAudio(appMain);
}
}   // namespace f4m_140cbe290

// @f4 0x140cbe2a0
// JobListManager::QueuedDetection   joblistmanager.cpp:1360
namespace f4m_140cbe2b0 {
void ActorKnowledge_UpdateQueuedDetectionListeners();

void JobListManager_QueuedDetection(void)
{
    ActorKnowledge_UpdateQueuedDetectionListeners();
    return;
}
}   // namespace f4m_140cbe2b0

// @f4 0x140cbe500
// JobListManager::FillCellAttachJobList   joblistmanager.cpp:1485
namespace f4m_140cbe510 {
extern "C" {
    extern uint32_t JobListManager_CellAttachJobListIndex;
    extern void* JobListManager_pJobListA;
    extern void TESObjectCELL_DispatchQueuedChildAttachesToJobs(void* rcx);
}

void JobListManager_FillCellAttachJobList() {
    uint32_t index = JobListManager_CellAttachJobListIndex;
    void** base_ptr = (void**)JobListManager_pJobListA;
    void* rcx = base_ptr[index];

    TESObjectCELL_DispatchQueuedChildAttachesToJobs(rcx);
}
}   // namespace f4m_140cbe510

// @f4 0x140cbe520
// JobListManager::ResetDynamicJobLists   joblistmanager.cpp:1494
namespace f4m_140cbe530 {
uint64_t BSJobs_JobList_Wait(uint64_t);

extern uint32_t JobListManager_ActorProcessJobListIndex;
extern uint64_t JobListManager_pJobListA;
extern uint32_t JobListManager_ActorRagdollVelocityUpdateListIndex;
extern uint32_t JobListManager_CellAttachJobListIndex;
extern uint32_t JobListManager_DynamicJobListIndex;

void JobListManager_ResetDynamicJobLists()
{
    const uint32_t value1 = JobListManager_ActorProcessJobListIndex;
    const uint64_t value2 = JobListManager_pJobListA;
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + (static_cast<uint64_t>(value1) * 8));
    BSJobs_JobList_Wait(value3);
    const uint32_t value5 = JobListManager_ActorRagdollVelocityUpdateListIndex;
    const uint64_t value6 = JobListManager_pJobListA;
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value6 + (static_cast<uint64_t>(value5) * 8));
    BSJobs_JobList_Wait(value7);
    const uint32_t value9 = JobListManager_CellAttachJobListIndex;
    const uint64_t value10 = JobListManager_pJobListA;
    const uint64_t value11 = *reinterpret_cast<const uint64_t*>(value10 + (static_cast<uint64_t>(value9) * 8));
    BSJobs_JobList_Wait(value11);
    const uint32_t value13 = JobListManager_DynamicJobListIndex;
    const uint64_t value14 = JobListManager_pJobListA;
    const uint64_t value15 = *reinterpret_cast<const uint64_t*>(value14 + (static_cast<uint64_t>(value13) * 8));
    BSJobs_JobList_Wait(value15);
    return;
}
}   // namespace f4m_140cbe530

// @f4 0x140cbe590
// JobListManager::AllRenderEndJob   joblistmanager.cpp:1538
namespace f4m_140cbe5a0 {
void Main_StartOfFrameUpdate(char*);
void JobListManager_ActorAndCellUpdates(uint32_t);
void BSThreadStagesManager_WaitOnThreadStage(uint32_t, uint32_t);
extern char* appMain;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void JobListManager_AllRenderEndJob()
{
    char* value1 = appMain;
    Main_StartOfFrameUpdate(value1);
    JobListManager_ActorAndCellUpdates(0);
    uint32_t value4 = 6 - 5;
    BSThreadStagesManager_WaitOnThreadStage(value4, 6);
}
}   // namespace f4m_140cbe5a0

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

// @f4 0x140cbe640
// JobListManager::SerializePipboyChanges   joblistmanager.cpp:1581
namespace f4m_140cbe650 {
struct FUN_140cbe650_Object;
extern FUN_140cbe650_Object* DAT_145a5fe10; // a global singleton
void PipboyCompanionService_SendDataUpdate(FUN_140cbe650_Object* object);

// Reasoned: calls PipboyCompanionService_SendDataUpdate on the singleton when it exists.
void JobListManager_SerializePipboyChanges()
{
    if (DAT_145a5fe10)
        PipboyCompanionService_SendDataUpdate(DAT_145a5fe10);
}
}   // namespace f4m_140cbe650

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

// @f4 0x140cbe890
// <lambda_a348a1d240672d790417cf40b4af3d87>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140cbe8a0 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_a348a1d2_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140cbe8a0

// @f4 0x140cbe910
// <lambda_f00490970f2cc2442c2c6027a460df0b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140cbe920 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_f0049097_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140cbe920

// @f4 0x140cbe990
// <lambda_cdb1f2f4d02f7effcf4db8f0b0b81ebb>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140cbe9a0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_cdb1f2f4_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140cbe9a0

// @f4 0x140cbea10
// <lambda_ad93d846fd9d97428a072b0b56293827>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140cbea20 {
extern unsigned char* DAT_1458d0800;
void BSResource_Streamer_RescheduleEntry_4(void* apList, void* apObject, unsigned int auiValue);

bool lambda_ad93d846_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_4(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140cbea20

// @f4 0x140cbea90
// <lambda_e8fbcecc433484616192df11008382e4>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140cbeaa0 {
extern unsigned char* DAT_1458cf070;
void BSResource_Streamer_RescheduleEntry_5(void* apList, void* apObject, unsigned int auiValue);

bool lambda_e8fbcecc_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_5(DAT_1458cf070 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140cbeaa0

// @f4 0x140cbeb10
// <lambda_1d1cdcb257793d0dc070ed10130ecffc>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140cbeb20 {
extern unsigned char* DAT_1458d08a8;
void BSResource_Streamer_RescheduleEntry_6(void* apList, void* apObject, unsigned int auiValue);

bool lambda_1d1cdcb2_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_6(DAT_1458d08a8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140cbeb20

// @f4 0x140cbeb90
// <lambda_9a0bb38aa7a133e35bc83aa45fc46f15>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140cbeba0 {
extern unsigned char* DAT_1458d08a0;
void BSResource_Streamer_RescheduleEntry_7(void* apList, void* apObject, unsigned int auiValue);

bool lambda_9a0bb38a_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_7(DAT_1458d08a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140cbeba0

// @f4 0x140cbec20
// <lambda_3cee8ed9900e418673f775b7b16b16c0>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140cbec30 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140cbec30 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140cbec30 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140cbec30* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140cbec30* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_3cee8ed9_op_call(void* context, Entry140cbec30** item)
{
    EntryManager140cbec30* manager = DAT_1438ccfd0;
    Entry140cbec30* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140cbec30

// @f4 0x140cbec70
// <lambda_3cee8ed9900e418673f775b7b16b16c0>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140cbec80 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_3cee8ed9(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140cbec80

// @f4 0x140cbecf0
// <lambda_9e74b186da6ed6a041f12ca7f4df234d>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140cbed00 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_9e74b186_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140cbed00

// @f4 0x140cbed10
// <lambda_9e74b186da6ed6a041f12ca7f4df234d>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140cbed20 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_9e74b186(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140cbed20

// @f4 0x140cbed40
// <lambda_e1059a6a438b14135ec79f510dc109c5>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140cbed50 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_e1059a6a_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140cbed50

// @f4 0x140cbed90
// <lambda_e1059a6a438b14135ec79f510dc109c5>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140cbeda0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_e1059a6a(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140cbeda0

// @f4 0x140cbedf0
// <lambda_ad7a689b6258602c827efddc848e8fc5>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140cbee00 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force_2(void* database, void** handle);

bool lambda_ad7a689b_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_2(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_140cbee00

// @f4 0x140cbee10
// <lambda_ad7a689b6258602c827efddc848e8fc5>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140cbee20 {
extern void* DAT_1458d0800;
void BSResource_EntryDB_Force_2(void* apManager, void* apArg);

bool lambda_ad7a689b(void* apArg)
{
	BSResource_EntryDB_Force_2(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_140cbee20

// @f4 0x140cbee40
// <lambda_a231e2849dca5a9dbecbcb6bb5a37d18>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140cbee50 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void BSResource_EntryDB_Force_3(void* database, void** handle);

bool lambda_a231e284_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_3(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_140cbee50

// @f4 0x140cbee60
// <lambda_a231e2849dca5a9dbecbcb6bb5a37d18>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140cbee70 {
extern void* DAT_1458cf070;
void BSResource_EntryDB_Force_3(void* apManager, void* apArg);

bool lambda_a231e284(void* apArg)
{
	BSResource_EntryDB_Force_3(DAT_1458cf070, apArg);
	return true;
}
}   // namespace f4m_140cbee70

// @f4 0x140cbef70
// <lambda_442e236275db14ec2f8f36f527e361fb>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140cbef80 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140cbef80 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140cbef80 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140cbef80* DAT_1458d08a8;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_3(void* list, Entry140cbef80* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_442e2362_op_call(void* context, Entry140cbef80** item)
{
    EntryManager140cbef80* manager = DAT_1458d08a8;
    Entry140cbef80* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_3(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140cbef80

// @f4 0x140cbefc0
// <lambda_442e236275db14ec2f8f36f527e361fb>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140cbefd0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458d08a8;

void BSResource_EntryDBBase_ForceLoadEntry_3(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_442e2362(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458d08a8);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_3(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140cbefd0
