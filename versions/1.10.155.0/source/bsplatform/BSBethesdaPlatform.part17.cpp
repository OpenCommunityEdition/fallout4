#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <functional>
#include <utility>

// @f4 0x142574d80
// BSPlatform::BSBethesdaPlatform::SearchContentAsync   bsbethesdaplatform.cpp:2260
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_142574d90 {
enum BNetResult {};
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(BNetResult, uint64_t)> Fn_142574d90;

} // namespace BSPlatform

typedef BSPlatform::Fn_142574d90 Fn_t;
extern uint64_t BSPlatform_BSModsManager_SearchContentAsync(void* apMgr, const void*, Fn_t);

namespace BSPlatform {

struct SubMgr_142574d90 {
    uint8_t dummy;
};

struct Platform_142574d90 {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0x9e];
    SubMgr_142574d90* pMgr;

    uint64_t SearchContentAsync(const void* apArg, Fn_t cb);
};

// Forwards SearchContentAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142574d90
uint64_t Platform_142574d90::SearchContentAsync(const void* apArg, Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSModsManager_SearchContentAsync(pMgr, apArg, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace f4m_142574d90
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142574e60
// BSPlatform::BSBethesdaPlatform::GetCategoriesList   bsbethesdaplatform.cpp:2281
namespace f4m_142574e70 {
struct FUN_142574e70_Part;
int32_t BSPlatform_BSModsManager_GetCategoriesList(FUN_142574e70_Part* part);

// Reasoned: state: 5 when inactive (0x09), else from the part (0xa8), 6 without one.
struct FUN_142574e70_Object
{
    int32_t BSPlatform_BSBethesdaPlatform_GetCategoriesList() const;

    uint8_t        unk00[9];
    bool           active; // 0x09
    uint8_t        unk0a[0xa8 - 0xa];
    FUN_142574e70_Part*   part;   // 0xa8
};

int32_t FUN_142574e70_Object::BSPlatform_BSBethesdaPlatform_GetCategoriesList() const
{
    if (active)
    {
        if (part)
            return BSPlatform_BSModsManager_GetCategoriesList(part);
        return 6;
    }
    return 5;
}
}   // namespace f4m_142574e70

// @f4 0x142574e90
// BSPlatform::BSBethesdaPlatform::GetCategoriesListAsync   bsbethesdaplatform.cpp:2309
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_142574ea0 {
enum BNetResult {};
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(BNetResult, uint64_t)> Fn_142574ea0;

} // namespace BSPlatform

typedef BSPlatform::Fn_142574ea0 Fn_t;
extern uint64_t BSPlatform_BSModsManager_GetCategoriesListAsync(void* apMgr, Fn_t);

namespace BSPlatform {

struct SubMgr_142574ea0 {
    uint8_t dummy;
};

struct Platform_142574ea0 {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0x9e];
    SubMgr_142574ea0* pMgr;

    uint64_t GetCategoriesListAsync(Fn_t cb);
};

// Forwards GetCategoriesListAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142574ea0
uint64_t Platform_142574ea0::GetCategoriesListAsync(Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSModsManager_GetCategoriesListAsync(pMgr, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace f4m_142574ea0
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142574fe0
// BSPlatform::BSBethesdaPlatform::GetBlacklistAsync   bsbethesdaplatform.cpp:2404
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_142574ff0 {
enum BNetResult {};
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(BNetResult, uint64_t)> Fn_142574ff0;

} // namespace BSPlatform

typedef BSPlatform::Fn_142574ff0 Fn_t;
extern uint64_t BSPlatform_BSModsManager_GetBlacklistAsync(void* apMgr, Fn_t);

namespace BSPlatform {

struct SubMgr_142574ff0 {
    uint8_t dummy;
};

struct Platform_142574ff0 {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0x9e];
    SubMgr_142574ff0* pMgr;

    uint64_t GetBlacklistAsync(Fn_t cb);
};

// Forwards GetBlacklistAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142574ff0
uint64_t Platform_142574ff0::GetBlacklistAsync(Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSModsManager_GetBlacklistAsync(pMgr, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace f4m_142574ff0
#pragma pop_macro("_VARIADIC_MAX")
