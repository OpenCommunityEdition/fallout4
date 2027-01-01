#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"

namespace bnet { namespace _impl { template <class T> class StdAllocator; }}

namespace bnet {

class SessionExternalAccountInfo {
public:
    SessionExternalAccountInfo(bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator<char> >, bnet::_impl::FixedString<32, 1, 1, bnet::_impl::StdAllocator<char> >, bnet::_impl::FixedString<40, 1, 1, bnet::_impl::StdAllocator<char> >, bnet::_impl::FixedString<40, 1, 1, bnet::_impl::StdAllocator<char> >);
    SessionExternalAccountInfo();
    const char * GetUsername() const;
    const char * GetPlatform() const;
    const char * GetAccountId() const;
    const char * GetSecondaryAccountId() const;
private:
    bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator<char> > m_externalUserName;  // 0x0
    bnet::_impl::FixedString<32, 1, 1, bnet::_impl::StdAllocator<char> > m_externalPlatform;  // 0x60
    bnet::_impl::FixedString<40, 1, 1, bnet::_impl::StdAllocator<char> > m_externalAccountId;  // 0xa0
    bnet::_impl::FixedString<40, 1, 1, bnet::_impl::StdAllocator<char> > m_externalSecondaryAccountId;  // 0xe8
};

}  // namespace bnet
