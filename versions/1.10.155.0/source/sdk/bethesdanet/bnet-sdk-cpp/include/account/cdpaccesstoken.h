#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"

namespace bnet { class CdpAccessToken; }
namespace bnet { namespace _impl { template <class T> class StdAllocator; }}

namespace bnet {

class CdpAccessToken {
    CdpAccessToken(bnet::_impl::FixedString<1800, 1, 1, bnet::_impl::StdAllocator<char> > &&);
public:
    CdpAccessToken(bnet::CdpAccessToken &&);
    CdpAccessToken(const bnet::CdpAccessToken &);
    CdpAccessToken();
    bnet::CdpAccessToken & operator=(bnet::CdpAccessToken &&);
    const char * GetToken() const;
private:
    bnet::_impl::FixedString<1800, 1, 1, bnet::_impl::StdAllocator<char> > m_content;  // 0x0
};

}  // namespace bnet
