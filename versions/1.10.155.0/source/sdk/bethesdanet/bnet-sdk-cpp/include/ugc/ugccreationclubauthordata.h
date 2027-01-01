#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"
#include "sdk/sdkenums.h"

namespace bnet {

namespace Ugc {

class CreationClubAuthorData {
public:
    const char *GetFirstName() const;
    const char *GetLastName() const;
    const char *GetUsername() const;
    Country GetCountry() const;
private:
    _impl::FixedString<64> m_firstName;
    _impl::FixedString<64> m_lastName;
    _impl::FixedString<64> m_username;
    Country m_country;
};

}  // namespace Ugc

}  // namespace bnet
