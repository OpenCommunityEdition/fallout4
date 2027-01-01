#pragma once
#include "gamebryo/corelibs/nimain/nipoint3.h"

struct MovementTweenerOutputData;

struct MovementTweenerOutputData {
    MovementTweenerOutputData(const MovementTweenerOutputData &);
    MovementTweenerOutputData();
    const MovementTweenerOutputData & operator=(const MovementTweenerOutputData & arData);
    void Clear();
    NiPoint3 Velocity;  // 0x0
    NiPoint3 RotationSpeed;  // 0xc
};
