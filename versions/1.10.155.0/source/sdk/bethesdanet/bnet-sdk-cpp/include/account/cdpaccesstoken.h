#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"

namespace bnet { class CdpAccessToken; }

namespace bnet {

class CdpAccessToken {
    CdpAccessToken(_impl::FixedString<1800> &&);
public:
    CdpAccessToken(CdpAccessToken &&);
    CdpAccessToken(const CdpAccessToken &);
    CdpAccessToken();
    CdpAccessToken &operator=(CdpAccessToken &&);
    const char *GetToken() const { return m_content.c_str(); }
private:
    _impl::FixedString<1800> m_content;
};

}  // namespace bnet
