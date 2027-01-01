#pragma once

class PackageSchedule;
struct PACK_SCHED_DATA;

enum PSMONTH {
    PSM_NONE,
    PSM_FIRST,
    PSM_MORNINGSTAR = 1,
    PSM_SUNSDAWN,
    PSM_FIRSTSEED,
    PSM_RAINSHAND,
    PSM_SECONDSEED,
    PSM_MIDYEAR,
    PSM_SUNSHEIGHT,
    PSM_LASTSEED,
    PSM_HEARTFIRE,
    PSM_FROSTFALL,
    PSM_SUNSDUSK,
    PSM_EVENINGSTAR,
    PSM_SPRING,
    PSM_SUMMER,
    PSM_FALL,
    PSM_WINTER,
    PSM_COUNT,
};

enum PSDAYOFWEEK {
    PSD_NONE = -1,
    PSD_SUNDAY,
    PSD_MONDAY,
    PSD_TUESDAY,
    PSD_WEDNESDAY,
    PSD_THURSDAY,
    PSD_FRIDAY,
    PSD_SATURDAY,
    PSD_WEEKDAY,
    PSD_WEEKEND,
    PSD_MWF,
    PSD_TT,
    PSD_COUNT,
};

struct PACK_SCHED_DATA {
    char eMonth;  // 0x0
    char eDayOfWeek;  // 0x1
    char cDate;  // 0x2
    char cHour;  // 0x3
    char cMin;  // 0x4
    int iDuration;  // 0x8
};

class PackageSchedule {
public:
    PackageSchedule(PACK_SCHED_DATA * apPSData);
    PackageSchedule();
    ~PackageSchedule();
    PSMONTH GetStartMonth() { return static_cast<PSMONTH>(PSData.eMonth); }
    void SetStartMonth(PSMONTH aeMonth) { PSData.eMonth = aeMonth; }
    PSDAYOFWEEK GetStartDayOfWeek() { return static_cast<PSDAYOFWEEK>(PSData.eDayOfWeek); }
    void SetStartDayOfWeek(PSDAYOFWEEK aeWeekday) { PSData.eDayOfWeek = aeWeekday; }
    char GetStartDate() { return PSData.cDate; }
    void SetStartDate(char acDate) { PSData.cDate = acDate; }
    char QStartHour() { return PSData.cHour; }
    void SetStartHour(char acHour) { PSData.cHour = acHour; }
    char QStartMins() { return PSData.cMin; }
    void SetStartMins(char acMin) { PSData.cMin = acMin; }
    float GetPackageStartTime();
    int GetDuration() { return PSData.iDuration; }
    void SetDuration(int aiDur) { PSData.iDuration = aiDur; }
    void Copy(PackageSchedule * apCopy);
    bool Compare(PackageSchedule * apCompare);
    void Save();
    const char * GetDayOfWeekName();
    const char * GetMonthName();
private:
    PACK_SCHED_DATA PSData;  // 0x0
};
