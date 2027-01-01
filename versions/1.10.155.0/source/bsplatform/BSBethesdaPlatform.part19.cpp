#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <stdlib.h>
#include <intrin.h>
#include "MemoryManager.h"
#include <functional>
#include <utility>

// @f4 0x142572250
// BSPlatform::BSBethesdaPlatform::Initialize   bsbethesdaplatform.cpp:159
namespace f4m_142572260 {
// ---- globals of the unit -------------------------------------------------
extern bool DAT_1438ad930;                 // bEnableBNetPlatform
extern const char DAT_143038598[];         // "FALLOUT4"
extern const char* DAT_1436d4b40;          // sLanguage.uValue.str
extern const char* DAT_1438ad948;          // sBNetEnvironment.uValue.str
extern const char DAT_142c4bb83[];         // empty text used as the default value
extern unsigned int DAT_1438ad918;         // uBdkJobThreadCount

// ---- helpers of the platform --------------------------------------------
void BSPlatform_BSBethesdaPlatform_SetCountryCode(void* platform, const char* countryCode);
void BSPlatform_BSBethesdaPlatform_SetLanguageCode(void* platform, const char* languageCode);
void BSPlatform_BSBNetEnvironment_SetEnvironment(void* environment, const char* name, bool a, bool b, int issuerId);
unsigned __int64 impl_StringUtil_CodePointLength(const char* text);
void detail_FixedString_Append(void* destination, const char* text);
void detail_FixedString_Append_2(void* destination, const char* text, unsigned __int64 length);
void detail_FixedString_Append_3(void* destination, const char* text);
void OnBDKError();
void ServerInfo_UrlPort_dtor(void* serverInfo);
void impl_StringUtil_SafeCopy(const char* source, char* destination, unsigned __int64 size);
void bnet_ServerInfo_ctor(void* serverInfo, unsigned char target);
void bnet_BNetOption_SetSystemEnabled(void* option, int server, bool enabled);
void bnet_BNetOption_SetJobThreadCount(void* option, unsigned int count);
int bnet_LanguageStringToEnum(const char* language);
void BSPlatform_BSCreationClubManager_Initialize(void* manager);
void BSPlatform_BSBizIntEventManager_HandleBNetInitialize(void* eventManager);

// ---- bnet value types ---------------------------------------------------
template <int N> struct FixedString {
    unsigned __int64 m_reserved;
    unsigned __int64 m_length;
    char m_buffer[N];

    void Clear() { m_length = 0; m_buffer[0] = 0; }
};

namespace bnet {
class Allocator {
public:
    void* m_allocate;
    void* m_release;
    void* m_context;
};

struct _FUN_1425a7e60 : Allocator {
    _FUN_1425a7e60(void* (*allocate)(unsigned __int64), void (*release)(void*));
};

enum LoggerSeverity {};
enum LoggerChannel {};

struct Product {
    char m_name[128];                          // 0x00
    char m_version[32];                        // 0x80
    FixedString<256> m_beamKey;                // 0xa0
    FixedString<33> m_webPurifyKey;            // 0x1b0
    FixedString<256> m_oauthClientId;          // 0x1e8
    FixedString<33> m_applicationId;           // 0x2f8
    FixedString<256> m_notificationsProductId; // 0x330
    FixedString<33> m_gspApiKey;               // 0x440
    FixedString<256> m_bnetKey;                // 0x478
    bool m_shouldUseBeamAuth;                  // 0x588
    __int64 m_loggingProductId;                // 0x590
    FixedString<129> m_loggingSecretKey;       // 0x598
    int m_BILoggingPlatform;                   // 0x630
    bool m_automatedMetricsLogging;            // 0x634
};

struct BNetOption {
    unsigned char m_data[0x360];
    ~BNetOption();
};

struct _FUN_1425ae1f0 : BNetOption {
    _FUN_1425ae1f0(const Allocator& allocator, void (*logger)(LoggerSeverity, LoggerChannel, const char*), unsigned int count, bool flag);
};

struct _FUN_142577860 {
    unsigned char m_data[0x150];
    _FUN_142577860(void (*handler)());
    ~_FUN_142577860() { m_data[0] = 0; }
};

class Gateway {
public:
    enum Environment {};
    unsigned char m_target;
};

class ServerInfo {
public:
    struct UrlPort {
        unsigned char m_data[0x230];
        ~UrlPort();
    };
    UrlPort m_ports[20];
    unsigned char m_tail[0x10];
};

struct _FUN_1425ad3c0 : ServerInfo {
    _FUN_1425ad3c0(Gateway gateway);
};
}

unsigned char BSPlatform_ConvertBdk(int environment);
bnet::Gateway* bnet_Gateway_ctor(bnet::Gateway* gateway, unsigned char environment);

// ---- platform classes ---------------------------------------------------
int bnet_BNet_Initialize(void* product, int language, void* servers, void* terminatedCallback, const bnet::_FUN_142577860& callback, void* option);

namespace BSPlatform {
class BSBethesdaPlatform;

class BSBNetAccountManager {
public:
    void* m_unused0;
    void* m_unused1;
    void* m_unused2;
    void* m_unused3;
    BSBNetAccountManager(BSBethesdaPlatform* platform);
    void Initialize(int productId);
};

class BSModsManager {
public:
    void* m_unused0;
    void* m_unused1;
    void* m_unused2;
    void* m_unused3;
    void* m_unused4;
    void* m_unused5;
    void* m_unused6;
    BSModsManager(BSBethesdaPlatform* platform, BSBNetAccountManager* accountManager);
    void Initialize();
};

class BSCreationClubManager {
public:
    void* m_unused0;
    void* m_unused1;
    void* m_unused2;
    void* m_unused3;
    void* m_unused4;
    BSCreationClubManager(BSBethesdaPlatform* platform, BSBNetAccountManager* accountManager);
};

class BSCoreServicesManager {
public:
    void* m_unused0;
    void* m_unused1;
    void* m_unused2;
    void* m_unused3;
    BSCoreServicesManager(BSBethesdaPlatform* platform);
    void Initialize(int productId);
};

struct BSBNetEnvironment {
    int eEnvironment;                     // 0x00
    unsigned char m_pad04[4];
    const char* sBeamKey;                 // 0x08
    unsigned char m_pad10[8];
    const char* sOAuthId;                 // 0x18
    unsigned char m_pad20[8];
    int iEntitlementsProductId;           // 0x28
    int iMotdProductId;                   // 0x2c
    const char* sLoggingKey;              // 0x30
    unsigned char m_pad38[8];
    int iLoggingProductId;                // 0x40
    unsigned char m_pad44[0x2c];
};

struct BSString {
    const char* pString;
    void* pAllocationInfo;

    const char* c_str() const { return pString != 0 ? pString : DAT_142c4bb83; }
};

class BSBethesdaPlatform {
public:
    unsigned char m_pad00[9];
    bool bEnablePlatform;                                  // 0x09
    bool bInitialized;                                     // 0x0a
    bool bEditor;                                          // 0x0b
    unsigned char m_pad0c[4];
    BSBNetEnvironment Environment;                         // 0x10
    BSString sCountryCode;                                 // 0x80
    BSString sLanguageCode;                                // 0x90
    BSBNetAccountManager* pAccountManager;                 // 0xa0
    BSModsManager* pModsManager;                           // 0xa8
    BSCreationClubManager* pCreationClubManager;           // 0xb0
    BSCoreServicesManager* pCoreServicesManager;           // 0xb8
    unsigned char BizIntEventManager[0x88];                // 0xc0
    unsigned char AsyncRequests[0x38];                     // 0x148
    void* pTerminatedCallback;                             // 0x180

    void Initialize(bool abEditor, int aiIssuerId);        // src: PC_PDB_2019 0x142572260
};
}

// Starts the platform services: the Bethesda.net gateway, the account, mods, Creation Club and core services managers.
void BSPlatform::BSBethesdaPlatform::Initialize(bool abEditor, int aiIssuerId)
{
    this->bEnablePlatform = DAT_1438ad930;
    this->bEditor = abEditor;

    if (this->bEnablePlatform && !this->bInitialized)
    {
        bnet::Product product;

        BSPlatform_BSBethesdaPlatform_SetCountryCode(this, 0);
        BSPlatform_BSBethesdaPlatform_SetLanguageCode(this, DAT_1436d4b40);

        BSPlatform_BSBNetEnvironment_SetEnvironment(&this->Environment, DAT_1438ad948, true, this->bEditor, aiIssuerId);

        const char* pString = this->Environment.sBeamKey != 0 ? this->Environment.sBeamKey : DAT_142c4bb83;

        product.m_beamKey.Clear();
        detail_FixedString_Append(&product.m_beamKey, pString);

        product.m_webPurifyKey.Clear();
        detail_FixedString_Append_2(&product.m_webPurifyKey, DAT_142c4bb83, impl_StringUtil_CodePointLength(DAT_142c4bb83));

        product.m_oauthClientId.Clear();
        product.m_applicationId.Clear();
        product.m_notificationsProductId.Clear();
        product.m_gspApiKey.Clear();
        detail_FixedString_Append_2(&product.m_gspApiKey, DAT_142c4bb83, impl_StringUtil_CodePointLength(DAT_142c4bb83));

        product.m_bnetKey.Clear();
        product.m_shouldUseBeamAuth = true;
        product.m_loggingProductId = 0;
        product.m_loggingSecretKey.Clear();
        product.m_BILoggingPlatform = 0;
        product.m_automatedMetricsLogging = true;

        impl_StringUtil_SafeCopy(DAT_142c4bb83, product.m_name, 0x80);
        impl_StringUtil_SafeCopy(DAT_142c4bb83, product.m_version, 0x20);
        impl_StringUtil_SafeCopy(DAT_143038598, product.m_name, 0x80);

        product.m_shouldUseBeamAuth = true;

        const char* pOAuthId = this->Environment.sOAuthId != 0 ? this->Environment.sOAuthId : DAT_142c4bb83;
        product.m_oauthClientId.Clear();
        detail_FixedString_Append(&product.m_oauthClientId, pOAuthId);

        const char* pLoggingKey = this->Environment.sLoggingKey != 0 ? this->Environment.sLoggingKey : DAT_142c4bb83;
        product.m_loggingSecretKey.Clear();
        detail_FixedString_Append_3(&product.m_loggingSecretKey, pLoggingKey);

        product.m_loggingProductId = this->Environment.iLoggingProductId;
        product.m_automatedMetricsLogging = false;

        bnet::Gateway gateway;
        bnet::_FUN_1425ad3c0 servers(*bnet_Gateway_ctor(&gateway, BSPlatform_ConvertBdk(this->Environment.eEnvironment)));

        bnet::_FUN_1425ae1f0 options(bnet::_FUN_1425a7e60(malloc, free), 0, 4, false);
        bnet_BNetOption_SetSystemEnabled(&options, 5, true);
        bnet_BNetOption_SetSystemEnabled(&options, 15, true);
        bnet_BNetOption_SetSystemEnabled(&options, 4, true);
        bnet_BNetOption_SetSystemEnabled(&options, 14, true);
        bnet_BNetOption_SetSystemEnabled(&options, 2, true);
        bnet_BNetOption_SetSystemEnabled(&options, 6, true);
        bnet_BNetOption_SetSystemEnabled(&options, 10, true);
        bnet_BNetOption_SetJobThreadCount(&options, DAT_1438ad918);


        int bnetResult = bnet_BNet_Initialize(&product,
                                       bnet_LanguageStringToEnum(this->sLanguageCode.c_str()),
                                       &servers,
                                       this->pTerminatedCallback, bnet::_FUN_142577860(OnBDKError), &options);

        if (bnetResult == 0)
        {
            this->bInitialized = true;

            if (this->pAccountManager == 0)
            {
                BSBNetAccountManager* pManager = new BSBNetAccountManager(this);
                this->pAccountManager = pManager;
                if (pManager != 0)
                    pManager->Initialize(this->Environment.iEntitlementsProductId);
            }

            if (this->pModsManager == 0)
            {
                this->pModsManager = new BSModsManager(this, this->pAccountManager);
                if (this->pModsManager != 0)
                    this->pModsManager->Initialize();
            }

            if (this->pCreationClubManager == 0)
            {
                this->pCreationClubManager = new BSCreationClubManager(this, this->pAccountManager);
                if (this->pCreationClubManager != 0)
                    BSPlatform_BSCreationClubManager_Initialize(this->pCreationClubManager);
            }

            if (this->pCoreServicesManager == 0)
            {
                this->pCoreServicesManager = new BSCoreServicesManager(this);
                if (this->pCoreServicesManager != 0)
                    this->pCoreServicesManager->Initialize(this->Environment.iMotdProductId);
            }

            BSPlatform_BSBizIntEventManager_HandleBNetInitialize(this->BizIntEventManager);
        }
    }
}
}   // namespace f4m_142572260

// @f4 0x142572730
// BSPlatform::BSBethesdaPlatform::Shutdown   bsbethesdaplatform.cpp:258
namespace f4m_142572740 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* manager, void* state);

struct PlatformServices {
    uint8_t unk00[0xa0];
    void* accountManager;
    void* modsManager;
    void* contentManager;
    void* coreServices;
    uint8_t eventManager[8];
};

void BSPlatform_BSBizIntEventManager_HandleBNetShutdown(void* eventManager);
void BSPlatform_BSCoreServicesManager_Shutdown(void* manager);
void BSPlatform_BSCreationClubManager_Shutdown(void* manager);
void BSPlatform_BSModsManager_Shutdown(void* manager);
void BSPlatform_BSBNetAccountManager_Shutdown(void* manager);
void bnet_BNet_Terminate();
void BSPlatform_BSCoreServicesManager_dtor(void* manager);
void BSPlatform_BSCreationClubManager_dtor(void* manager);
void BSPlatform_BSModsManager_dtor(void* manager);
void BSPlatform_BSBNetAccountManager_dtor(void* manager);

// Shuts down the platform services, then destroys and frees each manager.
void BSPlatform_BSBethesdaPlatform_Shutdown(PlatformServices* services)
{
    BSPlatform_BSBizIntEventManager_HandleBNetShutdown(services->eventManager);
    if (services->coreServices) {
        BSPlatform_BSCoreServicesManager_Shutdown(services->coreServices);
    }
    if (services->contentManager) {
        BSPlatform_BSCreationClubManager_Shutdown(services->contentManager);
    }
    if (services->modsManager) {
        BSPlatform_BSModsManager_Shutdown(services->modsManager);
    }
    if (services->accountManager) {
        BSPlatform_BSBNetAccountManager_Shutdown(services->accountManager);
    }
    bnet_BNet_Terminate();

    void* coreServices = services->coreServices;
    if (coreServices) {
        BSPlatform_BSCoreServicesManager_dtor(coreServices);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(coreServices, false);
    }
    void* contentManager = services->contentManager;
    services->coreServices = 0;
    if (contentManager) {
        BSPlatform_BSCreationClubManager_dtor(contentManager);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(contentManager, false);
    }
    void* modsManager = services->modsManager;
    services->contentManager = 0;
    if (modsManager) {
        BSPlatform_BSModsManager_dtor(modsManager);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(modsManager, false);
    }
    void* accountManager = services->accountManager;
    services->modsManager = 0;
    if (accountManager) {
        BSPlatform_BSBNetAccountManager_dtor(accountManager);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(accountManager, false);
    }
    services->accountManager = 0;
}
}   // namespace f4m_142572740

// @f4 0x1425728e0
// BSPlatform::BSBethesdaPlatform::Update   bsbethesdaplatform.cpp:300
namespace f4m_1425728f0 {
struct Object;

struct Object
{
	char pad00[0x9];
	unsigned char u9;
	unsigned char ua;
	char pad0b[0x95];
	unsigned __int64 ua0;
	unsigned __int64 ua8;
	unsigned __int64 ub0;
	unsigned __int64 ub8;
};

void bnet_BNet_Pump();
void BSPlatform_BSBNetAccountManager_Update(unsigned __int64);
void BSPlatform_BSModsManager_Update(unsigned __int64);
void BSPlatform_BSCreationClubManager_Update(unsigned __int64);
void BSPlatform_BSCoreServicesManager_Update(unsigned __int64);

void BSPlatform_BSBethesdaPlatform_Update(Object* apThis)
{
	if (apThis->u9)
	{
	if (apThis->ua)
	{
	bnet_BNet_Pump();
	unsigned __int64 v0 = apThis->ua0;
	if (v0)
	{
	BSPlatform_BSBNetAccountManager_Update(v0);
	}
	unsigned __int64 v1 = apThis->ua8;
	if (v1)
	{
	BSPlatform_BSModsManager_Update(v1);
	}
	unsigned __int64 v2 = apThis->ub0;
	if (v2)
	{
	BSPlatform_BSCreationClubManager_Update(v2);
	}
	unsigned __int64 v3 = apThis->ub8;
	if (v3)
	{
	BSPlatform_BSCoreServicesManager_Update(v3);
	return;
	}
	}
	}
}
}   // namespace f4m_1425728f0
