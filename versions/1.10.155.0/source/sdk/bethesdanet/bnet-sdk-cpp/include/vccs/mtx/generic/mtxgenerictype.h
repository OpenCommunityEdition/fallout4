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

namespace bnet {

namespace VCCS {

namespace MTX {

namespace Generic {

class LocalizedDescription {
public:
    Language GetLanguage() const;
    const char *GetName() const;
    const char *GetShortDescription() const;
    const char *GetLongDescription() const;
    const char *GetLanguageCode() const;
private:
    Language m_language;
    _impl::FixedString<32> m_name;
    _impl::FixedString<64> m_short;
    _impl::FixedString<64> m_long;
    _impl::FixedString<10> m_languageCode;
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
    typedef VCCS::MTX::Generic::CurrencyType Type;
    typedef _impl::FixedString<40> AmountStringT;
    VCCS::MTX::Generic::CurrencyType GetType() const;
    VCCS::MTX::Generic::CurrencyAmount::Count GetCount() const;
    const char *GetAmountString() const;
    const char *GetSymbol() const;
    const char *GetISOCode() const;
private:
    VCCS::MTX::Generic::CurrencyType m_type;
    unsigned __int64 m_amount;
    _impl::FixedString<40> m_amountString;
    _impl::FixedString<8> m_symbol;
    _impl::FixedString<8> m_ISOCode;
};

enum ResourceArchetype {
    Image,
    Video,
    Unknown,
};

class LocalizedWebResource {
public:
    typedef VCCS::MTX::Generic::ResourceArchetype Archetype;
    const char *GetId() const;
    const char *GetLabel() const;
    VCCS::MTX::Generic::ResourceArchetype GetArchetype() const;
    const char *GetURI() const;
    Optional<Language, 1> GetLocale() const;
    const char *GetLocaleCode() const;
    ArrayView<VCCS::MTX::Generic::LocalizedDescription> GetDescriptions() const;
private:
    _impl::FixedString<64> m_id;
    _impl::FixedString<16> m_label;
    VCCS::MTX::Generic::ResourceArchetype m_archetype;
    _impl::FixedString<128, true, false> m_uri;
    Optional<Language, 1> m_locale;
    _impl::FixedVector<VCCS::MTX::Generic::LocalizedDescription, 1> m_descriptions;
    _impl::FixedString<10> m_localeCode;
};

class StoreItem {
public:
    enum Quantity : unsigned int {
    };
    const char *GetId() const;
    ArrayView<VCCS::MTX::Generic::LocalizedDescription> GetDescriptions() const;
    ArrayView<VCCS::MTX::Generic::LocalizedWebResource> GetImages() const;
    ArrayView<VCCS::MTX::Generic::LocalizedWebResource> GetVideos() const;
    bool HasMonetaryValue() const;
    const VCCS::MTX::Generic::CurrencyAmount &GetMonetaryValue() const;
    Optional<VCCS::MTX::Generic::StoreItem::Quantity, 1> GetQuantity() const;
private:
    _impl::FixedString<32> m_itemId;
    _impl::FixedVector<VCCS::MTX::Generic::LocalizedDescription, 1> m_descriptions;
    _impl::FixedVector<VCCS::MTX::Generic::LocalizedWebResource, 1> m_images;
    _impl::FixedVector<VCCS::MTX::Generic::LocalizedWebResource, 1> m_videos;
    Optional<VCCS::MTX::Generic::CurrencyAmount, 1> m_monetaryValue;
    Optional<VCCS::MTX::Generic::StoreItem::Quantity, 1> m_quantity;
};

class PriceDefinition {
public:
    const VCCS::MTX::Generic::CurrencyAmount &GetCurrentPrice() const;
    const VCCS::MTX::Generic::CurrencyAmount &GetOriginalPrice() const;
private:
    VCCS::MTX::Generic::CurrencyAmount m_price;
    VCCS::MTX::Generic::CurrencyAmount m_priceOriginal;
};

class OfferPrice {
public:
    typedef _impl::FixedString<32> PaymentFormStringT;
    const char *GetId() const;
    const VCCS::MTX::Generic::PriceDefinition &GetPrice() const;
    ArrayView<VCCS::MTX::Generic::PriceDefinition> GetAdditionalPrices() const;
    ArrayView<_impl::FixedString<32> > GetPaymentForms() const;
private:
    VCCS::MTX::Generic::PriceDefinition m_price;
    _impl::FixedString<64> m_id;
    _impl::FixedVector<VCCS::MTX::Generic::PriceDefinition, 1> m_additionalPrices;
    _impl::FixedVector<_impl::FixedString<32>, 1> m_paymentForms;
};

class Subscription {
public:
    enum Duration : unsigned __int64 {
    };
    const char *GetId() const;
    Optional<VCCS::MTX::Generic::Subscription::Duration, 1> GetDuration() const;
    Optional<VCCS::MTX::Generic::Subscription::Duration, 1> GetTrialDuration() const;
    Optional<VCCS::MTX::Generic::Subscription::Duration, 1> GetBillingInterval() const;
    bool IsRecurring() const;
    bool IsPrepaid() const;
private:
    _impl::FixedString<64> m_subscriptionId;
    Optional<VCCS::MTX::Generic::Subscription::Duration, 1> m_duration;
    Optional<VCCS::MTX::Generic::Subscription::Duration, 1> m_trialDuration;
    Optional<VCCS::MTX::Generic::Subscription::Duration, 1> m_billingInterval;
    Optional<bool, 1> m_recurring;
};

class Countdown {
public:
    std::chrono::time_point<std::chrono::system_clock, std::chrono::duration<__int64, std::ratio<1, 1000> > > GetStartDate();
    std::chrono::time_point<std::chrono::system_clock, std::chrono::duration<__int64, std::ratio<1, 1000> > > GetEndDate();
private:
    std::chrono::time_point<std::chrono::system_clock, std::chrono::duration<__int64, std::ratio<1, 1000> > > m_startDate;
    std::chrono::time_point<std::chrono::system_clock, std::chrono::duration<__int64, std::ratio<1, 1000> > > m_endDate;
};

class StoreOffer {
public:
    typedef _impl::FixedString<16> TagStringT;
    const char *GetId() const;
    ArrayView<VCCS::MTX::Generic::LocalizedDescription> GetDescriptions() const;
    std::chrono::time_point<std::chrono::system_clock, std::chrono::duration<__int64, std::ratio<1, 1000> > > GetStartDate() const;
    Optional<std::chrono::time_point<std::chrono::system_clock, std::chrono::duration<__int64, std::ratio<1, 1000> > >, 1> GetDeliveryDate() const;
    Optional<std::chrono::time_point<std::chrono::system_clock, std::chrono::duration<__int64, std::ratio<1, 1000> > >, 1> GetEndDate() const;
    ArrayView<VCCS::MTX::Generic::OfferPrice> GetPrices() const;
    ArrayView<VCCS::MTX::Generic::LocalizedWebResource> GetImages() const;
    ArrayView<VCCS::MTX::Generic::LocalizedWebResource> GetVideos() const;
    ArrayView<VCCS::MTX::Generic::StoreItem> GetItems() const;
    bool HasSubscription() const;
    const VCCS::MTX::Generic::Subscription &GetSubscription() const;
    ArrayView<_impl::FixedString<16> > GetTags() const;
    bool HasCountdown() const;
    const VCCS::MTX::Generic::Countdown &GetCountdown() const;
    Optional<VCCS::MTX::Generic::GiftableStatus, 1> GetGiftable() const;
private:
    _impl::FixedString<32> m_offerId;
    _impl::FixedVector<VCCS::MTX::Generic::LocalizedDescription, 1> m_descriptions;
    std::chrono::time_point<std::chrono::system_clock, std::chrono::duration<__int64, std::ratio<1, 1000> > > m_startDate;
    Optional<std::chrono::time_point<std::chrono::system_clock, std::chrono::duration<__int64, std::ratio<1, 1000> > >, 1> m_deliveryDate;
    Optional<std::chrono::time_point<std::chrono::system_clock, std::chrono::duration<__int64, std::ratio<1, 1000> > >, 1> m_endDate;
    _impl::FixedVector<VCCS::MTX::Generic::OfferPrice, 1> m_prices;
    _impl::FixedVector<VCCS::MTX::Generic::LocalizedWebResource, 1> m_images;
    _impl::FixedVector<VCCS::MTX::Generic::LocalizedWebResource, 1> m_videos;
    _impl::FixedVector<VCCS::MTX::Generic::StoreItem, 1> m_offerItems;
    Optional<VCCS::MTX::Generic::Subscription, 1> m_subscription;
    _impl::FixedVector<_impl::FixedString<16>, 2> m_tags;
    Optional<VCCS::MTX::Generic::Countdown, 1> m_countdown;
    Optional<VCCS::MTX::Generic::GiftableStatus, 1> m_giftable;
};

}  // namespace Generic

}  // namespace MTX

}  // namespace VCCS

}  // namespace bnet
