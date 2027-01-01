#include "f4_common.h"
#include <string.h>
#include <new>
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x1414813e0
// BSSystemUtility::QInstance   bssystemutility_steam.cpp:16
namespace f4m_1414813f0 {
extern int DAT_145adf908;
extern unsigned char stutility_f[];
void BSSteamSystemUtility_ctor(void*);
void atexit_f(void (*)());
void QInstance_2_destroy_stutility();

void* BSSystemUtility_QInstance()
{
    if ((DAT_145adf908 & 1) == 0)
    {
        DAT_145adf908 = DAT_145adf908 | 1;
        BSSteamSystemUtility_ctor(stutility_f);
        atexit_f(QInstance_2_destroy_stutility);
    }
    return stutility_f;
}
}   // namespace f4m_1414813f0

// @f4 0x141481430
// CCallResult<BSSteamSystemUtility,EncryptedAppTicketResponse_t>::~CCallResult<BSSteamSystemUtility,EncryptedAppTicketResponse_t>   steam_api.h:231
namespace f4m_141481440 {
extern "C" __declspec(dllimport) void SteamAPI_UnregisterCallResult(void* callback, uint64_t handle);

class BSSteamSystemUtility;
struct EncryptedAppTicketResponse_t;

template <class T, class U>
struct CCallResult
{
    uint8_t  m_auGap08[8];
    uint64_t m_uHandle10;  // 0x10

    ~CCallResult();

    virtual void Run();
};

template <class T, class U>
CCallResult<T, U>::~CCallResult()
{
    uint64_t handle = m_uHandle10;
    if (handle)
    {
        SteamAPI_UnregisterCallResult(this, handle);
        m_uHandle10 = 0;
    }
}

template <class T, class U>
void CCallResult<T, U>::Run()
{
}

template struct CCallResult<BSSteamSystemUtility, EncryptedAppTicketResponse_t>;
}   // namespace f4m_141481440

// @f4 0x1414814a0
// BSSteamSystemUtility::~BSSteamSystemUtility
namespace f4m_1414814b0 {
typedef uint64_t SteamAPICall_t;
struct EncryptedAppTicketResponse_t { int m_eResult; };
struct DlcInstalled_t { uint32_t m_nAppID; };
struct GameOverlayActivated_t { uint8_t m_bActive; };

extern "C" __declspec(dllimport) void SteamAPI_UnregisterCallback(void* pCallback);
extern "C" __declspec(dllimport) void SteamAPI_UnregisterCallResult(void* pCallback, SteamAPICall_t hAPICall);

class CCallbackBase
{
public:
    CCallbackBase() { m_nCallbackFlags = 0; m_iCallback = 0; }
    virtual void Run(void* pvParam) = 0;
    virtual void Run(void* pvParam, bool bIOFailure, SteamAPICall_t hSteamAPICall) = 0;
    virtual int GetCallbackSizeBytes() = 0;

    uint8_t m_nCallbackFlags;
    int m_iCallback;
};

class BSSteamSystemUtility;

template <class T, class P, bool bGameServer>
class CCallback : protected CCallbackBase
{
public:
    virtual ~CCallback() throw() { if (m_nCallbackFlags & 0x01) SteamAPI_UnregisterCallback(this); }
    virtual void Run(void* pvParam);
    virtual void Run(void* pvParam, bool bIOFailure, SteamAPICall_t hSteamAPICall);
    virtual int GetCallbackSizeBytes();

    T* m_pObj;
    void (T::*m_Func)(P*);
};

template <class T, class P>
class CCallResult : protected CCallbackBase
{
public:
    virtual ~CCallResult() throw() { Cancel(); }
    void Cancel()
    {
        if (m_hAPICall) {
            SteamAPI_UnregisterCallResult(this, m_hAPICall);
            m_hAPICall = 0;
        }
    }
    virtual void Run(void* pvParam);
    virtual void Run(void* pvParam, bool bIOFailure, SteamAPICall_t hSteamAPICall);
    virtual int GetCallbackSizeBytes();

    SteamAPICall_t m_hAPICall;
    T* m_pObj;
    void (T::*m_Func)(P*, bool);
};

class BSSystemUtility
{
public:
    virtual ~BSSystemUtility() throw();
    uint8_t pad[0xe0];
};

class __declspec(novtable) BSSteamSystemUtility : public BSSystemUtility
{
public:
    virtual ~BSSteamSystemUtility() throw();

    CCallback<BSSteamSystemUtility, GameOverlayActivated_t, false> OverlayActivatedCallback;   // 0xe8
    CCallback<BSSteamSystemUtility, DlcInstalled_t, false> DlcInstalledCallback;               // 0x108
    bool bSteamInitialized;
    CCallResult<BSSteamSystemUtility, EncryptedAppTicketResponse_t> UserAuthenticatedCallback;  // 0x130
};

// src: PC_PDB_2019 0x1414814b0
BSSteamSystemUtility::~BSSteamSystemUtility() throw()
{
}
}   // namespace f4m_1414814b0

// @f4 0x141481530
// CCallResult<BSSteamSystemUtility,EncryptedAppTicketResponse_t>::Cancel   steam_api.h:221
namespace f4m_141481540 {
extern "C" __declspec(dllimport) void SteamAPI_UnregisterCallResult(void* callback, uint64_t call);

struct CallResultHolder
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void CCallResult_Cancel(CallResultHolder* object)
{
    uint64_t callResult = object->unknown010;
    if (callResult)
    {
        SteamAPI_UnregisterCallResult(object, callResult);
        object->unknown010 = 0;
    }
}
}   // namespace f4m_141481540

// @f4 0x141481560
// CCallResult<BSSteamSystemUtility,EncryptedAppTicketResponse_t>::GetCallbackSizeBytes   steam_api.h:251
namespace f4m_141481570 {
// Returns the fixed value 0x4; what the value means is not known yet.
int CCallResult_GetCallbackSizeBytes()
{
    return 0x4;
}
}   // namespace f4m_141481570

// @f4 0x141481570
// CCallback<BSSteamSystemUtility,DlcInstalled_t,0>::GetCallbackSizeBytes   steam_api.h:327
namespace f4m_141481580 {
// Returns the fixed value 0x4; what the value means is not known yet.
int CCallback_GetCallbackSizeBytes()
{
    return 0x4;
}
}   // namespace f4m_141481580

// @f4 0x141481580
// CCallback<BSSteamSystemUtility,GameOverlayActivated_t,0>::GetCallbackSizeBytes   steam_api.h:327
namespace f4m_141481590 {
// Returns the fixed value 0x1; what the value means is not known yet.
int CCallback_GetCallbackSizeBytes_2()
{
    return 0x1;
}
}   // namespace f4m_141481590

// @f4 0x141481590
// CCallResult<BSSteamSystemUtility,EncryptedAppTicketResponse_t>::Run   steam_api.h:238
namespace f4m_1414815a0 {
// src: RTTI (CCallResult<BSSteamSystemUtility, EncryptedAppTicketResponse_t>); Steamworks SDK layout
class BSSteamSystemUtility_1414815a0 {
};

typedef void (BSSteamSystemUtility_1414815a0::*CallResultFunc_1414815a0)(void* result, bool ioFailure);

struct CCallResultView_1414815a0 {
    void* vtable;                           // 00
    unsigned char callbackFlags;            // 08
    int callback;                           // 0c
    unsigned long long apiCall;             // 10
    BSSteamSystemUtility_1414815a0* object; // 18
    CallResultFunc_1414815a0 func;          // 20
};

// src: RTTI (slot 1 of CCallResult<BSSteamSystemUtility, EncryptedAppTicketResponse_t>; Steamworks CCallResult::Run(void*))
void CCallResult_Run(CCallResultView_1414815a0* call, void* result)
{
    call->apiCall = 0;
    (call->object->*call->func)(result, false);
}
}   // namespace f4m_1414815a0

// @f4 0x1414815b0
// CCallResult<BSSteamSystemUtility,EncryptedAppTicketResponse_t>::Run   steam_api.h:243
namespace f4m_1414815c0 {
// src: RTTI (CCallResult<BSSteamSystemUtility, EncryptedAppTicketResponse_t>); Steamworks SDK layout
class BSSteamSystemUtility_1414815c0 {
};

typedef void (BSSteamSystemUtility_1414815c0::*CallResultFunc_1414815c0)(void* result, bool ioFailure);

struct CCallResultView_1414815c0 {
    void* vtable;                           // 00
    unsigned char callbackFlags;            // 08
    int callback;                           // 0c
    unsigned long long apiCall;             // 10
    BSSteamSystemUtility_1414815c0* object; // 18
    CallResultFunc_1414815c0 func;          // 20
};

// src: RTTI (slot 0 of CCallResult<BSSteamSystemUtility, EncryptedAppTicketResponse_t>; Steamworks CCallResult::Run(void*, bool, SteamAPICall_t))
void CCallResult_Run_2(CCallResultView_1414815c0* call, void* result, bool ioFailure, unsigned long long apiCall)
{
    if (apiCall == call->apiCall) {
        call->apiCall = 0;
        (call->object->*call->func)(result, ioFailure);
    }
}
}   // namespace f4m_1414815c0

// @f4 0x1414815d0
// CCallback<BSSteamSystemUtility,DlcInstalled_t,0>::Run   steam_api.h:319
namespace f4m_1414815e0 {
struct Object_1414815e0
{
    void CCallback_Run();

    uint8_t unk00[0x10];
    void* context; // 0x10
    void (*callback)(void* context); // 0x18
};

// Calls the callback with the context.
void Object_1414815e0::CCallback_Run()
{
    callback(context);
}
}   // namespace f4m_1414815e0

// @f4 0x1414815e0
// CCallback<BSSteamSystemUtility,DlcInstalled_t,0>::Run   steam_api.h:323
namespace f4m_1414815f0 {
struct Object_1414815f0
{
    void CCallback_Run_2();

    uint8_t unk00[0x10];
    void* context; // 0x10
    void (*callback)(void* context); // 0x18
};

// Calls the callback with the context.
void Object_1414815f0::CCallback_Run_2()
{
    callback(context);
}
}   // namespace f4m_1414815f0

// @f4 0x1414815f0
// CCallback<BSSteamSystemUtility,GameOverlayActivated_t,0>::Run   steam_api.h:319
namespace f4m_141481600 {
struct Object_141481600
{
    void CCallback_Run_3();

    uint8_t unk00[0x10];
    void* context; // 0x10
    void (*callback)(void* context); // 0x18
};

// Calls the callback with the context.
void Object_141481600::CCallback_Run_3()
{
    callback(context);
}
}   // namespace f4m_141481600

// @f4 0x141481600
// CCallback<BSSteamSystemUtility,GameOverlayActivated_t,0>::Run   steam_api.h:323
namespace f4m_141481610 {
struct Object_141481610
{
    void CCallback_Run_4();

    uint8_t unk00[0x10];
    void* context; // 0x10
    void (*callback)(void* context); // 0x18
};

// Calls the callback with the context.
void Object_141481610::CCallback_Run_4()
{
    callback(context);
}
}   // namespace f4m_141481610

// @f4 0x141481610
// CCallback<BSSteamSystemUtility,DlcInstalled_t,0>::Unregister   steam_api.h:311
namespace f4m_141481620 {
extern void (*imp_SteamAPI_UnregisterCallback)(void);

void CCallback_Unregister(void)
{
    imp_SteamAPI_UnregisterCallback();
    return;
}
}   // namespace f4m_141481620

// @f4 0x141481620
// CCallback<BSSteamSystemUtility,GameOverlayActivated_t,0>::Unregister   steam_api.h:311
namespace f4m_141481630 {
extern "C" __declspec(dllimport) void SteamAPI_UnregisterCallback(void* callback); // src: steam_api import

// Reasoned: the Steam callback's unregister call.
void CCallback_Unregister_2(void* callback)
{
    SteamAPI_UnregisterCallback(callback);
}
}   // namespace f4m_141481630

// @f4 0x142bfbdd0
// `BSSystemUtility::QInstance'::`2'::`dynamic atexit destructor for 'stutility''
namespace f4m_142bfbde0 {
extern unsigned char DAT_142db6238[];
extern unsigned char DAT_142db6258[];
extern unsigned char DAT_142db6278[];
extern unsigned char stutility_f[];
extern unsigned char DAT_145adf8a0;
extern unsigned char DAT_145adf8c0;
extern void* DAT_145adf898;
extern void* DAT_145adf8b8;
extern void* DAT_145adf8e0;
extern void* DAT_145adf8f0;
void BSSystemUtility_dtor(void*);
extern "C" __declspec(dllimport) void __stdcall SteamAPI_UnregisterCallResult(void*, void*);
extern "C" __declspec(dllimport) void __stdcall SteamAPI_UnregisterCallback(void*);

void QInstance_2_destroy_stutility()
{
    DAT_145adf8e0 = DAT_142db6278;
    if (DAT_145adf8f0 != 0)
    {
        SteamAPI_UnregisterCallResult(&DAT_145adf8e0, DAT_145adf8f0);
        DAT_145adf8f0 = 0;
    }
    DAT_145adf8b8 = DAT_142db6258;
    if ((DAT_145adf8c0 & 1) != 0)
    {
        SteamAPI_UnregisterCallback(&DAT_145adf8b8);
    }
    DAT_145adf898 = DAT_142db6238;
    if ((DAT_145adf8a0 & 1) != 0)
    {
        SteamAPI_UnregisterCallback(&DAT_145adf898);
    }
    BSSystemUtility_dtor(stutility_f);
}
}   // namespace f4m_142bfbde0
