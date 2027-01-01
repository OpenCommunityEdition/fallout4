#include "bsmenu/components/bsgfxfunctionhandler.h"
#include "bsmenu/components/bsgfxobject.h"
#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "bssystem/bsfixedstring.h"
#include "game/interface/components/buttonhintbar.h"
#include "scaleform/gfx/gfx_player.h"

namespace nsButtonBarMenu { void SetButtonHintData(const ButtonHintBar &); }
namespace nsButtonBarMenu { void HideButtons(const ButtonHintBar &); }

ButtonHintBar::ButtonHintBar(const Scaleform::GFx::Value &arFlashObject, const char *pMemberName) : BSGFxShaderFXTarget(arFlashObject,
    pMemberName) {
    bRedirectToButtonBarMenu = GetMemberBool("bRedirectToButtonBarMenu");
    bIsTopButtonBar = false;
    if (bRedirectToButtonBarMenu) {
        AddFunction(*this, &ButtonHintBar::Redirect_SetButtonHintData, BSFixedStringCS("SetButtonHintData"));
        Invoke("onAcquiredByNativeCode", 0);
    }
}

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
