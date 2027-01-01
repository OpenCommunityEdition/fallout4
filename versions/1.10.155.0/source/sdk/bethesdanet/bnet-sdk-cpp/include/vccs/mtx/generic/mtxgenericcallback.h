#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedvector.h"

namespace bnet { template <class T> class ArrayView; }
namespace bnet { namespace VCCS { namespace MTX { namespace Generic { class StoreOffer; }}}}
namespace bnet { namespace _impl { template <class T> class StdAllocator; }}

namespace bnet {

namespace VCCS {

namespace MTX {

namespace Generic {

class CatalogResult {
public:
    bnet::ArrayView<bnet::VCCS::MTX::Generic::StoreOffer> GetOffers() const;
    bool GetStoreAvailable() const;
private:
    bnet::_impl::FixedVector<bnet::VCCS::MTX::Generic::StoreOffer, 6, 1, bnet::_impl::StdAllocator<bnet::VCCS::MTX::Generic::StoreOffer> > m_offers;  // 0x0
    bool m_storeAvailable;  // 0x7c40
};

class PurchaseResult {
public:
    const char * GetUrl() const;
    const char * GetTransactionId() const;
    bool GetStoreAvailable() const;
private:
    bnet::_impl::FixedString<500, 1, 1, bnet::_impl::StdAllocator<char> > m_url;  // 0x0
    bnet::_impl::FixedString<32, 1, 1, bnet::_impl::StdAllocator<char> > m_id;  // 0x218
    bool m_storeAvailable;  // 0x258
};

}  // namespace Generic

}  // namespace MTX

}  // namespace VCCS

}  // namespace bnet
