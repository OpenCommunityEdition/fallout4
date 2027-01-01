#include "bsmenu/components/bsgfxfunctionhandler.h"
#include "scaleform/gfx/gfx_player.h"
#include "scaleform/kernel/sf_refcount.h"

BSGFxFunctionHandler::BSGFxFunctionHandler() : pOwner(0) {}

void BSGFxFunctionHandler::Call(const Scaleform::GFx::FunctionHandler::Params &params) {
    if (pOwner)
        pOwner->CallFlashFunction(params);
}
