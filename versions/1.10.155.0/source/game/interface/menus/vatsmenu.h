#pragma once
#include <memory>
#include "bscore/bstevent.h"
#include "game/gameenums.h"
#include "game/interface/menus/gamemenubase.h"

class ButtonEvent;
class CursorMoveEvent;
class InputEvent;
class MenuOpenCloseEvent;
class ThumbstickEvent;
class UIMessage;
template <class T> class BSTEventSource;
namespace VATSMenuPrivate { class VatsMenuObj; }

class VATSMenu : public GameMenuBase, public BSTEventSink<MenuOpenCloseEvent> {
public:
    VATSMenu(const UIMessage &);
    virtual ~VATSMenu();
    static void HandleMenuButton(const ButtonEvent & arButtonEvent);
    virtual bool ShouldHandleEvent(const InputEvent * apEvent);
    virtual void HandleEvent(const ThumbstickEvent * apEvent);
    virtual void HandleEvent(const CursorMoveEvent * apEvent);
    virtual void HandleEvent(const ButtonEvent * apEvent);
    virtual BSEventNotifyControl ProcessEvent(const MenuOpenCloseEvent &, BSTEventSource<MenuOpenCloseEvent> *);
protected:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage & arMessage);
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);
    virtual void PreDisplay();
    static void OpenMenu();
    std::unique_ptr<VATSMenuPrivate::VatsMenuObj, std::default_delete<VATSMenuPrivate::VatsMenuObj> > pVatsMenuObj;  // 0xe8
};
