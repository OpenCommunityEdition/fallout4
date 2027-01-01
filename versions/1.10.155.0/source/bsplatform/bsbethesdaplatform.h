#pragma once
#include <functional>
#include <map>
#include <memory>
#include <utility>
#include <xmemory0>
#include <xstddef>
#include "bscore/bscriticalsection.h"
#include "bscore/bsstring.h"
#include "bscore/bstsingleton.h"
#include "bsplatform/bsbizinthelpers.h"
#include "bsplatform/bsbnetenvironment.h"
#include "bsplatform/bsplatformenums.h"
#include "bsplatform/bsusercontent.h"
#include "game/gameenums.h"

class BSStorage;
class BSTArrayHeapAllocator;
template <class T, class U> class BSTArray;
template <class T, int U> class DynamicMemoryManagementPol;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
namespace BSPlatform { class BSAsyncRequestBase; class BSBNetAccountInfo; class BSBNetAccountManager; class BSBethesdaPlatform; class BSCoreServicesManager; class BSCreation; class BSCreationClubManager; class BSEntitlement; class BSLegalDocument; class BSModsManager; class BSSearchParams; class BSTerminatedCallback; struct BSExternalServerStatusInfo; }

namespace BSPlatform {

class BSBethesdaPlatform : public BSTSingletonSDM<BSPlatform::BSBethesdaPlatform, BSTSingletonSDMOpStaticBuffer> {
    friend class BSBNetAccountManager;
    friend class BSBNetLogger;
    friend class BSCoreServicesManager;
    friend class BSCreationClubManager;
    friend class BSModsManager;
    friend class BSTerminatedCallback;

public:
    virtual ~BSBethesdaPlatform();
    static void InitSDM();
    static void KillSDM();
    BSBethesdaPlatform();
    void Initialize(bool abEditor, int aiIssuerId);
    void Shutdown();
    void Update();
    bool IsPlatformEnabled() const { return bEnablePlatform; }
    bool IsInitialized() const { return bInitialized; }
    bool IsEditor() const { return bEditor; }
    bool IsLoggedIn(bool abValidateCDP) const;
    BSPlatform::BNetResult Login(const char * apUsername, const char * apPassword);
    unsigned __int64 LoginAsync(const char * apUsername, const char * apPassword, std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64)> aCallback);
    BSPlatform::BNetResult LoginSteam(unsigned char * apAppTicket, unsigned __int64 auiTicketSize);
    unsigned __int64 LoginSteamAsync(unsigned char * apAppTicket, unsigned __int64 auiTicketSize, std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64)> aCallback);
    BSPlatform::BNetResult LoginPS4();
    unsigned __int64 LoginPS4Async(std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64)> aCallback);
    BSPlatform::BNetResult LoginXboxOne();
    unsigned __int64 LoginXboxOneAsync(std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64)> aCallback);
    BSPlatform::BNetResult Logout();
    bool GetDefaultNewsOptIn() const;
    BSPlatform::BNetResult CreateQuickAccount(const BSPlatform::BSBNetAccountInfo & arAccountInfo);
    unsigned __int64 CreateQuickAccountAsync(const BSPlatform::BSBNetAccountInfo & arAccountInfo, std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64)> aCallback);
    BSPlatform::BNetResult IsAccountLinkable();
    unsigned __int64 IsAccountLinkableAsync(std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64)> aCallback);
    BSPlatform::BNetResult LinkSteam(unsigned char * apAppTicket, unsigned __int64 auiTicketSize);
    unsigned __int64 LinkSteamAsync(unsigned char * apAppTicket, unsigned __int64 auiTicketSize, std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64)> aCallback);
    BSPlatform::BNetResult LinkPS4();
    unsigned __int64 LinkPS4Async(std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64)> aCallback);
    BSPlatform::BNetResult LinkXboxOne();
    unsigned __int64 LinkXboxOneAsync(std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64)> aCallback);
    BSPlatform::BNetResult UnlinkSteam(const char * apPassword);
    unsigned __int64 UnlinkSteamAsync(const char * apPassword, std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64)> aCallback);
    BSPlatform::BNetResult UnlinkPS4(const char * apPassword);
    unsigned __int64 UnlinkPS4Async(const char * apPassword, std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64)> aCallback);
    BSPlatform::BNetResult UnlinkXboxOne(const char * apPassword);
    unsigned __int64 UnlinkXboxOneAsync(const char * apPassword, std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64)> aCallback);
    BSPlatform::BNetResult VerifyLink(BSPlatform::BNetPlatform aePlatform);
    unsigned __int64 VerifyLinkAsync(BSPlatform::BNetPlatform aePlatform, std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64)> aCallback);
    BSPlatform::BNetResult RequestCode();
    unsigned __int64 RequestCodeAsync(std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64)> aCallback);
    BSPlatform::BNetResult VerifyCode(const char * apOTPCode);
    unsigned __int64 VerifyCodeAsync(const char * apOTPCode, std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64)> aCallback);
    BSPlatform::BNetResult GetLegalDocumentsList(bool abDownloadContent, BSTArray<BSPlatform::BSLegalDocument, BSTArrayHeapAllocator> & arDocumentList);
    unsigned __int64 GetLegalDocumentsListAsync(bool abDownloadContent, std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSLegalDocument,BSTArrayHeapAllocator> const &)> aCallback);
    BSPlatform::BNetResult GetUnacceptedLegalDocumentsList(BSTArray<BSPlatform::BSLegalDocument, BSTArrayHeapAllocator> & arDocumentList);
    unsigned __int64 GetUnacceptedLegalDocumentsListAsync(std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSLegalDocument,BSTArrayHeapAllocator> const &)> aCallback);
    BSPlatform::BNetResult AcceptLegalDocument(int aiDocumentId);
    unsigned __int64 AcceptLegalDocumentAsync(int aiDocumentId, std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64)> aCallback);
    BSPlatform::BNetResult GetEntitlementsList(BSTArray<BSPlatform::BSEntitlement, BSTArrayHeapAllocator> & arEntitlementsList);
    unsigned __int64 GetEntitlementsListAsync(std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSEntitlement,BSTArrayHeapAllocator> const &)> aCallback);
    BSPlatform::BNetResult CreateUGC(const BSPlatform::BSUserContent & arContent, BSStringT<char, -1, DynamicMemoryManagementPol> & arContentId);
    unsigned __int64 CreateUGCAsync(const BSPlatform::BSUserContent & arContent, std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,char const *)> aCallback);
    BSPlatform::BNetResult UpdateUGC(const BSPlatform::BSUserContent & arContent);
    unsigned __int64 UpdateUGCAsync(const BSPlatform::BSUserContent & arContent, std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64)> aCallback);
    BSPlatform::BNetResult GetUGC(const char * apContentId, BSPlatform::BSUserContent & arContent);
    unsigned __int64 GetUGCAsync(const char * apContentId, std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSUserContent const &)> aCallback);
    BSPlatform::BNetResult DeleteUGC(const char * apContentId);
    unsigned __int64 DeleteUGCAsync(const char * apContentId, std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64)> aCallback);
    BSPlatform::BNetResult Subscribe(const char * apContentId);
    unsigned __int64 SubscribeAsync(const char * apContentId, std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64)> aCallback);
    BSPlatform::BNetResult Unsubscribe(const char * apContentId);
    unsigned __int64 UnsubscribeAsync(const char * apContentId, std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64)> aCallback);
    BSPlatform::BNetResult Follow(const char * apContentId);
    unsigned __int64 FollowAsync(const char * apContentId, std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64)> aCallback);
    BSPlatform::BNetResult Unfollow(const char * apContentId);
    unsigned __int64 UnfollowAsync(const char * apContentId, std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64)> aCallback);
    BSPlatform::BNetResult RateContent(const char * apContentId, int aiRating);
    unsigned __int64 RateContentAsync(const char * apContentId, int aiRating, std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64)> aCallback);
    BSPlatform::BNetResult FlagContent(const char * apContentId, BSPlatform::BSUserContent::AbuseType aeAbuseType, const char * apMessage);
    unsigned __int64 FlagContentAsync(const char * apContentId, BSPlatform::BSUserContent::AbuseType aeAbuseType, const char * apMessage, std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64)> aCallback);
    BSPlatform::BNetResult GetAuthoredContentList(BSTArray<BSPlatform::BSUserContent, BSTArrayHeapAllocator> & arContentList);
    unsigned __int64 GetAuthoredContentListAsync(std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSUserContent,BSTArrayHeapAllocator> const &)> aCallback);
    BSPlatform::BNetResult GetSubscribedContentList(BSTArray<BSPlatform::BSUserContent, BSTArrayHeapAllocator> & arContentList);
    unsigned __int64 GetSubscribedContentListAsync(std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSUserContent,BSTArrayHeapAllocator> const &)> aCallback);
    BSPlatform::BNetResult GetFollowedContentList(BSTArray<BSPlatform::BSUserContent, BSTArrayHeapAllocator> & arContentList);
    unsigned __int64 GetFollowedContentListAsync(std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSUserContent,BSTArrayHeapAllocator> const &)> aCallback);
    BSPlatform::BNetResult GetFeaturedContentList(BSTArray<BSPlatform::BSUserContent, BSTArrayHeapAllocator> & arContentList);
    unsigned __int64 GetFeaturedContentListAsync(std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSUserContent,BSTArrayHeapAllocator> const &)> aCallback);
    BSPlatform::BNetResult SearchContent(const BSPlatform::BSSearchParams & arSearchParams, BSTArray<BSPlatform::BSUserContent, BSTArrayHeapAllocator> & arContentList);
    unsigned __int64 SearchContentAsync(const BSPlatform::BSSearchParams & arSearchParams, std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSUserContent,BSTArrayHeapAllocator> const &)> aCallback);
    BSPlatform::BNetResult GetCategoriesList(BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> & arCategories, bool abUseCacheIfAvailable);
    unsigned __int64 GetCategoriesListAsync(std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSTArrayHeapAllocator> const &)> aCallback);
    unsigned int GetNumCategoriesCached() const;
    BSPlatform::BNetResult GetCategoriesListCached(BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> & arCategories) const;
    BSPlatform::BNetResult GetBlacklist(BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> & arBlacklist);
    unsigned __int64 GetBlacklistAsync(std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSTArrayHeapAllocator> const &)> aCallback);
    BSPlatform::BNetResult GetCreation(const char * apContentId, BSPlatform::BSCreation & arCreationOut);
    unsigned __int64 GetCreationAsync(const char * apContentId, std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSCreation const &)> aCallback);
    BSPlatform::BNetResult PurchaseCreation(const BSPlatform::BSCreation & arCreation);
    unsigned __int64 PurchaseCreationAsync(const BSPlatform::BSCreation & arCreation, std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64)> aCallback);
    BSPlatform::BNetResult GetWalletBalance(int & arBalanceOut);
    unsigned __int64 GetWalletBalanceAsync(std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,int)> aCallback);
    BSPlatform::BNetResult RefreshBNetEntitlements();
    unsigned __int64 RefreshBNetEntitlementsAsync(std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64)> aCallback);
    BSPlatform::BNetResult RefreshFirstPartyEntitlements();
    unsigned __int64 RefreshFirstPartyEntitlementsAsync(std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64)> aCallback);
    BSPlatform::BNetResult RefreshSteamEntitlements(unsigned char * apAppTicket, unsigned __int64 auiTicketSize);
    unsigned __int64 RefreshSteamEntitlementsAsync(unsigned char * apAppTicket, unsigned __int64 auiTicketSize, std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64)> aCallback);
    BSPlatform::BNetResult GetPurchasedCreationsList(const BSPlatform::BSSearchParams & arSearchParams, BSTArray<BSPlatform::BSCreation, BSTArrayHeapAllocator> & arCreationsOut);
    unsigned __int64 GetPurchasedCreationsListAsync(const BSPlatform::BSSearchParams & arSearchParams, std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArrayHeapAllocator> const &)> aCallback);
    BSPlatform::BNetResult GetFeaturedCreationsList(BSTArray<BSPlatform::BSCreation, BSTArrayHeapAllocator> & arCreationsOut);
    unsigned __int64 GetFeaturedCreationsListAsync(std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArrayHeapAllocator> const &)> aCallback);
    BSPlatform::BNetResult SearchCreations(const BSPlatform::BSSearchParams & arSearchParams, BSTArray<BSPlatform::BSCreation, BSTArrayHeapAllocator> & arCreationsOut);
    unsigned __int64 SearchCreationsAsync(const BSPlatform::BSSearchParams & arSearchParams, std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArrayHeapAllocator> const &)> aCallback);
    BSPlatform::BNetResult GetCreationClubCategoriesList(BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> & arCategoriesOut, bool abUseCacheIfAvailable);
    unsigned __int64 GetCreationClubCategoriesListAsync(std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSTArrayHeapAllocator> const &)> aCallback);
    unsigned int GetNumCreationClubCategoriesCached() const;
    BSPlatform::BNetResult GetCreationClubCategoriesListCached(BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> & arCategoriesOut) const;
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
    BSPlatform::BNetResult UploadBinaryData(const char * apContentId, std::unique_ptr<BSStorage, std::default_delete<BSStorage> > aupSource);
    unsigned __int64 UploadBinaryDataAsync(const char * apContentId, std::unique_ptr<BSStorage, std::default_delete<BSStorage> > aupSource, std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64)> aCallback);
    BSPlatform::BNetResult DownloadBinaryData(const char * apContentId, int aiProjectId, int aiBranchId, const char * apFileName, unsigned __int64 auiFileSize);
    unsigned __int64 DownloadBinaryDataAsync(const char * apContentId, int aiProjectId, int aiBranchId, const char * apFileName, unsigned __int64 auiFileSize, std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,char const *)> aCallback);
    BSPlatform::BNetResult DownloadImage(const char * apImageURL, unsigned char * apImageBuffer, unsigned __int64 auiBufferSize);
    unsigned __int64 DownloadImageAsync(const char * apImageURL, unsigned char * apImageBuffer, unsigned __int64 auiBufferSize, std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64)> aCallback);
    BSPlatform::BNetResult GetMOTD(BSStringT<char, -1, DynamicMemoryManagementPol> & arMessageOut);
    unsigned __int64 GetMOTDAsync(std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,char const *)> aCallback);
    BSPlatform::BNetResult GetMOTDCached(BSStringT<char, -1, DynamicMemoryManagementPol> & arMessageOut) const;
    BSPlatform::BNetResult GetExternalServerStatus(BSPlatform::BSExternalServerStatusInfo & arStatusInfoOut);
    unsigned __int64 GetExternalServerStatusAsync(std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSExternalServerStatusInfo const &)> aCallback);
    void InitFakeSteamPurchase(BSPlatform::Steam::Dev::CcPackType aCcPackType);
    void FinalizeFakeSteamPurchase();
    const char * GetCountryCode() const { return sCountryCode.QString(); }
    const char * GetLanguageCode() const { return sLanguageCode.QString(); }
    const char * GetAccountsURL() const;
    const char * GetModsURL() const;
    float GetRequestProgress(unsigned __int64 auiRequestId) const;
    void CancelRequest(unsigned __int64 auiRequestId);
    bool DeleteRequest(unsigned __int64 auiRequestId);
    void HandleFirstPartyUserSignedIn();
    void HandleFirstPartyUserSignedOut();
    void HandleAppConstrained(bool aIsConstrained);
    void SubmitBizIntClientTrackingEvent(BSPlatform::BizInt::ClientTrackingEventType aeClientTrackingEvent);
    static void LogClientErrorToBNet(BSPlatform::Logger::ClientModule aeClientModule, __int64 aParam0, __int64 aParam1, const char * apFormat, ...);
    static const char * GetBNetResultString(BSPlatform::BNetResult aeResult);
    static const char * GetBNetResultUserMessage(BSPlatform::BNetResult aeResult);
private:
    void SetInitialized(bool abInitialized) { bInitialized = abInitialized; }
    void SetCountryCode(const char * apCountryCode);
    void SetLanguageCode(const char * apLanguage);
    bool AddRequest(unsigned __int64 auiRequestId, BSPlatform::BSAsyncRequestBase * apRequest);
    BSPlatform::BSAsyncRequestBase * GetRequest(unsigned __int64 auiRequestId) const;
    BSPlatform::BNetResult FlushRequest(unsigned __int64 auiRequestId);
    bool bEnablePlatform;  // 0x9
    bool bInitialized;  // 0xa
    bool bEditor;  // 0xb
    BSPlatform::BSBNetEnvironment Environment;  // 0x10
    BSStringT<char, -1, DynamicMemoryManagementPol> sCountryCode;  // 0x80
    BSStringT<char, -1, DynamicMemoryManagementPol> sLanguageCode;  // 0x90
    BSPlatform::BSBNetAccountManager * pAccountManager;  // 0xa0
    BSPlatform::BSModsManager * pModsManager;  // 0xa8
    BSPlatform::BSCreationClubManager * pCreationClubManager;  // 0xb0
    BSPlatform::BSCoreServicesManager * pCoreServicesManager;  // 0xb8
    BSPlatform::BSBizIntEventManager BizIntEventManager;  // 0xc0
    std::map<unsigned __int64, BSPlatform::BSAsyncRequestBase *, std::less<unsigned __int64>, std::allocator<std::pair<const unsigned __int64, BSPlatform::BSAsyncRequestBase *> > > AsyncRequests;  // 0x148
    mutable BSCriticalSection AsyncRequestsCS;  // 0x158
    BSPlatform::BSTerminatedCallback * pTerminatedCallback;  // 0x180
};

}  // namespace BSPlatform
