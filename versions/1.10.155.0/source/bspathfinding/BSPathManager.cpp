#include <windows.h>
#include "bscore/bsautolock.h"
#include "bscore/bseventflags.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsspinlock.h"
#include "bscore/bsthread.h"
#include "bscore/bstsmallarray.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bsmain/xinisetting.h"
#include "bspathfinding/bsnavmeshdef.h"
#include "bspathfinding/bsnavmeshhandles.h"
#include "bspathfinding/bspathfindingenums.h"
#include "bspathfinding/bspathinglocation.h"
#include "bspathfinding/bspathingnode.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathingsolution.h"
#include "bspathfinding/bspathmanager.h"
#include "bspathfinding/bspathmanager.local.h"
#include "bspathfinding/ipathbuilder.h"
#include "bssystem/bsjobs.h"
#include "bssystem/bstsmartpointer.h"

extern MEM_CONTEXT etMemContextS;
extern __declspec(thread) MEM_CONTEXT etMemContextS;
extern unsigned int ActivePathingTaskDatas;

SettingT<INISettingCollection> bBackgroundPathing("bBackgroundPathing:Pathfinding", true);
SettingT<INISettingCollection> bDisableUnloadedPathsSC("bDisableUnloadedPaths:Pathfinding", false);
SettingT<INISettingCollection> iMaxQueuedPathingRequests("iMaxQueuedPathingRequests:Pathfinding", 50);
SettingT<INISettingCollection> fPathManagerDebugInfoWindowSC("fPathManagerDebugInfoWindow:Pathfinding", 1.0f);

BSActorPathingMessage::BSActorPathingMessage() : msgType(PMT_UNDEF) {}

BSActorPathingMessage::BSActorPathingMessage(PATHING_MESSAGE_TYPE aType,
                                             const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &aspRequest,
                                             const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &aspSolution) :
                                             msgType(aType), spRequest(aspRequest), spSolution(aspSolution) {}

BSActorPathingMessage::BSActorPathingMessage(const BSActorPathingMessage &aMsg) : msgType(aMsg.msgType), spRequest(aMsg.spRequest),
                                             spSolution(aMsg.spSolution) {}

BSActorPathingMessage &BSActorPathingMessage::operator=(const BSActorPathingMessage &aMsg) {
    msgType = aMsg.msgType;
    spRequest = aMsg.spRequest;
    spSolution = aMsg.spSolution;
    return *this;
}

bool BSActorPathingMessageQueue::Push(const BSActorPathingMessage &arMessage) {
    BSAutoLock<BSSpinLock> autoLock(MessagesALock);
    MessagesA.Add(arMessage);
    return true;
}

void PathingTaskData::SetWaitingForRayCasts(bool abWait) {
    bWaitingForRayCasts = abWait;
}

void PathingTaskData::SetWaitingForHavokPath(bool abWait) {
    bWaitingForHavokPath = abWait;
}

bool PathingTaskData::QWaitingForHavok() const {
    return bWaitingForRayCasts || bWaitingForHavokPath;
}

bool PathingTaskData::QAttachFailed() const {
    return bAttachFailed;
}

void PathingTaskData::SetPathBuilder(IPathBuilder *apPathBuilder) {
    delete pPathBuilder;
    pPathBuilder = apPathBuilder;
}

IPathBuilder *PathingTaskData::QPathBuilder() const {
    return pPathBuilder;
}

namespace {

PathManagerServer::~PathManagerServer() {}

void PathManagerServer::OpenAttach() {
    if (!bOpen) {
        WorkComplete.Reset();
        bOpen = true;
    }
}

void PathManagerServer::CloseAttach() {
    bOpen = false;
    HaveWork.Signal();
}

}  // namespace

bool PathManagerImpl::QIsServerThread(unsigned int aiThread) const {
    return aiThread == Server.GetThreadID();
}

PathingTaskData::PathingTaskData() : pPathBuilder(0), pNext(0), bWaitingForRayCasts(false), bWaitingForHavokPath(false), bRunning(false),
                                 bYielding(false), bAttachFailed(false), bFirstOfJobBatch(false) {
    ++ActivePathingTaskDatas;
}

PathingTaskData::PathingTaskData(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &aspRequest,
                                 const BSTSmartPointer<BSActorPathingMessageQueue, BSTSmartPointerIntrusiveRefCount> &aspMessageQueue) :
                                 pPathBuilder(0), pNext(0), bWaitingForRayCasts(false), bWaitingForHavokPath(false), bRunning(false),
                                 bYielding(false), bAttachFailed(false), bFirstOfJobBatch(false) {
    ++ActivePathingTaskDatas;
    Setup(aspRequest, aspMessageQueue);
}

void PathingTaskData::TaskYield() {
    bYielding = true;
}

PathManagerMessage::PathManagerMessage(PATHING_MESSAGE_TYPE aType,
                                       const BSTSmartPointer<PathingTaskData, BSTSmartPointerIntrusiveRefCount> &aspTaskData) :
                                       spTaskData(aspTaskData), msgType(aType) {}

PathManagerMessage::PathManagerMessage(const PathManagerMessage &aMsg) : spTaskData(aMsg.spTaskData), msgType(aMsg.msgType) {}

PathManagerMessage &PathManagerMessage::operator=(const PathManagerMessage &aMsg) {
    spTaskData = aMsg.spTaskData;
    msgType = aMsg.msgType;
    return *this;
}

void PathManagerImpl::RequestPause() {
    BSAutoLock<BSSpinLock> autoLock(UpdateSpinLock);
    if (eState != PATH_MANAGER_STATE_IDLE) {
        if (eState == PATH_MANAGER_STATE_WAITING_FOR_RESUME)
            eState = PATH_MANAGER_STATE_PAUSED;
    } else {
        eState = PATH_MANAGER_STATE_WAITING_FOR_PAUSE;
        iPauseRetryCount = 0;
    }
    ++uiRequestPauseCount;
}

bool PathManagerImpl::QPaused() {
    return eState == PATH_MANAGER_STATE_PAUSED;
}

bool PathManagerImpl::QIdle() {
    return eState == PATH_MANAGER_STATE_IDLE;
}

void PathManagerImpl::TaskUnlock() {
    BSAutoLock<BSSpinLock> autoLock(TaskCountLock);
    --iCurrentTaskCount;
}

bool PathManagerImpl::QCancelPaths() const {
    return bCancelPaths;
}

void PathManagerImpl::SendMessageTo(const PathManagerMessage &aMsg) {
    BSAutoLock<BSSpinLock> autoLock(TaskletsCompleteQueueLock);
    TaskletsCompleteQueue.Add(aMsg);
}

BSPathManager::~BSPathManager() {
    AutoMemContext memContext(MC_NM_PATH, true, __FILE__, __LINE__);
    delete pImpl;
}

RAYCASTPATH_RESULT BSPathManager::GetRayCastPathToNavMesh(const BSTSmartPointer<BSPathingRequest,
                                                          BSTSmartPointerIntrusiveRefCount> &aspRequest,
                                                          const BSScrapArray<BSNavmeshEdgeLocation> &aEdges,
                                                          const BSPathingLocation &aGoalLocation, BSScrapArray<BSPathingNode> &aRetPath,
                                                          bool abStart) {
    AutoMemContext memContext(MC_NM_PATH, true, __FILE__, __LINE__);
    return pImpl->GetRayCastPathToNavmesh(aspRequest, aEdges, aGoalLocation, aRetPath, abStart);
}

RAYCASTPATH_RESULT BSPathManager::GetRayCastPath(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &aspRequest,
                                                 const BSPathingLocation &aStartLocation, const BSPathingLocation &aGoalLocation,
                                                 BSScrapArray<BSPathingNode> &aRetPath) {
    AutoMemContext memContext(MC_NM_PATH, true, __FILE__, __LINE__);
    return pImpl->GetRayCastPath(aspRequest, aStartLocation, aGoalLocation, aRetPath);
}

bool BSPathManager::QueueHavokPathRequest(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &arspRequest) {
    return pImpl->QueueHavokPathRequest(arspRequest);
}

void BSPathManager::Update(BSJobs::JobList *apPhysicsPathingJobList) {
    AutoMemContext memContext(MC_NM_PATH, true, __FILE__, __LINE__);
    pImpl->Update(apPhysicsPathingJobList);
}

void BSPathManager::RequestPause() {
    AutoMemContext memContext(MC_NM_PATH, true, __FILE__, __LINE__);
    pImpl->RequestPause();
}

void BSPathManager::Pause() {
    AutoMemContext memContext(MC_NM_PATH, true, __FILE__, __LINE__);
    pImpl->Pause();
}

bool BSPathManager::QPaused() {
    return pImpl->QPaused();
}

bool BSPathManager::QIdle() {
    return pImpl->QIdle();
}

bool BSPathManager::Resume() {
    AutoMemContext memContext(MC_NM_PATH, true, __FILE__, __LINE__);
    return pImpl->Resume();
}

void BSPathManager::CancelCurrentPathsAndPause() {
    AutoMemContext memContext(MC_NM_PATH, true, __FILE__, __LINE__);
    pImpl->CancelCurrentPathsAndPause();
}

void BSPathManager::CompleteAllBackgroundPaths() {
    AutoMemContext memContext(MC_NM_PATH, true, __FILE__, __LINE__);
    pImpl->CompleteAllBackgroundPaths();
}

void BSPathManager::SetRequestPathBuilder(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &aspRequest,
                                          IPathBuilder *apPathBuilder) {
    pImpl->SetRequestPathBuilder(aspRequest, apPathBuilder);
}

IPathBuilder *BSPathManager::GetRequestPathBuilder(const BSTSmartPointer<BSPathingRequest,
                                                   BSTSmartPointerIntrusiveRefCount> &aspRequest) const {
    return pImpl->GetRequestPathBuilder(aspRequest);
}
