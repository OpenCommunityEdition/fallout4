#pragma once
#include "bspathfinding/imovementselectidle.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class IMovementQueryPathFollowing;
class MovementCorrection;
struct IMovementState;
struct IdleResultMovementData;
struct IdleSelectionMovementData;
template <class T, class U, int V> class BSTObjectArena;
template <int T> struct BSTObjectArenaScrapAlignAlloc;
namespace MovementSelectIdleUtils { struct PathEventIdleSelector; struct SelectClosestIdleToMovementSelectionData; struct SelectClosestIdleToPath; }

namespace MovementSelectIdleUtils {

struct PathEventIdleSelector {
private:
    PathEventIdleSelector(const MovementSelectIdleUtils::PathEventIdleSelector &);
public:
    PathEventIdleSelector(const IMovementState & arState, const IMovementQueryPathFollowing & arPathFollowing);
private:
    MovementSelectIdleUtils::PathEventIdleSelector & operator=(const MovementSelectIdleUtils::PathEventIdleSelector &);
protected:
    const IMovementState & rState;  // 0x0
    const IMovementQueryPathFollowing & rPathFollowing;  // 0x8
    NiPoint3A Location;  // 0x10
    NiPoint3A Orientation;  // 0x20
};

struct PathStartIdleSelector : public MovementSelectIdleUtils::PathEventIdleSelector {
    PathStartIdleSelector(const IMovementState & arState, const IMovementQueryPathFollowing & arPathFollowing, float afTargetSpeed, float afDistanceToGoal);
    bool BuildSelectionData(IdleSelectionMovementData & arRetData);
    bool BuildCorrectionData(const IdleResultMovementData & arResultData, MovementCorrection & arOutCorrection);
private:
    float fTargetSpeed;  // 0x30
    float fDistanceToGoal;  // 0x34
};

struct SelectClosestIdleToPath : public ISelectIdleFilter {
private:
    SelectClosestIdleToPath(const MovementSelectIdleUtils::SelectClosestIdleToPath &);
public:
    SelectClosestIdleToPath(const IMovementState & arState, const IMovementQueryPathFollowing & arPathFollowingInterface, float afDeceleration, float afDistanceToGoal, float afSpeedAtGoal, bool abIdleRequired, bool abTweenabilityRequired);
    virtual const IdleResultMovementData * operator()(const BSTObjectArena<IdleResultMovementData, BSTObjectArenaScrapAlignAlloc<16>, 32> & arPotentialIdleA);
    virtual bool QTweenabilityRequired() const;
private:
    MovementSelectIdleUtils::SelectClosestIdleToPath & operator=(const MovementSelectIdleUtils::SelectClosestIdleToPath &);
    const IMovementState & rState;  // 0x8
    const IMovementQueryPathFollowing & rPathFollowingInterface;  // 0x10
    float fDeceleration;  // 0x18
    float fDistanceToGoal;  // 0x1c
    float fSpeedAtGoal;  // 0x20
    bool bIdleRequired;  // 0x24
    bool bTweenabilityRequired;  // 0x25
};

struct SelectClosestIdleToMovementSelectionData : public ISelectIdleFilter {
private:
    SelectClosestIdleToMovementSelectionData(const MovementSelectIdleUtils::SelectClosestIdleToMovementSelectionData &);
public:
    SelectClosestIdleToMovementSelectionData(const IdleSelectionMovementData & arMovementDataC, const IMovementState & arStateC, const IMovementQueryPathFollowing * apPathFollowingInterfaceC, const float afDistanceToGoalC, const bool abCheckFinalHeadingC, const bool abCheckFinalMovementRotationC);
    virtual const IdleResultMovementData * operator()(const BSTObjectArena<IdleResultMovementData, BSTObjectArenaScrapAlignAlloc<16>, 32> & arPotentialIdleA);
private:
    MovementSelectIdleUtils::SelectClosestIdleToMovementSelectionData & operator=(const MovementSelectIdleUtils::SelectClosestIdleToMovementSelectionData &);
    const IdleSelectionMovementData & rIdleSelectionMovementDataC;  // 0x8
    const IMovementState & rStateC;  // 0x10
    const IMovementQueryPathFollowing * pPathFollowingInterfaceC;  // 0x18
    const float fDistanceToGoalC;  // 0x20
    const bool bCheckFinalHeadingC;  // 0x24
    const bool bCheckFinalMovementRotationC;  // 0x25
};

}  // namespace MovementSelectIdleUtils
