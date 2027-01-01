#pragma once
#include <chrono>
#include <ratio>
#include "sdk/bethesdanet/bnet-sdk-cpp/include/arrayview.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedvector.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/util/stringutil.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/optional.h"
#include "sdk/sdkenums.h"

namespace bnet { template <class T> class ArrayView; }
namespace bnet { namespace VCCS { class AssociatedMedia; }}
namespace bnet { namespace VCCS { namespace Currency { class Info; }}}

namespace bnet {

namespace VCCS {

namespace Currency {

class Info {
public:
    const char *GetName() const;
    const char *GetType() const;
    VCCS::Currency::Id GetId() const;
    const char *GetExternalId() const { return m_currencyExternalId.c_str(); }
private:
    _impl::FixedString<16, true, false> m_currency;
    _impl::FixedString<16, true, false> m_currencyType;
    VCCS::Currency::Id m_currencyId;
    _impl::FixedString<80> m_currencyExternalId;
};

}  // namespace Currency

class AssociatedMedia {
public:
    enum Id : unsigned int {
    };
    typedef _impl::FixedString<1000, true, false> UrlStringT;
    AssociatedMedia();
    VCCS::AssociatedMedia::Id GetId() const;
    const char *GetTag() const;
    const char *GetUrl() const;
    static const unsigned __int64 URL_SIZE;
private:
    VCCS::AssociatedMedia::Id m_id;
    _impl::FixedString<200> m_tag;
    _impl::FixedString<1000, true, false> m_url;
};

class Price {
public:
    enum Id : unsigned int {
    };
    Price();
    VCCS::Price::Id GetId() const { return m_id; }
    const VCCS::Currency::Info *GetCurrencyInfo() const {
        return m_currencyInfo.HasData() ? &m_currencyInfo.GetData() : nullptr;
    }
    unsigned __int64 GetAmount() const { return m_amount; }
    unsigned __int64 GetOriginalAmount() const { return m_originalAmount; }
    bool IsOnSale() const { return m_isOnSale; }
    const char *GetTag() const;
    std::chrono::time_point<std::chrono::system_clock, std::chrono::duration<__int64, std::ratio<1, 10000000> > > GetStartTime() const;
    std::chrono::time_point<std::chrono::system_clock, std::chrono::duration<__int64, std::ratio<1, 10000000> > > GetEndTime() const;
    ArrayView<VCCS::AssociatedMedia> GetMedia() const;
private:
    VCCS::Price::Id m_id;
    unsigned __int64 m_amount;
    unsigned __int64 m_originalAmount;
    bool m_isOnSale;
    _impl::FixedString<200> m_tag;
    std::chrono::time_point<std::chrono::system_clock, std::chrono::duration<__int64, std::ratio<1, 10000000> > > m_startTime;
    std::chrono::time_point<std::chrono::system_clock, std::chrono::duration<__int64, std::ratio<1, 10000000> > > m_endTime;
    _impl::FixedVector<VCCS::AssociatedMedia, 1> m_media;
    Optional<VCCS::Currency::Info, 1> m_currencyInfo;
};

inline const Price *GetPrice(const ArrayView<Price> &priceArray, const char *externalCurrencyId) {
    for (const Price &price : priceArray) {
        if (price.GetCurrencyInfo() && _impl::StringUtil::AsciiCaseCompare(price.GetCurrencyInfo()->GetExternalId(), externalCurrencyId) == 0)
            return &price;
    }
    return nullptr;
}

}  // namespace VCCS

}  // namespace bnet
