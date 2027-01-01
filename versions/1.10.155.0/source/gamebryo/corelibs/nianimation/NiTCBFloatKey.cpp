#include "gamebryo/corelibs/nianimation/nitcbfloatkey.h"
#include "gamebryo/corelibs/nianimation/nitcbfloatkey.local.h"

extern int NiTCBFloatKeyautoloaderresult;

NiTCBFloatKeyautoloader::NiTCBFloatKeyautoloader() {
    NiTCBFloatKeyautoloaderresult = NiTCBFloatKey::RegisterLoader();
}
