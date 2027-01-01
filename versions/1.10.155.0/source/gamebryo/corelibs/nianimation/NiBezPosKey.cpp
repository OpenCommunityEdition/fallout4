#include "gamebryo/corelibs/nianimation/nibezposkey.h"
#include "gamebryo/corelibs/nianimation/nibezposkey.local.h"

extern int NiBezPosKeyautoloaderresult;

NiBezPosKeyautoloader::NiBezPosKeyautoloader() {
    NiBezPosKeyautoloaderresult = NiBezPosKey::RegisterLoader();
}
