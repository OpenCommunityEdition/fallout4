#pragma once
#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "scaleform/gfx/gfx_player.h"

class ButtonHintBar : public BSGFxShaderFXTarget {
public:
    ButtonHintBar(const Scaleform::GFx::Value & arFlashObject, const char * pMemberName);
    ButtonHintBar(const Scaleform::GFx::Value & arFlashObject);
    const Scaleform::GFx::Value & QSourceButtons() const;
    void SetIsTopButtonBar(bool abIsTopButtonBar);
    bool QIsTopButtonBar() const;
private:
    void Redirect_SetButtonHintData(const Scaleform::GFx::FunctionHandler::Params & arParams);
    Scaleform::GFx::Value SourceButtons;  // 0xb0
    bool bRedirectToButtonBarMenu;  // 0xd0
    bool bIsTopButtonBar;  // 0xd1
};
