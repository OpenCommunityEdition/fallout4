#include "f4_common.h"
#include <string.h>
#include <new>
#include <windows.h>

// @f4 0x1414816a0
// BSSteamSystemUtility::BSSteamSystemUtility   bssteamsystemutility.cpp:54
namespace f4m_1414816b0 {
extern "C" {
extern const void* const DAT_142db6238[];
extern const void* const DAT_142db6258[];
extern const void* const DAT_142db6278[];
extern const void* const DAT_142db62d8[];
extern unsigned char DAT_145adf980[];
extern void BSSteamSystemUtility_OnOverlayActivated();
extern void BSSteamSystemUtility_OnDLCInstalled();
void BSSystemUtility_ctor(void* object);
void memset_f(__int64 destination, int value, unsigned __int64 count);
__declspec(dllimport) void SteamAPI_RegisterCallback(void* callback, int id);
}

// Steam callback object layout (PDB 1.10.155).
struct SteamCallback
{
    const void* vftable;        // 0x00
    uint8_t flags;              // 0x08
    uint8_t pad09[3];           // 0x09
    uint32_t callbackId;        // 0x0c
    void* obj;                  // 0x10
    void (*func)();             // 0x18
};

// Steam call-result object layout (PDB 1.10.155).
struct SteamCallResult
{
    const void* vftable;        // 0x00
    uint8_t flags;              // 0x08
    uint8_t pad09[3];           // 0x09
    uint32_t callbackId;        // 0x0c
    __int64 apiCall;            // 0x10
    void* obj;                  // 0x18
    void (*func)();             // 0x20
};

struct BSSteamSystemUtility
{
    const void* vftable;        // 0x000
    uint8_t basePad[0xe8 - 8];  // 0x008
    SteamCallback overlay;      // 0x0e8
    SteamCallback dlc;          // 0x108
    bool initialized;           // 0x128
    uint8_t pad129[7];          // 0x129
    SteamCallResult auth;       // 0x130

    // src: PC_PDB_2019 0x1414816b0
    BSSteamSystemUtility();
};

BSSteamSystemUtility::BSSteamSystemUtility()
{
    BSSystemUtility_ctor(this);

    SteamCallback* overlay = &this->overlay;
    this->vftable = DAT_142db62d8;
    uint32_t zero = 0;
    overlay->flags = 0;
    overlay->vftable = DAT_142db6238;
    overlay->callbackId = zero;
    overlay->obj = this;
    overlay->func = BSSteamSystemUtility_OnOverlayActivated;
    if (BSSteamSystemUtility_OnOverlayActivated != nullptr)
    {
        overlay->obj = this;
        overlay->func = BSSteamSystemUtility_OnOverlayActivated;
        SteamAPI_RegisterCallback(overlay, 331);
    }

    SteamCallback* dlc = &this->dlc;
    dlc->vftable = DAT_142db6258;
    dlc->flags = static_cast<uint8_t>(zero);
    dlc->callbackId = zero;
    dlc->obj = this;
    dlc->func = BSSteamSystemUtility_OnDLCInstalled;
    if (BSSteamSystemUtility_OnDLCInstalled != nullptr)
    {
        dlc->obj = this;
        dlc->func = BSSteamSystemUtility_OnDLCInstalled;
        SteamAPI_RegisterCallback(dlc, 1005);
    }

    bool* initField = &this->initialized;
    *initField = false;
    this->auth.flags = static_cast<uint8_t>(zero);
    this->auth.vftable = DAT_142db6278;
    this->auth.apiCall = zero;
    this->auth.obj = nullptr;
    this->auth.func = nullptr;
    this->auth.callbackId = 154;
    memset_f(reinterpret_cast<__int64>(DAT_145adf980), 0, 0x104);
}
}   // namespace f4m_1414816b0

// @f4 0x1414817a0
// BSSteamSystemUtility::OnOverlayActivated   bssteamsystemutility.cpp:127
namespace f4m_1414817b0 {
struct GameOverlayActivated_t
{
    unsigned char m_bActive;   // not zero while the overlay is open
};

class BSSystemUtility
{
public:
    enum EVENT_NOTIFICATION
    {
        EVENT_OVERLAY_OPENED = 5,
        EVENT_OVERLAY_CLOSED = 6
    };
    typedef void (*EventNotificationCallback)(EVENT_NOTIFICATION aeEvent);

    virtual ~BSSystemUtility();
    void NotifyEvent(EVENT_NOTIFICATION aeEvent) { if (pEventCallback) pEventCallback(aeEvent); }

    uint64_t unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40;
    uint64_t unk48, unk50, unk58, unk60, unk68, unk70, unk78, unk80;
    uint64_t unk88, unk90;
    EventNotificationCallback pEventCallback;   // 0x98: told about system events
};

class BSSteamSystemUtility : public BSSystemUtility
{
public:
    void OnGameOverlayActivated(GameOverlayActivated_t* apParam);
};

// src: reasoned name (the handler the constructor registers for the Steam callback GameOverlayActivated_t)
void BSSteamSystemUtility::OnGameOverlayActivated(GameOverlayActivated_t* apParam)
{
    EVENT_NOTIFICATION event;
    if (apParam->m_bActive)
        event = EVENT_OVERLAY_OPENED;
    else
        event = EVENT_OVERLAY_CLOSED;
    NotifyEvent(event);
}
}   // namespace f4m_1414817b0

// @f4 0x1414817d0
// BSSteamSystemUtility::OnDLCInstalled   bssteamsystemutility.cpp:169
namespace f4m_1414817e0 {
struct Record_1414817e0
{
    unsigned char unknown[0xe5];
    unsigned char value;
};

void BSSteamSystemUtility_OnDLCInstalled_2(Record_1414817e0* self)
{
    self->value = 1;
}
}   // namespace f4m_1414817e0

// @f4 0x1414817e0
// BSSteamSystemUtility::OnUserAuthenticated   bssteamsystemutility.cpp:143
namespace f4m_1414817f0 {
class ISteamUser
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20();
    virtual bool GetEncryptedAppTicket(void* pTicket, int cbMaxTicket, uint32_t* pcbTicket);
};

extern "C" __declspec(dllimport) ISteamUser* SteamUser();

struct EncryptedAppTicketResponse_t
{
    int m_eResult;
};

extern unsigned char DAT_145adf980[0x104];      // _UserAuthID
extern uint32_t DAT_145adfa84;                  // _UserAuthIDSize

class BSSystemUtility
{
public:
    char pad00[0xa8];
    void (*pAuthCallback)(void*);   // 0xa8
};

class BSSteamSystemUtility : public BSSystemUtility
{
public:
    void OnUserAuthenticated(EncryptedAppTicketResponse_t* pParam, bool aIOFailure);

    char pad00b[0x128 - 0xb0];
    bool bSteamInitialized;         // 0x128
};

// src: PC_PDB_2019 0x1414817f0
void BSSteamSystemUtility::OnUserAuthenticated(EncryptedAppTicketResponse_t* pParam, bool aIOFailure)
{
    if (bSteamInitialized && SteamUser())
    {
        if (!aIOFailure && pParam && pParam->m_eResult == 1)
            SteamUser()->GetEncryptedAppTicket(DAT_145adf980, 0x104, &DAT_145adfa84);
        if (pAuthCallback)
            pAuthCallback(0);
    }
}
}   // namespace f4m_1414817f0

// @f4 0x141481870
// BSSteamSystemUtility::GetAuthenticationInfo   bssteamsystemutility.cpp:161
namespace f4m_141481880 {
extern char DAT_145adf980;
extern unsigned int DAT_145adfa84;

// src: reasoned; hands out a global buffer and its 32-bit length through two out parameters. Name unknown.
void BSSteamSystemUtility_GetAuthenticationInfo(void* unused, void** buffer, unsigned long long* length)
{
    *buffer = &DAT_145adf980;
    *length = DAT_145adfa84;
}
}   // namespace f4m_141481880

// @f4 0x141481890
// BSSteamSystemUtility::DoInitialize   bssteamsystemutility.cpp:64
namespace f4m_1414818a0 {
extern "C" __declspec(dllimport) bool SteamAPI_Init();

// src: reasoned layout: the Steam wrapper keeps the SteamAPI_Init result at +0x128
struct SteamWrapperView_1414818a0 {
    char unk000[0x128];
    bool initialized;  // 128
};

// src: Steamworks import (SteamAPI_Init); stores whether Steam started. Name unknown.
void BSSteamSystemUtility_DoInitialize(SteamWrapperView_1414818a0* wrapper)
{
    wrapper->initialized = SteamAPI_Init();
}
}   // namespace f4m_1414818a0

// @f4 0x1414818c0
// BSSteamSystemUtility::DoDestroy   bssteamsystemutility.cpp:87
namespace f4m_1414818d0 {
class BSSteamSystemUtility;

void BSSteamSystemUtility_DoDestroy(BSSteamSystemUtility*)
{
}
}   // namespace f4m_1414818d0

// @f4 0x1414818d0
// BSSteamSystemUtility::DoUpdate   bssteamsystemutility.cpp:94
namespace f4m_1414818e0 {
extern "C" __declspec(dllimport) void SteamAPI_RunCallbacks();

// src: reasoned layout: the Steam wrapper keeps the SteamAPI_Init result at +0x128
struct SteamWrapperView_1414818e0 {
    char unk000[0x128];
    bool initialized;  // 128
};

// src: Steamworks import (SteamAPI_RunCallbacks); pumps Steam callbacks once Steam started. Name unknown.
void BSSteamSystemUtility_DoUpdate(SteamWrapperView_1414818e0* wrapper)
{
    if (wrapper->initialized) {
        SteamAPI_RunCallbacks();
    }
}
}   // namespace f4m_1414818e0

// @f4 0x1414818f0
// BSSteamSystemUtility::DoAuthenticateUser   bssteamsystemutility.cpp:107
namespace f4m_141481900 {
extern "C" __declspec(dllimport) void* __cdecl SteamUser();
extern "C" __declspec(dllimport) void __cdecl SteamAPI_RegisterCallResult(void* callback, uint64_t apiCall);
extern "C" __declspec(dllimport) void __cdecl SteamAPI_UnregisterCallResult(void* callback, uint64_t apiCall);

extern uint8_t DAT_145adf980;
void BSSteamSystemUtility_OnUserAuthenticated();

// Steam call-result record: registration state plus the owner and handler.
struct SteamCallResult_141481900 {
    uint8_t unk00[0x10];
    uint64_t apiCall;
    void* owner;
    void* handler;
};

// src: RTTI
class BSSteamSystemUtility {
public:
    void BSSteamSystemUtility_DoAuthenticateUser();

    uint8_t unk00[0xa8];
    void (*notifyCallback)(int);
    uint8_t unkB0[0x78];
    bool steamInitialized;
    uint8_t unk129[7];
    SteamCallResult_141481900 authResult;
};

void BSSteamSystemUtility::BSSteamSystemUtility_DoAuthenticateUser()
{
    if (steamInitialized && SteamUser() && !DAT_145adf980) {
        uint32_t includedData = 0;
        void* user = SteamUser();
        typedef uint64_t (*RequestTicketFn)(void*, uint32_t*, int);
        uint64_t apiCall = (*(RequestTicketFn**)user)[20](user, &includedData, 4);

        SteamCallResult_141481900* result = &authResult;
        if (result->apiCall)
            SteamAPI_UnregisterCallResult(result, result->apiCall);
        result->apiCall = apiCall;
        result->owner = this;
        result->handler = (void*)BSSteamSystemUtility_OnUserAuthenticated;
        if (apiCall)
            SteamAPI_RegisterCallResult(result, apiCall);
    } else if (notifyCallback) {
        notifyCallback(0);
    }
}
}   // namespace f4m_141481900

// @f4 0x1414819c0
// BSSteamSystemUtility::DoDisplayMarketplaceDialog   bssteamsystemutility.cpp:175
namespace f4m_1414819d0 {
// src: Steamworks SDK (ISteamApps: slot 6 BIsDlcInstalled, slot 11 BGetDLCDataByIndex)
class ISteamApps {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual bool BIsDlcInstalled(uint32_t appID);
    virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10();
    virtual bool BGetDLCDataByIndex(int32_t index, uint32_t* appID, bool* available, char* name, int32_t nameSize);
};

extern "C" __declspec(dllimport) ISteamApps* __cdecl SteamApps();   // Steamworks SDK

// src: Steamworks SDK (ISteamFriends: slot 31 ActivateGameOverlayToStore)
class ISteamFriends {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void ActivateGameOverlayToStore(uint32_t appID, int32_t flag);
};

extern "C" __declspec(dllimport) ISteamFriends* __cdecl SteamFriends();   // Steamworks SDK

class BSSteamSystemUtility;

// src: RTTI (slot 12 of BSSteamSystemUtility's vtable); the function's name is not known. Opens the Steam overlay's
// store page for the DLC at the index (its app ID from Steam; the base store page without one).
void BSSteamSystemUtility_DoDisplayMarketplaceDialog(BSSteamSystemUtility* utility, uint32_t index)
{
    ISteamFriends* friends = SteamFriends();
    if (friends) {
        uint32_t appID = 0;
        if (index < 0xFFFFFFFF && SteamApps()) {
            bool available = false;
            char name[0x104];
            memset(name, 0, sizeof(name));
            SteamApps()->BGetDLCDataByIndex(index, &appID, &available, name, sizeof(name));
        }
        friends->ActivateGameOverlayToStore(appID, 0);
    }
}
}   // namespace f4m_1414819d0

// @f4 0x141481a80
// BSSteamSystemUtility::DoGetAdditionalContentIsOwned   bssteamsystemutility.cpp:193
namespace f4m_141481a90 {
// Minimal Steam API surface used by this function (steam_api interface layout).
class ISteamApps {
public:
    virtual bool BIsSubscribed() = 0;
    virtual bool BIsLowViolence() = 0;
    virtual bool BIsCybercafe() = 0;
    virtual bool BIsVACBanned() = 0;
    virtual const char* GetCurrentGameLanguage() = 0;
    virtual const char* GetAvailableGameLanguages() = 0;
    virtual bool BIsDlcInstalled(unsigned int appID) = 0;
    virtual unsigned int GetEarliestPurchaseUnixTime(unsigned int appID) = 0;
    virtual bool BIsSubscribedFromFreeWeekend() = 0;
    virtual int GetDLCCount() = 0;
    virtual bool BIsAppInstalledReserved() = 0;
    virtual bool BGetDLCDataByIndex(int iDLC, unsigned int* pAppID, bool* pbAvailable, char* pchName, int cchNameBufferSize) = 0;
};
class ISteamUser;
extern "C" {
__declspec(dllimport) ISteamApps* SteamApps();
__declspec(dllimport) ISteamUser* SteamUser();
}

class BSSystemUtility {
public:
    virtual ~BSSystemUtility();
};

class BSSteamSystemUtility : public BSSystemUtility {
public:
    virtual bool DoGetAdditionalContentIsOwned(unsigned int aDLCIndex) const;
};

// src: PC_PDB_2019 0x141481a90
bool BSSteamSystemUtility::DoGetAdditionalContentIsOwned(unsigned int aDLCIndex) const
{
    bool owned = (aDLCIndex == 0);
    ISteamApps* apps = SteamApps();
    ISteamUser* user = SteamUser();
    if (apps != 0 && user != 0 && aDLCIndex != 0) {
        unsigned int appID = 0;
        bool available = false;
        char szname[260];
        memset(szname, 0, sizeof(szname));
        apps->BGetDLCDataByIndex(aDLCIndex, &appID, &available, szname, sizeof(szname));
        owned = apps->BIsDlcInstalled(appID);
    }
    return owned;
}
}   // namespace f4m_141481a90

// @f4 0x141481b40
// BSSteamSystemUtility::DoGetAdditionalContentIsInstalled   bssteamsystemutility.cpp:210
namespace f4m_141481b50 {
// src: PC_PDB_2019 0x141481b50

typedef uint32_t AppId_t;

class ISteamApps
{
public:
    virtual bool BIsSubscribed() = 0;
    virtual bool BIsLowViolence() = 0;
    virtual bool BIsCybercafe() = 0;
    virtual bool BIsVACBanned() = 0;
    virtual const char* GetCurrentGameLanguage() = 0;
    virtual const char* GetAvailableGameLanguages() = 0;
    virtual bool BIsSubscribedApp(AppId_t appID) = 0;
    virtual bool BIsDlcInstalled(AppId_t appID) = 0;
    virtual uint32_t GetEarliestPurchaseUnixTime(AppId_t nAppID) = 0;
    virtual bool BIsSubscribedFromFreeWeekend() = 0;
    virtual int GetDLCCount() = 0;
    virtual bool BGetDLCDataByIndex(int iDLC, AppId_t* pAppID, bool* pbAvailable, char* pchName, int cchNameBufferSize) = 0;
};

class ISteamUser;

extern "C" __declspec(dllimport) ISteamApps* SteamApps();
extern "C" __declspec(dllimport) ISteamUser* SteamUser();

class BSSteamSystemUtility
{
public:
    virtual bool DoGetAdditionalContentIsInstalled(unsigned int aDLCIndex) const;
};

bool BSSteamSystemUtility::DoGetAdditionalContentIsInstalled(unsigned int aDLCIndex) const
{
    bool bResult = aDLCIndex == 0;
    ISteamApps* pApps = SteamApps();
    ISteamUser* pUser = SteamUser();
    if (pApps && pUser && aDLCIndex)
    {
        AppId_t appID = 0;
        bool available = false;
        char szname[260];
        memset(szname, 0, sizeof(szname));
        pApps->BGetDLCDataByIndex(aDLCIndex, &appID, &available, szname, sizeof(szname));
        bResult = pApps->BIsDlcInstalled(appID);
    }
    return bResult;
}
}   // namespace f4m_141481b50

// @f4 0x141481c00
// BSSteamSystemUtility::DoGetAdditionalContentIsAvailable   bssteamsystemutility.cpp:227
namespace f4m_141481c10 {
// src: Steamworks SDK (ISteamApps: slot 6 BIsDlcInstalled, slot 11 BGetDLCDataByIndex)
class ISteamApps {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual bool BIsDlcInstalled(uint32_t appID);
    virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10();
    virtual bool BGetDLCDataByIndex(int32_t index, uint32_t* appID, bool* available, char* name, int32_t nameSize);
};

extern "C" __declspec(dllimport) ISteamApps* __cdecl SteamApps();   // Steamworks SDK

class BSSteamSystemUtility;

// src: RTTI (slot 15 of BSSteamSystemUtility's vtable); the function's name is not known. Says whether the DLC at the
// index is available (index 0, the base game, always is) through Steam.
bool BSSteamSystemUtility_DoGetAdditionalContentIsAvailable(BSSteamSystemUtility* utility, uint32_t index)
{
    bool available = index == 0;
    ISteamApps* apps = SteamApps();
    if (apps && index) {
        uint32_t appID = 0;
        char name[0x104];
        memset(name, 0, sizeof(name));
        apps->BGetDLCDataByIndex(index, &appID, &available, name, sizeof(name));
    }
    return available;
}
}   // namespace f4m_141481c10

// @f4 0x141481ca0
// BSSteamSystemUtility::DoGetAdditionalContentIsDownloaded   bssteamsystemutility.cpp:241
namespace f4m_141481cb0 {
struct _iobuf;
extern "C" __declspec(dllimport) _iobuf* __cdecl fopen(const char* name, const char* mode);
extern "C" __declspec(dllimport) int __cdecl fclose(_iobuf* file);

int32_t BSsprintf(char* buffer, uint32_t size, const char* format, ...);  // formats into the buffer
const char* BSGameDataSystemUtility_GetDLCMasterFile(uint32_t index);                                    // the content file's name

class BSSteamSystemUtility;

// src: RTTI (slot 16 of BSSteamSystemUtility's vtable); the function's name is not known. Says whether the content
// file for the index is present (index 0, the base game, always is) by opening Data\<name>.
bool BSSteamSystemUtility_DoGetAdditionalContentIsDownloaded(BSSteamSystemUtility* utility, uint32_t index)
{
    bool result = index == 0;
    if (index != 0) {
        char path[0x104];
        BSsprintf(path, sizeof(path), "Data\\%s", BSGameDataSystemUtility_GetDLCMasterFile(index - 1));
        _iobuf* file = fopen(path, "r");
        result = file != 0;
        if (file) {
            fclose(file);
        }
    }
    return result;
}
}   // namespace f4m_141481cb0

// @f4 0x141481d50
// CCallback<BSSteamSystemUtility,DlcInstalled_t,0>::CCallback<BSSteamSystemUtility,DlcInstalled_t,0>   steam_api.h:280
namespace f4m_141481d60 {
extern "C" void* DAT_142db6258;
extern "C" void* imp_SteamAPI_RegisterCallback;

struct CCallback_141481d60 {
    void* vtable;
    uint8_t unk08;
    uint8_t unk_field_1[3];
    uint32_t unk0c;
    void* unk10;
    void* unk18;
};

extern "C" CCallback_141481d60* CCallback_ctor(CCallback_141481d60* self, void* a, void* b)
{
    self->vtable = &DAT_142db6258;
    self->unk08 = 0;
    self->unk0c = 0;
    self->unk10 = a;
    self->unk18 = b;
    if (a != nullptr && b != nullptr) {
        self->unk10 = a;
        self->unk18 = b;
        reinterpret_cast<void(__fastcall*)(void*, int)>(imp_SteamAPI_RegisterCallback)(self, 0x3ed);
    }
    return self;
}
}   // namespace f4m_141481d60

// @f4 0x141481da0
// CCallback<BSSteamSystemUtility,GameOverlayActivated_t,0>::CCallback<BSSteamSystemUtility,GameOverlayActivated_t,0>   steam_api.h:280
namespace f4m_141481db0 {
class CCallbackBase
{
public:
    CCallbackBase() : m_nCallbackFlags(0), m_iCallback(0) {}
    virtual void Run(void* pvParam) = 0;
    virtual void Run(void* pvParam, bool bIOFailure, uint64_t hSteamAPICall) = 0;
    virtual int GetCallbackSizeBytes() = 0;

    uint8_t m_nCallbackFlags;
    int m_iCallback;
};

extern "C" __declspec(dllimport) void __cdecl SteamAPI_RegisterCallback(CCallbackBase* pCallback, int iCallback);

class BSSteamSystemUtility;
struct GameOverlayActivated_t
{
    enum { k_iCallback = 331 };
};

template <class T, class P, bool bGameServer = false>
class CCallback : public CCallbackBase
{
public:
    typedef void (T::*func_t)(P*);

    CCallback(T* pObj, func_t func) : m_pObj(pObj), m_Func(func)
    {
        if (pObj && func)
            Register(pObj, func);
    }

    void Register(T* pObj, func_t func)
    {
        m_pObj = pObj;
        m_Func = func;
        SteamAPI_RegisterCallback(this, P::k_iCallback);
    }

    virtual void Run(void* pvParam);
    virtual void Run(void* pvParam, bool bIOFailure, uint64_t hSteamAPICall);
    virtual int GetCallbackSizeBytes();

    T* m_pObj;
    func_t m_Func;
};

class BSSteamSystemUtility {};

typedef CCallback<BSSteamSystemUtility, GameOverlayActivated_t, false> OverlayCallback_141481db0;

OverlayCallback_141481db0* CCallback_ctor_2(OverlayCallback_141481db0* self, BSSteamSystemUtility* pObj, void (BSSteamSystemUtility::*func)(GameOverlayActivated_t*))
{
    self->OverlayCallback_141481db0::CCallback(pObj, func);
    return self;
}
}   // namespace f4m_141481db0

// @f4 0x141481e10
// BSSteamSystemUtility::`scalar deleting destructor'
namespace f4m_141481e20 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSSteamSystemUtility_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSSteamSystemUtility_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSSteamSystemUtility_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141481e20

// @f4 0x141481e70
// BSSystemUtility::DoDeleteAdditionalContent   bssystemutility.h:316
namespace f4m_141481e80 {
class BSSteamSystemUtility;

bool BSSystemUtility_DoDeleteAdditionalContent(const BSSteamSystemUtility*)
{
    return false;
}
}   // namespace f4m_141481e80

// @f4 0x141481e80
// BSSystemUtility::DoDisplayNoUserWarningDialog   bssystemutility.h:293
namespace f4m_141481e90 {
class BSSteamSystemUtility;

void BSSystemUtility_DoDisplayNoUserWarningDialog(BSSteamSystemUtility*)
{
}
}   // namespace f4m_141481e90

// @f4 0x141481e90
// BSSystemUtility::DoDisplaySelectUserDialog   bssystemutility.h:291
namespace f4m_141481ea0 {
class BSSteamSystemUtility;

void BSSystemUtility_DoDisplaySelectUserDialog(BSSteamSystemUtility*)
{
}
}   // namespace f4m_141481ea0

// @f4 0x141481ea0
// BSSystemUtility::DoDisplaySelectUserDialogAsync   bssystemutility.h:295
namespace f4m_141481eb0 {
// src: reasoned layout: a one-shot flag at +0xe4
struct OnceView_141481eb0 {
    char unk000[0xe4];
    bool done;  // e4
};

// src: reasoned; marks the flag set and calls the callback with its previous value. Name unknown.
void BSSystemUtility_DoDisplaySelectUserDialogAsync(OnceView_141481eb0* object, void (*callback)(bool wasDone))
{
    bool wasDone = object->done;
    object->done = true;
    callback(wasDone);
}
}   // namespace f4m_141481eb0

// @f4 0x141481ec0
// BSSystemUtility::DoGetAdditionalContentDataPrefix   bssystemutility.h:319
namespace f4m_141481ed0 {
extern char DAT_142c4bb83;

class BGSProcedureRangeExecState
{
public:
    const void* BSSystemUtility_DoGetAdditionalContentDataPrefix() const;
};

const void* BGSProcedureRangeExecState::BSSystemUtility_DoGetAdditionalContentDataPrefix() const
{
    return &DAT_142c4bb83;
}
}   // namespace f4m_141481ed0

// @f4 0x141481ed0
// BSSystemUtility::DoGetUserIcon   bssystemutility.h:289
namespace f4m_141481ee0 {
class BSSteamSystemUtility;

bool BSSystemUtility_DoGetUserIcon(const BSSteamSystemUtility*)
{
    return false;
}
}   // namespace f4m_141481ee0

// @f4 0x141481ee0
// BSSystemUtility::DoGetUserName   bssystemutility.h:287
namespace f4m_141481ef0 {
// src: reasoned; clears *result when both pointers are given. Name unknown.
void BSSystemUtility_DoGetUserName(void* unused, bool* result, void* other)
{
    if (result && other) {
        *result = false;
    }
}
}   // namespace f4m_141481ef0

// @f4 0x141481ef0
// BSSystemUtility::DoGetUserSignedIn   bssystemutility.h:283
namespace f4m_141481f00 {
class BSSteamSystemUtility;

bool BSSystemUtility_DoGetUserSignedIn(const BSSteamSystemUtility*)
{
    return true;
}
}   // namespace f4m_141481f00

// @f4 0x141481f00
// BSSystemUtility::DoRequireMinimumProcessorResources   bssystemutility.h:322
namespace f4m_141481f10 {
class BSSteamSystemUtility;

void BSSystemUtility_DoRequireMinimumProcessorResources(BSSteamSystemUtility*)
{
}
}   // namespace f4m_141481f10

// @f4 0x141481f10
// BSSystemUtility::DoResumeDeferredSignOut   bssystemutility.h:328
namespace f4m_141481f20 {
class BSSteamSystemUtility;

void BSSystemUtility_DoResumeDeferredSignOut(BSSteamSystemUtility*)
{
}
}   // namespace f4m_141481f20

// @f4 0x141481f20
// BSSystemUtility::DoSetUserFromController   bssystemutility.h:325
namespace f4m_141481f30 {
class BSSteamSystemUtility;

bool BSSystemUtility_DoSetUserFromController(const BSSteamSystemUtility*)
{
    return false;
}
}   // namespace f4m_141481f30

// @f4 0x141481f30
// BSSystemUtility::QHardwareDipSwitch   bssystemutility.h:229
namespace f4m_141481f40 {
class BSSteamSystemUtility;

bool BSSystemUtility_QHardwareDipSwitch(const BSSteamSystemUtility*)
{
    return false;
}
}   // namespace f4m_141481f40

// @f4 0x141481f40
// CCallback<BSSteamSystemUtility,DlcInstalled_t,0>::Register   steam_api.h:293
namespace f4m_141481f50 {
extern "C" void* imp_SteamAPI_UnregisterCallback;
extern "C" void* imp_SteamAPI_RegisterCallback;

struct Cls_141481f50 {
    uint8_t unk00[8];
    uint8_t flags08;
    uint8_t unk09[7];
    void* callback10;
    void* userData18;
};

extern "C" void CCallback_Register(Cls_141481f50* self, void* callback, void* userData)
{
    if (callback == nullptr) {
        return;
    }
    if (userData != nullptr) {
        if (self->flags08 & 1) {
            reinterpret_cast<void(__cdecl*)(Cls_141481f50*)>(imp_SteamAPI_UnregisterCallback)(self);
        }
        self->callback10 = callback;
        self->userData18 = userData;
        reinterpret_cast<void(__cdecl*)(Cls_141481f50*, int)>(imp_SteamAPI_RegisterCallback)(self, 0x3ed);
    }
}
}   // namespace f4m_141481f50

// @f4 0x141481fa0
// CCallback<BSSteamSystemUtility,GameOverlayActivated_t,0>::Register   steam_api.h:293
namespace f4m_141481fb0 {
// A Steam callback registration node.  src: reasoned name
struct CallbackNode {
    char pad00[0x08];
    uint8_t flags;    // +0x08
    char pad09[0x07];
    void* field10;    // +0x10
    void* field18;    // +0x18
};

// Steamworks callback API.  src: import name
extern "C" __declspec(dllimport) void SteamAPI_UnregisterCallback(CallbackNode* node);
extern "C" __declspec(dllimport) void SteamAPI_RegisterCallback(CallbackNode* node, int id);

// Registers the callback unless it is already registered.  src: reasoned name
void CCallback_Register_2(CallbackNode* self, void* field10, void* field18)
{
    if (field10 == NULL)
        return;

    if (field18 != NULL) {
        if ((self->flags & 1) != 0)
            SteamAPI_UnregisterCallback(self);

        self->field10 = field10;
        self->field18 = field18;

        SteamAPI_RegisterCallback(self, 0x14b);
    }
}
}   // namespace f4m_141481fb0

// @f4 0x141482000
// CCallResult<BSSteamSystemUtility,EncryptedAppTicketResponse_t>::Set   steam_api.h:203
namespace f4m_141482010 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
};

extern "C" __declspec(dllimport) void __stdcall SteamAPI_RegisterCallResult(Object*, void*);
extern "C" __declspec(dllimport) void __stdcall SteamAPI_UnregisterCallResult(Object*, void*, void*, void*);

void CCallResult_Set(Object* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    if (apArg1->m10 != 0)
    {
        SteamAPI_UnregisterCallResult(apArg1, apArg1->m10, apArg3, apArg4);
    }
    apArg1->m10 = apArg2;
    apArg1->m18 = apArg3;
    apArg1->m20 = apArg4;
    if (apArg2 != 0)
    {
        SteamAPI_RegisterCallResult(apArg1, apArg2);
    }
}
}   // namespace f4m_141482010
