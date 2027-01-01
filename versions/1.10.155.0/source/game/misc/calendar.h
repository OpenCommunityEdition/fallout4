#pragma once
#include "bscore/bstsingleton.h"
#include "game/gameenums.h"
#include "shared/sharedenums.h"

class BSFixedString;
class Calendar;
class Date;
class TESGlobal;
template <class T, int U, template <class, int> class V> class BSStringT;
template <class T, int U> class DynamicMemoryManagementPol;
template <class T> struct BSTSingletonSDMOpStaticBuffer;

namespace DaysPassed {

struct Event {
    Event(int aiDaysPassed);
    int iDaysPassed;  // 0x0
};

}  // namespace DaysPassed

namespace HourPassed {

struct Event {
    Event();
};

}  // namespace HourPassed

class Calendar : public BSTSingletonSDM<Calendar, BSTSingletonSDMOpStaticBuffer> {
public:
    Calendar();
    ~Calendar();
    void Update(float afSeconds);
    unsigned int GetYear() const;
    SEASON GetSeason() const;
    CALENDAR_MONTH GetMonth() const;
    char GetDay() const;
    float GetHour() const;
    unsigned int GetDaysPassed() const;
    float GetDaysPassedExact() const;
    unsigned int GetHoursPassed() const;
    float GetHoursPassedExact() const;
    unsigned int GetMidnightsPassed() const;
    DAYS_OF_THE_WEEK GetDayOfTheWeek() const;
    const char * GetDayOfWeekString() const;
    float GetTimeScale() const;
    void GetTimeDateString(char *, unsigned int, bool) const;
    unsigned int GetPackedDate() const;
    static unsigned int PackDate(unsigned int auiMonth, unsigned int auiDay, unsigned int auiYear);
    static unsigned int UnpackMonth(unsigned int auiPackedDate);
    static unsigned int UnpackDay(unsigned int auiPackedDate);
    static unsigned int UnpackYear(unsigned int auiPackedDate);
    static bool CheckTimeSpan(TIMESPAN aeSpan, float afHour);
    static void GetDateFromDaysPassed(Date & arOutDate, float afDaysPassed);
    static float GetHourFromDaysPassed(float afDaysPassed);
    static float GetMinutesFromDaysPassed(float afDaysPassed);
    static void GetTimeDateStringForValue(const BSFixedString & arStringType, float afValue, BSStringT<char, -1, DynamicMemoryManagementPol> & arOutText);
    int ComputeDaysbetween(int aiday, int aimonth, int aiyear) const;
    void SetRawDaysPassed();
private:
    const char * GetOrdinalSuffix(char acNum) const;
    static const unsigned int uiYearShiftC;
    static const unsigned int uiMonthShiftC;
    static const unsigned int uiYearMaskC;
    static const unsigned int uiMonthMaskC;
    static const unsigned int uiDayMaskC;
    TESGlobal * pGameYear;  // 0x8
    TESGlobal * pGameMonth;  // 0x10
    TESGlobal * pGameDay;  // 0x18
    TESGlobal * pGameHour;  // 0x20
    TESGlobal * pGameDaysPassed;  // 0x28
    TESGlobal * pTimeScale;  // 0x30
    unsigned int iMidnightsPassed;  // 0x38
    float fRawDaysPassed;  // 0x3c
};
