#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "NiPoint3.h"

// @f4 0x1401ce2d0
// Date::Date   date.cpp:47
namespace f4m_1401ce2e0 {
// Value-initializes a two-halfword struct and returns this.
// src: reasoned
struct CompactPairHeader {
    uint16_t first;
    uint16_t second;
    CompactPairHeader();
};

CompactPairHeader::CompactPairHeader() : first(0), second(0) {}
}   // namespace f4m_1401ce2e0

// @f4 0x1401ce2e0
// Date::Date   date.cpp:57
namespace f4m_1401ce2f0 {
// src: reasoned (a pair of 16-bit values)
struct WordPair_1401ce2f0
{
    WordPair_1401ce2f0(uint16_t a, uint16_t b);

    uint16_t first;  // 0x00
    uint16_t second; // 0x02
};

// Constructor.
WordPair_1401ce2f0::WordPair_1401ce2f0(uint16_t a, uint16_t b) : first(a), second(b)
{
}
}   // namespace f4m_1401ce2f0

// @f4 0x1401ce300
// Date::Date   date.cpp:68
namespace f4m_1401ce310 {
extern const uint16_t Date_DaysInMonth[];
extern const uint16_t Date_DaysBeforeMonth[];

class Date
{
public:
    Date(uint16_t asDay, uint16_t asMonth, uint16_t asYear);

    uint16_t usDayOfYear;
    uint16_t usYear;
};

// src: PC_PDB_2019 0x1401ce310
Date::Date(uint16_t asDay, uint16_t asMonth, uint16_t asYear)
{
    int iDay = asDay - 1;
    if (asMonth > 12)
        asMonth = 12;
    else if (asMonth < 1)
        asMonth = 1;
    int iLast = Date_DaysInMonth[asMonth] - 1;
    usDayOfYear = (uint16_t)((iDay < iLast ? iDay : iLast) + Date_DaysBeforeMonth[asMonth]);
    usYear = asYear;
}
}   // namespace f4m_1401ce310

// @f4 0x1401ce370
// Date::Date   date.cpp:77
namespace f4m_1401ce380 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned short u0;
	unsigned short u2;
};

struct Object
{
	unsigned short u0;
	unsigned short u2;
};



Object* Date_ctor(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = (unsigned short)apArg1->u0;
	apThis->u2 = (unsigned short)apArg1->u2;
	return apThis;
}
}   // namespace f4m_1401ce380

// @f4 0x1401ce390
// Date::~Date   date.cpp:85
namespace f4m_1401ce3a0 {
// Does nothing (an empty override or callback).
void Date_dtor()
{
}
}   // namespace f4m_1401ce3a0

// @f4 0x1401ce3a0
// Date::GetDate   date.cpp:93
namespace f4m_1401ce3b0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1401ce3b0 {
    uint16_t value;
};

// Reads the value through argument 1.
uint16_t Date_GetDate(Owner_1401ce3b0* p) { return p->value; }
}   // namespace f4m_1401ce3b0

// @f4 0x1401ce3b0
// Date::GetYear   date.cpp:101
namespace f4m_1401ce3c0 {
struct UnkObject {
    uint16_t unk00;
    uint16_t unk02;
};

unsigned int Date_GetYear(UnkObject* self) {
    return self->unk02;
}
}   // namespace f4m_1401ce3c0

// @f4 0x1401ce3c0
// Date::GetFullDate   date.cpp:111
namespace f4m_1401ce3d0 {
struct Object;
struct Arg1;

struct Object
{
	unsigned short u0;
};

struct Arg1
{
	unsigned __int64 u0;
};

unsigned __int64 Date_CalculateFullDate(unsigned int);

Arg1* Date_GetFullDate(Object* apThis, Arg1* apArg1)
{
	unsigned __int64 r0 = Date_CalculateFullDate(apThis->u0);
	apArg1->u0 = r0;
	return apArg1;
}
}   // namespace f4m_1401ce3d0

// @f4 0x1401ce3f0
// Date::GetFullDateYear   date.cpp:119
namespace f4m_1401ce400 {
extern "C" uint64_t Date_CalculateFullDate(uint16_t value);

struct Out_1401ce400 {
    uint32_t unk00;
    uint16_t unk04;
    uint16_t unk06;
};

extern "C" Out_1401ce400* Date_GetFullDateYear(uint16_t* self, Out_1401ce400* out)
{
    uint64_t result = Date_CalculateFullDate(*self);
    out->unk00 = static_cast<uint32_t>(result);
    out->unk04 = static_cast<uint16_t>(result >> 32);
    out->unk06 = self[1];
    return out;
}
}   // namespace f4m_1401ce400

// @f4 0x1401ce430
// Date::GetDay   date.cpp:134
namespace f4m_1401ce440 {
struct Object;

struct Object
{
	unsigned short u0;
};

unsigned __int64 Date_CalculateFullDate(unsigned int);

unsigned __int64 Date_GetDay(Object* apThis)
{
	unsigned __int64 r0 = Date_CalculateFullDate(apThis->u0);
	return r0 >> 0x20;
}
}   // namespace f4m_1401ce440

// @f4 0x1401ce450
// Date::GetMonth   date.cpp:142
namespace f4m_1401ce460 {
struct IndexLocation_1401ce460
{
    unsigned int index;
    unsigned short offset;
};

extern IndexLocation_1401ce460 Date_CalculateFullDate(unsigned short value);

IndexLocation_1401ce460 Date_GetMonth(const unsigned short* value)
{
    return Date_CalculateFullDate(*value);
}
}   // namespace f4m_1401ce460

// @f4 0x1401ce460
// Date::GetDayOfTheWeek   date.cpp:151
namespace f4m_1401ce470 {
// Reasoned: the day of the week of the stored day count.
struct FUN_1401ce470_Date
{
    uint16_t Date_GetDayOfTheWeek() const;
    uint16_t days;
};

uint16_t FUN_1401ce470_Date::Date_GetDayOfTheWeek() const
{
    return (uint16_t)(days % 7);
}
}   // namespace f4m_1401ce470

// @f4 0x1401ce490
// Date::IsHoliday   date.cpp:159
namespace f4m_1401ce4a0 {
enum CALENDAR_MONTH { MONTH_FIRST=0 };
enum HOLIDAY { HOLIDAY_NONE=-1,HOLIDAY_FIRST=0,HOLIDAY_COUNT=15 };
struct FullDate { CALENDAR_MONTH month;unsigned short sDay; };
extern FullDate Date_Holidays[15];
class Date {
public:
 unsigned short sDate,sYear;
 static FullDate CalculateFullDate(unsigned short);
 static FullDate GetHolidayDate(HOLIDAY holiday) {
  FullDate date;
  date.month=MONTH_FIRST;date.sDay=0;
  if(holiday<HOLIDAY_COUNT) { date.month=Date_Holidays[holiday].month;date.sDay=Date_Holidays[holiday].sDay; }
  return date;
 }
 HOLIDAY IsHoliday() const;
};
// src: PC_PDB_2019 0x1401ce4a0
HOLIDAY Date::IsHoliday() const
{
 FullDate fulldateTemp=CalculateFullDate(sDate);
 for(unsigned short holiday=0;holiday<HOLIDAY_COUNT;++holiday) {
  FullDate holidayDate=GetHolidayDate(static_cast<HOLIDAY>(holiday));
  if(fulldateTemp.month==holidayDate.month && fulldateTemp.sDay==holidayDate.sDay) return static_cast<HOLIDAY>(holiday);
 }
 return HOLIDAY_NONE;
}
}   // namespace f4m_1401ce4a0

// @f4 0x1401ce600
// Date::operator=   date.cpp:222
namespace f4m_1401ce610 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned short u0;
	unsigned short u2;
};

struct Object
{
	unsigned short u0;
	unsigned short u2;
};



Object* Date_op_assign(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = (unsigned short)apArg1->u0;
	apThis->u2 = (unsigned short)apArg1->u2;
	return apThis;
}
}   // namespace f4m_1401ce610

// @f4 0x1401ce620
// Date::operator+=   date.cpp:234
namespace f4m_1401ce630 {
extern uint16_t Date_sDaysInYear;

struct TimeValue_1401ce630
{
    uint16_t fraction;   
    uint16_t whole;      
};

TimeValue_1401ce630* Date_op_add(TimeValue_1401ce630* time, uint16_t delta)
{
    time->fraction = (uint16_t)(time->fraction + delta);
    uint16_t limit = Date_sDaysInYear;
    while (time->fraction > limit)
    {
        time->fraction = (uint16_t)(time->fraction - limit);
        time->whole = (uint16_t)(time->whole + 1);
        limit = Date_sDaysInYear;
    }
    return time;
}
}   // namespace f4m_1401ce630

// @f4 0x1401ce670
// Date::operator-=   date.cpp:251
namespace f4m_1401ce680 {
extern "C" uint16_t Date_sDaysInYear;

struct FUN_1401ce680_Struct {
    uint16_t unk00;
    uint16_t unk02;
};

extern "C" FUN_1401ce680_Struct* Date_op_subtract(FUN_1401ce680_Struct* self, uint16_t amount)
{
    uint16_t value = self->unk00;
    uint16_t diff = static_cast<uint16_t>(value - amount);
    if (static_cast<int16_t>(diff) < 0) {
        do {
            uint16_t count = self->unk02;
            if (count == 0) {
                break;
            }
            diff = static_cast<uint16_t>(diff + Date_sDaysInYear);
            --count;
            self->unk02 = count;
        } while (static_cast<int16_t>(diff) < 0);
    }
    self->unk00 = static_cast<uint16_t>(value - diff);
    return self;
}
}   // namespace f4m_1401ce680

// @f4 0x1401ce6b0
// Date::operator==   date.cpp:269
namespace f4m_1401ce6c0 {
struct TargetStruct
{
    uint16_t unk00;
    uint16_t unk02;
};

extern "C" bool Date_op_equals(TargetStruct* self, TargetStruct* val)
{
    if (self->unk00 == val->unk00)
    {
        if (self->unk02 == val->unk02)
        {
            return true;
        }
    }

    return false;
}
}   // namespace f4m_1401ce6c0

// @f4 0x1401ce6d0
// Date::operator!=   date.cpp:281
namespace f4m_1401ce6e0 {
extern "C" bool Date_op_differs(uint16_t* self, uint16_t* other)
{
    if (self[0] == other[0] && self[1] == other[1])
    {
        return false;
    }

    return true;
}
}   // namespace f4m_1401ce6e0

// @f4 0x1401ce6f0
// Date::operator<   date.cpp:293
namespace f4m_1401ce700 {
// Reasoned: a (minor, major) 16-bit version; compares by major (0x02) then minor (0x00).
struct FUN_1401ce700_Version
{
    bool Date_op_less(const FUN_1401ce700_Version& other) const;

    uint16_t minor; // 0x00
    uint16_t major; // 0x02
};

bool FUN_1401ce700_Version::Date_op_less(const FUN_1401ce700_Version& other) const
{
    if (major < other.major)
        return true;
    if (major > other.major)
        return false;
    return minor < other.minor ? true : false;
}
}   // namespace f4m_1401ce700

// @f4 0x1401ce720
// Date::operator<=   date.cpp:309
namespace f4m_1401ce730 {
// Reasoned: a (minor, major) 16-bit version; compares by major (0x02) then minor (0x00).
struct FUN_1401ce730_Version
{
    bool Date_op_at_most(const FUN_1401ce730_Version& other) const;

    uint16_t minor; // 0x00
    uint16_t major; // 0x02
};

bool FUN_1401ce730_Version::Date_op_at_most(const FUN_1401ce730_Version& other) const
{
    if (major < other.major)
        return true;
    if (major > other.major)
        return false;
    return minor <= other.minor ? true : false;
}
}   // namespace f4m_1401ce730

// @f4 0x1401ce750
// Date::operator>   date.cpp:325
namespace f4m_1401ce760 {
// Reasoned: a (minor, major) 16-bit version; compares by major (0x02) then minor (0x00).
struct FUN_1401ce760_Version
{
    bool Date_op_greater(const FUN_1401ce760_Version& other) const;

    uint16_t minor; // 0x00
    uint16_t major; // 0x02
};

bool FUN_1401ce760_Version::Date_op_greater(const FUN_1401ce760_Version& other) const
{
    if (major < other.major)
        return false;
    if (major > other.major)
        return true;
    return minor > other.minor ? true : false;
}
}   // namespace f4m_1401ce760

// @f4 0x1401ce780
// Date::operator>=   date.cpp:341
namespace f4m_1401ce790 {
struct TargetStruct
{
    uint16_t unk00;
    uint16_t unk02;
};

extern "C" bool Date_op_at_least(TargetStruct* self, TargetStruct* val)
{
    if (self->unk02 < val->unk02)
    {
        return false;
    }

    if (self->unk02 > val->unk02)
    {
        return true;
    }

    if (self->unk00 >= val->unk00)
    {
        return true;
    }

    return false;
}
}   // namespace f4m_1401ce790

// @f4 0x1401ce7b0
// Date::GetDaysInMonth   date.cpp:358
namespace f4m_1401ce7c0 {
extern const uint16_t Date_DaysInMonth[13];

// The table value for 1..12; any other index gets entry 0.
uint16_t Date_GetDaysInMonth(int index)
{
    if (index < 1 || index > 12)
        return Date_DaysInMonth[0];
    return Date_DaysInMonth[index];
}
}   // namespace f4m_1401ce7c0

// @f4 0x1401ce7e0
// Date::GetDaysBeforeMonth   date.cpp:373
namespace f4m_1401ce7f0 {
extern uint16_t Date_DaysBeforeMonth[13];

// Reasoned: the value for 1..12, else the default (entry 0).
uint16_t Date_GetDaysBeforeMonth(int32_t index)
{
    if ((uint32_t)(index - 1) <= 11)
        return Date_DaysBeforeMonth[index];
    return Date_DaysBeforeMonth[0];
}
}   // namespace f4m_1401ce7f0

// @f4 0x1401ce810
// Date::GetHolidayDate   date.cpp:388
namespace f4m_1401ce820 {
struct SmallStatePacket {
  uint32_t value;
  uint16_t flags;
};
extern const SmallStatePacket Date_Holidays[];

// src: reasoned lookup of the compact state for one of fifteen indexed types.
SmallStatePacket GetIndexedSmallState(int32_t index) {
  SmallStatePacket state;
  state.value = 0;
  state.flags = 0;
  if (index < 15) {
    state.value = Date_Holidays[index].value;
    state.flags = Date_Holidays[index].flags;
  }
  return state;
}
}   // namespace f4m_1401ce820

// @f4 0x1401ce850
// Date::GetDaysInYear   date.cpp:407
namespace f4m_1401ce860 {
extern uint16_t Date_sDaysInYear;

uint32_t Date_GetDaysInYear()
{
    return Date_sDaysInYear;
}
}   // namespace f4m_1401ce860

// @f4 0x1401ce860
// Date::CalculateDate   date.cpp:418
namespace f4m_1401ce870 {
extern const uint16_t Date_DaysInMonth[];
extern const uint16_t Date_DaysBeforeMonth[];

// Day of the year (0-based) for a day and month, clamping both.
uint32_t Date_CalculateDate(uint16_t day, uint16_t month) {
    int32_t dayIndex = day - 1;
    uint16_t clamped = month;
    if (clamped > 12) {
        clamped = 12;
    } else if (clamped < 1) {
        clamped = 1;
    }
    int32_t lastDay = Date_DaysInMonth[clamped] - 1;
    return (dayIndex < lastDay ? dayIndex : lastDay) + Date_DaysBeforeMonth[clamped];
}
}   // namespace f4m_1401ce870

// @f4 0x1401ce8b0
// Date::CalculateDate   date.cpp:434
namespace f4m_1401ce8c0 {
struct CategoryTables
{
    uint8_t unknown000[0x36d9a00];
    uint16_t maxCounts[16];
    uint16_t startIndices[16];
};

extern CategoryTables DAT_140000000;

int Date_CalculateDate_2(uint64_t packedValue)
{
    int position = (int)(uint16_t)(packedValue >> 32) - 1;
    uint16_t category = (uint16_t)packedValue;
    if (category > 12)
        category = 12;
    else if (category < 1)
        category = 1;
    int count = DAT_140000000.maxCounts[category];
    int start = DAT_140000000.startIndices[category];
    --count;
    return ((position < count) ? position : count) + start;
}
}   // namespace f4m_1401ce8c0

// @f4 0x1401ce910
// Date::CalculateFullDate   date.cpp:443
namespace f4m_1401ce920 {
// Field names: src: reasoned name
struct FullDate
{
    uint32_t month;
    uint16_t day;
};

extern uint16_t Date_DaysBeforeMonth[];
extern uint16_t Date_sDaysInYear;

class Date
{
public:
    static FullDate CalculateFullDate(uint16_t dayOfYear);
};

// src: PC_PDB_2019 0x1401ce920
FullDate Date::CalculateFullDate(uint16_t dayOfYear)
{
    uint32_t month = 1;
    uint16_t day = Date_sDaysInYear - 1;
    if (dayOfYear < day)
        day = dayOfYear;

    for (; month < 13; ++month) {
        if (day < Date_DaysBeforeMonth[month + 1])
            break;
    }

    FullDate result;
    result.month = month;
    result.day = day - Date_DaysBeforeMonth[month];
    return result;
}
}   // namespace f4m_1401ce920

// @f4 0x1401ce9c0
// BSClamp<unsigned short>   bscoremath.inl:47
namespace f4m_1401ce9d0 {
// src: reasoned — clamps a stored unsigned word to an inclusive interval.
void ClampStoredWord(uint16_t *value, uint16_t minimum, uint16_t maximum) {
  if (*value > maximum) {
    *value = maximum;
  } else if (*value < minimum) {
    *value = minimum;
  }
}
}   // namespace f4m_1401ce9d0
