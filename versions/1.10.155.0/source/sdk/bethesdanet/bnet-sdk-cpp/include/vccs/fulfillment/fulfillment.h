#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/asyncoperationproxy.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/network/httpresponseinfo.h"

namespace bnet_std { struct void_t; }

namespace bnet {

class User;
struct ExternalAuthInfo;

namespace VCCS {

namespace Fulfillment {

typedef Callback<bnet_std::void_t, HttpResponseInfo> UpdateFirstPartyEntitlementsCallback;

AsyncOperationProxy UpdateFirstPartyEntitlements(const User &user, const UpdateFirstPartyEntitlementsCallback &callback);
AsyncOperationProxy UpdateFirstPartyEntitlements(const User &user, const ExternalAuthInfo &authInfo,
                                                 const UpdateFirstPartyEntitlementsCallback &callback);

}  // namespace Fulfillment

}  // namespace VCCS

}  // namespace bnet
