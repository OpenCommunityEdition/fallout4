#pragma once
#include "bsmain/setting.h"
#include "bssystem/bsfixedstring.h"
#include "game/debug/overlay/basicoverlay.h"
#include "game/debug/overlay/xdpagesetting.h"

class IBSTextWidget;

class HavokStepOverlay : public BasicOverlay {
public:
    HavokStepOverlay();
    virtual ~HavokStepOverlay();
    static HavokStepOverlay *QInstance();
    static const BSFixedString NameS;
    static SettingT<DPageSettingCollection> iStartPosX;
    static SettingT<DPageSettingCollection> iStartPosY;
    virtual void Update();
protected:
    static BasicOverlay::CInfo CreateInfo;
    static const unsigned int uiREGWIDTH;
    static const unsigned int uiREGHEIGHT;
    static const unsigned int uiLEFTX;
    virtual void DoSetPosition();
    static HavokStepOverlay *pInstance;
    IBSTextWidget *pFrameDeltaText;
    IBSTextWidget *pStepTimeText;
    IBSTextWidget *pNumPhysicsStepsText;
    IBSTextWidget *pNumClothStepsText;
};
