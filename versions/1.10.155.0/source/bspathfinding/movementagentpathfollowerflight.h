#pragma once
#include "bspathfinding/imovementdebugrenderinginterface.h"
#include "bscore/bsreadwritelock.h"
#include "bsmain/bsbeziercurve.h"
#include "bspathfinding/bspathingfacetarget.h"
#include "bspathfinding/imovementhandleragent.h"
#include "bspathfinding/imovementpathmanageragent.h"
#include "bspathfinding/imovementplanneragent.h"
#include "bspathfinding/imovementqueryflight.h"
#include "bspathfinding/imovementquerypathfollowing.h"
#include "bspathfinding/imovementquerystate.h"
#include "bspathfinding/imovementsetstate.h"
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
struct MovementHandlerAgentUpdateDataLargeDelta;
struct MovementHandlerAgentUpdateDataSmallDelta;
struct MovementPathManagerAgentReturnData;
struct MovementPathManagerUpdateData;
struct MovementPlannerUpdateDataLargeDelta;
struct MovementPlannerUpdateDataSmallDelta;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class MovementAgentPathFollowerFlight : public MovementAgent, public IMovementSetState, public IMovementQueryState, public IMovementPlannerAgent, public IMovementPathManagerAgent, public IMovementHandlerAgent, public IMovementQueryPathFollowing
#ifdef BETAVERSION
    , public IMovementDebugRenderingInterface
#endif
    , public IMovementQueryFlight {
public:
    enum PATH_FOLLOWER_STATE {
        PATH_FOLLOWER_STATE_IDLE,
        PATH_FOLLOWER_STATE_FOLLOWING_PATH,
        PATH_FOLLOWER_STATE_PATH_COMPLETE_FACING_GOAL_ANGLE,
        PATH_FOLLOWER_STATE_PATH_COMPLETE,
    };
    struct StateData {
        StateData() : ePathFollowerState(MovementAgentPathFollowerFlight::PATH_FOLLOWER_STATE_IDLE), fCurveDistanceTraveled(0.0f) {}
        MovementAgentPathFollowerFlight::PATH_FOLLOWER_STATE ePathFollowerState;  // 0x0
        float fCurveDistanceTraveled;  // 0x4
    };
    MovementAgentPathFollowerFlight();
    virtual ~MovementAgentPathFollowerFlight();
    virtual IPipelineStageInterface * GetPipelineStageInterface(const BSFixedString & arStage);
    virtual void RegisterWithController(IMovementControllerRegisterInterface & arRegisterInterface);
    virtual void UnregisterWithController();
    virtual void Activate();
    virtual const BSFixedString & GetAgentType() const;
    static const BSFixedString & QClassAgentType();
    virtual unsigned char GetAgentSaveType() const;
    static unsigned char QClassAgentSaveType();
    virtual const BSFixedString & GetPlannerAgentType() const;
    virtual const BSFixedString & GetPathManagerAgentType() const;
    virtual void SetFaceTarget(const BSPathingFaceTarget &, const float, const float);
    virtual void SetFaceTarget(const BSPathingFaceTarget & arNewFaceTargetC);
    virtual const BSPathingFaceTarget & QFaceTarget() const;
    virtual bool CanIgnoreFaceTarget() const;
    virtual void UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta & arUpdateData);
    virtual void UpdateSmallDelta(const MovementPlannerUpdateDataSmallDelta & arUpdateData, MovementPlannerAgentReturnDataSmallDelta & arRetData);
    virtual void UpdateLargeDelta(MovementHandlerAgentUpdateDataLargeDelta & arUpdateData);
    virtual void UpdateLargeDelta(const MovementPlannerUpdateDataLargeDelta & arUpdateData);
    virtual void SetNewPath(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & aspRequest, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> & aspSolution);
    virtual void PathManagerUpdate(const MovementPathManagerUpdateData &, MovementPathManagerAgentReturnData &);
    virtual void ClearPath();
    virtual const BSFixedString & GetHandlerAgentType() const;
    virtual bool QLastGoalReached() const;
    virtual bool QLastPathInterrupted() const;
    virtual float QCurrentPathParameter() const;
    virtual bool IsPathing() const;
    virtual bool IsMoving() const;
    virtual bool GetCurrentRequest(BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & arspRetRequest) const;
    virtual bool GetCurrentPath(BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> & aspRetPath) const;
    virtual bool GetCurrentGoalAndRadius(NiPoint3 &, float &) const;
    virtual bool CalculateAnticipatedLocation(float afTime, NiPoint3 & arRetPoint) const;
    virtual bool CalculateAnticipatedLocationAndDirection(float afTime, NiPoint3 & arRetPoint, NiPoint3 & arRetDirection) const;
    virtual bool GetDistanceToCurrentGoal(float & arfRetDistance) const;
    virtual unsigned int GetLastNodeIndex() const;
    virtual void SaveGame(BSPathingStreamWrite & arStream) const;
    virtual void LoadGame(BSPathingStreamRead & arStream);
#ifdef BETAVERSION
    virtual IMovementDebugRenderingInterface *GetDebugRenderingInterface();
    virtual void EnableDebugRendering();
    virtual void DisableDebugRendering();
#endif
    MovementAgentPathFollowerFlight::PATH_FOLLOWER_STATE QCurrentState() const { return State.ePathFollowerState; }
private:
    bool GetStopAtGoal() const;
    bool GetIsLastCurveOnPath() const;
    bool GetApproachingFaceGoal() const;
    void NextCurve(const NiPoint3 &, const NiPoint3 &);
    void ProcessUpdate(const MovementPlannerUpdateDataSmallDelta & arUpdateData, MovementPlannerAgentReturnDataSmallDelta & arRetData);
    void ProcessFollowingVirtualPath(const MovementPlannerUpdateDataLargeDelta & arUpdateData);
    static const unsigned int uiMaxControlPointsPerCurveS;
    MovementAgentPathFollowerFlight::StateData State;  // 0x50
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;  // 0x58
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spPath;  // 0x60
    float fApproximateSolutionDistance;  // 0x68
    float fSolutionDistanceTraveled;  // 0x6c
    unsigned int uiCurPathNodeIndex;  // 0x70
    unsigned int uiLastPathNodeIndex;  // 0x74
    BSBezierCurve Curve;  // 0x78
    unsigned int MyID;  // 0xa8
    IMovementControllerRegisterInterface * pRegisterInterface;  // 0xb0
    mutable BSReadWriteLock Lock;  // 0xb8
#ifdef BETAVERSION
    NiPointer<NiNode> spPathDebugGeometry;
    NiPointer<NiNode> spRequestDebugGeometry;
    NiPointer<NiNode> spCurrentStateDebugGeometry;
#endif
    BSPathingFaceTarget CurrentFaceTarget;  // 0xc0
#ifdef BETAVERSION
private:
    void ClearPathAndRequestDebugGeometry();
    void CreatePathAndRequestDebugGeometry();
    void ClearCurrentStateDebugGeometry();
    void CreateCurrentStateDebugGeometry(const NiPoint3 &arCurrentPointOnPath, const NiPoint3 &arNextPointOnPath);
#endif
};
