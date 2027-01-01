#pragma once
#include <functional>
#include "bscore/bstarray.h"
#include "bsplatform/bsplatformenums.h"
#include "game/gameenums.h"

class BSTArrayHeapAllocator;
template <class T, int U, template <class, int> class V> class BSStringT;
template <class T, int U> class DynamicMemoryManagementPol;
namespace BSPlatform { class BSBNetAccountManager; class BSBethesdaPlatform; class BSCreation; class BSSearchParams; }
namespace bnet { class HttpResponseInfo; class UgcContent; class UgcCreationResult; class UgcListCategoriesResult; class UgcPagedContentListResult; template <class T> class UniquePtr; }
namespace bnet { namespace VCCS { namespace Catalog { class Item; }}}
namespace bnet { namespace VCCS { namespace Wallet { class Balance; class PurchaseResult; }}}
namespace bnet { namespace _impl { template <class T, int U, int V, class W> class FixedVector; template <class T> class StdAllocator; }}
namespace bnet_std { struct void_t; }

namespace BSPlatform {

class BSCreationClubManager {
public:
    BSCreationClubManager(BSPlatform::BSBethesdaPlatform * apParent, BSPlatform::BSBNetAccountManager * apAccountManager);
    ~BSCreationClubManager();
    void Initialize();
    void Shutdown();
    void Update();
    bool IsPlatformInitialized() const;
    bool IsLoggedIn() const;
    BSPlatform::BNetResult GetCreation(const char * apContentId, BSPlatform::BSCreation & arCreationOut);
    unsigned __int64 GetCreationAsync(const char * apContentId, std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSCreation const &)> aCallback);
    BSPlatform::BNetResult PurchaseCreation(const BSPlatform::BSCreation & arCreation);
    unsigned __int64 PurchaseCreationAsync(const BSPlatform::BSCreation & arCreation, std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64)> aCallback);
    BSPlatform::BNetResult GetWalletBalance(int & arBalanceOut);
    unsigned __int64 GetWalletBalanceAsync(std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,int)> aCallback);
    BSPlatform::BNetResult RefreshBNetEntitlements();
    unsigned __int64 RefreshBNetEntitlementsAsync(std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64)> aCallback);
    BSPlatform::BNetResult RefreshSteamEntitlements(unsigned char * apAppTicket, unsigned __int64 auiTicketSize);
    BSPlatform::BNetResult RefreshSteamEntitlements();
    unsigned __int64 RefreshSteamEntitlementsAsync(unsigned char * apAppTicket, unsigned __int64 auiTicketSize, std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64)> aCallback);
    unsigned __int64 RefreshSteamEntitlementsAsync(std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64)> aCallback);
    BSPlatform::BNetResult RefreshPS4Entitlements();
    unsigned __int64 RefreshPS4EntitlementsAsync(std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64)> aCallback);
    BSPlatform::BNetResult RefreshXboxOneEntitlements();
    unsigned __int64 RefreshXboxOneEntitlementsAsync(std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64)> aCallback);
    BSPlatform::BNetResult GetPurchasedCreationsList(const BSPlatform::BSSearchParams & arSearchParams, BSTArray<BSPlatform::BSCreation, BSTArrayHeapAllocator> & arCreationsOut);
    unsigned __int64 GetPurchasedCreationsListAsync(const BSPlatform::BSSearchParams & arSearchParams, std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArrayHeapAllocator> const &)> aCallback);
    BSPlatform::BNetResult GetFeaturedCreationsList(BSTArray<BSPlatform::BSCreation, BSTArrayHeapAllocator> & arCreationsOut);
    unsigned __int64 GetFeaturedCreationsListAsync(std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArrayHeapAllocator> const &)> aCallback);
    BSPlatform::BNetResult SearchCreations(const BSPlatform::BSSearchParams & arSearchParams, BSTArray<BSPlatform::BSCreation, BSTArrayHeapAllocator> & arCreationsOut);
    unsigned __int64 SearchCreationsAsync(const BSPlatform::BSSearchParams & arSearchParams, std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArrayHeapAllocator> const &)> aCallback);
    BSPlatform::BNetResult GetCategoriesList(BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> & arCategoriesOut, bool abUseCacheIfAvailable);
    unsigned __int64 GetCategoriesListAsync(std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSTArrayHeapAllocator> const &)> aCallback);
    unsigned int GetNumCategoriesCached() const;
    BSPlatform::BNetResult GetCategoriesListCached(BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> & arCategoriesOut) const;
    BSPlatform::BNetResult GetCreationsListFromVccsEntitlements(const BSTArray<unsigned int, BSTArrayHeapAllocator> & arEntitlementIdList, BSTArray<BSPlatform::BSCreation, BSTArrayHeapAllocator> & arCreationsOut);
    unsigned __int64 GetCreationsListFromVccsEntitlementsAsync(const BSTArray<unsigned int, BSTArrayHeapAllocator> & arEntitlementIdList, std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArrayHeapAllocator> const &)> aCallback);
    BSPlatform::BNetResult GetVccsCatalogItemEntitlementList(const char * apCatalogItemId, BSTArray<unsigned int, BSTArrayHeapAllocator> & arEntitlementIdListOut);
    unsigned __int64 GetVccsCatalogItemEntitlementListAsync(const char * apCatalogItemId, std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<unsigned int,BSTArrayHeapAllocator> const &)> aCallback);
    BSPlatform::BNetResult GetBundleChildCreations(const char * apCatalogItemId, BSTArray<BSPlatform::BSCreation, BSTArrayHeapAllocator> & arCreationsOut);
    unsigned __int64 GetBundleChildCreationsAsync(const char * apCatalogItemId, std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArrayHeapAllocator> const &)> aCallback);
    BSPlatform::BNetResult CreateCreation(const BSPlatform::BSCreation & arCreation, BSStringT<char, -1, DynamicMemoryManagementPol> & arContentIdOut);
    unsigned __int64 CreateCreationAsync(const BSPlatform::BSCreation & arCreation, std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,char const *)> aCallback);
    BSPlatform::BNetResult UpdateCreation(const BSPlatform::BSCreation & arCreation);
    unsigned __int64 UpdateCreationAsync(const BSPlatform::BSCreation & arCreation, std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64)> aCallback);
    BSPlatform::BNetResult DeleteCreation(const char * apContentId);
    unsigned __int64 DeleteCreationAsync(const char * apContentId, std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64)> aCallback);
    BSPlatform::BNetResult GetAuthoredCreationsList(BSTArray<BSPlatform::BSCreation, BSTArrayHeapAllocator> & arCreationsOut);
    unsigned __int64 GetAuthoredCreationsListAsync(std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArrayHeapAllocator> const &)> aCallback);
private:
    void OnGetCreation(unsigned __int64 aOperationId, bnet::UniquePtr<bnet::UgcContent> && aupResult, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo & arHttpResponseInfo);
    void OnPurchaseCreation(unsigned __int64 aOperationId, bnet::UniquePtr<bnet::VCCS::Wallet::PurchaseResult> && aupResult, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo & arHttpResponseInfo);
    void OnGetWalletBalance(unsigned __int64 aOperationId, bnet::UniquePtr<bnet::VCCS::Wallet::Balance> && aupResult, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo & arHttpResponseInfo);
    void OnRefreshBNetEntitlements(unsigned __int64 aOperationId, bnet_std::void_t && aVoid, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo & arHttpResponseInfo);
    void OnRefreshFirstPartyEntitlements(unsigned __int64 aOperationId, bnet_std::void_t && aVoid, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo & arHttpResponseInfo);
    void OnGetPurchasedCreationsList(unsigned __int64 aOperationId, bnet::UniquePtr<bnet::UgcPagedContentListResult> && aupResult, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo & arHttpResponseInfo);
    void OnGetFeaturedCreationsList(unsigned __int64 aOperationId, bnet::UniquePtr<bnet::_impl::FixedVector<bnet::UgcContent, 25, 1, bnet::_impl::StdAllocator<bnet::UgcContent> > > && aupResult, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo & arHttpResponseInfo);
    void OnSearchCreations(unsigned __int64 aOperationId, bnet::UniquePtr<bnet::UgcPagedContentListResult> && aupResult, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo & arHttpResponseInfo);
    void OnGetCategoriesList(unsigned __int64 aOperationId, bnet::UniquePtr<bnet::UgcListCategoriesResult> && aupResult, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo & arHttpResponseInfo);
    void OnGetCreationsListFromVccsEntitlements(unsigned __int64 aOperationId, bnet::UniquePtr<bnet::_impl::FixedVector<bnet::UgcContent, 25, 1, bnet::_impl::StdAllocator<bnet::UgcContent> > > && aupResult, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo & arHttpResponseInfo);
    void OnGetVccsCatalogItemEntitlementList(unsigned __int64 aOperationId, bnet::UniquePtr<bnet::VCCS::Catalog::Item> && aupResult, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo & arHttpResponseInfo);
    void OnCreateCreation(unsigned __int64 aOperationId, bnet::UniquePtr<bnet::UgcCreationResult> && aupResult, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo & arHttpResponseInfo);
    void OnUpdateCreation(unsigned __int64 aOperationId, bnet_std::void_t && aVoid, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo & arHttpResponseInfo);
    void OnDeleteCreation(unsigned __int64 aOperationId, bnet_std::void_t && aVoid, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo & arHttpResponseInfo);
    void OnGetAuthoredCreationsList(unsigned __int64 aOperationId, bnet::UniquePtr<bnet::UgcPagedContentListResult> && aupResult, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo & arHttpResponseInfo);
    BSPlatform::BSBethesdaPlatform * pParent;  // 0x0
    BSPlatform::BSBNetAccountManager * pAccountManager;  // 0x8
    BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> CachedCategories;  // 0x10
};

}  // namespace BSPlatform
