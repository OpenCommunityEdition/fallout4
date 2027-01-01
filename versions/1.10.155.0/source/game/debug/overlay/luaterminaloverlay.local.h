#pragma once
#include "bsmain/setting.h"
#include "bssystem/bsfixedstring.h"
#include "game/debug/overlay/basicoverlay.h"
#include "game/debug/overlay/xdpagesetting.h"

class IBSTextWidget;
class IDEvent;

class LuaTerminalOverlay : public BasicOverlay {
public:
    LuaTerminalOverlay();
    virtual ~LuaTerminalOverlay();
    static const BSFixedString NameS;
    static SettingT<DPageSettingCollection> iStartPosX;
    static SettingT<DPageSettingCollection> iStartPosY;
    static BasicOverlay::CInfo CreateInfo;
protected:
    static const unsigned int uiLEFTX;
    virtual void Update();
    virtual void ProcessInput(char aChar);
    virtual void ProcessInput(const BSFixedString &arEvent);
    virtual void ProcessInput(const IDEvent &arEvent);
    virtual void DoSetPosition();
    virtual void ShowHide();
    virtual void SetUserData(void *apData);
    void SetText(const char *apText);
    IBSTextWidget *pTermText;
    bool bFirstShown;
};
