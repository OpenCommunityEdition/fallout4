#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "game/interface/components/buttonhintbar.h"
#include "scaleform/gfx/gfx_player.h"

namespace nsButtonBarMenu { void SetButtonHintData(const ButtonHintBar &); }
namespace nsButtonBarMenu { void HideButtons(const ButtonHintBar &); }

ButtonHintBar::ButtonHintBar(const Scaleform::GFx::Value &arFlashObject) : BSGFxShaderFXTarget(arFlashObject),
                             bRedirectToButtonBarMenu(false), bIsTopButtonBar(false) {}

void ButtonHintBar::Redirect_SetButtonHintData(const Scaleform::GFx::FunctionHandler::Params &arParams) {
    SourceButtons = *arParams.pArgs;
    if (bIsTopButtonBar)
        nsButtonBarMenu::SetButtonHintData(*this);
    else
        nsButtonBarMenu::HideButtons(*this);
}

void ButtonHintBar::SetIsTopButtonBar(bool abIsTopButtonBar) {
    bIsTopButtonBar = abIsTopButtonBar;
    if (bRedirectToButtonBarMenu) {
        if (abIsTopButtonBar)
            nsButtonBarMenu::SetButtonHintData(*this);
        else
            nsButtonBarMenu::HideButtons(*this);
    }
}
