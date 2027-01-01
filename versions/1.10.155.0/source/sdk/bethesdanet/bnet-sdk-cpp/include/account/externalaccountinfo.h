#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/optional.h"
#include "sdk/sdkenums.h"

namespace bnet {

class ExternalAccountInfo {
public:
    const char *GetUsername() const;
    const char *GetExternalId() const;
    const char *GetSecondaryId() const;
    const char *GetEmail() const { return m_email.c_str(); }
    Optional<Country, 1> GetCountry() const { return m_country; }
private:
    _impl::FixedString<32> m_username;
    _impl::FixedString<32> m_externalId;
    _impl::FixedString<32> m_secondaryId;
    _impl::FixedString<32> m_email;
    Optional<Country, 1> m_country;
};

}  // namespace bnet
