#pragma once
#include "bspathfinding/imovementdebugrenderinginterface.h"
#include "bscore/bsreadwritelock.h"
#include "bspathfinding/imovementhandleragent.h"
#include "bspathfinding/imovementpathmanageragent.h"
#include "bspathfinding/imovementplanneragent.h"
#include "bspathfinding/imovementquerypathfollowing.h"
#include "bspathfinding/imovementselectidle.h"
#include "bspathfinding/imovementsetpathfollowing.h"
#include "bspathfinding/imovementtweeneragent.h"
#include "bspathfinding/ipathfollowerstate.h"
#include "bspathfinding/movementagent.h"
#include "bspathfinding/movementtweeneragentoutputdata.h"
#include "bspathfinding/pathfollowerstatefollowtoparameter.h"
#include "bspathfinding/pathfollowerstatekeeplastdirection.h"
#include "bspathfinding/pathfollowerstateplayidle.h"
#include "bspathfinding/pathfollowerstateshortcut.h"
#include "bspathfinding/pathfollowerstateturntoangle.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BSFixedString;
class BSPathingLocation;
class BSPathingNode;
class BSPathingRequest;
class BSPathingSolution;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class IMovementControllerRegisterInterface;
class IPathFollowerState;
class MovementMessage;
class MovementPlannerAgentReturnDataSmallDelta;
class NiNode;
class NiPoint3;
class PathIdleData;
struct BSPathingFaceTarget;
struct IPipelineStageInterface;
struct MovementHandlerAgentUpdateDataLargeDelta;
struct MovementHandlerAgentUpdateDataSmallDelta;
struct MovementHandlerOutputDataSmallDelta;
struct MovementPathManagerAgentReturnData;
struct MovementPathManagerUpdateData;
struct MovementPlannerUpdateDataLargeDelta;
struct MovementPlannerUpdateDataSmallDelta;
struct PathFollowerStateUpdateData;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

struct CheckParameterReachedFunctor : public ICheckEndReachedFunctor {
    CheckParameterReachedFunctor();
    virtual ~CheckParameterReachedFunctor();
    void SetParameter(float afParameter);
    virtual bool IsEndReached(const PathFollowerStateUpdateData & arUpdateData) const;
    virtual void SaveGame(BSPathingStreamWrite & arStream) const;
    virtual void LoadGame(BSPathingStreamRead & arStream);
private:
    float fParameter;  // 0x8
};

struct CheckGoalReachedFunctor : public ICheckEndReachedFunctor {
    CheckGoalReachedFunctor();
    virtual ~CheckGoalReachedFunctor();
    void SetPointOnRadiusParameter(float afPointOnRadiusParameter);
    virtual bool IsEndReached(const PathFollowerStateUpdateData & arUpdateData) const;
    virtual void SaveGame(BSPathingStreamWrite & arStream) const;
    virtual void LoadGame(BSPathingStreamRead & arStream);
private:
    float fPointOnRadiusParameter;  // 0x8
};

struct CheckStoppedMovingFunctor : public ICheckEndReachedFunctor {
    CheckStoppedMovingFunctor();
    virtual ~CheckStoppedMovingFunctor();
    virtual bool IsEndReached(const PathFollowerStateUpdateData & arUpdateData) const;
};

class MovementAgentPathFollowerStandard : public MovementAgent, public IMovementPlannerAgent, public IMovementPathManagerAgent, public IMovementQueryPathFollowing, public IMovementSetPathFollowing
#ifdef BETAVERSION
    , public IMovementDebugRenderingInterface
#endif
    , public IMovementPlayIdleResult, public IMovementHandlerAgent, public IMovementTweenerAgent {
public:
    enum PROCESS_STATE_RESULT {
        PROCESS_STATE_RESULT_INVALID = -1,
        PROCESS_STATE_RESULT_NORMAL,
        PROCESS_STATE_RESULT_REEVALUATE,
    };
    enum PATH_FOLLOWER_STATE {
        IDLE,
        PATH_START,
        PLAYING_START_IDLE,
        ROTATE_BEFORE_MOVING,
        FOLLOWING_PATH_FIRST_HALF,
        UNUSED_WAS_PICK_END_IDLE,
        PLAYING_END_IDLE,
        ROTATE_AFTER_MOVING,
        WAITING_FOR_FULL_STOP,
        PATH_INTERRUPTED,
        LOADED_PATH_COMPLETE,
        WAITING_FOR_PATH_UPDATE,
        PATH_COMPLETE,
        FOLLOWING_PATH_SECOND_HALF,
        WAITING_TO_PLAY_PATH_START_IDLE,
        DOING_SHORTCUT,
        ROTATE_WHILE_MOVING_FIRST_HALF,
        ROTATE_WHILE_MOVING_SECOND_HALF,
    };
    enum CANNED_TURN_STATE {
        ALLOW_CANNED_TURNS,
        DELAY_CANNED_TURNS,
    };
    MovementAgentPathFollowerStandard();
    virtual ~MovementAgentPathFollowerStandard();
    virtual IPipelineStageInterface * GetPipelineStageInterface(const BSFixedString & arStage);
    virtual void Activate();
    virtual void Init(BSPathingStreamRead & arInitStream);
    virtual void RegisterWithController(IMovementControllerRegisterInterface & arRegisterInterface);
    virtual void UnregisterWithController();
    virtual const BSFixedString & GetAgentType() const;
    static const BSFixedString & QClassAgentType();
    virtual unsigned char GetAgentSaveType() const;
    static unsigned char QClassAgentSaveType();
    virtual const BSFixedString & GetPlannerAgentType() const;
    virtual const BSFixedString & GetPathManagerAgentType() const;
    virtual void UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta & arUpdateData);
    virtual void UpdateSmallDelta(const MovementPlannerUpdateDataSmallDelta & arUpdateData, MovementPlannerAgentReturnDataSmallDelta & arRetData);
    virtual void UpdateLargeDelta(MovementHandlerAgentUpdateDataLargeDelta &);
    virtual void UpdateLargeDelta(const MovementPlannerUpdateDataLargeDelta &);
    virtual void SetNewPath(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & aspRequest, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> & aspSolution);
    virtual void PathManagerUpdate(const MovementPathManagerUpdateData &, MovementPathManagerAgentReturnData &);
    virtual void AddRestrictionsForRepath(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & aspRequest);
    virtual void ClearPath();
    virtual const BSFixedString & GetTweenerAgentType() const;
    virtual void Update(const MovementHandlerOutputDataSmallDelta &, MovementTweenerAgentOutputData &);
    virtual bool QLastGoalReached() const;
    virtual bool QLastPathInterrupted() const;
    virtual float QCurrentPathParameter() const;
    virtual bool IsPathing() const;
    virtual bool IsMoving() const;
    virtual bool GetCurrentRequest(BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & arspRetRequest) const;
    virtual bool GetCurrentPath(BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> & aspRetPath) const;
    virtual bool GetCurrentGoalAndRadius(NiPoint3 & arRetGoal, float & arfRetRadius) const;
    virtual bool HasCurrentGoalAngle() const;
    virtual bool CalculateAnticipatedLocation(float afTime, NiPoint3 & arRetPoint) const;
    virtual bool CalculateAnticipatedLocationAndDirection(float afTime, NiPoint3 & arRetPoint, NiPoint3 & arRetDirection) const;
    virtual bool CalculateMaximumSpeedToFollowPath(const float aSpeedToTestFor, const float aYawRotationSpeedC, const float aRotationAccelerationC, const float aMaxDecelerationC, const float aMaxTurnSpeedC, const float aDistanceToGoalC, float & arOutSpeed) const;
    virtual bool FindPointOnPath(float afDistance, NiPoint3A & arRetPoint, NiPoint3A & arRetTangent, float & arParameter) const;
    virtual bool FindPointOnPath(float afDistance, NiPoint3A & arRetPoint) const;
    virtual bool FindClosestPointOnPath(const NiPoint3A & arLocation, float & arfRetPointOnPathParameter, NiPoint3A & arRetPointOnPath, NiPoint3A & arRetTangent) const;
    virtual bool GetDistanceToCurrentGoal(float & arfRetDistance) const;
    virtual bool GetDistanceToStoppingPoint(float & arfRetDistance) const;
    virtual bool GetStoppingPoint(NiPoint3A & arRetStoppingPoint, float & arfRetDistance) const;
    virtual bool GetDistanceToParameter(float afParameter, float & arfRetDistance) const;
    virtual bool GetNextAction(BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount> & aspOutAction, float & arfOutParameter, BSPathingLocation & arOutLocation) const;
    virtual bool IterateOverNextNodes(IMovementQueryPathFollowing::INodeVisitor & arVisitor) const;
    virtual bool GetCurrentPathDirection(NiPoint3A & arRetPathTangent) const;
    virtual int GetNumNodesRemaining() const;
    virtual const BSPathingNode * GetNextNode() const;
    virtual const BSPathingNode * GetLastNode() const;
    virtual IMovementQueryPathFollowing::PATH_FOLLOWER_TURN_IN_PLACE_RESULT IsPathFollowerTurningInPlace() const;
    virtual IMovementSetPathFollowing::STOP_MOVING_RESULT StopMoving(IMovementSetPathFollowing::STOP_MOVING_PREFERENCE aePreference);
    virtual void SaveGame(BSPathingStreamWrite & arStream) const;
    virtual void LoadGame(BSPathingStreamRead & arStream);
    virtual void FinishLoadGame();
    MovementAgentPathFollowerStandard::PATH_FOLLOWER_STATE QCurrentState() const { return eState; }
    virtual const BSFixedString & GetHandlerAgentType() const;
    virtual void RecalculateNextActionNode(float aParameter);
private:
    void StartRotatingTowardsGoal();
    void StartMovingTowardsHalfwayPoint(const PathFollowerStateUpdateData & arUpdateData);
    void StartMovingTowardsIdlePoint(const PathFollowerStateUpdateData & arUpdateData, bool abForGoalIdle);
    void StartMovingTowardsGoal(const PathFollowerStateUpdateData & arUpdateData);
    void StartLoadedPathCompleteState();
    void StartWaitingForFullStopState();
    void StartPlayStartIdleState(const PathFollowerStateUpdateData & arUpdateData);
    bool EndIdleIsValid();
    void StartPlayEndIdleState(const PathFollowerStateUpdateData & arUpdateData);
    void StartRotateTowardsPathState(const PathFollowerStateUpdateData & arUpdateData);
    void StartRotateDuringPathState(const PathFollowerStateUpdateData & arUpdateData);
    void StartPathCompleteState();
    void StartPathInterruptedState();
    void StartWaitForPathUpdateState();
    void StartWaitingToPlayStartIdle();
    void StartShortcut();
    void StartMovingOnPathAfterRotation();
    bool PickPathEndIdle();
    bool PickPathStartIdle();
    bool IsReadyToPlayStartIdle() const;
    bool ShouldRotateTowardsMovementVector(const PathFollowerStateUpdateData * apUpdateData, bool & arbAllowRotationViaLocomotion, bool & arbAllowRotationViaAnimation) const;
    bool ShouldRotateAtGoal() const;
    bool CanReachGoalAtRequestedSpeed(const BSPathingRequest & arRequestC) const;
    float ComputeDistanceToCurrentGoal(float afParameter) const;
    float ComputePointOnGoalRadiusParameter() const;
    float GetCurrentNormalizedSpeedAtGoal() const;
    bool IsNextNodeWithActionGoal() const;
    void PrepareActionAtNode(const PathFollowerStateUpdateData & arUpdateData, unsigned int auiNodeIndex);
    void PlayActionAtNode(const PathFollowerStateUpdateData & arUpdateData, unsigned int auiNodeIndex);
    void PlayActionAtCurrentGoal(const PathFollowerStateUpdateData & arUpdateData);
    virtual void OnPlayIdleResult(const unsigned int aIdleFormID, bool abResult);
    virtual void SelectIdleResultIncRef();
    virtual unsigned int SelectIdleResultDecRef();
#ifdef BETAVERSION
public:
    virtual IMovementDebugRenderingInterface *GetDebugRenderingInterface();
    virtual void EnableDebugRendering();
    virtual void DisableDebugRendering();
private:
#endif
    bool IsUsingDetailedPath() const;
    bool GetCurrentGoalFaceTarget(BSPathingFaceTarget & arOutFaceTarget) const;
    void SetNextActionParameter();
    unsigned int GetNextNodeWithAction(unsigned int uipreviousNodeWithAction) const;
    void FlushStoredIdle();
    bool GetDistanceToParameterImpl(float afParameter, float & arfRetDistance) const;
    void ResetLastMovementEuler();
    PathFollowerStatePlayIdle PlayIdleState;  // 0x50
    PathFollowerStateTurnToAngle TurnToAngleState;  // 0x68
    PathFollowerStateFollowPathToParameter FollowPathToParameterState;  // 0x90
    PathFollowerStateKeepLastDirection KeepLastDirectionState;  // 0xd0
    PathFollowerStateShortcut ShortcutState;  // 0x100
    CheckParameterReachedFunctor ParameterReachedFunctor;  // 0x128
    CheckGoalReachedFunctor GoalReachedFunctor;  // 0x138
    CheckStoppedMovingFunctor StoppedMovingFunctor;  // 0x148
    MovementTweenerAgentOutputData TweenerOutput;  // 0x150
    NiPoint3A LastMovementEuler;  // 0x170
    NiPoint3A LastPointOnPath;  // 0x180
    float fLastParameter;  // 0x190
    unsigned int MyID;  // 0x194
    IMovementControllerRegisterInterface * pRegisterInterface;  // 0x198
    mutable BSReadWriteLock Lock;  // 0x1a0
    MovementAgentPathFollowerStandard::PATH_FOLLOWER_STATE eState;  // 0x1a8
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;  // 0x1b0
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spPath;  // 0x1b8
    BSTSmartPointer<PathIdleData, BSTSmartPointerIntrusiveRefCount> spStoredIdle;  // 0x1c0
    NiPointer<NiNode> spPathDebugGeometry;  // 0x1c8
    NiPointer<NiNode> spCurrentStateDebugGeometry;  // 0x1d0
    IPathFollowerState * pCurrentState;  // 0x1d8
    float fPointOnRadiusParameter;  // 0x1e0
    float fNextActionParameter;  // 0x1e4
    float fNextActionSpeed;  // 0x1e8
    unsigned int uiNextNodeWithAction;  // 0x1ec
    unsigned int uiPathWaitForUpdateFrameCount;  // 0x1f0
    MovementAgentPathFollowerStandard::CANNED_TURN_STATE eCannedTurnState;  // 0x1f4
    bool bNextActionNormalized;  // 0x1f8
#ifdef BETAVERSION
private:
    void ClearPathDebugGeometry();
    void CreatePathDebugGeometry();
    void ClearCurrentStateDebugGeometry();
    void CreateCurrentStateDebugGeometry();
#endif
};
