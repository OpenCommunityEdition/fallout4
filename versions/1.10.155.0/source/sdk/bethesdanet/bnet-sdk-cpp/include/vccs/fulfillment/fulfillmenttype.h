#pragma once
#include <type_traits>
#include <xtr1common>
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/optional.h"
#include "sdk/sdkenums.h"

namespace bnet { namespace VCCS { namespace Currency { class Info; }}}
namespace bnet { namespace VCCS { namespace Fulfillment { class Details; class Entitlement; }}}
namespace bnet { namespace _impl { template <class T> class StdAllocator; }}

namespace bnet {

namespace VCCS {

namespace Fulfillment {

class Entitlement {
public:
    bnet::VCCS::Fulfillment::EntitlementId GetId() const;
    const char * GetName() const;
    bnet::EntitlementsType::Status GetStatus() const;
    const char * GetBusinessId() const;
    const char * GetInGameId() const;
    const char * GetCategoryName() const;
    bool IsStackable() const;
    bool IsConsumable() const;
private:
    bnet::VCCS::Fulfillment::EntitlementId m_id;  // 0x0
    bnet::_impl::FixedString<50, 1, 1, bnet::_impl::StdAllocator<char> > m_name;  // 0x8
    bnet::EntitlementsType::Status m_status;  // 0x60
    bnet::_impl::FixedString<80, 1, 1, bnet::_impl::StdAllocator<char> > m_businessId;  // 0x68
    bnet::_impl::FixedString<256, 0, 1, bnet::_impl::StdAllocator<char> > m_ingameId;  // 0xd8
    bnet::_impl::FixedString<40, 1, 1, bnet::_impl::StdAllocator<char> > m_categoryName;  // 0x1e8
    bool m_consumable;  // 0x230
    bool m_stackable;  // 0x231
};

enum DetailsType {
    Entitlement,
    Currency,
};

class Details {
public:
    Details(bnet::VCCS::Fulfillment::Details &&);
    Details(const bnet::VCCS::Fulfillment::Details &);
    Details();
    bnet::VCCS::Fulfillment::Details & operator=(bnet::VCCS::Fulfillment::Details &&);
    bnet::VCCS::Fulfillment::Details & operator=(const bnet::VCCS::Fulfillment::Details &);
    ~Details();
    bnet::VCCS::Fulfillment::DetailsType GetType() const;
    const bnet::VCCS::Fulfillment::Entitlement & GetEntitlement() const;
    const bnet::VCCS::Currency::Info & GetCurrency() const;
private:
    void Destroy();
    static const int InvalidType;
    std::aligned_union<568, bnet::VCCS::Fulfillment::Entitlement, bnet::VCCS::Currency::Info, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::type m_data;  // 0x0
    int m_type;  // 0x238
};

class Item {
public:
    typedef bnet::VCCS::Fulfillment::DetailsType Type;
    bnet::VCCS::Fulfillment::Id GetId() const;
    const char * GetDeliverableId() const;
    bool IsRepeatable() const;
    const bnet::VCCS::Fulfillment::Details & GetDetails() const;
    bnet::VCCS::Fulfillment::DetailsType GetType() const;
    __int64 GetQuantity() const;
    bnet::Optional<unsigned __int64, 1> GetDisplayPriority() const;
private:
    bnet::VCCS::Fulfillment::Id m_id;  // 0x0
    bnet::_impl::FixedString<16, 1, 0, bnet::_impl::StdAllocator<char> > m_deliverableId;  // 0x8
    bnet::VCCS::Fulfillment::Details m_details;  // 0x38
    __int64 m_quantity;  // 0x278
    bool m_repeatable;  // 0x280
    bnet::Optional<unsigned __int64, 1> m_displayPriority;  // 0x288
};

}  // namespace Fulfillment

}  // namespace VCCS

}  // namespace bnet
