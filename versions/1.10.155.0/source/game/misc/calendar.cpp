#include "f4_common.h"
#include "BSTArray.h"
#include <xmmintrin.h>
#include <math.h>
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140d1d6b0
// DaysPassed::RegisterSink   calendar.cpp:35
namespace f4m_140d1d6c0 {
struct Object;
struct Owner;
Owner* DaysPassed_QEventSource(Object* object);
void BSTEventSource_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void DaysPassed_RegisterSink(Object* object)
{
    BSTEventSource_RegisterSink(DaysPassed_QEventSource(object), object);
}
}   // namespace f4m_140d1d6c0

// @f4 0x140d1d6e0
// DaysPassed::UnregisterSink   calendar.cpp:40
namespace f4m_140d1d6f0 {
struct Object;
struct Owner;
Owner* DaysPassed_QEventSource(Object* object);
void BSTEventSource_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void DaysPassed_UnregisterSink(Object* object)
{
    BSTEventSource_UnregisterSink(DaysPassed_QEventSource(object), object);
}
}   // namespace f4m_140d1d6f0

// @f4 0x140d1d710
// HourPassed::RegisterSink   calendar.cpp:61
namespace f4m_140d1d720 {
struct Object;
struct Owner;
Owner* HourPassed_QEventSource(Object* object);
void BSTEventSource_RegisterSink_2(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void HourPassed_RegisterSink(Object* object)
{
    BSTEventSource_RegisterSink_2(HourPassed_QEventSource(object), object);
}
}   // namespace f4m_140d1d720

// @f4 0x140d1d740
// HourPassed::UnregisterSink   calendar.cpp:66
namespace f4m_140d1d750 {
struct Object;
struct Owner;
Owner* HourPassed_QEventSource(Object* object);
void BSTEventSource_UnregisterSink_2(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void HourPassed_UnregisterSink(Object* object)
{
    BSTEventSource_UnregisterSink_2(HourPassed_QEventSource(object), object);
}
}   // namespace f4m_140d1d750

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

// @f4 0x140d1d9e0
// Calendar::GetYear   calendar.cpp:233
namespace f4m_140d1d9f0 {
// Data record holding a float value at offset 0x30.
struct ValueRecord {
    uint8_t pad[0x30];
    float value;
};

// Wrapper holding an optional record pointer at offset 8.
struct ValueRecordHolder {
    void* vtbl;
    ValueRecord* record;
};

// Returns the record's value truncated to an integer, or 77 when there is no record.
int64_t Calendar_GetYear(ValueRecordHolder* holder)
{
    ValueRecord* record = holder->record;
    if (record)
        return (int64_t)record->value;
    return 77;
}
}   // namespace f4m_140d1d9f0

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

// @f4 0x140d1da90
// Calendar::GetMonth   calendar.cpp:275
namespace f4m_140d1daa0 {
struct FUN_140d1daa0_Data
{
    uint8_t unk00[0x30];
    float   value; // 0x30
};

// Reasoned: the data's value (0x10) as a 16-bit count, or 8 without data.
struct FUN_140d1daa0_Owner
{
    uint32_t Calendar_GetMonth() const;

    uint8_t             unk00[0x10];
    FUN_140d1daa0_Data* data; // 0x10
};

uint32_t FUN_140d1daa0_Owner::Calendar_GetMonth() const
{
    if (data)
        return (uint16_t)data->value;
    return 8;
}
}   // namespace f4m_140d1daa0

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

// @f4 0x140d1dad0
// Calendar::GetHour   calendar.cpp:289
namespace f4m_140d1dae0 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x30.  src: reasoned name
struct Part {
    char unknown000[0x30];
    float value;
};

// An object with an optional part at +0x20.  src: reasoned name
struct Owner {
    char unknown000[0x20];
    Part* part;

    float Calendar_GetHour() const;
};

// The part's value, or the default when there is no part.
float Owner::Calendar_GetHour() const
{
    return part ? part->value : 12.0f;
}
}   // namespace f4m_140d1dae0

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

// @f4 0x140d1db10
// Calendar::GetDaysPassedExact   calendar.cpp:305
namespace f4m_140d1db20 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x30.  src: reasoned name
struct Part {
    char unknown000[0x30];
    float value;
};

// An object with an optional part at +0x28.  src: reasoned name
struct Owner {
    char unknown000[0x28];
    Part* part;

    float Calendar_GetDaysPassedExact() const;
};

// The part's value, or the default when there is no part.
float Owner::Calendar_GetDaysPassedExact() const
{
    return part ? part->value : 1.0f;
}
}   // namespace f4m_140d1db20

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

// @f4 0x140d1dbc0
// Calendar::GetMidnightsPassed   calendar.cpp:329
namespace f4m_140d1dbd0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
};
int Calendar_GetMidnightsPassed(const UnknownRecord* record)
{
    return record->unk38;
}
}   // namespace f4m_140d1dbd0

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

// @f4 0x140d1dc80
// Calendar::GetTimeScale   calendar.cpp:111
namespace f4m_140d1dc90 {
struct Inner_140d1dc90
{
    uint8_t unk00[0x30];
    float value; // 0x30
};

struct Object_140d1dc90
{
    float Calendar_GetTimeScale() const;

    uint8_t unk00[0x30];
    Inner_140d1dc90* inner; // 0x30
};

// Returns the inner object's value.
float Object_140d1dc90::Calendar_GetTimeScale() const
{
    return inner->value;
}
}   // namespace f4m_140d1dc90

// @f4 0x140d1dea0
// Calendar::GetDateFromDaysPassed   calendar.cpp:498
namespace f4m_140d1deb0 {
struct TuningValue {
    char pad00[0x30];
    float value;            // +0x30
};
struct TuningTable {
    void* f00;
    TuningValue* first;         // +0x08
    TuningValue* second;        // +0x10
    TuningValue* third;         // +0x18
    void* f20;
    TuningValue* offset;        // +0x28
};

extern unsigned char g_142c48d60[]; // float default for TuningTable::offset
extern unsigned char g_142d3a630[]; // float default for TuningTable::third
extern unsigned char g_1458d0ac0[]; // TuningTable*
__int64 Date_ctor(int* out, int a, int b, int c);
void Date_dtor(int* obj);
void Date_op_assign(__int64 target, __int64 value);
void Date_op_add(__int64 target, int value);

void Calendar_GetDateFromDaysPassed(__int64 target, float value)
{
    TuningTable* settings = *(TuningTable**)g_1458d0ac0;
    TuningValue* s = settings->first;
    unsigned int first = s ? (unsigned int)(__int64)s->value : 77;     // Q14: float goes through __int64 as in the original
    s = settings->second;
    unsigned int second = s ? (unsigned short)(__int64)s->value : 8;
    s = settings->third;
    float third = s ? s->value : *(float*)g_142d3a630;
    {   // Q14: address-taken local lives in a block that ends before the final call
        int obj;
        Date_op_assign(target, Date_ctor(&obj, (signed char)(int)third, (unsigned short)second, (unsigned short)first));
        Date_dtor(&obj);
    }
    s = (*(TuningTable**)g_1458d0ac0)->offset;
    float offset = s ? s->value : *(float*)g_142c48d60;
    Date_op_add(target, (int)(value - offset));
}
}   // namespace f4m_140d1deb0

// @f4 0x140d1df70
// Calendar::GetHourFromDaysPassed   calendar.cpp:514
namespace f4m_140d1df80 {
float Calendar_GetHourFromDaysPassed(float value)
{
    return fmodf(value, 1.0f) * 24.0f;
}
}   // namespace f4m_140d1df80

// @f4 0x140d1dfa0
// Calendar::GetMinutesFromDaysPassed   calendar.cpp:522
namespace f4m_140d1dfb0 {
extern "C" float DAT_142c48d60;
extern "C" float DAT_142cb8f90;
extern "C" float DAT_142c4b1c0;

float Calendar_GetMinutesFromDaysPassed(float x)
{
    float a = fmodf(x, DAT_142c48d60);
    float b = a * DAT_142cb8f90;
    float c = fmodf(b, DAT_142c48d60);
    return c * DAT_142c4b1c0;
}
}   // namespace f4m_140d1dfb0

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

// @f4 0x140d1e780
// HourPassed::NotifyOfHourPassed   calendar.cpp:71
namespace f4m_140d1e790 {
struct Manager;

// The scratch value the call fills in.  src: reasoned name
struct Scratch {
    void* value;
};

Manager* HourPassed_QEventSource();
void BSTEventSource_Notify_2(Manager* manager, Scratch* scratch);

// Runs the step on the current manager.
void HourPassed_NotifyOfHourPassed()
{
    Scratch scratch;
    BSTEventSource_Notify_2(HourPassed_QEventSource(), &scratch);
}
}   // namespace f4m_140d1e790

// @f4 0x140d1e850
// BSTArray<BSTEventSink<DaysPassed::Event> *,BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<DaysPassed::Event> * const &>   bstarray.inl:1352
namespace f4m_140d1e860 {
// Fills count consecutive pointer slots of an array's heap block, starting at index, with a copy of *value.

void BSTArray_ConstructItems(BSTArrayHeapAllocator* block, uint32_t index, uint32_t count, void* const* value)
{
    void** slot = static_cast<void**>(block->data) + index;
    if (count != 0)
    {
        uint64_t remaining = count;
        do
        {
            new (slot) void*(*value);
            ++slot;
        } while (--remaining != 0);
    }
}
}   // namespace f4m_140d1e860

// @f4 0x140d1e880
// BSTArray<BSTEventSink<HourPassed::Event> *,BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<HourPassed::Event> * const &>   bstarray.inl:1352
namespace f4m_140d1e890 {
// Fills count consecutive pointer slots of an array's heap block, starting at index, with a copy of *value.

void BSTArray_ConstructItems_2(BSTArrayHeapAllocator* block, uint32_t index, uint32_t count, void* const* value)
{
    void** slot = static_cast<void**>(block->data) + index;
    if (count != 0)
    {
        uint64_t remaining = count;
        do
        {
            new (slot) void*(*value);
            ++slot;
        } while (--remaining != 0);
    }
}
}   // namespace f4m_140d1e890

// @f4 0x140d1e8b0
// Find<BSTEventSink<DaysPassed::Event> *,ArrayEqualFunctor<BSTEventSink<DaysPassed::Event> *,BSTEventSink<DaysPassed::Event> *>,BSTArrayHeapAllocator,BSTEventSink<DaysPassed::Event> *>   bstarrayalg.h:197
namespace f4m_140d1e8c0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_f(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140d1e8c0

// @f4 0x140d1e900
// Find<BSTEventSink<DaysPassed::Event> *,BSTArrayHeapAllocator,BSTEventSink<DaysPassed::Event> *>   bstarrayalg.h:220
namespace f4m_140d1e910 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_2(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140d1e910

// @f4 0x140d1e950
// Find<BSTEventSink<HourPassed::Event> *,ArrayEqualFunctor<BSTEventSink<HourPassed::Event> *,BSTEventSink<HourPassed::Event> *>,BSTArrayHeapAllocator,BSTEventSink<HourPassed::Event> *>   bstarrayalg.h:197
namespace f4m_140d1e960 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_3(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140d1e960

// @f4 0x140d1e9a0
// Find<BSTEventSink<HourPassed::Event> *,BSTArrayHeapAllocator,BSTEventSink<HourPassed::Event> *>   bstarrayalg.h:220
namespace f4m_140d1e9b0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_4(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140d1e9b0

// @f4 0x140d1e9f0
// IsInArray<BSTEventSink<DaysPassed::Event> *,ArrayEqualFunctor<BSTEventSink<DaysPassed::Event> *,BSTEventSink<DaysPassed::Event> *>,BSTArrayHeapAllocator,BSTEventSink<DaysPassed::Event> *>   bstarrayalg.h:305
namespace f4m_140d1ea00 {
struct BSTEventSinkDaysPassed_Event;  // BSTEventSink<DaysPassed::Event>

// BSTArray<BSTEventSink<DaysPassed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDaysPassed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<DaysPassed::Event>*, BSTEventSink<DaysPassed::Event>*>: tells whether two items are the same.
struct BSTEventSinkDaysPassed_EventEqualFunctor {
    bool operator()(const BSTEventSinkDaysPassed_Event* a, const BSTEventSinkDaysPassed_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkDaysPassed_EventPtrArray& array, BSTEventSinkDaysPassed_Event*& key, BSTEventSinkDaysPassed_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkDaysPassed_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140d1ea00

// @f4 0x140d1ea50
// IsInArray<BSTEventSink<DaysPassed::Event> *,BSTArrayHeapAllocator,BSTEventSink<DaysPassed::Event> *>   bstarrayalg.h:310
namespace f4m_140d1ea60 {
struct BSTEventSinkDaysPassed_Event;  // BSTEventSink<DaysPassed::Event>

// BSTArray<BSTEventSink<DaysPassed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDaysPassed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkDaysPassed_EventPtrArray& array, BSTEventSinkDaysPassed_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkDaysPassed_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140d1ea60

// @f4 0x140d1eab0
// IsInArray<BSTEventSink<HourPassed::Event> *,ArrayEqualFunctor<BSTEventSink<HourPassed::Event> *,BSTEventSink<HourPassed::Event> *>,BSTArrayHeapAllocator,BSTEventSink<HourPassed::Event> *>   bstarrayalg.h:305
namespace f4m_140d1eac0 {
struct BSTEventSinkHourPassed_Event;  // BSTEventSink<HourPassed::Event>

// BSTArray<BSTEventSink<HourPassed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkHourPassed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<HourPassed::Event>*, BSTEventSink<HourPassed::Event>*>: tells whether two items are the same.
struct BSTEventSinkHourPassed_EventEqualFunctor {
    bool operator()(const BSTEventSinkHourPassed_Event* a, const BSTEventSinkHourPassed_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkHourPassed_EventPtrArray& array, BSTEventSinkHourPassed_Event*& key, BSTEventSinkHourPassed_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkHourPassed_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140d1eac0

// @f4 0x140d1eb10
// IsInArray<BSTEventSink<HourPassed::Event> *,BSTArrayHeapAllocator,BSTEventSink<HourPassed::Event> *>   bstarrayalg.h:310
namespace f4m_140d1eb20 {
struct BSTEventSinkHourPassed_Event;  // BSTEventSink<HourPassed::Event>

// BSTArray<BSTEventSink<HourPassed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkHourPassed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkHourPassed_EventPtrArray& array, BSTEventSinkHourPassed_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkHourPassed_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140d1eb20

// @f4 0x140d1eb70
// BSTArray<BSTEventSink<DaysPassed::Event> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<DaysPassed::Event> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140d1eb80 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140d1eb80

// @f4 0x140d1eb90
// BSTArray<BSTEventSink<HourPassed::Event> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<HourPassed::Event> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140d1eba0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_2(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140d1eba0

// @f4 0x140d1ebf0
// BSTEventSource<DaysPassed::Event>::BSTEventSource<DaysPassed::Event>   bstevent.h:126
namespace f4m_140d1ec00 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140D1EC00 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140D1EC00();
};

// Starts unlocked with empty lists.
LockedLists140D1EC00::LockedLists140D1EC00() : flag(false)
{
}
}   // namespace f4m_140d1ec00

// @f4 0x140d1ec60
// BSTEventSource<HourPassed::Event>::BSTEventSource<HourPassed::Event>   bstevent.h:126
namespace f4m_140d1ec70 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140D1EC70 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140D1EC70();
};

// Starts unlocked with empty lists.
LockedLists140D1EC70::LockedLists140D1EC70() : flag(false)
{
}
}   // namespace f4m_140d1ec70

// @f4 0x140d1ed20
// BSTArray<BSTEventSink<DaysPassed::Event> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<DaysPassed::Event> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140d1ed30 {
struct BSTEventSinkDaysPassed_Event;  // BSTEventSink<DaysPassed::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<DaysPassed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDaysPassed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkDaysPassed_EventPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140d1ed30

// @f4 0x140d1ed60
// BSTArray<BSTEventSink<HourPassed::Event> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<HourPassed::Event> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140d1ed70 {
struct BSTEventSinkHourPassed_Event;  // BSTEventSink<HourPassed::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<HourPassed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkHourPassed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkHourPassed_EventPtrArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140d1ed70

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

// @f4 0x140d1eff0
// BSTArray<BSTEventSink<DaysPassed::Event> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140d1f000 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140d1f000

// @f4 0x140d1f050
// BSTArray<BSTEventSink<HourPassed::Event> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140d1f060 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_2(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140d1f060

// @f4 0x140d1f0b0
// BSTArray<BSTEventSink<DaysPassed::Event> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140d1f0c0 {
struct BSTEventSinkDaysPassed_Event;  // BSTEventSink<DaysPassed::Event>

// BSTArray<BSTEventSink<DaysPassed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDaysPassed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkDaysPassed_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkDaysPassed_Event*));
}
}   // namespace f4m_140d1f0c0

// @f4 0x140d1f0f0
// BSTArray<BSTEventSink<HourPassed::Event> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140d1f100 {
struct BSTEventSinkHourPassed_Event;  // BSTEventSink<HourPassed::Event>

// BSTArray<BSTEventSink<HourPassed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkHourPassed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkHourPassed_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkHourPassed_Event*));
}
}   // namespace f4m_140d1f100

// @f4 0x140d1f130
// BSTArray<BSTEventSink<DaysPassed::Event> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140d1f140 {
struct BSTEventSinkDaysPassed_Event;  // BSTEventSink<DaysPassed::Event>

// BSTArray<BSTEventSink<DaysPassed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDaysPassed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkDaysPassed_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140d1f140

// @f4 0x140d1f160
// BSTArray<BSTEventSink<HourPassed::Event> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140d1f170 {
struct BSTEventSinkHourPassed_Event;  // BSTEventSink<HourPassed::Event>

// BSTArray<BSTEventSink<HourPassed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkHourPassed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkHourPassed_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140d1f170

// @f4 0x140d1f190
// BSTArray<BSTEventSink<DaysPassed::Event> *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140d1f1a0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_140d1f1a0

// @f4 0x140d1f1a0
// BSTArray<BSTEventSink<HourPassed::Event> *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140d1f1b0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_2()
{
}
}   // namespace f4m_140d1f1b0

// @f4 0x140d1f1b0
// BSTArray<BSTEventSink<DaysPassed::Event> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140d1f1c0 {
struct BSTEventSinkDaysPassed_Event;  // BSTEventSink<DaysPassed::Event>

// BSTArray<BSTEventSink<DaysPassed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDaysPassed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkDaysPassed_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkDaysPassed_Event*));
}
}   // namespace f4m_140d1f1c0

// @f4 0x140d1f1e0
// BSTArray<BSTEventSink<HourPassed::Event> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140d1f1f0 {
struct BSTEventSinkHourPassed_Event;  // BSTEventSink<HourPassed::Event>

// BSTArray<BSTEventSink<HourPassed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkHourPassed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkHourPassed_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkHourPassed_Event*));
}
}   // namespace f4m_140d1f1f0

// @f4 0x140d1f210
// BSTEventSource<DaysPassed::Event>::Notify   bstevent.h:207
namespace f4m_140d1f220 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140d1f220Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140d1f220Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140d1f220;
class Unknown140d1f220;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140d1f220 {
public:
    virtual ~UnknownSink140d1f220();
    virtual int ProcessEvent(const UnknownEvent140d1f220* event, Unknown140d1f220* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140d1f220 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140d1f220*> sinks;
    BSTArray<UnknownSink140d1f220*> pendingRegisters;
    BSTArray<UnknownSink140d1f220*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify(const UnknownEvent140d1f220* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140d1f220::BSTEventSource_Notify(const UnknownEvent140d1f220* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140d1f220

// @f4 0x140d1f510
// BSTEventSource<HourPassed::Event>::Notify   bstevent.h:207
namespace f4m_140d1f520 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140d1f520Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140d1f520Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140d1f520;
class Unknown140d1f520;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140d1f520 {
public:
    virtual ~UnknownSink140d1f520();
    virtual int ProcessEvent(const UnknownEvent140d1f520* event, Unknown140d1f520* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140d1f520 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140d1f520*> sinks;
    BSTArray<UnknownSink140d1f520*> pendingRegisters;
    BSTArray<UnknownSink140d1f520*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify_2(const UnknownEvent140d1f520* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140d1f520::BSTEventSource_Notify_2(const UnknownEvent140d1f520* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140d1f520

// @f4 0x140d1f810
// BSTEventSource<DaysPassed::Event>::RegisterSink   bstevent.h:131
namespace f4m_140d1f820 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_RegisterSink(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_140d1f820

// @f4 0x140d1f9c0
// BSTEventSource<HourPassed::Event>::RegisterSink   bstevent.h:131
namespace f4m_140d1f9d0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_RegisterSink_2(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_140d1f9d0

// @f4 0x140d1fb70
// BSTArray<BSTEventSink<DaysPassed::Event> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140d1fb80 {
void BSTArray_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140d1fb80

// @f4 0x140d1fbd0
// BSTArray<BSTEventSink<HourPassed::Event> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140d1fbe0 {
void BSTArray_RemoveFast_2(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140d1fbe0

// @f4 0x140d1fc30
// BSTEventSource<DaysPassed::Event>::UnregisterSink   bstevent.h:166
namespace f4m_140d1fc40 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void BSTEventSource_UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140d1fc40

// @f4 0x140d1fdd0
// BSTEventSource<HourPassed::Event>::UnregisterSink   bstevent.h:166
namespace f4m_140d1fde0 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_2(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void BSTEventSource_UnregisterSink_2(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink_2(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_2(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140d1fde0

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
