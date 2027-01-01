#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <functional>
#include <utility>

// @f4 0x142574980
// BSPlatform::BSBethesdaPlatform::GetAuthoredContentListAsync   bsbethesdaplatform.cpp:2066
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_142574990 {
enum BNetResult {};
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(BNetResult, uint64_t)> Fn_142574990;

} // namespace BSPlatform

typedef BSPlatform::Fn_142574990 Fn_t;
extern uint64_t BSPlatform_BSModsManager_GetAuthoredContentListAsync(void* apMgr, Fn_t);

namespace BSPlatform {

struct SubMgr_142574990 {
    uint8_t dummy;
};

struct Platform_142574990 {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0x9e];
    SubMgr_142574990* pMgr;

    uint64_t GetAuthoredContentListAsync(Fn_t cb);
};

// Forwards GetAuthoredContentListAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142574990
uint64_t Platform_142574990::GetAuthoredContentListAsync(Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSModsManager_GetAuthoredContentListAsync(pMgr, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace f4m_142574990
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142574a80
// BSPlatform::BSBethesdaPlatform::GetSubscribedContentListAsync   bsbethesdaplatform.cpp:2114
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_142574a90 {
enum BNetResult {};
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(BNetResult, uint64_t)> Fn_142574a90;

} // namespace BSPlatform

typedef BSPlatform::Fn_142574a90 Fn_t;
extern uint64_t BSPlatform_BSModsManager_GetSubscribedContentListAsync(void* apMgr, Fn_t);

namespace BSPlatform {

struct SubMgr_142574a90 {
    uint8_t dummy;
};

struct Platform_142574a90 {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0x9e];
    SubMgr_142574a90* pMgr;

    uint64_t GetSubscribedContentListAsync(Fn_t cb);
};

// Forwards GetSubscribedContentListAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142574a90
uint64_t Platform_142574a90::GetSubscribedContentListAsync(Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSModsManager_GetSubscribedContentListAsync(pMgr, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace f4m_142574a90
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142574b80
// BSPlatform::BSBethesdaPlatform::GetFollowedContentListAsync   bsbethesdaplatform.cpp:2162
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_142574b90 {
enum BNetResult {};
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(BNetResult, uint64_t)> Fn_142574b90;

} // namespace BSPlatform

typedef BSPlatform::Fn_142574b90 Fn_t;
extern uint64_t BSPlatform_BSModsManager_GetFollowedContentListAsync(void* apMgr, Fn_t);

namespace BSPlatform {

struct SubMgr_142574b90 {
    uint8_t dummy;
};

struct Platform_142574b90 {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0x9e];
    SubMgr_142574b90* pMgr;

    uint64_t GetFollowedContentListAsync(Fn_t cb);
};

// Forwards GetFollowedContentListAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142574b90
uint64_t Platform_142574b90::GetFollowedContentListAsync(Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSModsManager_GetFollowedContentListAsync(pMgr, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace f4m_142574b90
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142574c80
// BSPlatform::BSBethesdaPlatform::GetFeaturedContentListAsync   bsbethesdaplatform.cpp:2210
namespace f4m_142574c90 {
// src: PC_PDB_2019 0x142574c90
// unsigned __int64 BSPlatform::BSBethesdaPlatform::GetFeaturedContentListAsync(std::function<...> aCallback):
// hands the request to the mods manager when the platform is enabled; returns the request id, or -1.

class BSTArrayHeapAllocator;
template <class T, class Allocator>
class BSTArray;

namespace BSPlatform
{
    // src: PC_PDB_2019 (BSPlatform::BNetResult)
    enum BNetResult
    {
        kSuccess = 0
    };

    class BSUserContent;

    typedef std::function<void(BNetResult, unsigned __int64, const BSTArray<BSUserContent, BSTArrayHeapAllocator>&)>
        FeaturedContentCallback;

    // src: PC_PDB_2019 (BSPlatform::BSModsManager)
    class BSModsManager
    {
    public:
        unsigned __int64 GetFeaturedContentListAsync(FeaturedContentCallback aCallback);
    };

    // src: PC_PDB_2019 (BSPlatform::BSBethesdaPlatform, reduced)
    class BSBethesdaPlatform
    {
    public:
        virtual ~BSBethesdaPlatform();

        unsigned __int64 GetFeaturedContentListAsync(FeaturedContentCallback aCallback);

        char unk08;                      // 08 (BSTSingletonSDM base)
        bool bEnablePlatform;            // 09
        bool bInitialized;               // 0A
        bool bEditor;                    // 0B
        char unk0C[0xA8 - 0x0C];
        BSModsManager* pModsManager;     // A8
    };

    unsigned __int64 BSBethesdaPlatform::GetFeaturedContentListAsync(FeaturedContentCallback aCallback)
    {
        unsigned __int64 uiRequestID = (unsigned __int64)-1;
        if (bEnablePlatform && pModsManager)
            uiRequestID = pModsManager->GetFeaturedContentListAsync(aCallback);
        return uiRequestID;
    }
}
}   // namespace f4m_142574c90
