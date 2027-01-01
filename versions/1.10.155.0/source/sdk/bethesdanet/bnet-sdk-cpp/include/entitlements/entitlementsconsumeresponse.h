#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/entitlements/entitlementstype.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"

namespace bnet {

namespace Entitlements {

class ConsumeResponse : public EntitlementsType::BaseMapping {
public:
    bool IsConsumed() const;
    const char *GetConsumptionDate() const;
    const char *GetConsumptionSource() const;
private:
    bool m_consumed;
    _impl::FixedString<33> m_consumptionDate;
    _impl::FixedString<40> m_consumptionSource;
};

}  // namespace Entitlements

}  // namespace bnet
