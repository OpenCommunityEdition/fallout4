#pragma once
#include "bscore/bscoremessage.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstpoint2.h"
#include "bsmain/setting.h"
#include "bsmenu/ibsbuttonbar.h"
#include "bssystem/bsfixedstring.h"
#include "game/debug/overlay/basicoverlay.h"
#include "game/debug/overlay/xdpagesetting.h"

class IBSTextWidget;
class ListBox;

namespace WarningsHandler {

class WarningsSink : public BSTEventSink<BSCoreMessage::Event> {
    virtual BSEventNotifyControl ProcessEvent(const BSCoreMessage::Event &arEvent, BSTEventSource<BSCoreMessage::Event> *);
};

}  // namespace WarningsHandler

class WarningsOverlay : public BasicOverlay {
public:
    static const BSFixedString NameS;
    WarningsOverlay();
    virtual ~WarningsOverlay();
    static bool QExtraVisible();
    virtual void Update();
    unsigned int GetCurrentPosition();
protected:
    static BasicOverlay::CInfo CreateInfo;
    static const unsigned int uiMAXDISPLAYTEXTURES;
    static const unsigned int uiNUMPAGES;
    static const unsigned int uiREGWIDTH;
    static const unsigned int uiEXPWIDTH;
    static const unsigned int uiREGHEIGHT;
    static const unsigned int uiMINHEIGHT;
    static const unsigned int uiLEFTX;
    static const unsigned int uiPADDING;
    static unsigned int uiColWidthA;
    static const char *pNameA;
    virtual void DoSetPosition();
    virtual void ProcessInput(const BSFixedString &arEvent);
    virtual void ShowHide();
    virtual void CalcDimensions(BSTPoint2<unsigned int> &arSize);
private:
    void SetTotalWarnings(IBSTextWidget *);
    void ToggleExtra();
    void ChangeSelection(int aiPosition);
    static void NameButtonCallback(const IBSButtonBar::PressResult &);
    static void MainButtonCallback(const IBSButtonBar::PressResult &);
    static void ResizeButtonCallback(const IBSButtonBar::PressResult &);
    static void SelectionButtonCallback(const IBSButtonBar::PressResult &arResult);
    static SettingT<DPageSettingCollection> iStartPosX;
    static SettingT<DPageSettingCollection> iStartPosY;
    static SettingT<DPageSettingCollection> bMinimizedINI;
    static SettingT<DPageSettingCollection> bExtraVisible;
protected:
    IBSTextWidget *pTotalWarnings;
    ListBox *pWarningList;
    IBSTextWidget *pTotalWarningsLabel;
    IBSTextWidget *pWarningLine;
    IBSButtonBar *pResizeBar;
    IBSButtonBar *pSelectionBar;
    BSTArray<IBSButtonBar::ButtonDefinition> ResizeButtons;
    BSTArray<IBSButtonBar::ButtonDefinition> SelectionButtons;
};
