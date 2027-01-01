#pragma once
#include "bscore/bstarray.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class BSFixedString;
class BSTArrayHeapAllocator;
struct MovementData;
struct MovementHandlerOutputDataLargeDelta;
struct MovementHandlerOutputDataSmallDelta;

struct MovementData {
    MovementData(const MovementData & arData) :
        MovementRotation(arData.MovementRotation),
        RotationSpeed(arData.RotationSpeed),
        fMovementSpeed(arData.fMovementSpeed) {
    }
    MovementData() : MovementRotation(NiPoint3::ZERO), RotationSpeed(NiPoint3::ZERO), fMovementSpeed(0.0f) {}
    const MovementData & operator=(const MovementData & arData) {
        MovementRotation = arData.MovementRotation;
        RotationSpeed = arData.RotationSpeed;
        fMovementSpeed = arData.fMovementSpeed;
        return *this;
    }
    void Clear() {
        MovementRotation = NiPoint3::ZERO;
        RotationSpeed = NiPoint3::ZERO;
        fMovementSpeed = 0.0f;
    }
    NiPoint3A MovementRotation;  // 0x0
    NiPoint3A RotationSpeed;  // 0x10
    float fMovementSpeed;  // 0x20
};

struct MovementHandlerOutputDataSmallDelta : public MovementData {
    MovementHandlerOutputDataSmallDelta(const MovementHandlerOutputDataSmallDelta & afTimeDelta);
    MovementHandlerOutputDataSmallDelta(float afTimeDelta) : fTimeDelta(afTimeDelta) {}
    MovementHandlerOutputDataSmallDelta() : fTimeDelta(0.0f) {}
    const MovementHandlerOutputDataSmallDelta & operator=(const MovementHandlerOutputDataSmallDelta & arData) {
        MovementRotation = arData.MovementRotation;
        RotationSpeed = arData.RotationSpeed;
        fMovementSpeed = arData.fMovementSpeed;
        fTimeDelta = arData.fTimeDelta;
        return *this;
    }
    void Clear() {
        MovementData::Clear();
        fTimeDelta = 0.0f;
    }
    float fTimeDelta;  // 0x30
};

struct MovementHandlerOutputDataLargeDelta {
private:
    MovementHandlerOutputDataLargeDelta(const MovementHandlerOutputDataLargeDelta &);
public:
    MovementHandlerOutputDataLargeDelta();
private:
    MovementHandlerOutputDataLargeDelta & operator=(const MovementHandlerOutputDataLargeDelta &);
public:
    BSTArray<BSFixedString, BSTArrayHeapAllocator> EventsA;  // 0x0
};
