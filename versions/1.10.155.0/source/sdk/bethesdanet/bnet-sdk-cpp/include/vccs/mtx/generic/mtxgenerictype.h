#pragma once
#include <chrono>
#include <ratio>
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedvector.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/language.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/optional.h"
#include "sdk/sdkenums.h"

namespace bnet { template <class T> class ArrayView; }
namespace bnet { namespace VCCS { namespace MTX { namespace Generic { class Countdown; class CurrencyAmount; class LocalizedDescription; class LocalizedWebResource; class OfferPrice; class PriceDefinition; class StoreItem; class Subscription; }}}}
namespace bnet { namespace _impl { template <class T> class StdAllocator; }}

namespace bnet {

namespace VCCS {

namespace MTX {

namespace Generic {

class LocalizedDescription {
public:
    bnet::Language GetLanguage() const;
    const char * GetName() const;
    const char * GetShortDescription() const;
    const char * GetLongDescription() const;
    const char * GetLanguageCode() const;
private:
    bnet::Language m_language;  // 0x0
    bnet::_impl::FixedString<32, 1, 1, bnet::_impl::StdAllocator<char> > m_name;  // 0x8
    bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator<char> > m_short;  // 0x48
    bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator<char> > m_long;  // 0xa8
    bnet::_impl::FixedString<10, 1, 1, bnet::_impl::StdAllocator<char> > m_languageCode;  // 0x108
};

enum CurrencyType {
    Real,
    Virtual,
    Coupon,
};

class CurrencyAmount {
public:
    enum Count : unsigned __int64 {
    };
    typedef bnet::VCCS::MTX::Generic::CurrencyType Type;
    typedef bnet::_impl::FixedString<40, 1, 1, bnet::_impl::StdAllocator<char> > AmountStringT;
    bnet::VCCS::MTX::Generic::CurrencyType GetType() const;
    bnet::VCCS::MTX::Generic::CurrencyAmount::Count GetCount() const;
    const char * GetAmountString() const;
    const char * GetSymbol() const;
    const char * GetISOCode() const;
private:
    bnet::VCCS::MTX::Generic::CurrencyType m_type;  // 0x0
    unsigned __int64 m_amount;  // 0x8
    bnet::_impl::FixedString<40, 1, 1, bnet::_impl::StdAllocator<char> > m_amountString;  // 0x10
    bnet::_impl::FixedString<8, 1, 1, bnet::_impl::StdAllocator<char> > m_symbol;  // 0x58
    bnet::_impl::FixedString<8, 1, 1, bnet::_impl::StdAllocator<char> > m_ISOCode;  // 0x80
};

enum ResourceArchetype {
    Image,
    Video,
    Unknown,
};

class LocalizedWebResource {
public:
    typedef bnet::VCCS::MTX::Generic::ResourceArchetype Archetype;
    const char * GetId() const;
    const char * GetLabel() const;
    bnet::VCCS::MTX::Generic::ResourceArchetype GetArchetype() const;
    const char * GetURI() const;
    bnet::Optional<bnet::Language, 1> GetLocale() const;
    const char * GetLocaleCode() const;
    bnet::ArrayView<bnet::VCCS::MTX::Generic::LocalizedDescription> GetDescriptions() const;
private:
    bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator<char> > m_id;  // 0x0
    bnet::_impl::FixedString<16, 1, 1, bnet::_impl::StdAllocator<char> > m_label;  // 0x60
    bnet::VCCS::MTX::Generic::ResourceArchetype m_archetype;  // 0x90
    bnet::_impl::FixedString<128, 1, 0, bnet::_impl::StdAllocator<char> > m_uri;  // 0x98
    bnet::Optional<bnet::Language, 1> m_locale;  // 0x138
    bnet::_impl::FixedVector<bnet::VCCS::MTX::Generic::LocalizedDescription, 1, 1, bnet::_impl::StdAllocator<bnet::VCCS::MTX::Generic::LocalizedDescription> > m_descriptions;  // 0x140
    bnet::_impl::FixedString<10, 1, 1, bnet::_impl::StdAllocator<char> > m_localeCode;  // 0x298
};

class StoreItem {
public:
    enum Quantity : unsigned int {
    };
    const char * GetId() const;
    bnet::ArrayView<bnet::VCCS::MTX::Generic::LocalizedDescription> GetDescriptions() const;
    bnet::ArrayView<bnet::VCCS::MTX::Generic::LocalizedWebResource> GetImages() const;
    bnet::ArrayView<bnet::VCCS::MTX::Generic::LocalizedWebResource> GetVideos() const;
    bool HasMonetaryValue() const;
    const bnet::VCCS::MTX::Generic::CurrencyAmount & GetMonetaryValue() const;
    bnet::Optional<bnet::VCCS::MTX::Generic::StoreItem::Quantity, 1> GetQuantity() const;
private:
    bnet::_impl::FixedString<32, 1, 1, bnet::_impl::StdAllocator<char> > m_itemId;  // 0x0
    bnet::_impl::FixedVector<bnet::VCCS::MTX::Generic::LocalizedDescription, 1, 1, bnet::_impl::StdAllocator<bnet::VCCS::MTX::Generic::LocalizedDescription> > m_descriptions;  // 0x40
    bnet::_impl::FixedVector<bnet::VCCS::MTX::Generic::LocalizedWebResource, 1, 1, bnet::_impl::StdAllocator<bnet::VCCS::MTX::Generic::LocalizedWebResource> > m_images;  // 0x198
    bnet::_impl::FixedVector<bnet::VCCS::MTX::Generic::LocalizedWebResource, 1, 1, bnet::_impl::StdAllocator<bnet::VCCS::MTX::Generic::LocalizedWebResource> > m_videos;  // 0x480
    bnet::Optional<bnet::VCCS::MTX::Generic::CurrencyAmount, 1> m_monetaryValue;  // 0x768
    bnet::Optional<bnet::VCCS::MTX::Generic::StoreItem::Quantity, 1> m_quantity;  // 0x818
};

class PriceDefinition {
public:
    const bnet::VCCS::MTX::Generic::CurrencyAmount & GetCurrentPrice() const;
    const bnet::VCCS::MTX::Generic::CurrencyAmount & GetOriginalPrice() const;
private:
    bnet::VCCS::MTX::Generic::CurrencyAmount m_price;  // 0x0
    bnet::VCCS::MTX::Generic::CurrencyAmount m_priceOriginal;  // 0xa8
};

class OfferPrice {
public:
    typedef bnet::_impl::FixedString<32, 1, 1, bnet::_impl::StdAllocator<char> > PaymentFormStringT;
    const char * GetId() const;
    const bnet::VCCS::MTX::Generic::PriceDefinition & GetPrice() const;
    bnet::ArrayView<bnet::VCCS::MTX::Generic::PriceDefinition> GetAdditionalPrices() const;
    bnet::ArrayView<bnet::_impl::FixedString<32, 1, 1, bnet::_impl::StdAllocator<char> > > GetPaymentForms() const;
private:
    bnet::VCCS::MTX::Generic::PriceDefinition m_price;  // 0x0
    bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator<char> > m_id;  // 0x150
    bnet::_impl::FixedVector<bnet::VCCS::MTX::Generic::PriceDefinition, 1, 1, bnet::_impl::StdAllocator<bnet::VCCS::MTX::Generic::PriceDefinition> > m_additionalPrices;  // 0x1b0
    bnet::_impl::FixedVector<bnet::_impl::FixedString<32, 1, 1, bnet::_impl::StdAllocator<char> >, 1, 1, bnet::_impl::StdAllocator<bnet::_impl::FixedString<32, 1, 1, bnet::_impl::StdAllocator<char> > > > m_paymentForms;  // 0x320
};

class Subscription {
public:
    enum Duration : unsigned __int64 {
    };
    const char * GetId() const;
    bnet::Optional<bnet::VCCS::MTX::Generic::Subscription::Duration, 1> GetDuration() const;
    bnet::Optional<bnet::VCCS::MTX::Generic::Subscription::Duration, 1> GetTrialDuration() const;
    bnet::Optional<bnet::VCCS::MTX::Generic::Subscription::Duration, 1> GetBillingInterval() const;
    bool IsRecurring() const;
    bool IsPrepaid() const;
private:
    bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator<char> > m_subscriptionId;  // 0x0
    bnet::Optional<bnet::VCCS::MTX::Generic::Subscription::Duration, 1> m_duration;  // 0x60
    bnet::Optional<bnet::VCCS::MTX::Generic::Subscription::Duration, 1> m_trialDuration;  // 0x70
    bnet::Optional<bnet::VCCS::MTX::Generic::Subscription::Duration, 1> m_billingInterval;  // 0x80
    bnet::Optional<bool, 1> m_recurring;  // 0x90
};

class Countdown {
public:
    std::chrono::time_point<std::chrono::system_clock, std::chrono::duration<__int64, std::ratio<1, 1000> > > GetStartDate();
    std::chrono::time_point<std::chrono::system_clock, std::chrono::duration<__int64, std::ratio<1, 1000> > > GetEndDate();
private:
    std::chrono::time_point<std::chrono::system_clock, std::chrono::duration<__int64, std::ratio<1, 1000> > > m_startDate;  // 0x0
    std::chrono::time_point<std::chrono::system_clock, std::chrono::duration<__int64, std::ratio<1, 1000> > > m_endDate;  // 0x8
};

class StoreOffer {
public:
    typedef bnet::_impl::FixedString<16, 1, 1, bnet::_impl::StdAllocator<char> > TagStringT;
    const char * GetId() const;
    bnet::ArrayView<bnet::VCCS::MTX::Generic::LocalizedDescription> GetDescriptions() const;
    std::chrono::time_point<std::chrono::system_clock, std::chrono::duration<__int64, std::ratio<1, 1000> > > GetStartDate() const;
    bnet::Optional<std::chrono::time_point<std::chrono::system_clock, std::chrono::duration<__int64, std::ratio<1, 1000> > >, 1> GetDeliveryDate() const;
    bnet::Optional<std::chrono::time_point<std::chrono::system_clock, std::chrono::duration<__int64, std::ratio<1, 1000> > >, 1> GetEndDate() const;
    bnet::ArrayView<bnet::VCCS::MTX::Generic::OfferPrice> GetPrices() const;
    bnet::ArrayView<bnet::VCCS::MTX::Generic::LocalizedWebResource> GetImages() const;
    bnet::ArrayView<bnet::VCCS::MTX::Generic::LocalizedWebResource> GetVideos() const;
    bnet::ArrayView<bnet::VCCS::MTX::Generic::StoreItem> GetItems() const;
    bool HasSubscription() const;
    const bnet::VCCS::MTX::Generic::Subscription & GetSubscription() const;
    bnet::ArrayView<bnet::_impl::FixedString<16, 1, 1, bnet::_impl::StdAllocator<char> > > GetTags() const;
    bool HasCountdown() const;
    const bnet::VCCS::MTX::Generic::Countdown & GetCountdown() const;
    bnet::Optional<bnet::VCCS::MTX::Generic::GiftableStatus, 1> GetGiftable() const;
private:
    bnet::_impl::FixedString<32, 1, 1, bnet::_impl::StdAllocator<char> > m_offerId;  // 0x0
    bnet::_impl::FixedVector<bnet::VCCS::MTX::Generic::LocalizedDescription, 1, 1, bnet::_impl::StdAllocator<bnet::VCCS::MTX::Generic::LocalizedDescription> > m_descriptions;  // 0x40
    std::chrono::time_point<std::chrono::system_clock, std::chrono::duration<__int64, std::ratio<1, 1000> > > m_startDate;  // 0x198
    bnet::Optional<std::chrono::time_point<std::chrono::system_clock, std::chrono::duration<__int64, std::ratio<1, 1000> > >, 1> m_deliveryDate;  // 0x1a0
    bnet::Optional<std::chrono::time_point<std::chrono::system_clock, std::chrono::duration<__int64, std::ratio<1, 1000> > >, 1> m_endDate;  // 0x1b0
    bnet::_impl::FixedVector<bnet::VCCS::MTX::Generic::OfferPrice, 1, 1, bnet::_impl::StdAllocator<bnet::VCCS::MTX::Generic::OfferPrice> > m_prices;  // 0x1c0
    bnet::_impl::FixedVector<bnet::VCCS::MTX::Generic::LocalizedWebResource, 1, 1, bnet::_impl::StdAllocator<bnet::VCCS::MTX::Generic::LocalizedWebResource> > m_images;  // 0x560
    bnet::_impl::FixedVector<bnet::VCCS::MTX::Generic::LocalizedWebResource, 1, 1, bnet::_impl::StdAllocator<bnet::VCCS::MTX::Generic::LocalizedWebResource> > m_videos;  // 0x848
    bnet::_impl::FixedVector<bnet::VCCS::MTX::Generic::StoreItem, 1, 1, bnet::_impl::StdAllocator<bnet::VCCS::MTX::Generic::StoreItem> > m_offerItems;  // 0xb30
    bnet::Optional<bnet::VCCS::MTX::Generic::Subscription, 1> m_subscription;  // 0x1370
    bnet::_impl::FixedVector<bnet::_impl::FixedString<16, 1, 1, bnet::_impl::StdAllocator<char> >, 2, 1, bnet::_impl::StdAllocator<bnet::_impl::FixedString<16, 1, 1, bnet::_impl::StdAllocator<char> > > > m_tags;  // 0x1410
    bnet::Optional<bnet::VCCS::MTX::Generic::Countdown, 1> m_countdown;  // 0x1490
    bnet::Optional<bnet::VCCS::MTX::Generic::GiftableStatus, 1> m_giftable;  // 0x14a8
};

}  // namespace Generic

}  // namespace MTX

}  // namespace VCCS

}  // namespace bnet
