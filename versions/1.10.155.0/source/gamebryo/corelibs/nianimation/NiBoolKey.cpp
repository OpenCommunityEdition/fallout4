#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/niboolkey.h"
#include "gamebryo/corelibs/nianimation/niboolkey.local.h"
#include "gamebryo/corelibs/nimain/nistream.h"

extern int NiBoolKeyautoloaderresult;

NiBoolKeyautoloader::NiBoolKeyautoloader() {
    NiBoolKeyautoloaderresult = NiBoolKey::RegisterLoader();
}

NiAnimationKey * NiBoolKey::CreateFromStream(NiStream &__formal, unsigned int __formal_) {
    return 0;
}

void NiBoolKey::SaveToStream(NiStream &stream, NiAnimationKey *pkKeys, unsigned int uiNumKeys) {
}
