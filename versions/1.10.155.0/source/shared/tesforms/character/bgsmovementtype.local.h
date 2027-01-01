#pragma once
#include "gamebryo/corelibs/nimain/nipoint3.h"

namespace {

enum OLD_SPEED_TYPE {
    WALK,
    RUN,
    TYPE_COUNT,
};

struct OldMaxSpeeds {
    float OldSpeeds[7][2];
    NiPoint3 OldMaxRotationSpeed;
};

}
