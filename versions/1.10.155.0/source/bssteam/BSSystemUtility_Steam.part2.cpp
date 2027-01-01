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
