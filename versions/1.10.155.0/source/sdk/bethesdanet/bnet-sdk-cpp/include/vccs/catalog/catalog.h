#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/uniqueptr.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/vccs/catalog/catalogpageinfo.h"

namespace bnet { template <class T> class ArrayView; }
namespace bnet { namespace VCCS { namespace Catalog { class Item; class ListItemsResult; }}}
namespace bnet { namespace _impl { template <class T> class Vector; }}

namespace bnet {

namespace VCCS {

namespace Catalog {

class ListItemsResult {
    ListItemsResult(const bnet::VCCS::Catalog::ListItemsResult &);
public:
    ListItemsResult(bnet::VCCS::Catalog::ListItemsResult &&);
    ListItemsResult(bnet::UniquePtr<bnet::_impl::Vector<bnet::VCCS::Catalog::Item> >, const bnet::VCCS::Catalog::PageInfo &);
    ListItemsResult();
private:
    bnet::VCCS::Catalog::ListItemsResult & operator=(const bnet::VCCS::Catalog::ListItemsResult &);
public:
    bnet::VCCS::Catalog::ListItemsResult & operator=(bnet::VCCS::Catalog::ListItemsResult &&);
    bnet::ArrayView<bnet::VCCS::Catalog::Item> GetItems() const;
    bnet::UniquePtr<bnet::_impl::Vector<bnet::VCCS::Catalog::Item> > MoveItems();
    const bnet::VCCS::Catalog::PageInfo & GetRequestPageInfo() const;
    bnet::VCCS::Catalog::PageInfo GetNextPage() const;
private:
    bnet::UniquePtr<bnet::_impl::Vector<bnet::VCCS::Catalog::Item> > m_itemArray;  // 0x0
    bnet::VCCS::Catalog::PageInfo m_pageInfo;  // 0x10
};

struct IncludeFulfillmentsT {
    bool include;  // 0x0
};

}  // namespace Catalog

}  // namespace VCCS

}  // namespace bnet
