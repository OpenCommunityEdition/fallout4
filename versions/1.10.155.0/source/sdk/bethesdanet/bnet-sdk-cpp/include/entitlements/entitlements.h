#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/asyncoperationproxy.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/vector.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/optional.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/uniqueptr.h"

namespace bnet { class HttpResponseInfo; class User; }
namespace bnet { namespace Entitlements { class Item; class SearchParameters; }}

namespace bnet {

namespace Entitlements {

class SearchParameters {
public:
    typedef _impl::FixedString<128> ProductNameStringT;
    Entitlements::SearchParameters &SetProductId(int);
    Entitlements::SearchParameters &UnsetProductId();
    Optional<int, 1> GetProductId() const;
    Entitlements::SearchParameters &SetCategoryId(int);
    Entitlements::SearchParameters &UnsetCategoryId();
    Optional<int, 1> GetCategoryId() const;
    Entitlements::SearchParameters &SetFranchiseId(int);
    Entitlements::SearchParameters &UnsetFranchiseId();
    Optional<int, 1> GetFranchiseId() const;
    Entitlements::SearchParameters &SetPlatformId(int);
    Entitlements::SearchParameters &UnsetPlatformId();
    Optional<int, 1> GetPlatformId() const;
    Entitlements::SearchParameters &SetProductName(const char *);
    Entitlements::SearchParameters &UnsetProductName();
    const char *GetProductName() const;
    Entitlements::SearchParameters &SetCategoryName(const char *);
    Entitlements::SearchParameters &UnsetCategoryName();
    const char *GetCategoryName() const;
    Entitlements::SearchParameters &SetFranchiseName(const char *);
    Entitlements::SearchParameters &UnsetFranchiseName();
    const char *GetFranchiseName() const;
    Entitlements::SearchParameters &SetInGameId(const char *);
    Entitlements::SearchParameters &SetInGameID(const char *);
    Entitlements::SearchParameters &UnsetInGameId();
    const char *GetInGameId() const;
    Entitlements::SearchParameters &SetPage(int);
    Entitlements::SearchParameters &UnsetPage();
    Optional<int, 1> GetPage() const;
    Entitlements::SearchParameters &SetPageSize(int);
    Entitlements::SearchParameters &UnsetPageSize();
    Optional<int, 1> GetPageSize() const;
private:
    Optional<int, 1> m_productId;
    Optional<int, 1> m_categoryId;
    Optional<int, 1> m_franchiseId;
    Optional<int, 1> m_platformId;
    _impl::FixedString<128> m_productName;
    _impl::FixedString<40> m_categoryName;
    _impl::FixedString<40> m_franchiseName;
    _impl::FixedString<256, false> m_ingameId;
    Optional<int, 1> m_page;
    Optional<int, 1> m_pageSize;
};

typedef Callback<UniquePtr<_impl::Vector<Item> >, HttpResponseInfo> ItemListCallback;

AsyncOperationProxy List(const User &user, int productId, const ItemListCallback &callback);

}  // namespace Entitlements

}  // namespace bnet
