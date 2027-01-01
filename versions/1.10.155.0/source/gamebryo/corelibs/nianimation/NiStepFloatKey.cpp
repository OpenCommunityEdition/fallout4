#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/nistepfloatkey.h"
#include "gamebryo/corelibs/nianimation/nistepfloatkey.local.h"

extern int NiStepFloatKeyautoloaderresult;

NiStepFloatKeyautoloader::NiStepFloatKeyautoloader() {
    NiStepFloatKeyautoloaderresult = NiStepFloatKey::RegisterLoader();
}

void NiStepFloatKey::FillDerivedVals(NiAnimationKey *__formal, unsigned int __formal_, unsigned char __formal__) {
}
