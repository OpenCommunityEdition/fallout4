#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <stddef.h>
#include <functional>
#include <utility>
#include "BSTArray.h"

// @f4 0x142575930
// BSPlatform::BSBethesdaPlatform::SearchCreationsAsync   bsbethesdaplatform.cpp:2856
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_142575940 {
enum BNetResult {};
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(BNetResult, uint64_t)> Fn_142575940;

} // namespace BSPlatform

typedef BSPlatform::Fn_142575940 Fn_t;
extern uint64_t BSPlatform_BSCreationClubManager_SearchCreationsAsync(void* apMgr, const void*, Fn_t);

namespace BSPlatform {

struct SubMgr_142575940 {
    uint8_t dummy;
};

struct Platform_142575940 {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0xa6];
    SubMgr_142575940* pMgr;

    uint64_t SearchCreationsAsync(const void* apArg, Fn_t cb);
};

// Forwards SearchCreationsAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142575940
uint64_t Platform_142575940::SearchCreationsAsync(const void* apArg, Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSCreationClubManager_SearchCreationsAsync(pMgr, apArg, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace f4m_142575940
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142575a40
// BSPlatform::BSBethesdaPlatform::GetCreationClubCategoriesListAsync   bsbethesdaplatform.cpp:2905
namespace f4m_142575a50 {
// src: PC_PDB_2019 0x142575a50

class DynamicMemoryManagementPol;

template <class T, int DELTA, class POLICY>
class BSStringT
{
public:
	T* pData;
	unsigned int uiSize;
	unsigned int uiCapacity;
};

template <class T, class ALLOCATOR>
class BSTArray;

namespace BSPlatform
{
	enum BNetResult
	{
		BNET_RESULT_OK = 0,
		BNET_RESULT_FAILED = 1,
		BNET_RESULT_ABORTED = 2,
		BNET_RESULT_TIMED_OUT = 3,
		BNET_RESULT_PENDING = 4,
		BNET_RESULT_INVALID_ARGUMENT = 5,
		BNET_RESULT_SERVICE_UNAVAILABLE = 6,
		BNET_RESULT_NOT_LOGGED_IN = 7,
	};

	enum BSBNetEnvironment
	{
		BNET_ENV_UNKNOWN = 0,
	};

	typedef std::function<void (BNetResult, unsigned __int64,
		BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> const&)> CategoriesListCallback;

	class BSCreationClubManager
	{
	public:
		unsigned __int64 GetCategoriesListAsync(CategoriesListCallback aCallback);
	};

	class BSBethesdaPlatform
	{
	public:
		virtual ~BSBethesdaPlatform();

		unsigned __int64 GetCreationClubCategoriesListAsync(CategoriesListCallback aCallback);

	private:
		bool bUnused08;
		bool bEnablePlatform;
		bool bInitialized;
		bool bEditor;
		char cUnused0C[4];
		BSBNetEnvironment Environment;
		char cUnused14[0x6C];
		BSStringT<char, -1, DynamicMemoryManagementPol> sCountryCode;
		BSStringT<char, -1, DynamicMemoryManagementPol> sLanguageCode;
		class BSBNetAccountManager* pAccountManager;
		class BSModsManager* pModsManager;
		BSCreationClubManager* pCreationClubManager;
	};
}

unsigned __int64 BSPlatform::BSBethesdaPlatform::GetCreationClubCategoriesListAsync(
	BSPlatform::CategoriesListCallback aCallback)
{
	unsigned __int64 uiRequestId = (unsigned __int64)-1;

	if (bEnablePlatform && pCreationClubManager)
		uiRequestId = pCreationClubManager->GetCategoriesListAsync(aCallback);

	return uiRequestId;
}
}   // namespace f4m_142575a50

// @f4 0x142575b30
// BSPlatform::BSBethesdaPlatform::GetCreationClubCategoriesListCached   bsbethesdaplatform.cpp:2944
namespace f4m_142575b40 {
struct TargetStruct
{
    uint8_t unk00[0x09];
    uint8_t flag;
    uint8_t unk0a[0xa1];
    void* unk0b0;
};

extern "C" uint32_t BSPlatform_BSCreationClubManager_GetCategoriesListCached(void* self);

extern "C" uint32_t BSPlatform_BSBethesdaPlatform_GetCreationClubCategoriesListCached(TargetStruct* self)
{
    if (self->flag != 0)
    {
        if (self->unk0b0 != nullptr)
        {
            return BSPlatform_BSCreationClubManager_GetCategoriesListCached(self->unk0b0);
        }

        return 6;
    }

    return 5;
}
}   // namespace f4m_142575b40

// @f4 0x142575b60
// BSPlatform::BSBethesdaPlatform::GetCreationsListFromVccsEntitlements   bsbethesdaplatform.cpp:2973
namespace f4m_142575b70 {
struct FUN_142575b70_Part;
int32_t BSPlatform_BSCreationClubManager_GetCreationsListFromVccsEntitlements(FUN_142575b70_Part* part);

// Reasoned: state: 5 when inactive (0x09), else from the part (0xb0), 6 without one.
struct FUN_142575b70_Object
{
    int32_t BSPlatform_BSBethesdaPlatform_GetCreationsListFromVccsEntitlements() const;

    uint8_t        unk00[9];
    bool           active; // 0x09
    uint8_t        unk0a[0xb0 - 0xa];
    FUN_142575b70_Part*   part;   // 0xb0
};

int32_t FUN_142575b70_Object::BSPlatform_BSBethesdaPlatform_GetCreationsListFromVccsEntitlements() const
{
    if (active)
    {
        if (part)
            return BSPlatform_BSCreationClubManager_GetCreationsListFromVccsEntitlements(part);
        return 6;
    }
    return 5;
}
}   // namespace f4m_142575b70
