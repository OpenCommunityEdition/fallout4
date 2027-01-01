#pragma once
#include "bscore/bstobjectarena.h"
#include "bspathfinding/movementtypes.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

struct BSTObjectArenaScrapAlloc;
struct MovementHandlerUpdateDataLargeDelta;
struct MovementHandlerUpdateDataSmallDelta;
namespace VelocityObstacle { class ObstacleMovingSphere; class ObstaclePolygon; }

struct MovementHandlerUpdateDataSmallDelta {
    MovementHandlerUpdateDataSmallDelta(const MovementHandlerUpdateDataSmallDelta & afTimeDelta);
    MovementHandlerUpdateDataSmallDelta(float afTimeDelta);
    MovementHandlerUpdateDataSmallDelta();
    void Clear();
    bool GetDataForActionOrGoal(float & arfGoalOrActionSpeed, float & arfGoalOrActionDistance) const;
private:
    const MovementHandlerUpdateDataSmallDelta & operator=(const MovementHandlerUpdateDataSmallDelta &);
public:
    BSTObjectArena<VelocityObstacle::ObstacleMovingSphere, BSTObjectArenaScrapAlloc, 32> MovingSphereObstacles;  // 0x0
    BSTObjectArena<VelocityObstacle::ObstaclePolygon, BSTObjectArenaScrapAlloc, 32> PolygonObstacles;  // 0x40
    MovementVector Translation;  // 0x80
    NiPoint3 Angle;  // 0xa0
    bool bValidGoalData;  // 0xac
    float fPredictedGoalPathingDistance;  // 0xb0
    float fPredictedGoalSpeedAtGoal;  // 0xb4
    bool bPredictedGoalSoftGoalRadius;  // 0xb8
    bool bValidActionData;  // 0xb9
    float fDistanceUntilAction;  // 0xbc
    float fRequestedSpeedAtAction;  // 0xc0
    float fTimeDelta;  // 0xc4
    float fMaxAcceleration;  // 0xc8
    float fMaxDeceleration;  // 0xcc
    NiPoint3 MaxRotationSpeed;  // 0xd0
    float fAngleAcceleration;  // 0xdc
};

struct MovementHandlerUpdateDataLargeDelta {
    MovementHandlerUpdateDataLargeDelta(const MovementHandlerUpdateDataLargeDelta & afTimeDelta) :
        fTimeDelta(afTimeDelta.fTimeDelta),
        fMaxAcceleration(afTimeDelta.fMaxAcceleration),
        fMaxDeceleration(afTimeDelta.fMaxDeceleration),
        fMaxRotationSpeed(afTimeDelta.fMaxRotationSpeed) {
    }
    MovementHandlerUpdateDataLargeDelta(float afTimeDelta) :
        fTimeDelta(afTimeDelta),
        fMaxAcceleration(0.0f),
        fMaxDeceleration(0.0f),
        fMaxRotationSpeed(0.0f) {
    }
    MovementHandlerUpdateDataLargeDelta();
private:
    const MovementHandlerUpdateDataLargeDelta & operator=(const MovementHandlerUpdateDataLargeDelta &);
public:
    float fTimeDelta;  // 0x0
    float fMaxAcceleration;  // 0x4
    float fMaxDeceleration;  // 0x8
    float fMaxRotationSpeed;  // 0xc
};
