#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedvector.h"

namespace bnet { namespace _impl { template <class T> class StdAllocator; template <int T, int U, int V, class W> class FixedString; }}

namespace bnet {

class UgcListCategoriesResult {
public:
    const bnet::_impl::FixedVector<bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator<char> >, 40, 1, bnet::_impl::StdAllocator<bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator<char> > > > & GetCategories() const;
private:
    UgcListCategoriesResult();
    bnet::_impl::FixedVector<bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator<char> >, 40, 1, bnet::_impl::StdAllocator<bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator<char> > > > m_categories;  // 0x0
};

}  // namespace bnet
