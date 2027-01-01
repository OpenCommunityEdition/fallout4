#include "bsshader/bsnialphapropertytestrefcontroller.h"
#include "gamebryo/corelibs/nianimation/nifloatinterpcontroller.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"

void BSNiAlphaPropertyTestRefController::CopyMembers(BSNiAlphaPropertyTestRefController *apDest, NiCloningProcess &arCloning) {
    NiFloatInterpController::CopyMembers(apDest, arCloning);
}
