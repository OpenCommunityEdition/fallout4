#include "shared/misc/date.h"
#include "shared/sharedenums.h"

Date::Date() : sDate(0), sYear(0) {}

Date::Date(unsigned short asDate, unsigned short asYear) : sDate(asDate), sYear(asYear) {}

Date::Date(const Date &aDate) : sDate(aDate.sDate), sYear(aDate.sYear) {}

Date::~Date() {}

unsigned short Date::GetDate() const {
    return sDate;
}

unsigned short Date::GetYear() const {
    return sYear;
}

FullDate Date::GetFullDate() const {
    return CalculateFullDate(sDate);
}

unsigned short Date::GetDayOfTheWeek() const {
    return sDate % 7;
}

int Date::operator-(const Date &asDays) const {
    return (sYear - asDays.sYear) * sDaysInYear - asDays.sDate + sDate;
}

Date &Date::operator=(const Date &aDate) {
    sDate = aDate.sDate;
    sYear = aDate.sYear;
    return *this;
}

Date &Date::operator-=(short asDays) {
    unsigned short uiValue = sDate;
    unsigned short diff = uiValue - static_cast<unsigned short>(asDays);
    while (static_cast<short>(diff) < 0) {
        unsigned short count = sYear;
        if (!count)
            break;
        diff += sDaysInYear;
        --count;
        sYear = count;
    }
    sDate = uiValue - diff;
    return *this;
}

bool Date::operator==(const Date &aDate) const {
    return sDate == aDate.sDate && sYear == aDate.sYear;
}

bool Date::operator!=(const Date &aDate) const {
    return sDate != aDate.sDate || sYear != aDate.sYear;
}

unsigned short Date::GetDaysInMonth(CALENDAR_MONTH aIndex) {
    if (aIndex >= MONTH_FIRST && aIndex <= MONTH_DECEMBER)
        return DaysInMonth[aIndex];
    return DaysInMonth[0];
}

unsigned short Date::GetDaysBeforeMonth(CALENDAR_MONTH aIndex) {
    if (aIndex >= MONTH_FIRST && aIndex <= MONTH_DECEMBER)
        return DaysBeforeMonth[aIndex];
    return DaysBeforeMonth[0];
}

unsigned short Date::GetDaysInYear() {
    return sDaysInYear;
}

FullDate Date::CalculateFullDate(unsigned short aDate) {
    unsigned int adjustedMonth = 1;
    unsigned short adjustedDate = sDaysInYear - 1;
    if (aDate < adjustedDate)
        adjustedDate = aDate;
    for (; adjustedMonth < 13; ++adjustedMonth) {
        if (adjustedDate < DaysBeforeMonth[adjustedMonth + 1])
            break;
    }
    FullDate fulldateReturn;
    fulldateReturn.month = static_cast<CALENDAR_MONTH>(adjustedMonth);
    fulldateReturn.sDay = adjustedDate - DaysBeforeMonth[adjustedMonth];
    return fulldateReturn;
}
