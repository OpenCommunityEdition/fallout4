#pragma once
#include "gamebryo/corelibs/nimain/nipoint3.h"

struct MovementTweenerOutputData;

struct MovementTweenerOutputData {
    MovementTweenerOutputData(const MovementTweenerOutputData &);
    MovementTweenerOutputData();
    const MovementTweenerOutputData & operator=(const MovementTweenerOutputData & arData) {
        Velocity.x = arData.Velocity.x;
        Velocity.y = arData.Velocity.y;
        Velocity.z = arData.Velocity.z;
        RotationSpeed.x = arData.RotationSpeed.x;
        RotationSpeed.y = arData.RotationSpeed.y;
        RotationSpeed.z = arData.RotationSpeed.z;
        return *this;
    }
    void Clear();
    NiPoint3 Velocity;  // 0x0
    NiPoint3 RotationSpeed;  // 0xc
};
