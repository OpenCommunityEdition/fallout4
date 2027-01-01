#pragma once

struct MovementHandlerAgentUpdateDataLargeDelta;
struct MovementHandlerAgentUpdateDataSmallDelta;
struct MovementHandlerOutputDataSmallDelta;
struct MovementHandlerUpdateDataLargeDelta;
struct MovementHandlerUpdateDataSmallDelta;

struct MovementHandlerAgentUpdateDataSmallDelta {
private:
    MovementHandlerAgentUpdateDataSmallDelta(const MovementHandlerAgentUpdateDataSmallDelta &);
public:
    MovementHandlerAgentUpdateDataSmallDelta(MovementHandlerUpdateDataSmallDelta & arUpdateData, MovementHandlerOutputDataSmallDelta & arOutputDataSoFar);
private:
    MovementHandlerAgentUpdateDataSmallDelta & operator=(const MovementHandlerAgentUpdateDataSmallDelta &);
public:
    MovementHandlerUpdateDataSmallDelta & rUpdateData;  // 0x0
    MovementHandlerOutputDataSmallDelta & rOutputDataSoFar;  // 0x8
};

struct MovementHandlerAgentUpdateDataLargeDelta {
private:
    MovementHandlerAgentUpdateDataLargeDelta(const MovementHandlerAgentUpdateDataLargeDelta & arUpdateData);
public:
    MovementHandlerAgentUpdateDataLargeDelta(MovementHandlerUpdateDataLargeDelta & arUpdateData);
private:
    MovementHandlerAgentUpdateDataLargeDelta & operator=(const MovementHandlerAgentUpdateDataLargeDelta &);
public:
    MovementHandlerUpdateDataLargeDelta & rUpdateData;  // 0x0
};
