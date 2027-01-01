#include <windows.h>
#include "bscore/bseventflags.h"
#include "bscore/bstarray.h"
#include "bscore/bstimer.h"
#include "bscore/bstsingleton.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsdevices/bsinputevent.h"
#include "bshavok/bhkworld.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/bsscaleformfileopener.h"
#include "bsmenu/menucursor.h"
#include "bsmenu/ui.h"
#include "bspathfinding/movementavoidboxmanager.h"
#include "bsresource/bsresourceentrydb.h"
#include "bssystem/bsjobs.h"
#include "bssystem/bsthreadstages.h"
#include "game/ai/actor.h"
#include "game/ai/animation/animationobjects.h"
#include "game/ai/attractionobjectlos.h"
#include "game/ai/camera/playercamera.h"
#include "game/ai/combat/combatmanager.h"
#include "game/ai/combat/hazard.h"
#include "game/ai/detection/actorknowledge.h"
#include "game/ai/detection/detectionmanager.h"
#include "game/ai/playercharacter.h"
#include "game/ai/processlists.h"
#include "game/interface/companionapp/pipboycompanionservice.h"
#include "game/interface/hud/huddatamodel.h"
#include "game/interface/menucontrols.h"
#include "game/interface/pipboymanager.h"
#include "game/magic/nonactormagiccaster.h"
#include "game/misc/joblistmanager.h"
#include "game/misc/joblistmanager.local.h"
#include "game/misc/main.h"
#include "game/misc/memorylevelmanager.h"
#include "game/script/bgsgamevm.h"
#include "gamebryo/corelibs/nimain/niobjectgarbage.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/animation/bgsfootikraycastinterfacedb.h"
#include "shared/distantterrain/bgsdistantobjectblock.h"
#include "shared/distantterrain/bgsdistanttreeblock.h"
#include "shared/distantterrain/bgsterrainchunk.h"
#include "shared/distantterrain/bgsterrainmanager.h"
#include "shared/fileio/modelloader.h"
#include "shared/fileio/tes.h"
#include "shared/formcomponents/bgsdestructibleobjectform.h"
#include "shared/misc/bsclonepool.h"
#include "shared/misc/workshop.h"
#include "shared/pathfinding/obstacle/navmeshobstaclemanager.h"
#include "shared/radiant_story/bgsstoryteller.h"
#include "shared/tesforms/gameplay/tesscript.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesworldspace.h"
#include "shared/water/bgswateraudio.h"

namespace JobListManager { extern unsigned int ActorProcessJobListIndex; }
namespace JobListManager { extern BSTArray<ManagerJL *, BSTArrayHeapAllocator> pJobListA; }
extern Main *appMain;
namespace JobListManager { void ActorAndCellUpdates(void *); }
namespace BreakableFXManager { void Update(); }
namespace JobListManager { extern unsigned int DynamicJobListIndex; }
namespace Workshop { bool QEnabled(); }
extern NiPointer<PlayerCharacter> pPlayer;
namespace Workshop { void Update(const ContextData &); }
namespace Workshop { void UpdateOffline(); }
namespace bhkCollisionQuery { void Process(bhkWorld &); }
extern DetectionManager *pDetectionManager;
namespace Workshop { void UpdateForegroundReferenceJob(const ContextData &); }
namespace JobListManager { extern unsigned int AfterPhysicsJobListIndex; }
namespace JobListManager { extern unsigned int ActorRagdollVelocityUpdateListIndex; }
namespace DeferredDeleter { void Update(); }
extern __declspec(thread) MEM_CONTEXT etMemContextS;
namespace BSTextureDB { void PurgeUnusedTextures(bool); }
namespace DeferredDeleter { void DeleteTempEffects(); }
extern TES *tes;
namespace BSClothJobs { void Clear(); }
extern BSTimer appTimer;
namespace JobListManager { extern unsigned int CellAttachJobListIndex; }
namespace CELLJobs { void Clear(bool); }
void ResetParticleUpdates();

namespace JobListManager {

ServingThread::~ServingThread() {}

void ServingThread::SetWorkToDo() {
    NewWork.Signal();
}

bool ServingThread::CheckState(RUNNING_STATE aeState) {
    if (aeState == RS_NONE)
        return eState != RS_NONE;
    return eState == aeState;
}

void ServingThread::Start(RUNNING_STATE aeState) {
    if (eState == RS_NONE) {
        eState = aeState;
        NewWork.Signal();
    }
}

void JOBFUNC::operator()(void *apValue) const {
    pFunc(apValue);
}

bool JOBFUNC::IsPostRunFunc() {
    return pName == JobListEnd;
}

bool JOBFUNC::IsSignal() {
    return pFunc == Signal;
}

bool JOBFUNC::IsSync() {
    return pFunc == Sync;
}

bool JOBFUNC::IsSigSync() {
    return pFunc == SigSync;
}

void JOBFUNC::Signal(void *apBuffer) {}

void JOBFUNC::Sync(void *apBuffer) {}

void JOBFUNC::SigSync(void *apBuffer) {}

void ManagerJL::SetEndFunc(const JOBFUNC *apEnd) {
    pEndFunc = apEnd;
}

SettingT<INISettingCollection> bMultiThreadMovement("bMultiThreadMovement:General", true);
BSTArray<JobListManager::ManagerJL *, BSTArrayHeapAllocator> pJobListA;

bool QInitialized() {
    return &ServingThread::QInstance() != 0;
}

void WaterAudio(void *apBuffer) {
    if (&BGSWaterAudio::QInstance())
        BGSWaterAudio::QInstance().UpdateExteriorAutoWaterAudio();
}

void TextureUpdate(void *apBuffer) {
    Main::UpdateTextures(0.0f);
}

void UIJob(void *apBuffer) {
    if (!TES::QLoadingMenuOpen()) {
        BSInputEventQueue::QInstance().StartInputProcessing(MenuControls::QInstance());
        BSInputEventQueue::QInstance().StartInputProcessing(MenuCursor::QInstance());
        BSInputEventQueue::QInstance().StartInputProcessing(UI::QInstance());
        PipboyManager::QInstance().Update();
        PipboyCompanionService::Update();
        UI::QInstance().ProcessMessages();
        UI::QInstance().AdvanceMenus();
    }
    BSThreadStagesManager::SetThreadStage(1);
}

void CombatManager(void *apBuffer) {
    CombatManager::QInstance().Update(false);
}

void AnimationObjects(void *apBuffer) {
    AnimationObjects::QInstance().Update();
}

void ClonePools(void *apBuffer) {
    BSClonePools::QInstance().Update();
}

void BreakableFXManager(void *apBuffer) {
    BreakableFXManager::Update();
}

void HazardManager(void *apBuffer) {
    Hazard::Manager::QInstance().Update();
}

void NonActorMagicCaster(void *apBuffer) {
    NonActorMagicCaster::Manager::QInstance().Update(0.0f, pJobListA[DynamicJobListIndex]);
}

void Trees(void *apBuffer) {
    appMain->OnIdle_TreeUpdate();
}

void MainRenderAEnd(void *apBuffer) {
    BSTSingletonImplicit<MemoryLevelManager>::QInstance().CheckMemoryLevel(true);
    if (Workshop::QEnabled()) {
        Workshop::ContextData kContextData(*pPlayer);
        Workshop::Update(kContextData);
        BSThreadStagesManager::SetThreadStage(3);
    } else {
        Workshop::UpdateOffline();
    }
}

void AsyncCollisionQuery(void *apBuffer) {
    if (pPlayer->GetParentCell()) {
        bhkWorld *pGetbhkWorld = pPlayer->GetParentCell()->GetbhkWorld();
        if (pGetbhkWorld)
            bhkCollisionQuery::Process(*pGetbhkWorld);
    }
}

void AnimsAndEffects(void *apBuffer) {
    appMain->OnIdle_UpdateAnimationsAndEffects();
}

void SkinnedDecals(void *apBuffer) {}

void OkToRender(void *apBuffer) {
    BSThreadStagesManager::SetThreadStage(0);
}

void _FootIKReset() {
    BGSFootIkRaycastInterfaceDB::QInstance().ResetFootIKCastResults();
}

void SkyUD(void *apBuffer) {
    appMain->OnIdle_UpdateSky();
}

void PollControls(void *apBuffer) {
    appMain->OnIdle_PollControls();
}

void UpdatePlayer(void *apBuffer) {
    appMain->OnIdle_UpdatePlayer();
}

void Detection(void *apBuffer) {
    pDetectionManager->RunDetection();
    AttractionObjectLOSManager::QInstance().ProcessAttractionObjectLOSQueue();
}

void Destructible(void *apBuffer) {
    BGSDestructibleObjectForm::UpdateDestructibleObjects();
}

void AutoAim_PickRef(void *apBuffer) {
    if (Workshop::QEnabled()) {
        Workshop::ContextData kContextData(*pPlayer);
        Workshop::UpdateForegroundReferenceJob(kContextData);
    } else {
        pPlayer->UpdateAutoAimActor(0.0f, false);
        pPlayer->UpdateHomingTargetActor();
    }
    pPlayer->UpdatePickRef();
}

void QuestsForEvents(void *apBuffer) {
    BGSStoryTeller::QInstance().FindQuestsForEventsAndUpdate(pJobListA[AfterPhysicsJobListIndex]);
}

void MovementAvoidBox(void *apBuffer) {
    MovementAvoidBoxManager::QInstance().Update();
}

void RagdollAnim(void *apBuffer) {
    ProcessLists::QInstance().RunActorPrePhysicsUpdates(*pJobListA[ActorRagdollVelocityUpdateListIndex]);
}

void WaitDecals(void *apBuffer) {
    BSThreadStagesManager::WaitOnThreadStage(1, 2);
}

void RunDeferredHavokPhysicsCommands(void *apBuffer) {
    hknpBSWorld::ProcessDeferredCommands();
}

void IO(void *apBuffer) {
    appMain->OnIdle_UpdateMessageBox();
    appMain->OnIdle_UpdateIOManager();
}

void VMRenderSafe(void *apBuffer) {
    GameVM::QInstance().DispatchRenderSafeCalls(0.0f);
}

void VMPostRender(void *apBuffer) {
    GameVM::QInstance().DispatchPostRenderCalls(0.5f);
}

void ApplyActorFootIKResults(void *apBuffer) {
    ProcessLists::QInstance().UpdateActorTransformWithFootIKResults();
}

void MiddleHighProcessLists(void *apBuffer) {
    appMain->OnIdle_UpdateProcessLists();
}

void LowProcessLists(void *apBuffer) {
    if (!appMain->IsInMenuMode() && !appMain->GetFreezeTime() && Main::GetComplexSceneCount() == 0)
        ProcessLists::QInstance().UpdateLowList();
}

void ProcessListsHelper(void *apBuffer) {
    if (!appMain->IsInMenuMode() && !appMain->GetFreezeTime() && Main::GetComplexSceneCount() == 0)
        ProcessLists::QInstance().UpdateLowListHelp();
}

void ProcessListsRemoveStaleHandles(void *apBuffer) {
    ProcessLists::QInstance().RemoveStaleHandles();
}

void LowMovementMessages(void *apBuffer) {
    if (!appMain->IsInMenuMode() && !appMain->GetFreezeTime() && Main::GetComplexSceneCount() == 0)
        ProcessLists::QInstance().LowMovementMessages();
}

void WaitMainSceneRenderFunc(void *apBuffer) {
    appMain->OnIdle_AI();
    BSThreadStagesManager::WaitOnThreadStage(1, 3);
}

void Garbage(void *apBuffer) {
    DeferredDeleter::Update();
    NiObjectGarbage::Update();
}

void _ObstacleManager() {
    AutoMemContext memContext(MC_NM_OBSTACLE, true, __FILE__, __LINE__);
    NavMeshObstacleManager::QInstance().Update();
}

#ifdef BETAVERSION
void PathingDebugDrawUpdates(void *apBuffer) {
    appMain->OnIdle_UpdatePathingDebugDraws();
}
#endif

void MemCleanup_Scaleform(void *apBuffer) {
    BSScaleformFileOpener::FlushReleases(false);
}

void MemCleanup_Terrain(void *apBuffer) {
    BSResource::EntryDB<BGSBtoDB::DBTraits>::QInstance().FlushReleases();
    BSResource::EntryDB<BGSBttDB::DBTraits>::QInstance().FlushReleases();
    BSResource::EntryDB<BGSBtrDB::DBTraits>::QInstance().FlushReleases();
}

void MemCleanup_Models(void *apBuffer) {
    if (&ModelLoader::QInstance())
        ModelLoader::QInstance().ClearUnusedModels(false);
}

void MemCleanup_TexPurge(void *apBuffer) {
    BSTextureDB::PurgeUnusedTextures(false);
}

void MemCleanup_TempEffects(void *apBuffer) {
    DeferredDeleter::DeleteTempEffects();
}

void ScriptClear(void *apBuffer) {
    Script::ClearOptimizations();
    ScriptLocals::ClearOptimizations();
}

void PostSwap(void *apBuffer) {
    appMain->PostSwapProcess();
}

void NonRendersafeAI(void *apBuffer) {
    tes->RunReferenceMovement();
    appMain->UpdateNonRenderSafeAITasks();
}

void UpdateHUDDataModel(void *apBuffer) {
    GameUIModel::QInstance().UpdateDataModels();
}

void SetThreadStageJob(void *apData) {
    BSThreadStagesManager::SetThreadStage(reinterpret_cast<unsigned int>(apData));
}

void FinishClothStep(void *apBuffer) {
    if (pPlayer->GetParentCell()) {
        bhkWorld *pGetbhkWorld = pPlayer->GetParentCell()->GetbhkWorld();
        if (pGetbhkWorld)
            pGetbhkWorld->FinishClothStep();
    }
    BSClothJobs::Clear();
}

void UpdateProcessListsGlobalEffects(void *apBuffer) {
    ProcessLists::QInstance().UpdateGlobalEffects(appTimer.QDeltaSeconds());
}

void UpdateProcessListsMagicEffects(void *apBuffer) {
    ProcessLists::QInstance().UpdateMagicEffects(appTimer.QDeltaSeconds());
}

void UpdatePartialBGSTerrainManager(void *) {
    bool bFixedWorldspace = false;
    if (!tes->GetInterior()) {
        TESWorldSpace *pworldSpace = tes->GetWorldSpace();
        if (pworldSpace && pworldSpace->GetFixedWorld())
            bFixedWorldspace = true;
    }
    TESObjectCELL *pCell = tes->GetCurrentCell();
    TESWorldSpace *pTESWorldSpace = BGSTerrainManager::GetLODWorld(pCell);
    if (pTESWorldSpace) {
        if (PlayerCamera::QInstance().QIsInFreeCameraMode() || bFixedWorldspace)
            return;
        BGSTerrainManager *pterrainManager = pTESWorldSpace->GetTerrainManager(false);
        NiPoint3 cameraPos;
        PlayerCamera::QInstance().GetCameraPosition(cameraPos, true);
        BGSTerrainManager::UPDATE_TYPE eType = BGSTerrainManager::PARTIAL;
        pterrainManager->Update(cameraPos, eType, false);
    } else {
        BGSTerrainManager::Hide();
    }
}

void AudioUpdate(void *apBuffer) {
    appMain->OnIdle_UpdateAudio();
}

void QueuedDetection(void *apBuffer) {
    ActorKnowledge::UpdateQueuedDetectionListeners();
}

void FillCellAttachJobList(void *apBuffer) {
    TESObjectCELL::DispatchQueuedChildAttachesToJobs(*pJobListA[CellAttachJobListIndex]);
}

void ResetDynamicJobLists() {
    pJobListA[ActorProcessJobListIndex]->Wait();
    pJobListA[ActorRagdollVelocityUpdateListIndex]->Wait();
    pJobListA[CellAttachJobListIndex]->Wait();
    pJobListA[DynamicJobListIndex]->Wait();
}

void Reset() {
    pJobListA[ActorProcessJobListIndex]->Reset();
    pJobListA[ActorRagdollVelocityUpdateListIndex]->Reset();
    pJobListA[CellAttachJobListIndex]->Reset();
    pJobListA[DynamicJobListIndex]->Reset();
    CELLJobs::Clear(false);
    ProcessLists::ResetJobs();
    ResetParticleUpdates();
}

void AllRenderEndJob(void *apBuffer) {
    appMain->StartOfFrameUpdate();
    ActorAndCellUpdates(0);
    BSThreadStagesManager::WaitOnThreadStage(1, 6);
}

void SerializePipboyChanges(void *apBuffer) {
    if (&PipboyCompanionService::QInstance())
        PipboyCompanionService::QInstance().SendDataUpdate();
}

BSJobs::JobList *GetUpdateUIJobList() {
    return pJobListA[ActorProcessJobListIndex];
}

#ifdef BETAVERSION
bool IsAIThread(unsigned int auiThreadID) {
    return false;
}
#endif

}  // namespace JobListManager
