#include "f4_common.h"
#include <stdint.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include "Setting.h"
#include <stdlib.h>

// @f4 0x1425b1ce0
// BSPlatform::BSBNetEnvironment::BSBNetEnvironment   bsbnetenvironment.cpp:227
namespace f4m_1425b1cf0 {
// src: REASONED initializes the selected object fields to their observed default values.
uint8_t* InitializeFields0And8And10And18And20And28And30And38And40And44And48And4CAnd50And58And60And68(uint8_t* fields) {
    *reinterpret_cast<uint32_t*>(fields + 0) = 0;
    *reinterpret_cast<uint64_t*>(fields + 8) = 0;
    *reinterpret_cast<uint32_t*>(fields + 16) = 0;
    *reinterpret_cast<uint64_t*>(fields + 24) = 0;
    *reinterpret_cast<uint32_t*>(fields + 32) = 0;
    *reinterpret_cast<uint64_t*>(fields + 40) = 0;
    *reinterpret_cast<uint64_t*>(fields + 48) = 0;
    *reinterpret_cast<uint32_t*>(fields + 56) = 0;
    *reinterpret_cast<uint32_t*>(fields + 64) = 0;
    fields[68] = 0;
    *reinterpret_cast<uint32_t*>(fields + 72) = 0;
    *reinterpret_cast<uint16_t*>(fields + 76) = 0;
    *reinterpret_cast<uint64_t*>(fields + 80) = 0;
    *reinterpret_cast<uint32_t*>(fields + 88) = 0;
    *reinterpret_cast<uint64_t*>(fields + 96) = 0;
    *reinterpret_cast<uint32_t*>(fields + 104) = 0;
    return fields;
}
}   // namespace f4m_1425b1cf0

// @f4 0x1425b1d30
// BSPlatform::BSBNetEnvironment::SetEnvironment   bsbnetenvironment.cpp:238
namespace f4m_1425b1d40 {
struct ServiceConfiguration;
void BSPlatform_BSBNetEnvironment_SetToProduction(ServiceConfiguration *, bool);
void BSPlatform_BSBNetEnvironment_SetToDevelopment(ServiceConfiguration *, bool);
void BSPlatform_BSBNetEnvironment_SetToTesting(ServiceConfiguration *, bool);
void BSPlatform_BSBNetEnvironment_SetToIntegration(ServiceConfiguration *, bool);
void BSPlatform_BSBNetEnvironment_SetToStaging(ServiceConfiguration *, bool);
void BSPlatform_BSBNetEnvironment_SetToCertification(ServiceConfiguration *, bool);
void BSPlatform_BSBNetEnvironment_ApplyINIOverrides(ServiceConfiguration *);

void BSPlatform_BSBNetEnvironment_SetEnvironment(ServiceConfiguration *configuration, const char *name,
                   bool refresh, bool save) {
  if (_stricmp(name, "Auto") == 0)
    BSPlatform_BSBNetEnvironment_SetToProduction(configuration, save);
  else if (_stricmp(name, "Dev") == 0 || _stricmp(name, "Development") == 0 ||
           _stricmp(name, "Sandbox") == 0)
    BSPlatform_BSBNetEnvironment_SetToDevelopment(configuration, save);
  else if (_stricmp(name, "Test") == 0 || _stricmp(name, "Testing") == 0 ||
           _stricmp(name, "QA") == 0)
    BSPlatform_BSBNetEnvironment_SetToTesting(configuration, save);
  else if (_stricmp(name, "Int") == 0 || _stricmp(name, "Integration") == 0 ||
           _stricmp(name, "BGS") == 0)
    BSPlatform_BSBNetEnvironment_SetToIntegration(configuration, save);
  else if (_stricmp(name, "Stage") == 0 || _stricmp(name, "Staging") == 0)
    BSPlatform_BSBNetEnvironment_SetToStaging(configuration, save);
  else if (_stricmp(name, "Cert") == 0 || _stricmp(name, "CertB") == 0 ||
           _stricmp(name, "Certification") == 0)
    BSPlatform_BSBNetEnvironment_SetToCertification(configuration, save);
  else if (_stricmp(name, "Prod") == 0 || _stricmp(name, "Production") == 0 ||
           _stricmp(name, "Live") == 0)
    BSPlatform_BSBNetEnvironment_SetToProduction(configuration, save);
  if (refresh)
    BSPlatform_BSBNetEnvironment_ApplyINIOverrides(configuration);
}
}   // namespace f4m_1425b1d40

// @f4 0x1425b1f80
// BSPlatform::BSBNetEnvironment::QMinHttpResonseStatusToLog   bsbnetenvironment.cpp:298
namespace f4m_1425b1f90 {
// Returns the fixed value 0x190; what the value means is not known yet.
int BSPlatform_BSBNetEnvironment_QMinHttpResonseStatusToLog()
{
    return 0x190;
}
}   // namespace f4m_1425b1f90

// @f4 0x1425b1f90
// BSPlatform::BSBNetEnvironment::SetToDevelopment   bsbnetenvironment.cpp:311
namespace f4m_1425b1fa0 {
// A string member (16 bytes), set from a C string.
struct FUN_1425b1fa0_String
{
    void BSStringT_Set(const char* text, uint32_t length); // assigns (length 0: measure it)
    uint8_t data[0x10];
};

extern const char* DAT_1438b0be8;
extern const char* DAT_1438b0bf0;
extern const char* DAT_1438b0bf8;
extern const char* DAT_1438b0c00;
extern const char* DAT_1438b0c10;
extern const char* DAT_1438b0c18;
extern bool        DAT_1438b0c08;
extern bool        DAT_1438b0c09;
extern uint32_t    DAT_1438b0c0c;
extern bool        DAT_1465a3260;

// Reasoned: a block of default settings, filled from the global defaults.
struct FUN_1425b1fa0_Settings
{
    void BSPlatform_BSBNetEnvironment_SetToDevelopment(bool alternate);

    uint32_t             version;  // 0x00
    uint32_t             unk04;
    FUN_1425b1fa0_String name;     // 0x08
    FUN_1425b1fa0_String path;     // 0x18
    uint32_t             unk28;    // 0x28
    uint32_t             unk2C;    // 0x2c
    FUN_1425b1fa0_String format;   // 0x30
    uint32_t             unk40;    // 0x40
    bool                 unk44;    // 0x44
    uint8_t              unk45[3];
    uint32_t             unk48;    // 0x48
    bool                 unk4C;    // 0x4c
    bool                 unk4D;    // 0x4d
    uint8_t              unk4E[2];
    FUN_1425b1fa0_String extra1;   // 0x50
    FUN_1425b1fa0_String extra2;   // 0x60
};

void FUN_1425b1fa0_Settings::BSPlatform_BSBNetEnvironment_SetToDevelopment(bool alternate)
{
    version = 1;
    name.BSStringT_Set(alternate ? DAT_1438b0bf0 : DAT_1438b0be8, 0);
    path.BSStringT_Set(DAT_1438b0bf8, 0);
    unk28 = 5;
    unk2C = 6;
    format.BSStringT_Set(DAT_1438b0c00, 0);
    unk40 = 1;
    unk44 = DAT_1438b0c08;
    unk48 = DAT_1438b0c0c;
    unk4C = DAT_1438b0c09;
    unk4D = DAT_1465a3260;
    extra1.BSStringT_Set(DAT_1438b0c10, 0);
    extra2.BSStringT_Set(DAT_1438b0c18, 0);
}
}   // namespace f4m_1425b1fa0

// @f4 0x142b424d0
// `dynamic initializer for 'iEnableEventLogging''   bsbnetenvironment.cpp:38
namespace f4m_142b424e0 {
// src: placeholder name init_iEnableEventLogging (dynamic initializer for 'bEnableBNetPlatform', PC_PDB_2019 0x142b424e0)

extern SettingT<INISettingCollection> iEnableEventLogging_f;
extern void destroy_iEnableEventLogging();

struct IniSettingAccess : SettingT<INISettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(etMemContextS) { etMemContextS = value; }
    ~ContextScope() { etMemContextS = previous; }
};

struct SettingLifetime {
    ~SettingLifetime();   // Setting::~Setting
};

struct SettingInit : SettingLifetime {
    __forceinline SettingInit()
    {
        ContextScope scope(99);
        IniSettingAccess::AddToCollection(&iEnableEventLogging_f);
    }
};

int init_iEnableEventLogging()
{
    reinterpret_cast<SettingInit &>(iEnableEventLogging_f).SettingInit::SettingInit();
    return atexit(destroy_iEnableEventLogging);
}
}   // namespace f4m_142b424e0

// @f4 0x142b42540
// `dynamic initializer for 'iEnableLogging''   bsbnetenvironment.cpp:36
namespace f4m_142b42550 {
// src: placeholder name init_iEnableLogging (dynamic initializer for 'bEnableBNetPlatform', PC_PDB_2019 0x142b42550)

extern SettingT<INISettingCollection> iEnableLogging_f;
extern void destroy_iEnableLogging();

struct IniSettingAccess : SettingT<INISettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(etMemContextS) { etMemContextS = value; }
    ~ContextScope() { etMemContextS = previous; }
};

struct SettingLifetime {
    ~SettingLifetime();   // Setting::~Setting
};

struct SettingInit : SettingLifetime {
    __forceinline SettingInit()
    {
        ContextScope scope(99);
        IniSettingAccess::AddToCollection(&iEnableLogging_f);
    }
};

int init_iEnableLogging()
{
    reinterpret_cast<SettingInit &>(iEnableLogging_f).SettingInit::SettingInit();
    return atexit(destroy_iEnableLogging);
}
}   // namespace f4m_142b42550

// @f4 0x142b425b0
// `dynamic initializer for 'iIsLiveEventLogging''   bsbnetenvironment.cpp:39
namespace f4m_142b425c0 {
// src: placeholder name init_iIsLiveEventLogging (dynamic initializer for 'bEnableBNetPlatform', PC_PDB_2019 0x142b425c0)

extern SettingT<INISettingCollection> iIsLiveEventLogging_f;
extern void destroy_iIsLiveEventLogging();

struct IniSettingAccess : SettingT<INISettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(etMemContextS) { etMemContextS = value; }
    ~ContextScope() { etMemContextS = previous; }
};

struct SettingLifetime {
    ~SettingLifetime();   // Setting::~Setting
};

struct SettingInit : SettingLifetime {
    __forceinline SettingInit()
    {
        ContextScope scope(99);
        IniSettingAccess::AddToCollection(&iIsLiveEventLogging_f);
    }
};

int init_iIsLiveEventLogging()
{
    reinterpret_cast<SettingInit &>(iIsLiveEventLogging_f).SettingInit::SettingInit();
    return atexit(destroy_iIsLiveEventLogging);
}
}   // namespace f4m_142b425c0

// @f4 0x142b42620
// `dynamic initializer for 'iMinHttpResonseStatusToLog''   bsbnetenvironment.cpp:37
namespace f4m_142b42630 {
// src: placeholder name init_iMinHttpResonseStatusToLog (dynamic initializer for 'bEnableBNetPlatform', PC_PDB_2019 0x142b42630)

extern SettingT<INISettingCollection> iMinHttpResonseStatusToLog_f;
extern void destroy_iMinHttpResonseStatusToLog();

struct IniSettingAccess : SettingT<INISettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(etMemContextS) { etMemContextS = value; }
    ~ContextScope() { etMemContextS = previous; }
};

struct SettingLifetime {
    ~SettingLifetime();   // Setting::~Setting
};

struct SettingInit : SettingLifetime {
    __forceinline SettingInit()
    {
        ContextScope scope(99);
        IniSettingAccess::AddToCollection(&iMinHttpResonseStatusToLog_f);
    }
};

int init_iMinHttpResonseStatusToLog()
{
    reinterpret_cast<SettingInit &>(iMinHttpResonseStatusToLog_f).SettingInit::SettingInit();
    return atexit(destroy_iMinHttpResonseStatusToLog);
}
}   // namespace f4m_142b42630

// @f4 0x142b42690
// `dynamic initializer for 'sAccountsURL''   bsbnetenvironment.cpp:41
namespace f4m_142b426a0 {
// src: placeholder name init_sAccountsURL (dynamic initializer for 'bEnableBNetPlatform', PC_PDB_2019 0x142b426a0)

extern SettingT<INISettingCollection> sAccountsURL_f;
extern void destroy_sAccountsURL();

struct IniSettingAccess : SettingT<INISettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(etMemContextS) { etMemContextS = value; }
    ~ContextScope() { etMemContextS = previous; }
};

struct SettingLifetime {
    ~SettingLifetime();   // Setting::~Setting
};

struct SettingInit : SettingLifetime {
    __forceinline SettingInit()
    {
        ContextScope scope(99);
        IniSettingAccess::AddToCollection(&sAccountsURL_f);
    }
};

int init_sAccountsURL()
{
    reinterpret_cast<SettingInit &>(sAccountsURL_f).SettingInit::SettingInit();
    return atexit(destroy_sAccountsURL);
}
}   // namespace f4m_142b426a0

// @f4 0x142b42700
// `dynamic initializer for 'sBethesdaBeamKey''   bsbnetenvironment.cpp:28
namespace f4m_142b42710 {
// src: placeholder name init_sBethesdaBeamKey (dynamic initializer for 'bEnableBNetPlatform', PC_PDB_2019 0x142b42710)

extern SettingT<INISettingCollection> sBethesdaBeamKey_f;
extern void destroy_sBethesdaBeamKey();

struct IniSettingAccess : SettingT<INISettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(etMemContextS) { etMemContextS = value; }
    ~ContextScope() { etMemContextS = previous; }
};

struct SettingLifetime {
    ~SettingLifetime();   // Setting::~Setting
};

struct SettingInit : SettingLifetime {
    __forceinline SettingInit()
    {
        ContextScope scope(99);
        IniSettingAccess::AddToCollection(&sBethesdaBeamKey_f);
    }
};

int init_sBethesdaBeamKey()
{
    reinterpret_cast<SettingInit &>(sBethesdaBeamKey_f).SettingInit::SettingInit();
    return atexit(destroy_sBethesdaBeamKey);
}
}   // namespace f4m_142b42710

// @f4 0x142b42770
// `dynamic initializer for 'sBethesdaLoggingKey''   bsbnetenvironment.cpp:34
namespace f4m_142b42780 {
// src: placeholder name init_sBethesdaLoggingKey (dynamic initializer for 'sBethesdaLoggingKey', PC_PDB_2019 0x142b42780)

extern SettingT<INISettingCollection> sBethesdaLoggingKey_f;
extern void destroy_sBethesdaLoggingKey();

struct IniSettingAccess : SettingT<INISettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(etMemContextS) { etMemContextS = value; }
    ~ContextScope() { etMemContextS = previous; }
};

struct SettingLifetime {
    ~SettingLifetime();   // Setting::~Setting
};

struct SettingInit : SettingLifetime {
    __forceinline SettingInit()
    {
        ContextScope scope(99);
        IniSettingAccess::AddToCollection(&sBethesdaLoggingKey_f);
    }
};

int init_sBethesdaLoggingKey()
{
    reinterpret_cast<SettingInit &>(sBethesdaLoggingKey_f).SettingInit::SettingInit();
    return atexit(destroy_sBethesdaLoggingKey);
}
}   // namespace f4m_142b42780

// @f4 0x142b427e0
// `dynamic initializer for 'sBethesdaOAuthId''   bsbnetenvironment.cpp:29
namespace f4m_142b427f0 {
// src: placeholder name init_sBethesdaOAuthId (dynamic initializer for 'bEnableBNetPlatform', PC_PDB_2019 0x142b427f0)

extern SettingT<INISettingCollection> sBethesdaOAuthId_f;
extern void destroy_sBethesdaOAuthId();

struct IniSettingAccess : SettingT<INISettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(etMemContextS) { etMemContextS = value; }
    ~ContextScope() { etMemContextS = previous; }
};

struct SettingLifetime {
    ~SettingLifetime();   // Setting::~Setting
};

struct SettingInit : SettingLifetime {
    __forceinline SettingInit()
    {
        ContextScope scope(99);
        IniSettingAccess::AddToCollection(&sBethesdaOAuthId_f);
    }
};

int init_sBethesdaOAuthId()
{
    reinterpret_cast<SettingInit &>(sBethesdaOAuthId_f).SettingInit::SettingInit();
    return atexit(destroy_sBethesdaOAuthId);
}
}   // namespace f4m_142b427f0

// @f4 0x142b42850
// `dynamic initializer for 'sModsURL''   bsbnetenvironment.cpp:42
namespace f4m_142b42860 {
// src: placeholder name init_sModsURL (dynamic initializer for 'bEnableBNetPlatform', PC_PDB_2019 0x142b42860)

extern SettingT<INISettingCollection> sModsURL_f;
extern void destroy_sModsURL();

struct IniSettingAccess : SettingT<INISettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(etMemContextS) { etMemContextS = value; }
    ~ContextScope() { etMemContextS = previous; }
};

struct SettingLifetime {
    ~SettingLifetime();   // Setting::~Setting
};

struct SettingInit : SettingLifetime {
    __forceinline SettingInit()
    {
        ContextScope scope(99);
        IniSettingAccess::AddToCollection(&sModsURL_f);
    }
};

int init_sModsURL()
{
    reinterpret_cast<SettingInit &>(sModsURL_f).SettingInit::SettingInit();
    return atexit(destroy_sModsURL);
}
}   // namespace f4m_142b42860

// @f4 0x142c04740
// `dynamic atexit destructor for 'iBethesdaEntitlementsProductId''
namespace f4m_142c04750 {
// `dynamic atexit destructor for 'iBethesdaEntitlementsProductId'' (BSModsManager.cpp)
// src: PC_PDB_2019 0x142c04750
// The object (key "iBethesdaEntitlementsProductId:Bethesda.net") is not in the shared symbol map yet, so it is referenced by address.
extern SettingT<INISettingCollection> iBethesdaEntitlementsProductId_f;

void destroy_iBethesdaEntitlementsProductId()
{
    iBethesdaEntitlementsProductId_f.~SettingT<INISettingCollection>();
}
}   // namespace f4m_142c04750

// @f4 0x142c04790
// `dynamic atexit destructor for 'iBethesdaLoggingProductId''
namespace f4m_142c047a0 {
// `dynamic atexit destructor for 'iBethesdaLoggingProductId'' (BSModsManager.cpp)
// src: PC_PDB_2019 0x142c047a0
// The object (key "iBethesdaLoggingProductId:Bethesda.net") is not in the shared symbol map yet, so it is referenced by address.
extern SettingT<INISettingCollection> iBethesdaLoggingProductId_f;

void destroy_iBethesdaLoggingProductId()
{
    iBethesdaLoggingProductId_f.~SettingT<INISettingCollection>();
}
}   // namespace f4m_142c047a0

// @f4 0x142c047e0
// `dynamic atexit destructor for 'iBethesdaMotdProductId''
namespace f4m_142c047f0 {
extern SettingT<INISettingCollection> iBethesdaMotdProductId_f;

void destroy_iBethesdaMotdProductId()
{
    iBethesdaMotdProductId_f.~SettingT();
}
}   // namespace f4m_142c047f0

// @f4 0x142c04830
// `dynamic atexit destructor for 'iEnableEventLogging''
namespace f4m_142c04840 {
extern SettingT<INISettingCollection> iEnableEventLogging_f;

// src: PC_PDB_2019 0x142c04840
void destroy_iEnableEventLogging() {
    iEnableEventLogging_f.SettingT<INISettingCollection>::~SettingT();
}
}   // namespace f4m_142c04840

// @f4 0x142c04880
// `dynamic atexit destructor for 'iEnableLogging''
namespace f4m_142c04890 {
// `dynamic atexit destructor for 'iEnableLogging'' (BSModsManager.cpp)
// src: PC_PDB_2019 0x142c04890
// The object (key "iEnableLogging:Bethesda.net") is not in the shared symbol map yet, so it is referenced by address.
extern SettingT<INISettingCollection> iEnableLogging_f;

void destroy_iEnableLogging()
{
    iEnableLogging_f.~SettingT<INISettingCollection>();
}
}   // namespace f4m_142c04890

// @f4 0x142c048d0
// `dynamic atexit destructor for 'iIsLiveEventLogging''
namespace f4m_142c048e0 {
// `dynamic atexit destructor for 'iIsLiveEventLogging'' (BSModsManager.cpp)
// src: PC_PDB_2019 0x142c048e0
// The object (key "iIsLiveEventLogging:Bethesda.net") is not in the shared symbol map yet, so it is referenced by address.
extern SettingT<INISettingCollection> iIsLiveEventLogging_f;

void destroy_iIsLiveEventLogging()
{
    iIsLiveEventLogging_f.~SettingT<INISettingCollection>();
}
}   // namespace f4m_142c048e0

// @f4 0x142c04920
// `dynamic atexit destructor for 'iMinHttpResonseStatusToLog''
namespace f4m_142c04930 {
extern SettingT<INISettingCollection> iMinHttpResonseStatusToLog_f;

// Atexit destructor of the INI setting iMinHttpResonseStatusToLog (BSBNetEnvironment.cpp).
// src: PC_PDB_2019 0x142c04930
void destroy_iMinHttpResonseStatusToLog()
{
    iMinHttpResonseStatusToLog_f.~SettingT();
}
}   // namespace f4m_142c04930

// @f4 0x142c04970
// `dynamic atexit destructor for 'sAccountsURL''
namespace f4m_142c04980 {
// `dynamic atexit destructor for 'sAccountsURL'' (BSModsManager.cpp)
// src: PC_PDB_2019 0x142c04980
// The object (key "sAccountsURL:Bethesda.net") is not in the shared symbol map yet, so it is referenced by address.
extern SettingT<INISettingCollection> sAccountsURL_f;

void destroy_sAccountsURL()
{
    sAccountsURL_f.~SettingT<INISettingCollection>();
}
}   // namespace f4m_142c04980

// @f4 0x142c049c0
// `dynamic atexit destructor for 'sBethesdaBeamKey''
namespace f4m_142c049d0 {
// `dynamic atexit destructor for 'sBethesdaBeamKey'' (BSModsManager.cpp)
// src: PC_PDB_2019 0x142c049d0
// The object (key "sBethesdaBeamKey:Bethesda.net") is not in the shared symbol map yet, so it is referenced by address.
extern SettingT<INISettingCollection> sBethesdaBeamKey_f;

void destroy_sBethesdaBeamKey()
{
    sBethesdaBeamKey_f.~SettingT<INISettingCollection>();
}
}   // namespace f4m_142c049d0

// @f4 0x142c04a10
// `dynamic atexit destructor for 'sBethesdaLoggingKey''
namespace f4m_142c04a20 {
// `dynamic atexit destructor for 'sBethesdaLoggingKey'' (BSModsManager.cpp)
// src: PC_PDB_2019 0x142c04a20
// The object (key "sBethesdaLoggingKey:Bethesda.net") is not in the shared symbol map yet, so it is referenced by address.
extern SettingT<INISettingCollection> sBethesdaLoggingKey_f;

void destroy_sBethesdaLoggingKey()
{
    sBethesdaLoggingKey_f.~SettingT<INISettingCollection>();
}
}   // namespace f4m_142c04a20

// @f4 0x142c04a60
// `dynamic atexit destructor for 'sBethesdaOAuthId''
namespace f4m_142c04a70 {
// `dynamic atexit destructor for 'sBethesdaOAuthId'' (BSModsManager.cpp)
// src: PC_PDB_2019 0x142c04a70
// The object (key "sBethesdaOAuthId:Bethesda.net") is not in the shared symbol map yet, so it is referenced by address.
extern SettingT<INISettingCollection> sBethesdaOAuthId_f;

void destroy_sBethesdaOAuthId()
{
    sBethesdaOAuthId_f.~SettingT<INISettingCollection>();
}
}   // namespace f4m_142c04a70

// @f4 0x142c04ab0
// `dynamic atexit destructor for 'sModsURL''
namespace f4m_142c04ac0 {
// `dynamic atexit destructor for 'sModsURL'' (BSModsManager.cpp)
// src: PC_PDB_2019 0x142c04ac0
// The object (key "sModsURL:Bethesda.net") is not in the shared symbol map yet, so it is referenced by address.
extern SettingT<INISettingCollection> sModsURL_f;

void destroy_sModsURL()
{
    sModsURL_f.~SettingT<INISettingCollection>();
}
}   // namespace f4m_142c04ac0
