#pragma once
#include "bspathfinding/movementhandleroutputdata.h"
#include "bspathfinding/movementhandlerupdatedata.h"
#include "bspathfinding/movementpathmanagerupdatedata.h"
#include "bspathfinding/movementplannerupdatedata.h"
#include "bspathfinding/movementtweenerdata.h"

struct MovementUpdateDataLargeDelta;
struct MovementUpdateDataSmallDelta;

struct MovementUpdateDataSmallDelta {
private:
    MovementUpdateDataSmallDelta(const MovementUpdateDataSmallDelta & afTimeDelta);
public:
    MovementUpdateDataSmallDelta(float afTimeDelta);
    MovementUpdateDataSmallDelta();
    const MovementPathManagerUpdateData & QPathManagerUpdateData() const;
    MovementPathManagerUpdateData & QPathManagerUpdateData();
    const MovementPlannerUpdateDataSmallDelta & QPlannerUpdateData() const;
    MovementPlannerUpdateDataSmallDelta & QPlannerUpdateData();
    const MovementHandlerUpdateDataSmallDelta & QHandlerUpdateData() const;
    MovementHandlerUpdateDataSmallDelta & QHandlerUpdateData();
    const MovementHandlerOutputDataSmallDelta & QHandlerOutputData() const;
    MovementHandlerOutputDataSmallDelta & QHandlerOutputData();
    const MovementTweenerOutputData & QTweenerOutputData() const;
    MovementTweenerOutputData & QTweenerOutputData();
private:
    const MovementUpdateDataSmallDelta & operator=(const MovementUpdateDataSmallDelta &);
    MovementPathManagerUpdateData PathManagerUpdateData;  // 0x0
    MovementPlannerUpdateDataSmallDelta PlannerUpdateData;  // 0x8
    MovementHandlerUpdateDataSmallDelta HandlerUpdateData;  // 0x10
    MovementHandlerOutputDataSmallDelta HandlerOutputData;  // 0xf0
    MovementTweenerOutputData TweenerOutputData;  // 0x130
};

struct MovementUpdateDataLargeDelta {
private:
    MovementUpdateDataLargeDelta(const MovementUpdateDataLargeDelta & afTimeDelta);
public:
    MovementUpdateDataLargeDelta(float afTimeDelta);
    const MovementPathManagerUpdateData & QPathManagerUpdateData() const;
    MovementPathManagerUpdateData & QPathManagerUpdateData();
    const MovementPlannerUpdateDataLargeDelta & QPlannerUpdateData() const;
    MovementPlannerUpdateDataLargeDelta & QPlannerUpdateData();
    const MovementHandlerUpdateDataLargeDelta & QHandlerUpdateData() const;
    MovementHandlerUpdateDataLargeDelta & QHandlerUpdateData();
    const MovementHandlerOutputDataLargeDelta & QHandlerOutputData() const;
    MovementHandlerOutputDataLargeDelta & QHandlerOutputData();
private:
    const MovementUpdateDataLargeDelta & operator=(const MovementUpdateDataLargeDelta &);
    MovementPathManagerUpdateData PathManagerUpdateData;  // 0x0
    MovementPlannerUpdateDataLargeDelta PlannerUpdateData;  // 0x8
    MovementHandlerUpdateDataLargeDelta HandlerUpdateData;  // 0xc
    MovementHandlerOutputDataLargeDelta HandlerOutputData;  // 0x20
};

struct ActorMovementData {
    MovementData HandlerData;  // 0x0
    MovementTweenerOutputData TweenerData;  // 0x30
};
