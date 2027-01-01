#pragma once
#include "bscore/bstevent.h"
#include "game/gameenums.h"
#include "game/interface/menus/gamemenubase.h"
#include "game/interface/menus/pipboyinventorymenu.h"
#include "game/interface/menus/pipboylogmenu.h"
#include "game/interface/menus/pipboymapmenu.h"
#include "game/interface/menus/pipboyperksmenu.h"
#include "game/interface/menus/pipboyplayerinfomenu.h"
#include "game/interface/menus/pipboyquestmenu.h"
#include "game/interface/menus/pipboyradiomenu.h"
#include "game/interface/menus/pipboyspecialmenu.h"
#include "game/interface/menus/pipboystatsmenu.h"
#include "game/interface/menus/pipboyworkshopmenu.h"
#include "scaleform/gfx/gfx_player.h"

class BSFixedString;
class ButtonEvent;
class InputEvent;
class MenuOpenCloseEvent;
class MouseMoveEvent;
class ThumbstickEvent;
class UIMessage;
struct IdleInputEvent;
template <class T> class BSTEventSource;

class PipboyMenu : public GameMenuBase, public BSTEventSink<MenuOpenCloseEvent>, public BSTEventSink<IdleInputEvent> {
public:
    PipboyMenu(const UIMessage &);
    virtual ~PipboyMenu();
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage & arMessage);
    virtual void PreDisplay();
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);
    virtual bool CanAdvanceMovie(bool abPauseMenuShowing) const;
    virtual void MapCodeObjectFunctions();
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params & params);
    void RefreshMapMarkers(const unsigned int aMarkerID);
    virtual bool ShouldHandleEvent(const InputEvent *);
    virtual void HandleEvent(const MouseMoveEvent * apEvent);
    virtual void HandleEvent(const ThumbstickEvent * apEvent);
    virtual void HandleEvent(const ButtonEvent * apEvent);
    virtual bool OnButtonEventRelease(const BSFixedString & arEventName);
    virtual BSEventNotifyControl ProcessEvent(const MenuOpenCloseEvent &, BSTEventSource<MenuOpenCloseEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const IdleInputEvent &, BSTEventSource<IdleInputEvent> *);
    static void UpdateStoredPipboyPage(const BSFixedString & arEventName);
private:
    void RefreshCursor();
    void DisableInput();
    void EnableInput();
    bool QInputDisabled() const;
    bool ShouldProcessInput() const;
    void UpdatePipboyData();
    void OnLeavePage(unsigned int aPage);
    void OnEnterPage(unsigned int aPage);
    void DoInitAnimation();
    void SetMapTab(bool aWorldMap);
    void RemoveAllDataListeners();
    void UpdateSitWaitVisibility();
    void SetShowingModalMessage(bool abShow);
    Scaleform::GFx::Value DataObj;  // 0xf0
    PipboyStatsMenu StatsMenuObj;  // 0x110
    PipboySpecialMenu SpecialMenuObj;  // 0x130
    PipboyPerksMenu PerksMenuObj;  // 0x148
    PipboyInventoryMenu InventoryMenuObj;  // 0x160
    PipboyQuestMenu QuestMenuObj;  // 0x178
    PipboyWorkshopMenu WorkshopMenuObj;  // 0x190
    PipboyLogMenu LogMenuObj;  // 0x1a8
    PipboyMapMenu MapMenuObj;  // 0x1c0
    PipboyRadioMenu RadioMenuObj;  // 0x220
    PipboyPlayerInfoMenu PlayerInfoMenuObj;  // 0x240
    unsigned char DisableInputCounter;  // 0x258
    bool PipboyCursorEnabled;  // 0x259
    bool ShowingModalMessage;  // 0x25a
    bool bPipboyHiddenByAnotherMenu;  // 0x25b
    bool PerformFastTravelCheck;  // 0x25c
};
