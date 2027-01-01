#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "bscore/bstevent.h"
#include "game/misc/calendar.h"
#include "shared/misc/date.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/gameplay/tesglobal.h"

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

float Calendar::GetTimeScale() const {
    return pTimeScale->GetValue();
}

unsigned int Calendar::GetYear() const {
    if (pGameYear)
        return static_cast<unsigned int>(static_cast<__int64>(pGameYear->GetValue()));
    return 77;
}

CALENDAR_MONTH Calendar::GetMonth() const {
    if (pGameMonth)
        return static_cast<CALENDAR_MONTH>(static_cast<unsigned short>(static_cast<__int64>(pGameMonth->GetValue())));
    return MONTH_AUGUST;
}

float Calendar::GetHour() const {
    if (pGameHour)
        return pGameHour->GetValue();
    return 12.0f;
}

float Calendar::GetDaysPassedExact() const {
    if (pGameDaysPassed)
        return pGameDaysPassed->GetValue();
    return 1.0f;
}

unsigned int Calendar::GetMidnightsPassed() const {
    return iMidnightsPassed;
}

void Calendar::GetDateFromDaysPassed(Date &arOutDate, float afDaysPassed) {
    arOutDate = Date(static_cast<char>(static_cast<unsigned char>(static_cast<int>(QInstance().pGameDay ?
        QInstance().pGameDay->GetValue() : 17.0f))), static_cast<unsigned short>(QInstance().pGameMonth ?
        static_cast<unsigned short>(static_cast<__int64>(QInstance().pGameMonth->GetValue())) : 8),
        static_cast<unsigned short>(QInstance().pGameYear ? static_cast<__int64>(QInstance().pGameYear->GetValue()) : 77));
    arOutDate += static_cast<int>(afDaysPassed - (QInstance().pGameDaysPassed ? QInstance().pGameDaysPassed->GetValue() : 1.0f));
}

float Calendar::GetHourFromDaysPassed(float afDaysPassed) {
    return fmodf(afDaysPassed, 1.0f) * 24.0f;
}

float Calendar::GetMinutesFromDaysPassed(float afDaysPassed) {
    return fmodf(fmodf(afDaysPassed, 1.0f) * 24.0f, 1.0f) * 60.0f;
}
