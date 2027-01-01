#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedvector.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/uniqueptr.h"
#include "sdk/sdkenums.h"

namespace bnet { template <class T> class ArrayView; }
namespace bnet { namespace Entitlements { class Mapping; }}

namespace bnet {

namespace VCCS {

namespace Wallet {

class Balance {
public:
    Balance();
    VCCS::Currency::Id GetCurrencyId() const;
    const char *GetExternalCurrencyId() const;
    int GetBalance() const { return m_balance; }
private:
    VCCS::Currency::Id m_currencyId;
    _impl::FixedString<80> m_currencyExternalId;
    int m_balance;
};

class PurchaseResult {
public:
    ArrayView<Entitlements::Mapping> GetMappings() const;
    UniquePtr<_impl::FixedVector<Entitlements::Mapping, 1> > MoveMappings();
    const char *GetTransactionId() const;
private:
    UniquePtr<_impl::FixedVector<Entitlements::Mapping, 1> > m_mappings;
    _impl::FixedString<37> m_transactionId;
};

}  // namespace Wallet

}  // namespace VCCS

}  // namespace bnet
