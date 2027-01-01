#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bseventflags.h"
#include "bscore/bsnonreentrantspinlock.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bsthread.h"
#include "bspathfinding/bsnavmeshdef.h"
#include "bspathfinding/bspathfindingenums.h"
#include "bspathfinding/bspathmanager.h"
#include "bssystem/bstmessagequeue.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#ifdef BETAVERSION
class BSPathManager;
class IDebugText;
#endif

class BSActorPathingMessageQueue;
class BSPathingLocation;
class BSPathingNode;
class BSPathingRequest;
class BSPathingSolution;
class BSTArrayHeapAllocator;
class IPathBuilder;
class NiNode;
class PathManagerMessage;
class PathingTaskData;
struct BSNavmeshEdgeLocation;
struct BSRayCastPath;
struct BSRayCastPathRequest;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class BSScrapArray;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSJobs { class JobList; }

class PathingTaskData : public BSIntrusiveRefCounted {
public:
    PathingTaskData(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & aspRequest, const BSTSmartPointer<BSActorPathingMessageQueue, BSTSmartPointerIntrusiveRefCount> & aspMessageQueue);
    PathingTaskData();
    ~PathingTaskData();
    void Setup(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & aspRequest, const BSTSmartPointer<BSActorPathingMessageQueue, BSTSmartPointerIntrusiveRefCount> & aspMessageQueue);
    void Process();
    void TaskYield();
    static void ProcessPhysicsPathingTask(void * apData);
    RAYCASTPATH_RESULT GetRayCastPath(const BSPathingLocation & aStartLocation, const BSPathingLocation & aGoalLocation, BSScrapArray<BSPathingNode> & aRetPath);
    RAYCASTPATH_RESULT GetRayCastPathToNavmesh(const BSScrapArray<BSNavmeshEdgeLocation> & aEdges, const BSPathingLocation & aGoalLocation, BSScrapArray<BSPathingNode> & aRetPath, bool abStart);
    void SetWaitingForRayCasts(bool abWait);
    void SetWaitingForHavokPath(bool abWait);
    bool QWaitingForHavok() const;
    bool QAttachFailed() const;
    void SetPathBuilder(IPathBuilder * apPathBuilder);
    IPathBuilder * QPathBuilder() const;
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;  // 0x8
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spSolution;  // 0x10
    IPathBuilder * pPathBuilder;  // 0x18
    PathingTaskData * pNext;  // 0x20
    BSSpinLock RayCastLock;  // 0x28
    BSTArray<BSRayCastPathRequest *, BSTArrayHeapAllocator> RayCastRequests;  // 0x30
    BSTArray<BSRayCastPath *, BSTArrayHeapAllocator> RayCastPaths;  // 0x48
    BSTSmartPointer<BSActorPathingMessageQueue, BSTSmartPointerIntrusiveRefCount> spMessageQueue;  // 0x60
    bool bWaitingForRayCasts;  // 0x68
    bool bWaitingForHavokPath;  // 0x69
    bool bRunning;  // 0x6a
    bool bYielding;  // 0x6b
    bool bAttachFailed;  // 0x6c
    bool bFirstOfJobBatch;  // 0x6d
};

class PathManagerMessage {
public:
    PathManagerMessage(const PathManagerMessage & aMsg);
    PathManagerMessage(PATHING_MESSAGE_TYPE aType, const BSTSmartPointer<PathingTaskData, BSTSmartPointerIntrusiveRefCount> & aspTaskData);
    PathManagerMessage();
    PathManagerMessage & operator=(const PathManagerMessage & aMsg);
    BSTSmartPointer<PathingTaskData, BSTSmartPointerIntrusiveRefCount> spTaskData;  // 0x0
    PATHING_MESSAGE_TYPE msgType;  // 0x8
};

namespace {

class PathManagerServer : public BSThread {
    bool GetNextTask(BSTSmartPointer<PathingTaskData, BSTSmartPointerIntrusiveRefCount> &);
    void QueueTask(const BSTSmartPointer<PathingTaskData, BSTSmartPointerIntrusiveRefCount> &);
    void ProcessTask(const BSTSmartPointer<PathingTaskData, BSTSmartPointerIntrusiveRefCount> &);
public:
    PathManagerServer();
    virtual ~PathManagerServer();
    void OpenAttach();
    void CloseAttach();
    bool AttachTask(const BSTSmartPointer<PathingTaskData, BSTSmartPointerIntrusiveRefCount> &);
    void WaitForCompletion(bool);
    virtual unsigned int ThreadProc();
    void Shutdown();
private:
    PathingTaskData * pHead;  // 0x50
    PathingTaskData ** ppTail;  // 0x58
    BSEventFlag HaveWork;  // 0x60
    BSEventFlag WorkComplete;  // 0x68
    BSNonReentrantSpinLock QueueProtect;  // 0x70
    bool bOpen;  // 0x74
    bool bShutdown;  // 0x75
};

}  // namespace

class PathManagerImpl {
public:
    enum PATH_MANAGER_STATE {
        PATH_MANAGER_STATE_IDLE,
        PATH_MANAGER_STATE_WAITING_FOR_PAUSE,
        PATH_MANAGER_STATE_PAUSED,
        PATH_MANAGER_STATE_WAITING_FOR_RESUME,
    };
    PathManagerImpl();
    ~PathManagerImpl();
    bool Initialize();
    void Release();
    void SendMessageTo(const PathManagerMessage & aMsg);
    bool BuildPath(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & aspRequest, const BSTSmartPointer<BSActorPathingMessageQueue, BSTSmartPointerIntrusiveRefCount> & aspMessageQueue);
    void Update(BSJobs::JobList * apPhysicsPathingJobList);
    bool DrawPath(NiPointer<NiNode> & aspNode, bool abDraw);
    bool DrawPath(NiPointer<NiAVObject> & aspNode, bool abDraw);
    RAYCASTPATH_RESULT GetRayCastPath(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & aspRequest, const BSPathingLocation & aStartLocation, const BSPathingLocation & aGoalLocation, BSScrapArray<BSPathingNode> & aRetPath);
    RAYCASTPATH_RESULT GetRayCastPathToNavmesh(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & aspRequest, const BSScrapArray<BSNavmeshEdgeLocation> & aEdges, const BSPathingLocation & aGoalLocation, BSScrapArray<BSPathingNode> & aRetPath, bool abStart);
    bool QueueHavokPathRequest(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & arspRequest);
    void RequestPause();
    void Pause();
    bool QPaused();
    bool Resume();
    bool QIdle();
    void CancelCurrentPathsAndPause();
    void CompleteAllBackgroundPaths();
    bool TaskTryLock();
    void TaskUnlock();
    bool QCancelPaths() const;
    void SetRequestPathBuilder(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & aspRequest, IPathBuilder * apPathBuilder);
    IPathBuilder * GetRequestPathBuilder(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & aspRequest);
    bool QIsServerThread(unsigned int aiThread) const;
private:
    void ProcessTaskletMessages();
    PathManagerServer Server;  // 0x0
    BSSpinLock TaskletsCompleteQueueLock;  // 0x78
    BSTArray<PathManagerMessage, BSTArrayHeapAllocator> TaskletsCompleteQueue;  // 0x80
    PathManagerImpl::PATH_MANAGER_STATE eState;  // 0x98
    unsigned int iPauseRetryCount;  // 0x9c
    BSSpinLock TaskCountLock;  // 0xa0
    unsigned int iCurrentTaskCount;  // 0xa8
    bool bCancelPaths;  // 0xac
    BSSpinLock UpdateSpinLock;  // 0xb0
    unsigned int uiRequestPauseCount;  // 0xb8
    BSTCommonStaticMessageQueue<NiPointer<NiAVObject>, 256> PathsToDraw;  // 0x100
    BSTCommonStaticMessageQueue<NiPointer<NiAVObject>, 256> PathsToRemove;  // 0x2e00
    BSReadWriteLock RequestDataMapLock;  // 0x5b00
    BSTHashMap<BSPathingRequest *, BSTSmartPointer<PathingTaskData, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> RequestToTaskletDataMap;  // 0x5b08
#ifdef BETAVERSION
    BSSpinLock DebugPathRequestsSpinLock;
    BSTArray<BSPathManager::PathBuiltDebugStruct, BSTArrayHeapAllocator> DebugPathRequests;
#endif
#ifdef BETAVERSION
public:
    void PrintDebugText(IDebugText *apText);
    void VisitPendingRequests(BSPathManager::IPendingRequestVisitor &arVisitor);
    void OnRequestSubmitted(const BSTSmartPointer<BSPathingRequest> &aspRequest);
    void OnRequestSubmittedRequiresHavok(const BSTSmartPointer<BSPathingRequest> &aspRequest);
    void OnRequestSubmittedAndDenied(const BSTSmartPointer<BSPathingRequest> &aspRequest);
    void OnRequestDenied(const BSTSmartPointer<BSPathingRequest> &aspRequest);
    void OnRequestProcessed(const BSTSmartPointer<BSPathingRequest> &aspRequest, const BSTSmartPointer<BSPathingSolution> &aspSolution, PATHING_MESSAGE_TYPE aeResult);
private:
    static bool FindInfoForRequester(const BSPathManager::PathBuiltDebugStruct &arDebugInfo, unsigned int auiRequester);
    static bool FindInfoForRequest(const BSPathManager::PathBuiltDebugStruct &arDebugInfo, const BSTSmartPointer<BSPathingRequest> &aspRequest);
    void UpdateInfoForPaths();
    BSPathManager::PathBuiltDebugStruct &OnNewRequest(const BSTSmartPointer<BSPathingRequest> &aspRequest);
#endif
};

namespace {

struct ClearDataMapFunctor {
    BSContainer::ForEachResult operator()(BSPathingRequest *, const BSTSmartPointer<PathingTaskData, BSTSmartPointerIntrusiveRefCount> &);
};

}  // namespace
