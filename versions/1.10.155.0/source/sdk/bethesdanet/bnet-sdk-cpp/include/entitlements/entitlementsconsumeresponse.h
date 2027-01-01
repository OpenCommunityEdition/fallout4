#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/entitlements/entitlementstype.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"

namespace bnet { namespace _impl { template <class T> class StdAllocator; }}

namespace bnet {

namespace Entitlements {

class ConsumeResponse : public bnet::EntitlementsType::BaseMapping {
public:
    bool IsConsumed() const;
    const char * GetConsumptionDate() const;
    const char * GetConsumptionSource() const;
private:
    bool m_consumed;  // 0x728
    bnet::_impl::FixedString<33, 1, 1, bnet::_impl::StdAllocator<char> > m_consumptionDate;  // 0x730
    bnet::_impl::FixedString<40, 1, 1, bnet::_impl::StdAllocator<char> > m_consumptionSource;  // 0x778
};

}  // namespace Entitlements

}  // namespace bnet
