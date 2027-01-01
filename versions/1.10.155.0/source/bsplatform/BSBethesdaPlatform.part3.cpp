#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <stddef.h>
#include <functional>
#include <utility>
#include "BSTArray.h"

// @f4 0x142575400
// BSPlatform::BSBethesdaPlatform::RefreshBNetEntitlementsAsync   bsbethesdaplatform.cpp:2598
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_142575410 {
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(int32_t, uint64_t)> Fn_142575410;

} // namespace BSPlatform

typedef BSPlatform::Fn_142575410 Fn_t;
extern uint64_t BSPlatform_BSCreationClubManager_RefreshBNetEntitlementsAsync(void* apMgr, Fn_t);

namespace BSPlatform {

struct SubMgr_142575410 {
    uint8_t dummy;
};

struct Platform_142575410 {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0xa6];
    SubMgr_142575410* pMgr;

    uint64_t RefreshBNetEntitlementsAsync(Fn_t cb);
};

// Forwards RefreshBNetEntitlementsAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142575410
uint64_t Platform_142575410::RefreshBNetEntitlementsAsync(Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSCreationClubManager_RefreshBNetEntitlementsAsync(pMgr, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace f4m_142575410
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142575500
// BSPlatform::BSBethesdaPlatform::RefreshFirstPartyEntitlementsAsync   bsbethesdaplatform.cpp:2651
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_142575510 {
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(int32_t, uint64_t)> Fn_142575510;

} // namespace BSPlatform

typedef BSPlatform::Fn_142575510 Fn_t;
extern uint64_t BSPlatform_BSCreationClubManager_RefreshSteamEntitlementsAsync(void* apMgr, Fn_t);

namespace BSPlatform {

struct SubMgr_142575510 {
    uint8_t dummy;
};

struct Platform_142575510 {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0xa6];
    SubMgr_142575510* pMgr;

    uint64_t RefreshFirstPartyEntitlementsAsync(Fn_t cb);
};

// Forwards RefreshFirstPartyEntitlementsAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142575510
uint64_t Platform_142575510::RefreshFirstPartyEntitlementsAsync(Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSCreationClubManager_RefreshSteamEntitlementsAsync(pMgr, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace f4m_142575510
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142575600
// BSPlatform::BSBethesdaPlatform::RefreshSteamEntitlementsAsync   bsbethesdaplatform.cpp:2708
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_142575610 {
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(int32_t, uint64_t)> Fn_142575610;

} // namespace BSPlatform

typedef BSPlatform::Fn_142575610 Fn_t;
extern uint64_t BSPlatform_BSCreationClubManager_RefreshSteamEntitlementsAsync_2(void* apMgr, void*, uint64_t, Fn_t);

namespace BSPlatform {

struct SubMgr_142575610 {
    uint8_t dummy;
};

struct Platform_142575610 {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0xa6];
    SubMgr_142575610* pMgr;

    uint64_t RefreshSteamEntitlementsAsync(void* apData, uint64_t uSize, Fn_t cb);
};

// Forwards RefreshSteamEntitlementsAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142575610
uint64_t Platform_142575610::RefreshSteamEntitlementsAsync(void* apData, uint64_t uSize, Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSCreationClubManager_RefreshSteamEntitlementsAsync_2(pMgr, apData, uSize, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace f4m_142575610
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142575720
// BSPlatform::BSBethesdaPlatform::GetPurchasedCreationsListAsync   bsbethesdaplatform.cpp:2758
namespace f4m_142575730 {
template <class T, class Allocator>
class BSTArray;

namespace BSPlatform {

enum BNetResult {};

class BSCreation;
class BSSearchParams;

typedef std::function<void(BNetResult, unsigned __int64, const BSTArray<BSCreation, BSTArrayHeapAllocator>&)> PurchasedCreationsCallback;

// src: PC_PDB_2019
class BSCreationClubManager {
public:
    unsigned __int64 GetPurchasedCreationsListAsync(const BSSearchParams& arSearchParams, PurchasedCreationsCallback aCallback);
};

// src: PC_PDB_2019
class BSBethesdaPlatform {
public:
    virtual ~BSBethesdaPlatform();

    unsigned __int64 GetPurchasedCreationsListAsync(const BSSearchParams& arSearchParams, PurchasedCreationsCallback aCallback);

    char cSingleton;                                // 08
    bool bEnablePlatform;                           // 09
    bool bInitialized;                              // 0a
    bool bEditor;                                   // 0b
    char pad0C[0xb0 - 0x0c];
    BSCreationClubManager* pCreationClubManager;    // b0
};

// src: PC_PDB_2019 0x142575730
unsigned __int64 BSBethesdaPlatform::GetPurchasedCreationsListAsync(const BSSearchParams& arSearchParams, PurchasedCreationsCallback aCallback)
{
    unsigned __int64 uiRequestID = (unsigned __int64)-1;
    if (bEnablePlatform && pCreationClubManager)
        uiRequestID = pCreationClubManager->GetPurchasedCreationsListAsync(arSearchParams, aCallback);
    return uiRequestID;
}

}
}   // namespace f4m_142575730

// @f4 0x142575830
// BSPlatform::BSBethesdaPlatform::GetFeaturedCreationsListAsync   bsbethesdaplatform.cpp:2806
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_142575840 {
enum BNetResult {};
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(BNetResult, uint64_t)> Fn_142575840;

} // namespace BSPlatform

typedef BSPlatform::Fn_142575840 Fn_t;
extern uint64_t BSPlatform_BSCreationClubManager_GetFeaturedCreationsListAsync(void* apMgr, Fn_t);

namespace BSPlatform {

struct SubMgr_142575840 {
    uint8_t dummy;
};

struct Platform_142575840 {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0xa6];
    SubMgr_142575840* pMgr;

    uint64_t GetFeaturedCreationsListAsync(Fn_t cb);
};

// Forwards GetFeaturedCreationsListAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142575840
uint64_t Platform_142575840::GetFeaturedCreationsListAsync(Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSCreationClubManager_GetFeaturedCreationsListAsync(pMgr, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace f4m_142575840
#pragma pop_macro("_VARIADIC_MAX")
