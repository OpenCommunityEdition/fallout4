#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedvector.h"
#include "sdk/sdkenums.h"

namespace bnet { class AsyncOperationProxy; class FileChunk; class HttpResponseInfo; class MediaImage; class MediaLink; class UgcContent; class UgcReleaseNote; class User; template <class T, class U> class Callback; template <class T> class ArrayView; template <class T> class UniquePtr; }
namespace bnet { namespace VCCS { class Price; }}
namespace bnet { namespace _impl { template <class T> class StdAllocator; }}

namespace bnet {

class UgcContent {
public:
    UgcContent(bnet::UgcContent &&);
    UgcContent(const bnet::UgcContent &);
    UgcContent();
    bnet::UgcContent & operator=(bnet::UgcContent &&);
    const char * GetContentId() const;
    const char * GetName() const;
    const char * GetDescription() const;
    const char * GetProduct() const;
    const char * GetPublished() const;
    const char * GetUpdated() const;
    const bnet::_impl::FixedVector<bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator<char> >, 40, 1, bnet::_impl::StdAllocator<bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator<char> > > > & GetCategories() const;
    const bnet::_impl::FixedVector<bnet::_impl::FixedString<10, 1, 1, bnet::_impl::StdAllocator<char> >, 16, 1, bnet::_impl::StdAllocator<bnet::_impl::FixedString<10, 1, 1, bnet::_impl::StdAllocator<char> > > > & GetRequiredMods() const;
    const bnet::_impl::FixedVector<bnet::_impl::FixedString<128, 1, 1, bnet::_impl::StdAllocator<char> >, 16, 1, bnet::_impl::StdAllocator<bnet::_impl::FixedString<128, 1, 1, bnet::_impl::StdAllocator<char> > > > & GetRequiredDlc() const;
    const char * GetLanguage() const;
    const bnet::_impl::FixedVector<bnet::Platform, 10, 1, bnet::_impl::StdAllocator<bnet::Platform> > & GetPlatforms() const;
    int GetEntitlementId() const;
    const char * GetAuthorId() const;
    const char * GetUsername() const;
    int GetViewCount() const;
    int GetFollowerCount() const;
    int GetLikeCount() const;
    float GetRating() const;
    int GetRatingCount() const;
    bool HasFile() const;
    unsigned __int64 GetFileSize() const;
    int GetProjectId() const;
    int GetBranchId() const;
    int GetVersion() const;
    bool IsPublished() const;
    bool IsSubscribed() const;
    bool IsPublic() const;
    bool CanMarkAsPublic() const;
    const char * GetMarkPublicDate() const;
    bool IsWorkInProgress() const;
    int GetTotalDownloadCount() const;
    int GetWeekDownloadCount() const;
    bnet::AsyncOperationProxy Download(const bnet::User &, unsigned char *, unsigned __int64, const bnet::Callback<bnet::UniquePtr<bnet::FileChunk>, bnet::HttpResponseInfo> &) const;
    bool HasPreview() const;
    unsigned __int64 GetPreviewSize() const;
    const char * GetUrlPreview() const;
    bnet::AsyncOperationProxy DownloadPreview(const bnet::User &, unsigned char *, unsigned __int64, const bnet::Callback<bnet::UniquePtr<bnet::FileChunk>, bnet::HttpResponseInfo> &) const;
    bool IsBrief() const;
    const bnet::_impl::FixedVector<bnet::MediaImage, 10, 1, bnet::_impl::StdAllocator<bnet::MediaImage> > & GetMediaImages() const;
    const bnet::MediaImage * FindMediaImage(const char *) const;
    const bnet::_impl::FixedVector<bnet::MediaLink, 10, 1, bnet::_impl::StdAllocator<bnet::MediaLink> > & GetMediaLinks() const;
    const bnet::MediaLink * FindMediaLink(const char *) const;
    const bnet::_impl::FixedVector<bnet::UgcReleaseNote, 10, 1, bnet::_impl::StdAllocator<bnet::UgcReleaseNote> > & GetReleaseNotes() const;
    bnet::ArrayView<bnet::Platform> GetPublicPlatforms() const;
    bnet::ArrayView<bnet::Platform> GetPrivatePlatforms() const;
    bool IsCreationClubContent() const;
    int GetCreationClubCatalogItemId() const;
    bool HasPrice() const;
    const bnet::VCCS::Price * GetPrice(const char * externalCurrencyId) const;
    const bnet::VCCS::Price * GetPrice(bnet::VCCS::Currency::Id externalCurrencyId) const;
    bnet::ArrayView<bnet::VCCS::Price> GetPrices() const;
    bool IsBundle() const;
private:
    bnet::_impl::FixedString<10, 1, 1, bnet::_impl::StdAllocator<char> > & GetRefContentId();
    bnet::_impl::FixedString<128, 1, 1, bnet::_impl::StdAllocator<char> > & GetRefName();
    bnet::_impl::FixedString<512, 1, 0, bnet::_impl::StdAllocator<char> > & GetRefDescription();
    bnet::_impl::FixedString<128, 1, 1, bnet::_impl::StdAllocator<char> > & GetRefProduct();
    bnet::_impl::FixedString<33, 1, 1, bnet::_impl::StdAllocator<char> > & GetRefPublished();
    bnet::_impl::FixedString<33, 1, 1, bnet::_impl::StdAllocator<char> > & GetRefUpdated();
    void AddCategory(bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator<char> > &&);
    void AddRequiredMod(bnet::_impl::FixedString<10, 1, 1, bnet::_impl::StdAllocator<char> > &&);
    void AddRequiredDlc(bnet::_impl::FixedString<128, 1, 1, bnet::_impl::StdAllocator<char> > &&);
    void AddPlatform(bnet::Platform);
    bnet::_impl::FixedString<50, 1, 1, bnet::_impl::StdAllocator<char> > & GetRefLanguage();
    void SetEntitlementId(int);
    bnet::_impl::FixedString<40, 1, 1, bnet::_impl::StdAllocator<char> > & GetRefAuthorId();
    bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator<char> > & GetRefUsername();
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
    bnet::_impl::FixedString<256, 1, 1, bnet::_impl::StdAllocator<char> > & GetRefUrlPreview();
    void SetTotalDownloadCount(int);
    void SetWeekDownloadCount(int);
    void SetIsBrief(bool);
    bnet::_impl::FixedVector<bnet::MediaImage, 10, 1, bnet::_impl::StdAllocator<bnet::MediaImage> > & GetMediaImagesInternal();
    bnet::_impl::FixedVector<bnet::MediaLink, 10, 1, bnet::_impl::StdAllocator<bnet::MediaLink> > & GetMediaLinksInternal();
    bnet::_impl::FixedVector<bnet::UgcReleaseNote, 10, 1, bnet::_impl::StdAllocator<bnet::UgcReleaseNote> > & GetRefReleaseNotes();
    void AssertDetailed() const;
    bnet::_impl::FixedString<10, 1, 1, bnet::_impl::StdAllocator<char> > m_contentId;  // 0x0
    bnet::_impl::FixedString<128, 1, 1, bnet::_impl::StdAllocator<char> > m_name;  // 0x30
    bnet::_impl::FixedString<512, 1, 0, bnet::_impl::StdAllocator<char> > m_description;  // 0xd0
    bnet::_impl::FixedString<128, 1, 1, bnet::_impl::StdAllocator<char> > m_product;  // 0x2f0
    bnet::_impl::FixedString<33, 1, 1, bnet::_impl::StdAllocator<char> > m_published;  // 0x390
    bnet::_impl::FixedString<33, 1, 1, bnet::_impl::StdAllocator<char> > m_updated;  // 0x3d8
    bnet::_impl::FixedVector<bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator<char> >, 40, 1, bnet::_impl::StdAllocator<bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator<char> > > > m_categories;  // 0x420
    bnet::_impl::FixedVector<bnet::_impl::FixedString<10, 1, 1, bnet::_impl::StdAllocator<char> >, 16, 1, bnet::_impl::StdAllocator<bnet::_impl::FixedString<10, 1, 1, bnet::_impl::StdAllocator<char> > > > m_requiredMods;  // 0x1340
    bnet::_impl::FixedVector<bnet::_impl::FixedString<128, 1, 1, bnet::_impl::StdAllocator<char> >, 16, 1, bnet::_impl::StdAllocator<bnet::_impl::FixedString<128, 1, 1, bnet::_impl::StdAllocator<char> > > > m_requiredDlc;  // 0x1660
    bnet::_impl::FixedString<50, 1, 1, bnet::_impl::StdAllocator<char> > m_language;  // 0x2080
    bnet::_impl::FixedVector<bnet::Platform, 10, 1, bnet::_impl::StdAllocator<bnet::Platform> > m_platforms;  // 0x20d8
    int m_entitlementId;  // 0x2120
    bnet::_impl::FixedString<40, 1, 1, bnet::_impl::StdAllocator<char> > m_authorId;  // 0x2128
    bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator<char> > m_username;  // 0x2170
    int m_projectId;  // 0x21d0
    int m_branchId;  // 0x21d4
    int m_version;  // 0x21d8
    unsigned __int64 m_fileSize;  // 0x21e0
    bnet::_impl::FixedString<256, 1, 1, bnet::_impl::StdAllocator<char> > m_urlPreview;  // 0x21e8
    unsigned __int64 m_previewSize;  // 0x2308
    int m_viewCount;  // 0x2310
    int m_followerCount;  // 0x2314
    int m_likeCount;  // 0x2318
    float m_rating;  // 0x231c
    int m_ratingCount;  // 0x2320
    bool m_isPublished;  // 0x2324
    bool m_isSubscribed;  // 0x2325
    bool m_isPublic;  // 0x2326
    bool m_canBeMarkedPublic;  // 0x2327
    bnet::_impl::FixedString<33, 1, 1, bnet::_impl::StdAllocator<char> > m_canBeMarkedPublicDate;  // 0x2328
    bool m_isWip;  // 0x2370
    int m_downloadCount;  // 0x2374
    int m_weekDownloadCount;  // 0x2378
    bool m_isBrief;  // 0x237c
    bnet::_impl::FixedVector<bnet::MediaImage, 10, 1, bnet::_impl::StdAllocator<bnet::MediaImage> > m_mediaImages;  // 0x2380
    bnet::_impl::FixedVector<bnet::MediaLink, 10, 1, bnet::_impl::StdAllocator<bnet::MediaLink> > m_mediaLinks;  // 0x5500
    bnet::_impl::FixedVector<bnet::UgcReleaseNote, 10, 1, bnet::_impl::StdAllocator<bnet::UgcReleaseNote> > m_releaseNotes;  // 0x66a0
    bnet::_impl::FixedVector<bnet::Platform, 10, 1, bnet::_impl::StdAllocator<bnet::Platform> > m_publicPlatforms;  // 0x86a0
    bnet::_impl::FixedVector<bnet::Platform, 10, 1, bnet::_impl::StdAllocator<bnet::Platform> > m_privatePlatforms;  // 0x86e8
    bool m_cc_isCreationClubContent;  // 0x8730
    int m_cc_catalogItemId;  // 0x8734
    bnet::_impl::FixedVector<bnet::VCCS::Price, 8, 1, bnet::_impl::StdAllocator<bnet::VCCS::Price> > m_priceList;  // 0x8738
    bool m_isBundle;  // 0xbfd8
};

}  // namespace bnet
