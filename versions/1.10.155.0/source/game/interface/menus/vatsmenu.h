#pragma once
#include <memory>
#include "bscore/bstevent.h"
#include "game/gameenums.h"
#include "game/interface/menus/gamemenubase.h"
#ifdef BETAVERSION
class IDebugText;
#endif

class ButtonEvent;
class CursorMoveEvent;
class InputEvent;
class MenuOpenCloseEvent;
class ThumbstickEvent;
class UIMessage;
template <class T> class BSTEventSource;
namespace VATSMenuPrivate { class VatsMenuObj; }

namespace VATSMenuPrivate { extern char VATSMenuName[]; }

class VATSMenu : public GameMenuBase, public BSTEventSink<MenuOpenCloseEvent> {
public:
    VATSMenu(const UIMessage &);
    virtual ~VATSMenu();
    static void HandleMenuButton(const ButtonEvent &arButtonEvent);
    virtual bool ShouldHandleEvent(const InputEvent *apEvent);
    virtual void HandleEvent(const ThumbstickEvent *apEvent);
    virtual void HandleEvent(const CursorMoveEvent *apEvent);
    virtual void HandleEvent(const ButtonEvent *apEvent);
    virtual BSEventNotifyControl ProcessEvent(const MenuOpenCloseEvent &, BSTEventSource<MenuOpenCloseEvent> *);
protected:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage &arMessage);
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);
    virtual void PreDisplay();
#ifdef BETAVERSION
    virtual void DisplayDebugText(IDebugText &arDebugText);
#endif
    static void OpenMenu();
    std::unique_ptr<VATSMenuPrivate::VatsMenuObj> pVatsMenuObj;
};
