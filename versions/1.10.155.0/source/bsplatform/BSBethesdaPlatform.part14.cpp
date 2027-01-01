#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <functional>
#include <utility>
#include "BSTArray.h"

// @f4 0x142573460
// BSPlatform::BSBethesdaPlatform::UnlinkSteamAsync   bsbethesdaplatform.cpp:921
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_142573470 {
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(int32_t, uint64_t)> Fn_142573470;

} // namespace BSPlatform

typedef BSPlatform::Fn_142573470 Fn_t;
extern uint64_t BSPlatform_BSBNetAccountManager_UnlinkSteamAsync(void* apMgr, const void*, Fn_t);

namespace BSPlatform {

struct SubMgr_142573470 {
    uint8_t dummy;
};

struct Platform_142573470 {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0x96];
    SubMgr_142573470* pMgr;

    uint64_t UnlinkSteamAsync(const void* apArg, Fn_t cb);
};

// Forwards UnlinkSteamAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142573470
uint64_t Platform_142573470::UnlinkSteamAsync(const void* apArg, Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSBNetAccountManager_UnlinkSteamAsync(pMgr, apArg, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace f4m_142573470
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142573570
// BSPlatform::BSBethesdaPlatform::UnlinkPS4Async   bsbethesdaplatform.cpp:970
namespace f4m_142573580 {
namespace BSPlatform {

enum BNetResult {
    BNET_RESULT_OK = 0
};

class BSBNetAccountManager {
public:
    unsigned long long UnlinkPS4Async(char const* apPassword, std::function<void(BNetResult, unsigned long long)> aCallback);
};

class BSBethesdaPlatform {
public:
    unsigned long long UnlinkPS4Async(char const* apPassword, std::function<void(BNetResult, unsigned long long)> aCallback);

private:
    char m_pad0[9];
    bool bEnablePlatform;
    char m_pad1[0x96];
    BSBNetAccountManager* pAccountManager;
    char m_pad2[0x188 - 0xa8];
};

}

// src: PC_PDB_2019 0x142573580
unsigned long long BSPlatform::BSBethesdaPlatform::UnlinkPS4Async(char const* apPassword, std::function<void (BSPlatform::BNetResult, unsigned long long)> aCallback)
{
    unsigned long long result = (unsigned long long)-1;
    if (bEnablePlatform && pAccountManager != 0)
        result = pAccountManager->UnlinkPS4Async(apPassword, aCallback);
    return result;
}
}   // namespace f4m_142573580

// @f4 0x142573680
// BSPlatform::BSBethesdaPlatform::UnlinkXboxOneAsync   bsbethesdaplatform.cpp:1019
namespace f4m_142573690 {
namespace BSPlatform
{
    enum BNetResult { BNetResult_None };

    class BSBNetAccountManager
    {
    public:
        unsigned __int64 UnlinkXboxOneAsync(const char* apPassword, std::function<void (BNetResult, unsigned __int64)> aCallback);
    };

    class BSBethesdaPlatform
    {
    public:
        virtual ~BSBethesdaPlatform();

        // src: PC_PDB_2019 0x142573690
        unsigned __int64 UnlinkXboxOneAsync(const char* apPassword, std::function<void (BNetResult, unsigned __int64)> aCallback);

        char pad08;
        bool bEnablePlatform;               // 0x09
        char pad0a[0xa0 - 0x0a];
        BSBNetAccountManager* pAccountManager;        // 0xa0
    };

    unsigned __int64 BSBethesdaPlatform::UnlinkXboxOneAsync(const char* apPassword, std::function<void (BNetResult, unsigned __int64)> aCallback)
    {
        unsigned __int64 id = (unsigned __int64)-1;
        if (bEnablePlatform && pAccountManager)
            id = pAccountManager->UnlinkXboxOneAsync(apPassword, aCallback);
        return id;
    }
}
}   // namespace f4m_142573690

// @f4 0x142573790
// BSPlatform::BSBethesdaPlatform::VerifyLinkAsync   bsbethesdaplatform.cpp:1068
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_1425737a0 {
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(int32_t, uint64_t)> Fn_1425737a0;

} // namespace BSPlatform

typedef BSPlatform::Fn_1425737a0 Fn_t;
extern uint64_t BSPlatform_BSBNetAccountManager_VerifyLinkAsync(void* apMgr, int32_t, Fn_t);

namespace BSPlatform {

struct SubMgr_1425737a0 {
    uint8_t dummy;
};

struct Platform_1425737a0 {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0x96];
    SubMgr_1425737a0* pMgr;

    uint64_t VerifyLinkAsync(int32_t ePlatform, Fn_t cb);
};

// Forwards VerifyLinkAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x1425737a0
uint64_t Platform_1425737a0::VerifyLinkAsync(int32_t ePlatform, Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSBNetAccountManager_VerifyLinkAsync(pMgr, ePlatform, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace f4m_1425737a0
#pragma pop_macro("_VARIADIC_MAX")
