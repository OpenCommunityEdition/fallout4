#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/asyncoperationproxy.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/network/httpresponseinfo.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/vccs/catalog/catalogtype.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/vector.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/uniqueptr.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/vccs/catalog/catalogpageinfo.h"

namespace bnet { template <class T> class ArrayView; }
namespace bnet { namespace VCCS { namespace Catalog { class Item; class ListItemsResult; }}}

namespace bnet {

namespace VCCS {

namespace Catalog {

class ListItemsResult {
    ListItemsResult(const VCCS::Catalog::ListItemsResult &);
public:
    ListItemsResult(VCCS::Catalog::ListItemsResult &&);
    ListItemsResult(UniquePtr<_impl::Vector<VCCS::Catalog::Item> >, const VCCS::Catalog::PageInfo &);
    ListItemsResult();
private:
    VCCS::Catalog::ListItemsResult &operator=(const VCCS::Catalog::ListItemsResult &);
public:
    VCCS::Catalog::ListItemsResult &operator=(VCCS::Catalog::ListItemsResult &&);
    ArrayView<VCCS::Catalog::Item> GetItems() const;
    UniquePtr<_impl::Vector<VCCS::Catalog::Item> > MoveItems();
    const VCCS::Catalog::PageInfo &GetRequestPageInfo() const;
    VCCS::Catalog::PageInfo GetNextPage() const;
private:
    UniquePtr<_impl::Vector<VCCS::Catalog::Item> > m_itemArray;
    VCCS::Catalog::PageInfo m_pageInfo;
};

struct IncludeFulfillmentsT {
    bool include;
};
extern const IncludeFulfillmentsT IncludeFulfillments;

typedef Callback<UniquePtr<Item>, HttpResponseInfo> ItemCallback;

AsyncOperationProxy GetItem(const char *externalItemId, const char *externalCatalogId, const ItemCallback &callback);
AsyncOperationProxy GetItem(const char *externalItemId, const char *externalCatalogId, IncludeFulfillmentsT includeFulfillments,
                            const ItemCallback &callback);

}  // namespace Catalog

}  // namespace VCCS

}  // namespace bnet
