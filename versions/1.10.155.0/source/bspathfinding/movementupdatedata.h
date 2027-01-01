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
    const MovementPathManagerUpdateData & QPathManagerUpdateData() const { return PathManagerUpdateData; }
    MovementPathManagerUpdateData & QPathManagerUpdateData() { return PathManagerUpdateData; }
    const MovementPlannerUpdateDataSmallDelta & QPlannerUpdateData() const { return PlannerUpdateData; }
    MovementPlannerUpdateDataSmallDelta & QPlannerUpdateData() { return PlannerUpdateData; }
    const MovementHandlerUpdateDataSmallDelta & QHandlerUpdateData() const { return HandlerUpdateData; }
    MovementHandlerUpdateDataSmallDelta & QHandlerUpdateData() { return HandlerUpdateData; }
    const MovementHandlerOutputDataSmallDelta & QHandlerOutputData() const { return HandlerOutputData; }
    MovementHandlerOutputDataSmallDelta & QHandlerOutputData() { return HandlerOutputData; }
    const MovementTweenerOutputData & QTweenerOutputData() const { return TweenerOutputData; }
    MovementTweenerOutputData & QTweenerOutputData() { return TweenerOutputData; }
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
    MovementPathManagerUpdateData & QPathManagerUpdateData() { return PathManagerUpdateData; }
    const MovementPlannerUpdateDataLargeDelta & QPlannerUpdateData() const;
    MovementPlannerUpdateDataLargeDelta & QPlannerUpdateData() { return PlannerUpdateData; }
    const MovementHandlerUpdateDataLargeDelta & QHandlerUpdateData() const;
    MovementHandlerUpdateDataLargeDelta & QHandlerUpdateData() { return HandlerUpdateData; }
    const MovementHandlerOutputDataLargeDelta & QHandlerOutputData() const;
    MovementHandlerOutputDataLargeDelta & QHandlerOutputData() { return HandlerOutputData; }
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
