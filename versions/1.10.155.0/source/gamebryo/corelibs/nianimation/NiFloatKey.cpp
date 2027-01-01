#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/nifloatkey.h"
#include "gamebryo/corelibs/nianimation/nifloatkey.local.h"
#include "gamebryo/corelibs/nimain/nistream.h"

extern int NiFloatKeyautoloaderresult;

NiFloatKeyautoloader::NiFloatKeyautoloader() {
    NiFloatKeyautoloaderresult = NiFloatKey::RegisterLoader();
}

void NiFloatKey::Interpolate(float __formal, const NiAnimationKey *__formal_, const NiAnimationKey *__formal__, void *__formal___) {
}

NiAnimationKey * NiFloatKey::CreateFromStream(NiStream &__formal, unsigned int __formal_) {
    return 0;
}

void NiFloatKey::SaveToStream(NiStream &stream, NiAnimationKey *pkKeys, unsigned int uiNumKeys) {
}
