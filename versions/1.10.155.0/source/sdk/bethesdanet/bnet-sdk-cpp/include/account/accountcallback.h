#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"

namespace bnet_std { struct void_t; }

namespace bnet {

class AccountAuthenticationStatus;
class AccountLinkingResult;
class AccountResult;

typedef Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus> AccountCallback;
typedef Callback<UniquePtr<AccountLinkingResult>, HttpResponseInfo> AccountLinkingCallback;
typedef Callback<bool, HttpResponseInfo> AccountBoolCallback;
typedef Callback<bnet_std::void_t, HttpResponseInfo> AccountVoidCallback;

class ExternalIdAccountInfo {
public:
    const char *GetAccountId() const;
    const char *GetExternalId() const;
private:
    _impl::FixedString<40> m_accountId;
    _impl::FixedString<64, true, false> m_externalId;
};

}  // namespace bnet
