#pragma once
#include "gamebryo/corelibs/nimain/nipoint3.h"

class Actor;
class BSPathingAvoidNodeArray;
class BSPathingLocation;
class BSPathingRequest;
class BSPathingSolution;
class NiPoint3;
class PathingRequestFlee;
class PathingRequestHide;
class PathingRequestLOS;
class PathingRequestSafeStraightLine;
class TESObjectCELL;
class TESObjectREFR;
class TESWorldSpace;
struct DistanceFromPointToPathInfo;
template <class T, class U> class BSPointerHandle;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <int T, int U> class BSUntypedPointerHandle;

class ActorMover {
public:
    virtual ~ActorMover();
    ActorMover(Actor * apActor);
    bool SetGoal(TESObjectREFR * apReference, float afTargetRadius, BSPathingAvoidNodeArray * apAvoidNodes);
    bool SetGoal(const NiPoint3 & aGoalLocation, TESObjectCELL * apCell, TESWorldSpace * apWorldSpace, float afTargetRadius, BSPathingAvoidNodeArray * apAvoidNodes);
    bool SetGoal(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & aspRequest);
    bool SetGoalAndAngle(TESObjectREFR * apReference, float afTargetRadius, float afTargetAngleTolerance, BSPathingAvoidNodeArray * apAvoidNodes);
    bool SetGoalAndAngle(const NiPoint3 & aGoalLocation, TESObjectCELL * apCell, TESWorldSpace * apWorldSpace, float afAngleToFace, float afTargetRadius, float afTargetAngleTolerance, BSPathingAvoidNodeArray * apAvoidNodes);
    bool SetStaticPath(const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> & aspPath, BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & aspRequest);
    bool SetRequestAndPath(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & aspRequest, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> & aspPath);
    void StopMoving(float afDecelerationMult);
    void ClearPath();
    void SetLookAtTarget(const float arPoint, float afTolerance, float afNormalizedRotationSpeed, float afNormalizedRotationAcceleration);
    void SetLookAtTarget(const NiPoint3 & arPoint, const float afToleranceCCW, const float afToleranceCW, const float afNormalizedRotationSpeed, const float afNormalizedRotationAcceleration);
    void SetLookAtTarget(const NiPoint3 & arPoint, float afTolerance, float afNormalizedRotationSpeed, float afNormalizedRotationAcceleration);
    bool HasLookAtTarget() const;
    void ClearLookAtTarget();
    bool RequestRotateActor(NiPoint3 afTargetAngle, BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & arRequest, float afAngleTolerance);
    bool RequestRotateActor(float afTargetAngle, BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & arRequest, float afAngleTolerance);
    bool RequestRotateActor(NiPoint3 afTargetAngle, float afAngleTolerance);
    bool RequestRotateActor(float afTargetAngle, float afAngleTolerance);
    bool DidPathingFail() const;
    bool IsPathingComplete() const;
    bool IsRequestComplete(BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & arRequest, bool * apRequestFailedOut) const;
    bool IsRequestCompleteResend(BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & arRequest, bool * apRequestFailedOut);
    bool IsWaitingOnPath() const;
    bool IsPathing() const;
    bool IsStopping() const;
    bool IsPathValid() const;
    bool GetCurrentGoal(BSPathingLocation & arRetLocation) const;
    bool GetCurrentGoal(NiPoint3 & arRetLocation) const;
    bool GetCurrentDetailedPathEndLoc(BSPathingLocation *) const;
    bool GetCurrentDetailedPathEndLoc(NiPoint3 *) const;
    bool GetCurrentRequest(BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & aspRetPathingRequest) const;
    bool GetCurrentSolution(BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> & arspRetPathingSolution) const;
    bool ComputeDistanceFromPathAndGoal(const BSPathingLocation & arLocation, DistanceFromPointToPathInfo & arRetDistanceInfo) const;
    bool GetNextTeleportDoorOnLoadedPath(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > & arhOutDoor, BSPathingLocation & arOutMarkerLocation) const;
    const Actor * GetActor() const;
    bool SetFlee(const BSTSmartPointer<PathingRequestFlee, BSTSmartPointerIntrusiveRefCount> & aspRequest);
    bool SetHide(const BSTSmartPointer<PathingRequestHide, BSTSmartPointerIntrusiveRefCount> & aspRequest);
    bool SetGoalFromLOSRequest(const BSTSmartPointer<PathingRequestLOS, BSTSmartPointerIntrusiveRefCount> & aspRequest);
    bool SetSafeStraightLine(const BSTSmartPointer<PathingRequestSafeStraightLine, BSTSmartPointerIntrusiveRefCount> & aspRequest);
    static void BuildRequest(Actor * apActor, const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & aspRequest, const BSPathingLocation & arDestination, float afTargetRadius, BSPathingAvoidNodeArray * apAvoidNodes, bool abWalkingExitsOnly);
    static void BuildRequest(Actor * apActor, const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & aspRequest, const NiPoint3 & aGoalLocation, TESObjectCELL * apCell, TESWorldSpace * apWorldSpace, float afTargetRadius, BSPathingAvoidNodeArray * apAvoidNodes);
    static void AddFurnitureExitOptionalPathStarts(Actor & arActor, const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & aspRequest, bool abPreferWalkingExits);
    void Update(float);
    void SetInDialog(bool);
    bool IsWaitingForAvoidance() const { return false; }
    bool IsMovementBlocked() const { return false; }
    unsigned short GetPreferredMoveMode() const;
    unsigned int GetMoveMode() const;
    NiPoint3 GetNextNodeLocation() const { return NiPoint3::INFINITY_POINT3; }
    unsigned int GetCurrentNodeIndex() const { return 0; }
    bool GetNodeLocation(unsigned int, NiPoint3 &) const { return false; }
    BSPathingLocation * GetFailedPathDestination() { return 0; }
    bool IsPathIncomplete() const;
    float GetCurrentPercent() const { return 0.0f; }
    float GetDistanceRemaining() const { return 0.0f; }
    float GetDistanceTraveled() const;
    NiPoint3 ComputeApproximateLocation(float) const;
    bool ComputePathPassesThroughPlayersArea() const { return false; }
    bool GetForcedMoveMode();
    void ClearCurrentData() {}
    bool MoveActorToLocation(const NiPoint3 &) { return false; }
private:
    Actor * pActor;  // 0x8
};
