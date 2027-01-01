#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"

namespace bnet { namespace _impl { template <class T> class StdAllocator; }}

namespace bnet {

class ExternalIdAccountInfo {
public:
    const char * GetAccountId() const;
    const char * GetExternalId() const;
private:
    bnet::_impl::FixedString<40, 1, 1, bnet::_impl::StdAllocator<char> > m_accountId;  // 0x0
    bnet::_impl::FixedString<64, 1, 0, bnet::_impl::StdAllocator<char> > m_externalId;  // 0x48
};

}  // namespace bnet
