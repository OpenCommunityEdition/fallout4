#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/account/accesstoken.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"

namespace bnet { class AccountLinkingResult; }

namespace bnet {

class AccountLinkingResult {
    AccountLinkingResult(AccessToken &&, _impl::FixedString<1024> &&);
public:
    AccountLinkingResult(const AccountLinkingResult &);
    const AccessToken &GetAccessToken() const { return m_accessToken; }
    const char *GetMessageA() const;
private:
    AccessToken m_accessToken;
    _impl::FixedString<1024> m_message;
};

}  // namespace bnet
