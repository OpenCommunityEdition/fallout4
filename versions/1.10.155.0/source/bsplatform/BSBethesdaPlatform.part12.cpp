#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <stddef.h>
#include <functional>
#include <utility>
#include "BSTArray.h"

// @f4 0x1425750b0
// BSPlatform::BSBethesdaPlatform::GetCreation   bsbethesdaplatform.cpp:2425
namespace f4m_1425750c0 {
extern int BSPlatform_BSCreationClubManager_GetCreation(void* object);

class Object
{
public:
    int BSPlatform_BSBethesdaPlatform_GetCreation();

    uint8_t unknown000[0x9];
    uint8_t unknown009;
    uint8_t unknown00a[0xa6];
    void* unknown0b0;
};

int Object::BSPlatform_BSBethesdaPlatform_GetCreation()
{
    if (unknown009 != 0) {
        if (unknown0b0 != NULL)
            return BSPlatform_BSCreationClubManager_GetCreation(unknown0b0);
        return 6;
    }
    return 5;
}
}   // namespace f4m_1425750c0

// @f4 0x1425750e0
// BSPlatform::BSBethesdaPlatform::GetCreationAsync   bsbethesdaplatform.cpp:2454
namespace f4m_1425750f0 {
// BSPlatform::BSBethesdaPlatform::GetCreationAsync
// src: PDB 1.10.155 (name only; the body is reconstructed from the listing)


namespace BSPlatform
{
    enum BNetResult
    {
    };

    class BSCreation;

    class BSCreationClubManager
    {
    public:
        uint64_t GetCreationAsync(
            const char* name,
            std::function<void(BNetResult, uint64_t, const BSCreation&)> callback);
    };
}

// Stand-in for the platform object: only the two fields the function reads.
struct BSBethesdaPlatform
{
    uint8_t gap0000[9];                                  // +0x00
    uint8_t creationClubReady;                           // +0x09
    uint8_t gap000a[0xa6];                               // +0x0a
    BSPlatform::BSCreationClubManager* creationManager;  // +0xb0
};

uint64_t BSPlatform_BSBethesdaPlatform_GetCreationAsync(
    BSBethesdaPlatform* platform,
    const char* name,
    std::function<void(BSPlatform::BNetResult, uint64_t, const BSPlatform::BSCreation&)> callback)
{
    uint64_t result = static_cast<uint64_t>(-1);
    if (platform->creationClubReady && platform->creationManager)
        result = platform->creationManager->GetCreationAsync(name, callback);
    return result;
}
}   // namespace f4m_1425750f0

// @f4 0x1425751f0
// BSPlatform::BSBethesdaPlatform::PurchaseCreationAsync   bsbethesdaplatform.cpp:2503
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_142575200 {
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(int32_t, uint64_t)> Fn_142575200;

} // namespace BSPlatform

typedef BSPlatform::Fn_142575200 Fn_t;
extern uint64_t BSPlatform_BSCreationClubManager_PurchaseCreationAsync(void* apMgr, const void*, Fn_t);

namespace BSPlatform {

struct SubMgr_142575200 {
    uint8_t dummy;
};

struct Platform_142575200 {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0xa6];
    SubMgr_142575200* pMgr;

    uint64_t PurchaseCreationAsync(const void* apArg, Fn_t cb);
};

// Forwards PurchaseCreationAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142575200
uint64_t Platform_142575200::PurchaseCreationAsync(const void* apArg, Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSCreationClubManager_PurchaseCreationAsync(pMgr, apArg, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace f4m_142575200
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142575300
// BSPlatform::BSBethesdaPlatform::GetWalletBalanceAsync   bsbethesdaplatform.cpp:2551
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_142575310 {
enum BNetResult {};
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(BNetResult, uint64_t)> Fn_142575310;

} // namespace BSPlatform

typedef BSPlatform::Fn_142575310 Fn_t;
extern uint64_t BSPlatform_BSCreationClubManager_GetWalletBalanceAsync(void* apMgr, Fn_t);

namespace BSPlatform {

struct SubMgr_142575310 {
    uint8_t dummy;
};

struct Platform_142575310 {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0xa6];
    SubMgr_142575310* pMgr;

    uint64_t GetWalletBalanceAsync(Fn_t cb);
};

// Forwards GetWalletBalanceAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142575310
uint64_t Platform_142575310::GetWalletBalanceAsync(Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSCreationClubManager_GetWalletBalanceAsync(pMgr, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace f4m_142575310
#pragma pop_macro("_VARIADIC_MAX")
