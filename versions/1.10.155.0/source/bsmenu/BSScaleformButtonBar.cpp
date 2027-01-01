#include "bscore/bstarray.h"
#include "bsmenu/bsguiwidget.h"
#include "bsmenu/bsscaleformbuttonbar.h"
#include "bsmenu/ibsbuttonbar.h"
#include "bsmenu/swftocodefunctionhandler.h"
#include "scaleform/gfx/gfx_player.h"
#include "scaleform/kernel/sf_refcount.h"

BSScaleformButtonBar::GFx_FunctionHandler::GFx_FunctionHandler(IBSButtonBar &arButtonBar) : pButtonBar(&arButtonBar),
                                                               CallbackEnabled(false), HandlerRegistered(false) {}

BSScaleformButtonBar::GFx_FunctionHandler::~GFx_FunctionHandler() {}

void BSScaleformButtonBar::GFx_FunctionHandler::MapCodeObjectFunctions() {
    MapCodeMethodToASFunction("onButtonPress", 0);
}

void BSScaleformButtonBar::OnButtonBarCallback(const Scaleform::GFx::FunctionHandler::Params &arParams) {
    if (pfButtonPressed && arParams.ArgCount >= 2) {
        IBSButtonBar::PressResult kPressResult(QOverlay(), this, arParams.pArgs->GetInt(),
            static_cast<unsigned int>(static_cast<__int64>(arParams.pArgs[1].GetNumber())));
        pfButtonPressed(kPressResult);
    }
}

void BSScaleformButtonBar::SetPressCallback(void (*apfCallback)(const IBSButtonBar::PressResult &)) {
    pfButtonPressed = apfCallback;
}

void BSScaleformButtonBar::SetupButtons(const BSTArray<IBSButtonBar::ButtonDefinition, BSTArrayHeapAllocator> &arButtons) {
    arButtons.CopyTo(Buttons);
    ShowButtons();
}
