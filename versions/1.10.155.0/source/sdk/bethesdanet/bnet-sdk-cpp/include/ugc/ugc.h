#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/arrayview.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/asyncoperationproxy.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedvector.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/optional.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/uniqueptr.h"
#include "sdk/sdkenums.h"

namespace bnet_std { struct void_t; }

namespace bnet {

class HttpResponseInfo;
class UgcBrowseInfo;
class UgcBrowseSelfInfo;
class UgcContent;
class UgcCreationInfo;
class UgcCreationResult;
class UgcEditInfo;
class UgcListCategoriesResult;
class UgcPagedContentListResult;
class User;

namespace Ugc {

struct ListFeaturedParams {
    ListFeaturedParams(bool, bool, Optional<Platform, 1>);
    ListFeaturedParams();
    bool CreationClubMod;
    bool CreationClubStudioOwner;
    Optional<Platform, 1> BrowsePlatform;
};

typedef Callback<UniquePtr<UgcContent>, HttpResponseInfo> ContentCallback;
typedef Callback<UniquePtr<UgcPagedContentListResult>, HttpResponseInfo> PagedContentListCallback;
typedef Callback<UniquePtr<_impl::FixedVector<UgcContent, 25> >, HttpResponseInfo> ContentListCallback;
typedef Callback<UniquePtr<UgcListCategoriesResult>, HttpResponseInfo> ListCategoriesCallback;
typedef Callback<UniquePtr<UgcCreationResult>, HttpResponseInfo> CreationCallback;
typedef Callback<bnet_std::void_t, HttpResponseInfo> VoidCallback;

AsyncOperationProxy GetDetailedContent(const User &user, const char *contentId, const ContentCallback &callback);
AsyncOperationProxy Browse(const User &user, const UgcBrowseInfo &browseInfo, const PagedContentListCallback &callback);
AsyncOperationProxy ListSubscribed(const User &user, const UgcBrowseInfo &browseInfo, const PagedContentListCallback &callback);
AsyncOperationProxy ListAuthoredContent(const User &user, const UgcBrowseSelfInfo &browseInfo, const PagedContentListCallback &callback);
AsyncOperationProxy ListFeaturedCreationClub(const User &user, const ContentListCallback &callback);
AsyncOperationProxy ListFeaturedCreationClub(const User &user, const ListFeaturedParams &params, const ContentListCallback &callback);
AsyncOperationProxy ListCreationClubCategories(const ListCategoriesCallback &callback);
AsyncOperationProxy ListContentByVccsEntitlementIds(const ArrayView<VCCS::Fulfillment::EntitlementId> &entitlementIds,
                                                    const UgcBrowseInfo &browseInfo, const ContentListCallback &callback);

AsyncOperationProxy Create(const User &user, const UgcCreationInfo &creationInfo, const CreationCallback &callback);
AsyncOperationProxy EditContent(const User &user, const char *contentId, const UgcEditInfo &editInfo, const VoidCallback &callback);
AsyncOperationProxy Delete(const User &user, const char *contentId, const VoidCallback &callback);

AsyncOperationProxy RefreshEntitlement(const User &user, ArrayView<const char *> products, const VoidCallback &callback);

}  // namespace Ugc

}  // namespace bnet
