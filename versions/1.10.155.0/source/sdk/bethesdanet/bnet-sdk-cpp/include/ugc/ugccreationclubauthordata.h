#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"
#include "sdk/sdkenums.h"

namespace bnet { namespace _impl { template <class T> class StdAllocator; }}

namespace bnet {

namespace Ugc {

class CreationClubAuthorData {
public:
    const char * GetFirstName() const;
    const char * GetLastName() const;
    const char * GetUsername() const;
    bnet::Country GetCountry() const;
private:
    bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator<char> > m_firstName;  // 0x0
    bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator<char> > m_lastName;  // 0x60
    bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator<char> > m_username;  // 0xc0
    bnet::Country m_country;  // 0x120
};

}  // namespace Ugc

}  // namespace bnet
