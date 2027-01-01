#include "gamebryo/corelibs/nianimation/nistepboolkey.h"
#include "gamebryo/corelibs/nianimation/nistepboolkey.local.h"

extern int NiStepBoolKeyautoloaderresult;

NiStepBoolKeyautoloader::NiStepBoolKeyautoloader() {
    NiStepBoolKeyautoloaderresult = NiStepBoolKey::RegisterLoader();
}
