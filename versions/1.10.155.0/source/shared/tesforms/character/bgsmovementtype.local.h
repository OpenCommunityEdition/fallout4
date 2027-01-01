#pragma once
#include "gamebryo/corelibs/nimain/nipoint3.h"

namespace `anonymous-namespace' {

enum OLD_SPEED_TYPE {
    WALK,
    RUN,
    TYPE_COUNT,
};

struct OldMaxSpeeds {
    float OldSpeeds[7][2];  // 0x0
    NiPoint3 OldMaxRotationSpeed;  // 0x38
};

}  // namespace `anonymous-namespace'
