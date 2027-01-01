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
    Event(bool abSleeping) : bSleeping(abSleeping) {}
    bool bSleeping;
};

}  // namespace HoursPassed

extern char g_pSleepWaitMenuNameA[];

class SleepWaitMenu : public GameMenuBase, public BSTEventSink<BGSAppPausedEvent> {
public:
    SleepWaitMenu(const UIMessage &);
    virtual ~SleepWaitMenu();
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage &arMessage);
    virtual bool OnButtonEventRelease(const BSFixedString &arEventName);
    bool QResting() const;
    virtual void MapCodeObjectFunctions();
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params &params);
    static void ToggleOpenSleepWaitMenu(BSPointerHandle<TESObjectREFR> ahFurnitureRef, bool abSleeping);
    virtual BSEventNotifyControl ProcessEvent(const BGSAppPausedEvent &, BSTEventSource<BGSAppPausedEvent> *);
protected:
    void UpdateCurrentTime();
    void OnButtonPress(unsigned int);
private:
    void OnAccept();
    BSPointerHandle<TESObjectREFR> hFurnitureRef;
    BSTSmartPointer<BSInputEnableLayer> spDisableGetUpLayer;
    std::unique_ptr<BSGFxShaderFXTarget> pBGRect_mc;
    float fElapsedRestingSecs;
    bool bSleeping;
    bool bResting;
    bool bPauseUpdate;
};
