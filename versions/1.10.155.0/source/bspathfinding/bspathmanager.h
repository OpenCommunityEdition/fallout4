#pragma once
#include "bscore/bsperformancetimer.h"
#include "bscore/bsprecisiontimer.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstsmallarray.h"
#include "bspathfinding/bsnavmeshdef.h"
#include "bspathfinding/bspathfindingenums.h"
#include "bssystem/bstsmartpointer.h"
#ifdef BETAVERSION
#include "bscore/bscoretypes.h"
#endif

class BSActorPathingMessage;
class BSActorPathingMessageQueue;
class BSPathManager;
class BSPathingLocation;
class BSPathingNode;
class BSPathingRequest;
class BSPathingSolution;
class IDebugText;
class IPathBuilder;
class NiAVObject;
class NiNode;
class PathManagerImpl;
struct BSNavmeshEdgeLocation;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class BSScrapArray;
template <class T> class NiPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSJobs { class JobList; }

class BSActorPathingMessage {
public:
    BSActorPathingMessage(const BSActorPathingMessage & aMsg);
    BSActorPathingMessage(PATHING_MESSAGE_TYPE, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &);
    BSActorPathingMessage(PATHING_MESSAGE_TYPE aType, const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & aspRequest, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> & aspSolution);
    BSActorPathingMessage();
    BSActorPathingMessage & operator=(const BSActorPathingMessage & aMsg);
    PATHING_MESSAGE_TYPE msgType;  // 0x0
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;  // 0x8
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spSolution;  // 0x10
};

class BSActorPathingMessageQueue : public BSIntrusiveRefCounted {
public:
    typedef BSActorPathingMessage MessageType;
private:
    BSActorPathingMessageQueue(const BSActorPathingMessageQueue &);
public:
    BSActorPathingMessageQueue();
    bool Push(const BSActorPathingMessage & arMessage);
    bool TryPush(const BSActorPathingMessage & arMessage);
    bool Pop(BSActorPathingMessage & arMessage);
    bool TryPop(BSActorPathingMessage & arMessage);
private:
    const BSActorPathingMessageQueue & operator=(const BSActorPathingMessageQueue &);
    BSTSmallArray<BSActorPathingMessage, 1> MessagesA;  // 0x8
    BSSpinLock MessagesALock;  // 0x30
};

class BSPathManager {
public:
#ifdef BETAVERSION
    struct PathBuiltDebugStruct;
    struct IPendingRequestVisitor {
        virtual ~IPendingRequestVisitor();
        virtual BSContainer::ForEachResult operator()(const BSPathManager::PathBuiltDebugStruct &) = 0;
    };
#endif
#ifdef BETAVERSION
    enum PATH_REQUEST_STATE {
        PRS_INVALID = -1,
        PRS_PENDING,
        PRS_PENDING_HAVOK,
        PRS_REJECTED,
        PRS_SUCCESS,
        PRS_FAILED,
        PRS_COUNT,
    };

    struct PathBuiltDebugStruct {
        PathBuiltDebugStruct();
        ~PathBuiltDebugStruct();

        BSTSmartPointer<BSPathingRequest> spRequest;
        BSTSmartPointer<BSPathingSolution> spSolution;
        unsigned __int64 iLastTime;
        unsigned int iPathCount;
        PATH_REQUEST_STATE eState;
    };
#endif
    BSPathManager();
    ~BSPathManager();
    static BSPathManager * QInstance() {
        static BSPathManager instance;
        return &instance;
    }
    bool Initialize();
    void Release();
    bool BuildPath(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & aspRequest, const BSTSmartPointer<BSActorPathingMessageQueue, BSTSmartPointerIntrusiveRefCount> & aspMessageQueue, bool abQueueIfPossible);
    bool DrawPath(NiPointer<NiNode> & aspNode, bool abDraw);
    bool DrawPath(NiPointer<NiAVObject> & aspNode, bool abDraw);
    RAYCASTPATH_RESULT GetRayCastPath(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & aspRequest, const BSPathingLocation & aStartLocation, const BSPathingLocation & aGoalLocation, BSScrapArray<BSPathingNode> & aRetPath);
    RAYCASTPATH_RESULT GetRayCastPathToNavMesh(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & aspRequest, const BSScrapArray<BSNavmeshEdgeLocation> & aEdges, const BSPathingLocation & aGoalLocation, BSScrapArray<BSPathingNode> & aRetPath, bool abStart);
    bool QueueHavokPathRequest(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & arspRequest);
    void Update(BSJobs::JobList * apPhysicsPathingJobList);
    void RequestPause();
    void Pause();
    bool QPaused();
    bool Resume();
    bool QIdle();
    void SetUpdateTime(float afTime);
    void ClearUpdateTime() { UpdateTimer.Clear(); }
    bool CheckUpdateTime() const;
    float QUpdateTimeRemaining() const;
    void CancelCurrentPathsAndPause();
    void CompleteAllBackgroundPaths();
    void SetForceImmediatePathing(bool abForceImmediate) { bForceImmediate = abForceImmediate; }
    bool QForceImmediatePathing() const;
    BSPerformanceTimer * GetPerformanceTimer() { return &PerformanceTimer; }
    void SetRequestPathBuilder(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & aspRequest, IPathBuilder * apPathBuilder);
    IPathBuilder * GetRequestPathBuilder(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & aspRequest) const;
    void PrintDebugText(IDebugText * apText);
    PathManagerImpl * QImpl() { return pImpl; }
private:
    PathManagerImpl * pImpl;  // 0x0
    BSPrecisionTimer UpdateTimer;  // 0x8
    BSPerformanceTimer PerformanceTimer;  // 0x18
    bool bForceImmediate;  // 0x19
#ifdef BETAVERSION
public:
    void VisitPendingRequests(BSPathManager::IPendingRequestVisitor &arVisitor) const;
#endif
};
