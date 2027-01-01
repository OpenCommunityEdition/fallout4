#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/nifloatkey.h"
#include "gamebryo/corelibs/nianimation/nifloatkey.local.h"
#include "gamebryo/corelibs/nimain/nistream.h"

extern int NiFloatKeyautoloaderresult;

NiFloatKeyautoloader::NiFloatKeyautoloader() {
    NiFloatKeyautoloaderresult = NiFloatKey::RegisterLoader();
}

void NiFloatKey::Interpolate(float, const NiAnimationKey *, const NiAnimationKey *, void *) {
}

void NiFloatKey::SetDefault(float fDefault) {
    ms_fDefault = fDefault;
}

NiAnimationKey *NiFloatKey::CreateFromStream(NiStream &, unsigned int) {
    return 0;
}

void NiFloatKey::SaveToStream(NiStream &stream, NiAnimationKey *pkKeys, unsigned int uiNumKeys) {
}
