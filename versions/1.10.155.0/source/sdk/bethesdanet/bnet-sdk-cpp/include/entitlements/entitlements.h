#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/optional.h"

namespace bnet { namespace Entitlements { class SearchParameters; }}
namespace bnet { namespace _impl { template <class T> class StdAllocator; }}

namespace bnet {

namespace Entitlements {

class SearchParameters {
public:
    typedef bnet::_impl::FixedString<128, 1, 1, bnet::_impl::StdAllocator<char> > ProductNameStringT;
    bnet::Entitlements::SearchParameters & SetProductId(int);
    bnet::Entitlements::SearchParameters & UnsetProductId();
    bnet::Optional<int, 1> GetProductId() const;
    bnet::Entitlements::SearchParameters & SetCategoryId(int);
    bnet::Entitlements::SearchParameters & UnsetCategoryId();
    bnet::Optional<int, 1> GetCategoryId() const;
    bnet::Entitlements::SearchParameters & SetFranchiseId(int);
    bnet::Entitlements::SearchParameters & UnsetFranchiseId();
    bnet::Optional<int, 1> GetFranchiseId() const;
    bnet::Entitlements::SearchParameters & SetPlatformId(int);
    bnet::Entitlements::SearchParameters & UnsetPlatformId();
    bnet::Optional<int, 1> GetPlatformId() const;
    bnet::Entitlements::SearchParameters & SetProductName(const char *);
    bnet::Entitlements::SearchParameters & UnsetProductName();
    const char * GetProductName() const;
    bnet::Entitlements::SearchParameters & SetCategoryName(const char *);
    bnet::Entitlements::SearchParameters & UnsetCategoryName();
    const char * GetCategoryName() const;
    bnet::Entitlements::SearchParameters & SetFranchiseName(const char *);
    bnet::Entitlements::SearchParameters & UnsetFranchiseName();
    const char * GetFranchiseName() const;
    bnet::Entitlements::SearchParameters & SetInGameId(const char *);
    bnet::Entitlements::SearchParameters & SetInGameID(const char *);
    bnet::Entitlements::SearchParameters & UnsetInGameId();
    const char * GetInGameId() const;
    bnet::Entitlements::SearchParameters & SetPage(int);
    bnet::Entitlements::SearchParameters & UnsetPage();
    bnet::Optional<int, 1> GetPage() const;
    bnet::Entitlements::SearchParameters & SetPageSize(int);
    bnet::Entitlements::SearchParameters & UnsetPageSize();
    bnet::Optional<int, 1> GetPageSize() const;
private:
    bnet::Optional<int, 1> m_productId;  // 0x0
    bnet::Optional<int, 1> m_categoryId;  // 0x8
    bnet::Optional<int, 1> m_franchiseId;  // 0x10
    bnet::Optional<int, 1> m_platformId;  // 0x18
    bnet::_impl::FixedString<128, 1, 1, bnet::_impl::StdAllocator<char> > m_productName;  // 0x20
    bnet::_impl::FixedString<40, 1, 1, bnet::_impl::StdAllocator<char> > m_categoryName;  // 0xc0
    bnet::_impl::FixedString<40, 1, 1, bnet::_impl::StdAllocator<char> > m_franchiseName;  // 0x108
    bnet::_impl::FixedString<256, 0, 1, bnet::_impl::StdAllocator<char> > m_ingameId;  // 0x150
    bnet::Optional<int, 1> m_page;  // 0x260
    bnet::Optional<int, 1> m_pageSize;  // 0x268
};

}  // namespace Entitlements

}  // namespace bnet
