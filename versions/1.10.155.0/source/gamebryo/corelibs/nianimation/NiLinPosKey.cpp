#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/nilinposkey.h"
#include "gamebryo/corelibs/nianimation/nilinposkey.local.h"

extern int NiLinPosKeyautoloaderresult;

NiLinPosKeyautoloader::NiLinPosKeyautoloader() {
    NiLinPosKeyautoloaderresult = NiLinPosKey::RegisterLoader();
}

float NiLinPosKey::ComputeMaxCurvature(NiAnimationKey *__formal, unsigned int __formal_) {
    return 0.0f;
}
