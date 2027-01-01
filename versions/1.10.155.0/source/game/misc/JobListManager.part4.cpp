// @f4 0x140cbe2b0
// JobListManager::ActorAndCellUpdates   joblistmanager.cpp:1366
#include "f4_common.h"
typedef uint64_t vfunc_t(...);

class Actor;
class AnimationFileManagerSingleton;
class BGSFootIkRaycastInterfaceDB;
class BGSRangeFormationsSingleton;
class BGSSceneFillerSingleton;
class CombatManager;
class Main;
class PlayerCharacter;
class ProcessLists;
class TES;
class TESObjectCELL;
class bhkWorld;
namespace BSJobs {
class JobList;
enum SyncType {};
}
namespace BSPrecomputedVisibility {
class MultiCellVisibilityData;
}
namespace Workshop { void UpdateItemPositions(); }
namespace Workshop { bool QEnabled(); }
void JobListManager_ActorAndCellUpdates(uint8_t *a1);
namespace BSJobs {
class JobList {
public:
    void InsertSyncPoint(::BSJobs::SyncType);
    void Submit(::BSJobs::JobList *, bool);
};
}
namespace BSPrecomputedVisibility {
class MultiCellVisibilityData {
public:
    bool GetQueryLaunched() const;
};
}
class AnimationFileManagerSingleton {
public:
    void Update();
};
class BGSFootIkRaycastInterfaceDB {
public:
    void ResetFootIKCastResults();
};
class BGSRangeFormationsSingleton {
public:
    void Update();
};
class BGSSceneFillerSingleton {
public:
    void UpdateSceneFillers();
};
class CombatManager {
public:
    void QueueCombatJobs(::BSJobs::JobList &) const;
};
class Main {
public:
    void OnIdle_PollControls();
    void OnIdle_UpdatePlayer();
    void LaunchVisibilityQueries();
};
class PlayerCharacter {
public:
    bool HasRequestedPositionPlayer() const;
};
class ProcessLists {
public:
    void RunActorUpdates(float, bool);
    void QueueActorProcesses(::BSJobs::JobList &, ::BSJobs::JobList &);
    void UpdateClothLOD(::Actor &, float, float, unsigned int &, float &);
};
class TES {
public:
    void UpdateCellAnimations(::BSJobs::JobList *);
};
class TESObjectCELL {
public:
    ::bhkWorld * GetbhkWorld() const;
};

extern char DAT_14378e4e0;
extern uint8_t * DAT_1458ceb20;
extern uint8_t * DAT_1458cee98;
extern uint8_t * DAT_1458d0aa8;
extern uint8_t * DAT_1459d7600;
extern uint8_t * DAT_1459d9dc8;
extern uint8_t * DAT_1459db6a8;
extern uint8_t * DAT_145a057e0;
extern uint32_t JobListManager_DynamicJobListIndex;
extern uint32_t JobListManager_ActorProcessJobListIndex;
extern uint8_t * JobListManager_pPlayerClothJobList;
extern int64_t JobListManager_pJobListA;
extern uint32_t numJobsListManagerThreadsC;
extern uint32_t DAT_145a6bd84;
extern uint8_t * appMain;
extern uint8_t * tes_f;
extern uint8_t * pPlayer;

uint64_t JobListManager_SkyUD(...);
uint64_t JobListManager_FinishClothStep(...);
uint64_t JobListManager_PlayerClothFilter(...);

void BSJobs_JobList_AddJob(uint8_t *, vfunc_t *, uint8_t *, char *);

void bhkWorld_BuildClothJobsForStep(uint8_t *, uint8_t *, vfunc_t *);

void JobListManager_ActorAndCellUpdates(uint8_t *a1)
{
    uint8_t *self;
    uint8_t *this_00;
    bool v1;
    uint8_t *this_01;
    uint32_t home_10;
    float home_18;

    ((::ProcessLists *)(DAT_1458cee98))->RunActorUpdates(0.0f, false);
    ((::BGSSceneFillerSingleton *)(DAT_145a057e0))->UpdateSceneFillers();
    ((::BGSRangeFormationsSingleton *)(DAT_1458ceb20))->Update();
    if (DAT_1459db6a8 != (uint8_t *)0x0) {
        ((::AnimationFileManagerSingleton *)(DAT_1459db6a8))->Update();
    }
    ((::BGSFootIkRaycastInterfaceDB *)(DAT_1459d7600))->ResetFootIKCastResults();
    self = *(uint8_t **)(JobListManager_pJobListA + (uint64_t)JobListManager_ActorProcessJobListIndex * 8);
    this_00 = *(uint8_t **)(JobListManager_pJobListA + (uint64_t)JobListManager_DynamicJobListIndex * 8);
    BSJobs_JobList_AddJob(this_00,JobListManager_SkyUD,(uint8_t *)0x0,"Sky");
    ((::ProcessLists *)(DAT_1458cee98))->QueueActorProcesses(*(::BSJobs::JobList *)(self), *(::BSJobs::JobList *)(this_00));
    ((::BSJobs::JobList *)(self))->InsertSyncPoint((::BSJobs::SyncType)(1));
    ((::BSJobs::JobList *)(self))->InsertSyncPoint((::BSJobs::SyncType)(2));
    ((::CombatManager *)(DAT_1459d9dc8))->QueueCombatJobs(*(::BSJobs::JobList *)(self));
    v1 = ::Workshop::QEnabled();
    if (v1) {
        ::Workshop::UpdateItemPositions();
    }
    ((::TES *)(tes_f))->UpdateCellAnimations((::BSJobs::JobList *)(self));
    ((::Main *)(appMain))->OnIdle_PollControls();
    ((::Main *)(appMain))->OnIdle_UpdatePlayer();
    if ((*(uint8_t **)(pPlayer + 0xb8) != (uint8_t *)0x0) && (this_01 = ((uint8_t *)(((::TESObjectCELL *)(*(uint8_t **)(pPlayer + 0xb8)))->GetbhkWorld())), this_01 != (uint8_t *)0x0)) {
        if ((DAT_145a6bd84 & 1) == 0) {
            DAT_145a6bd84 = DAT_145a6bd84 | 1;
            numJobsListManagerThreadsC = 6;
        }
        home_10 = 0;
        home_18 = 0.0f;
        ((::ProcessLists *)(DAT_1458cee98))->UpdateClothLOD(*(::Actor *)(pPlayer), 0.0f, 1.0f / (float)numJobsListManagerThreadsC, *(unsigned int *)(&home_10), *(float *)(&home_18));
        if (home_10 > 0) {
            bhkWorld_BuildClothJobsForStep(this_01,JobListManager_pPlayerClothJobList,JobListManager_PlayerClothFilter);
            ((::BSJobs::JobList *)(JobListManager_pPlayerClothJobList))->InsertSyncPoint((::BSJobs::SyncType)(1));
            ((::BSJobs::JobList *)(JobListManager_pPlayerClothJobList))->InsertSyncPoint((::BSJobs::SyncType)(2));
        }
        BSJobs_JobList_AddJob(JobListManager_pPlayerClothJobList,JobListManager_FinishClothStep,(uint8_t *)0x0,(char *)0x0);
        ((::BSJobs::JobList *)(JobListManager_pPlayerClothJobList))->Submit((::BSJobs::JobList *)((uint8_t *)0x0), false);
    }
    if (((DAT_14378e4e0 == '\x01') && (v1 = ((::BSPrecomputedVisibility::MultiCellVisibilityData *)(DAT_1458d0aa8))->GetQueryLaunched(), !v1)) && (v1 = ((::PlayerCharacter *)((uint8_t *)pPlayer))->HasRequestedPositionPlayer(), !v1)) {
        ((::Main *)(appMain))->LaunchVisibilityQueries();
    }
    return;
}
