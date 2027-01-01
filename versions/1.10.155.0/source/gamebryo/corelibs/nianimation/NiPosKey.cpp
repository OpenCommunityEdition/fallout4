#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/niposkey.h"
#include "gamebryo/corelibs/nianimation/niposkey.local.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nistream.h"

extern int NiPosKeyautoloaderresult;

NiPosKeyautoloader::NiPosKeyautoloader() {
    NiPosKeyautoloaderresult = NiPosKey::RegisterLoader();
}

void NiPosKey::SetDefault(const NiPoint3 &kDefault) {
    ms_kDefault = kDefault;
}

NiAnimationKey *NiPosKey::CreateFromStream(NiStream &, unsigned int) {
    return 0;
}

void NiPosKey::SaveToStream(NiStream &stream, NiAnimationKey *pkKeys, unsigned int uiNumKeys) {
}
