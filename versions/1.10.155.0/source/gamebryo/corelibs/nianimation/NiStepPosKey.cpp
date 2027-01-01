#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/nistepposkey.h"
#include "gamebryo/corelibs/nianimation/nistepposkey.local.h"

extern int NiStepPosKeyautoloaderresult;

NiStepPosKeyautoloader::NiStepPosKeyautoloader() {
    NiStepPosKeyautoloaderresult = NiStepPosKey::RegisterLoader();
}

float NiStepPosKey::ComputeMaxCurvature(NiAnimationKey *__formal, unsigned int __formal_) {
    return 0.0f;
}
