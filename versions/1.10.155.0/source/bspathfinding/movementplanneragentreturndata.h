#pragma once
#include "bspathfinding/movementmodifiers.h"

class IMovementParameters;
class MovementPlannerAgentReturnDataSmallDelta;
class MovementVector;
class NiPoint3;
struct BSTObjectArenaScrapAlloc;
template <class T, class U, int V> class BSTObjectArena;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace VelocityObstacle { class ObstacleMovingSphere; class ObstaclePolygon; }

class MovementPlannerAgentReturnDataSmallDelta {
    MovementPlannerAgentReturnDataSmallDelta(const MovementPlannerAgentReturnDataSmallDelta &);
public:
    MovementPlannerAgentReturnDataSmallDelta(BSTObjectArena<VelocityObstacle::ObstacleMovingSphere, BSTObjectArenaScrapAlloc, 32> & arMovingSphereObstacles, BSTObjectArena<VelocityObstacle::ObstaclePolygon, BSTObjectArenaScrapAlloc, 32> & arPolygonObstacles);
    ~MovementPlannerAgentReturnDataSmallDelta();
private:
    MovementPlannerAgentReturnDataSmallDelta & operator=(const MovementPlannerAgentReturnDataSmallDelta &);
public:
    WeightedModifier<MovementVector> Translation;  // 0x0
    WeightedModifier<NiPoint3> Angle;  // 0x30
    WeightedModifier<BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount> > spParameters;  // 0x40
    BSTObjectArena<VelocityObstacle::ObstacleMovingSphere, BSTObjectArenaScrapAlloc, 32> & rMovingSphereObstacles;  // 0x50
    BSTObjectArena<VelocityObstacle::ObstaclePolygon, BSTObjectArenaScrapAlloc, 32> & rPolygonObstacles;  // 0x58
    float fPredictedGoalPathingDistance;  // 0x60
    float fPredictedGoalSpeedAtGoal;  // 0x64
    float fDistanceUntilAction;  // 0x68
    float fRequestedSpeedAtAction;  // 0x6c
    bool bValidGoalData;  // 0x70
    bool bPredictedGoalSoftGoalRadius;  // 0x71
    bool bValidActionData;  // 0x72
};
