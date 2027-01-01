#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/niposkey.h"
#include "gamebryo/corelibs/nianimation/niposkey.local.h"
#include "gamebryo/corelibs/nimain/nistream.h"

extern int NiPosKeyautoloaderresult;

NiPosKeyautoloader::NiPosKeyautoloader() {
    NiPosKeyautoloaderresult = NiPosKey::RegisterLoader();
}

NiAnimationKey * NiPosKey::CreateFromStream(NiStream &__formal, unsigned int __formal_) {
    return 0;
}

void NiPosKey::SaveToStream(NiStream &stream, NiAnimationKey *pkKeys, unsigned int uiNumKeys) {
}
