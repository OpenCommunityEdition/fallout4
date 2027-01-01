#include "bscore/bstevent.h"
#include "bsmain/xinisetting.h"
#include "game/interface/menus/sleepwaitmenu.h"
#include "shared/events/bgsapppausedevent.h"

namespace HoursPassed { namespace { BSTEventSource<Event> &QEventSource(); } }

SettingT<INISettingCollection> iDefaultWaitHours("iDefaultWaitHours:Interface", 1);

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

BSEventNotifyControl SleepWaitMenu::ProcessEvent(const BGSAppPausedEvent &arAppPausedEvent,
                                                 BSTEventSource<BGSAppPausedEvent> *apTEventSource) {
    bPauseUpdate = arAppPausedEvent.QAppPaused();
    return Continue;
}
