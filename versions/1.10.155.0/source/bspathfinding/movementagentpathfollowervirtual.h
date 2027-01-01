#pragma once
#include "bscore/bsreadwritelock.h"
#include "bspathfinding/imovementpathmanageragent.h"
#include "bspathfinding/imovementplanneragent.h"
#include "bspathfinding/imovementquerypathfollowing.h"
#include "bspathfinding/imovementsetpathfollowing.h"
#include "bspathfinding/movementagent.h"
#include "bssystem/bstsmartpointer.h"

class BSFixedString;
class BSPathingRequest;
class BSPathingSolution;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class IMovementControllerRegisterInterface;
class MovementPlannerAgentReturnDataSmallDelta;
class NiPoint3;
struct IPipelineStageInterface;
struct MovementPathManagerAgentReturnData;
struct MovementPathManagerUpdateData;
struct MovementPlannerUpdateDataLargeDelta;
struct MovementPlannerUpdateDataSmallDelta;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class MovementAgentPathFollowerVirtual : public MovementAgent, public IMovementPlannerAgent, public IMovementPathManagerAgent, public IMovementQueryPathFollowing, public IMovementSetPathFollowing {
public:
    enum PROCESS_STATE_RESULT {
        PROCESS_STATE_RESULT_INVALID = -1,
        PROCESS_STATE_RESULT_NORMAL,
        PROCESS_STATE_RESULT_REEVALUATE,
    };
    enum PATH_FOLLOWER_STATE {
        PATH_FOLLOWER_STATE_IDLE,
        PATH_FOLLOWER_STATE_FOLLOWING_VIRTUAL_PATH,
        PATH_FOLLOWER_STATE_PATH_COMPLETE,
        PATH_FOLLOWER_STATE_PATH_INTERRUPTED,
    };
    MovementAgentPathFollowerVirtual();
    virtual ~MovementAgentPathFollowerVirtual();
    virtual IPipelineStageInterface * GetPipelineStageInterface(const BSFixedString & arStage);
    virtual void Activate();
    virtual void Init(BSPathingStreamRead &);
    virtual void RegisterWithController(IMovementControllerRegisterInterface & arRegisterInterface);
    virtual void UnregisterWithController();
    virtual const BSFixedString & GetAgentType() const;
    static const BSFixedString & QClassAgentType();
    virtual unsigned char GetAgentSaveType() const;
    static unsigned char QClassAgentSaveType();
    virtual const BSFixedString & GetPlannerAgentType() const;
    virtual const BSFixedString & GetPathManagerAgentType() const;
    virtual void UpdateSmallDelta(const MovementPlannerUpdateDataSmallDelta &, MovementPlannerAgentReturnDataSmallDelta &);
    virtual void UpdateLargeDelta(const MovementPlannerUpdateDataLargeDelta & arUpdateData);
    virtual void SetNewPath(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & aspRequest, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> & aspSolution);
    virtual void PathManagerUpdate(const MovementPathManagerUpdateData &, MovementPathManagerAgentReturnData &);
    virtual void AddRestrictionsForRepath(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &);
    virtual void ClearPath();
    virtual bool QLastGoalReached() const;
    virtual bool QLastPathInterrupted() const;
    virtual float QCurrentPathParameter() const;
    virtual bool IsPathing() const;
    virtual bool IsMoving() const;
    virtual bool GetCurrentRequest(BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & arspRetRequest) const;
    virtual bool GetCurrentPath(BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> & aspRetPath) const;
    virtual bool GetCurrentGoalAndRadius(NiPoint3 &, float &) const;
    virtual bool GetDistanceToCurrentGoal(float &) const;
    virtual IMovementSetPathFollowing::STOP_MOVING_RESULT StopMoving(IMovementSetPathFollowing::STOP_MOVING_PREFERENCE aePreference);
    virtual void SaveGame(BSPathingStreamWrite & arStream) const;
    virtual void LoadGame(BSPathingStreamRead & arStream);
    MovementAgentPathFollowerVirtual::PATH_FOLLOWER_STATE QCurrentState() const;
private:
    MovementAgentPathFollowerVirtual::PROCESS_STATE_RESULT ProcessFollowingVirtualPath(const MovementPlannerUpdateDataLargeDelta & arUpdateData);
    mutable BSReadWriteLock Lock;  // 0x38
    MovementAgentPathFollowerVirtual::PATH_FOLLOWER_STATE eState;  // 0x40
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;  // 0x48
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spPath;  // 0x50
    IMovementControllerRegisterInterface * pRegisterInterface;  // 0x58
};
