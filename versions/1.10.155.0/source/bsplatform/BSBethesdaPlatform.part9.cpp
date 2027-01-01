#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <functional>
#include <utility>

// @f4 0x1425740d0
// BSPlatform::BSBethesdaPlatform::GetUGCAsync   bsbethesdaplatform.cpp:1508
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_1425740e0 {
enum BNetResult {};
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(BNetResult, uint64_t)> Fn_1425740e0;

} // namespace BSPlatform

typedef BSPlatform::Fn_1425740e0 Fn_t;
extern uint64_t BSPlatform_BSModsManager_GetUGCAsync(void* apMgr, const void*, Fn_t);

namespace BSPlatform {

struct SubMgr_1425740e0 {
    uint8_t dummy;
};

struct Platform_1425740e0 {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0x9e];
    SubMgr_1425740e0* pMgr;

    uint64_t GetUGCAsync(const void* apArg, Fn_t cb);
};

// Forwards GetUGCAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x1425740e0
uint64_t Platform_1425740e0::GetUGCAsync(const void* apArg, Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSModsManager_GetUGCAsync(pMgr, apArg, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace f4m_1425740e0
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x1425741e0
// BSPlatform::BSBethesdaPlatform::DeleteUGCAsync   bsbethesdaplatform.cpp:1557
namespace f4m_1425741f0 {
namespace BSPlatform
{
    enum BNetResult { BNetResult_None };

    class BSModsManager
    {
    public:
        unsigned __int64 DeleteUGCAsync(const char* apContentId, std::function<void (BNetResult, unsigned __int64)> aCallback);
    };

    class BSBethesdaPlatform
    {
    public:
        virtual ~BSBethesdaPlatform();

        // src: PC_PDB_2019 0x1425741f0
        unsigned __int64 DeleteUGCAsync(const char* apContentId, std::function<void (BNetResult, unsigned __int64)> aCallback);

        char pad08;
        bool bEnablePlatform;               // 0x09
        char pad0a[0xa8 - 0x0a];
        BSModsManager* pModsManager;        // 0xa8
    };

    unsigned __int64 BSBethesdaPlatform::DeleteUGCAsync(const char* apContentId, std::function<void (BNetResult, unsigned __int64)> aCallback)
    {
        unsigned __int64 id = (unsigned __int64)-1;
        if (bEnablePlatform && pModsManager)
            id = pModsManager->DeleteUGCAsync(apContentId, aCallback);
        return id;
    }
}
}   // namespace f4m_1425741f0

// @f4 0x1425742f0
// BSPlatform::BSBethesdaPlatform::SubscribeAsync   bsbethesdaplatform.cpp:1767
namespace f4m_142574300 {
namespace BSPlatform
{
    enum BNetResult { BNetResult_None };

    class BSModsManager
    {
    public:
        unsigned __int64 SubscribeAsync(const char* apContentId, std::function<void (BNetResult, unsigned __int64)> aCallback);
    };

    class BSBethesdaPlatform
    {
    public:
        virtual ~BSBethesdaPlatform();

        // src: PC_PDB_2019 0x142574300
        unsigned __int64 SubscribeAsync(const char* apContentId, std::function<void (BNetResult, unsigned __int64)> aCallback);

        char pad08;
        bool bEnablePlatform;               // 0x09
        char pad0a[0xa8 - 0x0a];
        BSModsManager* pModsManager;        // 0xa8
    };

    unsigned __int64 BSBethesdaPlatform::SubscribeAsync(const char* apContentId, std::function<void (BNetResult, unsigned __int64)> aCallback)
    {
        unsigned __int64 id = (unsigned __int64)-1;
        if (bEnablePlatform && pModsManager)
            id = pModsManager->SubscribeAsync(apContentId, aCallback);
        return id;
    }
}
}   // namespace f4m_142574300

// @f4 0x142574400
// BSPlatform::BSBethesdaPlatform::UnsubscribeAsync   bsbethesdaplatform.cpp:1816
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_142574410 {
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(int32_t, uint64_t)> Fn_142574410;

} // namespace BSPlatform

typedef BSPlatform::Fn_142574410 Fn_t;
extern uint64_t BSPlatform_BSModsManager_UnsubscribeAsync(void* apMgr, const void*, Fn_t);

namespace BSPlatform {

struct SubMgr_142574410 {
    uint8_t dummy;
};

struct Platform_142574410 {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0x9e];
    SubMgr_142574410* pMgr;

    uint64_t UnsubscribeAsync(const void* apArg, Fn_t cb);
};

// Forwards UnsubscribeAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142574410
uint64_t Platform_142574410::UnsubscribeAsync(const void* apArg, Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSModsManager_UnsubscribeAsync(pMgr, apArg, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace f4m_142574410
#pragma pop_macro("_VARIADIC_MAX")
