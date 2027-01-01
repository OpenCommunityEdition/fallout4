#include "f4_common.h"
#include "Setting.h"
#include <stdlib.h>


// 1.10.163: 0x142b42050
namespace f4m_142b42050 {
// Setting::~Setting (0x141c91ef0) runs when the initializer is unwound.
struct SettingLifetime
{
    ~SettingLifetime();
};

// src: placeholder name FUN_142b42050 (dynamic initializer for 'uPersistentUuidData1', PC_PDB_2019 0x142b42050)

extern SettingT<INIPrefSettingCollection> DAT_1438b0ba0;
extern void FUN_142c04650();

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

int FUN_142b42050()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            ContextScope scope(99);
            IniSettingAccess::AddToCollection(&DAT_1438b0ba0);
        }
    };
    reinterpret_cast<SettingInit &>(DAT_1438b0ba0).SettingInit::SettingInit();
    return atexit(FUN_142c04650);
}
}   // namespace f4m_142b42050

// 1.10.163: 0x142b420c0
namespace f4m_142b420c0 {
// Setting::~Setting (0x141c91ef0) runs when the initializer is unwound.
struct SettingLifetime
{
    ~SettingLifetime();
};

// src: placeholder name FUN_142b420c0 (dynamic initializer for 'bEnableBNetPlatform', PC_PDB_2019 0x142b420c0)

extern SettingT<INIPrefSettingCollection> DAT_1438b0bb8;
extern void FUN_142c046a0();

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

int FUN_142b420c0()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            ContextScope scope(99);
            IniSettingAccess::AddToCollection(&DAT_1438b0bb8);
        }
    };
    reinterpret_cast<SettingInit &>(DAT_1438b0bb8).SettingInit::SettingInit();
    return atexit(FUN_142c046a0);
}
}   // namespace f4m_142b420c0

// 1.10.163: 0x142b42130
namespace f4m_142b42130 {
// Setting::~Setting (0x141c91ef0) runs when the initializer is unwound.
struct SettingLifetime
{
    ~SettingLifetime();
};

// src: placeholder name FUN_142b42130 (dynamic initializer for 'bEnableBNetPlatform', PC_PDB_2019 0x142b42130)

extern SettingT<INIPrefSettingCollection> DAT_1438b0bd0;
extern void FUN_142c046f0();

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

int FUN_142b42130()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            ContextScope scope(99);
            IniSettingAccess::AddToCollection(&DAT_1438b0bd0);
        }
    };
    reinterpret_cast<SettingInit &>(DAT_1438b0bd0).SettingInit::SettingInit();
    return atexit(FUN_142c046f0);
}
}   // namespace f4m_142b42130

// 1.10.163: 0x142b421b0
namespace f4m_142b421b0 {
extern float DAT_1465a3268;
extern float DAT_142c52e94;
extern float DAT_1465a3270;

void FUN_142b421b0()
{
	DAT_1465a3270 = DAT_142c52e94 * DAT_1465a3268;
}
}   // namespace f4m_142b421b0

// 1.10.163: 0x142b421d0
namespace f4m_142b421d0 {
extern float DAT_1465a3268;
extern float DAT_142c5617c;
extern float DAT_1465a328c;

void FUN_142b421d0()
{
	DAT_1465a328c = DAT_142c5617c * DAT_1465a3268;
}
}   // namespace f4m_142b421d0

// 1.10.163: 0x142b421f0
namespace f4m_142b421f0 {
extern float DAT_1465a3268;
extern float DAT_142d39f80;
extern float DAT_1465a3290;

void FUN_142b421f0()
{
	DAT_1465a3290 = DAT_142d39f80 * DAT_1465a3268;
}
}   // namespace f4m_142b421f0

// 1.10.163: 0x142b42210
namespace f4m_142b42210 {
extern float DAT_1465a3268;
extern float DAT_142d2bb88;
extern float DAT_1465a3294;

void FUN_142b42210()
{
	DAT_1465a3294 = DAT_142d2bb88 * DAT_1465a3268;
}
}   // namespace f4m_142b42210

// 1.10.163: 0x142b42230
namespace f4m_142b42230 {
extern float DAT_1465a3268;
extern float DAT_142c494e8;
extern float DAT_1465a3274;

void FUN_142b42230()
{
	DAT_1465a3274 = DAT_142c494e8 * DAT_1465a3268;
}
}   // namespace f4m_142b42230

// 1.10.163: 0x142b42250
namespace f4m_142b42250 {
extern float DAT_1465a3268;
extern float DAT_142c54434;
extern float DAT_1465a3298;

void FUN_142b42250()
{
	DAT_1465a3298 = DAT_142c54434 * DAT_1465a3268;
}
}   // namespace f4m_142b42250

// 1.10.163: 0x142b42270
namespace f4m_142b42270 {
extern float DAT_1438b0d38;
extern float DAT_1465a3268;

void FUN_142b42270()
{
    DAT_1465a3268 = DAT_1438b0d38;
}
}   // namespace f4m_142b42270

// 1.10.163: 0x142b42290
namespace f4m_142b42290 {
extern float DAT_1465a3268;
extern float DAT_142c97380;
extern float DAT_1465a329c;

void FUN_142b42290()
{
	DAT_1465a329c = DAT_142c97380 * DAT_1465a3268;
}
}   // namespace f4m_142b42290

// 1.10.163: 0x142b422b0
namespace f4m_142b422b0 {
extern float DAT_1465a3268;
extern float DAT_142c6756c;
extern float DAT_1465a3278;

void FUN_142b422b0()
{
	DAT_1465a3278 = DAT_142c6756c * DAT_1465a3268;
}
}   // namespace f4m_142b422b0

// 1.10.163: 0x142b422d0
namespace f4m_142b422d0 {
extern float DAT_1465a3268;
extern float DAT_142c66a6c;
extern float DAT_1465a32a0;

void FUN_142b422d0()
{
	DAT_1465a32a0 = DAT_142c66a6c * DAT_1465a3268;
}
}   // namespace f4m_142b422d0

// 1.10.163: 0x142b422f0
namespace f4m_142b422f0 {
extern float DAT_1465a3268;
extern float DAT_142c9737c;
extern float DAT_1465a327c;

void FUN_142b422f0()
{
	DAT_1465a327c = DAT_142c9737c * DAT_1465a3268;
}
}   // namespace f4m_142b422f0

// 1.10.163: 0x142b42310
namespace f4m_142b42310 {
extern float DAT_1465a3268;
extern float DAT_142c4b1b8;
extern float DAT_1465a326c;

void FUN_142b42310()
{
	DAT_1465a326c = DAT_142c4b1b8 * DAT_1465a3268;
}
}   // namespace f4m_142b42310

// 1.10.163: 0x142b42330
namespace f4m_142b42330 {
extern float DAT_1465a3268;
extern float DAT_142c4b1c0;
extern float DAT_1465a3280;

void FUN_142b42330()
{
	DAT_1465a3280 = DAT_142c4b1c0 * DAT_1465a3268;
}
}   // namespace f4m_142b42330

// 1.10.163: 0x142b42350
namespace f4m_142b42350 {
extern float DAT_1465a3268;
extern float DAT_142d2bb84;
extern float DAT_1465a3284;

void FUN_142b42350()
{
	DAT_1465a3284 = DAT_142d2bb84 * DAT_1465a3268;
}
}   // namespace f4m_142b42350

// 1.10.163: 0x142b42370
namespace f4m_142b42370 {
extern float DAT_1465a3268;
extern float DAT_142c4cd98;
extern float DAT_1465a3288;

void FUN_142b42370()
{
	DAT_1465a3288 = DAT_142c4cd98 * DAT_1465a3268;
}
}   // namespace f4m_142b42370

// 1.10.163: 0x142b42390
namespace f4m_142b42390 {
// src: placeholder name FUN_142b42390 (dynamic initializer for 'bEnableBNetPlatform', PC_PDB_2019 0x142b42390)

extern SettingT<INISettingCollection> DAT_1438b0d70;
extern void FUN_142c04750();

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
        IniSettingAccess::AddToCollection(&DAT_1438b0d70);
    }
};

int FUN_142b42390()
{
    reinterpret_cast<SettingInit &>(DAT_1438b0d70).SettingInit::SettingInit();
    return atexit(FUN_142c04750);
}
}   // namespace f4m_142b42390

// 1.10.163: 0x142b42400
namespace f4m_142b42400 {
// src: placeholder name FUN_142b42400 (dynamic initializer for 'bEnableBNetPlatform', PC_PDB_2019 0x142b42400)

extern SettingT<INISettingCollection> DAT_1438b0db8;
extern void FUN_142c047a0();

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
        IniSettingAccess::AddToCollection(&DAT_1438b0db8);
    }
};

int FUN_142b42400()
{
    reinterpret_cast<SettingInit &>(DAT_1438b0db8).SettingInit::SettingInit();
    return atexit(FUN_142c047a0);
}
}   // namespace f4m_142b42400

// 1.10.163: 0x142b42470
namespace f4m_142b42470 {
// src: placeholder name FUN_142b42470 (dynamic initializer for 'bEnableBNetPlatform', PC_PDB_2019 0x142b42470)

extern SettingT<INISettingCollection> DAT_1438b0d88;
extern void FUN_142c047f0();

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
        IniSettingAccess::AddToCollection(&DAT_1438b0d88);
    }
};

int FUN_142b42470()
{
    reinterpret_cast<SettingInit &>(DAT_1438b0d88).SettingInit::SettingInit();
    return atexit(FUN_142c047f0);
}
}   // namespace f4m_142b42470

// 1.10.163: 0x142b42f10
namespace f4m_142b42f10 {
// src: placeholder name FUN_142b42f10 (dynamic initializer for 'bEnableBNetPlatform', PC_PDB_2019 0x142b42f10)

extern SettingT<INISettingCollection> DAT_1438b28e0;
extern void FUN_142c04ba0();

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
        IniSettingAccess::AddToCollection(&DAT_1438b28e0);
    }
};

int FUN_142b42f10()
{
    reinterpret_cast<SettingInit &>(DAT_1438b28e0).SettingInit::SettingInit();
    return atexit(FUN_142c04ba0);
}
}   // namespace f4m_142b42f10
