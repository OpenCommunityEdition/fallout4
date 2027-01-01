#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/entitlements/entitlementstype.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedvector.h"
#include "sdk/sdkenums.h"

namespace bnet { template <class T> class ArrayView; }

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
    int GetId() const { return m_entitlementId; }
    Entitlements::Item::ValidityState GetValidity() const;
    int GetMappingId() const;
    const char *GetInGameId() const;
    Entitlements::Item::ValidityState GetMappingValidity() const;
    const char *GetName() const { return m_entitlementName.c_str(); }
    const char *GetDescription() const { return m_description.c_str(); }
    const char *GetBusinessId() const;
    EntitlementsType::Status GetStatus() const { return m_status; }
    int GetFranchiseId() const;
    int GetProductId() const;
    int GetPublisherId() const;
    int GetCategoryId() const;
    const char *GetCreationDate() const;
    bool IsConsumable() const;
    bool IsStackable() const;
    bool IsConsumed() const;
    __int64 GetQuantity() const;
    const char *GetAuthorId() const;
    const char *GetAnnotation() const;
    ArrayView<int> GetPlatformIds() const;
    ArrayView<Platform> GetPlatformsOld() const;
private:
    int m_entitlementId;
    Entitlements::Item::ValidityState m_entitlementValidity;
    int m_mappingId;
    Entitlements::Item::ValidityState m_mappingValidity;
    _impl::FixedString<256, false> m_ingameId;
    _impl::FixedString<50> m_entitlementName;
    _impl::FixedString<200> m_description;
    _impl::FixedString<80> m_businessId;
    EntitlementsType::Status m_status;
    int m_franchiseId;
    int m_productId;
    int m_publisherId;
    int m_categoryId;
    _impl::FixedString<33> m_creationDate;
    bool m_consumable;
    bool m_stackable;
    bool m_isConsumed;
    __int64 m_quantity;
    _impl::FixedString<40> m_authorBuid;
    _impl::FixedString<256, false> m_annotation;
    _impl::FixedVector<int, 8> m_platformIds;
    _impl::FixedVector<Platform, 8> m_platformsOld;
};

class Mapping : public EntitlementsType::BaseMapping {
public:
    typedef __int64 ValueT;
    __int64 GetQuantity() const;
private:
    __int64 m_quantity;
};

}  // namespace Entitlements

}  // namespace bnet
