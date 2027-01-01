#include "gamebryo/corelibs/nianimation/nitcbposkey.h"
#include "gamebryo/corelibs/nianimation/nitcbposkey.local.h"

extern int NiTCBPosKeyautoloaderresult;

NiTCBPosKeyautoloader::NiTCBPosKeyautoloader() {
    NiTCBPosKeyautoloaderresult = NiTCBPosKey::RegisterLoader();
}
