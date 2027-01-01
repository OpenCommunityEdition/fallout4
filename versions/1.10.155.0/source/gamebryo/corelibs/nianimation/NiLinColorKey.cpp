#include "gamebryo/corelibs/nianimation/nilincolorkey.h"
#include "gamebryo/corelibs/nianimation/nilincolorkey.local.h"

extern int NiLinColorKeyautoloaderresult;

NiLinColorKeyautoloader::NiLinColorKeyautoloader() {
    NiLinColorKeyautoloaderresult = NiLinColorKey::RegisterLoader();
}
