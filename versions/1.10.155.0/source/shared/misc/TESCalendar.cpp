#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "Setting.h"

// @f4 0x1401e7020
// <lambda_b4f61d57904c0ffecd01dc78c216c0cd>::operator()   setting.h:704
namespace f4m_1401e7030 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int lambda_b4f61d57_op_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_1401e7030

// @f4 0x1401e7080
// <lambda_8070c6ed09f52be4e953113e631d0082>::operator()   setting.h:728
namespace f4m_1401e7090 {
// lambda_8070c6ed_op_call: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item_1401e7090;

class Checker_1401e7090 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item_1401e7090* a_item);  // 20
};

struct Callback_1401e7090 {
    bool*              result;   // 00
    Checker_1401e7090* checker;  // 08

    uint32_t lambda_8070c6ed_op_call(void* a_key, Item_1401e7090* a_item);
};

uint32_t Callback_1401e7090::lambda_8070c6ed_op_call(void* a_key, Item_1401e7090* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace f4m_1401e7090

// @f4 0x1429b3c00
// `dynamic initializer for 'fTimeSpanAfternoonEnd''   tescalendar.cpp:141
namespace f4m_1429b3c10 {
// src: PC_PDB_2019 0x1429b3c10: fTimeSpanAfternoonEnd. One definition, two functions: its dynamic initializer 0x1429b3c10 and its atexit
// destructor 0x142b5b4a0.
SettingT<GameSettingCollection> fTimeSpanAfternoonEnd("fTimeSpanAfternoonEnd", 16.0f);
}   // namespace f4m_1429b3c10

// @f4 0x1429b3c70
// `dynamic initializer for 'fTimeSpanAfternoonStart''   tescalendar.cpp:140
namespace f4m_1429b3c80 {
// src: PC_PDB_2019 0x1429b3c80: fTimeSpanAfternoonStart. One definition, two functions: its dynamic initializer 0x1429b3c80 and its atexit
// destructor 0x142b5b4e0.
SettingT<GameSettingCollection> fTimeSpanAfternoonStart("fTimeSpanAfternoonStart", 12.0f);
}   // namespace f4m_1429b3c80

// @f4 0x1429b3ce0
// `dynamic initializer for 'fTimeSpanEveningEnd''   tescalendar.cpp:144
namespace f4m_1429b3cf0 {
// src: PC_PDB_2019 0x1429b3cf0: fTimeSpanEveningEnd. One definition, two functions: its dynamic initializer 0x1429b3cf0 and its atexit
// destructor 0x142b5b520.
SettingT<GameSettingCollection> fTimeSpanEveningEnd("fTimeSpanEveningEnd", 18.5f);
}   // namespace f4m_1429b3cf0

// @f4 0x1429b3d50
// `dynamic initializer for 'fTimeSpanEveningStart''   tescalendar.cpp:143
namespace f4m_1429b3d60 {
// src: PC_PDB_2019 0x1429b3d60: fTimeSpanEveningStart. One definition, two functions: its dynamic initializer 0x1429b3d60 and its atexit
// destructor 0x142b5b560.
SettingT<GameSettingCollection> fTimeSpanEveningStart("fTimeSpanEveningStart", 16.0f);
}   // namespace f4m_1429b3d60

// @f4 0x1429b3dc0
// `dynamic initializer for 'fTimeSpanMidnightEnd''   tescalendar.cpp:153
namespace f4m_1429b3dd0 {
// src: PC_PDB_2019 0x1429b3dd0: fTimeSpanMidnightEnd. One definition, two functions: its dynamic initializer 0x1429b3dd0 and its atexit
// destructor 0x142b5b5a0.
SettingT<GameSettingCollection> fTimeSpanMidnightEnd("fTimeSpanMidnightEnd", 6.0f);
}   // namespace f4m_1429b3dd0

// @f4 0x1429b3e30
// `dynamic initializer for 'fTimeSpanMidnightStart''   tescalendar.cpp:152
namespace f4m_1429b3e40 {
// src: PC_PDB_2019 0x1429b3e40: fTimeSpanMidnightStart. One definition, two functions: its dynamic initializer 0x1429b3e40 and its atexit
// destructor 0x142b5b5e0.
SettingT<GameSettingCollection> fTimeSpanMidnightStart("fTimeSpanMidnightStart", 0.0f);
}   // namespace f4m_1429b3e40

// @f4 0x1429b3ea0
// `dynamic initializer for 'fTimeSpanMorningEnd''   tescalendar.cpp:138
namespace f4m_1429b3eb0 {
// src: PC_PDB_2019 0x1429b3eb0: fTimeSpanMorningEnd. One definition, two functions: its dynamic initializer 0x1429b3eb0 and its atexit
// destructor 0x142b5b620.
SettingT<GameSettingCollection> fTimeSpanMorningEnd("fTimeSpanMorningEnd", 12.0f);
}   // namespace f4m_1429b3eb0

// @f4 0x1429b3f10
// `dynamic initializer for 'fTimeSpanMorningStart''   tescalendar.cpp:137
namespace f4m_1429b3f20 {
// src: PC_PDB_2019 0x1429b3f20: fTimeSpanMorningStart. One definition, two functions: its dynamic initializer 0x1429b3f20 and its atexit
// destructor 0x142b5b660.
SettingT<GameSettingCollection> fTimeSpanMorningStart("fTimeSpanMorningStart", 9.0f);
}   // namespace f4m_1429b3f20

// @f4 0x1429b3f80
// `dynamic initializer for 'fTimeSpanNightEnd''   tescalendar.cpp:150
namespace f4m_1429b3f90 {
// src: PC_PDB_2019 0x1429b3f90: fTimeSpanNightEnd. One definition, two functions: its dynamic initializer 0x1429b3f90 and its atexit
// destructor 0x142b5b6a0.
SettingT<GameSettingCollection> fTimeSpanNightEnd("fTimeSpanNightEnd", 0.0f);
}   // namespace f4m_1429b3f90

// @f4 0x1429b3ff0
// `dynamic initializer for 'fTimeSpanNightStart''   tescalendar.cpp:149
namespace f4m_1429b4000 {
// src: PC_PDB_2019 0x1429b4000: fTimeSpanNightStart. One definition, two functions: its dynamic initializer 0x1429b4000 and its atexit
// destructor 0x142b5b6e0.
SettingT<GameSettingCollection> fTimeSpanNightStart("fTimeSpanNightStart", 21.0f);
}   // namespace f4m_1429b4000

// @f4 0x1429b4060
// `dynamic initializer for 'fTimeSpanSunriseEnd''   tescalendar.cpp:135
namespace f4m_1429b4070 {
// src: PC_PDB_2019 0x1429b4070: fTimeSpanSunriseEnd. One definition, two functions: its dynamic initializer 0x1429b4070 and its atexit
// destructor 0x142b5b720.
SettingT<GameSettingCollection> fTimeSpanSunriseEnd("fTimeSpanSunriseEnd", 9.0f);
}   // namespace f4m_1429b4070

// @f4 0x1429b40d0
// `dynamic initializer for 'fTimeSpanSunriseStart''   tescalendar.cpp:134
namespace f4m_1429b40e0 {
// src: PC_PDB_2019 0x1429b40e0: fTimeSpanSunriseStart. One definition, two functions: its dynamic initializer 0x1429b40e0 and its atexit
// destructor 0x142b5b760.
SettingT<GameSettingCollection> fTimeSpanSunriseStart("fTimeSpanSunriseStart", 6.0f);
}   // namespace f4m_1429b40e0

// @f4 0x1429b4140
// `dynamic initializer for 'fTimeSpanSunsetEnd''   tescalendar.cpp:147
namespace f4m_1429b4150 {
// src: PC_PDB_2019 0x1429b4150: fTimeSpanSunsetEnd. One definition, two functions: its dynamic initializer 0x1429b4150 and its atexit
// destructor 0x142b5b7a0.
SettingT<GameSettingCollection> fTimeSpanSunsetEnd("fTimeSpanSunsetEnd", 21.0f);
}   // namespace f4m_1429b4150

// @f4 0x1429b41b0
// `dynamic initializer for 'fTimeSpanSunsetStart''   tescalendar.cpp:146
namespace f4m_1429b41c0 {
// src: PC_PDB_2019 0x1429b41c0: fTimeSpanSunsetStart. One definition, two functions: its dynamic initializer 0x1429b41c0 and its atexit
// destructor 0x142b5b7e0.
SettingT<GameSettingCollection> fTimeSpanSunsetStart("fTimeSpanSunsetStart", 18.0f);
}   // namespace f4m_1429b41c0

// @f4 0x1429b4220
// `dynamic initializer for 'sDayFriday''   tescalendar.cpp:56
namespace f4m_1429b4230 {
// src: PC_PDB_2019 0x1429b4230: sDayFriday. One definition, two functions: its dynamic initializer 0x1429b4230 and its atexit
// destructor 0x142b5b820.
SettingT<GameSettingCollection> sDayFriday("sDayFriday", "Fredas");
}   // namespace f4m_1429b4230

// @f4 0x1429b4280
// `dynamic initializer for 'sDayMonday''   tescalendar.cpp:52
namespace f4m_1429b4290 {
// src: PC_PDB_2019 0x1429b4290: sDayMonday. One definition, two functions: its dynamic initializer 0x1429b4290 and its atexit
// destructor 0x142b5b860.
SettingT<GameSettingCollection> sDayMonday("sDayMonday", "Morndas");
}   // namespace f4m_1429b4290

// @f4 0x1429b42e0
// `dynamic initializer for 'sDaySaturday''   tescalendar.cpp:57
namespace f4m_1429b42f0 {
// src: PC_PDB_2019 0x1429b42f0: sDaySaturday. One definition, two functions: its dynamic initializer 0x1429b42f0 and its atexit
// destructor 0x142b5b8a0.
SettingT<GameSettingCollection> sDaySaturday("sDaySaturday", "Loredas");
}   // namespace f4m_1429b42f0

// @f4 0x1429b4340
// `dynamic initializer for 'sDaySunday''   tescalendar.cpp:51
namespace f4m_1429b4350 {
// src: PC_PDB_2019 0x1429b4350: sDaySunday. One definition, two functions: its dynamic initializer 0x1429b4350 and its atexit
// destructor 0x142b5b8e0.
SettingT<GameSettingCollection> sDaySunday("sDaySunday", "Sundas");
}   // namespace f4m_1429b4350

// @f4 0x1429b43a0
// `dynamic initializer for 'sDayThursday''   tescalendar.cpp:55
namespace f4m_1429b43b0 {
// src: PC_PDB_2019 0x1429b43b0: sDayThursday. One definition, two functions: its dynamic initializer 0x1429b43b0 and its atexit
// destructor 0x142b5b920.
SettingT<GameSettingCollection> sDayThursday("sDayThursday", "Turdas");
}   // namespace f4m_1429b43b0

// @f4 0x1429b4400
// `dynamic initializer for 'sDayTuesday''   tescalendar.cpp:53
namespace f4m_1429b4410 {
// src: PC_PDB_2019 0x1429b4410: sDayTuesday. One definition, two functions: its dynamic initializer 0x1429b4410 and its atexit
// destructor 0x142b5b960.
SettingT<GameSettingCollection> sDayTuesday("sDayTuesday", "Tirdas");
}   // namespace f4m_1429b4410

// @f4 0x1429b4460
// `dynamic initializer for 'sDayWednesday''   tescalendar.cpp:54
namespace f4m_1429b4470 {
// src: PC_PDB_2019 0x1429b4470: sDayWednesday. One definition, two functions: its dynamic initializer 0x1429b4470 and its atexit
// destructor 0x142b5b9a0.
SettingT<GameSettingCollection> sDayWednesday("sDayWednesday", "Middas");
}   // namespace f4m_1429b4470

// @f4 0x1429b44c0
// `dynamic initializer for 'sDefaultOrdSuffix''   tescalendar.cpp:130
namespace f4m_1429b44d0 {
// src: PC_PDB_2019 0x1429b44d0: sDefaultOrdSuffix. One definition, two functions: its dynamic initializer 0x1429b44d0 and its atexit
// destructor 0x142b5b9e0.
SettingT<GameSettingCollection> sDefaultOrdSuffix("sDefaultOrdSuffix", "th");
}   // namespace f4m_1429b44d0

// @f4 0x1429b4520
// `dynamic initializer for 'sFirstOrdSuffix''   tescalendar.cpp:127
namespace f4m_1429b4530 {
// src: PC_PDB_2019 0x1429b4530: sFirstOrdSuffix. One definition, two functions: its dynamic initializer 0x1429b4530 and its atexit
// destructor 0x142b5ba20.
SettingT<GameSettingCollection> sFirstOrdSuffix("sFirstOrdSuffix", "st");
}   // namespace f4m_1429b4530

// @f4 0x1429b4580
// `dynamic initializer for 'sHolidayEmperorsBirthday''   tescalendar.cpp:82
namespace f4m_1429b4590 {
// src: PC_PDB_2019 0x1429b4590: sHolidayEmperorsBirthday. One definition, two functions: its dynamic initializer 0x1429b4590 and its atexit
// destructor 0x142b5ba60.
SettingT<GameSettingCollection> sHolidayEmperorsBirthday("sHolidayEmperorsBirthday", "Emperor's Birthday");
}   // namespace f4m_1429b4590

// @f4 0x1429b45e0
// `dynamic initializer for 'sHolidayFirstPlanting''   tescalendar.cpp:73
namespace f4m_1429b45f0 {
// src: PC_PDB_2019 0x1429b45f0: sHolidayFirstPlanting. One definition, two functions: its dynamic initializer 0x1429b45f0 and its atexit
// destructor 0x142b5baa0.
SettingT<GameSettingCollection> sHolidayFirstPlanting("sHolidayFirstPlanting", "First Planting");
}   // namespace f4m_1429b45f0

// @f4 0x1429b4640
// `dynamic initializer for 'sHolidayHarvestsEnd''   tescalendar.cpp:79
namespace f4m_1429b4650 {
// src: PC_PDB_2019 0x1429b4650: sHolidayHarvestsEnd. One definition, two functions: its dynamic initializer 0x1429b4650 and its atexit
// destructor 0x142b5bae0.
SettingT<GameSettingCollection> sHolidayHarvestsEnd("sHolidayHarvestsEnd", "Harvest's End");
}   // namespace f4m_1429b4650

// @f4 0x1429b46a0
// `dynamic initializer for 'sHolidayJestersDay''   tescalendar.cpp:74
namespace f4m_1429b46b0 {
// src: PC_PDB_2019 0x1429b46b0: sHolidayJestersDay. One definition, two functions: its dynamic initializer 0x1429b46b0 and its atexit
// destructor 0x142b5bb20.
SettingT<GameSettingCollection> sHolidayJestersDay("sHolidayJestersDay", "Jester's Day");
}   // namespace f4m_1429b46b0

// @f4 0x1429b4700
// `dynamic initializer for 'sHolidayMerchantsFestival''   tescalendar.cpp:77
namespace f4m_1429b4710 {
// src: PC_PDB_2019 0x1429b4710: sHolidayMerchantsFestival. One definition, two functions: its dynamic initializer 0x1429b4710 and its atexit
// destructor 0x142b5bb60.
SettingT<GameSettingCollection> sHolidayMerchantsFestival("sHolidayMerchantsFestival", "Merchant's Festival");
}   // namespace f4m_1429b4710

// @f4 0x1429b4760
// `dynamic initializer for 'sHolidayMidYearCelebration''   tescalendar.cpp:76
namespace f4m_1429b4770 {
// src: PC_PDB_2019 0x1429b4770: sHolidayMidYearCelebration. One definition, two functions: its dynamic initializer 0x1429b4770 and its atexit
// destructor 0x142b5bba0.
SettingT<GameSettingCollection> sHolidayMidYearCelebration("sHolidayMidYearCelebration", "Mid Year Celebration");
}   // namespace f4m_1429b4770

// @f4 0x1429b47c0
// `dynamic initializer for 'sHolidayNewLifeFestival''   tescalendar.cpp:71
namespace f4m_1429b47d0 {
// src: PC_PDB_2019 0x1429b47d0: sHolidayNewLifeFestival. One definition, two functions: its dynamic initializer 0x1429b47d0 and its atexit
// destructor 0x142b5bbe0.
SettingT<GameSettingCollection> sHolidayNewLifeFestival("sHolidayNewLifeFestival", "New Life Festival");
}   // namespace f4m_1429b47d0

// @f4 0x1429b4820
// `dynamic initializer for 'sHolidayNorthWindsPrayer''   tescalendar.cpp:84
namespace f4m_1429b4830 {
// src: PC_PDB_2019 0x1429b4830: sHolidayNorthWindsPrayer. One definition, two functions: its dynamic initializer 0x1429b4830 and its atexit
// destructor 0x142b5bc20.
SettingT<GameSettingCollection> sHolidayNorthWindsPrayer("sHolidayNorthWindsPrayer", "North Wind's Prayer");
}   // namespace f4m_1429b4830

// @f4 0x1429b4880
// `dynamic initializer for 'sHolidayOldLifeFestival''   tescalendar.cpp:85
namespace f4m_1429b4890 {
// src: PC_PDB_2019 0x1429b4890: sHolidayOldLifeFestival. One definition, two functions: its dynamic initializer 0x1429b4890 and its atexit
// destructor 0x142b5bc60.
SettingT<GameSettingCollection> sHolidayOldLifeFestival("sHolidayOldLifeFestival", "Old Life Festival");
}   // namespace f4m_1429b4890

// @f4 0x1429b48e0
// `dynamic initializer for 'sHolidaySecondPlanting''   tescalendar.cpp:75
namespace f4m_1429b48f0 {
// src: PC_PDB_2019 0x1429b48f0: sHolidaySecondPlanting. One definition, two functions: its dynamic initializer 0x1429b48f0 and its atexit
// destructor 0x142b5bca0.
SettingT<GameSettingCollection> sHolidaySecondPlanting("sHolidaySecondPlanting", "Second Planting");
}   // namespace f4m_1429b48f0

// @f4 0x1429b4940
// `dynamic initializer for 'sHolidaySouthWindsPrayer''   tescalendar.cpp:72
namespace f4m_1429b4950 {
// src: PC_PDB_2019 0x1429b4950: sHolidaySouthWindsPrayer. One definition, two functions: its dynamic initializer 0x1429b4950 and its atexit
// destructor 0x142b5bce0.
SettingT<GameSettingCollection> sHolidaySouthWindsPrayer("sHolidaySouthWindsPrayer", "South Wind's Prayer");
}   // namespace f4m_1429b4950

// @f4 0x1429b49a0
// `dynamic initializer for 'sHolidaySunsRest''   tescalendar.cpp:78
namespace f4m_1429b49b0 {
// src: PC_PDB_2019 0x1429b49b0: sHolidaySunsRest. One definition, two functions: its dynamic initializer 0x1429b49b0 and its atexit
// destructor 0x142b5bd20.
SettingT<GameSettingCollection> sHolidaySunsRest("sHolidaySunsRest", "Sun's Rest");
}   // namespace f4m_1429b49b0

// @f4 0x1429b4a00
// `dynamic initializer for 'sHolidayTalesAndTallows''   tescalendar.cpp:80
namespace f4m_1429b4a10 {
// src: PC_PDB_2019 0x1429b4a10: sHolidayTalesAndTallows. One definition, two functions: its dynamic initializer 0x1429b4a10 and its atexit
// destructor 0x142b5bd60.
SettingT<GameSettingCollection> sHolidayTalesAndTallows("sHolidayTalesAndTallows", "Tales and Tallows");
}   // namespace f4m_1429b4a10

// @f4 0x1429b4a60
// `dynamic initializer for 'sHolidayWarriorsFestival''   tescalendar.cpp:83
namespace f4m_1429b4a70 {
// src: PC_PDB_2019 0x1429b4a70: sHolidayWarriorsFestival. One definition, two functions: its dynamic initializer 0x1429b4a70 and its atexit
// destructor 0x142b5bda0.
SettingT<GameSettingCollection> sHolidayWarriorsFestival("sHolidayWarriorsFestival", "Warrior's Festival");
}   // namespace f4m_1429b4a70

// @f4 0x1429b4ac0
// `dynamic initializer for 'sHolidayWitchesFestival''   tescalendar.cpp:81
namespace f4m_1429b4ad0 {
// src: PC_PDB_2019 0x1429b4ad0: sHolidayWitchesFestival. One definition, two functions: its dynamic initializer 0x1429b4ad0 and its atexit
// destructor 0x142b5bde0.
SettingT<GameSettingCollection> sHolidayWitchesFestival("sHolidayWitchesFestival", "Witches' Festival");
}   // namespace f4m_1429b4ad0

// @f4 0x1429b4b20
// `dynamic initializer for 'sMonthApril''   tescalendar.cpp:24
namespace f4m_1429b4b30 {
// src: PC_PDB_2019 0x1429b4b30: sMonthApril. One definition, two functions: its dynamic initializer 0x1429b4b30 and its atexit
// destructor 0x142b5be20.
SettingT<GameSettingCollection> sMonthApril("sMonthApril", "Rains Hand");
}   // namespace f4m_1429b4b30

// @f4 0x1429b4b80
// `dynamic initializer for 'sMonthAugust''   tescalendar.cpp:28
namespace f4m_1429b4b90 {
// src: PC_PDB_2019 0x1429b4b90: sMonthAugust. One definition, two functions: its dynamic initializer 0x1429b4b90 and its atexit
// destructor 0x142b5be60.
SettingT<GameSettingCollection> sMonthAugust("sMonthAugust", "Last Seed");
}   // namespace f4m_1429b4b90

// @f4 0x1429b4be0
// `dynamic initializer for 'sMonthDecember''   tescalendar.cpp:32
namespace f4m_1429b4bf0 {
// src: PC_PDB_2019 0x1429b4bf0: sMonthDecember. One definition, two functions: its dynamic initializer 0x1429b4bf0 and its atexit
// destructor 0x142b5bea0.
SettingT<GameSettingCollection> sMonthDecember("sMonthDecember", "Evening Star");
}   // namespace f4m_1429b4bf0

// @f4 0x1429b4c40
// `dynamic initializer for 'sMonthFebruary''   tescalendar.cpp:22
namespace f4m_1429b4c50 {
// src: PC_PDB_2019 0x1429b4c50: sMonthFebruary. One definition, two functions: its dynamic initializer 0x1429b4c50 and its atexit
// destructor 0x142b5bee0.
SettingT<GameSettingCollection> sMonthFebruary("sMonthFebruary", "Sun's Dawn");
}   // namespace f4m_1429b4c50

// @f4 0x1429b4ca0
// `dynamic initializer for 'sMonthJanuary''   tescalendar.cpp:21
namespace f4m_1429b4cb0 {
// src: PC_PDB_2019 0x1429b4cb0: sMonthJanuary. One definition, two functions: its dynamic initializer 0x1429b4cb0 and its atexit
// destructor 0x142b5bf20.
SettingT<GameSettingCollection> sMonthJanuary("sMonthJanuary", "Morning Star");
}   // namespace f4m_1429b4cb0

// @f4 0x1429b4d00
// `dynamic initializer for 'sMonthJuly''   tescalendar.cpp:27
namespace f4m_1429b4d10 {
// src: PC_PDB_2019 0x1429b4d10: sMonthJuly. One definition, two functions: its dynamic initializer 0x1429b4d10 and its atexit
// destructor 0x142b5bf60.
SettingT<GameSettingCollection> sMonthJuly("sMonthJuly", "Sun's Height");
}   // namespace f4m_1429b4d10

// @f4 0x1429b4d60
// `dynamic initializer for 'sMonthJune''   tescalendar.cpp:26
namespace f4m_1429b4d70 {
// src: PC_PDB_2019 0x1429b4d70: sMonthJune. One definition, two functions: its dynamic initializer 0x1429b4d70 and its atexit
// destructor 0x142b5bfa0.
SettingT<GameSettingCollection> sMonthJune("sMonthJune", "Mid Year");
}   // namespace f4m_1429b4d70

// @f4 0x1429b4dc0
// `dynamic initializer for 'sMonthMarch''   tescalendar.cpp:23
namespace f4m_1429b4dd0 {
// src: PC_PDB_2019 0x1429b4dd0: sMonthMarch. One definition, two functions: its dynamic initializer 0x1429b4dd0 and its atexit
// destructor 0x142b5bfe0.
SettingT<GameSettingCollection> sMonthMarch("sMonthMarch", "First Seed");
}   // namespace f4m_1429b4dd0

// @f4 0x1429b4e20
// `dynamic initializer for 'sMonthMay''   tescalendar.cpp:25
namespace f4m_1429b4e30 {
// src: PC_PDB_2019 0x1429b4e30: sMonthMay. One definition, two functions: its dynamic initializer 0x1429b4e30 and its atexit
// destructor 0x142b5c020.
SettingT<GameSettingCollection> sMonthMay("sMonthMay", "Second Seed");
}   // namespace f4m_1429b4e30

// @f4 0x1429b4e80
// `dynamic initializer for 'sMonthNovember''   tescalendar.cpp:31
namespace f4m_1429b4e90 {
// src: PC_PDB_2019 0x1429b4e90: sMonthNovember. One definition, two functions: its dynamic initializer 0x1429b4e90 and its atexit
// destructor 0x142b5c060.
SettingT<GameSettingCollection> sMonthNovember("sMonthNovember", "Sun's Dusk");
}   // namespace f4m_1429b4e90

// @f4 0x1429b4ee0
// `dynamic initializer for 'sMonthOctober''   tescalendar.cpp:30
namespace f4m_1429b4ef0 {
// src: PC_PDB_2019 0x1429b4ef0: sMonthOctober. One definition, two functions: its dynamic initializer 0x1429b4ef0 and its atexit
// destructor 0x142b5c0a0.
SettingT<GameSettingCollection> sMonthOctober("sMonthOctober", "Frost Fall");
}   // namespace f4m_1429b4ef0

// @f4 0x1429b4f40
// `dynamic initializer for 'sMonthSeptember''   tescalendar.cpp:29
namespace f4m_1429b4f50 {
// src: PC_PDB_2019 0x1429b4f50: sMonthSeptember. One definition, two functions: its dynamic initializer 0x1429b4f50 and its atexit
// destructor 0x142b5c0e0.
SettingT<GameSettingCollection> sMonthSeptember("sMonthSeptember", "Heart Fire");
}   // namespace f4m_1429b4f50

// @f4 0x1429b4fa0
// `dynamic initializer for 'sSeasonFall''   tescalendar.cpp:110
namespace f4m_1429b4fb0 {
// src: PC_PDB_2019 0x1429b4fb0: sSeasonFall. One definition, two functions: its dynamic initializer 0x1429b4fb0 and its atexit
// destructor 0x142b5c120.
SettingT<GameSettingCollection> sSeasonFall("sSeasonFall", "Fall");
}   // namespace f4m_1429b4fb0

// @f4 0x1429b5000
// `dynamic initializer for 'sSeasonSpring''   tescalendar.cpp:108
namespace f4m_1429b5010 {
// src: PC_PDB_2019 0x1429b5010: sSeasonSpring. One definition, two functions: its dynamic initializer 0x1429b5010 and its atexit
// destructor 0x142b5c160.
SettingT<GameSettingCollection> sSeasonSpring("sSeasonSpring", "Spring");
}   // namespace f4m_1429b5010

// @f4 0x1429b5060
// `dynamic initializer for 'sSeasonSummer''   tescalendar.cpp:109
namespace f4m_1429b5070 {
// src: PC_PDB_2019 0x1429b5070: sSeasonSummer. One definition, two functions: its dynamic initializer 0x1429b5070 and its atexit
// destructor 0x142b5c1a0.
SettingT<GameSettingCollection> sSeasonSummer("sSeasonSummer", "Summer");
}   // namespace f4m_1429b5070

// @f4 0x1429b50c0
// `dynamic initializer for 'sSeasonWinter''   tescalendar.cpp:111
namespace f4m_1429b50d0 {
// src: PC_PDB_2019 0x1429b50d0: sSeasonWinter. One definition, two functions: its dynamic initializer 0x1429b50d0 and its atexit
// destructor 0x142b5c1e0.
SettingT<GameSettingCollection> sSeasonWinter("sSeasonWinter", "Winter");
}   // namespace f4m_1429b50d0

// @f4 0x1429b5120
// `dynamic initializer for 'sSecondOrdSuffix''   tescalendar.cpp:128
namespace f4m_1429b5130 {
// src: PC_PDB_2019 0x1429b5130: sSecondOrdSuffix. One definition, two functions: its dynamic initializer 0x1429b5130 and its atexit
// destructor 0x142b5c220.
SettingT<GameSettingCollection> sSecondOrdSuffix("sSecondOrdSuffix", "nd");
}   // namespace f4m_1429b5130

// @f4 0x1429b5180
// `dynamic initializer for 'sThirdOrdSuffix''   tescalendar.cpp:129
namespace f4m_1429b5190 {
// src: PC_PDB_2019 0x1429b5190: sThirdOrdSuffix. One definition, two functions: its dynamic initializer 0x1429b5190 and its atexit
// destructor 0x142b5c260.
SettingT<GameSettingCollection> sThirdOrdSuffix("sThirdOrdSuffix", "rd");
}   // namespace f4m_1429b5190

// @f4 0x1429b51e0
// `dynamic initializer for 'sTimeAM''   tescalendar.cpp:121
namespace f4m_1429b51f0 {
// src: PC_PDB_2019 0x1429b51f0: sTimeAM. One definition, two functions: its dynamic initializer 0x1429b51f0 and its atexit
// destructor 0x142b5c2a0.
SettingT<GameSettingCollection> sTimeAM("sTimeAM", "AM");
}   // namespace f4m_1429b51f0

// @f4 0x1429b5240
// `dynamic initializer for 'sTimeHours''   tescalendar.cpp:123
namespace f4m_1429b5250 {
// src: PC_PDB_2019 0x1429b5250: sTimeHours. One definition, two functions: its dynamic initializer 0x1429b5250 and its atexit
// destructor 0x142b5c2e0.
SettingT<GameSettingCollection> sTimeHours("sTimeHours", "Hours");
}   // namespace f4m_1429b5250

// @f4 0x1429b52a0
// `dynamic initializer for 'sTimeMinutes''   tescalendar.cpp:124
namespace f4m_1429b52b0 {
// src: PC_PDB_2019 0x1429b52b0: sTimeMinutes. One definition, two functions: its dynamic initializer 0x1429b52b0 and its atexit
// destructor 0x142b5c320.
SettingT<GameSettingCollection> sTimeMinutes("sTimeMinutes", "Minutes");
}   // namespace f4m_1429b52b0

// @f4 0x1429b5300
// `dynamic initializer for 'sTimePM''   tescalendar.cpp:122
namespace f4m_1429b5310 {
// src: PC_PDB_2019 0x1429b5310: sTimePM. One definition, two functions: its dynamic initializer 0x1429b5310 and its atexit
// destructor 0x142b5c360.
SettingT<GameSettingCollection> sTimePM("sTimePM", "PM");
}   // namespace f4m_1429b5310

// @f4 0x1429b5360
// `dynamic initializer for 'sTimeSpanAfternoon''   tescalendar.cpp:139
namespace f4m_1429b5370 {
// src: PC_PDB_2019 0x1429b5370: sTimeSpanAfternoon. One definition, two functions: its dynamic initializer 0x1429b5370 and its atexit
// destructor 0x142b5c3a0.
SettingT<GameSettingCollection> sTimeSpanAfternoon("sTimeSpanAfternoon", "afternoon");
}   // namespace f4m_1429b5370

// @f4 0x1429b53c0
// `dynamic initializer for 'sTimeSpanEvening''   tescalendar.cpp:142
namespace f4m_1429b53d0 {
// src: PC_PDB_2019 0x1429b53d0: sTimeSpanEvening. One definition, two functions: its dynamic initializer 0x1429b53d0 and its atexit
// destructor 0x142b5c3e0.
SettingT<GameSettingCollection> sTimeSpanEvening("sTimeSpanEvening", "evening");
}   // namespace f4m_1429b53d0

// @f4 0x1429b5420
// `dynamic initializer for 'sTimeSpanMidnight''   tescalendar.cpp:151
namespace f4m_1429b5430 {
// src: PC_PDB_2019 0x1429b5430: sTimeSpanMidnight. One definition, two functions: its dynamic initializer 0x1429b5430 and its atexit
// destructor 0x142b5c420.
SettingT<GameSettingCollection> sTimeSpanMidnight("sTimeSpanMidnight", "midnight");
}   // namespace f4m_1429b5430

// @f4 0x1429b5480
// `dynamic initializer for 'sTimeSpanMorning''   tescalendar.cpp:136
namespace f4m_1429b5490 {
// src: PC_PDB_2019 0x1429b5490: sTimeSpanMorning. One definition, two functions: its dynamic initializer 0x1429b5490 and its atexit
// destructor 0x142b5c460.
SettingT<GameSettingCollection> sTimeSpanMorning("sTimeSpanMorning", "morning");
}   // namespace f4m_1429b5490

// @f4 0x1429b54e0
// `dynamic initializer for 'sTimeSpanNight''   tescalendar.cpp:148
namespace f4m_1429b54f0 {
// src: PC_PDB_2019 0x1429b54f0: sTimeSpanNight. One definition, two functions: its dynamic initializer 0x1429b54f0 and its atexit
// destructor 0x142b5c4a0.
SettingT<GameSettingCollection> sTimeSpanNight("sTimeSpanNight", "night");
}   // namespace f4m_1429b54f0

// @f4 0x1429b5540
// `dynamic initializer for 'sTimeSpanSunrise''   tescalendar.cpp:133
namespace f4m_1429b5550 {
// src: PC_PDB_2019 0x1429b5550: sTimeSpanSunrise. One definition, two functions: its dynamic initializer 0x1429b5550 and its atexit
// destructor 0x142b5c4e0.
SettingT<GameSettingCollection> sTimeSpanSunrise("sTimeSpanSunrise", "sunrise");
}   // namespace f4m_1429b5550

// @f4 0x1429b55a0
// `dynamic initializer for 'sTimeSpanSunset''   tescalendar.cpp:145
namespace f4m_1429b55b0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char sTimeSpanSunset_f[];
void SettingT_InitCollection();
void destroy_sTimeSpanSunset();
int atexit_f(void (*callback)());

// src: string sTimeSpanSunset; registers the game setting and its exit handler.
int RegisterSTimeSpanSunset() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(sTimeSpanSunset_f);
    etMemContextS = previousCategory;
    return atexit_f(destroy_sTimeSpanSunset);
}
}   // namespace f4m_1429b55b0

// @f4 0x142b5b490
// `dynamic atexit destructor for 'fTimeSpanAfternoonEnd''
namespace f4m_142b5b4a0 {
// src: PC_PDB_2019 0x1429b3c10: fTimeSpanAfternoonEnd. One definition, two functions: its dynamic initializer 0x1429b3c10 and its atexit
// destructor 0x142b5b4a0.
SettingT<GameSettingCollection> fTimeSpanAfternoonEnd("fTimeSpanAfternoonEnd", 16.0f);
}   // namespace f4m_142b5b4a0

// @f4 0x142b5b4d0
// `dynamic atexit destructor for 'fTimeSpanAfternoonStart''
namespace f4m_142b5b4e0 {
// src: PC_PDB_2019 0x1429b3c80: fTimeSpanAfternoonStart. One definition, two functions: its dynamic initializer 0x1429b3c80 and its atexit
// destructor 0x142b5b4e0.
SettingT<GameSettingCollection> fTimeSpanAfternoonStart("fTimeSpanAfternoonStart", 12.0f);
}   // namespace f4m_142b5b4e0

// @f4 0x142b5b510
// `dynamic atexit destructor for 'fTimeSpanEveningEnd''
namespace f4m_142b5b520 {
// src: PC_PDB_2019 0x1429b3cf0: fTimeSpanEveningEnd. One definition, two functions: its dynamic initializer 0x1429b3cf0 and its atexit
// destructor 0x142b5b520.
SettingT<GameSettingCollection> fTimeSpanEveningEnd("fTimeSpanEveningEnd", 18.5f);
}   // namespace f4m_142b5b520

// @f4 0x142b5b550
// `dynamic atexit destructor for 'fTimeSpanEveningStart''
namespace f4m_142b5b560 {
// src: PC_PDB_2019 0x1429b3d60: fTimeSpanEveningStart. One definition, two functions: its dynamic initializer 0x1429b3d60 and its atexit
// destructor 0x142b5b560.
SettingT<GameSettingCollection> fTimeSpanEveningStart("fTimeSpanEveningStart", 16.0f);
}   // namespace f4m_142b5b560

// @f4 0x142b5b590
// `dynamic atexit destructor for 'fTimeSpanMidnightEnd''
namespace f4m_142b5b5a0 {
// src: PC_PDB_2019 0x1429b3dd0: fTimeSpanMidnightEnd. One definition, two functions: its dynamic initializer 0x1429b3dd0 and its atexit
// destructor 0x142b5b5a0.
SettingT<GameSettingCollection> fTimeSpanMidnightEnd("fTimeSpanMidnightEnd", 6.0f);
}   // namespace f4m_142b5b5a0

// @f4 0x142b5b5d0
// `dynamic atexit destructor for 'fTimeSpanMidnightStart''
namespace f4m_142b5b5e0 {
// src: PC_PDB_2019 0x1429b3e40: fTimeSpanMidnightStart. One definition, two functions: its dynamic initializer 0x1429b3e40 and its atexit
// destructor 0x142b5b5e0.
SettingT<GameSettingCollection> fTimeSpanMidnightStart("fTimeSpanMidnightStart", 0.0f);
}   // namespace f4m_142b5b5e0

// @f4 0x142b5b610
// `dynamic atexit destructor for 'fTimeSpanMorningEnd''
namespace f4m_142b5b620 {
// src: PC_PDB_2019 0x1429b3eb0: fTimeSpanMorningEnd. One definition, two functions: its dynamic initializer 0x1429b3eb0 and its atexit
// destructor 0x142b5b620.
SettingT<GameSettingCollection> fTimeSpanMorningEnd("fTimeSpanMorningEnd", 12.0f);
}   // namespace f4m_142b5b620

// @f4 0x142b5b650
// `dynamic atexit destructor for 'fTimeSpanMorningStart''
namespace f4m_142b5b660 {
// src: PC_PDB_2019 0x1429b3f20: fTimeSpanMorningStart. One definition, two functions: its dynamic initializer 0x1429b3f20 and its atexit
// destructor 0x142b5b660.
SettingT<GameSettingCollection> fTimeSpanMorningStart("fTimeSpanMorningStart", 9.0f);
}   // namespace f4m_142b5b660

// @f4 0x142b5b690
// `dynamic atexit destructor for 'fTimeSpanNightEnd''
namespace f4m_142b5b6a0 {
// src: PC_PDB_2019 0x1429b3f90: fTimeSpanNightEnd. One definition, two functions: its dynamic initializer 0x1429b3f90 and its atexit
// destructor 0x142b5b6a0.
SettingT<GameSettingCollection> fTimeSpanNightEnd("fTimeSpanNightEnd", 0.0f);
}   // namespace f4m_142b5b6a0

// @f4 0x142b5b6d0
// `dynamic atexit destructor for 'fTimeSpanNightStart''
namespace f4m_142b5b6e0 {
// src: PC_PDB_2019 0x1429b4000: fTimeSpanNightStart. One definition, two functions: its dynamic initializer 0x1429b4000 and its atexit
// destructor 0x142b5b6e0.
SettingT<GameSettingCollection> fTimeSpanNightStart("fTimeSpanNightStart", 21.0f);
}   // namespace f4m_142b5b6e0

// @f4 0x142b5b710
// `dynamic atexit destructor for 'fTimeSpanSunriseEnd''
namespace f4m_142b5b720 {
// src: PC_PDB_2019 0x1429b4070: fTimeSpanSunriseEnd. One definition, two functions: its dynamic initializer 0x1429b4070 and its atexit
// destructor 0x142b5b720.
SettingT<GameSettingCollection> fTimeSpanSunriseEnd("fTimeSpanSunriseEnd", 9.0f);
}   // namespace f4m_142b5b720

// @f4 0x142b5b750
// `dynamic atexit destructor for 'fTimeSpanSunriseStart''
namespace f4m_142b5b760 {
// src: PC_PDB_2019 0x1429b40e0: fTimeSpanSunriseStart. One definition, two functions: its dynamic initializer 0x1429b40e0 and its atexit
// destructor 0x142b5b760.
SettingT<GameSettingCollection> fTimeSpanSunriseStart("fTimeSpanSunriseStart", 6.0f);
}   // namespace f4m_142b5b760

// @f4 0x142b5b790
// `dynamic atexit destructor for 'fTimeSpanSunsetEnd''
namespace f4m_142b5b7a0 {
// src: PC_PDB_2019 0x1429b4150: fTimeSpanSunsetEnd. One definition, two functions: its dynamic initializer 0x1429b4150 and its atexit
// destructor 0x142b5b7a0.
SettingT<GameSettingCollection> fTimeSpanSunsetEnd("fTimeSpanSunsetEnd", 21.0f);
}   // namespace f4m_142b5b7a0

// @f4 0x142b5b7d0
// `dynamic atexit destructor for 'fTimeSpanSunsetStart''
namespace f4m_142b5b7e0 {
// src: PC_PDB_2019 0x1429b41c0: fTimeSpanSunsetStart. One definition, two functions: its dynamic initializer 0x1429b41c0 and its atexit
// destructor 0x142b5b7e0.
SettingT<GameSettingCollection> fTimeSpanSunsetStart("fTimeSpanSunsetStart", 18.0f);
}   // namespace f4m_142b5b7e0

// @f4 0x142b5b810
// `dynamic atexit destructor for 'sDayFriday''
namespace f4m_142b5b820 {
// src: PC_PDB_2019 0x1429b4230: sDayFriday. One definition, two functions: its dynamic initializer 0x1429b4230 and its atexit
// destructor 0x142b5b820.
SettingT<GameSettingCollection> sDayFriday("sDayFriday", "Fredas");
}   // namespace f4m_142b5b820

// @f4 0x142b5b850
// `dynamic atexit destructor for 'sDayMonday''
namespace f4m_142b5b860 {
// src: PC_PDB_2019 0x1429b4290: sDayMonday. One definition, two functions: its dynamic initializer 0x1429b4290 and its atexit
// destructor 0x142b5b860.
SettingT<GameSettingCollection> sDayMonday("sDayMonday", "Morndas");
}   // namespace f4m_142b5b860

// @f4 0x142b5b890
// `dynamic atexit destructor for 'sDaySaturday''
namespace f4m_142b5b8a0 {
// src: PC_PDB_2019 0x1429b42f0: sDaySaturday. One definition, two functions: its dynamic initializer 0x1429b42f0 and its atexit
// destructor 0x142b5b8a0.
SettingT<GameSettingCollection> sDaySaturday("sDaySaturday", "Loredas");
}   // namespace f4m_142b5b8a0

// @f4 0x142b5b8d0
// `dynamic atexit destructor for 'sDaySunday''
namespace f4m_142b5b8e0 {
// src: PC_PDB_2019 0x1429b4350: sDaySunday. One definition, two functions: its dynamic initializer 0x1429b4350 and its atexit
// destructor 0x142b5b8e0.
SettingT<GameSettingCollection> sDaySunday("sDaySunday", "Sundas");
}   // namespace f4m_142b5b8e0

// @f4 0x142b5b910
// `dynamic atexit destructor for 'sDayThursday''
namespace f4m_142b5b920 {
// src: PC_PDB_2019 0x1429b43b0: sDayThursday. One definition, two functions: its dynamic initializer 0x1429b43b0 and its atexit
// destructor 0x142b5b920.
SettingT<GameSettingCollection> sDayThursday("sDayThursday", "Turdas");
}   // namespace f4m_142b5b920

// @f4 0x142b5b950
// `dynamic atexit destructor for 'sDayTuesday''
namespace f4m_142b5b960 {
// src: PC_PDB_2019 0x1429b4410: sDayTuesday. One definition, two functions: its dynamic initializer 0x1429b4410 and its atexit
// destructor 0x142b5b960.
SettingT<GameSettingCollection> sDayTuesday("sDayTuesday", "Tirdas");
}   // namespace f4m_142b5b960

// @f4 0x142b5b990
// `dynamic atexit destructor for 'sDayWednesday''
namespace f4m_142b5b9a0 {
// src: PC_PDB_2019 0x1429b4470: sDayWednesday. One definition, two functions: its dynamic initializer 0x1429b4470 and its atexit
// destructor 0x142b5b9a0.
SettingT<GameSettingCollection> sDayWednesday("sDayWednesday", "Middas");
}   // namespace f4m_142b5b9a0

// @f4 0x142b5b9d0
// `dynamic atexit destructor for 'sDefaultOrdSuffix''
namespace f4m_142b5b9e0 {
// src: PC_PDB_2019 0x1429b44d0: sDefaultOrdSuffix. One definition, two functions: its dynamic initializer 0x1429b44d0 and its atexit
// destructor 0x142b5b9e0.
SettingT<GameSettingCollection> sDefaultOrdSuffix("sDefaultOrdSuffix", "th");
}   // namespace f4m_142b5b9e0

// @f4 0x142b5ba10
// `dynamic atexit destructor for 'sFirstOrdSuffix''
namespace f4m_142b5ba20 {
// src: PC_PDB_2019 0x1429b4530: sFirstOrdSuffix. One definition, two functions: its dynamic initializer 0x1429b4530 and its atexit
// destructor 0x142b5ba20.
SettingT<GameSettingCollection> sFirstOrdSuffix("sFirstOrdSuffix", "st");
}   // namespace f4m_142b5ba20

// @f4 0x142b5ba50
// `dynamic atexit destructor for 'sHolidayEmperorsBirthday''
namespace f4m_142b5ba60 {
// src: PC_PDB_2019 0x1429b4590: sHolidayEmperorsBirthday. One definition, two functions: its dynamic initializer 0x1429b4590 and its atexit
// destructor 0x142b5ba60.
SettingT<GameSettingCollection> sHolidayEmperorsBirthday("sHolidayEmperorsBirthday", "Emperor's Birthday");
}   // namespace f4m_142b5ba60

// @f4 0x142b5ba90
// `dynamic atexit destructor for 'sHolidayFirstPlanting''
namespace f4m_142b5baa0 {
// src: PC_PDB_2019 0x1429b45f0: sHolidayFirstPlanting. One definition, two functions: its dynamic initializer 0x1429b45f0 and its atexit
// destructor 0x142b5baa0.
SettingT<GameSettingCollection> sHolidayFirstPlanting("sHolidayFirstPlanting", "First Planting");
}   // namespace f4m_142b5baa0

// @f4 0x142b5bad0
// `dynamic atexit destructor for 'sHolidayHarvestsEnd''
namespace f4m_142b5bae0 {
// src: PC_PDB_2019 0x1429b4650: sHolidayHarvestsEnd. One definition, two functions: its dynamic initializer 0x1429b4650 and its atexit
// destructor 0x142b5bae0.
SettingT<GameSettingCollection> sHolidayHarvestsEnd("sHolidayHarvestsEnd", "Harvest's End");
}   // namespace f4m_142b5bae0

// @f4 0x142b5bb10
// `dynamic atexit destructor for 'sHolidayJestersDay''
namespace f4m_142b5bb20 {
// src: PC_PDB_2019 0x1429b46b0: sHolidayJestersDay. One definition, two functions: its dynamic initializer 0x1429b46b0 and its atexit
// destructor 0x142b5bb20.
SettingT<GameSettingCollection> sHolidayJestersDay("sHolidayJestersDay", "Jester's Day");
}   // namespace f4m_142b5bb20

// @f4 0x142b5bb50
// `dynamic atexit destructor for 'sHolidayMerchantsFestival''
namespace f4m_142b5bb60 {
// src: PC_PDB_2019 0x1429b4710: sHolidayMerchantsFestival. One definition, two functions: its dynamic initializer 0x1429b4710 and its atexit
// destructor 0x142b5bb60.
SettingT<GameSettingCollection> sHolidayMerchantsFestival("sHolidayMerchantsFestival", "Merchant's Festival");
}   // namespace f4m_142b5bb60

// @f4 0x142b5bb90
// `dynamic atexit destructor for 'sHolidayMidYearCelebration''
namespace f4m_142b5bba0 {
// src: PC_PDB_2019 0x1429b4770: sHolidayMidYearCelebration. One definition, two functions: its dynamic initializer 0x1429b4770 and its atexit
// destructor 0x142b5bba0.
SettingT<GameSettingCollection> sHolidayMidYearCelebration("sHolidayMidYearCelebration", "Mid Year Celebration");
}   // namespace f4m_142b5bba0

// @f4 0x142b5bbd0
// `dynamic atexit destructor for 'sHolidayNewLifeFestival''
namespace f4m_142b5bbe0 {
// src: PC_PDB_2019 0x1429b47d0: sHolidayNewLifeFestival. One definition, two functions: its dynamic initializer 0x1429b47d0 and its atexit
// destructor 0x142b5bbe0.
SettingT<GameSettingCollection> sHolidayNewLifeFestival("sHolidayNewLifeFestival", "New Life Festival");
}   // namespace f4m_142b5bbe0

// @f4 0x142b5bc10
// `dynamic atexit destructor for 'sHolidayNorthWindsPrayer''
namespace f4m_142b5bc20 {
// src: PC_PDB_2019 0x1429b4830: sHolidayNorthWindsPrayer. One definition, two functions: its dynamic initializer 0x1429b4830 and its atexit
// destructor 0x142b5bc20.
SettingT<GameSettingCollection> sHolidayNorthWindsPrayer("sHolidayNorthWindsPrayer", "North Wind's Prayer");
}   // namespace f4m_142b5bc20

// @f4 0x142b5bc50
// `dynamic atexit destructor for 'sHolidayOldLifeFestival''
namespace f4m_142b5bc60 {
// src: PC_PDB_2019 0x1429b4890: sHolidayOldLifeFestival. One definition, two functions: its dynamic initializer 0x1429b4890 and its atexit
// destructor 0x142b5bc60.
SettingT<GameSettingCollection> sHolidayOldLifeFestival("sHolidayOldLifeFestival", "Old Life Festival");
}   // namespace f4m_142b5bc60

// @f4 0x142b5bc90
// `dynamic atexit destructor for 'sHolidaySecondPlanting''
namespace f4m_142b5bca0 {
// src: PC_PDB_2019 0x1429b48f0: sHolidaySecondPlanting. One definition, two functions: its dynamic initializer 0x1429b48f0 and its atexit
// destructor 0x142b5bca0.
SettingT<GameSettingCollection> sHolidaySecondPlanting("sHolidaySecondPlanting", "Second Planting");
}   // namespace f4m_142b5bca0

// @f4 0x142b5bcd0
// `dynamic atexit destructor for 'sHolidaySouthWindsPrayer''
namespace f4m_142b5bce0 {
// src: PC_PDB_2019 0x1429b4950: sHolidaySouthWindsPrayer. One definition, two functions: its dynamic initializer 0x1429b4950 and its atexit
// destructor 0x142b5bce0.
SettingT<GameSettingCollection> sHolidaySouthWindsPrayer("sHolidaySouthWindsPrayer", "South Wind's Prayer");
}   // namespace f4m_142b5bce0

// @f4 0x142b5bd10
// `dynamic atexit destructor for 'sHolidaySunsRest''
namespace f4m_142b5bd20 {
// src: PC_PDB_2019 0x1429b49b0: sHolidaySunsRest. One definition, two functions: its dynamic initializer 0x1429b49b0 and its atexit
// destructor 0x142b5bd20.
SettingT<GameSettingCollection> sHolidaySunsRest("sHolidaySunsRest", "Sun's Rest");
}   // namespace f4m_142b5bd20

// @f4 0x142b5bd50
// `dynamic atexit destructor for 'sHolidayTalesAndTallows''
namespace f4m_142b5bd60 {
// src: PC_PDB_2019 0x1429b4a10: sHolidayTalesAndTallows. One definition, two functions: its dynamic initializer 0x1429b4a10 and its atexit
// destructor 0x142b5bd60.
SettingT<GameSettingCollection> sHolidayTalesAndTallows("sHolidayTalesAndTallows", "Tales and Tallows");
}   // namespace f4m_142b5bd60

// @f4 0x142b5bd90
// `dynamic atexit destructor for 'sHolidayWarriorsFestival''
namespace f4m_142b5bda0 {
// src: PC_PDB_2019 0x1429b4a70: sHolidayWarriorsFestival. One definition, two functions: its dynamic initializer 0x1429b4a70 and its atexit
// destructor 0x142b5bda0.
SettingT<GameSettingCollection> sHolidayWarriorsFestival("sHolidayWarriorsFestival", "Warrior's Festival");
}   // namespace f4m_142b5bda0

// @f4 0x142b5bdd0
// `dynamic atexit destructor for 'sHolidayWitchesFestival''
namespace f4m_142b5bde0 {
// src: PC_PDB_2019 0x1429b4ad0: sHolidayWitchesFestival. One definition, two functions: its dynamic initializer 0x1429b4ad0 and its atexit
// destructor 0x142b5bde0.
SettingT<GameSettingCollection> sHolidayWitchesFestival("sHolidayWitchesFestival", "Witches' Festival");
}   // namespace f4m_142b5bde0

// @f4 0x142b5be10
// `dynamic atexit destructor for 'sMonthApril''
namespace f4m_142b5be20 {
// src: PC_PDB_2019 0x1429b4b30: sMonthApril. One definition, two functions: its dynamic initializer 0x1429b4b30 and its atexit
// destructor 0x142b5be20.
SettingT<GameSettingCollection> sMonthApril("sMonthApril", "Rains Hand");
}   // namespace f4m_142b5be20

// @f4 0x142b5be50
// `dynamic atexit destructor for 'sMonthAugust''
namespace f4m_142b5be60 {
// src: PC_PDB_2019 0x1429b4b90: sMonthAugust. One definition, two functions: its dynamic initializer 0x1429b4b90 and its atexit
// destructor 0x142b5be60.
SettingT<GameSettingCollection> sMonthAugust("sMonthAugust", "Last Seed");
}   // namespace f4m_142b5be60

// @f4 0x142b5be90
// `dynamic atexit destructor for 'sMonthDecember''
namespace f4m_142b5bea0 {
// src: PC_PDB_2019 0x1429b4bf0: sMonthDecember. One definition, two functions: its dynamic initializer 0x1429b4bf0 and its atexit
// destructor 0x142b5bea0.
SettingT<GameSettingCollection> sMonthDecember("sMonthDecember", "Evening Star");
}   // namespace f4m_142b5bea0

// @f4 0x142b5bed0
// `dynamic atexit destructor for 'sMonthFebruary''
namespace f4m_142b5bee0 {
// src: PC_PDB_2019 0x1429b4c50: sMonthFebruary. One definition, two functions: its dynamic initializer 0x1429b4c50 and its atexit
// destructor 0x142b5bee0.
SettingT<GameSettingCollection> sMonthFebruary("sMonthFebruary", "Sun's Dawn");
}   // namespace f4m_142b5bee0

// @f4 0x142b5bf10
// `dynamic atexit destructor for 'sMonthJanuary''
namespace f4m_142b5bf20 {
// src: PC_PDB_2019 0x1429b4cb0: sMonthJanuary. One definition, two functions: its dynamic initializer 0x1429b4cb0 and its atexit
// destructor 0x142b5bf20.
SettingT<GameSettingCollection> sMonthJanuary("sMonthJanuary", "Morning Star");
}   // namespace f4m_142b5bf20

// @f4 0x142b5bf50
// `dynamic atexit destructor for 'sMonthJuly''
namespace f4m_142b5bf60 {
// src: PC_PDB_2019 0x1429b4d10: sMonthJuly. One definition, two functions: its dynamic initializer 0x1429b4d10 and its atexit
// destructor 0x142b5bf60.
SettingT<GameSettingCollection> sMonthJuly("sMonthJuly", "Sun's Height");
}   // namespace f4m_142b5bf60

// @f4 0x142b5bf90
// `dynamic atexit destructor for 'sMonthJune''
namespace f4m_142b5bfa0 {
// src: PC_PDB_2019 0x1429b4d70: sMonthJune. One definition, two functions: its dynamic initializer 0x1429b4d70 and its atexit
// destructor 0x142b5bfa0.
SettingT<GameSettingCollection> sMonthJune("sMonthJune", "Mid Year");
}   // namespace f4m_142b5bfa0

// @f4 0x142b5bfd0
// `dynamic atexit destructor for 'sMonthMarch''
namespace f4m_142b5bfe0 {
// src: PC_PDB_2019 0x1429b4dd0: sMonthMarch. One definition, two functions: its dynamic initializer 0x1429b4dd0 and its atexit
// destructor 0x142b5bfe0.
SettingT<GameSettingCollection> sMonthMarch("sMonthMarch", "First Seed");
}   // namespace f4m_142b5bfe0

// @f4 0x142b5c010
// `dynamic atexit destructor for 'sMonthMay''
namespace f4m_142b5c020 {
// src: PC_PDB_2019 0x1429b4e30: sMonthMay. One definition, two functions: its dynamic initializer 0x1429b4e30 and its atexit
// destructor 0x142b5c020.
SettingT<GameSettingCollection> sMonthMay("sMonthMay", "Second Seed");
}   // namespace f4m_142b5c020

// @f4 0x142b5c050
// `dynamic atexit destructor for 'sMonthNovember''
namespace f4m_142b5c060 {
// src: PC_PDB_2019 0x1429b4e90: sMonthNovember. One definition, two functions: its dynamic initializer 0x1429b4e90 and its atexit
// destructor 0x142b5c060.
SettingT<GameSettingCollection> sMonthNovember("sMonthNovember", "Sun's Dusk");
}   // namespace f4m_142b5c060

// @f4 0x142b5c090
// `dynamic atexit destructor for 'sMonthOctober''
namespace f4m_142b5c0a0 {
// src: PC_PDB_2019 0x1429b4ef0: sMonthOctober. One definition, two functions: its dynamic initializer 0x1429b4ef0 and its atexit
// destructor 0x142b5c0a0.
SettingT<GameSettingCollection> sMonthOctober("sMonthOctober", "Frost Fall");
}   // namespace f4m_142b5c0a0

// @f4 0x142b5c0d0
// `dynamic atexit destructor for 'sMonthSeptember''
namespace f4m_142b5c0e0 {
// src: PC_PDB_2019 0x1429b4f50: sMonthSeptember. One definition, two functions: its dynamic initializer 0x1429b4f50 and its atexit
// destructor 0x142b5c0e0.
SettingT<GameSettingCollection> sMonthSeptember("sMonthSeptember", "Heart Fire");
}   // namespace f4m_142b5c0e0

// @f4 0x142b5c110
// `dynamic atexit destructor for 'sSeasonFall''
namespace f4m_142b5c120 {
// src: PC_PDB_2019 0x1429b4fb0: sSeasonFall. One definition, two functions: its dynamic initializer 0x1429b4fb0 and its atexit
// destructor 0x142b5c120.
SettingT<GameSettingCollection> sSeasonFall("sSeasonFall", "Fall");
}   // namespace f4m_142b5c120

// @f4 0x142b5c150
// `dynamic atexit destructor for 'sSeasonSpring''
namespace f4m_142b5c160 {
// src: PC_PDB_2019 0x1429b5010: sSeasonSpring. One definition, two functions: its dynamic initializer 0x1429b5010 and its atexit
// destructor 0x142b5c160.
SettingT<GameSettingCollection> sSeasonSpring("sSeasonSpring", "Spring");
}   // namespace f4m_142b5c160

// @f4 0x142b5c190
// `dynamic atexit destructor for 'sSeasonSummer''
namespace f4m_142b5c1a0 {
// src: PC_PDB_2019 0x1429b5070: sSeasonSummer. One definition, two functions: its dynamic initializer 0x1429b5070 and its atexit
// destructor 0x142b5c1a0.
SettingT<GameSettingCollection> sSeasonSummer("sSeasonSummer", "Summer");
}   // namespace f4m_142b5c1a0

// @f4 0x142b5c1d0
// `dynamic atexit destructor for 'sSeasonWinter''
namespace f4m_142b5c1e0 {
// src: PC_PDB_2019 0x1429b50d0: sSeasonWinter. One definition, two functions: its dynamic initializer 0x1429b50d0 and its atexit
// destructor 0x142b5c1e0.
SettingT<GameSettingCollection> sSeasonWinter("sSeasonWinter", "Winter");
}   // namespace f4m_142b5c1e0

// @f4 0x142b5c210
// `dynamic atexit destructor for 'sSecondOrdSuffix''
namespace f4m_142b5c220 {
// src: PC_PDB_2019 0x1429b5130: sSecondOrdSuffix. One definition, two functions: its dynamic initializer 0x1429b5130 and its atexit
// destructor 0x142b5c220.
SettingT<GameSettingCollection> sSecondOrdSuffix("sSecondOrdSuffix", "nd");
}   // namespace f4m_142b5c220

// @f4 0x142b5c250
// `dynamic atexit destructor for 'sThirdOrdSuffix''
namespace f4m_142b5c260 {
// src: PC_PDB_2019 0x1429b5190: sThirdOrdSuffix. One definition, two functions: its dynamic initializer 0x1429b5190 and its atexit
// destructor 0x142b5c260.
SettingT<GameSettingCollection> sThirdOrdSuffix("sThirdOrdSuffix", "rd");
}   // namespace f4m_142b5c260

// @f4 0x142b5c290
// `dynamic atexit destructor for 'sTimeAM''
namespace f4m_142b5c2a0 {
// src: PC_PDB_2019 0x1429b51f0: sTimeAM. One definition, two functions: its dynamic initializer 0x1429b51f0 and its atexit
// destructor 0x142b5c2a0.
SettingT<GameSettingCollection> sTimeAM("sTimeAM", "AM");
}   // namespace f4m_142b5c2a0

// @f4 0x142b5c2d0
// `dynamic atexit destructor for 'sTimeHours''
namespace f4m_142b5c2e0 {
// src: PC_PDB_2019 0x1429b5250: sTimeHours. One definition, two functions: its dynamic initializer 0x1429b5250 and its atexit
// destructor 0x142b5c2e0.
SettingT<GameSettingCollection> sTimeHours("sTimeHours", "Hours");
}   // namespace f4m_142b5c2e0

// @f4 0x142b5c310
// `dynamic atexit destructor for 'sTimeMinutes''
namespace f4m_142b5c320 {
// src: PC_PDB_2019 0x1429b52b0: sTimeMinutes. One definition, two functions: its dynamic initializer 0x1429b52b0 and its atexit
// destructor 0x142b5c320.
SettingT<GameSettingCollection> sTimeMinutes("sTimeMinutes", "Minutes");
}   // namespace f4m_142b5c320

// @f4 0x142b5c350
// `dynamic atexit destructor for 'sTimePM''
namespace f4m_142b5c360 {
// src: PC_PDB_2019 0x1429b5310: sTimePM. One definition, two functions: its dynamic initializer 0x1429b5310 and its atexit
// destructor 0x142b5c360.
SettingT<GameSettingCollection> sTimePM("sTimePM", "PM");
}   // namespace f4m_142b5c360

// @f4 0x142b5c390
// `dynamic atexit destructor for 'sTimeSpanAfternoon''
namespace f4m_142b5c3a0 {
// src: PC_PDB_2019 0x1429b5370: sTimeSpanAfternoon. One definition, two functions: its dynamic initializer 0x1429b5370 and its atexit
// destructor 0x142b5c3a0.
SettingT<GameSettingCollection> sTimeSpanAfternoon("sTimeSpanAfternoon", "afternoon");
}   // namespace f4m_142b5c3a0

// @f4 0x142b5c3d0
// `dynamic atexit destructor for 'sTimeSpanEvening''
namespace f4m_142b5c3e0 {
// src: PC_PDB_2019 0x1429b53d0: sTimeSpanEvening. One definition, two functions: its dynamic initializer 0x1429b53d0 and its atexit
// destructor 0x142b5c3e0.
SettingT<GameSettingCollection> sTimeSpanEvening("sTimeSpanEvening", "evening");
}   // namespace f4m_142b5c3e0

// @f4 0x142b5c410
// `dynamic atexit destructor for 'sTimeSpanMidnight''
namespace f4m_142b5c420 {
// src: PC_PDB_2019 0x1429b5430: sTimeSpanMidnight. One definition, two functions: its dynamic initializer 0x1429b5430 and its atexit
// destructor 0x142b5c420.
SettingT<GameSettingCollection> sTimeSpanMidnight("sTimeSpanMidnight", "midnight");
}   // namespace f4m_142b5c420

// @f4 0x142b5c450
// `dynamic atexit destructor for 'sTimeSpanMorning''
namespace f4m_142b5c460 {
// src: PC_PDB_2019 0x1429b5490: sTimeSpanMorning. One definition, two functions: its dynamic initializer 0x1429b5490 and its atexit
// destructor 0x142b5c460.
SettingT<GameSettingCollection> sTimeSpanMorning("sTimeSpanMorning", "morning");
}   // namespace f4m_142b5c460

// @f4 0x142b5c490
// `dynamic atexit destructor for 'sTimeSpanNight''
namespace f4m_142b5c4a0 {
// src: PC_PDB_2019 0x1429b54f0: sTimeSpanNight. One definition, two functions: its dynamic initializer 0x1429b54f0 and its atexit
// destructor 0x142b5c4a0.
SettingT<GameSettingCollection> sTimeSpanNight("sTimeSpanNight", "night");
}   // namespace f4m_142b5c4a0

// @f4 0x142b5c4d0
// `dynamic atexit destructor for 'sTimeSpanSunrise''
namespace f4m_142b5c4e0 {
// src: PC_PDB_2019 0x1429b5550: sTimeSpanSunrise. One definition, two functions: its dynamic initializer 0x1429b5550 and its atexit
// destructor 0x142b5c4e0.
SettingT<GameSettingCollection> sTimeSpanSunrise("sTimeSpanSunrise", "sunrise");
}   // namespace f4m_142b5c4e0

// @f4 0x142b5c510
// `dynamic atexit destructor for 'sTimeSpanSunset''
namespace f4m_142b5c520 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting sTimeSpanSunset_f;
extern SettingCollection* SettingT_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void destroy_sTimeSpanSunset()
{
    sTimeSpanSunset_f.vtable = DAT_142c4a918;
    SettingT_InitCollection();
    SettingT_pCollection->Remove(&sTimeSpanSunset_f);
    Setting_dtor(&sTimeSpanSunset_f);
}
}   // namespace f4m_142b5c520
