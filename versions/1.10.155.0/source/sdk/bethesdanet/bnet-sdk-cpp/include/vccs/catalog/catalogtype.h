#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/arrayview.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedvector.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/vccs/fulfillment/fulfillmenttype.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/vccs/vccstype.h"
#include "sdk/sdkenums.h"

namespace bnet { template <class T> class ArrayView; }
namespace bnet { namespace VCCS { class AssociatedMedia; class Price; }}
namespace bnet { namespace VCCS { namespace Catalog { class LocalizationData; }}}
namespace bnet { namespace VCCS { namespace Fulfillment { class Item; }}}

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
        typedef _impl::FixedString<40> FieldKeyStringT;
        typedef _impl::FixedString<300> FieldValueStringT;
        const char *GetKey() const;
        const char *GetValue() const;
    private:
        _impl::FixedString<40> m_key;
        _impl::FixedString<300> m_value;
    };
    typedef _impl::FixedVector<VCCS::Catalog::LocalizationData::FieldData, 5> FieldArrayT;
    ArrayView<VCCS::Catalog::LocalizationData::FieldData> GetFields() const;
private:
    _impl::FixedVector<VCCS::Catalog::LocalizationData::FieldData, 5> m_fields;
};

class Item {
public:
    typedef VCCS::Catalog::ItemId Id;
    VCCS::Catalog::ItemId GetId() const;
    const char *GetExternalId() const;
    const char *GetName() const;
    const char *GetDescription() const;
    const char *GetSku() const;
    bool HasImage() const;
    const char *GetImageUrl() const;
    bool HasPrice() const;
    const VCCS::Price *GetPrice(const char *) const;
    const VCCS::Price *GetPrice(VCCS::Currency::Id) const;
    ArrayView<VCCS::Price> GetPrices() const;
    ArrayView<VCCS::Fulfillment::Item> GetFulfillments() const { return MakeView(m_fulfillments); }
    ArrayView<VCCS::AssociatedMedia> GetMedia() const;
    const VCCS::Catalog::LocalizationData &GetLocalizationData() const;
private:
    VCCS::Catalog::ItemId m_id;
    _impl::FixedString<80> m_externalId;
    _impl::FixedString<50> m_name;
    _impl::FixedString<300> m_description;
    _impl::FixedString<40> m_sku;
    _impl::FixedVector<VCCS::Price, 8> m_prices;
    _impl::FixedString<200> m_imageUrl;
    _impl::FixedVector<VCCS::Fulfillment::Item, 1> m_fulfillments;
    _impl::FixedVector<VCCS::AssociatedMedia, 1> m_media;
    VCCS::Catalog::LocalizationData m_localizationData;
};

}  // namespace Catalog

}  // namespace VCCS

}  // namespace bnet
