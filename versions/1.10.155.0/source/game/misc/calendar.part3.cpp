#include "f4_common.h"
#include "BSTArray.h"
#include <xmmintrin.h>
#include <math.h>
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140d1d770
// Calendar::Calendar   calendar.cpp:78
namespace f4m_140d1d780 {
class Calendar;
extern Calendar* DAT_1458d0ac0;

class TESForm {
public:
    static TESForm* GetFormByNumericID(uint32_t auiFormID);
};

class TESGlobal : public TESForm {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    float value;
};

class Calendar {
public:
    Calendar();

    uint64_t singletonBase;
    TESGlobal* pGameYear;
    TESGlobal* pGameMonth;
    TESGlobal* pGameDay;
    TESGlobal* pGameHour;
    TESGlobal* pGameDaysPassed;
    TESGlobal* pTimeScale;
    uint32_t iMidnightsPassed;
    float fRawDaysPassed;
};

// src: PC_PDB_2019 0x140d1d780
Calendar::Calendar() {
    DAT_1458d0ac0 = this;
    pGameYear = static_cast<TESGlobal*>(TESForm::GetFormByNumericID(0x35));
    pGameMonth = static_cast<TESGlobal*>(TESForm::GetFormByNumericID(0x36));
    pGameDay = static_cast<TESGlobal*>(TESForm::GetFormByNumericID(0x37));
    pGameHour = static_cast<TESGlobal*>(TESForm::GetFormByNumericID(0x38));
    pGameDaysPassed = static_cast<TESGlobal*>(TESForm::GetFormByNumericID(0x39));
    pTimeScale = static_cast<TESGlobal*>(TESForm::GetFormByNumericID(0x3a));
    pGameDaysPassed->value += pGameHour->value * (1.0f / 24.0f);
    iMidnightsPassed = 0;
    fRawDaysPassed = 0.0f;
}
}   // namespace f4m_140d1d780

// @f4 0x140d1d810
// Calendar::~Calendar   calendar.cpp:99
namespace f4m_140d1d820 {
extern char* DAT_1458d0ac0;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void Calendar_dtor(char* arg0)
{
    *reinterpret_cast<char**>((arg0 + 0x8)) = 0;
    *reinterpret_cast<char**>((arg0 + 0x10)) = 0;
    *reinterpret_cast<char**>((arg0 + 0x18)) = 0;
    *reinterpret_cast<char**>((arg0 + 0x20)) = 0;
    *reinterpret_cast<char**>((arg0 + 0x28)) = 0;
    *reinterpret_cast<char**>((arg0 + 0x30)) = 0;
    DAT_1458d0ac0 = 0;
}
}   // namespace f4m_140d1d820

// @f4 0x140d1da00
// Calendar::GetSeason   calendar.cpp:240
namespace f4m_140d1da10 {
// Calendar_GetSeason: 132 bytes, no callees.  Q9: provenance unknown, kept by address.
struct D1DA10Value {
    int64_t unk00;
    int64_t unk08;
    int64_t unk10;
    int64_t unk18;
    int64_t unk20;
    int64_t unk28;
    float field;
};

struct D1DA10Owner {
    int64_t unk00;
    int64_t unk08;
    D1DA10Value* ptr;
};

int Calendar_GetSeason(D1DA10Owner* self)
{
    D1DA10Value* p = self->ptr;
    int result = 0;
    int selector;
    if (p)
        selector = static_cast<uint16_t>(static_cast<int64_t>(p->field));
    else
        selector = 8;

    switch (selector) {
    case 1:
    case 2:
    case 12:
        result = 3;
        break;
    case 6:
    case 7:
    case 8:
        result = 1;
        break;
    case 9:
    case 10:
    case 11:
        result = 2;
        break;
    }
    return result;
}
}   // namespace f4m_140d1da10

// @f4 0x140d1dab0
// Calendar::GetDay   calendar.cpp:282
namespace f4m_140d1dac0 {
extern "C" {
    extern float DAT_142d3a630;
}

struct FUN_140d1dac0_Struct {
    uint8_t unk00[0x18];
    void* unk18;
};

struct TargetStruct {
    uint8_t unk00[0x30];
    float val;
};

extern "C" int32_t Calendar_GetDay(FUN_140d1dac0_Struct* self) {
    void* p = self->unk18;

    if (p != nullptr) {
        TargetStruct* target = (TargetStruct*)p;
        return (int32_t)target->val;
    }

    return (int32_t)DAT_142d3a630;
}
}   // namespace f4m_140d1dac0

// @f4 0x140d1daf0
// Calendar::GetDaysPassed   calendar.cpp:297
namespace f4m_140d1db00 {
extern float DAT_142c48d60; // the default

struct FUN_140d1db00_Data
{
    uint8_t unk00[0x30];
    float   value; // 0x30
};

// Reasoned: the data's value (0x28) as an integer, or the default.
struct FUN_140d1db00_Owner
{
    int64_t Calendar_GetDaysPassed() const;

    uint8_t             unk00[0x28];
    FUN_140d1db00_Data* data; // 0x28
};

int64_t FUN_140d1db00_Owner::Calendar_GetDaysPassed() const
{
    if (data)
        return (int64_t)data->value;
    return (int64_t)DAT_142c48d60;
}
}   // namespace f4m_140d1db00

// @f4 0x140d1db90
// Calendar::GetHoursPassedExact   calendar.cpp:322
namespace f4m_140d1dba0 {
extern float DAT_142cb8f90;
extern float DAT_142c48d60;

struct Inner
{
    char pad[0x30];
    float value;
};

struct Owner
{
    char pad[0x28];
    Inner* inner;
};

// Returns the optional child's value scaled by the global factor, with a unit fallback.
float Calendar_GetHoursPassedExact(Owner* self)
{
    if (self->inner) {
        __m128 value = _mm_load_ss(&self->inner->value);
        __m128 scale = _mm_load_ss(&DAT_142cb8f90);
        return _mm_cvtss_f32(_mm_mul_ss(value, scale));
    }
    __m128 fallback = _mm_load_ss(&DAT_142c48d60);
    __m128 scale = _mm_load_ss(&DAT_142cb8f90);
    return _mm_cvtss_f32(_mm_mul_ss(fallback, scale));
}
}   // namespace f4m_140d1dba0

// @f4 0x140d1dbd0
// Calendar::GetDayOfTheWeek   calendar.cpp:337
namespace f4m_140d1dbe0 {
extern float DAT_142c48d60;

struct Value
{
    uint8_t unknown000[0x30];
    float field030;
};

struct Object
{
    uint8_t unknown000[0x28];
    Value* value;
};

uint32_t Calendar_GetDayOfTheWeek(const Object* object)
{
    float value;
    Value* data = object->value;
    if (data != NULL)
        value = data->field030;
    else
        value = DAT_142c48d60;
    int64_t index = static_cast<int64_t>(value);
    return static_cast<uint32_t>(index) % 7;
}
}   // namespace f4m_140d1dbe0

// @f4 0x140d1dc20
// Calendar::GetDayOfWeekString   calendar.cpp:343
namespace f4m_140d1dc30 {
struct DayHolder
{
    uint8_t unknown000[0x30];
    float value;
};

struct Object
{
    uint8_t unknown000[0x28];
    DayHolder* holder;
};

struct DayEntry
{
    uint8_t unknown000[8];
    const char* name;
};

extern float DAT_142c48d60;
extern DayEntry* pGSDay[];

const char* Calendar_GetDayOfWeekString(Object* object)
{
    DayHolder* holder = object->holder;
    float value;
    if (holder != 0)
        value = holder->value;
    else
        value = DAT_142c48d60;

    int64_t raw = (int64_t)value;
    int day = (int)((uint32_t)raw % 7);

    if (day == -1 || day >= 7)
        return "Bad Day";

    return pGSDay[day]->name;
}
}   // namespace f4m_140d1dc30

// @f4 0x140d1e3a0
// Calendar::ComputeDaysbetween   calendar.cpp:354
namespace f4m_140d1e3b0 {
struct TESGlobal
{
	char reserved[0x30];
	float fValue;
};

struct Calendar
{
	char reserved[8];
	TESGlobal* pGameYear;
	TESGlobal* pGameMonth;
	TESGlobal* pGameDay;
	TESGlobal* pGameHour;
	TESGlobal* pGameDaysPassed;
	TESGlobal* pTimeScale;
	unsigned int iMidnightsPassed;
	float fRawDaysPassed;

	int ComputeDaysbetween(int aiday, int aimonth, int aiyear) const; // src: PC_PDB_2019 0x140d1e3b0
};

extern "C" unsigned short Date_GetDaysInMonth(int month); // Date::GetDaysBeforeMonth

int Calendar::ComputeDaysbetween(int aiday, int aimonth, int aiyear) const
{
	if (aiday == 0 && aimonth == 0 && aiyear == 0)
		return 0;

	float fValue = pGameDay->fValue;
	float monthValue = pGameMonth->fValue;
	float yearValue = pGameYear->fValue;
	unsigned short daysInMonth = Date_GetDaysInMonth((char)aimonth);

	if (aiyear == 0)
		aiyear = (int)yearValue;
	if (aimonth == 0)
		aimonth = (int)monthValue;
	if (aiday == 0)
		aiday = (int)fValue;

	int currentYear = (int)yearValue;

	int result;
	if (aiyear == currentYear)
	{
		int targetMonth = (int)monthValue;
		if (aimonth == targetMonth)
		{
			result = (int)fValue - aiday;
		}
		else
		{
			int nextMonth = aimonth + 1;
			result = (int)daysInMonth - aiday;
			while (nextMonth != targetMonth)
			{
				if (nextMonth > 12)
					nextMonth = 1;
				result += Date_GetDaysInMonth((char)nextMonth++);
			}
			if ((__int64)(result) & 1) { result += (int)fValue; } else { result += (int)fValue; }
		}
	}
	else
	{
		int targetMonth = (int)monthValue;
		int dayValue = (int)fValue;
		result = (int)daysInMonth - aiday;
		int nextMonth = aimonth + 1;
		do
		{
			while (nextMonth != targetMonth)
			{
				if (nextMonth > 12)
				{
					++aiyear;
					nextMonth = 1;
				}
				result += Date_GetDaysInMonth((char)nextMonth++);
			}
			++aiyear;
			result += dayValue;
		} while (aiyear != currentYear);
	}
	return result;
}
}   // namespace f4m_140d1e3b0

// @f4 0x140d1e550
// Calendar::GetOrdinalSuffix   calendar.cpp:141
namespace f4m_140d1e560 {
extern "C" void* DAT_1436da9f0;
extern "C" void* DAT_1436daa08;
extern "C" void* DAT_1436daa20;
extern "C" void* DAT_1436daa38;

// Maps the value's tens/units digits to a table.
extern "C" void* Calendar_GetOrdinalSuffix(void* unused, int8_t value)
{
    switch (value % 10)
    {
    case 1:
        return (value % 100 == 11) ? DAT_1436daa38 : DAT_1436da9f0;
    case 2:
        return (value % 100 == 12) ? DAT_1436daa38 : DAT_1436daa08;
    case 3:
        return (value % 100 == 13) ? DAT_1436daa38 : DAT_1436daa20;
    default:
        return DAT_1436daa38;
    }
}
}   // namespace f4m_140d1e560

// @f4 0x140d1e610
// DaysPassed::`anonymous namespace'::QEventSource   calendar.cpp:28
namespace f4m_140d1e620 {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);
extern "C" int atexit_f(void (*function)());

// BSSpinLock as the event source declares it: both words are shared between threads.  src: modding community
struct EventSourceSpinLock {
    EventSourceSpinLock() : owningThread(0), lockCount(0) {}
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
};

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class BSTEventSource_140d1e620 {
public:
    BSTEventSource_140d1e620() : notifying(false) {}
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

extern uint32_t DAT_145a73b78;
extern BSTEventSource_140d1e620 evtSource_f;
void QEventSource_2_destroy_evtSource();

// src: reasoned name (function-local static BSTEventSource<Event> singleton: guarded construction, atexit destructor)
BSTEventSource_140d1e620* GetEventSource_140d1e620()
{
    if (!(DAT_145a73b78 & 1)) {
        DAT_145a73b78 |= 1;
        evtSource_f.BSTEventSource_140d1e620::BSTEventSource_140d1e620();
        atexit_f(QEventSource_2_destroy_evtSource);
    }
    return &evtSource_f;
}
}   // namespace f4m_140d1e620

// @f4 0x140d1e6b0
// DaysPassed::NotifyOfDaysPassed   calendar.cpp:45
namespace f4m_140d1e6c0 {
void* DaysPassed_QEventSource();
void BSTEventSource_Notify(void* apThis, int* apValue);

void DaysPassed_NotifyOfDaysPassed(int aiValue)
{
	int iValue = aiValue;
	BSTEventSource_Notify(DaysPassed_QEventSource(), &iValue);
}
}   // namespace f4m_140d1e6c0

// @f4 0x140d1e6e0
// HourPassed::`anonymous namespace'::QEventSource   calendar.cpp:54
namespace f4m_140d1e6f0 {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);
extern "C" int atexit_f(void (*function)());

// BSSpinLock as the event source declares it: both words are shared between threads.  src: modding community
struct EventSourceSpinLock {
    EventSourceSpinLock() : owningThread(0), lockCount(0) {}
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
};

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class BSTEventSource_140d1e6f0 {
public:
    BSTEventSource_140d1e6f0() : notifying(false) {}
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

extern uint32_t DAT_145a73bd8;
extern BSTEventSource_140d1e6f0 evtSource_2;
void QEventSource_2_destroy_evtSource_2();

// src: reasoned name (function-local static BSTEventSource<Event> singleton: guarded construction, atexit destructor)
BSTEventSource_140d1e6f0* GetEventSource_140d1e6f0()
{
    if (!(DAT_145a73bd8 & 1)) {
        DAT_145a73bd8 |= 1;
        evtSource_2.BSTEventSource_140d1e6f0::BSTEventSource_140d1e6f0();
        atexit_f(QEventSource_2_destroy_evtSource_2);
    }
    return &evtSource_2;
}
}   // namespace f4m_140d1e6f0

// @f4 0x140d1ede0
// BSTEventSource<DaysPassed::Event>::~BSTEventSource<DaysPassed::Event>
namespace f4m_140d1edf0 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace f4m_140d1edf0

// @f4 0x140d1ee80
// BSTEventSource<HourPassed::Event>::~BSTEventSource<HourPassed::Event>
namespace f4m_140d1ee90 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_dtor_2(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace f4m_140d1ee90

// @f4 0x142a9e980
// `anonymous namespace'::`dynamic initializer for 'DaySubTag''   calendar.cpp:425
namespace f4m_142a9e990 {
class BSFixedString;

extern BSFixedString DAT_145a73be8;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_DaySubTag();

// src: The initializer's string literal supplies the name.
void InitializeDayFixedString()
{
    BSFixedString_ctor(&DAT_145a73be8, "Day");
    atexit_f(destroy_DaySubTag);
}
}   // namespace f4m_142a9e990

// @f4 0x142a9e9b0
// `anonymous namespace'::`dynamic initializer for 'Hour12SubTag''   calendar.cpp:430
namespace f4m_142a9e9c0 {
class BSFixedString;

extern BSFixedString DAT_145a73c10;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_Hour12SubTag();

// src: The initializer's string literal supplies the name.
void InitializeHour12FixedString()
{
    BSFixedString_ctor(&DAT_145a73c10, "Hour12");
    atexit_f(destroy_Hour12SubTag);
}
}   // namespace f4m_142a9e9c0

// @f4 0x142a9e9e0
// `anonymous namespace'::`dynamic initializer for 'HourSubTag''   calendar.cpp:429
namespace f4m_142a9e9f0 {
class BSFixedString;

extern BSFixedString DAT_145a73c08;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_HourSubTag();

// src: The initializer's string literal supplies the name.
void InitializeHourFixedString()
{
    BSFixedString_ctor(&DAT_145a73c08, "Hour");
    atexit_f(destroy_HourSubTag);
}
}   // namespace f4m_142a9e9f0

// @f4 0x142a9ea10
// `anonymous namespace'::`dynamic initializer for 'MeridiemSubTag''   calendar.cpp:431
namespace f4m_142a9ea20 {
class BSFixedString;

extern BSFixedString DAT_145a73c18;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_MeridiemSubTag();

// src: The initializer's string literal supplies the name.
void InitializeMeridiemFixedString()
{
    BSFixedString_ctor(&DAT_145a73c18, "Meridiem");
    atexit_f(destroy_MeridiemSubTag);
}
}   // namespace f4m_142a9ea20

// @f4 0x142a9ea40
// `anonymous namespace'::`dynamic initializer for 'MinutesSubTag''   calendar.cpp:432
namespace f4m_142a9ea50 {
class BSFixedString;

extern BSFixedString DAT_145a73c20;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_MinutesSubTag();

// src: The initializer's string literal supplies the name.
void InitializeMinutesFixedString()
{
    BSFixedString_ctor(&DAT_145a73c20, "Minutes");
    atexit_f(destroy_MinutesSubTag);
}
}   // namespace f4m_142a9ea50

// @f4 0x142a9ea70
// `anonymous namespace'::`dynamic initializer for 'MonthSubTag''   calendar.cpp:426
namespace f4m_142a9ea80 {
class BSFixedString;

extern BSFixedString DAT_145a73bf0;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_MonthSubTag();

// src: The initializer's string literal supplies the name.
void InitializeMonthFixedString()
{
    BSFixedString_ctor(&DAT_145a73bf0, "Month");
    atexit_f(destroy_MonthSubTag);
}
}   // namespace f4m_142a9ea80

// @f4 0x142a9eaa0
// `anonymous namespace'::`dynamic initializer for 'MonthWordSubTag''   calendar.cpp:427
namespace f4m_142a9eab0 {
class BSFixedString;

extern BSFixedString DAT_145a73bf8;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_MonthWordSubTag();

// src: The initializer's string literal supplies the name.
void InitializeMonthWordFixedString()
{
    BSFixedString_ctor(&DAT_145a73bf8, "MonthWord");
    atexit_f(destroy_MonthWordSubTag);
}
}   // namespace f4m_142a9eab0

// @f4 0x142a9ead0
// `anonymous namespace'::`dynamic initializer for 'TimeSpanSubTag''   calendar.cpp:433
namespace f4m_142a9eae0 {
class BSFixedString;

extern BSFixedString DAT_145a73c28;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_TimeSpanSubTag();

// src: The initializer's string literal supplies the name.
void InitializeTimeSpanFixedString()
{
    BSFixedString_ctor(&DAT_145a73c28, "TimeSpan");
    atexit_f(destroy_TimeSpanSubTag);
}
}   // namespace f4m_142a9eae0

// @f4 0x142a9eb00
// `anonymous namespace'::`dynamic initializer for 'TimerSubTag''   calendar.cpp:434
namespace f4m_142a9eb10 {
class BSFixedString;

extern BSFixedString DAT_145a73c30;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_TimerSubTag();

// src: The initializer's string literal supplies the name.
void InitializeTimerFixedString()
{
    BSFixedString_ctor(&DAT_145a73c30, "Timer");
    atexit_f(destroy_TimerSubTag);
}
}   // namespace f4m_142a9eb10

// @f4 0x142a9eb30
// `anonymous namespace'::`dynamic initializer for 'WeekdaySubTag''   calendar.cpp:424
namespace f4m_142a9eb40 {
class BSFixedString;

extern BSFixedString DAT_145a73be0;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_WeekdaySubTag();

// src: The initializer's string literal supplies the name.
void InitializeWeekdayFixedString()
{
    BSFixedString_ctor(&DAT_145a73be0, "Weekday");
    atexit_f(destroy_WeekdaySubTag);
}
}   // namespace f4m_142a9eb40

// @f4 0x142a9eb60
// `anonymous namespace'::`dynamic initializer for 'YearSubTag''   calendar.cpp:428
namespace f4m_142a9eb70 {
class BSFixedString;

extern BSFixedString DAT_145a73c00;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_YearSubTag();

// src: The initializer's string literal supplies the name.
void InitializeYearFixedString()
{
    BSFixedString_ctor(&DAT_145a73c00, "Year");
    atexit_f(destroy_YearSubTag);
}
}   // namespace f4m_142a9eb70

// @f4 0x142bd9170
// `anonymous namespace'::`dynamic atexit destructor for 'DaySubTag''
namespace f4m_142bd9180 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a73be8;
void BSFixedString_dtor(void *object);

void destroy_DaySubTag() { BSFixedString_dtor(&DAT_145a73be8); }
}   // namespace f4m_142bd9180

// @f4 0x142bd9180
// `anonymous namespace'::`dynamic atexit destructor for 'Hour12SubTag''
namespace f4m_142bd9190 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a73c10;
void BSFixedString_dtor(void *object);

void destroy_Hour12SubTag() { BSFixedString_dtor(&DAT_145a73c10); }
}   // namespace f4m_142bd9190

// @f4 0x142bd9190
// `anonymous namespace'::`dynamic atexit destructor for 'HourSubTag''
namespace f4m_142bd91a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a73c08;
void BSFixedString_dtor(void *object);

void destroy_HourSubTag() { BSFixedString_dtor(&DAT_145a73c08); }
}   // namespace f4m_142bd91a0

// @f4 0x142bd91a0
// `anonymous namespace'::`dynamic atexit destructor for 'MeridiemSubTag''
namespace f4m_142bd91b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a73c18;
void BSFixedString_dtor(void *object);

void destroy_MeridiemSubTag() { BSFixedString_dtor(&DAT_145a73c18); }
}   // namespace f4m_142bd91b0

// @f4 0x142bd91b0
// `anonymous namespace'::`dynamic atexit destructor for 'MinutesSubTag''
namespace f4m_142bd91c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a73c20;
void BSFixedString_dtor(void *object);

void destroy_MinutesSubTag() { BSFixedString_dtor(&DAT_145a73c20); }
}   // namespace f4m_142bd91c0

// @f4 0x142bd91c0
// `anonymous namespace'::`dynamic atexit destructor for 'MonthSubTag''
namespace f4m_142bd91d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a73bf0;
void BSFixedString_dtor(void *object);

void destroy_MonthSubTag() { BSFixedString_dtor(&DAT_145a73bf0); }
}   // namespace f4m_142bd91d0

// @f4 0x142bd91d0
// `anonymous namespace'::`dynamic atexit destructor for 'MonthWordSubTag''
namespace f4m_142bd91e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a73bf8;
void BSFixedString_dtor(void *object);

void destroy_MonthWordSubTag() { BSFixedString_dtor(&DAT_145a73bf8); }
}   // namespace f4m_142bd91e0

// @f4 0x142bd91e0
// `anonymous namespace'::`dynamic atexit destructor for 'TimeSpanSubTag''
namespace f4m_142bd91f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a73c28;
void BSFixedString_dtor(void *object);

void destroy_TimeSpanSubTag() { BSFixedString_dtor(&DAT_145a73c28); }
}   // namespace f4m_142bd91f0

// @f4 0x142bd91f0
// `anonymous namespace'::`dynamic atexit destructor for 'TimerSubTag''
namespace f4m_142bd9200 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a73c30;
void BSFixedString_dtor(void *object);

void destroy_TimerSubTag() { BSFixedString_dtor(&DAT_145a73c30); }
}   // namespace f4m_142bd9200

// @f4 0x142bd9200
// `anonymous namespace'::`dynamic atexit destructor for 'WeekdaySubTag''
namespace f4m_142bd9210 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a73be0;
void BSFixedString_dtor(void *object);

void destroy_WeekdaySubTag() { BSFixedString_dtor(&DAT_145a73be0); }
}   // namespace f4m_142bd9210

// @f4 0x142bd9210
// `anonymous namespace'::`dynamic atexit destructor for 'YearSubTag''
namespace f4m_142bd9220 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a73c00;
void BSFixedString_dtor(void *object);

void destroy_YearSubTag() { BSFixedString_dtor(&DAT_145a73c00); }
}   // namespace f4m_142bd9220

// @f4 0x142bd9220
// `DaysPassed::`anonymous namespace'::QEventSource'::`2'::`dynamic atexit destructor for 'evtSource''
namespace f4m_142bd9230 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_145a73b58;
extern ElementArray DAT_145a73b40;
extern ElementArray DAT_145a73b28;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void QEventSource_2_destroy_evtSource() {
    DestroyArray(&DAT_145a73b58);
    DestroyArray(&DAT_145a73b40);
    DestroyArray(&DAT_145a73b28);
}
}   // namespace f4m_142bd9230

// @f4 0x142bd9310
// `HourPassed::`anonymous namespace'::QEventSource'::`2'::`dynamic atexit destructor for 'evtSource''
namespace f4m_142bd9320 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_2(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_145a73bb8;
extern ElementArray DAT_145a73ba0;
extern ElementArray DAT_145a73b88;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_2(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void QEventSource_2_destroy_evtSource_2() {
    DestroyArray(&DAT_145a73bb8);
    DestroyArray(&DAT_145a73ba0);
    DestroyArray(&DAT_145a73b88);
}
}   // namespace f4m_142bd9320
