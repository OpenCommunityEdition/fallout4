#include "shared/misc/date.h"

int Date::operator-(const Date &asDays) const {
    return (sYear - asDays.sYear) * sDaysInYear - asDays.sDate + sDate;
}
