#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/account/secretquestion.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/authscheme.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedvector.h"

namespace bnet { class AccountAuthenticationStatus; class AccountInfoResult; class AccountLinkingResult; class AccountQuickCreationInfo; class AccountResult; class AsyncOperationProxy; class ExternalAccountInfo; class ExternalIdAccountInfo; class HttpResponseInfo; class SessionValidateResult; class TwitchAccountInfoResult; class User; struct ExternalAuthInfo; template <class T, class U> class Callback; template <class T> class ArrayView; template <class T> class UniquePtr; }
namespace bnet_std { struct void_t; }

namespace bnet {

class Account {
public:
    static AsyncOperationProxy CredentialsAuthenticate(const char *, const char *,
        const Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus> &);
    static AsyncOperationProxy GameAccountCredentialsAuthenticate(const char *, const char *,
        const Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus> &);
    static AsyncOperationProxy ExternalAuthenticate(const ExternalAuthInfo &, const ExternalAuthInfo &,
        const Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus> &);
    static AsyncOperationProxy ExternalAuthenticate(const ExternalAuthInfo &, bool,
        const Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus> &);
    static AsyncOperationProxy ExternalAuthenticate(const ExternalAuthInfo &,
        const Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus> &);
    static AsyncOperationProxy GameAccountExternalAuthenticate(const ExternalAuthInfo &,
        const Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus> &);
    static AsyncOperationProxy GameCodeAuthenticate(const char *, const Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus> &);
    static AsyncOperationProxy GameAccountGameCodeAuthenticate(const char *,
        const Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus> &);
    static AsyncOperationProxy AnonymousAccountAuthenticate(const char *,
        const Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus> &);
    static AsyncOperationProxy ValidateUsername(const char *, const Callback<bool, HttpResponseInfo> &);
    static AsyncOperationProxy QuickCreate(const AccountQuickCreationInfo &,
        const Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus> &);
    static AsyncOperationProxy SessionQuickCreate(const AccountQuickCreationInfo &,
        const Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus> &);
    static AsyncOperationProxy AnonymousCreate(const Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus> &);
    static AsyncOperationProxy AnonymousUpgradeToQuick(const User &, const AccountQuickCreationInfo &,
        const Callback<_impl::FixedString<2000>, HttpResponseInfo> &);
    static AsyncOperationProxy Delete(const User &, const Callback<bnet_std::void_t, HttpResponseInfo> &);
    static AsyncOperationProxy AddFingerprint(const User &, const Callback<bnet_std::void_t, HttpResponseInfo> &);
    static AsyncOperationProxy VerifyFingerprint(const User &, const char *, const char *, const Callback<bool, HttpResponseInfo> &);
    static AsyncOperationProxy VerifyFingerprint(const User &, const char *, const Callback<bool, HttpResponseInfo> &);
    static AsyncOperationProxy IsAccountLinkable(const User &, AuthScheme, const Callback<bool, HttpResponseInfo> &);
    static AsyncOperationProxy LinkAccount(const User &, const ExternalAuthInfo &,
        const Callback<UniquePtr<AccountLinkingResult>, HttpResponseInfo> &);
    static AsyncOperationProxy UnlinkAccount(const User &, const AuthScheme &, SecretQuestion, const char *,
        const Callback<bnet_std::void_t, HttpResponseInfo> &);
    static AsyncOperationProxy UnlinkAccount(const User &, const AuthScheme &, const char *,
        const Callback<bnet_std::void_t, HttpResponseInfo> &);
    static AsyncOperationProxy GameAccountLink(const User &, const AuthScheme &, const char *,
        const Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus> &);
    static AsyncOperationProxy GameAccountExternalLink(const User &, const ExternalAuthInfo &,
        const Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus> &);
    static AsyncOperationProxy GameAccountLinkConflictResolve(const User &, const User &,
        const Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus> &);
    static AsyncOperationProxy GameAccountExternalLinkConflictResolve(const User &, const User &,
        const Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus> &);
    static AsyncOperationProxy VerifyLink(const User &, const AuthScheme &, const Callback<bool, HttpResponseInfo> &);
    static AsyncOperationProxy GetTwitchInfo(const User &, const Callback<UniquePtr<TwitchAccountInfoResult>, HttpResponseInfo> &);
    static AsyncOperationProxy CheckEmail(const char *, const Callback<bool, HttpResponseInfo> &);
    static AsyncOperationProxy RecoverPassword(const char *, const Callback<bnet_std::void_t, HttpResponseInfo> &);
    static AsyncOperationProxy RecoverUsername(const char *, const Callback<bnet_std::void_t, HttpResponseInfo> &);
    static AsyncOperationProxy ResendVerification(const User &, const Callback<bnet_std::void_t, HttpResponseInfo> &);
    static AsyncOperationProxy ResendVerification(const char *, const Callback<bnet_std::void_t, HttpResponseInfo> &);
    static AsyncOperationProxy GetAccountInfo(const User &, const Callback<UniquePtr<AccountInfoResult>, HttpResponseInfo> &);
    static AsyncOperationProxy RetrieveExternalAccount(const ExternalAuthInfo &,
        const Callback<UniquePtr<ExternalAccountInfo>, HttpResponseInfo> &);
    static AsyncOperationProxy RetrieveAccountFromExternalId(const User &, AuthScheme, const char *,
        const Callback<UniquePtr<_impl::FixedVector<ExternalIdAccountInfo, 4> >, HttpResponseInfo> &);
    static AsyncOperationProxy RetrieveAccountFromExternalId(const User &, AuthScheme, ArrayView<const char *>,
        const Callback<UniquePtr<_impl::FixedVector<ExternalIdAccountInfo, 4> >, HttpResponseInfo> &);
    static AsyncOperationProxy ResumeLogin(const char *, const Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus> &);
    static AsyncOperationProxy StartNewGameSession(const char *, const Callback<bnet_std::void_t, HttpResponseInfo> &);
    static AsyncOperationProxy ValidateSession(const User &, const Callback<UniquePtr<SessionValidateResult>, HttpResponseInfo> &);
private:
    Account();
};

}  // namespace bnet
