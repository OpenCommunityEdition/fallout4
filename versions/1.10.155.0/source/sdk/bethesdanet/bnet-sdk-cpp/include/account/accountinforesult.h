#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"

namespace bnet {

class AccountInfoResult {
public:
    const char *GetBuid() const;
    const char *GetUserNameA() const;
    const char *GetEmail() const;
    bool GetIsVerified() const;
private:
    _impl::FixedString<40> m_buId;
    _impl::FixedString<64> m_userName;
    _impl::FixedString<96> m_email;
    bool m_isVerified;
};

}  // namespace bnet
