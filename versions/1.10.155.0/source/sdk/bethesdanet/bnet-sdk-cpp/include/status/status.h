#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/asyncoperationproxy.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/uniqueptr.h"

namespace bnet {

class HttpResponseInfo;

namespace Status {

class ExtServerStatusResult;

enum ProductId : unsigned int {
};

typedef Callback<UniquePtr<ExtServerStatusResult>, HttpResponseInfo> ExtServerStatusCallback;

AsyncOperationProxy GetExtServerStatus(ProductId productId, const ExtServerStatusCallback &callback);

}  // namespace Status

}  // namespace bnet
