#include "shared/ai/packageschedule.h"

extern const char *DayOfWeekNames[11];
extern const char *MonthNames[17];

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

PackageSchedule::~PackageSchedule() {}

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
    if (static_cast<unsigned char>(PSData.eDayOfWeek) <= 10)
        return DayOfWeekNames[PSData.eDayOfWeek];
    return "Any";
}

const char *PackageSchedule::GetMonthName() {
    if (static_cast<unsigned char>(PSData.eMonth - 1) <= 15)
        return MonthNames[PSData.eMonth];
    return "Any";
}

float PackageSchedule::GetPackageStartTime() {
    return static_cast<float>(PSData.cMin) * 0.016666668f + static_cast<float>(PSData.cHour);
}
