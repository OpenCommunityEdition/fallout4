#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedvector.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/vccs/mtx/generic/mtxgenerictype.h"

namespace bnet { template <class T> class ArrayView; }
namespace bnet { namespace VCCS { namespace MTX { namespace Generic { class StoreOffer; }}}}

namespace bnet {

namespace VCCS {

namespace MTX {

namespace Generic {

class CatalogResult {
public:
    ArrayView<VCCS::MTX::Generic::StoreOffer> GetOffers() const;
    bool GetStoreAvailable() const;
private:
    _impl::FixedVector<VCCS::MTX::Generic::StoreOffer, 6> m_offers;
    bool m_storeAvailable;
};

class PurchaseResult {
public:
    const char *GetUrl() const;
    const char *GetTransactionId() const;
    bool GetStoreAvailable() const;
private:
    _impl::FixedString<500> m_url;
    _impl::FixedString<32> m_id;
    bool m_storeAvailable;
};

}  // namespace Generic

}  // namespace MTX

}  // namespace VCCS

}  // namespace bnet
