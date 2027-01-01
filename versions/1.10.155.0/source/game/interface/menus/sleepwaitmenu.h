#pragma once
#include <memory>
#include "bscore/bstevent.h"
#include "bsmain/bspointerhandle.h"
#include "bssystem/bstsmartpointer.h"
#include "game/gameenums.h"
#include "game/interface/menus/gamemenubase.h"
#include "scaleform/gfx/gfx_player.h"

class BSFixedString;
class BSGFxShaderFXTarget;
class BSInputEnableLayer;
class TESObjectREFR;
class UIMessage;
struct BGSAppPausedEvent;
template <class T> class BSTEventSource;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <int T, int U> class BSUntypedPointerHandle;

namespace HoursPassed {

struct Event {
    Event(bool abSleeping);
    bool bSleeping;  // 0x0
};

}  // namespace HoursPassed

class SleepWaitMenu : public GameMenuBase, public BSTEventSink<BGSAppPausedEvent> {
public:
    SleepWaitMenu(const UIMessage &);
    virtual ~SleepWaitMenu();
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage & arMessage);
    virtual bool OnButtonEventRelease(const BSFixedString & arEventName);
    bool QResting() const;
    virtual void MapCodeObjectFunctions();
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params & params);
    static void ToggleOpenSleepWaitMenu(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahFurnitureRef, bool abSleeping);
    virtual BSEventNotifyControl ProcessEvent(const BGSAppPausedEvent &, BSTEventSource<BGSAppPausedEvent> *);
protected:
    void UpdateCurrentTime();
    void OnButtonPress(unsigned int);
private:
    void OnAccept();
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hFurnitureRef;  // 0xe8
    BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount> spDisableGetUpLayer;  // 0xf0
    std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > pBGRect_mc;  // 0xf8
    float fElapsedRestingSecs;  // 0x100
    bool bSleeping;  // 0x104
    bool bResting;  // 0x105
    bool bPauseUpdate;  // 0x106
};
