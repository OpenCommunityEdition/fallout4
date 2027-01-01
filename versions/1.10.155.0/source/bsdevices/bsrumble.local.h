#pragma once
#include "bsdevices/bsrumble.h"

namespace `anonymous-namespace' {

struct Discrete {
    Discrete();
    float fIntensity;  // 0x0
    float fTime;  // 0x4
};

struct Continuous {
    Continuous();
    float fIntensity;  // 0x0
    unsigned int uiID;  // 0x4
};

struct Pattern {
    Pattern();
    float fIntensity;  // 0x0
    float uiDuration;  // 0x4
    Rumble::RUMBLE_PATTERN ePattern;  // 0x8
    unsigned int uiPeriod;  // 0xc
    unsigned int uiRumbleCounter;  // 0x10
};

}  // namespace `anonymous-namespace'
