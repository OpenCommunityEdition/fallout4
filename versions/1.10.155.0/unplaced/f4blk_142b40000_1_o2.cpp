#include "f4_common.h"
#include "Setting.h"
#include <stdlib.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>


// 1.10.163: 0x142b41640
namespace f4m_142b41640 {
// src: placeholder name FUN_142b41640 (dynamic initializer for 'bEnableBNetPlatform', PC_PDB_2019 0x142b41640)

extern SettingT<INISettingCollection> DAT_1438add88;
extern void FUN_142c04200();

struct IniSettingAccess : SettingT<INISettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = value; }
    ~ContextScope() { DAT_146a8c9c0 = previous; }
};

struct SettingLifetime {
    ~SettingLifetime();   // Setting::~Setting
};

struct SettingInit : SettingLifetime {
    __forceinline SettingInit()
    {
        ContextScope scope(99);
        IniSettingAccess::AddToCollection(&DAT_1438add88);
    }
};

int FUN_142b41640()
{
    reinterpret_cast<SettingInit &>(DAT_1438add88).SettingInit::SettingInit();
    return atexit(FUN_142c04200);
}
}   // namespace f4m_142b41640

// 1.10.163: 0x142b416b0
namespace f4m_142b416b0 {
// src: placeholder name FUN_142b416b0 (dynamic initializer for 'bEnableBNetPlatform', PC_PDB_2019 0x142b416b0)

extern SettingT<INISettingCollection> DAT_1438add70;
extern void FUN_142c04250();

struct IniSettingAccess : SettingT<INISettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = value; }
    ~ContextScope() { DAT_146a8c9c0 = previous; }
};

struct SettingLifetime {
    ~SettingLifetime();   // Setting::~Setting
};

struct SettingInit : SettingLifetime {
    __forceinline SettingInit()
    {
        ContextScope scope(99);
        IniSettingAccess::AddToCollection(&DAT_1438add70);
    }
};

int FUN_142b416b0()
{
    reinterpret_cast<SettingInit &>(DAT_1438add70).SettingInit::SettingInit();
    return atexit(FUN_142c04250);
}
}   // namespace f4m_142b416b0

// 1.10.163: 0x142b41720
namespace f4m_142b41720 {
// src: placeholder name FUN_142b41720 (dynamic initializer for 'bEnableBNetPlatform', PC_PDB_2019 0x142b41720)

extern SettingT<INISettingCollection> DAT_1438add58;
extern void FUN_142c042a0();

struct IniSettingAccess : SettingT<INISettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = value; }
    ~ContextScope() { DAT_146a8c9c0 = previous; }
};

struct SettingLifetime {
    ~SettingLifetime();   // Setting::~Setting
};

struct SettingInit : SettingLifetime {
    __forceinline SettingInit()
    {
        ContextScope scope(99);
        IniSettingAccess::AddToCollection(&DAT_1438add58);
    }
};

int FUN_142b41720()
{
    reinterpret_cast<SettingInit &>(DAT_1438add58).SettingInit::SettingInit();
    return atexit(FUN_142c042a0);
}
}   // namespace f4m_142b41720

// 1.10.163: 0x142b41ac0
namespace f4m_142b41ac0 {
void DAT_142c043f0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2c8 is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142b41ac0()
{
    return FUN_142936bcc(DAT_142c043f0);
}
}   // namespace f4m_142b41ac0

// 1.10.163: 0x142b41ad0
namespace f4m_142b41ad0 {
void DAT_142c04400();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142b41ad0()
{
    return FUN_142936bcc(DAT_142c04400);
}
}   // namespace f4m_142b41ad0

// 1.10.163: 0x142b41ae0
namespace f4m_142b41ae0 {
void DAT_142c04410();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2d0 is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142b41ae0()
{
    return FUN_142936bcc(DAT_142c04410);
}
}   // namespace f4m_142b41ae0

// 1.10.163: 0x142b41af0
namespace f4m_142b41af0 {
extern void* DAT_145a73890;

void FUN_142b41af0()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b41af0

// 1.10.163: 0x142b41b00
namespace f4m_142b41b00 {
extern void* DAT_145a73898;

void FUN_142b41b00()
{
    DAT_145a73898 = 0;
}
}   // namespace f4m_142b41b00

// 1.10.163: 0x142b41b10
namespace f4m_142b41b10 {
void DAT_142c04420();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2c8 is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142b41b10()
{
    return FUN_142936bcc(DAT_142c04420);
}
}   // namespace f4m_142b41b10

// 1.10.163: 0x142b41b20
namespace f4m_142b41b20 {
void DAT_142c04430();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142b41b20()
{
    return FUN_142936bcc(DAT_142c04430);
}
}   // namespace f4m_142b41b20

// 1.10.163: 0x142b41b30
namespace f4m_142b41b30 {
void DAT_142c04440();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2d0 is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142b41b30()
{
    return FUN_142936bcc(DAT_142c04440);
}
}   // namespace f4m_142b41b30

// 1.10.163: 0x142b41b40
namespace f4m_142b41b40 {
extern void* DAT_145a73890;

void FUN_142b41b40()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b41b40

// 1.10.163: 0x142b41b50
namespace f4m_142b41b50 {
extern void* DAT_145a73898;

void FUN_142b41b50()
{
    DAT_145a73898 = 0;
}
}   // namespace f4m_142b41b50

// 1.10.163: 0x142b41b60
namespace f4m_142b41b60 {
void DAT_142c04450();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2c8 is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142b41b60()
{
    return FUN_142936bcc(DAT_142c04450);
}
}   // namespace f4m_142b41b60

// 1.10.163: 0x142b41b70
namespace f4m_142b41b70 {
void DAT_142c04460();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142b41b70()
{
    return FUN_142936bcc(DAT_142c04460);
}
}   // namespace f4m_142b41b70

// 1.10.163: 0x142b41b80
namespace f4m_142b41b80 {
void DAT_142c04470();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2d0 is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142b41b80()
{
    return FUN_142936bcc(DAT_142c04470);
}
}   // namespace f4m_142b41b80

// 1.10.163: 0x142b41b90
namespace f4m_142b41b90 {
extern void* DAT_145a73890;

void FUN_142b41b90()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b41b90

// 1.10.163: 0x142b41ba0
namespace f4m_142b41ba0 {
extern void* DAT_145a73898;

void FUN_142b41ba0()
{
    DAT_145a73898 = 0;
}
}   // namespace f4m_142b41ba0

// 1.10.163: 0x142b41bb0
namespace f4m_142b41bb0 {
extern void FUN_142c04480();

namespace {

struct Flag_142b41bb0 {
    bool value;
};

extern Flag_142b41bb0 DAT_1465a22f0;

void FUN_1425a91f0(Flag_142b41bb0* flag, const Flag_142b41bb0& other);

}

void FUN_142b41bb0()
{
    {
        Flag_142b41bb0 flag = {};
        FUN_1425a91f0(&flag, DAT_1465a22f0);
    }
    atexit(FUN_142c04480);
}
}   // namespace f4m_142b41bb0

// 1.10.163: 0x142b41d20
namespace f4m_142b41d20 {
extern uint64_t DAT_14304b070;
extern uint64_t DAT_1465a31d8;

void FUN_142b41d20()
{
    DAT_1465a31d8 = DAT_14304b070;
}
}   // namespace f4m_142b41d20

// 1.10.163: 0x142b41d30
namespace f4m_142b41d30 {
extern int DAT_14304b078;
extern int DAT_1465a31e4;

void FUN_142b41d30()
{
	DAT_1465a31e4 = DAT_14304b078;
}
}   // namespace f4m_142b41d30

// 1.10.163: 0x142b41d40
namespace f4m_142b41d40 {
void DAT_142c04560();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2c8 is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142b41d40()
{
    return FUN_142936bcc(DAT_142c04560);
}
}   // namespace f4m_142b41d40

// 1.10.163: 0x142b41d50
namespace f4m_142b41d50 {
void DAT_142c04570();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142b41d50()
{
    return FUN_142936bcc(DAT_142c04570);
}
}   // namespace f4m_142b41d50

// 1.10.163: 0x142b41d60
namespace f4m_142b41d60 {
void DAT_142c04580();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2d0 is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142b41d60()
{
    return FUN_142936bcc(DAT_142c04580);
}
}   // namespace f4m_142b41d60

// 1.10.163: 0x142b41d70
namespace f4m_142b41d70 {
extern void* DAT_145a73890;

void FUN_142b41d70()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b41d70

// 1.10.163: 0x142b41d80
namespace f4m_142b41d80 {
extern void* DAT_145a73898;

void FUN_142b41d80()
{
    DAT_145a73898 = 0;
}
}   // namespace f4m_142b41d80

// 1.10.163: 0x142b41d90
namespace f4m_142b41d90 {
void DAT_142c04590();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2c8 is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142b41d90()
{
    return FUN_142936bcc(DAT_142c04590);
}
}   // namespace f4m_142b41d90

// 1.10.163: 0x142b41da0
namespace f4m_142b41da0 {
void DAT_142c045a0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142b41da0()
{
    return FUN_142936bcc(DAT_142c045a0);
}
}   // namespace f4m_142b41da0

// 1.10.163: 0x142b41db0
namespace f4m_142b41db0 {
void DAT_142c045b0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2d0 is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142b41db0()
{
    return FUN_142936bcc(DAT_142c045b0);
}
}   // namespace f4m_142b41db0

// 1.10.163: 0x142b41dc0
namespace f4m_142b41dc0 {
extern void* DAT_145a73890;

void FUN_142b41dc0()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b41dc0

// 1.10.163: 0x142b41dd0
namespace f4m_142b41dd0 {
extern void* DAT_145a73898;

void FUN_142b41dd0()
{
    DAT_145a73898 = 0;
}
}   // namespace f4m_142b41dd0

// 1.10.163: 0x142b41de0
namespace f4m_142b41de0 {
void FUN_142c045c0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142b41de0()
{
    FUN_142936bcc(FUN_142c045c0);
}
}   // namespace f4m_142b41de0

// 1.10.163: 0x142b41df0
namespace f4m_142b41df0 {
void DAT_142c045f0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142b41df0()
{
    return FUN_142936bcc(DAT_142c045f0);
}
}   // namespace f4m_142b41df0

// 1.10.163: 0x142b41e00
namespace f4m_142b41e00 {
extern float DAT_1465a3204;
extern float DAT_142c52e94;
extern float DAT_1465a320c;

void FUN_142b41e00()
{
	DAT_1465a320c = DAT_142c52e94 * DAT_1465a3204;
}
}   // namespace f4m_142b41e00

// 1.10.163: 0x142b41e20
namespace f4m_142b41e20 {
extern float DAT_1465a3204;
extern float DAT_142c5617c;
extern float DAT_1465a3228;

void FUN_142b41e20()
{
	DAT_1465a3228 = DAT_142c5617c * DAT_1465a3204;
}
}   // namespace f4m_142b41e20

// 1.10.163: 0x142b41e40
namespace f4m_142b41e40 {
extern float DAT_1465a3204;
extern float DAT_142d39f80;
extern float DAT_1465a322c;

void FUN_142b41e40()
{
	DAT_1465a322c = DAT_142d39f80 * DAT_1465a3204;
}
}   // namespace f4m_142b41e40

// 1.10.163: 0x142b41e60
namespace f4m_142b41e60 {
extern float DAT_1465a3204;
extern float DAT_1465a3230;

void FUN_142b41e60()
{
    const float scale = 150.0f;
    DAT_1465a3230 = DAT_1465a3204 * scale;
}
}   // namespace f4m_142b41e60

// 1.10.163: 0x142b41e80
namespace f4m_142b41e80 {
extern float DAT_1465a3204;
extern float DAT_142c494e8;
extern float DAT_1465a3210;

void FUN_142b41e80()
{
	DAT_1465a3210 = DAT_142c494e8 * DAT_1465a3204;
}
}   // namespace f4m_142b41e80

// 1.10.163: 0x142b41ea0
namespace f4m_142b41ea0 {
extern float DAT_1465a3204;
extern float DAT_142c54434;
extern float DAT_1465a3234;

void FUN_142b41ea0()
{
	DAT_1465a3234 = DAT_142c54434 * DAT_1465a3204;
}
}   // namespace f4m_142b41ea0

// 1.10.163: 0x142b41ec0
namespace f4m_142b41ec0 {
extern "C" float DAT_1438b0b80;
extern "C" float DAT_1465a3204;

void FUN_142b41ec0()
{
    float val = DAT_1438b0b80;
    DAT_1465a3204 = val;
}
}   // namespace f4m_142b41ec0

// 1.10.163: 0x142b41ee0
namespace f4m_142b41ee0 {
extern float DAT_1465a3204;
extern float DAT_142c97380;
extern float DAT_1465a3238;

void FUN_142b41ee0()
{
	DAT_1465a3238 = DAT_142c97380 * DAT_1465a3204;
}
}   // namespace f4m_142b41ee0

// 1.10.163: 0x142b41f00
namespace f4m_142b41f00 {
extern float DAT_1465a3204;
extern float DAT_142c6756c;
extern float DAT_1465a3214;

void FUN_142b41f00()
{
	DAT_1465a3214 = DAT_142c6756c * DAT_1465a3204;
}
}   // namespace f4m_142b41f00

// 1.10.163: 0x142b41f20
namespace f4m_142b41f20 {
extern float DAT_1465a3204;
extern float DAT_142c66a6c;
extern float DAT_1465a323c;

void FUN_142b41f20()
{
	DAT_1465a323c = DAT_142c66a6c * DAT_1465a3204;
}
}   // namespace f4m_142b41f20

// 1.10.163: 0x142b41f40
namespace f4m_142b41f40 {
extern float DAT_1465a3204;
extern float DAT_142c9737c;
extern float DAT_1465a3218;

void FUN_142b41f40()
{
	DAT_1465a3218 = DAT_142c9737c * DAT_1465a3204;
}
}   // namespace f4m_142b41f40

// 1.10.163: 0x142b41f60
namespace f4m_142b41f60 {
extern float DAT_1465a3204;
extern float DAT_142c4b1b8;
extern float DAT_1465a3208;

void FUN_142b41f60()
{
	DAT_1465a3208 = DAT_142c4b1b8 * DAT_1465a3204;
}
}   // namespace f4m_142b41f60

// 1.10.163: 0x142b41f80
namespace f4m_142b41f80 {
extern float DAT_1465a3204;
extern float DAT_142c4b1c0;
extern float DAT_1465a321c;

void FUN_142b41f80()
{
	DAT_1465a321c = DAT_142c4b1c0 * DAT_1465a3204;
}
}   // namespace f4m_142b41f80

// 1.10.163: 0x142b41fa0
namespace f4m_142b41fa0 {
extern float DAT_1465a3204;
extern float DAT_142d2bb84;
extern float DAT_1465a3220;

void FUN_142b41fa0()
{
	DAT_1465a3220 = DAT_142d2bb84 * DAT_1465a3204;
}
}   // namespace f4m_142b41fa0

// 1.10.163: 0x142b41fc0
namespace f4m_142b41fc0 {
extern float DAT_1465a3204;
extern float DAT_142c4cd98;
extern float DAT_1465a3224;

void FUN_142b41fc0()
{
	DAT_1465a3224 = DAT_142c4cd98 * DAT_1465a3204;
}
}   // namespace f4m_142b41fc0

// 1.10.163: 0x142b41fe0
namespace f4m_142b41fe0 {
// Setting::~Setting (0x141c91ef0) runs when the initializer is unwound.
struct SettingLifetime
{
    ~SettingLifetime();
};

// src: placeholder name FUN_142b41fe0 (dynamic initializer for 'bEnableBNetPlatform', PC_PDB_2019 0x142b41fe0)

extern SettingT<INIPrefSettingCollection> DAT_1438b0b88;
extern void FUN_142c04600();

struct IniSettingAccess : SettingT<INIPrefSettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = value; }
    ~ContextScope() { DAT_146a8c9c0 = previous; }
};

int FUN_142b41fe0()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            ContextScope scope(99);
            IniSettingAccess::AddToCollection(&DAT_1438b0b88);
        }
    };
    reinterpret_cast<SettingInit &>(DAT_1438b0b88).SettingInit::SettingInit();
    return atexit(FUN_142c04600);
}
}   // namespace f4m_142b41fe0
