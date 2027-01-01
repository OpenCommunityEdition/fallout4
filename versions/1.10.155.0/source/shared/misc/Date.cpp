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

int Date::operator-(const Date &asDays) const {
    return (sYear - asDays.sYear) * sDaysInYear - asDays.sDate + sDate;
}

Date &Date::operator=(const Date &aDate) {
    sDate = aDate.sDate;
    sYear = aDate.sYear;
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
