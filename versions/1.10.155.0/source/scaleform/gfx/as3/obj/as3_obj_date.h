#pragma once
#include <math.h>
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/obj/as3_obj_object.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { class ASString; }}
namespace Scaleform { namespace GFx { namespace AS3 { class Object; class VM; class Value; struct ClassInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc { struct ConstValue; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl { class Date; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl { class Date; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl { class Date; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl { class Date; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl {

extern const Scaleform::GFx::AS3::TypeInfo DateTI;
extern const Scaleform::GFx::AS3::ClassInfo DateCI;

}  // namespace fl

namespace Instances {

namespace fl {

class Date : public Scaleform::GFx::AS3::Instances::fl::Object {
public:
    enum MethodID {
        mid_AS3valueOf,
        mid_AS3setTime,
        mid_AS3toString,
        mid_AS3toDateString,
        mid_AS3toTimeString,
        mid_AS3toLocaleString,
        mid_AS3toLocaleDateString,
        mid_AS3toLocaleTimeString,
        mid_AS3toUTCString,
        mid_AS3getUTCFullYear,
        mid_AS3getUTCMonth,
        mid_AS3getUTCDate,
        mid_AS3getUTCDay,
        mid_AS3getUTCHours,
        mid_AS3getUTCMinutes,
        mid_AS3getUTCSeconds,
        mid_AS3getUTCMilliseconds,
        mid_AS3getFullYear,
        mid_AS3getMonth,
        mid_AS3getDate,
        mid_AS3getDay,
        mid_AS3getHours,
        mid_AS3getMinutes,
        mid_AS3getSeconds,
        mid_AS3getMilliseconds,
        mid_AS3getTimezoneOffset,
        mid_AS3getTime,
        mid_AS3setFullYear,
        mid_AS3setMonth,
        mid_AS3setDate,
        mid_AS3setHours,
        mid_AS3setMinutes,
        mid_AS3setSeconds,
        mid_AS3setMilliseconds,
        mid_AS3setUTCFullYear,
        mid_AS3setUTCMonth,
        mid_AS3setUTCDate,
        mid_AS3setUTCHours,
        mid_AS3setUTCMinutes,
        mid_AS3setUTCSeconds,
        mid_AS3setUTCMilliseconds,
        mid_fullYearGet,
        mid_fullYearSet,
        mid_monthGet,
        mid_monthSet,
        mid_dateGet,
        mid_dateSet,
        mid_hoursGet,
        mid_hoursSet,
        mid_minutesGet,
        mid_minutesSet,
        mid_secondsGet,
        mid_secondsSet,
        mid_millisecondsGet,
        mid_millisecondsSet,
        mid_fullYearUTCGet,
        mid_fullYearUTCSet,
        mid_monthUTCGet,
        mid_monthUTCSet,
        mid_dateUTCGet,
        mid_dateUTCSet,
        mid_hoursUTCGet,
        mid_hoursUTCSet,
        mid_minutesUTCGet,
        mid_minutesUTCSet,
        mid_secondsUTCGet,
        mid_secondsUTCSet,
        mid_millisecondsUTCGet,
        mid_millisecondsUTCSet,
        mid_timeGet,
        mid_timeSet,
        mid_timezoneOffsetGet,
        mid_dayGet,
        mid_dayUTCGet,
    };
    enum TimeEntry {
        Time_Hour,
        Time_Minute,
        Time_Second,
        Time_Ms,
        Time_Entry_Count,
    };
    enum DateEntry {
        Date_Year,
        Date_Month,
        Date_Day,
        Date_Entry_Count,
    };
    struct TimeHolder {
        TimeHolder(double, double);
        double MakeDate() const;
        double Entries[4];  // 0x0
    private:
        double Day;  // 0x20
        double TZA;  // 0x28
    };
    struct DateHolder {
        DateHolder(double, double);
        double MakeDate() const;
        double Entries[3];  // 0x0
    private:
        double TimeInDay;  // 0x18
        double TZA;  // 0x20
    };
    struct Parser {
        enum StringType {
            String_Invalid,
            String_Month,
            String_WeekDay,
            String_GMT,
            String_UTC,
            String_AM,
            String_PM,
        };
        Parser(const char *);
        double MakeDate(int) const;
    private:
        static const char * skipWhitespace(const char *);
        static const char * scanUnsignedInt(const char *, int *);
        static bool isDigit(char c) { return c >= '0' && c <= '9'; }
        static const char * scanTextString(const char * str) {
            while (*str > ' ' && *str != ',' && *str != '-')
                ++str;
            return str;
        }

        static Scaleform::GFx::AS3::Instances::fl::Date::Parser::StringType interpretDateString(const char *, __int64, int *);
    public:
        bool Valid;  // 0x0
        bool HasYear;  // 0x1
        bool HasMonth;  // 0x2
        bool HasDay;  // 0x3
        bool HasTime;  // 0x4
        bool HasTZA;  // 0x5
        int Month;  // 0x8
        int Day;  // 0xc
        int Year;  // 0x10
        int DayOfWeek;  // 0x14
        int TZA;  // 0x18
        int Hour;  // 0x1c
        int Minute;  // 0x20
        int Sec;  // 0x24
    };
    typedef Scaleform::GFx::AS3::Instances::fl::Date SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl::Date ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl::Date TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl::Date;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl::DateTI; }
protected:
    Date(Scaleform::GFx::AS3::InstanceTraits::Traits &);
    virtual void AS3Constructor(unsigned int, const Scaleform::GFx::AS3::Value *);
    void UpdateLocal();
    void UpdateGMT();
    void SetDate(__int64);
public:
    double LocalTime() const { return static_cast<double>(GetLocalTZA()) + TimeValue; }
    double AS3valueOf();
    void AS3valueOf(double &);
    double AS3setTime(double);
    void AS3setTime(double &, double);
    Scaleform::GFx::ASString AS3toString();
    void AS3toString(Scaleform::GFx::ASString &);
    Scaleform::GFx::ASString AS3toDateString();
    void AS3toDateString(Scaleform::GFx::ASString &);
    Scaleform::GFx::ASString AS3toTimeString();
    void AS3toTimeString(Scaleform::GFx::ASString &);
    Scaleform::GFx::ASString AS3toLocaleString();
    void AS3toLocaleString(Scaleform::GFx::ASString &);
    Scaleform::GFx::ASString AS3toLocaleDateString();
    void AS3toLocaleDateString(Scaleform::GFx::ASString &);
    Scaleform::GFx::ASString AS3toLocaleTimeString();
    void AS3toLocaleTimeString(Scaleform::GFx::ASString &);
    Scaleform::GFx::ASString AS3toUTCString();
    void AS3toUTCString(Scaleform::GFx::ASString &);
    double AS3getUTCFullYear();
    void AS3getUTCFullYear(double &);
    double AS3getUTCMonth();
    void AS3getUTCMonth(double &);
    double AS3getUTCDate();
    void AS3getUTCDate(double &);
    double AS3getUTCDay();
    void AS3getUTCDay(double &);
    double AS3getUTCHours();
    void AS3getUTCHours(double &);
    double AS3getUTCMinutes();
    void AS3getUTCMinutes(double &);
    double AS3getUTCSeconds();
    void AS3getUTCSeconds(double &);
    double AS3getUTCMilliseconds();
    void AS3getUTCMilliseconds(double &);
    double AS3getFullYear();
    void AS3getFullYear(double &);
    double AS3getMonth();
    void AS3getMonth(double &);
    double AS3getDate();
    void AS3getDate(double &);
    double AS3getDay();
    void AS3getDay(double &);
    double AS3getHours();
    void AS3getHours(double &);
    double AS3getMinutes();
    void AS3getMinutes(double &);
    double AS3getSeconds();
    void AS3getSeconds(double &);
    double AS3getMilliseconds();
    void AS3getMilliseconds(double &);
    double AS3getTimezoneOffset();
    void AS3getTimezoneOffset(double &);
    double AS3getTime();
    void AS3getTime(double &);
    void AS3setFullYear(Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value * const);
    void AS3setMonth(Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value * const);
    void AS3setDate(Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value * const);
    void AS3setHours(Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value * const);
    void AS3setMinutes(Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value * const);
    void AS3setSeconds(Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value * const);
    void AS3setMilliseconds(Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value * const);
    void AS3setUTCFullYear(Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value * const);
    void AS3setUTCMonth(Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value * const);
    void AS3setUTCDate(Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value * const);
    void AS3setUTCHours(Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value * const);
    void AS3setUTCMinutes(Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value * const);
    void AS3setUTCSeconds(Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value * const);
    void AS3setUTCMilliseconds(Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value * const);
    double fullYearGet();
    void fullYearGet(double &);
    void fullYearSet(double);
    void fullYearSet(const Scaleform::GFx::AS3::Value &, double);
    double monthGet();
    void monthGet(double &);
    void monthSet(double);
    void monthSet(const Scaleform::GFx::AS3::Value &, double);
    double dateGet();
    void dateGet(double &);
    void dateSet(double);
    void dateSet(const Scaleform::GFx::AS3::Value &, double);
    double hoursGet();
    void hoursGet(double &);
    void hoursSet(double);
    void hoursSet(const Scaleform::GFx::AS3::Value &, double);
    double minutesGet();
    void minutesGet(double &);
    void minutesSet(double);
    void minutesSet(const Scaleform::GFx::AS3::Value &, double);
    double secondsGet();
    void secondsGet(double &);
    void secondsSet(double);
    void secondsSet(const Scaleform::GFx::AS3::Value &, double);
    double millisecondsGet();
    void millisecondsGet(double &);
    void millisecondsSet(double);
    void millisecondsSet(const Scaleform::GFx::AS3::Value &, double);
    double fullYearUTCGet();
    void fullYearUTCGet(double &);
    void fullYearUTCSet(double);
    void fullYearUTCSet(const Scaleform::GFx::AS3::Value &, double);
    double monthUTCGet();
    void monthUTCGet(double &);
    void monthUTCSet(double);
    void monthUTCSet(const Scaleform::GFx::AS3::Value &, double);
    double dateUTCGet();
    void dateUTCGet(double &);
    void dateUTCSet(double);
    void dateUTCSet(const Scaleform::GFx::AS3::Value &, double);
    double hoursUTCGet();
    void hoursUTCGet(double &);
    void hoursUTCSet(double);
    void hoursUTCSet(const Scaleform::GFx::AS3::Value &, double);
    double minutesUTCGet();
    void minutesUTCGet(double &);
    void minutesUTCSet(double);
    void minutesUTCSet(const Scaleform::GFx::AS3::Value &, double);
    double secondsUTCGet();
    void secondsUTCGet(double &);
    void secondsUTCSet(double);
    void secondsUTCSet(const Scaleform::GFx::AS3::Value &, double);
    double millisecondsUTCGet();
    void millisecondsUTCGet(double &);
    void millisecondsUTCSet(double);
    void millisecondsUTCSet(const Scaleform::GFx::AS3::Value &, double);
    double timeGet();
    void timeGet(double &);
    void timeSet(double);
    void timeSet(const Scaleform::GFx::AS3::Value &, double);
    double timezoneOffsetGet();
    void timezoneOffsetGet(double &);
    double dayGet();
    void dayGet(double &);
    double dayUTCGet();
    void dayUTCGet(double &);
    static double DayOfTime(double time) { return floor(time / 86400000.0); }
    static double TimeWithinDay(double time) {
        const double result = fmod(time, 86400000.0);
        return result < 0 ? result + 86400000.0 : result;
    }

    static int WeekDay(double);
    static bool IsLeapYear(int);
    static int DaysInYear(int);
    static double DayFromYear(double);
    static double TimeFromYear(double year) {
        return (floor((year - 1969) / 4) + (year - 1970) * 365 - floor((year - 1901) / 100)) * 86400000.0 + floor((year - 1601) / 400) * 86400000.0;
    }

    static double YearFromTime(double);
    static double DayWithinYear(double);
    static int MonthFromTime(double);
    static int MonthFromYearDay(int, int);
    static int DateFromTime(double);
    static double MakeTime(double, double, double, double);
    static double MakeDay(double, double, double);
    static double MakeDate(double adValue, double adValue2) { return adValue * 86400000.0 + adValue2; }
    static double TimeClip(double);
    static double HourFromTime(double);
    static double MinFromTime(double);
    static double SecFromTime(double);
    static double MsFromTime(double);
    static double decodeUTCArgs(unsigned int, const Scaleform::GFx::AS3::Value * const, double);
    static void GetCurrentTimeValue(double *, int *);
    void applyTimeArgs(Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value * const, Scaleform::GFx::AS3::Instances::fl::Date::TimeEntry, double);
    void applyDateArgs(Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value * const, Scaleform::GFx::AS3::Instances::fl::Date::DateEntry, double);
    void applyTimeArg(Scaleform::GFx::AS3::Instances::fl::Date::TimeEntry, double, double);
    void applyDateArg(Scaleform::GFx::AS3::Instances::fl::Date::DateEntry, double, double);
    static unsigned __int64 formatDateTimeString(char *, unsigned __int64, double, int, bool, bool, bool);
    int GetLocalTZA() const;
    static const char * DayNames[7];
    static const char * MonthNames[12];
    static const int Months[2][12];
    int LocalTZA;  // 0x40
    bool UseDST;  // 0x44
    double TimeValue;  // 0x48
};

}  // namespace fl

}  // namespace Instances

namespace InstanceTraits {

namespace fl {

class Date : public Scaleform::GFx::AS3::InstanceTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Instances::fl::Date InstanceType;
    Date(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl::Date> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl::Date &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Date> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl::Date &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[74];
    static const Scaleform::GFx::AS3::TypeInfo * tit[90];
};

}  // namespace fl

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl {

class Date : public Scaleform::GFx::AS3::ClassTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Classes::fl::Date ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl::Date InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl::Date InstanceType;
    Date(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[2];
    static const Scaleform::GFx::AS3::TypeInfo * tit[10];
    static const Scaleform::GFx::AS3::Abc::ConstValue dva[6];
};

}  // namespace fl

}  // namespace ClassTraits

namespace Classes {

namespace fl {

class Date : public Scaleform::GFx::AS3::Class {
public:
    enum MethodID {
        mid_parse,
        mid_UTC,
    };
    typedef Scaleform::GFx::AS3::Classes::fl::Date SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl::Date ClassType;
    friend class Scaleform::GFx::AS3::ClassTraits::fl::Date;
private:
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl::DateTI; }
    Date(Scaleform::GFx::AS3::ClassTraits::Traits &);
    Scaleform::GFx::AS3::Classes::fl::Date & GetSelf();
    virtual void Call(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value * const);
    virtual Scaleform::Pickable<Scaleform::GFx::AS3::Object> MakePrototype() const;
public:
    double parse(const Scaleform::GFx::AS3::Value &);
    void parse(double &, const Scaleform::GFx::AS3::Value &);
    void UTC(Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value * const);
};

}  // namespace fl

}  // namespace Classes

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
