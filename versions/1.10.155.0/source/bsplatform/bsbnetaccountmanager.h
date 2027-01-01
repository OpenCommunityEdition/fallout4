#pragma once
#include <functional>
#include "bsplatform/bsplatformenums.h"
#include "game/gameenums.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/uniqueptr.h"

class BSTArrayHeapAllocator;
template <class T, class U> class BSTArray;
template <class T, int U, template <class, int> class V> class BSStringT;
template <class T, int U> class DynamicMemoryManagementPol;
namespace BSPlatform { class BSBNetAccountInfo; class BSBethesdaPlatform; class BSEntitlement; class BSLegalDocument; }
namespace bnet { class AccountAuthenticationStatus; class AccountLinkingResult; class AccountResult; class ExternalAccountInfo; class HttpResponseInfo; class LegalDocument; class User; }
namespace bnet { namespace Entitlements { class Item; }}
namespace bnet { namespace _impl { template <class T, int U, int V, class W> class FixedVector; template <class T> class StdAllocator; template <class T> class Vector; }}
namespace bnet_std { struct void_t; }

namespace BSPlatform {

class BSBNetAccountManager {
public:
    BSBNetAccountManager(BSPlatform::BSBethesdaPlatform * apParent);
    ~BSBNetAccountManager();
    void Initialize(int aiEntitlementsProductId);
    void Shutdown();
    void Update();
    bool IsPlatformInitialized() const;
    bool IsLoggedIn(bool abValidateCDP) const;
    const bnet::User & GetBNetUser() const { return *upUser.get(); }
    BSPlatform::BNetResult Login(const char * apUsername, const char * apPassword);
    unsigned __int64 LoginAsync(const char * apUsername, const char * apPassword, std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64)> aCallback);
    BSPlatform::BNetResult LoginSteam(unsigned char * apAppTicket, unsigned __int64 auiTicketSize);
    unsigned __int64 LoginSteamAsync(unsigned char * apAppTicket, unsigned __int64 auiTicketSize, std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64)> aCallback);
    BSPlatform::BNetResult LoginPS4();
    unsigned __int64 LoginPS4Async(std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64)> aCallback);
    BSPlatform::BNetResult LoginXboxOne();
    unsigned __int64 LoginXboxOneAsync(std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64)> aCallback);
    BSPlatform::BNetResult Logout();
    BSPlatform::BNetResult GetFirstPartyEmailAndCountryCode(BSStringT<char, -1, DynamicMemoryManagementPol> & arEmailAddressOut, BSStringT<char, -1, DynamicMemoryManagementPol> & arCountryCodeOut);
    unsigned __int64 GetFirstPartyEmailAndCountryCodeAsync(std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,char const *,char const *)> aCallback);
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
private:
    bool IsValidUsernameCharacters(const char * apUsername) const;
    bool IsValidPasswordCharacters(const char * apPassword) const;
    void OnAuthenticate(unsigned __int64 aOperationId, bnet::UniquePtr<bnet::AccountResult> && aspResult, bnet::BNetError aeErrorCode, const bnet::AccountAuthenticationStatus & arAuthenticationStatus);
    void OnGetFirstPartyEmailAndCountryCode(unsigned __int64 aOperationId, bnet::UniquePtr<bnet::ExternalAccountInfo> && aupResult, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo & arHttpResponseInfo);
    void OnQuickCreate(unsigned __int64 aOperationId, bnet::UniquePtr<bnet::AccountResult> && aspResult, bnet::BNetError aeErrorCode, const bnet::AccountAuthenticationStatus & arAuthenticationStatus);
    void OnIsAccountLinkable(unsigned __int64 aOperationId, bool abResult, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo & arHttpResponseInfo);
    void OnLinkAccount(unsigned __int64 aOperationId, bnet::UniquePtr<bnet::AccountLinkingResult> && aspResult, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo & arHttpResponseInfo);
    void OnUnlinkAccount(unsigned __int64 aOperationId, bnet_std::void_t && aVoid, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo & arHttpResponseInfo);
    void OnVerifyLink(unsigned __int64 aOperationId, bool abResult, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo & arHttpResponseInfo);
    void OnAddFingerprint(unsigned __int64 aOperationId, bnet_std::void_t && aVoid, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo & arHttpResponseInfo);
    void OnVerifyFingerprint(unsigned __int64 aOperationId, bool abResult, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo & arHttpResponseInfo);
    void OnListLegalDocuments(unsigned __int64 aOperationId, bnet::UniquePtr<bnet::_impl::FixedVector<bnet::LegalDocument, 5, 1, bnet::_impl::StdAllocator<bnet::LegalDocument> > > && aspResult, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo & arHttpResponseInfo);
    void OnAcceptLegalDocument(unsigned __int64 aOperationId, bool abResult, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo & arHttpResponseInfo);
    void OnListEntitlements(unsigned __int64 aOperationId, bnet::UniquePtr<bnet::_impl::Vector<bnet::Entitlements::Item> > && aspResult, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo & arHttpResponseInfo);
    void LoginSyncCallback(BSPlatform::BNetResult aeResult, unsigned __int64 auiRequestId, BSPlatform::BNetResult * apResultOut);
    void CreateQuickAccountSyncCallback(BSPlatform::BNetResult aeResult, unsigned __int64 auiRequestId, BSPlatform::BNetResult * apResultOut);
    void IsAccountLinkableSyncCallback(BSPlatform::BNetResult aeResult, unsigned __int64 auiRequestId, BSPlatform::BNetResult * apResultOut);
    void LinkSyncCallback(BSPlatform::BNetResult aeResult, unsigned __int64 auiRequestId, BSPlatform::BNetResult * apResultOut);
    void UnlinkSyncCallback(BSPlatform::BNetResult aeResult, unsigned __int64 auiRequestId, BSPlatform::BNetResult * apResultOut);
    void VerifyLinkSyncCallback(BSPlatform::BNetResult aeResult, unsigned __int64 auiRequestId, BSPlatform::BNetResult * apResultOut);
    void RequestCodeSyncCallback(BSPlatform::BNetResult aeResult, unsigned __int64 auiRequestId, BSPlatform::BNetResult * apResultOut);
    void VerifyCodeSyncCallback(BSPlatform::BNetResult aeResult, unsigned __int64 auiRequestId, BSPlatform::BNetResult * apResultOut);
    void GetLegalDocumentsListSyncCallback(BSPlatform::BNetResult aeResult, unsigned __int64 auiRequestId, const BSTArray<BSPlatform::BSLegalDocument, BSTArrayHeapAllocator> & arDocumentList, BSPlatform::BNetResult * apResultOut, BSTArray<BSPlatform::BSLegalDocument, BSTArrayHeapAllocator> * apDocumentListOut);
    void AcceptLegalDocumentSyncCallback(BSPlatform::BNetResult aeResult, unsigned __int64 auiRequestId, BSPlatform::BNetResult * apResultOut);
    void GetEntitlementsListSyncCallback(BSPlatform::BNetResult aeResult, unsigned __int64 auiRequestId, const BSTArray<BSPlatform::BSEntitlement, BSTArrayHeapAllocator> & arEntitlementsList, BSPlatform::BNetResult * apResultOut, BSTArray<BSPlatform::BSEntitlement, BSTArrayHeapAllocator> * apEntitlementsListOut);
    BSPlatform::BSBethesdaPlatform * pParent;  // 0x0
    int iEntitlementsProductId;  // 0x8
    bnet::UniquePtr<bnet::User> upUser;  // 0x10
};

}  // namespace BSPlatform
