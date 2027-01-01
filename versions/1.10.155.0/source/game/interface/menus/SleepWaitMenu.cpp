#include "bscore/bstevent.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/uimessagequeue.h"
#include "game/interface/menus/sleepwaitmenu.h"
#include "game/interface/menus/sleepwaitmenu.local.h"
#include "scaleform/gfx/gfx_player.h"
#include "shared/events/bgsapppausedevent.h"

namespace InterfaceStrings { const BSFixedString &QSleepWaitMenu(); }
namespace HoursPassed { namespace { BSTEventSource<Event> &QEventSource(); } }

SettingT<INISettingCollection> iDefaultWaitHours("iDefaultWaitHours:Interface", 1);

namespace {

InitParams::InitParams(BSPointerHandle<TESObjectREFR> ahFurnitureRef, bool aSleeping) : hFurnitureRef(ahFurnitureRef), Sleeping(aSleeping) {}

}  // namespace

namespace HoursPassed {

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace HoursPassed

void SleepWaitMenu::MapCodeObjectFunctions() {
    MapCodeMethodToASFunction("Accept", 0);
    MapCodeMethodToASFunction("Cancel", 1);
}

void SleepWaitMenu::Call(const Scaleform::GFx::FunctionHandler::Params &params) {
    switch (static_cast<unsigned int>(reinterpret_cast<unsigned __int64>(params.pUserData))) {
    case 0:
        OnAccept();
        break;
    case 1:
        UIMessageQueue::QInstance().AddMessage(InterfaceStrings::QSleepWaitMenu(), UIMT_HIDE);
        break;
    }
}

BSEventNotifyControl SleepWaitMenu::ProcessEvent(const BGSAppPausedEvent &arAppPausedEvent,
                                                 BSTEventSource<BGSAppPausedEvent> *apTEventSource) {
    bPauseUpdate = arAppPausedEvent.QAppPaused();
    return Continue;
}
