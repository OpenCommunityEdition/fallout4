#include "gamebryo/corelibs/nianimation/nieulerrotkey.h"
#include "gamebryo/corelibs/nianimation/nieulerrotkey.local.h"

extern int NiEulerRotKeyautoloaderresult;

NiEulerRotKeyautoloader::NiEulerRotKeyautoloader() {
    NiEulerRotKeyautoloaderresult = NiEulerRotKey::RegisterLoader();
}
