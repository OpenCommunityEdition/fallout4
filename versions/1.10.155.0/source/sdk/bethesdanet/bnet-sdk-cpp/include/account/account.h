#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/account/secretquestion.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/authscheme.h"

namespace bnet { class AccountAuthenticationStatus; class AccountInfoResult; class AccountLinkingResult; class AccountQuickCreationInfo; class AccountResult; class AsyncOperationProxy; class ExternalAccountInfo; class ExternalIdAccountInfo; class HttpResponseInfo; class SessionValidateResult; class TwitchAccountInfoResult; class User; struct ExternalAuthInfo; template <class T, class U> class Callback; template <class T> class ArrayView; template <class T> class UniquePtr; }
namespace bnet { namespace _impl { template <class T, int U, int V, class W> class FixedVector; template <class T> class StdAllocator; template <int T, int U, int V, class W> class FixedString; }}
namespace bnet_std { struct void_t; }

namespace bnet {

class Account {
public:
    static bnet::AsyncOperationProxy CredentialsAuthenticate(const char *, const char *, const bnet::Callback<bnet::UniquePtr<bnet::AccountResult>, bnet::AccountAuthenticationStatus> &);
    static bnet::AsyncOperationProxy GameAccountCredentialsAuthenticate(const char *, const char *, const bnet::Callback<bnet::UniquePtr<bnet::AccountResult>, bnet::AccountAuthenticationStatus> &);
    static bnet::AsyncOperationProxy ExternalAuthenticate(const bnet::ExternalAuthInfo &, const bnet::ExternalAuthInfo &, const bnet::Callback<bnet::UniquePtr<bnet::AccountResult>, bnet::AccountAuthenticationStatus> &);
    static bnet::AsyncOperationProxy ExternalAuthenticate(const bnet::ExternalAuthInfo &, bool, const bnet::Callback<bnet::UniquePtr<bnet::AccountResult>, bnet::AccountAuthenticationStatus> &);
    static bnet::AsyncOperationProxy ExternalAuthenticate(const bnet::ExternalAuthInfo &, const bnet::Callback<bnet::UniquePtr<bnet::AccountResult>, bnet::AccountAuthenticationStatus> &);
    static bnet::AsyncOperationProxy GameAccountExternalAuthenticate(const bnet::ExternalAuthInfo &, const bnet::Callback<bnet::UniquePtr<bnet::AccountResult>, bnet::AccountAuthenticationStatus> &);
    static bnet::AsyncOperationProxy GameCodeAuthenticate(const char *, const bnet::Callback<bnet::UniquePtr<bnet::AccountResult>, bnet::AccountAuthenticationStatus> &);
    static bnet::AsyncOperationProxy GameAccountGameCodeAuthenticate(const char *, const bnet::Callback<bnet::UniquePtr<bnet::AccountResult>, bnet::AccountAuthenticationStatus> &);
    static bnet::AsyncOperationProxy AnonymousAccountAuthenticate(const char *, const bnet::Callback<bnet::UniquePtr<bnet::AccountResult>, bnet::AccountAuthenticationStatus> &);
    static bnet::AsyncOperationProxy ValidateUsername(const char *, const bnet::Callback<bool, bnet::HttpResponseInfo> &);
    static bnet::AsyncOperationProxy QuickCreate(const bnet::AccountQuickCreationInfo &, const bnet::Callback<bnet::UniquePtr<bnet::AccountResult>, bnet::AccountAuthenticationStatus> &);
    static bnet::AsyncOperationProxy SessionQuickCreate(const bnet::AccountQuickCreationInfo &, const bnet::Callback<bnet::UniquePtr<bnet::AccountResult>, bnet::AccountAuthenticationStatus> &);
    static bnet::AsyncOperationProxy AnonymousCreate(const bnet::Callback<bnet::UniquePtr<bnet::AccountResult>, bnet::AccountAuthenticationStatus> &);
    static bnet::AsyncOperationProxy AnonymousUpgradeToQuick(const bnet::User &, const bnet::AccountQuickCreationInfo &, const bnet::Callback<bnet::_impl::FixedString<2000, 1, 1, bnet::_impl::StdAllocator<char> >, bnet::HttpResponseInfo> &);
    static bnet::AsyncOperationProxy Delete(const bnet::User &, const bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo> &);
    static bnet::AsyncOperationProxy AddFingerprint(const bnet::User &, const bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo> &);
    static bnet::AsyncOperationProxy VerifyFingerprint(const bnet::User &, const char *, const char *, const bnet::Callback<bool, bnet::HttpResponseInfo> &);
    static bnet::AsyncOperationProxy VerifyFingerprint(const bnet::User &, const char *, const bnet::Callback<bool, bnet::HttpResponseInfo> &);
    static bnet::AsyncOperationProxy IsAccountLinkable(const bnet::User &, bnet::AuthScheme, const bnet::Callback<bool, bnet::HttpResponseInfo> &);
    static bnet::AsyncOperationProxy LinkAccount(const bnet::User &, const bnet::ExternalAuthInfo &, const bnet::Callback<bnet::UniquePtr<bnet::AccountLinkingResult>, bnet::HttpResponseInfo> &);
    static bnet::AsyncOperationProxy UnlinkAccount(const bnet::User &, const bnet::AuthScheme &, bnet::SecretQuestion, const char *, const bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo> &);
    static bnet::AsyncOperationProxy UnlinkAccount(const bnet::User &, const bnet::AuthScheme &, const char *, const bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo> &);
    static bnet::AsyncOperationProxy GameAccountLink(const bnet::User &, const bnet::AuthScheme &, const char *, const bnet::Callback<bnet::UniquePtr<bnet::AccountResult>, bnet::AccountAuthenticationStatus> &);
    static bnet::AsyncOperationProxy GameAccountExternalLink(const bnet::User &, const bnet::ExternalAuthInfo &, const bnet::Callback<bnet::UniquePtr<bnet::AccountResult>, bnet::AccountAuthenticationStatus> &);
    static bnet::AsyncOperationProxy GameAccountLinkConflictResolve(const bnet::User &, const bnet::User &, const bnet::Callback<bnet::UniquePtr<bnet::AccountResult>, bnet::AccountAuthenticationStatus> &);
    static bnet::AsyncOperationProxy GameAccountExternalLinkConflictResolve(const bnet::User &, const bnet::User &, const bnet::Callback<bnet::UniquePtr<bnet::AccountResult>, bnet::AccountAuthenticationStatus> &);
    static bnet::AsyncOperationProxy VerifyLink(const bnet::User &, const bnet::AuthScheme &, const bnet::Callback<bool, bnet::HttpResponseInfo> &);
    static bnet::AsyncOperationProxy GetTwitchInfo(const bnet::User &, const bnet::Callback<bnet::UniquePtr<bnet::TwitchAccountInfoResult>, bnet::HttpResponseInfo> &);
    static bnet::AsyncOperationProxy CheckEmail(const char *, const bnet::Callback<bool, bnet::HttpResponseInfo> &);
    static bnet::AsyncOperationProxy RecoverPassword(const char *, const bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo> &);
    static bnet::AsyncOperationProxy RecoverUsername(const char *, const bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo> &);
    static bnet::AsyncOperationProxy ResendVerification(const bnet::User &, const bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo> &);
    static bnet::AsyncOperationProxy ResendVerification(const char *, const bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo> &);
    static bnet::AsyncOperationProxy GetAccountInfo(const bnet::User &, const bnet::Callback<bnet::UniquePtr<bnet::AccountInfoResult>, bnet::HttpResponseInfo> &);
    static bnet::AsyncOperationProxy RetrieveExternalAccount(const bnet::ExternalAuthInfo &, const bnet::Callback<bnet::UniquePtr<bnet::ExternalAccountInfo>, bnet::HttpResponseInfo> &);
    static bnet::AsyncOperationProxy RetrieveAccountFromExternalId(const bnet::User &, bnet::AuthScheme, const char *, const bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::ExternalIdAccountInfo, 4, 1, bnet::_impl::StdAllocator<bnet::ExternalIdAccountInfo> > >, bnet::HttpResponseInfo> &);
    static bnet::AsyncOperationProxy RetrieveAccountFromExternalId(const bnet::User &, bnet::AuthScheme, bnet::ArrayView<const char *>, const bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::ExternalIdAccountInfo, 4, 1, bnet::_impl::StdAllocator<bnet::ExternalIdAccountInfo> > >, bnet::HttpResponseInfo> &);
    static bnet::AsyncOperationProxy ResumeLogin(const char *, const bnet::Callback<bnet::UniquePtr<bnet::AccountResult>, bnet::AccountAuthenticationStatus> &);
    static bnet::AsyncOperationProxy StartNewGameSession(const char *, const bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo> &);
    static bnet::AsyncOperationProxy ValidateSession(const bnet::User &, const bnet::Callback<bnet::UniquePtr<bnet::SessionValidateResult>, bnet::HttpResponseInfo> &);
private:
    Account();
};

}  // namespace bnet
