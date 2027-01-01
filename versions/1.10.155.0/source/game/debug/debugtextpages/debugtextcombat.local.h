#pragma once
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"
#include "bsmenu/ibsbuttonbar.h"
#include "bsmenu/ui.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/aitimer.h"
#include "game/debug/overlay/basicoverlay.h"

class Actor;
class CombatGroup;
class IBSGraphWidget;
class IBSTextWidget;

enum SUB_PAGES_COMBAT {
    SUB_PAGE_COMBAT_TARGET,
    SUB_PAGE_COMBAT_CONTROLLER,
    SUB_PAGE_COMBAT_INVENTORY,
    SUB_PAGE_COMBAT_BEHAVIOR,
    SUB_PAGE_COMBAT_OVERLAY,
    SUB_PAGE_COMBAT_OVERLAY2,
    SUB_PAGE_COMBAT_GROUPS,
    SUB_PAGE_COMBAT_GROUP,
    SUB_PAGE_COMBAT_GROUP2,
    SUB_PAGE_OPPONENTS,
    SUB_PAGE_SPECTATORS,
    SUB_PAGE_COMBAT_COUNT,
};

class CombatOverlayManager : public BSTSingletonImplicit<CombatOverlayManager>, public BSTEventSink<DebugOverlayUpdateEvent> {
public:
    CombatOverlayManager();
    void ShowOverlays(unsigned int);
    void RemoveOverlays();
    void Update();
    bool CheckDoubleClick(unsigned int auiClickedValue);
    virtual BSEventNotifyControl ProcessEvent(const DebugOverlayUpdateEvent &, BSTEventSource<DebugOverlayUpdateEvent> *);
protected:
    unsigned int uiOverlayPage;
    unsigned int uiLastClickValue;
    unsigned __int64 uiLastClickTime;
};

class PlayerCombatantFunctor {
public:
    PlayerCombatantFunctor();
    void operator()(Actor *);
    bool operator()(CombatGroup *apCombatGroup);
    unsigned int uiSearchingCombatantCount;
    unsigned int uiTotalCombatantCount;
};

class CombatPathingOverlay : public BasicOverlay {
public:
    CombatPathingOverlay();
protected:
    virtual void Update();
    virtual void ShowHide();
    static void ButtonCallback(const IBSButtonBar::PressResult &arResult);
    static void SecondaryButtonCallback(const IBSButtonBar::PressResult &arResult);
    BSTArray<BSString> ButtonTextArray;
    BSTArray<BSString> SecondaryButtonTextArray;
    IBSTextWidget *pText;
    IBSButtonBar *pButtons;
    IBSButtonBar *pSecondaryButtons;
};

class CombatCoverSearchOverlay : public BasicOverlay {
public:
    CombatCoverSearchOverlay();
protected:
    virtual void Update();
    virtual void ShowHide();
    static void ButtonCallback(const IBSButtonBar::PressResult &arResult);
    static void SecondaryButtonCallback(const IBSButtonBar::PressResult &arResult);
    BSTArray<BSString> ButtonTextArray;
    BSTArray<BSString> SecondaryButtonTextArray;
    IBSTextWidget *pText;
    IBSButtonBar *pButtons;
    IBSButtonBar *pSecondaryButtons;
};

class CombatCoveredPathOverlay : public BasicOverlay {
public:
    CombatCoveredPathOverlay();
protected:
    virtual void Update();
    virtual void ShowHide();
    static void ButtonCallback(const IBSButtonBar::PressResult &arResult);
    static void SecondaryButtonCallback(const IBSButtonBar::PressResult &arResult);
    static void TertiaryButtonCallback(const IBSButtonBar::PressResult &arResult);
    BSTArray<BSString> ButtonTextArray;
    BSTArray<BSString> SecondaryButtonTextArray;
    BSTArray<BSString> TertiaryButtonTextArray;
    IBSTextWidget *pText;
    IBSButtonBar *pButtons;
    IBSButtonBar *pSecondaryButtons;
    IBSButtonBar *pTertiaryButtons;
};

class CombatMeleeOverlay : public BasicOverlay {
public:
    CombatMeleeOverlay();
protected:
    virtual void Update();
    virtual void ShowHide();
    static void ButtonCallback(const IBSButtonBar::PressResult &arResult);
    static void SecondaryButtonCallback(const IBSButtonBar::PressResult &arResult);
    BSTArray<BSString> ButtonTextArray;
    BSTArray<BSString> SecondaryButtonTextArray;
    IBSTextWidget *pText;
    IBSButtonBar *pButtons;
    IBSButtonBar *pSecondaryButtons;
};

class CombatProjectileOverlay : public BasicOverlay {
public:
    CombatProjectileOverlay();
protected:
    virtual void Update();
    virtual void ShowHide();
    static void ButtonCallback(const IBSButtonBar::PressResult &arResult);
    static void SecondaryButtonCallback(const IBSButtonBar::PressResult &arResult);
    BSTArray<BSString> ButtonTextArray;
    BSTArray<BSString> SecondaryButtonTextArray;
    IBSTextWidget *pText;
    IBSTextWidget *pAccuracyText;
    IBSButtonBar *pButtons;
    IBSButtonBar *pSecondaryButtons;
    IBSGraphWidget *pGraph;
    BSTArray<float> AccuracyArray;
    AITimeStamp fLastAccuracyTimeStamp;
};

class CombatAcquireSearchOverlay : public BasicOverlay {
public:
    CombatAcquireSearchOverlay();
protected:
    virtual void Update();
    virtual void ShowHide();
    static void ButtonCallback(const IBSButtonBar::PressResult &arResult);
    static void SecondaryButtonCallback(const IBSButtonBar::PressResult &arResult);
    BSTArray<BSString> ButtonTextArray;
    BSTArray<BSString> SecondaryButtonTextArray;
    IBSTextWidget *pText;
    IBSButtonBar *pButtons;
    IBSButtonBar *pSecondaryButtons;
};

namespace {

struct OverlayData {
    BSFixedString OverlayName;
    const char *pOverlaySearchName;
    unsigned int uiOverlayPage;
};

}  // namespace
