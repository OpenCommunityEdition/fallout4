#include "bscore/bsassert.h"
#include "bsmenu/components/bsgfxfunctionhandler.h"
#include "bssystem/bsfixedstring.h"
#include "scaleform/gfx/gfx_player.h"
#include "scaleform/kernel/sf_refcount.h"

#undef BS_FILE
#define BS_FILE "Components\\BSGFxFunctionHandler.cpp"

BSGFxFunctionHandler::BSGFxFunctionHandler() : pOwner(0) {
    BSASSERT(31, RefCount == 1, "RefCount == 1");
}

BSGFxFunctionHandler::~BSGFxFunctionHandler() {}

void BSGFxFunctionHandler::ClearFunctionHandler() {
    FlashTarget.SetMember(FuncName.QString(), OriginalFunctionDefinition);
    pOwner = 0;
    FlashTarget.SetUndefined();
    OriginalFunctionDefinition.SetUndefined();
}

void BSGFxFunctionHandler::Call(const Scaleform::GFx::FunctionHandler::Params &params) {
    if (pOwner)
        pOwner->CallFlashFunction(params);
}

BSGFxFunctionBase::~BSGFxFunctionBase() {
    pHandler->ClearFunctionHandler();
}
