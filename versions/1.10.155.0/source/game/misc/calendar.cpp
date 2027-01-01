#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "bscore/bsstring.h"
#include "bscore/bstevent.h"
#include "bscore/win32/bsstring_win32.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bsfixedstring.h"
#include "game/gameenums.h"
#include "game/misc/calendar.h"
#include "shared/misc/date.h"
#include "shared/misc/tescalendardef.h"
#include "shared/misc/xgamesetting.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/gameplay/tesglobal.h"

extern SettingT<GameSettingCollection> *pGSDay[7];
extern SettingT<GameSettingCollection> *pGSMonth[13];
extern SettingT<GameSettingCollection> sTimeAM;
extern SettingT<GameSettingCollection> sTimeHours;
extern SettingT<GameSettingCollection> sTimeMinutes;
extern SettingT<GameSettingCollection> sTimePM;
extern TimeSpanData pGSTimeSpan[7];
namespace { TIMESPAN FindTimeSpanForHour(float afHour); }
namespace { extern BSFixedString DaySubTag; }
namespace { extern BSFixedString Hour12SubTag; }
namespace { extern BSFixedString HourSubTag; }
namespace { extern BSFixedString MeridiemSubTag; }
namespace { extern BSFixedString MinutesSubTag; }
namespace { extern BSFixedString MonthSubTag; }
namespace { extern BSFixedString MonthWordSubTag; }
namespace { extern BSFixedString TimeSpanSubTag; }
namespace { extern BSFixedString TimerSubTag; }
namespace { extern BSFixedString WeekdaySubTag; }
namespace { extern BSFixedString YearSubTag; }
extern SettingT<GameSettingCollection> sDefaultOrdSuffix;
extern SettingT<GameSettingCollection> sFirstOrdSuffix;
extern SettingT<GameSettingCollection> sSecondOrdSuffix;
extern SettingT<GameSettingCollection> sThirdOrdSuffix;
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

void Calendar::GetTimeDateString(char *apDest, unsigned int auiMax, bool) const {
    float fhour = pGameHour ? pGameHour->GetValue() : 12.0f;
    unsigned char ucHour = static_cast<unsigned char>(floorf(fhour));
    unsigned char ucMinutes = static_cast<unsigned char>(floorf((fhour - ucHour) * 60.0f));
    char cDay = static_cast<char>(pGameDay ? pGameDay->GetValue() : 17.0f);
    unsigned char uiValue = ucHour % 12;
    if (!uiValue)
        uiValue = 12;
    const char *pSuffix = fhour < 12.0f ? sTimeAM.uValue.str : sTimePM.uValue.str;
    BSsprintf(apDest, auiMax, "%d.%02d.2%u    %u:%02u%s", static_cast<int>(static_cast<char>(pGameMonth->GetValue())),
        static_cast<int>(cDay), pGameYear ? static_cast<unsigned int>(pGameYear->GetValue()) : 77, static_cast<int>(uiValue),
        static_cast<int>(ucMinutes), pSuffix);
}

const char *Calendar::GetOrdinalSuffix(char acNum) const {
    switch (acNum % 10) {
    case 1:
        if (acNum % 100 == 11)
            return sDefaultOrdSuffix.uValue.str;
        return sFirstOrdSuffix.uValue.str;
    case 2:
        if (acNum % 100 == 12)
            return sDefaultOrdSuffix.uValue.str;
        return sSecondOrdSuffix.uValue.str;
    case 3:
        if (acNum % 100 == 13)
            return sDefaultOrdSuffix.uValue.str;
        return sThirdOrdSuffix.uValue.str;
    default:
        return sDefaultOrdSuffix.uValue.str;
    }
}

void Calendar::SetRawDaysPassed() {
    fRawDaysPassed = floorf(pGameDaysPassed->GetValue());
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

unsigned int Calendar::GetHoursPassed() const {
    return static_cast<unsigned int>(floorf((pGameDaysPassed ? pGameDaysPassed->GetValue() : 1.0f) * 24.0f));
}

unsigned int Calendar::GetMidnightsPassed() const {
    return iMidnightsPassed;
}

DAYS_OF_THE_WEEK Calendar::GetDayOfTheWeek() const {
    float fValue;
    TESGlobal *data = pGameDaysPassed;
    if (data)
        fValue = data->GetValue();
    else
        fValue = 1.0f;
    __int64 index = static_cast<__int64>(fValue);
    return static_cast<DAYS_OF_THE_WEEK>(static_cast<unsigned int>(index) % 7);
}

namespace {

BSFixedString WeekdaySubTag("Weekday");
BSFixedString DaySubTag("Day");
BSFixedString MonthSubTag("Month");
BSFixedString MonthWordSubTag("MonthWord");
BSFixedString YearSubTag("Year");
BSFixedString HourSubTag("Hour");
BSFixedString Hour12SubTag("Hour12");
BSFixedString MeridiemSubTag("Meridiem");
BSFixedString MinutesSubTag("Minutes");
BSFixedString TimeSpanSubTag("TimeSpan");
BSFixedString TimerSubTag("Timer");

}  // namespace

bool Calendar::CheckTimeSpan(TIMESPAN aeSpan, float afHour) {
    if (aeSpan >= TIMESPAN_SUNRISE) {
        float fend = 0.0f;
        float fstart = 0.0f;
        if (aeSpan < TIMESPAN_COUNT) {
            fend = pGSTimeSpan[aeSpan].pStart->uValue.f;
            fstart = pGSTimeSpan[aeSpan].pEnd->uValue.f;
        } else if (aeSpan == TIMESPAN_DAY_ANY) {
            fend = pGSTimeSpan[0].pStart->uValue.f;
            fstart = pGSTimeSpan[2].pEnd->uValue.f;
        } else if (aeSpan == TIMESPAN_NIGHT_ANY) {
            fend = pGSTimeSpan[2].pEnd->uValue.f;
            fstart = pGSTimeSpan[0].pStart->uValue.f;
        }
        if (fstart > fend) {
            if (afHour >= fend && !(afHour >= fstart))
                return true;
            return false;
        }
        if (afHour >= fend || afHour < fstart)
            return true;
        return false;
    }
    return false;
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

void Calendar::GetTimeDateStringForValue(const BSFixedString &arStringType, float afValue, BSStringT<char, -1,
    DynamicMemoryManagementPol> &arOutText) {
    if (operator==(arStringType, DaySubTag)) {
        Date paramdate;
        GetDateFromDaysPassed(paramdate, afValue);
        arOutText.SPrintF("%u", static_cast<unsigned int>(paramdate.GetDay()));
    } else if (operator==(arStringType, MonthSubTag)) {
        Date date;
        GetDateFromDaysPassed(date, afValue);
        arOutText.SPrintF("%i", date.GetMonth());
    } else if (operator==(arStringType, YearSubTag)) {
        Date kDate;
        GetDateFromDaysPassed(kDate, afValue);
        arOutText.SPrintF("%u", static_cast<unsigned int>(kDate.GetYear()));
    } else if (operator==(arStringType, WeekdaySubTag)) {
        Date otherDate;
        GetDateFromDaysPassed(otherDate, afValue);
        unsigned short sweekday = otherDate.GetDayOfTheWeek();
        if (sweekday < 7)
            arOutText.Set(pGSDay[sweekday]->String(), 0);
    } else if (operator==(arStringType, MonthWordSubTag)) {
        Date newDate;
        GetDateFromDaysPassed(newDate, afValue);
        unsigned short month = newDate.GetMonth();
        if (month >= 1 && month <= 12)
            arOutText.Set(pGSMonth[month]->String(), 0);
    } else if (operator==(arStringType, HourSubTag)) {
        int ihour = static_cast<int>(fmodf(afValue, 1.0f) * 24.0f);
        arOutText.SPrintF("%i", ihour);
    } else if (operator==(arStringType, Hour12SubTag)) {
        int hour = static_cast<int>(fmodf(afValue, 1.0f) * 24.0f);
        if (hour > 12)
            hour -= 12;
        if (!hour)
            hour = 12;
        arOutText.SPrintF("%i", hour);
    } else if (operator==(arStringType, MinutesSubTag)) {
        float fhour = fmodf(afValue, 1.0f) * 24.0f;
        arOutText.SPrintF("%02i", static_cast<int>(fmodf(fhour, 1.0f) * 60.0f));
    } else if (operator==(arStringType, MeridiemSubTag)) {
        int iValue = static_cast<int>(fmodf(afValue, 1.0f) * 24.0f);
        if (iValue < 12)
            arOutText.Set(sTimeAM.String(), 0);
        else
            arOutText.Set(sTimePM.String(), 0);
    } else if (operator==(arStringType, TimeSpanSubTag)) {
        TIMESPAN espan = FindTimeSpanForHour(fmodf(afValue, 1.0f) * 24.0f);
        if (espan != TIMESPAN_NONE)
            arOutText.Set(pGSTimeSpan[espan].pLabel->String(), 0);
    } else if (operator==(arStringType, TimerSubTag)) {
        if (afValue <= 0.0f) {
            arOutText.SPrintF("0 %s", sTimeMinutes.String());
        } else if (afValue >= 1.0f)
            arOutText.SPrintF("%.1f %s", afValue, sTimeHours.String());
        else
            arOutText.SPrintF("%.0f %s", afValue * 60.0f, sTimeMinutes.String());
    }
}
