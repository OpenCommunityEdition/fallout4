#pragma once
#include "bspathfinding/imovementdebugrenderinginterface.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bstarray.h"
#include "bspathfinding/imovementpathmanageragent.h"
#include "bspathfinding/imovementquerypathingstate.h"
#include "bspathfinding/imovementsetgoal.h"
#include "bspathfinding/movementarbiter.h"
#include "bssystem/bstsmartpointer.h"

class BSActorPathingMessageQueue;
class BSFixedString;
class BSPathingRequest;
class BSPathingSolution;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class BSTArrayHeapAllocator;
class IMovementControllerRegisterInterface;
class IMovementPathManagerDataTracker;
class MovementAgent;
struct IMovementPathManagerAgent;
struct MovementPathManagerUpdateData;
struct MovementUpdateDataLargeDelta;
struct MovementUpdateDataSmallDelta;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class MovementPathManagerArbiter : public MovementArbiter, public IMovementSetGoal, public IMovementQueryPathingState
#ifdef BETAVERSION
    , public IMovementDebugRenderingInterface
#endif
{
public:
    enum PATH_MANAGER_STATE {
        PATH_MANAGER_STATE_IDLE,
        PATH_MANAGER_STATE_BUILDING_PATH,
        PATH_MANAGER_STATE_PROCESSING_PATH,
        PATH_MANAGER_STATE_COMPLETE,
        PATH_MANAGER_STATE_COUNT,
    };
    MovementPathManagerArbiter();
    virtual ~MovementPathManagerArbiter();
    virtual const BSFixedString & GetPipelineStage() const;
    virtual const BSFixedString & GetArbiterType() const;
    static const BSFixedString & QClassArbiterType();
    virtual unsigned char GetArbiterSaveType() const;
    static unsigned char QClassArbiterSaveType();
    virtual void Activate();
    virtual void RegisterWithController(IMovementControllerRegisterInterface & arRegisterInterface);
    virtual void UnregisterWithController();
    virtual void UpdateSmallDelta(MovementUpdateDataSmallDelta & arUpdateData);
    virtual void UpdateLargeDelta(MovementUpdateDataLargeDelta & arUpdateData);
    virtual bool AddAgent(const BSTSmartPointer<MovementAgent, BSTSmartPointerIntrusiveRefCount> & aspAgent);
    virtual bool RemoveAgent(const BSTSmartPointer<MovementAgent, BSTSmartPointerIntrusiveRefCount> & aspAgent);
    virtual void RemoveAllAgents();
    virtual bool SetGoal(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & aspRequest);
    virtual void SetRequestRestrictions(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & arspRequest);
    virtual void ClearGoal();
    virtual void ForceRepath();
    virtual void ForcePathFailure();
    virtual void SetPath(const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> & aspPath, const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & aspRequest);
    virtual bool GetCurrentRequest(BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & aspRetRequest) const;
    virtual bool GetCurrentPath(BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> & aspRetPath) const;
    virtual IMovementQueryPathingState::REQUEST_QUERY_RESULT DidRequestComplete(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & aspRequest) const;
    virtual IMovementQueryPathingState::REQUEST_QUERY_RESULT DidRequestFail(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & aspRequest) const;
    virtual IMovementQueryPathingState::REQUEST_QUERY_RESULT IsRequestProcessing(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & aspRequest) const;
    virtual IMovementQueryPathingState::REQUEST_QUERY_RESULT IsRequestBuilding(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & aspRequest) const;
    virtual IMovementQueryPathingState::PATHING_STATE GetCurrentPathingState() const;
    virtual IMovementQueryPathingState::REQUEST_STATE GetRequestState(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & aspRequest) const;
    virtual void SaveGame(BSPathingStreamWrite & arStream) const;
    virtual void LoadGame(BSPathingStreamRead & arStream);
    void SetDataTracker(IMovementPathManagerDataTracker & arTracker);
    MovementPathManagerArbiter::PATH_MANAGER_STATE QCurrentState() const { return eState; }
    virtual bool DidPathingFail() const;
    virtual bool IsPathingComplete() const;
    virtual bool IsPathing() const;
    virtual bool IsPathValid() const;
    virtual bool IsWaitingOnPath() const;
#ifdef BETAVERSION
    virtual IMovementDebugRenderingInterface *GetDebugRenderingInterface();
    virtual void EnableDebugRendering();
    virtual void DisableDebugRendering();
#endif
    bool TryLockForRead() { return Lock.TryLockForRead(); }
    void UnlockRead() { Lock.UnlockRead(); }
private:
    void Update(const MovementPathManagerUpdateData & arUpdateData);
    void UpdateBuildingPath(const MovementPathManagerUpdateData &);
    void UpdateProcessingPath(const MovementPathManagerUpdateData & arUpdateData);
    void SetCurrentPath(const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> & aspNewPath);
    void ProcessAgentResult(MovementPathManagerAgentReturnData::AGENT_RESULT aeResult, bool & abOutAddFailureLocations);
    void SetStaticPathState(bool abState);
    void CompletePath();
    void ClearPath(bool abSendFailureMessage);
    BSTArray<IMovementPathManagerAgent *, BSTArrayHeapAllocator> pAgentsA;  // 0x28
    IMovementControllerRegisterInterface * pRegisterInterface;  // 0x40
    MovementPathManagerArbiter::PATH_MANAGER_STATE eState;  // 0x48
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;  // 0x50
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spPath;  // 0x58
    BSTSmartPointer<BSActorPathingMessageQueue, BSTSmartPointerIntrusiveRefCount> spMessageQueue;  // 0x60
    mutable BSReadWriteLock Lock;  // 0x68
    unsigned int MyID;  // 0x70
#ifdef BETAVERSION
    NiPointer<NiNode> spRequestDebugGeometry;
#endif
    IMovementPathManagerDataTracker * pDataTracker;  // 0x78
#ifdef BETAVERSION
private:
    void ClearRequestDebugGeometry();
    void CreateRequestDebugGeometry();
#endif
};
