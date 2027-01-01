#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"

namespace bnet {

class SessionExternalAccountInfo {
public:
    SessionExternalAccountInfo(_impl::FixedString<64>, _impl::FixedString<32>, _impl::FixedString<40>, _impl::FixedString<40>);
    SessionExternalAccountInfo();
    const char *GetUsername() const;
    const char *GetPlatform() const;
    const char *GetAccountId() const;
    const char *GetSecondaryAccountId() const;
private:
    _impl::FixedString<64> m_externalUserName;
    _impl::FixedString<32> m_externalPlatform;
    _impl::FixedString<40> m_externalAccountId;
    _impl::FixedString<40> m_externalSecondaryAccountId;
};

}  // namespace bnet
