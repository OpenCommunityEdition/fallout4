#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/nilinfloatkey.h"
#include "gamebryo/corelibs/nianimation/nilinfloatkey.local.h"

extern int NiLinFloatKeyautoloaderresult;

NiLinFloatKeyautoloader::NiLinFloatKeyautoloader() {
    NiLinFloatKeyautoloaderresult = NiLinFloatKey::RegisterLoader();
}

void NiLinFloatKey::FillDerivedVals(NiAnimationKey *__formal, unsigned int __formal_, unsigned char __formal__) {
}
