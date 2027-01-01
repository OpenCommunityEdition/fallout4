#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedvector.h"
#include "sdk/sdkenums.h"

namespace bnet { template <class T> class ArrayView; }
namespace bnet { namespace VCCS { class AssociatedMedia; class Price; }}
namespace bnet { namespace VCCS { namespace Catalog { class LocalizationData; }}}
namespace bnet { namespace VCCS { namespace Fulfillment { class Item; }}}
namespace bnet { namespace _impl { template <class T> class StdAllocator; }}

namespace bnet {

namespace VCCS {

namespace Catalog {

enum ItemId : unsigned int {
};

enum CatalogId : unsigned int {
};

class LocalizationData {
public:
    class FieldData {
    public:
        typedef bnet::_impl::FixedString<40, 1, 1, bnet::_impl::StdAllocator<char> > FieldKeyStringT;
        typedef bnet::_impl::FixedString<300, 1, 1, bnet::_impl::StdAllocator<char> > FieldValueStringT;
        const char * GetKey() const;
        const char * GetValue() const;
    private:
        bnet::_impl::FixedString<40, 1, 1, bnet::_impl::StdAllocator<char> > m_key;  // 0x0
        bnet::_impl::FixedString<300, 1, 1, bnet::_impl::StdAllocator<char> > m_value;  // 0x48
    };
    typedef bnet::_impl::FixedVector<bnet::VCCS::Catalog::LocalizationData::FieldData, 5, 1, bnet::_impl::StdAllocator<bnet::VCCS::Catalog::LocalizationData::FieldData> > FieldArrayT;
    bnet::ArrayView<bnet::VCCS::Catalog::LocalizationData::FieldData> GetFields() const;
private:
    bnet::_impl::FixedVector<bnet::VCCS::Catalog::LocalizationData::FieldData, 5, 1, bnet::_impl::StdAllocator<bnet::VCCS::Catalog::LocalizationData::FieldData> > m_fields;  // 0x0
};

class Item {
public:
    typedef bnet::VCCS::Catalog::ItemId Id;
    bnet::VCCS::Catalog::ItemId GetId() const;
    const char * GetExternalId() const;
    const char * GetName() const;
    const char * GetDescription() const;
    const char * GetSku() const;
    bool HasImage() const;
    const char * GetImageUrl() const;
    bool HasPrice() const;
    const bnet::VCCS::Price * GetPrice(const char *) const;
    const bnet::VCCS::Price * GetPrice(bnet::VCCS::Currency::Id) const;
    bnet::ArrayView<bnet::VCCS::Price> GetPrices() const;
    bnet::ArrayView<bnet::VCCS::Fulfillment::Item> GetFulfillments() const;
    bnet::ArrayView<bnet::VCCS::AssociatedMedia> GetMedia() const;
    const bnet::VCCS::Catalog::LocalizationData & GetLocalizationData() const;
private:
    bnet::VCCS::Catalog::ItemId m_id;  // 0x0
    bnet::_impl::FixedString<80, 1, 1, bnet::_impl::StdAllocator<char> > m_externalId;  // 0x8
    bnet::_impl::FixedString<50, 1, 1, bnet::_impl::StdAllocator<char> > m_name;  // 0x78
    bnet::_impl::FixedString<300, 1, 1, bnet::_impl::StdAllocator<char> > m_description;  // 0xd0
    bnet::_impl::FixedString<40, 1, 1, bnet::_impl::StdAllocator<char> > m_sku;  // 0x220
    bnet::_impl::FixedVector<bnet::VCCS::Price, 8, 1, bnet::_impl::StdAllocator<bnet::VCCS::Price> > m_prices;  // 0x268
    bnet::_impl::FixedString<200, 1, 1, bnet::_impl::StdAllocator<char> > m_imageUrl;  // 0x3b08
    bnet::_impl::FixedVector<bnet::VCCS::Fulfillment::Item, 1, 1, bnet::_impl::StdAllocator<bnet::VCCS::Fulfillment::Item> > m_fulfillments;  // 0x3bf0
    bnet::_impl::FixedVector<bnet::VCCS::AssociatedMedia, 1, 1, bnet::_impl::StdAllocator<bnet::VCCS::AssociatedMedia> > m_media;  // 0x3ea8
    bnet::VCCS::Catalog::LocalizationData m_localizationData;  // 0x43c0
};

}  // namespace Catalog

}  // namespace VCCS

}  // namespace bnet
