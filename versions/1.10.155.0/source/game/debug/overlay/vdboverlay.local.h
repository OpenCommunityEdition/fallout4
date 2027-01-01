#pragma once
#include "bscore/bstarray.h"
#include "bsmain/setting.h"
#include "bsmenu/ibsbuttonbar.h"
#include "bssystem/bsfixedstring.h"
#include "game/debug/overlay/basicoverlay.h"
#include "game/debug/overlay/xdpagesetting.h"

class IBSTextWidget;

class VDBOverlay : public BasicOverlay {
public:
    VDBOverlay();
    virtual ~VDBOverlay();
    virtual void Update();
    virtual void DoSetPosition();
    static void ButtonPressCallback(const IBSButtonBar::PressResult &arPressResult);
    static const BSFixedString NameS;
protected:
    static BasicOverlay::CInfo CreateInfo;
    static SettingT<DPageSettingCollection> iStartPosX;
    static SettingT<DPageSettingCollection> iStartPosY;
    static SettingT<DPageSettingCollection> bMinimizedINI;
    static const unsigned int uiREGWIDTH;
    static const unsigned int uiREGHEIGHT;
    static const unsigned int uiLEFTX;
    virtual void ShowHide();
    IBSButtonBar *pButtons;
    IBSTextWidget *pTextLabel;
    BSTArray<IBSButtonBar::ButtonDefinition> ButtonDefinitions;
};
