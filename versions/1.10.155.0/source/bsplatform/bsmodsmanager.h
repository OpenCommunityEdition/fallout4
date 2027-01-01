#pragma once
#include <functional>
#include <memory>
#include "bscore/bstarray.h"
#include "bsplatform/bsplatformenums.h"
#include "bsplatform/bsusercontent.h"
#include "game/gameenums.h"

class BSStorage;
class BSTArrayHeapAllocator;
template <class T, int U, template <class, int> class V> class BSStringT;
template <class T, int U> class DynamicMemoryManagementPol;
namespace BSPlatform { class BSBNetAccountManager; class BSBethesdaPlatform; class BSSearchParams; }
namespace bnet { class FileChunk; class HttpResponseInfo; class UgcChunkUploadResult; class UgcContent; class UgcCreationResult; class UgcListCategoriesResult; class UgcPagedContentListResult; template <class T> class UniquePtr; }
namespace bnet { namespace _impl { template <class T, int U, int V, class W> class FixedVector; template <class T> class StdAllocator; template <int T, int U, int V, class W> class FixedString; }}
namespace bnet_std { struct void_t; }

namespace BSPlatform {

class BSModsManager {
public:
    BSModsManager(BSPlatform::BSBethesdaPlatform * apParent, BSPlatform::BSBNetAccountManager * apAccountManager);
    ~BSModsManager();
    void Initialize();
    void Shutdown();
    void Update();
    bool IsPlatformInitialized() const;
    bool IsLoggedIn() const;
    BSPlatform::BNetResult CreateUGC(const BSPlatform::BSUserContent & arContent, BSStringT<char, -1, DynamicMemoryManagementPol> & arContentId);
    unsigned __int64 CreateUGCAsync(const BSPlatform::BSUserContent & arContent, std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,char const *)> aCallback);
    BSPlatform::BNetResult UpdateUGC(const BSPlatform::BSUserContent & arContent);
    unsigned __int64 UpdateUGCAsync(const BSPlatform::BSUserContent & arContent, std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64)> aCallback);
    BSPlatform::BNetResult GetUGC(const char * apContentId, BSPlatform::BSUserContent & arContent);
    unsigned __int64 GetUGCAsync(const char * apContentId, std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSUserContent const &)> aCallback);
    BSPlatform::BNetResult DeleteUGC(const char * apContentId);
    unsigned __int64 DeleteUGCAsync(const char * apContentId, std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64)> aCallback);
    BSPlatform::BNetResult UploadBinaryData(const char * apContentId, std::unique_ptr<BSStorage, std::default_delete<BSStorage> > aupSource);
    unsigned __int64 UploadBinaryDataAsync(const char * apContentId, std::unique_ptr<BSStorage, std::default_delete<BSStorage> > aupSource, std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64)> aCallback);
    BSPlatform::BNetResult DownloadBinaryData(const char * apContentId, int aiProjectId, int aiBranchId, const char * apFileName, unsigned __int64 auiFileSize);
    unsigned __int64 DownloadBinaryDataAsync(const char * apContentId, int aiProjectId, int aiBranchId, const char * apFileName, unsigned __int64 auiFileSize, std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,char const *)> aCallback);
    BSPlatform::BNetResult DownloadImage(const char * apImageURL, unsigned char * apImageBuffer, unsigned __int64 auiBufferSize);
    unsigned __int64 DownloadImageAsync(const char * apImageURL, unsigned char * apImageBuffer, unsigned __int64 auiBufferSize, std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64)> aCallback);
    BSPlatform::BNetResult Subscribe(const char * apContentId);
    unsigned __int64 SubscribeAsync(const char * apContentId, std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64)> aCallback);
    BSPlatform::BNetResult Unsubscribe(const char * apContentId);
    unsigned __int64 UnsubscribeAsync(const char * apContentId, std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64)> aCallback);
    BSPlatform::BNetResult Follow(const char * apContentId);
    unsigned __int64 FollowAsync(const char * apContentId, std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64)> aCallback);
    BSPlatform::BNetResult Unfollow(const char * apContentId);
    unsigned __int64 UnfollowAsync(const char * apContentId, std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64)> aCallback);
    BSPlatform::BNetResult RateContent(const char * apContentId, int aiRating);
    unsigned __int64 RateContentAsync(const char * apContentId, int aiRating, std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64)> aCallback);
    BSPlatform::BNetResult FlagContent(const char * apContentId, BSPlatform::BSUserContent::AbuseType aeAbuseType, const char * apMessage);
    unsigned __int64 FlagContentAsync(const char * apContentId, BSPlatform::BSUserContent::AbuseType aeAbuseType, const char * apMessage, std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64)> aCallback);
    BSPlatform::BNetResult GetAuthoredContentList(BSTArray<BSPlatform::BSUserContent, BSTArrayHeapAllocator> & arContentList);
    unsigned __int64 GetAuthoredContentListAsync(std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSUserContent,BSTArrayHeapAllocator> const &)> aCallback);
    BSPlatform::BNetResult GetSubscribedContentList(BSTArray<BSPlatform::BSUserContent, BSTArrayHeapAllocator> & arContentList);
    unsigned __int64 GetSubscribedContentListAsync(std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSUserContent,BSTArrayHeapAllocator> const &)> aCallback);
    BSPlatform::BNetResult GetFollowedContentList(BSTArray<BSPlatform::BSUserContent, BSTArrayHeapAllocator> & arContentList);
    unsigned __int64 GetFollowedContentListAsync(std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSUserContent,BSTArrayHeapAllocator> const &)> aCallback);
    BSPlatform::BNetResult GetFeaturedContentList(BSTArray<BSPlatform::BSUserContent, BSTArrayHeapAllocator> & arContentList);
    unsigned __int64 GetFeaturedContentListAsync(std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSUserContent,BSTArrayHeapAllocator> const &)> aCallback);
    BSPlatform::BNetResult SearchContent(const BSPlatform::BSSearchParams & arSearchParams, BSTArray<BSPlatform::BSUserContent, BSTArrayHeapAllocator> & arContentList);
    unsigned __int64 SearchContentAsync(const BSPlatform::BSSearchParams & arSearchParams, std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSUserContent,BSTArrayHeapAllocator> const &)> aCallback);
    BSPlatform::BNetResult GetCategoriesList(BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> & arCategories, bool abUseCacheIfAvailable);
    unsigned __int64 GetCategoriesListAsync(std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSTArrayHeapAllocator> const &)> aCallback);
    unsigned int GetNumCategoriesCached() const;
    BSPlatform::BNetResult GetCategoriesListCached(BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> & arCategories) const;
    BSPlatform::BNetResult GetBlacklist(BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> & arBlacklist);
    unsigned __int64 GetBlacklistAsync(std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSTArrayHeapAllocator> const &)> aCallback);
private:
    static bool IsValidForCurrentPlatform(const bnet::UgcContent & arContent);
    void OnCreateUGC(unsigned __int64 aOperationId, bnet::UniquePtr<bnet::UgcCreationResult> && aspResult, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo & arHttpResponseInfo);
    void OnUpdateUGC(unsigned __int64 aOperationId, bnet_std::void_t && aResult, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo & arHttpResponseInfo);
    void OnGetUGC(unsigned __int64 aOperationId, bnet::UniquePtr<bnet::UgcContent> && aspResult, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo & arHttpResponseInfo);
    void OnDeleteUGC(unsigned __int64 aOperationId, bnet_std::void_t && aVoid, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo & arHttpResponseInfo);
    void OnUploadBinaryData(unsigned __int64 aOperationId, bnet::UniquePtr<bnet::UgcChunkUploadResult> && aspResult, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo & arHttpResponseInfo);
    void OnDownloadBinaryData(unsigned __int64 aOperationId, bnet::UniquePtr<bnet::FileChunk> && aspResult, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo & arHttpResponseInfo);
    void OnDownloadImage(unsigned __int64 aOperationId, bnet::UniquePtr<bnet::FileChunk> && aspResult, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo & arHttpResponseInfo);
    void OnSubscribe(unsigned __int64 aOperationId, bnet_std::void_t && aVoid, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo & arHttpResponseInfo);
    void OnUnsubscribe(unsigned __int64 aOperationId, bnet_std::void_t && aVoid, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo & arHttpResponseInfo);
    void OnFollow(unsigned __int64 aOperationId, bnet_std::void_t && aVoid, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo & arHttpResponseInfo);
    void OnUnfollow(unsigned __int64 aOperationId, bnet_std::void_t && aVoid, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo & arHttpResponseInfo);
    void OnRateContent(unsigned __int64 aOperationId, bnet_std::void_t && aVoid, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo & arHttpResponseInfo);
    void OnFlagContent(unsigned __int64 aOperationId, bnet_std::void_t && aVoid, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo & arHttpResponseInfo);
    void OnGetAuthoredContentList(unsigned __int64 aOperationId, bnet::UniquePtr<bnet::UgcPagedContentListResult> && aspResult, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo & arHttpResponseInfo);
    void OnGetSubscribedContentList(unsigned __int64 aOperationId, bnet::UniquePtr<bnet::UgcPagedContentListResult> && aspResult, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo & arHttpResponseInfo);
    void OnGetFollowedContentList(unsigned __int64 aOperationId, bnet::UniquePtr<bnet::UgcPagedContentListResult> && aspResult, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo & arHttpResponseInfo);
    void OnGetFeaturedContentList(unsigned __int64 aOperationId, bnet::UniquePtr<bnet::_impl::FixedVector<bnet::UgcContent, 25, 1, bnet::_impl::StdAllocator<bnet::UgcContent> > > && aspResult, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo & arHttpResponseInfo);
    void OnSearchContent(unsigned __int64 aOperationId, bnet::UniquePtr<bnet::UgcPagedContentListResult> && aspResult, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo & arHttpResponseInfo);
    void OnGetCategories(unsigned __int64 aOperationId, bnet::UniquePtr<bnet::UgcListCategoriesResult> && aspResult, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo & arHttpResponseInfo);
    void OnGetBlacklist(unsigned __int64 aOperationId, bnet::UniquePtr<const bnet::_impl::FixedVector<bnet::_impl::FixedString<10, 1, 1, bnet::_impl::StdAllocator<char> >, 16, 1, bnet::_impl::StdAllocator<bnet::_impl::FixedString<10, 1, 1, bnet::_impl::StdAllocator<char> > > > > && aspResult, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo & arHttpResponseInfo);
    void CreateUGCSyncCallback(BSPlatform::BNetResult aeResult, unsigned __int64 auiRequestId, const char * apContentId, BSPlatform::BNetResult * apResultOut, BSStringT<char, -1, DynamicMemoryManagementPol> * apContentIdOut);
    void UpdateUGCSyncCallback(BSPlatform::BNetResult aeResult, unsigned __int64 auiRequestId, BSPlatform::BNetResult * apResultOut);
    void GetUGCSyncCallback(BSPlatform::BNetResult aeResult, unsigned __int64 auiRequestId, const BSPlatform::BSUserContent & arContent, BSPlatform::BNetResult * apResultOut, BSPlatform::BSUserContent * apContentOut);
    void DeleteUGCSyncCallback(BSPlatform::BNetResult aeResult, unsigned __int64 auiRequestId, BSPlatform::BNetResult * apResultOut);
    void UploadBinaryDataSyncCallback(BSPlatform::BNetResult aeResult, unsigned __int64 auiRequestId, BSPlatform::BNetResult * apResultOut);
    void DownloadBinaryDataSyncCallback(BSPlatform::BNetResult aeResult, unsigned __int64 auiRequestId, const char * apFilename, BSPlatform::BNetResult * apResultOut);
    void DownloadImageSyncCallback(BSPlatform::BNetResult aeResult, unsigned __int64 auiRequestId, BSPlatform::BNetResult * apResultOut);
    void SubscribeSyncCallback(BSPlatform::BNetResult aeResult, unsigned __int64 auiRequestId, BSPlatform::BNetResult * apResultOut);
    void UnsubscribeSyncCallback(BSPlatform::BNetResult aeResult, unsigned __int64 auiRequestId, BSPlatform::BNetResult * apResultOut);
    void FollowSyncCallback(BSPlatform::BNetResult aeResult, unsigned __int64 auiRequestId, BSPlatform::BNetResult * apResultOut);
    void UnfollowSyncCallback(BSPlatform::BNetResult aeResult, unsigned __int64 auiRequestId, BSPlatform::BNetResult * apResultOut);
    void RateContentSyncCallback(BSPlatform::BNetResult aeResult, unsigned __int64 auiRequestId, BSPlatform::BNetResult * apResultOut);
    void FlagContentSyncCallback(BSPlatform::BNetResult aeResult, unsigned __int64 auiRequestId, BSPlatform::BNetResult * apResultOut);
    void GetAuthoredContentListSyncCallback(BSPlatform::BNetResult aeResult, unsigned __int64 auiRequestId, const BSTArray<BSPlatform::BSUserContent, BSTArrayHeapAllocator> & arContentList, BSPlatform::BNetResult * apResultOut, BSTArray<BSPlatform::BSUserContent, BSTArrayHeapAllocator> * apContentListOut);
    void GetSubscribedContentListSyncCallback(BSPlatform::BNetResult aeResult, unsigned __int64 auiRequestId, const BSTArray<BSPlatform::BSUserContent, BSTArrayHeapAllocator> & arContentList, BSPlatform::BNetResult * apResultOut, BSTArray<BSPlatform::BSUserContent, BSTArrayHeapAllocator> * apContentListOut);
    void GetFollowedContentListSyncCallback(BSPlatform::BNetResult aeResult, unsigned __int64 auiRequestId, const BSTArray<BSPlatform::BSUserContent, BSTArrayHeapAllocator> & arContentList, BSPlatform::BNetResult * apResultOut, BSTArray<BSPlatform::BSUserContent, BSTArrayHeapAllocator> * apContentListOut);
    void GetFeaturedContentListSyncCallback(BSPlatform::BNetResult aeResult, unsigned __int64 auiRequestId, const BSTArray<BSPlatform::BSUserContent, BSTArrayHeapAllocator> & arContentList, BSPlatform::BNetResult * apResultOut, BSTArray<BSPlatform::BSUserContent, BSTArrayHeapAllocator> * apContentListOut);
    void SearchContentSyncCallback(BSPlatform::BNetResult aeResult, unsigned __int64 auiRequestId, const BSTArray<BSPlatform::BSUserContent, BSTArrayHeapAllocator> & arContentList, BSPlatform::BNetResult * apResultOut, BSTArray<BSPlatform::BSUserContent, BSTArrayHeapAllocator> * apContentListOut);
    void GetCategoriesListSyncCallback(BSPlatform::BNetResult aeResult, unsigned __int64 auiRequestId, const BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> & arCategories, BSPlatform::BNetResult * apResultOut, BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> * apCategoriesOut);
    void GetBlacklistSyncCallback(BSPlatform::BNetResult aeResult, unsigned __int64 auiRequestId, const BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> & arBlacklist, BSPlatform::BNetResult * apResultOut, BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> * apBlacklistOut);
    BSPlatform::BSBethesdaPlatform * pParent;  // 0x0
    BSPlatform::BSBNetAccountManager * pAccountManager;  // 0x8
    unsigned __int64 uiUploadBufferSize;  // 0x10
    unsigned __int64 uiDownloadBufferSize;  // 0x18
    BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> CachedCategories;  // 0x20
};

}  // namespace BSPlatform
