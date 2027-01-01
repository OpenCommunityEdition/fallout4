#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <stddef.h>
#include <functional>
#include <utility>
#include "BSTArray.h"

// @f4 0x142575b90
// BSPlatform::BSBethesdaPlatform::GetCreationsListFromVccsEntitlementsAsync   bsbethesdaplatform.cpp:3002
namespace f4m_142575ba0 {
template <class T, class Allocator> class BSTArray;

namespace BSPlatform
{
	enum BNetResult {};
	class BSCreation;

	typedef std::function<void(BNetResult, unsigned __int64, const BSTArray<BSCreation, BSTArrayHeapAllocator>&)> CreationsCallback;

	class BSCreationClubManager
	{
	public:
		unsigned __int64 GetCreationsListFromVccsEntitlementsAsync(const BSTArray<unsigned int, BSTArrayHeapAllocator>& arEntitlementIdList, CreationsCallback aCallback);
	};

	class BSBethesdaPlatform
	{
	public:
		unsigned __int64 GetCreationsListFromVccsEntitlementsAsync(const BSTArray<unsigned int, BSTArrayHeapAllocator>& arEntitlementIdList, CreationsCallback aCallback);

		uint8_t unk00[9];
		bool bInitialized;                       // 09
		uint8_t unk0A[0xA6];
		BSCreationClubManager* pCreationClub;    // B0
	};

	// src: PC_PDB_2019 0x142575ba0
	unsigned __int64 BSBethesdaPlatform::GetCreationsListFromVccsEntitlementsAsync(const BSTArray<unsigned int, BSTArrayHeapAllocator>& arEntitlementIdList, CreationsCallback aCallback)
	{
		unsigned __int64 requestId = static_cast<unsigned __int64>(-1);
		if (bInitialized && pCreationClub)
			requestId = pCreationClub->GetCreationsListFromVccsEntitlementsAsync(arEntitlementIdList, aCallback);
		return requestId;
	}
}
}   // namespace f4m_142575ba0

// @f4 0x142575ca0
// BSPlatform::BSBethesdaPlatform::GetVccsCatalogItemEntitlementListAsync   bsbethesdaplatform.cpp:3052
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_142575cb0 {
enum BNetResult {};
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(BNetResult, uint64_t)> Fn_142575cb0;

} // namespace BSPlatform

typedef BSPlatform::Fn_142575cb0 Fn_t;
extern uint64_t BSPlatform_BSCreationClubManager_GetVccsCatalogItemEntitlementListAsync(void* apMgr, const void*, Fn_t);

namespace BSPlatform {

struct SubMgr_142575cb0 {
    uint8_t dummy;
};

struct Platform_142575cb0 {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0xa6];
    SubMgr_142575cb0* pMgr;

    uint64_t GetVccsCatalogItemEntitlementListAsync(const void* apArg, Fn_t cb);
};

// Forwards GetVccsCatalogItemEntitlementListAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142575cb0
uint64_t Platform_142575cb0::GetVccsCatalogItemEntitlementListAsync(const void* apArg, Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSCreationClubManager_GetVccsCatalogItemEntitlementListAsync(pMgr, apArg, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace f4m_142575cb0
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142575db0
// BSPlatform::BSBethesdaPlatform::GetBundleChildCreationsAsync   bsbethesdaplatform.cpp:3102
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_142575dc0 {
enum BNetResult {};
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(BNetResult, uint64_t)> Fn_142575dc0;

} // namespace BSPlatform

typedef BSPlatform::Fn_142575dc0 Fn_t;
extern uint64_t BSPlatform_BSCreationClubManager_GetBundleChildCreationsAsync(void* apMgr, const void*, Fn_t);

namespace BSPlatform {

struct SubMgr_142575dc0 {
    uint8_t dummy;
};

struct Platform_142575dc0 {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0xa6];
    SubMgr_142575dc0* pMgr;

    uint64_t GetBundleChildCreationsAsync(const void* apArg, Fn_t cb);
};

// Forwards GetBundleChildCreationsAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142575dc0
uint64_t Platform_142575dc0::GetBundleChildCreationsAsync(const void* apArg, Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSCreationClubManager_GetBundleChildCreationsAsync(pMgr, apArg, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace f4m_142575dc0
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142575ec0
// BSPlatform::BSBethesdaPlatform::CreateCreationAsync   bsbethesdaplatform.cpp:3152
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_142575ed0 {
enum BNetResult {};
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(BNetResult, uint64_t)> Fn_142575ed0;

} // namespace BSPlatform

typedef BSPlatform::Fn_142575ed0 Fn_t;
extern uint64_t BSPlatform_BSCreationClubManager_CreateCreationAsync(void* apMgr, const void*, Fn_t);

namespace BSPlatform {

struct SubMgr_142575ed0 {
    uint8_t dummy;
};

struct Platform_142575ed0 {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0xa6];
    SubMgr_142575ed0* pMgr;

    uint64_t CreateCreationAsync(const void* apArg, Fn_t cb);
};

// Forwards CreateCreationAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142575ed0
uint64_t Platform_142575ed0::CreateCreationAsync(const void* apArg, Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSCreationClubManager_CreateCreationAsync(pMgr, apArg, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace f4m_142575ed0
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142575fd0
// BSPlatform::BSBethesdaPlatform::UpdateCreationAsync   bsbethesdaplatform.cpp:3201
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_142575fe0 {
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(int32_t, uint64_t)> Fn_142575fe0;

} // namespace BSPlatform

typedef BSPlatform::Fn_142575fe0 Fn_t;
extern uint64_t BSPlatform_BSCreationClubManager_UpdateCreationAsync(void* apMgr, const void*, Fn_t);

namespace BSPlatform {

struct SubMgr_142575fe0 {
    uint8_t dummy;
};

struct Platform_142575fe0 {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0xa6];
    SubMgr_142575fe0* pMgr;

    uint64_t UpdateCreationAsync(const void* apArg, Fn_t cb);
};

// Forwards UpdateCreationAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142575fe0
uint64_t Platform_142575fe0::UpdateCreationAsync(const void* apArg, Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSCreationClubManager_UpdateCreationAsync(pMgr, apArg, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace f4m_142575fe0
#pragma pop_macro("_VARIADIC_MAX")
