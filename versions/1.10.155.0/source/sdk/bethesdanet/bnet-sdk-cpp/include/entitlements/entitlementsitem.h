#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/entitlements/entitlementstype.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedvector.h"
#include "sdk/sdkenums.h"

namespace bnet { template <class T> class ArrayView; }
namespace bnet { namespace _impl { template <class T> class StdAllocator; }}

namespace bnet {

namespace Entitlements {

class Item {
public:
    enum ValidityState {
        NotYetValid = 1,
        Valid,
        Expired,
    };
    typedef int Id;
    typedef __int64 ValueT;
    int GetId() const;
    bnet::Entitlements::Item::ValidityState GetValidity() const;
    int GetMappingId() const;
    const char * GetInGameId() const;
    bnet::Entitlements::Item::ValidityState GetMappingValidity() const;
    const char * GetName() const;
    const char * GetDescription() const;
    const char * GetBusinessId() const;
    bnet::EntitlementsType::Status GetStatus() const;
    int GetFranchiseId() const;
    int GetProductId() const;
    int GetPublisherId() const;
    int GetCategoryId() const;
    const char * GetCreationDate() const;
    bool IsConsumable() const;
    bool IsStackable() const;
    bool IsConsumed() const;
    __int64 GetQuantity() const;
    const char * GetAuthorId() const;
    const char * GetAnnotation() const;
    bnet::ArrayView<int> GetPlatformIds() const;
    bnet::ArrayView<bnet::Platform> GetPlatformsOld() const;
private:
    int m_entitlementId;  // 0x0
    bnet::Entitlements::Item::ValidityState m_entitlementValidity;  // 0x4
    int m_mappingId;  // 0x8
    bnet::Entitlements::Item::ValidityState m_mappingValidity;  // 0xc
    bnet::_impl::FixedString<256, 0, 1, bnet::_impl::StdAllocator<char> > m_ingameId;  // 0x10
    bnet::_impl::FixedString<50, 1, 1, bnet::_impl::StdAllocator<char> > m_entitlementName;  // 0x120
    bnet::_impl::FixedString<200, 1, 1, bnet::_impl::StdAllocator<char> > m_description;  // 0x178
    bnet::_impl::FixedString<80, 1, 1, bnet::_impl::StdAllocator<char> > m_businessId;  // 0x260
    bnet::EntitlementsType::Status m_status;  // 0x2d0
    int m_franchiseId;  // 0x2d4
    int m_productId;  // 0x2d8
    int m_publisherId;  // 0x2dc
    int m_categoryId;  // 0x2e0
    bnet::_impl::FixedString<33, 1, 1, bnet::_impl::StdAllocator<char> > m_creationDate;  // 0x2e8
    bool m_consumable;  // 0x330
    bool m_stackable;  // 0x331
    bool m_isConsumed;  // 0x332
    __int64 m_quantity;  // 0x338
    bnet::_impl::FixedString<40, 1, 1, bnet::_impl::StdAllocator<char> > m_authorBuid;  // 0x340
    bnet::_impl::FixedString<256, 0, 1, bnet::_impl::StdAllocator<char> > m_annotation;  // 0x388
    bnet::_impl::FixedVector<int, 8, 1, bnet::_impl::StdAllocator<int> > m_platformIds;  // 0x498
    bnet::_impl::FixedVector<bnet::Platform, 8, 1, bnet::_impl::StdAllocator<bnet::Platform> > m_platformsOld;  // 0x4d8
};

class Mapping : public bnet::EntitlementsType::BaseMapping {
public:
    typedef __int64 ValueT;
    __int64 GetQuantity() const;
private:
    __int64 m_quantity;  // 0x728
};

}  // namespace Entitlements

}  // namespace bnet
