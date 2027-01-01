#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/asyncoperationproxy.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/cms/cmstype.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedvector.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/uniqueptr.h"
#include "sdk/sdkenums.h"

namespace bnet {

class HttpResponseInfo;

namespace CMS {

class Message;

typedef Callback<UniquePtr<_impl::FixedVector<Message, 5> >, HttpResponseInfo> MessageListCallback;

AsyncOperationProxy ListMessages(ProductId productId, TypeId typeId, const MessageListCallback &callback);

}  // namespace CMS

}  // namespace bnet
