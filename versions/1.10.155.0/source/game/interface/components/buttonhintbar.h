#pragma once
#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "scaleform/gfx/gfx_player.h"

class ButtonHintBar : public BSGFxShaderFXTarget {
public:
    ButtonHintBar(const Scaleform::GFx::Value &arFlashObject, const char *pMemberName);
    ButtonHintBar(const Scaleform::GFx::Value &arFlashObject);
    const Scaleform::GFx::Value &QSourceButtons() const { return SourceButtons; }
    void SetIsTopButtonBar(bool abIsTopButtonBar);
    bool QIsTopButtonBar() const { return bIsTopButtonBar; }
private:
    void Redirect_SetButtonHintData(const Scaleform::GFx::FunctionHandler::Params &arParams);
    Scaleform::GFx::Value SourceButtons;
    bool bRedirectToButtonBarMenu;
    bool bIsTopButtonBar;
};
