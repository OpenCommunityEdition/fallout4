#pragma once
#include "gamebryo/corelibs/nimain/nipoint3.h"

struct MovementTweenerAgentOutputData;

struct MovementTweenerAgentOutputData {
    MovementTweenerAgentOutputData(const MovementTweenerAgentOutputData &);
    MovementTweenerAgentOutputData(const NiPoint3 &, const NiPoint3 &);
    MovementTweenerAgentOutputData();
    ~MovementTweenerAgentOutputData();
    const MovementTweenerAgentOutputData & operator=(const MovementTweenerAgentOutputData & arData) {
        DeltaVector.x = arData.DeltaVector.x;
        DeltaVector.y = arData.DeltaVector.y;
        DeltaVector.z = arData.DeltaVector.z;
        DeltaRotation.x = arData.DeltaRotation.x;
        DeltaRotation.y = arData.DeltaRotation.y;
        DeltaRotation.z = arData.DeltaRotation.z;
        return *this;
    }
    void Clear();
    NiPoint3 DeltaVector;  // 0x0
    NiPoint3 DeltaRotation;  // 0xc
};
