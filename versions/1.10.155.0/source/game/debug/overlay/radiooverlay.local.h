#pragma once
#include "bscore/bstarray.h"
#include "bsmain/setting.h"
#include "bsmenu/ibsbuttonbar.h"
#include "bsmenu/ibstextwidget.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/debug/overlay/basicoverlay.h"
#include "game/debug/overlay/xdpagesetting.h"

class ListBox;

namespace {

class TabLite : public BSIntrusiveRefCounted {
public:
    virtual ~TabLite();
    virtual void Update() = 0;
    virtual void ShowHide(bool) = 0;
    virtual void NextPrev(bool aNext);
    virtual void HandleButton(unsigned int aButtonVal);
};

class TabGroupLite {
public:
    TabGroupLite();
    void Update();
    void ShowHide(bool aShow);
    void NextPrevPage(bool aNext);
    void HandleTabButton(unsigned int aButtonVal);
    void AddTab(const BSTSmartPointer<TabLite> &arspTab);
    void SetActiveTab(unsigned int aIndex);
private:
    BSTArray<BSTSmartPointer<TabLite> > Tabs;
    unsigned int CurrTab;
};

class TransmittersTab : public TabLite {
public:
    enum TRANS_COLS {
        TC_REF_ID,
        TC_REF_NAME,
        TC_PARENT_SPACE,
        TC_ENABLED,
        TC_FREQ,
        TC_FUZZY_RANGE,
        TC_PLAYER_DIST,
        TC_PLAYER_DETECTED,
        TC_COUNT,
    };
    TransmittersTab(BasicOverlay &);
    virtual ~TransmittersTab();
    virtual void Update();
    virtual void ShowHide(bool aShow);
    virtual void NextPrev(bool aNext);
    virtual void HandleButton(unsigned int aButtonVal);
protected:
    ListBox *pGrid;
    int CurrGridPage;
    TRANS_COLS SortColumn;
    bool SortAscending;
};

class ReceiversTab : public TabLite {
public:
    enum RCVR_COLS {
        RC_REF_ID,
        RC_REF_NAME,
        RC_PARENT_SPACE,
        RC_ENABLED,
        RC_FREQ,
        RC_VOLUME,
        RC_OUTPUT_MODEL,
        RC_COUNT,
    };
    ReceiversTab(BasicOverlay &);
    virtual ~ReceiversTab();
    virtual void Update();
    virtual void ShowHide(bool aShow);
    virtual void NextPrev(bool aNext);
    virtual void HandleButton(unsigned int aButtonVal);
protected:
    ListBox *pGrid;
    int CurrGridPage;
    RCVR_COLS SortColumn;
    bool SortAscending;
};

class RadioOverlay : public BasicOverlay {
public:
    enum MENU_ITEMS {
        MI_TRANSMITTERS,
        MI_RECEIVERS,
        MI_PREV,
        MI_NEXT,
        MI_COUNT,
    };
    static const BSFixedString NameS;
    static SettingT<DPageSettingCollection> iStartPosX;
    static SettingT<DPageSettingCollection> iStartPosY;
    static SettingT<DPageSettingCollection> bMinimizedINI;
    static SettingT<DPageSettingCollection> iActiveTab;
    static void MenuButtonCallback(const IBSButtonBar::PressResult &arResult);
    static void TabGroupButtonCallback(const IBSButtonBar::PressResult &arResult);
private:
    RadioOverlay(const RadioOverlay &);
public:
    RadioOverlay();
    virtual ~RadioOverlay();
    virtual void Update();
protected:
    virtual void ShowHide();
    virtual void DoSetPosition();
    void HandleMenuPress(MENU_ITEMS aItem);
    void HandleTabButtonPress(unsigned int aButtonVal);
private:
    RadioOverlay &operator=(const RadioOverlay &);
protected:
    TabGroupLite TabGroup;
    BSTArray<IBSButtonBar::ButtonDefinition> MenuButtons;
    IBSButtonBar *pMenuBar;
};

struct LBColInfoData {
    LBColInfoData(unsigned int aWidth, const char *apName, IBSTextWidget::TextAlignment aAlign);
    unsigned int Width;
    const char *pName;
    IBSTextWidget::TextAlignment Align;
};

}  // namespace
