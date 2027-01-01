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
    Event(int aiDaysPassed) : iDaysPassed(aiDaysPassed) {}
    int iDaysPassed;
};

}  // namespace DaysPassed

namespace HourPassed {

struct Event {
    Event() {}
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
    const char *GetDayOfWeekString() const;
    float GetTimeScale() const;
    void GetTimeDateString(char *, unsigned int, bool) const;
    unsigned int GetPackedDate() const { return PackDate(GetMonth(), GetDay(), GetYear()); }

    static unsigned int PackDate(unsigned int auiMonth, unsigned int auiDay, unsigned int auiYear) {
        return (((auiYear << 4) | auiMonth) << 9) | auiDay;
    }

    static unsigned int UnpackMonth(unsigned int auiPackedDate) { return (auiPackedDate >> 9) & 0xF; }
    static unsigned int UnpackDay(unsigned int auiPackedDate) { return auiPackedDate &0x1FF; }
    static unsigned int UnpackYear(unsigned int auiPackedDate) { return (auiPackedDate >> 13) & 0x3FFF; }
    static bool CheckTimeSpan(TIMESPAN aeSpan, float afHour);
    static void GetDateFromDaysPassed(Date &arOutDate, float afDaysPassed);
    static float GetHourFromDaysPassed(float afDaysPassed);
    static float GetMinutesFromDaysPassed(float afDaysPassed);
    static void GetTimeDateStringForValue(const BSFixedString &arStringType, float afValue,
                                          BSStringT<char, -1, DynamicMemoryManagementPol> &arOutText);
    int ComputeDaysbetween(int aiday, int aimonth, int aiyear) const;
    void SetRawDaysPassed();
private:
    const char *GetOrdinalSuffix(char acNum) const;
    static const unsigned int uiYearShiftC;
    static const unsigned int uiMonthShiftC;
    static const unsigned int uiYearMaskC;
    static const unsigned int uiMonthMaskC;
    static const unsigned int uiDayMaskC;
    TESGlobal *pGameYear;
    TESGlobal *pGameMonth;
    TESGlobal *pGameDay;
    TESGlobal *pGameHour;
    TESGlobal *pGameDaysPassed;
    TESGlobal *pTimeScale;
    unsigned int iMidnightsPassed;
    float fRawDaysPassed;
};
