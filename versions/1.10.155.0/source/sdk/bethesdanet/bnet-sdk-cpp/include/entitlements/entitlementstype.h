#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedvector.h"
#include "sdk/sdkenums.h"

namespace bnet { template <class T> class ArrayView; }
namespace bnet { namespace EntitlementsType { class Category; class Entitlement; class Franchise; class Product; class Publisher; }}
namespace bnet { namespace _impl { template <class T> class StdAllocator; }}

namespace bnet {

namespace EntitlementsType {

class Data {
public:
    typedef int Id;
    bnet::EntitlementsType::Status GetStatus() const;
    int GetId() const;
    const char * GetName() const;
private:
    bnet::EntitlementsType::Status m_status;  // 0x0
    int m_id;  // 0x4
    bnet::_impl::FixedString<50, 1, 0, bnet::_impl::StdAllocator<char> > m_name;  // 0x8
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
    const char * GetDescription() const;
    const bnet::EntitlementsType::Category & GetCategory() const;
    int GetCategoryId() const;
    const bnet::EntitlementsType::Publisher & GetPublisher() const;
    int GetPublisherId() const;
    const bnet::EntitlementsType::Product & GetProduct() const;
    int GetProductId() const;
    const bnet::EntitlementsType::Franchise & GetFranchise() const;
    int GetFranchiseId() const;
    const char * GetBusinessId() const;
    const char * GetInGameId() const;
    bnet::EntitlementsType::Status GetConsolidatedStatus() const;
    bool IsStackable() const;
    bool IsConsumable() const;
    bool IsExpired() const;
    bnet::ArrayView<int> GetPlatformIds() const;
    bnet::ArrayView<bnet::Platform> GetPlatformsOld() const;
protected:
    bnet::_impl::FixedString<200, 1, 1, bnet::_impl::StdAllocator<char> > m_description;  // 0x60
    bnet::EntitlementsType::Category m_category;  // 0x148
    bnet::EntitlementsType::Publisher m_publisher;  // 0x1a8
    bnet::EntitlementsType::Product m_product;  // 0x208
    bnet::EntitlementsType::Franchise m_franchise;  // 0x268
    bnet::_impl::FixedString<80, 1, 1, bnet::_impl::StdAllocator<char> > m_businessId;  // 0x2c8
    bnet::_impl::FixedString<256, 0, 1, bnet::_impl::StdAllocator<char> > m_ingameId;  // 0x338
    bnet::EntitlementsType::Status m_consolidatedStatus;  // 0x448
    bool m_stackable;  // 0x44c
    bool m_consumable;  // 0x44d
    bool m_expired;  // 0x44e
    bnet::_impl::FixedVector<int, 8, 1, bnet::_impl::StdAllocator<int> > m_platformIds;  // 0x450
    bnet::_impl::FixedVector<bnet::Platform, 8, 1, bnet::_impl::StdAllocator<bnet::Platform> > m_platformsOld;  // 0x490
};

class BaseMapping {
public:
    typedef int Id;
    bnet::EntitlementsType::Status GetStatus() const;
    const bnet::EntitlementsType::Publisher & GetPublisher() const;
    const bnet::EntitlementsType::Entitlement & GetItem() const;
    const char * GetBUID() const;
    int GetMappingId() const;
    const char * GetCreationDate() const;
    const char * GetModifyDate() const;
    const char * GetAnnotation() const;
private:
    bnet::EntitlementsType::Status m_status;  // 0x0
    bnet::EntitlementsType::Publisher m_publisher;  // 0x8
    bnet::EntitlementsType::Entitlement m_item;  // 0x68
    bnet::_impl::FixedString<40, 1, 1, bnet::_impl::StdAllocator<char> > m_buid;  // 0x538
    int m_mappingId;  // 0x580
    bnet::_impl::FixedString<33, 1, 1, bnet::_impl::StdAllocator<char> > m_creationDate;  // 0x588
    bnet::_impl::FixedString<33, 1, 1, bnet::_impl::StdAllocator<char> > m_modifyDate;  // 0x5d0
    bnet::_impl::FixedString<256, 0, 1, bnet::_impl::StdAllocator<char> > m_annotation;  // 0x618
};

}  // namespace EntitlementsType

}  // namespace bnet
