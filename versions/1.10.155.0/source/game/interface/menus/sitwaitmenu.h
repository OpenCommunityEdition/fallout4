#pragma once
#include "bscore/bstarray.h"
#include "game/gameenums.h"
#include "game/interface/menus/gamemenubase.h"
#include "scaleform/gfx/gfx_player.h"

class BSFixedString;
class BSTArrayHeapAllocator;
class TESObjectREFR;
class UIMessage;
template <class T, class U> class BSPointerHandle;
template <int T, int U> class BSUntypedPointerHandle;

class SitWaitMenu : public GameMenuBase {
public:
    SitWaitMenu(const UIMessage &);
    virtual ~SitWaitMenu();
    virtual void OnMenuStackChanged(const BSFixedString & arTopMenuName, bool abPassesTopMenuTest);
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage & arMessage);
    virtual void MapCodeObjectFunctions();
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params & params);
    static void OnEnterFurniture(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahFurniture);
    static void OnExitFurniture();
private:
    void UpdateSitWaitVisibility();
    void UpdateSitWaitVisibilityAndInputContext();
protected:
    static BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hFurnitureRef;
private:
    BSTArray<BSFixedString, BSTArrayHeapAllocator> OverridingMenusA;  // 0xe0
};
