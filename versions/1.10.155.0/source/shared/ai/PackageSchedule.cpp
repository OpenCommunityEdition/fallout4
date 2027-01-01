#include "shared/ai/packageschedule.h"

extern const char *MonthNames[17];
extern const char *DayOfWeekNames[11];

PackageSchedule::PackageSchedule() {
    PSData.eMonth = '\0';
    PSData.eDayOfWeek = -1;
    PSData.cDate = '\0';
    PSData.cHour = -1;
    PSData.cMin = -1;
    PSData.iDuration = 0;
}

PackageSchedule::PackageSchedule(PACK_SCHED_DATA *apPSData) {
    PSData.eMonth = apPSData->eMonth;
    PSData.eDayOfWeek = apPSData->eDayOfWeek;
    PSData.cDate = apPSData->cDate;
    PSData.cHour = apPSData->cHour;
    PSData.cMin = apPSData->cMin;
    PSData.iDuration = apPSData->iDuration;
}

PackageSchedule::~PackageSchedule() {
}

void PackageSchedule::Copy(PackageSchedule *apCopy) {
    if (apCopy) {
        SetStartDayOfWeek(static_cast<PSDAYOFWEEK>(apCopy->PSData.eDayOfWeek));
        SetStartMonth(static_cast<PSMONTH>(apCopy->PSData.eMonth));
        SetStartDate(apCopy->PSData.cDate);
        SetStartHour(apCopy->PSData.cHour);
        SetStartMins(apCopy->PSData.cMin);
        SetDuration(apCopy->PSData.iDuration);
    }
}

const char *PackageSchedule::GetDayOfWeekName() {
    char iValue = PSData.eDayOfWeek;
    if (static_cast<unsigned char>(iValue) <= 10)
        return DayOfWeekNames[static_cast<signed char>(static_cast<unsigned char>(iValue))];
    return "Any";
}

const char *PackageSchedule::GetMonthName() {
    char iValue = PSData.eMonth;
    if (static_cast<unsigned char>(static_cast<unsigned int>(static_cast<unsigned __int64>(static_cast<unsigned int>(iValue)) - 1)) <= 15)
        return MonthNames[iValue];
    return "Any";
}

float PackageSchedule::GetPackageStartTime() {
    return PSData.cMin * 0.016666668f + PSData.cHour;
}
