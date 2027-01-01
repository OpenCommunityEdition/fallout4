#include "gamebryo/corelibs/nianimation/nistepcolorkey.h"
#include "gamebryo/corelibs/nianimation/nistepcolorkey.local.h"

extern int NiStepColorKeyautoloaderresult;

NiStepColorKeyautoloader::NiStepColorKeyautoloader() {
    NiStepColorKeyautoloaderresult = NiStepColorKey::RegisterLoader();
}
