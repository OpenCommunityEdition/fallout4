#pragma once
#include <type_traits>
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/optional.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/vccs/vccstype.h"
#include "sdk/sdkenums.h"

namespace bnet { namespace VCCS { namespace Currency { class Info; }}}
namespace bnet { namespace VCCS { namespace Fulfillment { class Details; class Entitlement; }}}

namespace bnet {

namespace VCCS {

namespace Fulfillment {

class Entitlement {
public:
    VCCS::Fulfillment::EntitlementId GetId() const;
    const char *GetName() const;
    EntitlementsType::Status GetStatus() const;
    const char *GetBusinessId() const;
    const char *GetInGameId() const;
    const char *GetCategoryName() const;
    bool IsStackable() const;
    bool IsConsumable() const;
private:
    VCCS::Fulfillment::EntitlementId m_id;
    _impl::FixedString<50> m_name;
    EntitlementsType::Status m_status;
    _impl::FixedString<80> m_businessId;
    _impl::FixedString<256, false> m_ingameId;
    _impl::FixedString<40> m_categoryName;
    bool m_consumable;
    bool m_stackable;
};

enum class DetailsType {
    Entitlement,
    Currency,
};

class Details {
public:
    Details(VCCS::Fulfillment::Details &&);
    Details(const VCCS::Fulfillment::Details &);
    Details();
    VCCS::Fulfillment::Details &operator=(VCCS::Fulfillment::Details &&);
    VCCS::Fulfillment::Details &operator=(const VCCS::Fulfillment::Details &);
    ~Details();
    VCCS::Fulfillment::DetailsType GetType() const { return static_cast<DetailsType>(m_type); }
    const VCCS::Fulfillment::Entitlement &GetEntitlement() const;
    const VCCS::Currency::Info &GetCurrency() const;
private:
    void Destroy();
    static const int InvalidType;
    std::aligned_union<sizeof(Fulfillment::Entitlement), Fulfillment::Entitlement, Currency::Info>::type m_data;
    int m_type;
};

class Item {
public:
    typedef VCCS::Fulfillment::DetailsType Type;
    VCCS::Fulfillment::Id GetId() const;
    const char *GetDeliverableId() const { return m_deliverableId.c_str(); }
    bool IsRepeatable() const;
    const VCCS::Fulfillment::Details &GetDetails() const;
    VCCS::Fulfillment::DetailsType GetType() const { return m_details.GetType(); }
    __int64 GetQuantity() const;
    Optional<unsigned __int64, 1> GetDisplayPriority() const;
private:
    VCCS::Fulfillment::Id m_id;
    _impl::FixedString<16, true, false> m_deliverableId;
    VCCS::Fulfillment::Details m_details;
    __int64 m_quantity;
    bool m_repeatable;
    Optional<unsigned __int64, 1> m_displayPriority;
};

}  // namespace Fulfillment

}  // namespace VCCS

}  // namespace bnet
