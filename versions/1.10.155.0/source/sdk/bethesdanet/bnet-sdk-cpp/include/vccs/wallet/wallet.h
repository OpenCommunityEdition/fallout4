#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/arrayview.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/asyncoperationproxy.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/network/httpresponseinfo.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/uniqueptr.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/vccs/vccstype.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/vccs/wallet/wallettype.h"

namespace bnet {

class User;

namespace VCCS {

namespace Wallet {

typedef Callback<UniquePtr<Balance>, HttpResponseInfo> BalanceCallback;
typedef Callback<UniquePtr<PurchaseResult>, HttpResponseInfo> PurchaseCallback;

AsyncOperationProxy GetBalance(const User &user, const char *externalCurrencyId, const BalanceCallback &callback);
AsyncOperationProxy GetBalance(const User &user, Currency::Id currencyId, const BalanceCallback &callback);
AsyncOperationProxy UgcPurchase(const User &user, Price::Id priceId, ArrayView<const char *> products, const PurchaseCallback &callback);

}  // namespace Wallet

}  // namespace VCCS

}  // namespace bnet
