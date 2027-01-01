#include "gamebryo/corelibs/nianimation/nisteprotkey.h"
#include "gamebryo/corelibs/nianimation/nisteprotkey.local.h"

extern int NiStepRotKeyautoloaderresult;

NiStepRotKeyautoloader::NiStepRotKeyautoloader() {
    NiStepRotKeyautoloaderresult = NiStepRotKey::RegisterLoader();
}
