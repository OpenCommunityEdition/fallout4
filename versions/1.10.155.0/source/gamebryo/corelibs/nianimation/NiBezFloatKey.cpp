#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/nibezfloatkey.h"
#include "gamebryo/corelibs/nianimation/nibezfloatkey.local.h"

extern int NiBezFloatKeyautoloaderresult;

NiBezFloatKeyautoloader::NiBezFloatKeyautoloader() {
    NiBezFloatKeyautoloaderresult = NiBezFloatKey::RegisterLoader();
}

void NiBezFloatKey::FillDerivedVals(NiAnimationKey *__formal, unsigned int __formal_, unsigned char __formal__) {
}
