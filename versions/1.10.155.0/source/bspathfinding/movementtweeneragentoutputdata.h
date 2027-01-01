#pragma once
#include "gamebryo/corelibs/nimain/nipoint3.h"

struct MovementTweenerAgentOutputData;

struct MovementTweenerAgentOutputData {
    MovementTweenerAgentOutputData(const MovementTweenerAgentOutputData &);
    MovementTweenerAgentOutputData(const NiPoint3 &, const NiPoint3 &);
    MovementTweenerAgentOutputData();
    ~MovementTweenerAgentOutputData();
    const MovementTweenerAgentOutputData & operator=(const MovementTweenerAgentOutputData & arData);
    void Clear();
    NiPoint3 DeltaVector;  // 0x0
    NiPoint3 DeltaRotation;  // 0xc
};
