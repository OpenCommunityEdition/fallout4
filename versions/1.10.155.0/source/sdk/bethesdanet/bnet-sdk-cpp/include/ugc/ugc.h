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

class FileChunk;
class HttpResponseInfo;
class UgcBrowseInfo;
class UgcBrowseSelfInfo;
class UgcChunkUploadResult;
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
typedef Callback<UniquePtr<const _impl::FixedVector<_impl::FixedString<10>, 16> >, HttpResponseInfo> BlacklistCallback;
typedef Callback<UniquePtr<UgcChunkUploadResult>, HttpResponseInfo> UploadChunkCallback;
typedef Callback<UniquePtr<FileChunk>, HttpResponseInfo> DownloadCallback;
typedef Callback<bnet_std::void_t, HttpResponseInfo> VoidCallback;

AsyncOperationProxy GetDetailedContent(const User &user, const char *contentId, const ContentCallback &callback);
AsyncOperationProxy Browse(const User &user, const UgcBrowseInfo &browseInfo, const PagedContentListCallback &callback);
AsyncOperationProxy ListSubscribed(const User &user, const UgcBrowseInfo &browseInfo, const PagedContentListCallback &callback);
AsyncOperationProxy ListFollowed(const User &user, const UgcBrowseInfo &browseInfo, const PagedContentListCallback &callback);
AsyncOperationProxy ListAuthoredContent(const User &user, const UgcBrowseSelfInfo &browseInfo, const PagedContentListCallback &callback);
AsyncOperationProxy ListFeatured(const ContentListCallback &callback);
AsyncOperationProxy ListFeaturedCreationClub(const User &user, const ContentListCallback &callback);
AsyncOperationProxy ListFeaturedCreationClub(const User &user, const ListFeaturedParams &params, const ContentListCallback &callback);
AsyncOperationProxy ListCategories(const ListCategoriesCallback &callback);
AsyncOperationProxy ListBlacklistedContent(const BlacklistCallback &callback);
AsyncOperationProxy ListCreationClubCategories(const ListCategoriesCallback &callback);
AsyncOperationProxy ListContentByVccsEntitlementIds(const ArrayView<VCCS::Fulfillment::EntitlementId> &entitlementIds,
                                                    const UgcBrowseInfo &browseInfo, const ContentListCallback &callback);

AsyncOperationProxy Create(const User &user, const UgcCreationInfo &creationInfo, const CreationCallback &callback);
AsyncOperationProxy EditContent(const User &user, const char *contentId, const UgcEditInfo &editInfo, const VoidCallback &callback);
AsyncOperationProxy Delete(const User &user, const char *contentId, const VoidCallback &callback);

AsyncOperationProxy Subscribe(const User &user, const char *contentId, const VoidCallback &callback);
AsyncOperationProxy Unsubscribe(const User &user, const char *contentId, const VoidCallback &callback);
AsyncOperationProxy Follow(const User &user, const char *contentId, const VoidCallback &callback);
AsyncOperationProxy Unfollow(const User &user, const char *contentId, const VoidCallback &callback);
AsyncOperationProxy Rate(const User &user, const char *contentId, int rating, const VoidCallback &callback);
AsyncOperationProxy Flag(const User &user, const char *contentId, const char *message, UgcType::AbuseType abuseType,
                         const VoidCallback &callback);

AsyncOperationProxy UploadContentByChunks(const User &user, const char *contentId, const char *fileName, unsigned __int64 fileSize,
                                          const unsigned char *chunk, unsigned __int64 chunkSize, unsigned __int64 chunkCount,
                                          const UploadChunkCallback &callback);
AsyncOperationProxy DownloadContent(const User &user, const char *contentId, int projectId, int branchId, unsigned __int64 fileSize,
                                    unsigned char *buffer, unsigned __int64 bufferSize, const DownloadCallback &callback);
AsyncOperationProxy DownloadPreview(const User &user, const char *url, unsigned __int64 fileSize, unsigned char *buffer,
                                    unsigned __int64 bufferSize, const DownloadCallback &callback);

AsyncOperationProxy RefreshEntitlement(const User &user, ArrayView<const char *> products, const VoidCallback &callback);

}  // namespace Ugc

}  // namespace bnet
