#pragma once
#include "shared/sharedenums.h"

class Date;
struct FullDate;
struct FullDateYear;

struct FullDate {
    CALENDAR_MONTH month;  // 0x0
    unsigned short sDay;  // 0x4
};

struct FullDateYear {
    CALENDAR_MONTH month;  // 0x0
    unsigned short sDay;  // 0x4
    unsigned short sYear;  // 0x6
};

class Date {
public:
    Date(const Date & aDate);
    Date(unsigned short asDay, unsigned short asMonth, unsigned short asYear);
    Date(unsigned short asDate, unsigned short asYear);
    Date();
    ~Date();
    unsigned short GetDate() const;
    unsigned short GetYear() const;
    FullDate GetFullDate() const;
    FullDateYear GetFullDateYear() const;
    unsigned short GetDay() const;
    CALENDAR_MONTH GetMonth() const;
    unsigned short GetDayOfTheWeek() const;
    HOLIDAY IsHoliday() const;
    Date operator+(const short asDays) const;
    int operator-(const Date & asDays) const;
    Date operator-(const short asDays) const;
    Date & operator=(const Date & aDate);
    Date & operator+=(const short asDays);
    Date & operator-=(const short asDays);
    bool operator==(const Date & aDate) const;
    bool operator!=(const Date & aDate) const;
    bool operator<(const Date & aDate) const;
    bool operator<=(const Date & aDate) const;
    bool operator>(const Date & aDate) const;
    bool operator>=(const Date & aDate) const;
    static unsigned short GetDaysInMonth(CALENDAR_MONTH aIndex);
    static unsigned short GetDaysBeforeMonth(CALENDAR_MONTH aIndex);
    static FullDate GetHolidayDate(HOLIDAY aIndex);
    static unsigned short GetDaysInYear();
    static unsigned short CalculateDate(FullDate aFullDate);
    static unsigned short CalculateDate(unsigned short aDay, unsigned short aMonth);
    static FullDate CalculateFullDate(unsigned short aDate);
private:
    static unsigned short DaysInMonth[13];
    static unsigned short DaysBeforeMonth[14];
    static FullDate Holidays[15];
    static unsigned short sDaysInYear;
    unsigned short sDate;  // 0x0
    unsigned short sYear;  // 0x2
};
