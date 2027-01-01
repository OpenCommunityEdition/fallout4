#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bsmain/setting.h"
#include "bsmenu/ibsbuttonbar.h"
#include "bssystem/bsfixedstring.h"
#include "game/debug/overlay/basicoverlay.h"
#include "game/debug/overlay/xdpagesetting.h"

class BShkbAnimationGraph;
class IBSTextWidget;

class AnimationOverlay : public BasicOverlay {
public:
    AnimationOverlay();
    virtual ~AnimationOverlay();
    virtual void Update();
    static const BSFixedString NameS;
    static SettingT<DPageSettingCollection> iStartPosX;
    static SettingT<DPageSettingCollection> iStartPosY;
    static SettingT<DPageSettingCollection> bMinimizedINI;
    virtual void DoSetPosition();
    static void ButtonPressCallback(const IBSButtonBar::PressResult &);
protected:
    static BasicOverlay::CInfo CreateInfo;
    static const unsigned int uiREGWIDTH;
    static const unsigned int uiREGHEIGHT;
    static const unsigned int uiLEFTX;
    virtual void ShowHide();
public:
    BSTArray<BSFixedString> AnimEventsA;
    BSTArray<BSFixedString> AnimGlobalEventsA;
    bool bShowGlobals;
    BSFixedString sShowGlobalsLabel;
    BSFixedString sHideGlobalsLabel;
protected:
    IBSButtonBar *pButtons;
    IBSTextWidget *pText;
    BSTArray<IBSButtonBar::ButtonDefinition> ButtonDefinitions;
};

namespace {

struct GetActiveEventListFunctor {
private:
    GetActiveEventListFunctor(const GetActiveEventListFunctor &);
public:
    GetActiveEventListFunctor(BSTArray<BSFixedString> &arActiveEventA, BSTArray<BSFixedString> &arActiveGlobalEventA, bool abShowGlobals);
    BSContainer::ForEachResult operator()(BShkbAnimationGraph &arhkbGraph);
private:
    GetActiveEventListFunctor &operator=(const GetActiveEventListFunctor &);
    BSTArray<BSFixedString> &rActiveEventA;
    BSTArray<BSFixedString> &rActiveGlobalEventA;
    bool bShowGlobals;
};

}  // namespace
