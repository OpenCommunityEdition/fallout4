#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/nirotkey.h"
#include "gamebryo/corelibs/nianimation/nirotkey.local.h"
#include "gamebryo/corelibs/nimain/nistream.h"

extern int NiRotKeyautoloaderresult;

NiRotKeyautoloader::NiRotKeyautoloader() {
    NiRotKeyautoloaderresult = NiRotKey::RegisterLoader();
}

NiAnimationKey * NiRotKey::CreateFromStream(NiStream &__formal, unsigned int __formal_) {
    return 0;
}

void NiRotKey::SaveToStream(NiStream &stream, NiAnimationKey *pkKeys, unsigned int uiNumKeys) {
}
