#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"

namespace bnet {

class ExternalIdAccountInfo {
public:
    const char *GetAccountId() const;
    const char *GetExternalId() const;
private:
    _impl::FixedString<40> m_accountId;
    _impl::FixedString<64, true, false> m_externalId;
};

}  // namespace bnet
