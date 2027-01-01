#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/arrayview.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedvector.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/media/mediaimage.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/media/medialink.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/ugc/ugcreleasenote.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/vccs/vccstype.h"
#include "sdk/sdkenums.h"

namespace bnet { class AsyncOperationProxy; class FileChunk; class HttpResponseInfo; class MediaImage; class MediaLink; class UgcContent; class UgcReleaseNote; class User; template <class T, class U> class Callback; template <class T> class ArrayView; template <class T> class UniquePtr; }
namespace bnet { namespace VCCS { class Price; }}

namespace bnet {

class UgcContent {
public:
    UgcContent(UgcContent &&);
    UgcContent(const UgcContent &);
    UgcContent();
    UgcContent &operator=(UgcContent &&);
    const char *GetContentId() const { return m_contentId.c_str(); }
    const char *GetName() const { return m_name.c_str(); }
    const char *GetDescription() const { return m_description.c_str(); }
    const char *GetProduct() const { return m_product.c_str(); }
    const char *GetPublished() const;
    const char *GetUpdated() const { return m_updated.c_str(); }
    const _impl::FixedVector<_impl::FixedString<64>, 40> &GetCategories() const { return m_categories; }
    const _impl::FixedVector<_impl::FixedString<10>, 16> &GetRequiredMods() const { return m_requiredMods; }
    const _impl::FixedVector<_impl::FixedString<128>, 16> &GetRequiredDlc() const { return m_requiredDlc; }
    const char *GetLanguage() const;
    const _impl::FixedVector<Platform, 10> &GetPlatforms() const { return m_platforms; }
    int GetEntitlementId() const { return m_entitlementId; }
    const char *GetAuthorId() const { return m_authorId.c_str(); }
    const char *GetUsername() const { return m_username.c_str(); }
    int GetViewCount() const { return m_viewCount; }
    int GetFollowerCount() const { return m_followerCount; }
    int GetLikeCount() const { return m_likeCount; }
    float GetRating() const { return m_rating; }
    int GetRatingCount() const { return m_ratingCount; }
    bool HasFile() const;
    unsigned __int64 GetFileSize() const { return m_fileSize; }
    int GetProjectId() const { return m_projectId; }
    int GetBranchId() const { return m_branchId; }
    int GetVersion() const { return m_version; }
    bool IsPublished() const { return m_isPublished; }
    bool IsSubscribed() const { return m_isSubscribed; }
    bool IsPublic() const { return m_isPublic; }
    bool CanMarkAsPublic() const;
    const char *GetMarkPublicDate() const;
    bool IsWorkInProgress() const { return m_isWip; }
    int GetTotalDownloadCount() const { return m_downloadCount; }
    int GetWeekDownloadCount() const { return m_weekDownloadCount; }
    AsyncOperationProxy Download(const User &, unsigned char *, unsigned __int64,
        const Callback<UniquePtr<FileChunk>, HttpResponseInfo> &) const;
    bool HasPreview() const { return m_urlPreview.size() != 0; }
    unsigned __int64 GetPreviewSize() const { return m_previewSize; }
    const char *GetUrlPreview() const { return m_urlPreview.c_str(); }
    AsyncOperationProxy DownloadPreview(const User &, unsigned char *, unsigned __int64,
        const Callback<UniquePtr<FileChunk>, HttpResponseInfo> &) const;
    bool IsBrief() const { return m_isBrief; }
    const _impl::FixedVector<MediaImage, 10> &GetMediaImages() const { return m_mediaImages; }
    const MediaImage *FindMediaImage(const char *) const;
    const _impl::FixedVector<MediaLink, 10> &GetMediaLinks() const;
    const MediaLink *FindMediaLink(const char *) const;
    const _impl::FixedVector<UgcReleaseNote, 10> &GetReleaseNotes() const { return m_releaseNotes; }
    ArrayView<Platform> GetPublicPlatforms() const;
    ArrayView<Platform> GetPrivatePlatforms() const;
    bool IsCreationClubContent() const { return m_cc_isCreationClubContent; }
    int GetCreationClubCatalogItemId() const { return m_cc_catalogItemId; }
    bool HasPrice() const { return m_priceList.size() > 0; }
    const VCCS::Price *GetPrice(const char *externalCurrencyId) const {
        return VCCS::GetPrice(GetPrices(), externalCurrencyId);
    }
    const VCCS::Price *GetPrice(VCCS::Currency::Id externalCurrencyId) const;
    ArrayView<VCCS::Price> GetPrices() const { return MakeView(m_priceList); }
    bool IsBundle() const { return m_isBundle; }
private:
    _impl::FixedString<10> &GetRefContentId();
    _impl::FixedString<128> &GetRefName();
    _impl::FixedString<512, true, false> &GetRefDescription();
    _impl::FixedString<128> &GetRefProduct();
    _impl::FixedString<33> &GetRefPublished();
    _impl::FixedString<33> &GetRefUpdated();
    void AddCategory(_impl::FixedString<64> &&);
    void AddRequiredMod(_impl::FixedString<10> &&);
    void AddRequiredDlc(_impl::FixedString<128> &&);
    void AddPlatform(Platform);
    _impl::FixedString<50> &GetRefLanguage();
    void SetEntitlementId(int);
    _impl::FixedString<40> &GetRefAuthorId();
    _impl::FixedString<64> &GetRefUsername();
    void SetViewCount(int);
    void SetFollowerCount(int);
    void SetLikeCount(int);
    void SetRating(float);
    void SetRatingCount(int);
    void SetFileSize(unsigned __int64);
    void SetProjectId(int);
    void SetBranchId(int);
    void SetVersion(int);
    void SetIsPublished(bool);
    void SetIsSubscribed(bool);
    void SetIsPublic(bool);
    void SetPreviewSize(unsigned __int64);
    _impl::FixedString<256> &GetRefUrlPreview();
    void SetTotalDownloadCount(int);
    void SetWeekDownloadCount(int);
    void SetIsBrief(bool);
    _impl::FixedVector<MediaImage, 10> &GetMediaImagesInternal();
    _impl::FixedVector<MediaLink, 10> &GetMediaLinksInternal();
    _impl::FixedVector<UgcReleaseNote, 10> &GetRefReleaseNotes();
    void AssertDetailed() const {  }
    _impl::FixedString<10> m_contentId;
    _impl::FixedString<128> m_name;
    _impl::FixedString<512, true, false> m_description;
    _impl::FixedString<128> m_product;
    _impl::FixedString<33> m_published;
    _impl::FixedString<33> m_updated;
    _impl::FixedVector<_impl::FixedString<64>, 40> m_categories;
    _impl::FixedVector<_impl::FixedString<10>, 16> m_requiredMods;
    _impl::FixedVector<_impl::FixedString<128>, 16> m_requiredDlc;
    _impl::FixedString<50> m_language;
    _impl::FixedVector<Platform, 10> m_platforms;
    int m_entitlementId;
    _impl::FixedString<40> m_authorId;
    _impl::FixedString<64> m_username;
    int m_projectId;
    int m_branchId;
    int m_version;
    unsigned __int64 m_fileSize;
    _impl::FixedString<256> m_urlPreview;
    unsigned __int64 m_previewSize;
    int m_viewCount;
    int m_followerCount;
    int m_likeCount;
    float m_rating;
    int m_ratingCount;
    bool m_isPublished;
    bool m_isSubscribed;
    bool m_isPublic;
    bool m_canBeMarkedPublic;
    _impl::FixedString<33> m_canBeMarkedPublicDate;
    bool m_isWip;
    int m_downloadCount;
    int m_weekDownloadCount;
    bool m_isBrief;
    _impl::FixedVector<MediaImage, 10> m_mediaImages;
    _impl::FixedVector<MediaLink, 10> m_mediaLinks;
    _impl::FixedVector<UgcReleaseNote, 10> m_releaseNotes;
    _impl::FixedVector<Platform, 10> m_publicPlatforms;
    _impl::FixedVector<Platform, 10> m_privatePlatforms;
    bool m_cc_isCreationClubContent;
    int m_cc_catalogItemId;
    _impl::FixedVector<VCCS::Price, 8> m_priceList;
    bool m_isBundle;
};

}  // namespace bnet
