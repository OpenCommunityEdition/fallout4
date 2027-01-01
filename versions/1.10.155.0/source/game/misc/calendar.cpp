#include "bscore/bstevent.h"
#include "game/misc/calendar.h"

namespace DaysPassed { namespace { BSTEventSource<Event> &QEventSource(); } }
namespace HourPassed { namespace { BSTEventSource<Event> &QEventSource(); } }

namespace DaysPassed {

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace DaysPassed

namespace HourPassed {

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

void NotifyOfHourPassed() {
    BSTEventSource<Event> &kEventSource = QEventSource();
    Event kEvent;
    kEventSource.Notify(kEvent);
}

}  // namespace HourPassed
