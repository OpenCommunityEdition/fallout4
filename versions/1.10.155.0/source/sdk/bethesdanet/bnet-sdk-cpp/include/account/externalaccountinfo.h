#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/optional.h"
#include "sdk/sdkenums.h"

namespace bnet { namespace _impl { template <class T> class StdAllocator; }}

namespace bnet {

class ExternalAccountInfo {
public:
    const char * GetUsername() const;
    const char * GetExternalId() const;
    const char * GetSecondaryId() const;
    const char * GetEmail() const;
    bnet::Optional<bnet::Country, 1> GetCountry() const;
private:
    bnet::_impl::FixedString<32, 1, 1, bnet::_impl::StdAllocator<char> > m_username;  // 0x0
    bnet::_impl::FixedString<32, 1, 1, bnet::_impl::StdAllocator<char> > m_externalId;  // 0x40
    bnet::_impl::FixedString<32, 1, 1, bnet::_impl::StdAllocator<char> > m_secondaryId;  // 0x80
    bnet::_impl::FixedString<32, 1, 1, bnet::_impl::StdAllocator<char> > m_email;  // 0xc0
    bnet::Optional<bnet::Country, 1> m_country;  // 0x100
};

}  // namespace bnet
