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
    PSMONTH GetStartMonth();
    void SetStartMonth(PSMONTH aeMonth);
    PSDAYOFWEEK GetStartDayOfWeek();
    void SetStartDayOfWeek(PSDAYOFWEEK aeWeekday);
    char GetStartDate();
    void SetStartDate(char acDate);
    char QStartHour();
    void SetStartHour(char acHour);
    char QStartMins();
    void SetStartMins(char acMin);
    float GetPackageStartTime();
    int GetDuration();
    void SetDuration(int aiDur);
    void Copy(PackageSchedule * apCopy);
    bool Compare(PackageSchedule * apCompare);
    void Save();
    const char * GetDayOfWeekName();
    const char * GetMonthName();
private:
    PACK_SCHED_DATA PSData;  // 0x0
};
