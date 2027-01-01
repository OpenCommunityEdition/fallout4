#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedvector.h"
#include "sdk/sdkenums.h"

namespace bnet { template <class T> class ArrayView; }
namespace bnet { namespace EntitlementsType { class Category; class Entitlement; class Franchise; class Product; class Publisher; }}

namespace bnet {

namespace EntitlementsType {

class Data {
public:
    typedef int Id;
    bnet::EntitlementsType::Status GetStatus() const;
    int GetId() const;
    const char *GetName() const;
private:
    bnet::EntitlementsType::Status m_status;
    int m_id;
    _impl::FixedString<50, true, false> m_name;
};

class Publisher : public bnet::EntitlementsType::Data {
};

class Category : public bnet::EntitlementsType::Data {
};

class Product : public bnet::EntitlementsType::Data {
};

class Franchise : public bnet::EntitlementsType::Data {
};

class Platform : public bnet::EntitlementsType::Data {
};

class Entitlement : public bnet::EntitlementsType::Data {
public:
    const char *GetDescription() const;
    const bnet::EntitlementsType::Category &GetCategory() const;
    int GetCategoryId() const;
    const bnet::EntitlementsType::Publisher &GetPublisher() const;
    int GetPublisherId() const;
    const bnet::EntitlementsType::Product &GetProduct() const;
    int GetProductId() const;
    const bnet::EntitlementsType::Franchise &GetFranchise() const;
    int GetFranchiseId() const;
    const char *GetBusinessId() const;
    const char *GetInGameId() const;
    bnet::EntitlementsType::Status GetConsolidatedStatus() const;
    bool IsStackable() const;
    bool IsConsumable() const;
    bool IsExpired() const;
    bnet::ArrayView<int> GetPlatformIds() const;
    bnet::ArrayView<bnet::Platform> GetPlatformsOld() const;
protected:
    _impl::FixedString<200> m_description;
    bnet::EntitlementsType::Category m_category;
    bnet::EntitlementsType::Publisher m_publisher;
    bnet::EntitlementsType::Product m_product;
    bnet::EntitlementsType::Franchise m_franchise;
    _impl::FixedString<80> m_businessId;
    _impl::FixedString<256, false> m_ingameId;
    bnet::EntitlementsType::Status m_consolidatedStatus;
    bool m_stackable;
    bool m_consumable;
    bool m_expired;
    _impl::FixedVector<int, 8> m_platformIds;
    _impl::FixedVector<bnet::Platform, 8> m_platformsOld;
};

class BaseMapping {
public:
    typedef int Id;
    bnet::EntitlementsType::Status GetStatus() const;
    const bnet::EntitlementsType::Publisher &GetPublisher() const;
    const bnet::EntitlementsType::Entitlement &GetItem() const;
    const char *GetBUID() const;
    int GetMappingId() const;
    const char *GetCreationDate() const;
    const char *GetModifyDate() const;
    const char *GetAnnotation() const;
private:
    bnet::EntitlementsType::Status m_status;
    bnet::EntitlementsType::Publisher m_publisher;
    bnet::EntitlementsType::Entitlement m_item;
    _impl::FixedString<40> m_buid;
    int m_mappingId;
    _impl::FixedString<33> m_creationDate;
    _impl::FixedString<33> m_modifyDate;
    _impl::FixedString<256, false> m_annotation;
};

}  // namespace EntitlementsType

}  // namespace bnet
