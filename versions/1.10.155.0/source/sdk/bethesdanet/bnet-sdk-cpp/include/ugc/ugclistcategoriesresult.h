#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedvector.h"

namespace bnet {

class UgcListCategoriesResult {
public:
    const _impl::FixedVector<_impl::FixedString<64>, 40> &GetCategories() const { return m_categories; }
private:
    UgcListCategoriesResult();
    _impl::FixedVector<_impl::FixedString<64>, 40> m_categories;
};

}  // namespace bnet
