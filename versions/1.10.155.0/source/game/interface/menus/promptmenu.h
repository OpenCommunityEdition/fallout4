#pragma once
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstvalueevent.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/gameenums.h"
#include "game/interface/countdowntimer.h"
#include "game/interface/hud/hudevents.h"
#include "game/interface/menus/gamemenubase.h"
#include "scaleform/gfx/gfx_player.h"

class BSFixedString;
class BSTArrayHeapAllocator;
class ButtonEvent;
class IPromptMenuRequest;
class InputEvent;
class MenuOpenCloseEvent;
class SaveLoadMessageStringEvent;
class UIMessage;
template <class T> class BSTEventSource;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class IPromptMenuRequest : public BSIntrusiveRefCounted {
public:
    virtual ~IPromptMenuRequest();
    virtual void onPromptPressed() = 0;
    virtual bool Continue();
private:
    IPromptMenuRequest(const IPromptMenuRequest &);
public:
    IPromptMenuRequest();
    unsigned int GetDurationMS() const { return static_cast<unsigned int>(MessageDurationSecs *1000.0f); }
private:
    IPromptMenuRequest &operator=(const IPromptMenuRequest &);
public:
    BSFixedString strPromptInput;
    BSFixedStringCS strPromptMessage;
    float MessageDurationSecs;
    bool bUseHeldInput;
};

class PromptMenu : public GameMenuBase, public BSTEventSink<MenuOpenCloseEvent> {
public:
    PromptMenu(const UIMessage &);
    virtual ~PromptMenu();
private:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage &arMessage);
    void AcquireRequestObject(UIMessage &arMessage);
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);
    virtual void MapCodeObjectFunctions();
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params &params);
    virtual bool ShouldHandleEvent(const InputEvent *apEvent);
    virtual void HandleEvent(const ButtonEvent *apEvent);
    void UpdateVisibility();
    virtual BSEventNotifyControl ProcessEvent(const MenuOpenCloseEvent &, BSTEventSource<MenuOpenCloseEvent> *);
    BSTArray<BSFixedString, BSTArrayHeapAllocator> OverridingMenusA;
    BSTSmartPointer<IPromptMenuRequest, BSTSmartPointerIntrusiveRefCount> spRequestObj;
    ManualCountdownTimer DisplayTimer;
    BSTValueEventSink<SaveLoadMessageStringEvent> SaveLoadMessage;
};
