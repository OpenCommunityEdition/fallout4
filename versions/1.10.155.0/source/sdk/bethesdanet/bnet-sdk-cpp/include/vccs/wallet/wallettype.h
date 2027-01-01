#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/uniqueptr.h"
#include "sdk/sdkenums.h"

namespace bnet { template <class T> class ArrayView; }
namespace bnet { namespace Entitlements { class Mapping; }}
namespace bnet { namespace _impl { template <class T, int U, int V, class W> class FixedVector; template <class T> class StdAllocator; }}

namespace bnet {

namespace VCCS {

namespace Wallet {

class Balance {
public:
    Balance();
    bnet::VCCS::Currency::Id GetCurrencyId() const;
    const char * GetExternalCurrencyId() const;
    int GetBalance() const;
private:
    bnet::VCCS::Currency::Id m_currencyId;  // 0x0
    bnet::_impl::FixedString<80, 1, 1, bnet::_impl::StdAllocator<char> > m_currencyExternalId;  // 0x8
    int m_balance;  // 0x78
};

class PurchaseResult {
public:
    bnet::ArrayView<bnet::Entitlements::Mapping> GetMappings() const;
    bnet::UniquePtr<bnet::_impl::FixedVector<bnet::Entitlements::Mapping, 1, 1, bnet::_impl::StdAllocator<bnet::Entitlements::Mapping> > > MoveMappings();
    const char * GetTransactionId() const;
private:
    bnet::UniquePtr<bnet::_impl::FixedVector<bnet::Entitlements::Mapping, 1, 1, bnet::_impl::StdAllocator<bnet::Entitlements::Mapping> > > m_mappings;  // 0x0
    bnet::_impl::FixedString<37, 1, 1, bnet::_impl::StdAllocator<char> > m_transactionId;  // 0x10
};

}  // namespace Wallet

}  // namespace VCCS

}  // namespace bnet
