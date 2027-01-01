#pragma once
#include "gamebryo/corelibs/nimain/nicolor.h"

namespace NVGodrays {

struct MediumSettings {
    NiColor vScatterAir;  // 0x0
    NiColor vScatterFwd;  // 0xc
    NiColor vScatterBack;  // 0x18
    float fScatterFwdPhase;  // 0x24
    float fScatterBackPhase;  // 0x28
};

struct PostprocessSettings {
    float fIntensity;  // 0x0
};

}  // namespace NVGodrays
