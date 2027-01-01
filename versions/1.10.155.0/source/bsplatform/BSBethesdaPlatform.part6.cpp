#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <functional>
#include <utility>
#include "BSTArray.h"
#include <memory>
#include <map>
#include "BSSpinLock.h"
#include <Windows.h>
#include <type_traits>
#include <stdarg.h>
#include <stdio.h>
#include <emmintrin.h>
#include <windows.h>

// @f4 0x1425765c0
// BSPlatform::BSBethesdaPlatform::DownloadImageAsync   bsbethesdaplatform.cpp:1718
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_1425765d0 {
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(int32_t, uint64_t)> Fn_1425765d0;

} // namespace BSPlatform

typedef BSPlatform::Fn_1425765d0 Fn_t;
extern uint64_t BSPlatform_BSModsManager_DownloadImageAsync(void* apMgr, const char*, void*, uint64_t, Fn_t);

namespace BSPlatform {

struct SubMgr_1425765d0 {
    uint8_t dummy;
};

struct Platform_1425765d0 {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0x9e];
    SubMgr_1425765d0* pMgr;

    uint64_t DownloadImageAsync(const char* apStr, void* apBuf, uint64_t uSize, Fn_t cb);
};

// Forwards DownloadImageAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x1425765d0
uint64_t Platform_1425765d0::DownloadImageAsync(const char* apStr, void* apBuf, uint64_t uSize, Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSModsManager_DownloadImageAsync(pMgr, apStr, apBuf, uSize, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace f4m_1425765d0
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x1425766f0
// BSPlatform::BSBethesdaPlatform::GetMOTDAsync   bsbethesdaplatform.cpp:3346
namespace f4m_142576700 {
// src: PC_PDB_2019 0x142576700
// unsigned __int64 BSPlatform::BSBethesdaPlatform::GetMOTDAsync(std::function<...> aCallback):
// hands the request to the core services manager when the platform is enabled; returns the request id, or -1.

namespace BSPlatform
{
    // src: PC_PDB_2019 (BSPlatform::BNetResult)
    enum BNetResult
    {
        kSuccess = 0
    };

    typedef std::function<void(BNetResult, unsigned __int64, const char*)> MOTDCallback;

    // src: PC_PDB_2019 (BSPlatform::BSCoreServicesManager)
    class BSCoreServicesManager
    {
    public:
        unsigned __int64 GetMOTDAsync(MOTDCallback aCallback);
    };

    // src: PC_PDB_2019 (BSPlatform::BSBethesdaPlatform, reduced)
    class BSBethesdaPlatform
    {
    public:
        virtual ~BSBethesdaPlatform();

        unsigned __int64 GetMOTDAsync(MOTDCallback aCallback);

        char unk08;                                  // 08 (BSTSingletonSDM base)
        bool bEnablePlatform;                        // 09
        bool bInitialized;                           // 0A
        bool bEditor;                                // 0B
        char unk0C[0xB8 - 0x0C];
        BSCoreServicesManager* pCoreServicesManager; // B8
    };

    unsigned __int64 BSBethesdaPlatform::GetMOTDAsync(MOTDCallback aCallback)
    {
        unsigned __int64 uiRequestID = (unsigned __int64)-1;
        if (bEnablePlatform && pCoreServicesManager)
            uiRequestID = pCoreServicesManager->GetMOTDAsync(aCallback);
        return uiRequestID;
    }
}
}   // namespace f4m_142576700

// @f4 0x142576820
// BSPlatform::BSBethesdaPlatform::GetExternalServerStatusAsync   bsbethesdaplatform.cpp:3422
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_142576830 {
enum BNetResult {};
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(BNetResult, uint64_t)> Fn_142576830;

} // namespace BSPlatform

typedef BSPlatform::Fn_142576830 Fn_t;
extern uint64_t BSPlatform_BSCoreServicesManager_GetExternalServerStatusAsync(void* apMgr, Fn_t);

namespace BSPlatform {

struct SubMgr_142576830 {
    uint8_t dummy;
};

struct Platform_142576830 {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0xae];
    SubMgr_142576830* pMgr;

    uint64_t GetExternalServerStatusAsync(Fn_t cb);
};

// Forwards GetExternalServerStatusAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142576830
uint64_t Platform_142576830::GetExternalServerStatusAsync(Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSCoreServicesManager_GetExternalServerStatusAsync(pMgr, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace f4m_142576830
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142576a40
// BSPlatform::BSBethesdaPlatform::CancelRequest   bsbethesdaplatform.cpp:3648
namespace f4m_142576a50 {
extern "C" {
    extern char DAT_143038618[];
    __declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
    __declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs);
}
extern void BSPlatform_BSBNetLogger_SubmitResponseForLogging(uint64_t reqId, uint32_t code, const char* msg);
extern void bnet_AsyncOperationProxy_Cancel(void* obj);

struct CSLock_142576a50 {
    void* cs;
    __forceinline CSLock_142576a50(void* c) : cs(c) {
        EnterCriticalSection(cs);
    }
    __forceinline ~CSLock_142576a50() {
        if (cs) {
            LeaveCriticalSection(cs);
        }
    }
};

struct Plat_142576a50 {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0x13e];
    std::map<uint64_t, uint8_t*> reqMap;
    uint8_t csBuf[0x28];

    // Cancels an active platform request by ID under the request map critical section.
    // src: PC_PDB_2019 0x142576a50
    void CancelRequest(uint64_t reqId);
};

void Plat_142576a50::CancelRequest(uint64_t reqId) {
    if (bInitialized) {
        BSPlatform_BSBNetLogger_SubmitResponseForLogging(reqId, 0xf, DAT_143038618);
        CSLock_142576a50 lock(csBuf);
        std::map<uint64_t, uint8_t*>::iterator it = reqMap.find(reqId);
        if (it != reqMap.end() && it->second) {
            bnet_AsyncOperationProxy_Cancel(it->second + 8);
        }
    }
}
}   // namespace f4m_142576a50

// @f4 0x142576b20
// BSPlatform::BSBethesdaPlatform::DeleteRequest   bsbethesdaplatform.cpp:3760
namespace f4m_142576b30 {
// src: PC_PDB_2019, platform singleton base in the class layout.
struct BSTSingletonSDMOpStaticBuffer;

template <class T, class Storage>
class BSTSingletonSDM
{
};

// src: PC_PDB_2019, AsyncRequestsCS in the platform class layout.
class BSCriticalSection
{
public:
    void Lock() { EnterCriticalSection(&section); }
    void Unlock() { LeaveCriticalSection(&section); }

private:
    CRITICAL_SECTION section; // src: reasoned from the critical section API.
};

namespace BSPlatform
{
// src: PC_PDB_2019, AsyncRequests mapped type.
class BSAsyncRequestBase
{
public:
    virtual ~BSAsyncRequestBase();
};

// src: PC_PDB_2019, platform class layout.
class BSBNetAccountManager;
class BSModsManager;
class BSCreationClubManager;
class BSCoreServicesManager;
class BSTerminatedCallback;

class BSBethesdaPlatform
    : public BSTSingletonSDM<BSBethesdaPlatform, BSTSingletonSDMOpStaticBuffer>
{
public:
    virtual ~BSBethesdaPlatform();
    bool DeleteRequest(unsigned __int64 auiRequestId);

private:
    bool bEnablePlatform;
    bool bInitialized;
    bool bEditor;
    std::aligned_storage<112, 8>::type Environment;
    std::aligned_storage<16, 8>::type sCountryCode;
    std::aligned_storage<16, 8>::type sLanguageCode;
    BSBNetAccountManager* pAccountManager;
    BSModsManager* pModsManager;
    BSCreationClubManager* pCreationClubManager;
    BSCoreServicesManager* pCoreServicesManager;
    std::aligned_storage<136, 8>::type BizIntEventManager;
    std::map<unsigned __int64, BSAsyncRequestBase*> AsyncRequests;
    BSCriticalSection AsyncRequestsCS;
    BSTerminatedCallback* pTerminatedCallback;
};
}

// src: PC_PDB_2019 0x142576b30
bool BSPlatform::BSBethesdaPlatform::DeleteRequest(unsigned __int64 auiRequestId)
{
    BSAutoLock<BSCriticalSection> lock(AsyncRequestsCS);
    bool deleted = false;
    std::map<unsigned __int64, BSAsyncRequestBase*>::iterator request =
        AsyncRequests.find(auiRequestId);
    if (request != AsyncRequests.end()) {
        delete request->second;
        AsyncRequests.erase(request);
        deleted = true;
    }
    return deleted;
}
}   // namespace f4m_142576b30
