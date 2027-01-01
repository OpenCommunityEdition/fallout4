#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/nicolorkey.h"
#include "gamebryo/corelibs/nianimation/nicolorkey.local.h"
#include "gamebryo/corelibs/nimain/nistream.h"

extern int NiColorKeyautoloaderresult;

NiColorKeyautoloader::NiColorKeyautoloader() {
    NiColorKeyautoloaderresult = NiColorKey::RegisterLoader();
}

NiAnimationKey *NiColorKey::CreateFromStream(NiStream &, unsigned int) {
    return 0;
}

void NiColorKey::SaveToStream(NiStream &stream, NiAnimationKey *pkKeys, unsigned int uiNumKeys) {
}
