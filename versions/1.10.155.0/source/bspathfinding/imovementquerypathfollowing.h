#pragma once
#include "bscore/bscoretypes.h"
#include "bspathfinding/imovementinterface.h"

class BSFixedString;
class BSPathingLocation;
class BSPathingNode;
class BSPathingRequest;
class BSPathingSolution;
class MovementMessage;
class NiPoint3;
class NiPoint3A;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class IMovementQueryPathFollowing : public IMovementInterface {
public:
    enum PATH_FOLLOWER_TURN_IN_PLACE_RESULT {
        TIPR_NOT_TURNING,
        TIPR_TURNING_TO_START_PATH,
        TIPR_TURNING_WHILE_ON_PATH,
        TIPR_TURNING_TO_END_PATH,
        TIPR_TURNING_TO_FACE_TARGET,
    };
    struct INodeVisitor {
        virtual ~INodeVisitor();
        virtual BSContainer::ForEachResult operator()(const BSPathingNode &, float, float) = 0;
    };
    virtual bool QLastGoalReached() const = 0;
    virtual bool QLastPathInterrupted() const = 0;
    virtual float QCurrentPathParameter() const = 0;
    virtual bool IsPathing() const = 0;
    virtual bool IsMoving() const = 0;
    virtual bool GetCurrentRequest(BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &) const = 0;
    virtual bool GetCurrentPath(BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &) const = 0;
    virtual bool GetCurrentGoalAndRadius(NiPoint3 &, float &) const = 0;
    virtual bool GetDistanceToCurrentGoal(float &) const = 0;
    virtual bool HasCurrentGoalAngle() const;
    virtual bool CalculateAnticipatedLocation(float, NiPoint3 &) const;
    virtual bool CalculateAnticipatedLocationAndDirection(float, NiPoint3 &, NiPoint3 &) const;
    virtual bool CalculateMaximumSpeedToFollowPath(const float, const float, const float, const float, const float, const float, float &) const;
    virtual bool FindPointOnPath(float, NiPoint3A &) const;
    virtual bool FindPointOnPath(float, NiPoint3A &, NiPoint3A &, float &) const;
    virtual bool FindClosestPointOnPath(const NiPoint3A &, float &, NiPoint3A &, NiPoint3A &) const;
    virtual bool GetDistanceToParameter(float, float &) const;
    virtual bool GetDistanceToStoppingPoint(float &) const;
    virtual bool GetStoppingPoint(NiPoint3A &, float &) const;
    virtual bool GetNextAction(BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount> &, float &, BSPathingLocation &) const;
    virtual int GetNumNodesRemaining() const;
    virtual const BSPathingNode * GetNextNode() const;
    virtual const BSPathingNode * GetLastNode() const;
    virtual unsigned int GetLastNodeIndex() const;
    virtual bool IterateOverNextNodes(IMovementQueryPathFollowing::INodeVisitor &) const;
    virtual bool GetCurrentPathDirection(NiPoint3A &) const;
    virtual IMovementQueryPathFollowing::PATH_FOLLOWER_TURN_IN_PLACE_RESULT IsPathFollowerTurningInPlace() const;
    virtual void RecalculateNextActionNode(float aParameter) {}
    IMovementQueryPathFollowing() {}
    virtual ~IMovementQueryPathFollowing();
    static const BSFixedString & QClassType() { return TypeString; }
    bool FindPointOnPath(float afDistance, NiPoint3A & arRetPoint, NiPoint3A & arRetTangent) const {
        float fValue = -1.0f;
        return FindPointOnPath(afDistance, arRetPoint, arRetTangent, fValue);
    }
    bool FindClosestPointOnPath(const NiPoint3A & arLocation, NiPoint3A & arRetPointOnPath, NiPoint3A & arRetTangent) const {
        float fValue = 0.0f;
        return FindClosestPointOnPath(arLocation, fValue, arRetPointOnPath, arRetTangent);
    }
    static const BSFixedString TypeString;
};
