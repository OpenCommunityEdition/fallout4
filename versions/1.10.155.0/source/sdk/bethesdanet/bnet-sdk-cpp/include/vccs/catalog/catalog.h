#pragma once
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

}  // namespace Catalog

}  // namespace VCCS

}  // namespace bnet
