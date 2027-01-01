#pragma once
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstvalueevent.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/gameenums.h"
#include "game/interface/countdowntimer.h"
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
    unsigned int GetDurationMS() const;
private:
    IPromptMenuRequest & operator=(const IPromptMenuRequest &);
public:
    BSFixedString strPromptInput;  // 0x10
    BSFixedStringCS strPromptMessage;  // 0x18
    float MessageDurationSecs;  // 0x20
    bool bUseHeldInput;  // 0x24
};

class PromptMenu : public GameMenuBase, public BSTEventSink<MenuOpenCloseEvent> {
public:
    PromptMenu(const UIMessage &);
    virtual ~PromptMenu();
private:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage & arMessage);
    void AcquireRequestObject(UIMessage & arMessage);
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);
    virtual void MapCodeObjectFunctions();
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params & params);
    virtual bool ShouldHandleEvent(const InputEvent * apEvent);
    virtual void HandleEvent(const ButtonEvent * apEvent);
    void UpdateVisibility();
    virtual BSEventNotifyControl ProcessEvent(const MenuOpenCloseEvent &, BSTEventSource<MenuOpenCloseEvent> *);
    BSTArray<BSFixedString, BSTArrayHeapAllocator> OverridingMenusA;  // 0xe8
    BSTSmartPointer<IPromptMenuRequest, BSTSmartPointerIntrusiveRefCount> spRequestObj;  // 0x100
    ManualCountdownTimer DisplayTimer;  // 0x108
    BSTValueEventSink<SaveLoadMessageStringEvent> SaveLoadMessage;  // 0x118
};
