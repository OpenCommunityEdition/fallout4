#include "f4_common.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <atomic>
#include <intrin.h>
#include <new>
#include "BSTArray.h"
#include "BSFixedString.h"
#include <type_traits>
#include "MemoryManager.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSPointerHandle.h"
#include "TESObjectREFR.h"
#include <string.h>
#include <stdlib.h>

// @f4 0x140cbc150
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140cbc160 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140cbc160

// @f4 0x140cbc1a0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140cbc1b0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140cbc1b0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140cbc1b0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140cbc1b0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140cbc1b0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry140cbc1b0** item)
{
    EntryManager140cbc1b0* manager = DAT_1458cd0a0;
    Entry140cbc1b0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140cbc1b0

// @f4 0x140cbc210
// JobListManager::QNumJobListManagerThreads   joblistmanager.cpp:1722
namespace f4m_140cbc220 {
extern int numJobsListManagerThreadsC;
extern int DAT_145a6bd84;

int JobListManager_QNumJobListManagerThreads()
{
    if ((DAT_145a6bd84 & 1) == 0)
    {
        DAT_145a6bd84 = DAT_145a6bd84 | 1;
        numJobsListManagerThreadsC = 6;
        return 6;
    }
    else
    {
        return numJobsListManagerThreadsC;
    }
}
}   // namespace f4m_140cbc220

// @f4 0x140cbce60
// JobListManager::CheckState   joblistmanager.cpp:591
namespace f4m_140cbce70 {
struct FUN_140cbce70_State
{
    uint8_t unk00[0x68];
    int32_t mode; // 0x68
};

extern FUN_140cbce70_State* DAT_145a6bd88;

// Reasoned: whether the current mode is the given one (0 means any mode).
char JobListManager_CheckState(int32_t mode)
{
    FUN_140cbce70_State* state = DAT_145a6bd88;
    if (state)
    {
        if (mode == 0)
            return state->mode != mode;
        return state->mode == mode;
    }
    return false;
}
}   // namespace f4m_140cbce70

// @f4 0x140cbce90
// JobListManager::SetLoading   joblistmanager.cpp:531
namespace f4m_140cbcea0 {
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* handle);
extern "C" __declspec(dllimport) uint32_t __stdcall WaitForSingleObjectEx(void* handle, uint32_t milliseconds, int alertable);
extern "C" __declspec(dllimport) uint32_t __stdcall GetCurrentThreadId();

struct JobListState {
    char pad_00[0x58];
    void* wakeEvent;
    void* idleEvent;
    uint32_t state;
};

struct MenuManager {
    char pad_00[0x1d8];
    BSSpinLock messageLock;
};

extern JobListState* DAT_145a6bd88;
extern MenuManager* DAT_1458d0898;

void JobListManager_SetLoading(bool loading)
{
    if (loading) {
        JobListState* jobs = DAT_145a6bd88;
        if (jobs->state == 0) {
            jobs->state = 2;
            SetEvent(jobs->wakeEvent);
        }
        return;
    }

    MenuManager* menus = DAT_1458d0898;
    bool held = menus->messageLock.owningThread == GetCurrentThreadId();
    if (held) {
        DAT_1458d0898->messageLock.Unlock();
    }
    JobListState* jobs = DAT_145a6bd88;
    if (jobs->state == 2) {
        jobs->state = 0;
        WaitForSingleObjectEx(jobs->idleEvent, 0xffffffff, 0);
    }
    if (held) {
        DAT_1458d0898->messageLock.Lock();
    }
}
}   // namespace f4m_140cbcea0

// @f4 0x140cbcf60
// JobListManager::StartThreads   joblistmanager.cpp:599
namespace f4m_140cbcf70 {
extern char* DAT_145a6bd88;
extern void* imp_SetEvent;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void JobListManager_StartThreads()
{
    char* value1 = DAT_145a6bd88;
    if (value1 != 0) {
        uint32_t value2 = *reinterpret_cast<uint32_t*>((value1 + 0x68));
        if (value2 == 0) {
            *reinterpret_cast<uint32_t*>((value1 + 0x68)) = 1;
            char* value3 = *reinterpret_cast<char**>((value1 + 0x58));
            reinterpret_cast<void (*)(char*)>(imp_SetEvent)(value3);
        }
        return;
    }
}
}   // namespace f4m_140cbcf70

// @f4 0x140cbcf90
// JobListManager::WaitForThreads   joblistmanager.cpp:610
namespace f4m_140cbcfa0 {
extern char* DAT_145a6bd88;
extern void* imp_WaitForSingleObjectEx;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void JobListManager_WaitForThreads(char* arg0, uint32_t arg1)
{
    char* value1 = DAT_145a6bd88;
    if (value1 != 0) {
        uint32_t value2 = *reinterpret_cast<uint32_t*>((value1 + 0x68));
        if (value2 == 1) {
            *reinterpret_cast<uint32_t*>((value1 + 0x68)) = 0;
            char* value3 = *reinterpret_cast<char**>((value1 + 0x60));
            uint32_t value4 = arg1 | 0xffffffff;
            reinterpret_cast<void (*)(char*, uint32_t, uint32_t)>(imp_WaitForSingleObjectEx)(value3, value4, 0);
        }
        return;
    }
}
}   // namespace f4m_140cbcfa0

// @f4 0x140cbcfd0
// JobListManager::Reset   joblistmanager.cpp:1505
namespace f4m_140cbcfe0 {
uint64_t BSJobs_JobList_Reset(uint64_t);
uint64_t CELLJobs_Clear(uint32_t);
uint64_t ProcessLists_ResetJobs();
uint64_t ResetParticleUpdates();

extern uint32_t JobListManager_ActorProcessJobListIndex;
extern uint64_t JobListManager_pJobListA;
extern uint32_t JobListManager_ActorRagdollVelocityUpdateListIndex;
extern uint32_t JobListManager_CellAttachJobListIndex;
extern uint32_t JobListManager_DynamicJobListIndex;

uint64_t JobListManager_Reset()
{
    const uint32_t value1 = JobListManager_ActorProcessJobListIndex;
    const uint64_t value2 = JobListManager_pJobListA;
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + (static_cast<uint64_t>(value1) * 8));
    BSJobs_JobList_Reset(value3);
    const uint32_t value5 = JobListManager_ActorRagdollVelocityUpdateListIndex;
    const uint64_t value6 = JobListManager_pJobListA;
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value6 + (static_cast<uint64_t>(value5) * 8));
    BSJobs_JobList_Reset(value7);
    const uint32_t value9 = JobListManager_CellAttachJobListIndex;
    const uint64_t value10 = JobListManager_pJobListA;
    const uint64_t value11 = *reinterpret_cast<const uint64_t*>(value10 + (static_cast<uint64_t>(value9) * 8));
    BSJobs_JobList_Reset(value11);
    const uint32_t value13 = JobListManager_DynamicJobListIndex;
    const uint64_t value14 = JobListManager_pJobListA;
    const uint64_t value15 = *reinterpret_cast<const uint64_t*>(value14 + (static_cast<uint64_t>(value13) * 8));
    BSJobs_JobList_Reset(value15);
    CELLJobs_Clear(0);
    ProcessLists_ResetJobs();
    return ResetParticleUpdates();
}
}   // namespace f4m_140cbcfe0

// @f4 0x140cbd080
// JobListManager::PlayerCharacterUpdateTimers   joblistmanager.cpp:1111
namespace f4m_140cbd090 {
extern "C" float VATS_GetPlayerUpdateMult(void* self);
extern "C" void PlayerCharacter_UpdateTimers(void* self, float value);
extern "C" void* DAT_1458e2a30;
extern "C" void* pPlayer;
extern "C" float DAT_145b5b6d0;

extern "C" void JobListManager_PlayerCharacterUpdateTimers()
{
    void* a = DAT_1458e2a30;
    void* b = pPlayer;
    float scale = DAT_145b5b6d0;
    float v = VATS_GetPlayerUpdateMult(a) * scale;
    PlayerCharacter_UpdateTimers(b, v);
}
}   // namespace f4m_140cbd090

// @f4 0x140cbd0d0
// JobListManager::PlayerCharacterUpdateNearbyMapMarkers   joblistmanager.cpp:1116
namespace f4m_140cbd0e0 {
extern void* pPlayer;
void PlayerCharacter_UpdateNearbyMapMarkers(void*);

void JobListManager_PlayerCharacterUpdateNearbyMapMarkers()
{
    PlayerCharacter_UpdateNearbyMapMarkers(pPlayer);
}
}   // namespace f4m_140cbd0e0

// @f4 0x140cbd0f0
// JobListManager::ServingThread::RunSingleJob   joblistmanager.cpp:1916
namespace f4m_140cbd100 {
// addr: 0x140cbd100
// src: PC_PDB_2019 0x140cbd100
// src: public symbol name, PC_PDB_2019 0x140cbd100

extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* h, unsigned long ms, int alertable);

// BSJobs::JobList
struct JobList_140cbd100 {
    uint8_t pad00[8];
    void* hEvent;
    void (**pCallback)(void*);
    // GetNumPendingJobsInList
    unsigned int BSJobs_JobList_GetNumPendingJobsInList() const;
    // Submit
    void BSJobs_JobList_Submit(JobList_140cbd100* apList, bool abFlag);
};

extern JobList_140cbd100** JobListManager_pJobListA;
extern uint32_t DAT_145a6bd50;

struct ServingThread_140cbd100 {
    uint8_t pad[0x6d];
    bool bProcessing;
    void JobListManager_ServingThread_RunSingleJob(uint32_t auiJobIndex);
};

void ServingThread_140cbd100::JobListManager_ServingThread_RunSingleJob(uint32_t auiJobIndex) {
    bProcessing = true;
    if (auiJobIndex < DAT_145a6bd50) {
        if (JobListManager_pJobListA[auiJobIndex]->BSJobs_JobList_GetNumPendingJobsInList()) {
            JobList_140cbd100* pList = JobListManager_pJobListA[auiJobIndex];
            pList->BSJobs_JobList_Submit(0, false);
            WaitForSingleObjectEx(pList->hEvent, 0xFFFFFFFF, 0);
            if (pList->pCallback) (*pList->pCallback)(0);
        }
        bProcessing = false;
    } else {
        bProcessing = false;
    }
}
}   // namespace f4m_140cbd100

// @f4 0x140cbd2a0
// JobListManager::WaterAudio   joblistmanager.cpp:622
namespace f4m_140cbd2b0 {
struct FUN_140cbd2b0_Object;
extern FUN_140cbd2b0_Object* DAT_145a57a20; // a global singleton
void BGSWaterAudio_UpdateExteriorAutoWaterAudio(FUN_140cbd2b0_Object* object);

// Reasoned: calls BGSWaterAudio_UpdateExteriorAutoWaterAudio on the singleton when it exists.
void JobListManager_WaterAudio()
{
    if (DAT_145a57a20)
        BGSWaterAudio_UpdateExteriorAutoWaterAudio(DAT_145a57a20);
}
}   // namespace f4m_140cbd2b0

// @f4 0x140cbd2c0
// JobListManager::TextureUpdate   joblistmanager.cpp:631
namespace f4m_140cbd2d0 {
void Main_UpdateTextures(float value);

void JobListManager_TextureUpdate()
{
    Main_UpdateTextures(0.0f);
}
}   // namespace f4m_140cbd2d0

// @f4 0x140cbd2d0
// JobListManager::UIJob   joblistmanager.cpp:637
namespace f4m_140cbd2e0 {
extern unsigned char TES_bLoadingMenuOpen;
extern void* DAT_1458d0898;
extern void* DAT_1458d0ad8;
extern void* DAT_1459d9dd0;
extern void* DAT_145a5fa60;
extern void* DAT_145a67210;
void PipboyCompanionService_Update();
void PipboyManager_Update(void*);
void BSInputEventQueue_StartInputProcessing(void*, void*);
void BSThreadStagesManager_SetThreadStage(int);
void UI_ProcessMessages(void*);
void UI_AdvanceMenus(void*);

void JobListManager_UIJob()
{
    if (TES_bLoadingMenuOpen == 0)
    {
        BSInputEventQueue_StartInputProcessing(DAT_145a5fa60, DAT_1458d0ad8);
        BSInputEventQueue_StartInputProcessing(DAT_145a5fa60, DAT_145a67210);
        BSInputEventQueue_StartInputProcessing(DAT_145a5fa60, DAT_1458d0898);
        PipboyManager_Update(DAT_1459d9dd0);
        PipboyCompanionService_Update();
        UI_ProcessMessages(DAT_1458d0898);
        UI_AdvanceMenus(DAT_1458d0898);
    }
    BSThreadStagesManager_SetThreadStage(1);
}
}   // namespace f4m_140cbd2e0

// @f4 0x140cbd360
// JobListManager::CombatManager   joblistmanager.cpp:674
namespace f4m_140cbd370 {
extern void* DAT_1459d9dc8;
void CombatManager_Update(void*, int);

void JobListManager_CombatManager()
{
    CombatManager_Update(DAT_1459d9dc8, 0);
}
}   // namespace f4m_140cbd370

// @f4 0x140cbd380
// JobListManager::AnimationObjects   joblistmanager.cpp:681
namespace f4m_140cbd390 {
extern void* DAT_1459d75c0;
void AnimationObjects_Update(void*);

void JobListManager_AnimationObjects()
{
    AnimationObjects_Update(DAT_1459d75c0);
}
}   // namespace f4m_140cbd390

// @f4 0x140cbd3a0
// JobListManager::ClonePools   joblistmanager.cpp:687
namespace f4m_140cbd3b0 {
extern void* DAT_1458d4bf0;
void BSClonePools_Update(void*);

void JobListManager_ClonePools()
{
    BSClonePools_Update(DAT_1458d4bf0);
}
}   // namespace f4m_140cbd3b0

// @f4 0x140cbd3c0
// JobListManager::BreakableFXManager   joblistmanager.cpp:693
namespace f4m_140cbd3d0 {
void BreakableFXManager_Update();

void JobListManager_BreakableFXManager(void)
{
    BreakableFXManager_Update();
    return;
}
}   // namespace f4m_140cbd3d0

// @f4 0x140cbd3d0
// JobListManager::HazardManager   joblistmanager.cpp:699
namespace f4m_140cbd3e0 {
extern void* DAT_145a6bd90;
void Hazard_Manager_Update(void*);

void JobListManager_HazardManager()
{
    Hazard_Manager_Update(DAT_145a6bd90);
}
}   // namespace f4m_140cbd3e0

// @f4 0x140cbd3f0
// JobListManager::NonActorMagicCaster   joblistmanager.cpp:705
namespace f4m_140cbd400 {
struct FUN_140cbd400_Manager;
struct FUN_140cbd400_Entry;
extern FUN_140cbd400_Manager* DAT_145a6ab60;
extern FUN_140cbd400_Entry** JobListManager_pJobListA;
extern uint32_t JobListManager_DynamicJobListIndex;
void NonActorMagicCaster_Manager_Update(FUN_140cbd400_Manager* manager, float time, FUN_140cbd400_Entry* entry);

// Reasoned: applies the current entry immediately.
void JobListManager_NonActorMagicCaster()
{
    NonActorMagicCaster_Manager_Update(DAT_145a6ab60, 0.0f, JobListManager_pJobListA[JobListManager_DynamicJobListIndex]);
}
}   // namespace f4m_140cbd400

// @f4 0x140cbd420
// JobListManager::Trees   joblistmanager.cpp:711
namespace f4m_140cbd430 {
extern void* appMain;
void Main_OnIdle_TreeUpdate(void*);

void JobListManager_Trees()
{
    Main_OnIdle_TreeUpdate(appMain);
}
}   // namespace f4m_140cbd430

// @f4 0x140cbd440
// JobListManager::MainRenderAEnd   joblistmanager.cpp:717
namespace f4m_140cbd450 {
struct SnapshotPoint3 {
  float x;
  float y;
  float z;
};
struct ReferencePositionSnapshot {
  SnapshotPoint3 position;
  SnapshotPoint3 rotation;
  uint32_t state;
  void *parent;
  void *context;
};
static_assert(sizeof(ReferencePositionSnapshot) == 0x30,
              "reference snapshot layout");
extern void *pPlayer;
extern void *BSTSingletonImplicit_QInstance();
extern void MemoryLevelManager_CheckMemoryLevel(void *manager, bool enabled);
extern bool Workshop_QEnabled();
extern void Workshop_ContextData_ctor(ReferencePositionSnapshot *snapshot, void *reference);
extern void Workshop_Update(ReferencePositionSnapshot *snapshot);
extern void BSThreadStagesManager_SetThreadStage(uint32_t operation);
extern void Workshop_UpdateOffline();
// src: reasoned — applies a reference-position snapshot when the active mode
// permits it.
void ApplyCurrentReferenceSnapshot() {
  MemoryLevelManager_CheckMemoryLevel(BSTSingletonImplicit_QInstance(), true);
  if (Workshop_QEnabled()) {
    ReferencePositionSnapshot snapshot;
    Workshop_ContextData_ctor(&snapshot, pPlayer);
    Workshop_Update(&snapshot);
    BSThreadStagesManager_SetThreadStage(3);
  } else {
    Workshop_UpdateOffline();
  }
}
}   // namespace f4m_140cbd450

// @f4 0x140cbd4a0
// JobListManager::AsyncCollisionQuery   joblistmanager.cpp:739
namespace f4m_140cbd4b0 {
char* TESObjectCELL_GetbhkWorld(char*);
void bhkCollisionQuery_Process(char*);
extern char* pPlayer;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void JobListManager_AsyncCollisionQuery()
{
    char* value1 = pPlayer;
    char* value2 = *reinterpret_cast<char**>((value1 + 0xB8));
    if (value2 != 0) {
        char* result3 = TESObjectCELL_GetbhkWorld(value2);
        if (result3 != 0) {
            bhkCollisionQuery_Process(result3);
        }
        return;
    }
}
}   // namespace f4m_140cbd4b0

// @f4 0x140cbd4e0
// JobListManager::TESAnimations   joblistmanager.cpp:752
namespace f4m_140cbd4f0 {
// The four-field block passed to the two exchange routines.  src: reasoned name
struct Params {
    float a;      // +0x00
    float b;      // +0x04
    void* p1;     // +0x08
    void* p2;     // +0x10
};

extern "C" float Main_fFrameAnimTime;
extern "C" float fCellAppTime;
extern "C" void** JobListManager_pJobListA;
extern "C" uint32_t JobListManager_ActorProcessJobListIndex;
extern "C" uint32_t JobListManager_DynamicJobListIndex;
extern "C" void* DAT_1458d32f0;
extern "C" void* tes_f;

extern "C" void JobListManager_UIJob();
extern "C" void JobListManager_AsyncCollisionQuery();
extern "C" char DAT_142d35498[];

extern "C" void BSJobs_JobList_AddJob(void* entry, void* callback, int32_t zero, void* data);
extern "C" void Projectile_Manager_Update(void* owner, Params* params);
extern "C" void TES_RunAnimations(void* owner, Params* params);
extern "C" void BSThreadStagesManager_SetThreadStage(int32_t eventId);

// Fills the exchange parameters from the global table and runs the handlers.
// src: reasoned name
void JobListManager_TESAnimations(void)
{
    Params params = { Main_fFrameAnimTime, fCellAppTime };

    void** table = JobListManager_pJobListA;
    params.p1 = table[JobListManager_ActorProcessJobListIndex];
    params.p2 = table[JobListManager_DynamicJobListIndex];

    BSJobs_JobList_AddJob(params.p1, &JobListManager_UIJob, 0, DAT_142d35498);
    BSJobs_JobList_AddJob(params.p2, &JobListManager_AsyncCollisionQuery, 0, 0);

    Projectile_Manager_Update(DAT_1458d32f0, &params);
    TES_RunAnimations(tes_f, &params);
    BSThreadStagesManager_SetThreadStage(2);
}
}   // namespace f4m_140cbd4f0

// @f4 0x140cbd5a0
// JobListManager::AnimsAndEffects   joblistmanager.cpp:779
namespace f4m_140cbd5b0 {
extern void* appMain;
void Main_OnIdle_UpdateAnimationsAndEffects(void*);

void JobListManager_AnimsAndEffects()
{
    Main_OnIdle_UpdateAnimationsAndEffects(appMain);
}
}   // namespace f4m_140cbd5b0

// @f4 0x140cbd5c0
// JobListManager::Dismemberments   joblistmanager.cpp:787
namespace f4m_140cbd5d0 {
extern void* DAT_1458d4660;
extern void* DAT_1458d4bd0;

void BGSDismembermentManager_ProcessQueuedPostDismemberments(void*);
void BGSDismembermentManager_ProcessQueuedDismemberments(void*);
void BGSDecalManager_ProcessQueuedSkinnedDecals(void*);

struct DismembermentManager {
    uint8_t pad0[0x82c0];
    volatile uint64_t field82c0; // +0x82c0
    uint8_t pad1[0x78];
    volatile uint64_t field8340; // +0x8340
};

void JobListManager_Dismemberments()
{
    if (DAT_1458d4bd0 != 0) {
        BGSDismembermentManager_ProcessQueuedPostDismemberments(DAT_1458d4bd0);
        BGSDismembermentManager_ProcessQueuedDismemberments(DAT_1458d4bd0);
        if (DAT_1458d4660 != 0) {
            std::atomic_signal_fence(std::memory_order_seq_cst);
            DismembermentManager* mgr = (DismembermentManager*)DAT_1458d4bd0;
            uint64_t a = mgr->field8340;
            uint64_t b = mgr->field82c0;
            if (a == b) {
                return BGSDecalManager_ProcessQueuedSkinnedDecals(DAT_1458d4660);
            }
        }
    }
}
}   // namespace f4m_140cbd5d0

// @f4 0x140cbd630
// JobListManager::OkToRender   joblistmanager.cpp:809
namespace f4m_140cbd640 {
void BSThreadStagesManager_SetThreadStage(int reason);

void JobListManager_OkToRender()
{
	BSThreadStagesManager_SetThreadStage(0);
}
}   // namespace f4m_140cbd640

// @f4 0x140cbd640
// JobListManager::_FootIKReset   joblistmanager.cpp:815
namespace f4m_140cbd650 {
extern void* DAT_1459d7600;
void BGSFootIkRaycastInterfaceDB_ResetFootIKCastResults(void*);

void JobListManager_FootIKReset()
{
    BGSFootIkRaycastInterfaceDB_ResetFootIKCastResults(DAT_1459d7600);
}
}   // namespace f4m_140cbd650

// @f4 0x140cbd660
// JobListManager::SkyUD   joblistmanager.cpp:823
namespace f4m_140cbd670 {
extern void* appMain;
void Main_OnIdle_UpdateSky(void*);

void JobListManager_SkyUD()
{
    Main_OnIdle_UpdateSky(appMain);
}
}   // namespace f4m_140cbd670

// @f4 0x140cbd680
// JobListManager::PollControls   joblistmanager.cpp:828
namespace f4m_140cbd690 {
extern void* appMain;
void Main_OnIdle_PollControls(void*);

void JobListManager_PollControls()
{
    Main_OnIdle_PollControls(appMain);
}
}   // namespace f4m_140cbd690

// @f4 0x140cbd6a0
// JobListManager::UpdatePlayer   joblistmanager.cpp:833
namespace f4m_140cbd6b0 {
extern void* appMain;
void Main_OnIdle_UpdatePlayer(void*);

void JobListManager_UpdatePlayer()
{
    Main_OnIdle_UpdatePlayer(appMain);
}
}   // namespace f4m_140cbd6b0

// @f4 0x140cbd6c0
// JobListManager::Detection   joblistmanager.cpp:840
namespace f4m_140cbd6d0 {
extern void* DAT_145a59110;
extern void* pDetectionManager;
void AttractionObjectLOSManager_ProcessAttractionObjectLOSQueue(void*);
void DetectionManager_RunDetection(void*);

void JobListManager_Detection()
{
    DetectionManager_RunDetection(pDetectionManager);
    AttractionObjectLOSManager_ProcessAttractionObjectLOSQueue(DAT_145a59110);
}
}   // namespace f4m_140cbd6d0

// @f4 0x140cbd6f0
// JobListManager::Destructible   joblistmanager.cpp:848
namespace f4m_140cbd700 {
void BGSDestructibleObjectForm_UpdateDestructibleObjects();

void JobListManager_Destructible(void)
{
    BGSDestructibleObjectForm_UpdateDestructibleObjects();
    return;
}
}   // namespace f4m_140cbd700

// @f4 0x140cbd700
// JobListManager::AutoAim_PickRef   joblistmanager.cpp:858
namespace f4m_140cbd710 {
struct Manager;
extern Manager* pPlayer;

bool Workshop_QEnabled() throw();
void PlayerCharacter_UpdateAutoAimActor(Manager* manager, float value, uint32_t flags) throw();
void PlayerCharacter_UpdateHomingTargetActor(Manager* manager) throw();
void PlayerCharacter_UpdatePickRef(Manager* manager) throw();

struct Scratch {
    Scratch(Manager* manager) throw();
    ~Scratch() throw();
    uint64_t state[5];
};

void Workshop_ContextData_ctor(Scratch* scratch, Manager* manager) throw();
void Workshop_UpdateForegroundReferenceJob(Scratch* scratch) throw();

Scratch::Scratch(Manager* manager) throw()
{
    Workshop_ContextData_ctor(this, manager);
}

Scratch::~Scratch() throw()
{
    Workshop_UpdateForegroundReferenceJob(this);
}

void JobListManager_AutoAim_PickRef()
{
    if (Workshop_QEnabled()) {
        {
            Scratch scratch(pPlayer);
        }
    } else {
        PlayerCharacter_UpdateAutoAimActor(pPlayer, 0.0f, 0);
        PlayerCharacter_UpdateHomingTargetActor(pPlayer);
    }
    PlayerCharacter_UpdatePickRef(pPlayer);
}
}   // namespace f4m_140cbd710

// @f4 0x140cbd770
// JobListManager::QuestsForEvents   joblistmanager.cpp:881
namespace f4m_140cbd780 {
extern "C" {
    extern uint32_t JobListManager_AfterPhysicsJobListIndex;
    extern void* JobListManager_pJobListA;
    extern void* DAT_1458d0778;
}

extern "C" void BGSStoryTeller_FindQuestsForEventsAndUpdate(void* rcx, void* rdx);

void JobListManager_QuestsForEvents() {
    uint32_t index = JobListManager_AfterPhysicsJobListIndex;
    void** array = (void**)JobListManager_pJobListA;
    void* rcx = DAT_1458d0778;
    void* rdx = array[index];

    BGSStoryTeller_FindQuestsForEventsAndUpdate(rcx, rdx);
}
}   // namespace f4m_140cbd780

// @f4 0x140cbd7a0
// JobListManager::MovementAvoidBox   joblistmanager.cpp:891
namespace f4m_140cbd7b0 {
extern void* DAT_145a6bda8;
void MovementAvoidBoxManager_Update(void*);

void JobListManager_MovementAvoidBox()
{
    MovementAvoidBoxManager_Update(DAT_145a6bda8);
}
}   // namespace f4m_140cbd7b0

// @f4 0x140cbd7c0
// JobListManager::RagdollAnim   joblistmanager.cpp:900
namespace f4m_140cbd7d0 {
extern "C" {
    extern uint32_t JobListManager_ActorRagdollVelocityUpdateListIndex;
    extern void* JobListManager_pJobListA;
    extern void* DAT_1458cee98;
}

extern "C" void ProcessLists_RunActorPrePhysicsUpdates(void* rcx, void* rdx);

void JobListManager_RagdollAnim() {
    uint32_t index = JobListManager_ActorRagdollVelocityUpdateListIndex;
    void** array = (void**)JobListManager_pJobListA;
    void* rcx = DAT_1458cee98;
    void* rdx = array[index];

    ProcessLists_RunActorPrePhysicsUpdates(rcx, rdx);
}
}   // namespace f4m_140cbd7d0

// @f4 0x140cbd7f0
// JobListManager::WaitDecals   joblistmanager.cpp:907
namespace f4m_140cbd800 {
void BSThreadStagesManager_WaitOnThreadStage(uint32_t, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void JobListManager_WaitDecals()
{
    uint32_t value1 = 2 - 1;
    BSThreadStagesManager_WaitOnThreadStage(value1, 2);
}
}   // namespace f4m_140cbd800

// @f4 0x140cbd810
// JobListManager::RunDeferredHavokPhysicsCommands   joblistmanager.cpp:943
namespace f4m_140cbd820 {
void hknpBSWorld_ProcessDeferredCommands();

void JobListManager_RunDeferredHavokPhysicsCommands(void)
{
    hknpBSWorld_ProcessDeferredCommands();
    return;
}
}   // namespace f4m_140cbd820

// @f4 0x140cbd820
// JobListManager::IO   joblistmanager.cpp:949
namespace f4m_140cbd830 {
extern void* appMain;
void Main_OnIdle_UpdateIOManager(void*);
void Main_OnIdle_UpdateMessageBox(void*);

void JobListManager_IO()
{
    Main_OnIdle_UpdateMessageBox(appMain);
    Main_OnIdle_UpdateIOManager(appMain);
}
}   // namespace f4m_140cbd830

// @f4 0x140cbd850
// JobListManager::VMUpdate   joblistmanager.cpp:956
namespace f4m_140cbd860 {
extern void* DAT_1458d3308;
extern uint32_t JobListManager_AfterPhysicsJobListIndex;
extern void** JobListManager_pJobListA;

struct SharedObject_140cbd860
{
    void** vtable;
    long refCount;
};

struct Manager_140cbd860
{
    uint64_t unk00[22];
    SharedObject_140cbd860* shared;
};

extern "C" void GameVM_Update(void* manager, float unused);

void JobListManager_VMUpdate()
{
    void* manager = DAT_1458d3308;
    GameVM_Update(manager, 0.0f);

    void* selected = JobListManager_pJobListA[JobListManager_AfterPhysicsJobListIndex];
    (void)selected;

    Manager_140cbd860* mgr = (Manager_140cbd860*)DAT_1458d3308;
    SharedObject_140cbd860* object = nullptr;
    SharedObject_140cbd860* current = mgr->shared;
    if (current != nullptr) {
        object = current;
        _InterlockedIncrement(&object->refCount);
    }

    void** vtable = object->vtable;
    ((void(*)(SharedObject_140cbd860*, void*))vtable[0x88 / 8])(object, selected);

    if (_InterlockedDecrement(&object->refCount) == 0)
        ((void(*)(SharedObject_140cbd860*, int))object->vtable[0])(object, 1);
}
}   // namespace f4m_140cbd860

// @f4 0x140cbd8d0
// JobListManager::VMRenderSafe   joblistmanager.cpp:970
namespace f4m_140cbd8e0 {
void GameVM_DispatchRenderSafeCalls(char*, float);
extern char* DAT_1458d3308;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void JobListManager_VMRenderSafe()
{
    char* value1 = DAT_1458d3308;
    GameVM_DispatchRenderSafeCalls(value1, 0.0f);
}
}   // namespace f4m_140cbd8e0

// @f4 0x140cbd8f0
// JobListManager::VMPostRender   joblistmanager.cpp:977
namespace f4m_140cbd900 {
extern void* DAT_1458d3308;
void GameVM_DispatchPostRenderCalls(void*, float);

void JobListManager_VMPostRender()
{
    GameVM_DispatchPostRenderCalls(DAT_1458d3308, 0.5f);
}
}   // namespace f4m_140cbd900

// @f4 0x140cbd910
// JobListManager::VMTasksToJobsPostRender   joblistmanager.cpp:984
namespace f4m_140cbd920 {
extern "C" void GameVM_DispatchPostRenderCalls(void* self, float value);
extern "C" void* DAT_1458d3308;
extern "C" float DAT_142c4b1a0;
extern "C" uint32_t JobListManager_DynamicJobListIndex;
extern "C" void** JobListManager_pJobListA;

struct RefCounted_140cbd920 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void JobListManager_VMTasksToJobsPostRender()
{
    GameVM_DispatchPostRenderCalls(DAT_1458d3308, DAT_142c4b1a0);
    void* rax = DAT_1458d3308;
    void* rcx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0xb0);
    void* rbx = nullptr;
    if (rcx != nullptr) {
        rbx = rcx;
        _InterlockedIncrement(&reinterpret_cast<RefCounted_140cbd920*>(rcx)->refCount);
    }
    uint32_t eax = JobListManager_DynamicJobListIndex;
    void** rdx = JobListManager_pJobListA;
    void** r8 = *reinterpret_cast<void***>(rbx);
    rdx = reinterpret_cast<void**>(rdx[eax]);
    reinterpret_cast<void(*)(void*, void**)>(r8[0x11])(rbx, rdx);
    if (_InterlockedDecrement(&reinterpret_cast<RefCounted_140cbd920*>(rbx)->refCount) == 0) {
        void** vtbl = *reinterpret_cast<void***>(rbx);
        reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rbx, 1);
    }
}
}   // namespace f4m_140cbd920

// @f4 0x140cbd990
// JobListManager::RepopulatePipboyItemCards   joblistmanager.cpp:993
namespace f4m_140cbd9a0 {
struct InventoryLookup;

struct InventoryDisplay
{
    InventoryLookup& Lookup()
    {
        return *reinterpret_cast<InventoryLookup*>(reinterpret_cast<uint8_t*>(this) + 0x358);
    }
};

extern InventoryDisplay* DAT_1458d0af0;
void PipboyInventoryData_RepopulateItemCards(InventoryLookup* lookup, bool clearEntries);

void JobListManager_RepopulatePipboyItemCards()
{
    PipboyInventoryData_RepopulateItemCards(&DAT_1458d0af0->Lookup(), true);
}
}   // namespace f4m_140cbd9a0

// @f4 0x140cbd9b0
// JobListManager::ApplyActorFootIKResults   joblistmanager.cpp:998
namespace f4m_140cbd9c0 {
extern void* DAT_1458cee98;
void ProcessLists_UpdateActorTransformWithFootIKResults(void*);

void JobListManager_ApplyActorFootIKResults()
{
    ProcessLists_UpdateActorTransformWithFootIKResults(DAT_1458cee98);
}
}   // namespace f4m_140cbd9c0

// @f4 0x140cbd9d0
// JobListManager::MiddleHighProcessLists   joblistmanager.cpp:1003
namespace f4m_140cbd9e0 {
extern void* appMain;
void Main_OnIdle_UpdateProcessLists(void*);

void JobListManager_MiddleHighProcessLists()
{
    Main_OnIdle_UpdateProcessLists(appMain);
}
}   // namespace f4m_140cbd9e0

// @f4 0x140cbd9f0
// JobListManager::LowProcessLists   joblistmanager.cpp:1010
namespace f4m_140cbda00 {
extern "C" {
    extern uint8_t* appMain;
    extern uint32_t Main_iSceneIsComplex;
    extern void* DAT_1458cee98;
    extern void ProcessLists_UpdateLowList(void* rcx);
}

extern "C" void JobListManager_LowProcessLists(void)
{
    uint8_t* base = appMain;

    if (base[0x1d0] != 0)
    {
        return;
    }

    if (base[0x2a] != 0)
    {
        return;
    }

    if (Main_iSceneIsComplex != 0)
    {
        return;
    }

    void* arg = DAT_1458cee98;
    ProcessLists_UpdateLowList(arg);
}
}   // namespace f4m_140cbda00

// @f4 0x140cbda30
// JobListManager::ProcessListsHelper   joblistmanager.cpp:1019
namespace f4m_140cbda40 {
extern "C" {
    extern uint8_t* appMain;
    extern uint32_t Main_iSceneIsComplex;
    extern void* DAT_1458cee98;
    extern void ProcessLists_UpdateLowListHelp(void* rcx);
}

extern "C" void JobListManager_ProcessListsHelper(void)
{
    uint8_t* base = appMain;

    if (base[0x1d0] != 0)
    {
        return;
    }

    if (base[0x2a] != 0)
    {
        return;
    }

    if (Main_iSceneIsComplex != 0)
    {
        return;
    }

    void* arg = DAT_1458cee98;
    ProcessLists_UpdateLowListHelp(arg);
}
}   // namespace f4m_140cbda40

// @f4 0x140cbda70
// JobListManager::ProcessListsRemoveStaleHandles   joblistmanager.cpp:1028
namespace f4m_140cbda80 {
extern void* DAT_1458cee98;
void ProcessLists_RemoveStaleHandles(void*);

void JobListManager_ProcessListsRemoveStaleHandles()
{
    ProcessLists_RemoveStaleHandles(DAT_1458cee98);
}
}   // namespace f4m_140cbda80

// @f4 0x140cbda90
// JobListManager::LowMovementMessages   joblistmanager.cpp:1035
namespace f4m_140cbdaa0 {
extern "C" {
    extern uint8_t* appMain;
    extern uint32_t Main_iSceneIsComplex;
    extern void* DAT_1458cee98;
    extern void ProcessLists_LowMovementMessages(void* rcx);
}

extern "C" void JobListManager_LowMovementMessages(void)
{
    uint8_t* base = appMain;

    if (base[0x1d0] != 0)
    {
        return;
    }

    if (base[0x2a] != 0)
    {
        return;
    }

    if (Main_iSceneIsComplex != 0)
    {
        return;
    }

    void* arg = DAT_1458cee98;
    ProcessLists_LowMovementMessages(arg);
}
}   // namespace f4m_140cbdaa0

// @f4 0x140cbdad0
// JobListManager::WaitMainSceneRenderFunc   joblistmanager.cpp:1045
namespace f4m_140cbdae0 {
void Main_OnIdle_AI(char*);
void BSThreadStagesManager_WaitOnThreadStage(uint32_t, uint32_t);
extern char* appMain;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void JobListManager_WaitMainSceneRenderFunc()
{
    char* value1 = appMain;
    Main_OnIdle_AI(value1);
    uint32_t value3 = 3 - 2;
    BSThreadStagesManager_WaitOnThreadStage(value3, 3);
}
}   // namespace f4m_140cbdae0

// @f4 0x140cbdb00
// JobListManager::Garbage   joblistmanager.cpp:1053
namespace f4m_140cbdb10 {
// src: reasoned name

void DeferredDeleter_Update();
void* NiObjectGarbage_Update();

void* JobListManager_Garbage()
{
    DeferredDeleter_Update();
    return NiObjectGarbage_Update();
}
}   // namespace f4m_140cbdb10

// @f4 0x140cbdb20
// JobListManager::_ObstacleManager   joblistmanager.cpp:1070
namespace f4m_140cbdb30 {
void NavMeshObstacleManager_Update(char*);
extern __declspec(thread) uint32_t etMemContextS;
extern char* DAT_1458d0af8;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void JobListManager_ObstacleManager()
{
    char* value1 = DAT_1458d0af8;
    uint32_t value2 = etMemContextS;
    etMemContextS = 0x4B;
    NavMeshObstacleManager_Update(value1);
    etMemContextS = value2;
}
}   // namespace f4m_140cbdb30

// @f4 0x140cbdb70
// JobListManager::PathUpdates   joblistmanager.cpp:1081
namespace f4m_140cbdb80 {
void DynamicNavmesh_Update(char*);
void NavMeshObstacleManager_Update(char*);
void Main_OnIdle_UpdatePathingAndNavMesh(char*, char*);
void MovementNavmeshBoundsManager_Update(char*);
extern __declspec(thread) uint32_t etMemContextS;
extern char* DAT_1458d0af8;
extern char* DAT_1458e0ae8;
extern char* JobListManager_pPostPhysicsUpdateJobList;
extern char* DAT_145a6bdb0;
extern char* appMain;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void JobListManager_PathUpdates()
{
    char* value1 = DAT_1458e0ae8;
    DynamicNavmesh_Update(value1);
    char* value3 = DAT_1458d0af8;
    uint32_t value4 = etMemContextS;
    etMemContextS = 0x4B;
    NavMeshObstacleManager_Update(value3);
    char* value6 = JobListManager_pPostPhysicsUpdateJobList;
    char* value7 = appMain;
    etMemContextS = value4;
    Main_OnIdle_UpdatePathingAndNavMesh(value7, value6);
    uint32_t value9 = etMemContextS;
    char* value10 = DAT_145a6bdb0;
    etMemContextS = 0x4C;
    MovementNavmeshBoundsManager_Update(value10);
    etMemContextS = value9;
}
}   // namespace f4m_140cbdb80

// @f4 0x140cbdc00
// JobListManager::AvoidanceManager   joblistmanager.cpp:1103
namespace f4m_140cbdc10 {
// The per-thread flag that is briefly changed; it lives at offset 0x9c0 of the
// module's thread-local block.  src: reasoned name
extern "C" __declspec(thread) uint32_t etMemContextS;

// The scrap array that is refreshed.  src: reasoned name
extern "C" void* DAT_145a6bd98;
extern "C" void MovementAvoidanceManager_Update(void* array);

// Refreshes the scrap array with the thread marked busy.  src: reasoned name
void RefreshScrapArray()
{
    uint32_t saved = etMemContextS;
    etMemContextS = 0x4c;
    MovementAvoidanceManager_Update(DAT_145a6bd98);
    etMemContextS = saved;
}
}   // namespace f4m_140cbdc10

// @f4 0x140cbdc50
// JobListManager::MemCleanup_Scaleform   joblistmanager.cpp:1121
namespace f4m_140cbdc60 {
void BSScaleformFileOpener_FlushReleases(bool flag);

// Wrapper that invokes BSScaleformFileOpener_FlushReleases with the flag cleared.
void JobListManager_MemCleanup_Scaleform()
{
    BSScaleformFileOpener_FlushReleases(false);
}
}   // namespace f4m_140cbdc60

// @f4 0x140cbdc60
// JobListManager::MemCleanup_LipSynch   joblistmanager.cpp:1126
namespace f4m_140cbdc70 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

struct Singleton_140cbdc70 {
	virtual void v0();
	virtual void v1();
	virtual void v2();
};
extern Singleton_140cbdc70* DAT_1458d0790;

struct __declspec(align(128)) Context_140cbdc70 {
	char data[0x80];
};

void MemoryManager_UpdateInitState(void* manager, int* state);
void CompactingStore_BatchDeallocateOperation_ctor(Context_140cbdc70* ctx) throw();
void MemoryManager_BeginBatchDeallocateCompactable(void* manager, Context_140cbdc70* ctx);
void CompactingStore_BatchDeallocateOperation_dtor(Context_140cbdc70* ctx) throw();

void JobListManager_MemCleanup_LipSynch()
{
	Context_140cbdc70 ctx;
	CompactingStore_BatchDeallocateOperation_ctor(&ctx);
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	MemoryManager_BeginBatchDeallocateCompactable(&DAT_1438cc980, &ctx);
	DAT_1458d0790->v2();
	CompactingStore_BatchDeallocateOperation_dtor(&ctx);
}
}   // namespace f4m_140cbdc70

// @f4 0x140cbdcd0
// JobListManager::MemCleanup_Terrain   joblistmanager.cpp:1137
namespace f4m_140cbdce0 {
extern char* DAT_145a077c8;
extern char* DAT_145a1cc18;
extern char* DAT_145a40070;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void JobListManager_MemCleanup_Terrain()
{
    char* value1 = DAT_145a077c8;
    char* value2 = *reinterpret_cast<char**>(value1);
    (*reinterpret_cast<void (***)(char*)>(value1))[2](value1);
    char* value4 = DAT_145a1cc18;
    char* value5 = *reinterpret_cast<char**>(value4);
    (*reinterpret_cast<void (***)(char*)>(value4))[2](value4);
    char* value7 = DAT_145a40070;
    char* value8 = *reinterpret_cast<char**>(value7);
    (*reinterpret_cast<void (***)(char*)>(value7))[2](value7);
}
}   // namespace f4m_140cbdce0

// @f4 0x140cbdd10
// JobListManager::MemCleanup_VisData   joblistmanager.cpp:1144
namespace f4m_140cbdd20 {
extern char* DAT_145975e20;
extern char* DAT_145a545b8;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void JobListManager_MemCleanup_VisData()
{
    char* value1 = DAT_145a545b8;
    char* value2 = *reinterpret_cast<char**>(value1);
    (*reinterpret_cast<void (***)(char*)>(value1))[2](value1);
    char* value4 = DAT_145975e20;
    char* value5 = *reinterpret_cast<char**>(value4);
    (*reinterpret_cast<void (***)(char*)>(value4))[2](value4);
}
}   // namespace f4m_140cbdd20

// @f4 0x140cbdd40
// JobListManager::MemCleanup_FaceGen   joblistmanager.cpp:1150
namespace f4m_140cbdd50 {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

void CompactingStore_BatchDeallocateOperation_ctor(__int64);
void MemoryManager_UpdateInitState(__int64, __int64);
void MemoryManager_BeginBatchDeallocateCompactable(__int64, __int64);
void BSFaceGenDB_FlushReleases(int);
void CompactingStore_BatchDeallocateOperation_dtor(__int64);

// src: PDB 1.10.155 — JobListManager::MemCleanup_FaceGen
void JobListManager_MemCleanup_FaceGen()
{
    // CompactingStore::BatchDeallocateOperation op;
    __declspec(align(128)) char op[0x80];
    CompactingStore_BatchDeallocateOperation_ctor((__int64)op);
    if (DAT_1438cce00 != 2u)
        MemoryManager_UpdateInitState((__int64)(char*)DAT_1438cc980, (__int64)&DAT_1438cce00);
    MemoryManager_BeginBatchDeallocateCompactable((__int64)DAT_1438cc980, (__int64)op);
    BSFaceGenDB_FlushReleases(0);
    CompactingStore_BatchDeallocateOperation_dtor((__int64)op);
}
}   // namespace f4m_140cbdd50

// @f4 0x140cbddb0
// JobListManager::MemCleanup_Models   joblistmanager.cpp:1158
namespace f4m_140cbddc0 {
void ModelLoader_ClearUnusedModels(char*, uint32_t);
extern char* DAT_1458cee90;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void JobListManager_MemCleanup_Models()
{
    char* value1 = DAT_1458cee90;
    if (value1 != 0) {
        ModelLoader_ClearUnusedModels(value1, 0);
    }
}
}   // namespace f4m_140cbddc0

// @f4 0x140cbddd0
// JobListManager::MemCleanup_TexPurge   joblistmanager.cpp:1164
namespace f4m_140cbdde0 {
void BSTextureDB_PurgeUnusedTextures(int mode);

void JobListManager_MemCleanup_TexPurge()
{
	BSTextureDB_PurgeUnusedTextures(0);
}
}   // namespace f4m_140cbdde0

// @f4 0x140cbdde0
// JobListManager::MemCleanup_HkxDB   joblistmanager.cpp:1169
namespace f4m_140cbddf0 {
extern "C" void CompactingStore_BatchDeallocateOperation_ctor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* self, void* arg);
extern "C" void MemoryManager_BeginBatchDeallocateCompactable(void* self, void* arg);
extern "C" void BShkbHkxDB_PurgeCache(int arg);
extern "C" void CompactingStore_BatchDeallocateOperation_dtor(void* self);
extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

extern "C" void JobListManager_MemCleanup_HkxDB()
{
    __declspec(align(128)) uint8_t buffer[0x80];
    void* p = buffer;
    CompactingStore_BatchDeallocateOperation_ctor(p);
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_BeginBatchDeallocateCompactable(&DAT_1438cc980, p);
    BShkbHkxDB_PurgeCache(0);
    CompactingStore_BatchDeallocateOperation_dtor(p);
}
}   // namespace f4m_140cbddf0

// @f4 0x140cbde50
// JobListManager::MemCleanup_Material   joblistmanager.cpp:1176
namespace f4m_140cbde60 {
// The wrapper carrying the base pointer.  src: reasoned name
struct BaseRef {
    void* m_pBase;   // +0x00
};

// The global manager object.  src: data in the executable
extern "C" void* DAT_1458cf070;

// Runs the operation on the manager's sub-object.  src: traced callee
extern "C" void BSResource_EntryBucketQueue_Process(void* pTarget, BaseRef* pRef);

// Runs the operation with the manager's base pointer.  src: reasoned name
void JobListManager_MemCleanup_Material(void* unused)
{
    (void)unused;

    char* pBase = (char*)DAT_1458cf070 + 0x100;

    BaseRef ref;
    ref.m_pBase = pBase;

    BSResource_EntryBucketQueue_Process(pBase + 0x100600, &ref);
}
}   // namespace f4m_140cbde60

// @f4 0x140cbde90
// JobListManager::MemCleanup_TempEffects   joblistmanager.cpp:1181
namespace f4m_140cbdea0 {
void DeferredDeleter_DeleteTempEffects();

void JobListManager_MemCleanup_TempEffects(void)
{
    DeferredDeleter_DeleteTempEffects();
    return;
}
}   // namespace f4m_140cbdea0

// @f4 0x140cbdea0
// JobListManager::ScriptClear   joblistmanager.cpp:1188
namespace f4m_140cbdeb0 {
// src: reasoned name

void Script_ClearOptimizations();
void* ScriptLocals_ClearOptimizations();

void* JobListManager_ScriptClear()
{
    Script_ClearOptimizations();
    return ScriptLocals_ClearOptimizations();
}
}   // namespace f4m_140cbdeb0

// @f4 0x140cbdec0
// JobListManager::PostSwap   joblistmanager.cpp:1196
namespace f4m_140cbded0 {
extern void* appMain;
void Main_PostSwapProcess(void*);

void JobListManager_PostSwap()
{
    Main_PostSwapProcess(appMain);
}
}   // namespace f4m_140cbded0

// @f4 0x140cbdee0
// JobListManager::NonRendersafeAI   joblistmanager.cpp:1202
namespace f4m_140cbdef0 {
extern void* appMain;
extern void* tes_f;
void TES_RunReferenceMovement(void*);
void Main_UpdateNonRenderSafeAITasks(void*);

void JobListManager_NonRendersafeAI()
{
    TES_RunReferenceMovement(tes_f);
    Main_UpdateNonRenderSafeAITasks(appMain);
}
}   // namespace f4m_140cbdef0

// @f4 0x140cbdf10
// JobListManager::UpdateHUDDataModel   joblistmanager.cpp:1213
namespace f4m_140cbdf20 {
extern void* DAT_145a62f40;
void GameUIModel_UpdateDataModels(void*);

void JobListManager_UpdateHUDDataModel()
{
    GameUIModel_UpdateDataModels(DAT_145a62f40);
}
}   // namespace f4m_140cbdf20

// @f4 0x140cbdf30
// JobListManager::SetThreadStageJob   joblistmanager.cpp:1222
namespace f4m_140cbdf40 {
void BSThreadStagesManager_SetThreadStage();

void JobListManager_SetThreadStageJob(void)
{
    BSThreadStagesManager_SetThreadStage();
    return;
}
}   // namespace f4m_140cbdf40

// @f4 0x140cbdf40
// JobListManager::PlayerClothFilter   joblistmanager.cpp:1232
namespace f4m_140cbdf50 {
uint64_t TESObjectREFR_FindReferenceFor3D(uint64_t);

extern uint64_t pPlayer;

bool JobListManager_PlayerClothFilter(uint64_t arg1)
{
    bool result;
    if (!(arg1 == 0)) {
        const uint32_t value121 = *reinterpret_cast<const uint32_t*>(arg1 + 0x188);
        if (!(value121 == 0xffffffffu)) {
            const uint64_t value231 = *reinterpret_cast<const uint64_t*>(arg1 + 0x88);
            const uint64_t value351 = pPlayer;
            const uint64_t value421 = *reinterpret_cast<const uint64_t*>(value231 + (static_cast<uint64_t>(value121) * 8));
            const uint64_t callResult461 = TESObjectREFR_FindReferenceFor3D(value421);
            result = value351 == callResult461;
        } else {
            result = static_cast<bool>(0);
        }
    } else {
        result = static_cast<bool>(0);
    }
    return result;
}
}   // namespace f4m_140cbdf50

// @f4 0x140cbdf90
// JobListManager::NonPlayerClothFilter   joblistmanager.cpp:1245
namespace f4m_140cbdfa0 {
extern void* pPlayer;

class NiAVObject;

class TESObjectREFR
{
public:
    static TESObjectREFR* FindReferenceFor3D(NiAVObject* apObject);
};

namespace BSClothUtils
{
    class BSTransformSet
    {
    public:
        unsigned char pad00[0x88];
        NiAVObject** BoneMap;
        unsigned char pad90[0xF8];
        unsigned int uiRootIdx;
    };
}

class JobListManager
{
public:
    static bool NonPlayerClothFilter(BSClothUtils::BSTransformSet* apTransformSet);
};

// src: PC_PDB_2019 0x140cbdfa0
bool JobListManager::NonPlayerClothFilter(BSClothUtils::BSTransformSet* apTransformSet)
{
    bool result = false;
    if (apTransformSet != nullptr)
    {
        unsigned int rootIdx = apTransformSet->uiRootIdx;
        if (rootIdx != 0xFFFFFFFF)
        {
            NiAVObject** boneMap = apTransformSet->BoneMap;
            void* globalRef = pPlayer;
            NiAVObject* bone = boneMap[rootIdx];
            void* foundRef = TESObjectREFR::FindReferenceFor3D(bone);
            result = (globalRef == foundRef);
        }
    }
    return !result;
}
}   // namespace f4m_140cbdfa0

// @f4 0x140cbdfe0
// JobListManager::BuildClothJobs   joblistmanager.cpp:1254
namespace f4m_140cbdff0 {
extern __declspec(thread) int32_t etMemContextS;

struct ThreadAllocContext {
    int32_t previous;
    void Enter(int32_t context) {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave() {
        etMemContextS = previous;
    }
};

struct WindUpdateData {
    float directionX;
    float directionY;
    float directionZ;
    float speed;
    float turbulence;
    WindUpdateData() : directionX(0.0f), directionY(0.0f), directionZ(0.0f), speed(0.0f), turbulence(0.0f) {}
};

namespace BSClothUtils {
class BSTransformSet;
}

namespace BSJobs {
class JobListLocal;
class JobList {
public:
    JobListLocal* pJob;
    bool IsSubmitted() const;
};
}

class bhkWorld {
public:
    void SetGlobalWindActivated(bool abActivated);
    void UpdateGlobalWindValues(WindUpdateData const& arData);
    void InitializeClothJobs(uint32_t auiJobCount);
    void BuildClothJobsForStep(BSJobs::JobList* apJobList, bool (*apFilter)(BSClothUtils::BSTransformSet*));
};

class TESObjectCELL {
public:
    bhkWorld* GetHavokWorld();
};

class TESObjectREFR {
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0;
    TESObjectCELL* parentCell;
    bool GetInterior() const;
};

class Sky {
public:
    static Sky* GetInstance();
    void GetWindUpdateData(WindUpdateData& arData) const;
};

extern TESObjectREFR* pPlayer;
extern BSJobs::JobList* JobListManager_pPlayerClothJobList;
void BSJobs_JobList_Wait(BSJobs::JobList* apJobList);
uint32_t BSJobs_GetNumJobThreads();

namespace JobListManager {

bool NonPlayerClothFilter(BSClothUtils::BSTransformSet* apTransformSet);

// src: PC_PDB_2019 0x140cbdff0
void BuildClothJobs(BSJobs::JobList* apJobList) {
    ThreadAllocContext allocContext;
    allocContext.Enter(0x3a);

    TESObjectCELL* pCell = pPlayer->parentCell;
    if (pCell) {
        bhkWorld* pWorld = pCell->GetHavokWorld();
        if (pWorld) {
            Sky* pSky = Sky::GetInstance();
            if (pSky) {
                if (!pPlayer->GetInterior()) {
                    pWorld->SetGlobalWindActivated(true);
                    WindUpdateData updateData;
                    pSky->GetWindUpdateData(updateData);
                    pWorld->UpdateGlobalWindValues(updateData);
                } else {
                    pWorld->SetGlobalWindActivated(false);
                }
            }
            if (JobListManager_pPlayerClothJobList->IsSubmitted()) {
                BSJobs_JobList_Wait(JobListManager_pPlayerClothJobList);
            }
            pWorld->InitializeClothJobs(BSJobs_GetNumJobThreads());
            pWorld->BuildClothJobsForStep(apJobList, &NonPlayerClothFilter);
        }
    }

    allocContext.Leave();
}

} // namespace JobListManager
}   // namespace f4m_140cbdff0

// @f4 0x140cbf060
// <lambda_d43844b9e5d3f2db837cb7eaf73e4c36>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140cbf070 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140cbf070 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140cbf070 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140cbf070* DAT_1458d08a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry140cbf070* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_d43844b9_op_call(void* context, Entry140cbf070** item)
{
    EntryManager140cbf070* manager = DAT_1458d08a0;
    Entry140cbf070* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140cbf070

// @f4 0x140cbf0b0
// <lambda_d43844b9e5d3f2db837cb7eaf73e4c36>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140cbf0c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458d08a0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_d43844b9(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458d08a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140cbf0c0

// @f4 0x140cbf130
// JobListManager::JOBFUNC::Signal   joblistmanager.cpp:446
namespace f4m_140cbf140 {
// Does nothing (an empty override or callback).
void JobListManager_JOBFUNC_Signal()
{
}
}   // namespace f4m_140cbf140

// @f4 0x140cbf140
// JobListManager::JOBFUNC::Sync   joblistmanager.cpp:453
namespace f4m_140cbf150 {
// Does nothing (an empty override or callback).
void JobListManager_JOBFUNC_Sync()
{
}
}   // namespace f4m_140cbf150

// @f4 0x140cbf150
// <lambda_051171c2e4c6905943439d5e5fd73428>::<helper_func_cdecl>   joblistmanager.cpp:1465
namespace f4m_140cbf160 {
void BSThreadStagesManager_WaitOnThreadStage(uint32_t, uint32_t);
void BSJobs_JobList_Wait(char*);
extern char* JobListManager_pPostPhysicsUpdateJobList;
extern void* imp_WaitForSingleObjectEx;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void lambda_051171c2(char* arg0, uint32_t arg1)
{
    uint32_t value1 = 5 - 4;
    BSThreadStagesManager_WaitOnThreadStage(value1, 5);
    char* value3 = JobListManager_pPostPhysicsUpdateJobList;
    char* value4 = *reinterpret_cast<char**>((value3 + 0x8));
    uint32_t value5 = arg1 | 0xffffffff;
    reinterpret_cast<void (*)(char*, uint32_t, uint32_t)>(imp_WaitForSingleObjectEx)(value4, value5, 0);
    BSJobs_JobList_Wait(value3);
}
}   // namespace f4m_140cbf160

// @f4 0x140cbf190
// <lambda_1677db30bf6f8be95a3fa4f089fbbeaf>::<helper_func_cdecl>   joblistmanager.cpp:935
namespace f4m_140cbf1a0 {
extern "C" void BSRagdollContactListenerModifierInterface_ProcessQueue(void* self);
extern "C" void BGSWaterCollisionManager_Update(float value);
extern "C" void* TESObjectCELL_GetbhkWorld(void* self);
extern "C" void hknpBSWorld_ProcessDeferredCommands();
extern "C" void BSJobs_JobList_Submit(void* self, uint32_t a, uint32_t b);

extern "C" void* DAT_1459d6e08;
extern "C" float bhkWorld_fPhysicsUpdateTimeS;
extern "C" void* tes_f;
extern "C" void* DAT_1458d0a90;
extern "C" void* JobListManager_pPostPhysicsUpdateJobList;

extern "C" void lambda_1677db30()
{
    BSRagdollContactListenerModifierInterface_ProcessQueue(DAT_1459d6e08);
    BGSWaterCollisionManager_Update(bhkWorld_fPhysicsUpdateTimeS);

    void* cell = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(tes_f) + 0x58);
    void* world;
    if (cell != nullptr) {
        world = TESObjectCELL_GetbhkWorld(cell);
    } else {
        world = *reinterpret_cast<void**>(DAT_1458d0a90);
    }

    if (world != nullptr) {
        hknpBSWorld_ProcessDeferredCommands();
        void** vtbl = *reinterpret_cast<void***>(world);
        reinterpret_cast<void(*)(void*, uint32_t)>(vtbl[0x28])(world, 0);
    }

    BSJobs_JobList_Submit(JobListManager_pPostPhysicsUpdateJobList, 0, 0);
}
}   // namespace f4m_140cbf1a0

// @f4 0x140cbf210
// <lambda_7f910135e945045e69a440dcba96a4d9>::<helper_func_cdecl>   joblistmanager.cpp:1477
namespace f4m_140cbf220 {
void TESObjectCELL_PerformQueuedChildAttaches();

void lambda_7f910135(void)
{
    TESObjectCELL_PerformQueuedChildAttaches();
    return;
}
}   // namespace f4m_140cbf220

// @f4 0x140cbf220
// <lambda_aee5316a46cc780b2991e12b1051f9ce>::<helper_func_cdecl>   joblistmanager.cpp:1530
namespace f4m_140cbf230 {
void lambda_aee5316a_op_call(int, void*);

void lambda_aee5316a(void* apArg1)
{
    lambda_aee5316a_op_call(0, apArg1);
}
}   // namespace f4m_140cbf230

// @f4 0x140cbf230
// BSTArray<JobListManager::ManagerJL *,BSTArrayHeapAllocator>::ConstructItems<JobListManager::ManagerJL * const &>   bstarray.inl:1352
namespace f4m_140cbf240 {
// Fills count consecutive pointer slots of an array's heap block, starting at index, with a copy of *value.

void BSTArray_ConstructItems(BSTArrayHeapAllocator* block, uint32_t index, uint32_t count, void* const* value)
{
    void** slot = static_cast<void**>(block->data) + index;
    if (count != 0)
    {
        uint64_t remaining = count;
        do
        {
            new (slot) void*(*value);
            ++slot;
        } while (--remaining != 0);
    }
}
}   // namespace f4m_140cbf240

// @f4 0x140cbf260
// BSResource::EntryBucketQueue<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> >::CArgs>,32>::Process<<lambda_8478b32b0c339f   bsresourceentryqueue.h:275
namespace f4m_140cbf270 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t field_00[0x18];
    QueueNode* next;
};

struct QueueSlot {
    long lock;
    QueueNode* head;
    QueueNode** tail;
};

struct SlotRing {
    QueueSlot slots[32];
    long cursor;
};

struct NodeSink {
    void* target;
};

void BSResource_EntryDBBase_ReleaseEntry(void* target, QueueNode* node, uint32_t index);

// Takes the next slot of a ring, pops one node under that slot's lock and hands it on; repeats while nodes remain.
void BSResource_EntryBucketQueue_Process(SlotRing* ring, NodeSink* sink)
{
    long oldValue;
    do {
        oldValue = ring->cursor;
    } while (_InterlockedCompareExchange(&ring->cursor, (oldValue + 1) & 0x1f, oldValue) != oldValue);

    uint32_t index = oldValue;
    QueueSlot* slot = &ring->slots[index];
    QueueNode* node = 0;
    for (;;) {
        unsigned int spins = 0;
        while (_InterlockedCompareExchange(&slot->lock, 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
        QueueNode* first = slot->head;
        bool found;
        if (first) {
            node = first;
            slot->head = first->next;
            first->next = 0;
            found = true;
            if (!slot->head)
                slot->tail = &slot->head;
        } else {
            found = false;
        }
        _mm_mfence();
        _InterlockedExchange(&slot->lock, 0);
        if (!found)
            break;
        BSResource_EntryDBBase_ReleaseEntry(sink->target, node, index);
    }
}
}   // namespace f4m_140cbf270

// @f4 0x140cbf490
// BSTArray<JobListManager::ManagerJL *,BSTArrayHeapAllocator>::BSTArray<JobListManager::ManagerJL *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140cbf4a0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140cbf4a0

// @f4 0x140cbf570
// JobListManager::ManagerJL::ManagerJL   joblistmanager.cpp:478
namespace f4m_140cbf580 {
// src: PC_PDB_2019 0x140cbf580
// JobListManager::ManagerJL::ManagerJL (Game/Misc/JobListManager.cpp): a job list that signals its own "jobs done"
// event flag, with no end function yet.

extern "C" __declspec(dllimport) void* __stdcall CreateEventA(void* lpEventAttributes, int bManualReset,
                                                              int bInitialState, const char* lpName);

// src: PC_PDB_2019 (BSEventFlag)
class BSEventFlag
{
public:
    BSEventFlag() { hEvent = CreateEventA(0, 0, 0, 0); }

    void* hEvent;
};

namespace BSJobs
{
    // src: PC_PDB_2019 (BSJobs::JobList, reduced)
    class JobList
    {
    public:
        JobList(const BSFixedString& arName, unsigned char aPriority, unsigned int aNumThreads, unsigned int auiMaxJobs,
                unsigned int auiMaxSyncs, bool abStatic, BSEventFlag* apDoneFlag, bool abUnk);

        void* pImpl;   // 00
    };
}

namespace JobListManager
{
    struct JOBFUNC;

    // src: PC_PDB_2019 (JobListManager::ManagerJL)
    class ManagerJL : public BSJobs::JobList
    {
    public:
        ManagerJL(const BSFixedString& arName, unsigned char aPrioritiy, unsigned int aNumThreads, unsigned int auiMaxJobs,
                  unsigned int auiMaxSyncs, bool abStatic);

        BSEventFlag JobsDone;        // 08
        const JOBFUNC* pEndFunc;     // 10
    };

    ManagerJL::ManagerJL(const BSFixedString& arName, unsigned char aPrioritiy, unsigned int aNumThreads,
                         unsigned int auiMaxJobs, unsigned int auiMaxSyncs, bool abStatic)
        : BSJobs::JobList(arName, aPrioritiy, aNumThreads, auiMaxJobs, auiMaxSyncs, abStatic, &JobsDone, false),
          pEndFunc(0)
    {
    }
}
}   // namespace f4m_140cbf580

// @f4 0x140cbf6b0
// BSTArray<JobListManager::ManagerJL *,BSTArrayHeapAllocator>::~BSTArray<JobListManager::ManagerJL *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140cbf6c0 {
struct JobListManager_ManagerJL;  // JobListManager::ManagerJL
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<JobListManager::ManagerJL*, BSTArrayHeapAllocator>
struct JobListManager_ManagerJLPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void JobListManager_ManagerJLPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140cbf6c0

// @f4 0x140cbf750
// std::unique_ptr<JobListManager::ManagerJL,std::default_delete<JobListManager::ManagerJL> >::~unique_ptr<JobListManager::ManagerJL,std::default_delete<JobListManager::ManagerJL> >   memory:1398
namespace f4m_140cbf760 {
void BSJobs_JobList_dtor(char*);
void MemoryManager_UpdateInitState(char*, uint32_t*);
void MemoryManager_Deallocate(char*, char*, uint32_t);
extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void* imp_CloseHandle;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void std_unique_ptr_dtor(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>((value1 + 0x8));
        reinterpret_cast<void (*)(char*)>(imp_CloseHandle)(value2);
        BSJobs_JobList_dtor(value1);
        uint32_t value5 = DAT_1438cce00;
        if (value5 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, value1, 0);
    }
}
}   // namespace f4m_140cbf760

// @f4 0x140cbf7b0
// JobListManager::ManagerJL::~ManagerJL
namespace f4m_140cbf7c0 {
void BSJobs_JobList_dtor(char*);
extern void* imp_CloseHandle;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void JobListManager_ManagerJL_dtor(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x8));
    reinterpret_cast<void (*)(char*)>(imp_CloseHandle)(value1);
    BSJobs_JobList_dtor(arg0);
}
}   // namespace f4m_140cbf7c0

// @f4 0x140cbf7d0
// JobListManager::ServingThread::~ServingThread   joblistmanager.cpp:178
namespace f4m_140cbf7e0 {
void BSThread_dtor(char*);
extern char DAT_142d35458[];
extern char* DAT_145a6bd88;
extern void* imp_CloseHandle;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void JobListManager_ServingThread_dtor(char* arg0)
{
    *reinterpret_cast<char**>(arg0) = DAT_142d35458;
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x60));
    reinterpret_cast<void (*)(char*)>(imp_CloseHandle)(value1);
    char* value3 = *reinterpret_cast<char**>((arg0 + 0x58));
    reinterpret_cast<void (*)(char*)>(imp_CloseHandle)(value3);
    DAT_145a6bd88 = 0;
    BSThread_dtor(arg0);
}
}   // namespace f4m_140cbf7e0

// @f4 0x140cbf810
// std::unique_ptr<JobListManager::ManagerJL,std::default_delete<JobListManager::ManagerJL> >::operator=   memory:1310
namespace f4m_140cbf820 {
void std_unique_ptr_reset(void*, int);

void* std_unique_ptr_op_assign(void* apArg1)
{
    std_unique_ptr_reset(apArg1, 0);
    return apArg1;
}
}   // namespace f4m_140cbf820

// @f4 0x140cbf8d0
// <lambda_051171c2e4c6905943439d5e5fd73428>::operator()   joblistmanager.cpp:1460
namespace f4m_140cbf8e0 {
void BSThreadStagesManager_WaitOnThreadStage(uint32_t, uint32_t);
void BSJobs_JobList_Wait(char*);
extern char* JobListManager_pPostPhysicsUpdateJobList;
extern void* imp_WaitForSingleObjectEx;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void lambda_051171c2_op_call(char* arg0, uint32_t arg1)
{
    uint32_t value1 = 5 - 4;
    BSThreadStagesManager_WaitOnThreadStage(value1, 5);
    char* value3 = JobListManager_pPostPhysicsUpdateJobList;
    char* value4 = *reinterpret_cast<char**>((value3 + 0x8));
    uint32_t value5 = arg1 | 0xffffffff;
    reinterpret_cast<void (*)(char*, uint32_t, uint32_t)>(imp_WaitForSingleObjectEx)(value4, value5, 0);
    BSJobs_JobList_Wait(value3);
}
}   // namespace f4m_140cbf8e0

// @f4 0x140cbf910
// <lambda_1677db30bf6f8be95a3fa4f089fbbeaf>::operator()   joblistmanager.cpp:916
namespace f4m_140cbf920 {
class bhkWorld;

class TESObjectCELL {
public:
    bhkWorld* GetHavokWorld();
};

// Context holding the current cell at offset 0x58.
struct CellContext {
    void* unk00;
    void* unk01;
    void* unk02;
    void* unk03;
    void* unk04;
    void* unk05;
    void* unk06;
    void* unk07;
    void* unk08;
    void* unk09;
    void* unk0a;
    TESObjectCELL* cell;
};

// Vtable layout: the dispatched method lives at offset 0x140.
struct HavokVTable {
    void* fn00;
    void* fn01;
    void* fn02;
    void* fn03;
    void* fn04;
    void* fn05;
    void* fn06;
    void* fn07;
    void* fn08;
    void* fn09;
    void* fn0a;
    void* fn0b;
    void* fn0c;
    void* fn0d;
    void* fn0e;
    void* fn0f;
    void* fn10;
    void* fn11;
    void* fn12;
    void* fn13;
    void* fn14;
    void* fn15;
    void* fn16;
    void* fn17;
    void* fn18;
    void* fn19;
    void* fn1a;
    void* fn1b;
    void* fn1c;
    void* fn1d;
    void* fn1e;
    void* fn1f;
    void* fn20;
    void* fn21;
    void* fn22;
    void* fn23;
    void* fn24;
    void* fn25;
    void* fn26;
    void* fn27;
    void (*dispatch)(void* self, int flags);
};

extern void* DAT_1459d6e08;
extern "C" void BSRagdollContactListenerModifierInterface_ProcessQueue(void* p);
extern "C" void BGSWaterCollisionManager_Update(float amount);
extern float bhkWorld_fPhysicsUpdateTimeS;
extern CellContext* tes_f;
extern bhkWorld** DAT_1458d0a90;
extern void* JobListManager_pPostPhysicsUpdateJobList;

extern "C" void hknpBSWorld_ProcessDeferredCommands();
extern "C" void BSJobs_JobList_Submit(void* target, int a, int b);

// Named after its address; no provenance is known for this entry point.
void lambda_1677db30_op_call() {
    BSRagdollContactListenerModifierInterface_ProcessQueue(DAT_1459d6e08);
    BGSWaterCollisionManager_Update(bhkWorld_fPhysicsUpdateTimeS);

    TESObjectCELL* cell = tes_f->cell;
    bhkWorld* world;
    if (cell)
        world = cell->GetHavokWorld();
    else
        world = *DAT_1458d0a90;

    if (world) {
        hknpBSWorld_ProcessDeferredCommands();
        HavokVTable* vt = *(HavokVTable**)world;
        vt->dispatch(world, 0);
    }

    return BSJobs_JobList_Submit(JobListManager_pPostPhysicsUpdateJobList, 0, 0);
}
}   // namespace f4m_140cbf920

// @f4 0x140cbf9a0
// <lambda_aee5316a46cc780b2991e12b1051f9ce>::operator()   joblistmanager.cpp:1521
namespace f4m_140cbf9b0 {
struct Type_145a6bd40;

struct Type_145a6bd40
{
	unsigned __int64 a0[1];
};

extern unsigned __int64 appMain;
extern unsigned int JobListManager_ActorProcessJobListIndex;
extern Type_145a6bd40* JobListManager_pJobListA;
extern unsigned int JobListManager_ActorRagdollVelocityUpdateListIndex;
extern unsigned int JobListManager_CellAttachJobListIndex;
extern unsigned int JobListManager_DynamicJobListIndex;
void BSThreadStagesManager_SetThreadStage(unsigned int);
void CELLJobs_Clear(unsigned int);
void ProcessLists_ResetJobs();
void ResetParticleUpdates();
void Main_OnIdle_PostThreadsProcess(unsigned __int64);
void BSJobs_JobList_Wait(unsigned __int64);
void Main_OnIdle_UpdateTimer(unsigned __int64);

void lambda_aee5316a_op_call()
{
	BSThreadStagesManager_SetThreadStage(1);
	CELLJobs_Clear(0);
	ProcessLists_ResetJobs();
	ResetParticleUpdates();
	Main_OnIdle_PostThreadsProcess(appMain);
	BSJobs_JobList_Wait(JobListManager_pJobListA->a0[(unsigned __int64)JobListManager_ActorProcessJobListIndex]);
	BSJobs_JobList_Wait(JobListManager_pJobListA->a0[(unsigned __int64)JobListManager_ActorRagdollVelocityUpdateListIndex]);
	BSJobs_JobList_Wait(JobListManager_pJobListA->a0[(unsigned __int64)JobListManager_CellAttachJobListIndex]);
	BSJobs_JobList_Wait(JobListManager_pJobListA->a0[(unsigned __int64)JobListManager_DynamicJobListIndex]);
	Main_OnIdle_UpdateTimer(appMain);
}
}   // namespace f4m_140cbf9b0

// @f4 0x140cbfa40
// std::default_delete<JobListManager::ManagerJL>::operator()   memory:1149
namespace f4m_140cbfa50 {
void BSJobs_JobList_dtor(char*);
void MemoryManager_UpdateInitState(char*, uint32_t*);
void MemoryManager_Deallocate(char*, char*, uint32_t);
extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void* imp_CloseHandle;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void std_default_delete_op_call(char* arg0, char* arg1)
{
    if (arg1 != 0) {
        char* value1 = *reinterpret_cast<char**>((arg1 + 0x8));
        reinterpret_cast<void (*)(char*)>(imp_CloseHandle)(value1);
        BSJobs_JobList_dtor(arg1);
        uint32_t value4 = DAT_1438cce00;
        if (value4 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, arg1, 0);
    }
}
}   // namespace f4m_140cbfa50

// @f4 0x140cbfab0
// BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> >::CArgs>::`scalar deleting destructor'
namespace f4m_140cbfac0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSResource_EntryBase_dtor(void*, int);

void* BSResource_Entry_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSResource_EntryBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140cbfac0

// @f4 0x140cbfb10
// JobListManager::ManagerJL::`scalar deleting destructor'
namespace f4m_140cbfb20 {
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle);
extern "C" void BSJobs_JobList_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* imp_CloseHandle;
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct Cls_140cbfb20 {
    void* vtable;
    void* handle;
};

extern "C" Cls_140cbfb20* JobListManager_ManagerJL_scalar_deleting_destructor(Cls_140cbfb20* self, uint32_t flags)
{
    CloseHandle(self->handle);
    BSJobs_JobList_dtor(self);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_140cbfb20

// @f4 0x140cbfb80
// JobListManager::ServingThread::`scalar deleting destructor'
namespace f4m_140cbfb90 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x50];
    void* m58; // +0x58
    void* m60; // +0x60
};

extern int DAT_1438cce00;
extern unsigned char DAT_142d35458[];
extern unsigned char DAT_1438cc980[];
extern void* DAT_145a6bd88;
extern "C" __declspec(dllimport) void* __stdcall CloseHandle(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSThread_dtor(void*);

void* JobListManager_ServingThread_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142d35458;
    CloseHandle(apArg1->m60);
    CloseHandle(apArg1->m58);
    DAT_145a6bd88 = 0;
    BSThread_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140cbfb90

// @f4 0x140cbfc10
// BSTArray<JobListManager::ManagerJL *,BSTArrayHeapAllocator>::Add   bstarray.inl:602
namespace f4m_140cbfc20 {
// The element type: the array holds pointers to keywords.
struct Keyword;

// The array object: the heap block and its capacity, followed by the element count.
struct KeywordPointerArray
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Appends one keyword pointer, growing the array first when it is full, and returns its index.
uint32_t BSTArray_Add(KeywordPointerArray* array, Keyword* const& keyword)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, 8);
    new (static_cast<Keyword**>(array->storage.data) + index) Keyword*(keyword);
    return index;
}
}   // namespace f4m_140cbfc20

// @f4 0x140cbfc70
// BSTArray<JobListManager::ManagerJL *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140cbfc80 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_2(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140cbfc80

// @f4 0x140cbfcd0
// BSTArray<JobListManager::ManagerJL *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140cbfce0 {
struct JobListManager_ManagerJL;  // JobListManager::ManagerJL

// BSTArray<JobListManager::ManagerJL*, BSTArrayHeapAllocator>
struct JobListManager_ManagerJLPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t JobListManager_ManagerJLPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(JobListManager_ManagerJL*));
}
}   // namespace f4m_140cbfce0

// @f4 0x140cbfd70
// BSTArray<JobListManager::ManagerJL *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140cbfd80 {
struct JobListManager_ManagerJL;  // JobListManager::ManagerJL

// BSTArray<JobListManager::ManagerJL*, BSTArrayHeapAllocator>
struct JobListManager_ManagerJLPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void JobListManager_ManagerJLPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140cbfd80

// @f4 0x140cbfdc0
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> >::CArgs,BSResource::DAP,64> >::Destroy   bsresourceentrycache.h:796
namespace f4m_140cbfdd0 {
struct OwnedObject;
struct OwnedObject_140cbfac0;

// Allocator instance used for the block and the lock word that guards it.
extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;
void BSResource_EntryBase_dtor(OwnedObject_140cbfac0*);
void MemoryManager_UpdateInitState(uint64_t*,int*);
void MemoryManager_Deallocate(uint64_t*,OwnedObject*,int);

// Runs the finaliser and hands the block to the default allocator.
void BSResource_REntryCache_Destroy(void* unused, void* object)
{
    if (object == nullptr)
        return;

    BSResource_EntryBase_dtor((OwnedObject_140cbfac0*)object);

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState((uint64_t*)&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate((uint64_t*)&DAT_1438cc980, (OwnedObject*)object, false);
}
}   // namespace f4m_140cbfdd0

// @f4 0x140cbfe10
// BSTArray<JobListManager::ManagerJL *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140cbfe20 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_140cbfe20

// @f4 0x140cbfff0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> > >::FlushReleaseQueue   bsresourceentrydb.h:966
namespace f4m_140cc0000 {
extern "C" void BSResource_EntryBucketQueue_Process(void* a, void* b);

// Stores the incoming pointer in a stack local, then hands the pointer and its
// address to the free-list helper at the referenced offset.  // src: reasoned from call target
void BSResource_EntryDBBase_FlushReleaseQueue(char* p)
{
    char* local = p;
    BSResource_EntryBucketQueue_Process(p + 0x100600, &local);
}
}   // namespace f4m_140cc0000

// @f4 0x140cc0010
// BSResource::EntryDB<BSMaterialDB::DBTraits>::FlushReleases   bsresourceentrydb.h:1700
namespace f4m_140cc0020 {
extern "C" void BSResource_EntryBucketQueue_Process(void* target, void** pptr);

struct _140cc0020_Inner {
    uint8_t arr[0x100600];
    uint64_t target;
};

struct _140cc0020_Obj {
    uint8_t pad00[0x100];
    _140cc0020_Inner inner;
};

// Flushes either all staged chunks or a single chunk from the inner buffer to the target sink.
// src: reasoned name
void FlushRange_140cc0020(_140cc0020_Obj* self, bool all) {
    if (all) {
        _140cc0020_Inner* p = &self->inner;
        void* ptr = p->arr;
        for (int i = 0; i < 0x20; ++i) {
            BSResource_EntryBucketQueue_Process(&p->target, &ptr);
        }
    } else {
        _140cc0020_Inner* p = &self->inner;
        void* ptr = p->arr;
        BSResource_EntryBucketQueue_Process(&p->target, &ptr);
    }
}
}   // namespace f4m_140cc0020

// @f4 0x140cc00a0
// BSTSingletonSDM<JobListManager::ServingThread,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140cc00b0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a6bd88;
extern SingletonSource DAT_145a6bdc0;
Singleton* JobListManager_ServingThread_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM()
{
    if (!DAT_145a6bd88)
        DAT_145a6bd88 = JobListManager_ServingThread_ctor(&DAT_145a6bdc0);
}
}   // namespace f4m_140cc00b0

// @f4 0x140cc00d0
// BSTSingletonSDMBase<BSTSDMTraits<JobListManager::ServingThread,BSTSingletonSDMOpStaticBuffer<JobListManager::ServingThread> > >::InitSDM   bstsingleton.h:101
namespace f4m_140cc00e0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a6bd88;
extern SingletonSource DAT_145a6bdc0;
Singleton* JobListManager_ServingThread_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM()
{
    if (!DAT_145a6bd88)
        DAT_145a6bd88 = JobListManager_ServingThread_ctor(&DAT_145a6bdc0);
}
}   // namespace f4m_140cc00e0

// @f4 0x140cc0160
// BSTSingletonSDM<JobListManager::ServingThread,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140cc0170 {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* DAT_145a6bd88;

// src: REASONED; Runs the virtual destructor and clears the static pointer.
void BSTSingletonSDM_KillSDM() {
    if (DAT_145a6bd88) {
        DAT_145a6bd88->Destroy(false);
        DAT_145a6bd88 = nullptr;
    }
}
}   // namespace f4m_140cc0170

// @f4 0x140cc0190
// BSTSingletonSDMBase<BSTSDMTraits<JobListManager::ServingThread,BSTSingletonSDMOpStaticBuffer<JobListManager::ServingThread> > >::KillSDM   bstsingleton.h:128
namespace f4m_140cc01a0 {
// JobListManager::ServingThread: the singleton object (destroyed through its virtual destructor).
class JobListManager_ServingThread {
public:
    virtual ~JobListManager_ServingThread();
};

extern JobListManager_ServingThread* g_145a6bd88;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<JobListManager::ServingThread,BSTSingletonSDMOpStaticBuffer<JobListManager::ServingThread>>>
struct JobListManager_ServingThreadSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void JobListManager_ServingThreadSDMBase::KillSDM()
{
    if (g_145a6bd88) {
        g_145a6bd88->~JobListManager_ServingThread();
        g_145a6bd88 = nullptr;
    }
}
}   // namespace f4m_140cc01a0

// @f4 0x140cc01c0
// BSResource::EntryQueue<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> >::CArgs> >::Pop   bsresourceentryqueue.h:71
namespace f4m_140cc01d0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t pad[0x18];
    QueueNode* next;
};

struct LockedQueue {
    long lock;
    uint32_t pad_04;
    QueueNode* head;
    QueueNode** tail;
};

// Pops the head of a lock-protected queue into *out; returns whether one was taken.
bool BSResource_EntryQueue_Pop(LockedQueue* queue, QueueNode** out)
{
    unsigned int spins = 0;
    while (_InterlockedCompareExchange(&queue->lock, 1, 0) != 0) {
        if (spins < 10000) {
            ++spins;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    _mm_mfence();
    bool popped;
    QueueNode* node = queue->head;
    if (node) {
        *out = node;
        queue->head = node->next;
        node->next = 0;
        popped = true;
        if (queue->head == 0)
            queue->tail = &queue->head;
    } else {
        popped = false;
    }
    _mm_mfence();
    _InterlockedExchange(&queue->lock, 0);
    return popped;
}
}   // namespace f4m_140cc01d0

// @f4 0x140cc0480
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> > >::ReleaseEntry   bsresourceentrydb.h:588
namespace f4m_140cc0490 {
extern "C" {
extern char FUN_1437892a8;
extern uint8_t FUN_1438cc980[];
extern uint32_t FUN_1438cce00;
bool __fastcall BSMaterialDB_DBTraits_IsReleasable(void* entry, void* data);
void __fastcall BSMaterialDB_DBTraits_Destroy(void* data);
void __fastcall BSResource_EntryBase_dtor(void* entry);
void __fastcall MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void __fastcall MemoryManager_Deallocate(void* mgr, void* ptr, bool aligned);
void __fastcall BSResource_EntryQueue_Push(void* queue, void* entry);
}

namespace BSResource {

struct VolInt_140cc0490 {
    volatile long v;
    explicit VolInt_140cc0490(long x) : v(x) {}
};

struct Entry_140cc0490 {
    uint32_t uiHash;
    uint32_t pad04[2];
    VolInt_140cc0490 uiState;
    uint8_t pad10[0x10];
    uint8_t kData[8];
};

struct Queue_140cc0490 {
    uint8_t pad00[0x18];
};

struct EntryDBBase_140cc0490 {
    uint8_t pad00[0x80];
    VolInt_140cc0490 kLock;
    uint32_t pad84;
    Entry_140cc0490** ppTable;
    uint32_t uiCapacity;
    uint32_t uiTombstones;
    uint32_t uiCount;
    uint8_t pad9c[0x100564];
    Queue_140cc0490 aQueues[0x20];

    void ReleaseEntry(Entry_140cc0490* apEntry, uint32_t auiSlot);
};

// Releases a resource cache entry or defers it to a release queue if locked.
// src: PC_PDB_2019 0x140cc0490
void EntryDBBase_140cc0490::ReleaseEntry(Entry_140cc0490* apEntry, uint32_t auiSlot) {
    VolInt_140cc0490 desired((long)0x80000000);
    VolInt_140cc0490 expected(0);
    uint32_t res = 1;
    if (_InterlockedCompareExchange(&kLock.v, desired.v, expected.v) == 0) {
        _mm_mfence();
        res = 2;
        if (BSMaterialDB_DBTraits_IsReleasable(apEntry, apEntry->kData)) {
            VolInt_140cc0490 des2((long)0x70000000);
            VolInt_140cc0490 exp2((long)0x40000000);
            if (_InterlockedCompareExchange(&apEntry->uiState.v, des2.v, exp2.v) == 0x40000000) {
                uint32_t cap = uiCapacity;
                uint32_t mask = cap - 1;
                uint32_t idx = apEntry->uiHash & mask;
                Entry_140cc0490** table = ppTable;
                res = 3;
                uint32_t rem = cap;
                do {
                    Entry_140cc0490* cur = table[idx];
                    if (cur == apEntry) {
                        table[idx] = reinterpret_cast<Entry_140cc0490*>(&FUN_1437892a8);
                        ++uiTombstones;
                        --uiCount;
                        res = 0;
                        break;
                    }
                    if (cur == 0) {
                        rem = 1;
                    } else {
                        idx = (idx * 5 + 1) & mask;
                    }
                } while (--rem != 0);
            }
        }
        _mm_mfence();
        VolInt_140cc0490 zero(0);
        _InterlockedExchange(&kLock.v, zero.v);
    }

    if (res == 0 || res == 3) {
        BSMaterialDB_DBTraits_Destroy(apEntry->kData);
        if (apEntry) {
            BSResource_EntryBase_dtor(apEntry);
            if (FUN_1438cce00 != 2) {
                MemoryManager_UpdateInitState(FUN_1438cc980, &FUN_1438cce00);
            }
            MemoryManager_Deallocate(FUN_1438cc980, apEntry, false);
        }
    } else {
        BSResource_EntryQueue_Push(&aQueues[(auiSlot - 1) & 0x1f], apEntry);
    }
}

} // namespace BSResource
}   // namespace f4m_140cc0490

// @f4 0x140cc0630
// JobListManager::ManagerJL::Run   joblistmanager.cpp:484
namespace f4m_140cc0640 {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* handle, unsigned long milliseconds, int alertable);

struct Thread_140cc0640;
void BSJobs_JobList_Submit(Thread_140cc0640* thread, void* a, void* b); // signal

struct Thread_140cc0640
{
    void JobListManager_ManagerJL_Run(); // stop and wait

    void*  unk00;
    void*  handle;               // 0x08
    void (**onStopped)(void*);   // 0x10
};

void Thread_140cc0640::JobListManager_ManagerJL_Run()
{
    BSJobs_JobList_Submit(this, NULL, NULL);
    WaitForSingleObjectEx(handle, 0xffffffff, 0);
    if (onStopped)
    {
        (*onStopped)(NULL);
    }
}
}   // namespace f4m_140cc0640

// @f4 0x140cc0690
// JobListManager::JOBFUNC::SigSync   joblistmanager.cpp:460
namespace f4m_140cc06a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void JobListManager_JOBFUNC_SigSync()
{
}
}   // namespace f4m_140cc06a0

// @f4 0x140cc06c0
// JobListManager::ServingThread::Stop   joblistmanager.cpp:216
namespace f4m_140cc06d0 {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* handle, unsigned long milliseconds, int alertable);
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* handle);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

// A worker thread with start/stop events.
struct Worker_140cc06d0
{
    void JobListManager_ServingThread_Stop(); // stop

    uint8_t       unk00[0x58];
    void*         stopEvent;  // 0x58
    void*         doneEvent;  // 0x60
    uint8_t       unk68[4];
    bool          stopping;   // 0x6c
    bool          unk6D;
    volatile bool running;    // 0x6e
};

void Worker_140cc06d0::JobListManager_ServingThread_Stop()
{
    WaitForSingleObjectEx(doneEvent, 0xffffffff, 0);
    stopping = true;
    SetEvent(stopEvent);
    while (running)
    {
        Sleep(0);
    }
}
}   // namespace f4m_140cc06d0

// @f4 0x140cc0710
// JobListManager::ServingThread::ThreadProc   joblistmanager.cpp:260
namespace f4m_140cc0720 {
typedef void* HANDLE;
typedef unsigned long DWORD;

extern "C"
{
    __declspec(dllimport) HANDLE CreateEventA(void* security, int manualReset, int initialState, const char* name);
    __declspec(dllimport) DWORD WaitForSingleObjectEx(HANDLE event, DWORD timeout, int alertable);
    __declspec(dllimport) int ResetEvent(HANDLE event);
    __declspec(dllimport) int SetEvent(HANDLE event);
    __declspec(dllimport) int CloseHandle(HANDLE handle);
}

const DWORD infiniteWait = ~0ul;

struct ThreadContext;
extern ThreadContext BSGraphics_gRenderer;

struct EventWorker
{
    enum Command
    {
        ProcessQueued = 1,
        FlushQueued = 2
    };

    std::aligned_storage<0x58, 8>::type workerState;
    HANDLE workReady;
    HANDLE workComplete;
    Command command;
    volatile bool stopRequested;
    bool wakeRequested;
    volatile bool running;
};

void BSSystemFileStreamer_SetThreadEventFlag(HANDLE* threadEvent);
void BSGraphics_Renderer_SetContext(ThreadContext* context, void* threadState);
void JobListManager_ServingThread_RunJobLists(EventWorker* worker);
void JobListManager_ServingThread_DisplayLoadingScreen(EventWorker* worker);
void BSSystemFileStreamer_WaitInactive(DWORD timeout);

DWORD JobListManager_ServingThread_ThreadProc(EventWorker* worker)
{
    HANDLE threadEvent = CreateEventA(0, 0, 0, 0);
    BSSystemFileStreamer_SetThreadEventFlag(&threadEvent);
    BSGraphics_Renderer_SetContext(&BSGraphics_gRenderer, 0);

    worker->running = true;
    while (!worker->stopRequested)
    {
        WaitForSingleObjectEx(worker->workReady, infiniteWait, 0);
        ResetEvent(worker->workComplete);
        switch (worker->command)
        {
        case EventWorker::ProcessQueued:
            JobListManager_ServingThread_RunJobLists(worker);
            break;
        case EventWorker::FlushQueued:
            JobListManager_ServingThread_DisplayLoadingScreen(worker);
            break;
        }
        SetEvent(worker->workComplete);
    }
    BSSystemFileStreamer_WaitInactive(infiniteWait);
    worker->running = false;
    CloseHandle(threadEvent);
    return 0;
}
}   // namespace f4m_140cc0720

// @f4 0x140cc0840
// JobListManager::ManagerJL::WaitOnEvent   joblistmanager.cpp:500
namespace f4m_140cc0850 {
void BSJobs_JobList_Wait(char*);
extern void* imp_WaitForSingleObjectEx;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void JobListManager_ManagerJL_WaitOnEvent(char* arg0, uint32_t arg1)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x8));
    uint32_t value2 = arg1 | 0xffffffff;
    reinterpret_cast<void (*)(char*, uint32_t, uint32_t)>(imp_WaitForSingleObjectEx)(value1, value2, 0);
    BSJobs_JobList_Wait(arg0);
}
}   // namespace f4m_140cc0850

// @f4 0x140cc0880
// std::unique_ptr<JobListManager::ManagerJL,std::default_delete<JobListManager::ManagerJL> >::_Delete   memory:1442
namespace f4m_140cc0890 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void BSJobs_JobList_dtor(char*);
extern void* imp_CloseHandle;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void std_unique_ptr_Delete(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>((value1 + 0x8));
        reinterpret_cast<void (*)(char*)>(imp_CloseHandle)(value2);
        BSJobs_JobList_dtor(value1);
        int value5 = DAT_1438cce00;
        if (value5 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(value1, false);
    }
}
}   // namespace f4m_140cc0890

// @f4 0x140cc0960
// std::unique_ptr<JobListManager::ManagerJL,std::default_delete<JobListManager::ManagerJL> >::reset   memory:1432
namespace f4m_140cc0970 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void BSJobs_JobList_dtor(char*);
extern void* imp_CloseHandle;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void std_unique_ptr_reset(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    if (arg1 != value1) {
        if (value1 != 0) {
            char* value2 = *reinterpret_cast<char**>((value1 + 0x8));
            reinterpret_cast<void (*)(char*)>(imp_CloseHandle)(value2);
            BSJobs_JobList_dtor(value1);
            int value5 = DAT_1438cce00;
            if (value5 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(value1, false);
        }
        *reinterpret_cast<char**>(arg0) = arg1;
    }
}
}   // namespace f4m_140cc0970

// @f4 0x142a9b2c0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a9b2d0 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142a9b2d0

// @f4 0x142a9b2f0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a9b300 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a9b300

// @f4 0x142a9b300
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bstsingleton.h:138
namespace f4m_142a9b310 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a9b310()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a9b310

// @f4 0x142a9b350
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a9b360 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a9b360

// @f4 0x142a9b360
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a9b370 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a9b370

// @f4 0x142a9b370
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSDistantTreeBlock *,BSResource::EntryDBTraits<BGSBttDB::DBTraits,BSResource::EntryDB<BGSBttDB::DBTraits   bsresourcestreamer.h:162
namespace f4m_142a9b380 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a9b380

// @f4 0x142a9b380
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> >:   bsresourcestreamer.h:162
namespace f4m_142a9b390 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a9b390

// @f4 0x142a9b390
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142a9b3a0 {
void destroy_MaxKeyValue_5();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142a9b3a0

// @f4 0x142a9b3a0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a9b3b0 {
void destroy_MaxKeyValue_6();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_6()
{
    atexit_f(destroy_MaxKeyValue_6);
}
}   // namespace f4m_142a9b3b0

// @f4 0x142a9b3b0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTrait   bsresourcestreamer.h:162
namespace f4m_142a9b3c0 {
void destroy_MaxKeyValue_7();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_7()
{
    atexit_f(destroy_MaxKeyValue_7);
}
}   // namespace f4m_142a9b3c0

// @f4 0x142a9b3c0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::Data *,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSResourc   bsresourcestreamer.h:162
namespace f4m_142a9b3d0 {
void destroy_MaxKeyValue_8();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_8()
{
    atexit_f(destroy_MaxKeyValue_8);
}
}   // namespace f4m_142a9b3d0

// @f4 0x142a9b3d0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a9b3e0 {
void destroy_MaxKeyValue_9();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_9()
{
    atexit_f(destroy_MaxKeyValue_9);
}
}   // namespace f4m_142a9b3e0

// @f4 0x142a9b3e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,BSResource::EntryDBTraits<BGSCombinedCellGeomet   bsresourcestreamer.h:162
namespace f4m_142a9b3f0 {
void destroy_MaxKeyValue_10();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_10()
{
    atexit_f(destroy_MaxKeyValue_10);
}
}   // namespace f4m_142a9b3f0

// @f4 0x142a9b3f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142a9b400 {
void destroy_MaxKeyValue_11();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_11()
{
    atexit_f(destroy_MaxKeyValue_11);
}
}   // namespace f4m_142a9b400

// @f4 0x142a9b400
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BS   bsresourcestreamer.h:162
namespace f4m_142a9b410 {
void destroy_MaxKeyValue_12();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_12()
{
    atexit_f(destroy_MaxKeyValue_12);
}
}   // namespace f4m_142a9b410

// @f4 0x142a9b410
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSF   bsresourcestreamer.h:162
namespace f4m_142a9b420 {
void destroy_MaxKeyValue_13();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_13()
{
    atexit_f(destroy_MaxKeyValue_13);
}
}   // namespace f4m_142a9b420

// @f4 0x142a9b420
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a9b430 {
void destroy_MaxKeyValue_14();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_14()
{
    atexit_f(destroy_MaxKeyValue_14);
}
}   // namespace f4m_142a9b430

// @f4 0x142a9b430
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a9b440 {
void destroy_MaxKeyValue_15();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_15()
{
    atexit_f(destroy_MaxKeyValue_15);
}
}   // namespace f4m_142a9b440

// @f4 0x142a9b440
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDoneParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a9b450 {
extern unsigned char BGSProcedureTyped_ProcedureTypeName[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_ProcedureTypeName();

void init_ProcedureTypeName()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName);
    atexit_f(destroy_ProcedureTypeName);
}
}   // namespace f4m_142a9b450

// @f4 0x142a9b460
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureRangeParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a9b470 {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_2[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_ProcedureTypeName_2();

void init_ProcedureTypeName_2()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName_2);
    atexit_f(destroy_ProcedureTypeName_2);
}
}   // namespace f4m_142a9b470

// @f4 0x142a9b480
// `dynamic initializer for 'BGSTypedItem<BGSProcedureDoneExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a9b490 {
extern unsigned char BGSTypedItem_TypeName[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName();

void init_TypeName()
{
    BSFixedString_ctor(BGSTypedItem_TypeName);
    atexit_f(destroy_TypeName);
}
}   // namespace f4m_142a9b490

// @f4 0x142a9b4a0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureRangeExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a9b4b0 {
extern unsigned char BGSTypedItem_TypeName_2[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_2();

void init_TypeName_2()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_2);
    atexit_f(destroy_TypeName_2);
}
}   // namespace f4m_142a9b4b0

// @f4 0x142a9b4c0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName''   bgstypeditem.h:57
namespace f4m_142a9b4d0 {
extern unsigned char BGSTypedItem_TypeName_3[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_3();

void init_TypeName_3()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_3);
    atexit_f(destroy_TypeName_3);
}
}   // namespace f4m_142a9b4d0

// @f4 0x142a9b4e0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a9b4f0 {
extern unsigned char BGSTypedItem_TypeName_4[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_4();

void init_TypeName_4()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_4);
    atexit_f(destroy_TypeName_4);
}
}   // namespace f4m_142a9b4f0

// @f4 0x142a9b500
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a9b510 {
extern unsigned char BGSTypedItem_TypeName_5[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_5();

void init_TypeName_5()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_5);
    atexit_f(destroy_TypeName_5);
}
}   // namespace f4m_142a9b510

// @f4 0x142a9b520
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a9b530 {
extern unsigned char BGSTypedItem_TypeName_6[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_6();

void init_TypeName_6()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_6);
    atexit_f(destroy_TypeName_6);
}
}   // namespace f4m_142a9b530

// @f4 0x142a9b540
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a9b550 {
extern unsigned char BGSTypedItem_TypeName_7[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_7();

void init_TypeName_7()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_7);
    atexit_f(destroy_TypeName_7);
}
}   // namespace f4m_142a9b550

// @f4 0x142a9b560
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a9b570 {
extern unsigned char BGSTypedItem_TypeName_8[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_8();

void init_TypeName_8()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_8);
    atexit_f(destroy_TypeName_8);
}
}   // namespace f4m_142a9b570

// @f4 0x142a9b580
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a9b590 {
extern unsigned char BGSTypedItem_TypeName_9[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_9();

void init_TypeName_9()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_9);
    atexit_f(destroy_TypeName_9);
}
}   // namespace f4m_142a9b590

// @f4 0x142a9b5a0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a9b5b0 {
extern unsigned char BGSTypedItem_TypeName_10[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_10();

void init_TypeName_10()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_10);
    atexit_f(destroy_TypeName_10);
}
}   // namespace f4m_142a9b5b0

// @f4 0x142a9b5c0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a9b5d0 {
extern unsigned char BGSTypedItem_TypeName_11[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_11();

void init_TypeName_11()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_11);
    atexit_f(destroy_TypeName_11);
}
}   // namespace f4m_142a9b5d0

// @f4 0x142a9b5e0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a9b5f0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a9b5f0

// @f4 0x142a9b600
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a9b610 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a9b610

// @f4 0x142a9b620
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a9b630 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a9b630

// @f4 0x142a9b630
// JobListManager::`dynamic initializer for 'bMultiThreadMovement''   joblistmanager.cpp:510
namespace f4m_142a9b640 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting JobListManager_bMultiThreadMovement;   // INISetting "bMultiThreadMovement:General"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void JobListManager_destroy_bMultiThreadMovement();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bMultiThreadMovement:General": registers it with the INISettingCollection.
// src: STRING "bMultiThreadMovement:General" (the key of the setting at JobListManager_bMultiThreadMovement)
void InitINISetting_bMultiThreadMovement_General()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&JobListManager_bMultiThreadMovement);
    etMemContextS = uiSaved;
    atexit_f(JobListManager_destroy_bMultiThreadMovement);
}
}   // namespace f4m_142a9b640

// @f4 0x142a9b690
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a9b6a0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a9b6a0

// @f4 0x142a9b6b0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a9b6c0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a9b6c0

// @f4 0x142a9b6d0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a9b6e0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a9b6e0

// @f4 0x142a9b6f0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a9b700 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a9b700

// @f4 0x142a9b710
// JobListManager::`dynamic initializer for 'pJobListA''   joblistmanager.cpp:525
namespace f4m_142a9b720 {
extern unsigned char JobListManager_pJobListA[];
extern unsigned char DAT_145a6bd50[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void JobListManager_destroy_pJobListA();

void JobListManager_init_pJobListA()
{
    BSTArrayHeapAllocator_ctor(JobListManager_pJobListA);
    BSTArrayBase_ctor(DAT_145a6bd50);
    atexit_f(JobListManager_destroy_pJobListA);
}
}   // namespace f4m_142a9b720

// @f4 0x142a9b740
// JobListManager::`dynamic initializer for 'pPlayerClothJobList''   joblistmanager.cpp:523
namespace f4m_142a9b750 {
void JobListManager_destroy_pPlayerClothJobList();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void JobListManager_init_pPlayerClothJobList()
{
    atexit_f(JobListManager_destroy_pPlayerClothJobList);
}
}   // namespace f4m_142a9b750

// @f4 0x142a9b750
// JobListManager::`dynamic initializer for 'pPostPhysicsUpdateJobList''   joblistmanager.cpp:522
namespace f4m_142a9b760 {
void JobListManager_destroy_pPostPhysicsUpdateJobList();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void JobListManager_init_pPostPhysicsUpdateJobList()
{
    atexit_f(JobListManager_destroy_pPostPhysicsUpdateJobList);
}
}   // namespace f4m_142a9b760

// @f4 0x142a9b760
// BSScript::Constants::`dynamic initializer for 'sBaseObjectNameC''   bsscriptconstants.h:46
namespace f4m_142a9b770 {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_f;
extern void BSFixedString_ctor_2(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sBaseObjectNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sBaseObjectNameC()
{
    BSFixedString_ctor_2(&sBaseObjectNameC_f, "ScriptObject");
    atexit_f(BSScript_Constants_destroy_sBaseObjectNameC);
}
}   // namespace f4m_142a9b770

// @f4 0x142a9b790
// BSScript::Constants::`dynamic initializer for 'sEmptyStateNameC''   bsscriptconstants.h:42
namespace f4m_142a9b7a0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sEmptyStateNameC_f[];
void BSFixedString_ctor_2(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sEmptyStateNameC();

void BSScript_Constants_init_sEmptyStateNameC()
{
    BSFixedString_ctor_2(sEmptyStateNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sEmptyStateNameC);
}
}   // namespace f4m_142a9b7a0

// @f4 0x142a9b7c0
// BSScript::Constants::`dynamic initializer for 'sSelfVarNameC''   bsscriptconstants.h:45
namespace f4m_142a9b7d0 {
class BSFixedString;

extern BSFixedString sSelfVarNameC_f;
extern void BSFixedString_ctor_2(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sSelfVarNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sSelfVarNameC()
{
    BSFixedString_ctor_2(&sSelfVarNameC_f, "self");
    atexit_f(BSScript_Constants_destroy_sSelfVarNameC);
}
}   // namespace f4m_142a9b7d0

// @f4 0x142a9b7f0
// BSScript::Constants::`dynamic initializer for 'sStateVarNameC''   bsscriptconstants.h:44
namespace f4m_142a9b800 {
class BSFixedString;

extern BSFixedString sStateVarNameC_f;
extern void BSFixedString_ctor_2(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sStateVarNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sStateVarNameC()
{
    BSFixedString_ctor_2(&sStateVarNameC_f, "::State");
    atexit_f(BSScript_Constants_destroy_sStateVarNameC);
}
}   // namespace f4m_142a9b800

// @f4 0x142a9b820
// BSScript::Constants::`dynamic initializer for 'sUngroupedPropertyGroupNameC''   bsscriptconstants.h:43
namespace f4m_142a9b830 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sUngroupedPropertyGroupNameC_f[];
void BSFixedString_ctor_2(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC();

void BSScript_Constants_init_sUngroupedPropertyGroupNameC()
{
    BSFixedString_ctor_2(sUngroupedPropertyGroupNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sUngroupedPropertyGroupNameC);
}
}   // namespace f4m_142a9b830

// @f4 0x142a9b850
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a9b860 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a6bd74;
extern float DAT_145a6bd78;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a6bd74 = fBS2HkScaleSC_f;
	DAT_145a6bd78 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a9b860

// @f4 0x142a9b880
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a9b890 {
struct Point142a9b890 {
    float x, y, z;
};

extern Point142a9b890 vHk2BSScaleSC_f;
// 69.99125
extern const float fHk2BSScaleSC;

// Static initializer: set every component of the global point at vHk2BSScaleSC_f to fHk2BSScaleSC (69.99125).
void bhkConvert_init_vHk2BSScaleSC()
{
    const float value = fHk2BSScaleSC;
    vHk2BSScaleSC_f.x = value;
    vHk2BSScaleSC_f.y = value;
    vHk2BSScaleSC_f.z = value;
}
}   // namespace f4m_142a9b890

// @f4 0x142bd7620
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bd7630 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void destroy_HandleEntries()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142bd7630

// @f4 0x142bd7680
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bd7690 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bd7690

// @f4 0x142bd7690
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::
namespace f4m_142bd76a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bd76a0

// @f4 0x142bd76a0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSDistantTreeBlock *,BSResource::EntryDBTraits<BGSBttDB::DBTraits,BSResource::EntryDB<BGSBttDB::DB
namespace f4m_142bd76b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bd76b0

// @f4 0x142bd76b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTrai
namespace f4m_142bd76c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bd76c0

// @f4 0x142bd76c0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142bd76d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bd76d0

// @f4 0x142bd76d0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bd76e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bd76e0

// @f4 0x142bd76e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::D
namespace f4m_142bd76f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142bd76f0

// @f4 0x142bd76f0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::Data *,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSR
namespace f4m_142bd7700 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142bd7700

// @f4 0x142bd7700
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bd7710 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_9()
{
}
}   // namespace f4m_142bd7710

// @f4 0x142bd7710
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,BSResource::EntryDBTraits<BGSCombinedCell
namespace f4m_142bd7720 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_10()
{
}
}   // namespace f4m_142bd7720

// @f4 0x142bd7720
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bd7730 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_11()
{
}
}   // namespace f4m_142bd7730

// @f4 0x142bd7730
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTra
namespace f4m_142bd7740 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_12()
{
}
}   // namespace f4m_142bd7740

// @f4 0x142bd7740
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTrai
namespace f4m_142bd7750 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_13()
{
}
}   // namespace f4m_142bd7750

// @f4 0x142bd7750
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bd7760 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_14()
{
}
}   // namespace f4m_142bd7760

// @f4 0x142bd7760
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureD
namespace f4m_142bd7770 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_15()
{
}
}   // namespace f4m_142bd7770

// @f4 0x142bd7770
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDoneParamTypes>::ProcedureTypeName''
namespace f4m_142bd7780 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName); }
}   // namespace f4m_142bd7780

// @f4 0x142bd7780
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureRangeParamTypes>::ProcedureTypeName''
namespace f4m_142bd7790 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_2;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_2() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_2); }
}   // namespace f4m_142bd7790

// @f4 0x142bd7790
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureDoneExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bd77a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName;
void BSFixedString_dtor(void *object);

void destroy_TypeName() { BSFixedString_dtor(&BGSTypedItem_TypeName); }
}   // namespace f4m_142bd77a0

// @f4 0x142bd77a0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureRangeExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bd77b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_2;
void BSFixedString_dtor(void *object);

void destroy_TypeName_2() { BSFixedString_dtor(&BGSTypedItem_TypeName_2); }
}   // namespace f4m_142bd77b0

// @f4 0x142bd77b0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName''
namespace f4m_142bd77c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_3;
void BSFixedString_dtor(void *object);

void destroy_TypeName_3() { BSFixedString_dtor(&BGSTypedItem_TypeName_3); }
}   // namespace f4m_142bd77c0

// @f4 0x142bd77c0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bd77d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_4;
void BSFixedString_dtor(void *object);

void destroy_TypeName_4() { BSFixedString_dtor(&BGSTypedItem_TypeName_4); }
}   // namespace f4m_142bd77d0

// @f4 0x142bd77d0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bd77e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_5;
void BSFixedString_dtor(void *object);

void destroy_TypeName_5() { BSFixedString_dtor(&BGSTypedItem_TypeName_5); }
}   // namespace f4m_142bd77e0

// @f4 0x142bd77e0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bd77f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_6;
void BSFixedString_dtor(void *object);

void destroy_TypeName_6() { BSFixedString_dtor(&BGSTypedItem_TypeName_6); }
}   // namespace f4m_142bd77f0

// @f4 0x142bd77f0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bd7800 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_7;
void BSFixedString_dtor(void *object);

void destroy_TypeName_7() { BSFixedString_dtor(&BGSTypedItem_TypeName_7); }
}   // namespace f4m_142bd7800

// @f4 0x142bd7800
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bd7810 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_8;
void BSFixedString_dtor(void *object);

void destroy_TypeName_8() { BSFixedString_dtor(&BGSTypedItem_TypeName_8); }
}   // namespace f4m_142bd7810

// @f4 0x142bd7810
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bd7820 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_9;
void BSFixedString_dtor(void *object);

void destroy_TypeName_9() { BSFixedString_dtor(&BGSTypedItem_TypeName_9); }
}   // namespace f4m_142bd7820

// @f4 0x142bd7820
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bd7830 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_10;
void BSFixedString_dtor(void *object);

void destroy_TypeName_10() { BSFixedString_dtor(&BGSTypedItem_TypeName_10); }
}   // namespace f4m_142bd7830

// @f4 0x142bd7830
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bd7840 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_11;
void BSFixedString_dtor(void *object);

void destroy_TypeName_11() { BSFixedString_dtor(&BGSTypedItem_TypeName_11); }
}   // namespace f4m_142bd7840

// @f4 0x142bd7840
// JobListManager::`dynamic atexit destructor for 'bMultiThreadMovement''
namespace f4m_142bd7850 {
// JobListManager_destroy_bMultiThreadMovement: exit-time destruction of a static INI setting. Removes the setting from the INI
// setting collection, then runs the Setting base teardown.

class INISettingCollection;
template <class T> class SettingT;

class SettingCollection
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void RemoveSetting(void* a_setting);
};

extern SettingCollection* SettingT_pCollection;

void SettingT_InitCollection();
void Setting_dtor(void* a_setting);

template <class T>
class SettingT
{
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }

    unsigned char pad08[0x10];
};

extern SettingT<INISettingCollection> JobListManager_bMultiThreadMovement;

void JobListManager_destroy_bMultiThreadMovement()
{
    JobListManager_bMultiThreadMovement.~SettingT();
}
}   // namespace f4m_142bd7850

// @f4 0x142bd7880
// JobListManager::`dynamic atexit destructor for 'pJobListA''
namespace f4m_142bd7890 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray JobListManager_pJobListA;
void BSTArray_DestructItems(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void JobListManager_destroy_pJobListA()
{
    if (JobListManager_pJobListA.heap.data) {
        BSTArray_DestructItems(&JobListManager_pJobListA, 0, JobListManager_pJobListA.base.size);
        JobListManager_pJobListA.heap.Deallocate();
        JobListManager_pJobListA.base.size = 0;
    }
    BSTArrayBase_dtor(&JobListManager_pJobListA.base);
    BSTArrayHeapAllocator_dtor(&JobListManager_pJobListA.heap);
}
}   // namespace f4m_142bd7890

// @f4 0x142bd78e0
// JobListManager::`dynamic atexit destructor for 'pPlayerClothJobList''
namespace f4m_142bd78f0 {
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle);

extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// Stand-in for the singleton's class; its destructor is BSJobs_JobList_dtor.
class Worker_FUN_141b50370
{
public:
    ~Worker_FUN_141b50370() throw();

    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
    }

    void* pad00;
    void* handle;       // 0x08
};

extern Worker_FUN_141b50370* JobListManager_pPlayerClothJobList;

// Closes the singleton's handle and destroys it.
void JobListManager_destroy_pPlayerClothJobList()
{
    Worker_FUN_141b50370* worker = JobListManager_pPlayerClothJobList;
    if (worker)
    {
        CloseHandle(worker->handle);
        delete worker;
    }
}
}   // namespace f4m_142bd78f0

// @f4 0x142bd7940
// JobListManager::`dynamic atexit destructor for 'pPostPhysicsUpdateJobList''
namespace f4m_142bd7950 {
extern "C" MemoryManager DAT_1438cc980;
extern "C" int32_t DAT_1438cce00;

// The session singleton; its second member is the OS handle.  src: reasoned name
struct Session {
    uint8_t m_pad00[8];
    void* m_handle;  // +0x08
};

extern "C" Session* JobListManager_pPostPhysicsUpdateJobList;

// Releases the session's sub-objects.  src: reasoned name
extern "C" void BSJobs_JobList_dtor(void* object);
// Runs the memory manager's one-time initialisation.  src: reasoned name
extern "C" void MemoryManager_UpdateInitState(void* memoryManager, int32_t* state);

extern "C" __declspec(dllimport) int32_t __stdcall CloseHandle(void* handle);

// Closes the session handle and frees the session singleton.  src: reasoned name
void DestroySession()
{
    Session* session = JobListManager_pPostPhysicsUpdateJobList;
    if (session != NULL) {
        CloseHandle(session->m_handle);
        BSJobs_JobList_dtor(session);

        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

        DAT_1438cc980.Deallocate(session, false);
    }
}
}   // namespace f4m_142bd7950

// @f4 0x142bd79a0
// BSScript::Constants::`dynamic atexit destructor for 'sBaseObjectNameC''
namespace f4m_142bd79b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sBaseObjectNameC() { BSFixedString_dtor(&sBaseObjectNameC_f); }
}   // namespace f4m_142bd79b0

// @f4 0x142bd79b0
// BSScript::Constants::`dynamic atexit destructor for 'sEmptyStateNameC''
namespace f4m_142bd79c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sEmptyStateNameC() { BSFixedString_dtor(&sEmptyStateNameC_f); }
}   // namespace f4m_142bd79c0

// @f4 0x142bd79c0
// BSScript::Constants::`dynamic atexit destructor for 'sSelfVarNameC''
namespace f4m_142bd79d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sSelfVarNameC() { BSFixedString_dtor(&sSelfVarNameC_f); }
}   // namespace f4m_142bd79d0

// @f4 0x142bd79d0
// BSScript::Constants::`dynamic atexit destructor for 'sStateVarNameC''
namespace f4m_142bd79e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sStateVarNameC() { BSFixedString_dtor(&sStateVarNameC_f); }
}   // namespace f4m_142bd79e0

// @f4 0x142bd79e0
// BSScript::Constants::`dynamic atexit destructor for 'sUngroupedPropertyGroupNameC''
namespace f4m_142bd79f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_f); }
}   // namespace f4m_142bd79f0
