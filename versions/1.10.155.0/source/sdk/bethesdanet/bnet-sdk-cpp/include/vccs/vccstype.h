#pragma once
#include <chrono>
#include <ratio>
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedvector.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/optional.h"
#include "sdk/sdkenums.h"

namespace bnet { template <class T> class ArrayView; }
namespace bnet { namespace VCCS { class AssociatedMedia; }}
namespace bnet { namespace VCCS { namespace Currency { class Info; }}}
namespace bnet { namespace _impl { template <class T> class StdAllocator; }}

namespace bnet {

namespace VCCS {

namespace Currency {

class Info {
public:
    const char * GetName() const;
    const char * GetType() const;
    bnet::VCCS::Currency::Id GetId() const;
    const char * GetExternalId() const;
private:
    bnet::_impl::FixedString<16, 1, 0, bnet::_impl::StdAllocator<char> > m_currency;  // 0x0
    bnet::_impl::FixedString<16, 1, 0, bnet::_impl::StdAllocator<char> > m_currencyType;  // 0x30
    bnet::VCCS::Currency::Id m_currencyId;  // 0x60
    bnet::_impl::FixedString<80, 1, 1, bnet::_impl::StdAllocator<char> > m_currencyExternalId;  // 0x68
};

}  // namespace Currency

class AssociatedMedia {
public:
    enum Id : unsigned int {
    };
    typedef bnet::_impl::FixedString<1000, 1, 0, bnet::_impl::StdAllocator<char> > UrlStringT;
    AssociatedMedia();
    bnet::VCCS::AssociatedMedia::Id GetId() const;
    const char * GetTag() const;
    const char * GetUrl() const;
    static const unsigned __int64 URL_SIZE;
private:
    bnet::VCCS::AssociatedMedia::Id m_id;  // 0x0
    bnet::_impl::FixedString<200, 1, 1, bnet::_impl::StdAllocator<char> > m_tag;  // 0x8
    bnet::_impl::FixedString<1000, 1, 0, bnet::_impl::StdAllocator<char> > m_url;  // 0xf0
};

class Price {
public:
    enum Id : unsigned int {
    };
    Price();
    bnet::VCCS::Price::Id GetId() const;
    const bnet::VCCS::Currency::Info * GetCurrencyInfo() const;
    unsigned __int64 GetAmount() const;
    unsigned __int64 GetOriginalAmount() const;
    bool IsOnSale() const;
    const char * GetTag() const;
    std::chrono::time_point<std::chrono::system_clock, std::chrono::duration<__int64, std::ratio<1, 10000000> > > GetStartTime() const;
    std::chrono::time_point<std::chrono::system_clock, std::chrono::duration<__int64, std::ratio<1, 10000000> > > GetEndTime() const;
    bnet::ArrayView<bnet::VCCS::AssociatedMedia> GetMedia() const;
private:
    bnet::VCCS::Price::Id m_id;  // 0x0
    unsigned __int64 m_amount;  // 0x8
    unsigned __int64 m_originalAmount;  // 0x10
    bool m_isOnSale;  // 0x18
    bnet::_impl::FixedString<200, 1, 1, bnet::_impl::StdAllocator<char> > m_tag;  // 0x20
    std::chrono::time_point<std::chrono::system_clock, std::chrono::duration<__int64, std::ratio<1, 10000000> > > m_startTime;  // 0x108
    std::chrono::time_point<std::chrono::system_clock, std::chrono::duration<__int64, std::ratio<1, 10000000> > > m_endTime;  // 0x110
    bnet::_impl::FixedVector<bnet::VCCS::AssociatedMedia, 1, 1, bnet::_impl::StdAllocator<bnet::VCCS::AssociatedMedia> > m_media;  // 0x118
    bnet::Optional<bnet::VCCS::Currency::Info, 1> m_currencyInfo;  // 0x630
};

}  // namespace VCCS

}  // namespace bnet
