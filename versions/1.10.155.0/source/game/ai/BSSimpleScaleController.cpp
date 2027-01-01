#include "game/ai/bssimplescalecontroller.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"

BSSimpleScaleController::~BSSimpleScaleController() {}

void BSSimpleScaleController::CopyMembers(BSSimpleScaleController *pkDest, NiCloningProcess &kCloning) {
    pkDest->fStartScale = fStartScale;
    pkDest->fEndScale = fEndScale;
    NiTimeController::CopyMembers(pkDest, kCloning);
}
