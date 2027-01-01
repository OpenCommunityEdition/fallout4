#pragma once
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bsplatform/bsplatformenums.h"

class BSTArrayHeapAllocator;
template <class T, int U> class DynamicMemoryManagementPol;
namespace BSPlatform { class BNetImage; class BSCreation; class BSUserContent; }
namespace bnet { class UgcContent; class UgcReleaseNote; }

namespace BSPlatform {

class BNetImage {
public:
    BNetImage(const char * apImageURL, unsigned __int64 auiImageSize);
    BNetImage();
    const char *QURL() const { return sImageURL.QString(); }
    void SetURL(const char * apURL) { sImageURL.Set(apURL, 0); }
    unsigned __int64 QSize() const { return uiImageSize; }
    void SetSize(unsigned __int64 auiSize) { uiImageSize = auiSize; }
    void Clear() {
        sImageURL.Set("", 0);
        uiImageSize = 0;
    }
private:
    BSStringT<char, -1, DynamicMemoryManagementPol> sImageURL;  // 0x0
    unsigned __int64 uiImageSize;  // 0x10
};

class BSUserContent {
public:
    enum AbuseType {
        UGC_GENERAL_ABUSE,
        UGC_OFFENSIVE_CONTENT,
        UGC_MALICIOUS_CONTENT,
        UGC_HARASSMENT,
        UGC_PIRACY_OR_STOLEN,
        UGC_BAD_NAME,
        UGC_SPAM,
        UGC_MISPLACED,
        UGC_ABUSE_COUNT,
    };
    enum DLC {
        UGC_DLC_NONE,
        UGC_AUTOMATRON,
        UGC_WASTELAND_WORKSHOP,
        UGC_FAR_HARBOR,
        UGC_CONTRAPTIONS,
        UGC_VAULT_TEC,
        UGC_NUKA_WORLD,
    };
    class ReleaseNote {
    public:
        ReleaseNote(const bnet::UgcReleaseNote & arReleaseNote);
        ReleaseNote() : iVersion(0) {}
        const char *QDescription() const { return sDescription.QString(); }
        const char *QVersionName() const { return sVersionName.QString(); }
        const char *QPublishedDate() const { return sPublished.QString(); }
        const char *QUpdatedDate() const { return sUpdated.QString(); }
        void SetReleaseNote(const bnet::UgcReleaseNote & arReleaseNote);
        void Clear();
    private:
        BSStringT<char, -1, DynamicMemoryManagementPol> sDescription;  // 0x0
        BSStringT<char, -1, DynamicMemoryManagementPol> sVersionName;  // 0x10
        BSStringT<char, -1, DynamicMemoryManagementPol> sPublished;  // 0x20
        BSStringT<char, -1, DynamicMemoryManagementPol> sUpdated;  // 0x30
        BSStringT<char, -1, DynamicMemoryManagementPol> sId;  // 0x40
        int iVersion;  // 0x50
    };
    BSUserContent(const bnet::UgcContent & arContent);
    BSUserContent();
    bool IsBrief() const;
    bool IsDownloadable() const;
    const char *QTitle() const { return sTitle.QString(); }
    void SetTitle(const char *);
    const char *QDescription() const { return sDescription.QString(); }
    void SetDescription(const char *);
    const char *QAuthorName() const { return sAuthorName.QString(); }
    const char * QAuthorId() const;
    const char *QContentIdString() const { return sContentId.QString(); }
    void SetContentIdString(const char * apContentId);
    int QContentId() const;
    int QEntitlementId() const;
    bool IsPublished() const;
    bool IsPublic() const;
    bool IsWIP() const { return bIsWIP; }
    void SetWIP(bool);
    const char * QLastUpdated() const;
    int QProjectId() const { return iProjectId; }
    int QBranchId() const { return iBranchId; }
    int QVersion() const { return iVersion; }
    unsigned __int64 QFileSize() const { return uiFileSize; }
    void AddPlatform(BSPlatform::BNetPlatform aPlatform);
    void RemovePlatform(BSPlatform::BNetPlatform aPlatform);
    void GetPlatforms(BSTArray<BSPlatform::BNetPlatform, BSTArrayHeapAllocator> & arPlatformsOut) const;
    void ClearPlatforms();
    void AddCategory(const char * apCategory);
    void RemoveCategory(const char * apCategory);
    void GetCategories(BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> & arCategoriesOut) const;
    void ClearCategories();
    void AddRequiredMod(const char * apRequiredMod);
    void RemoveRequiredMod(const char * apRequiredMod);
    void GetRequiredMods(BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> & apRequiredModsOut) const;
    void ClearRequiredMods();
    void AddRequiredDLC(BSPlatform::BSUserContent::DLC aRequiredDLC);
    void RemoveRequiredDLC(BSPlatform::BSUserContent::DLC aRequiredDLC);
    void GetRequiredDLC(BSTArray<BSPlatform::BSUserContent::DLC, BSTArrayHeapAllocator> & arRequiredDLCOut) const;
    void ClearRequiredDLC();
    float QRating() const { return fRating; }
    int QRatingCount() const { return iRatingCount; }
    int QViewCount() const;
    int QLikeCount() const;
    int QFollowerCount() const { return iFollowerCount; }
    int QTotalDownloadCount() const { return iTotalDownloadCount; }
    int QWeekDownloadCount() const;
    const char *QPreviewImageURL() const { return PreviewImage.QURL(); }
    unsigned __int64 QPreviewImageSize() const { return PreviewImage.QSize(); }
    unsigned int QNumDetailedImages() const { return DetailedImages.QSize(); }
    const char * GetDetailedImageURL(unsigned int auiImage) const;
    unsigned __int64 GetDetailedImageSize(unsigned int auiImage) const;
    unsigned int QNumReleaseNotes() const;
    const char * GetReleaseNoteDescription(unsigned int auiReleaseNote) const;
    const char * GetReleaseNoteVersion(unsigned int auiReleaseNote) const;
    const char * GetReleaseNotePublishedDate(unsigned int auiReleaseNote) const;
    const char * GetReleaseNoteUpdatedDate(unsigned int auiReleaseNote) const;
    void SetContent(const bnet::UgcContent & arContent);
    void Clear();
    BSPlatform::BSUserContent & operator=(const BSPlatform::BSUserContent & rhs);
private:
    BSPlatform::BSUserContent::DLC ConvertDLC(const char * apDLC) const;
    bool bIsBrief;  // 0x0
    BSStringT<char, -1, DynamicMemoryManagementPol> sTitle;  // 0x8
    BSStringT<char, -1, DynamicMemoryManagementPol> sDescription;  // 0x18
    BSStringT<char, -1, DynamicMemoryManagementPol> sAuthorName;  // 0x28
    BSStringT<char, -1, DynamicMemoryManagementPol> sAuthorId;  // 0x38
    BSStringT<char, -1, DynamicMemoryManagementPol> sContentId;  // 0x48
    int iContentId;  // 0x58
    int iEntitlementId;  // 0x5c
    bool bIsPublished;  // 0x60
    bool bIsPublic;  // 0x61
    bool bIsWIP;  // 0x62
    BSStringT<char, -1, DynamicMemoryManagementPol> sLastUpdated;  // 0x68
    int iProjectId;  // 0x78
    int iBranchId;  // 0x7c
    int iVersion;  // 0x80
    unsigned __int64 uiFileSize;  // 0x88
    float fRating;  // 0x90
    int iRatingCount;  // 0x94
    int iViewCount;  // 0x98
    int iLikeCount;  // 0x9c
    int iFollowerCount;  // 0xa0
    int iTotalDownloadCount;  // 0xa4
    int iWeekDownloadCount;  // 0xa8
    BSPlatform::BNetImage PreviewImage;  // 0xb0
    BSTArray<BSPlatform::BNetImage, BSTArrayHeapAllocator> DetailedImages;  // 0xc8
    BSTArray<BSPlatform::BNetPlatform, BSTArrayHeapAllocator> Platforms;  // 0xe0
    BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> Categories;  // 0xf8
    BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> RequiredMods;  // 0x110
    BSTArray<BSPlatform::BSUserContent::DLC, BSTArrayHeapAllocator> RequiredDLC;  // 0x128
    BSTArray<BSPlatform::BSUserContent::ReleaseNote, BSTArrayHeapAllocator> ReleaseNotes;  // 0x140
};

class BSCreation {
public:
    BSCreation(const bnet::UgcContent & arContent);
    BSCreation();
    bool IsBrief() const;
    bool IsOwned() const { return bIsOwned; }
    void SetIsOwned(bool abIsOwned) { bIsOwned = abIsOwned; }
    bool IsBundle() const { return bIsBundle; }
    void SetBundle(bool);
    const char *QTitle() const { return sTitle.QString(); }
    void SetTitle(const char *);
    const char *QDescription() const { return sDescription.QString(); }
    void SetDescription(const char *);
    const char *QAuthorName() const { return sAuthorName.QString(); }
    void SetAuthorName(const char *);
    const char *QAuthorEmail() const { return sAuthorEmail.QString(); }
    void SetAuthorEmail(const char *);
    const char *QPreviewImageURL() const { return PreviewImage.QURL(); }
    unsigned __int64 QPreviewImageSize() const { return PreviewImage.QSize(); }
    unsigned int QNumDetailedImages() const { return DetailedImages.QSize(); }
    const char * GetDetailedImageURL(unsigned int auiImage) const;
    unsigned __int64 GetDetailedImageSize(unsigned int auiImage) const;
    BSPlatform::BNetPlatform QPlatform() const { return Platform; }
    void SetPlatform(BSPlatform::BNetPlatform);
    void AddCategory(const char * apCategory);
    void RemoveCategory(const char * apCategory);
    void GetCategories(BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> & arCategoriesOut) const;
    void ClearCategories();
    const char *QContentIdString() const { return sContentId.QString(); }
    void SetContentIdString(const char * apContentId);
    int QContentId() const;
    int QEntitlementId() const;
    const char *QCatalogItemId() const { return sCatalogItemId.QString(); }
    bool IsPublished() const;
    bool IsPublic() const;
    bool IsDownloadable() const;
    const char * QLastUpdated() const;
    int QProjectId() const { return iProjectId; }
    int QBranchId() const { return iBranchId; }
    int QVersion() const { return iVersion; }
    unsigned __int64 QFileSize() const { return uiFileSize; }
    bool IsOnSale() const { return bOnSale; }
    unsigned int QPriceId() const { return uiPriceId; }
    unsigned __int64 QOrignialPrice() const { return uiOriginalPrice; }
    unsigned __int64 QCurrentPrice() const { return uiCurrentPrice; }
    void SetCreation(const bnet::UgcContent & arContent);
    void Clear();
    BSPlatform::BSCreation & operator=(const BSPlatform::BSCreation & rhs);
private:
    bool bIsBrief;  // 0x0
    bool bIsOwned;  // 0x1
    bool bIsBundle;  // 0x2
    BSStringT<char, -1, DynamicMemoryManagementPol> sTitle;  // 0x8
    BSStringT<char, -1, DynamicMemoryManagementPol> sDescription;  // 0x18
    BSStringT<char, -1, DynamicMemoryManagementPol> sAuthorName;  // 0x28
    BSStringT<char, -1, DynamicMemoryManagementPol> sAuthorEmail;  // 0x38
    BSPlatform::BNetImage PreviewImage;  // 0x48
    BSTArray<BSPlatform::BNetImage, BSTArrayHeapAllocator> DetailedImages;  // 0x60
    BSPlatform::BNetPlatform Platform;  // 0x78
    BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> Categories;  // 0x80
    BSStringT<char, -1, DynamicMemoryManagementPol> sContentId;  // 0x98
    int iContentId;  // 0xa8
    int iEntitlementId;  // 0xac
    BSStringT<char, -1, DynamicMemoryManagementPol> sCatalogItemId;  // 0xb0
    bool bIsPublished;  // 0xc0
    bool bIsPublic;  // 0xc1
    BSStringT<char, -1, DynamicMemoryManagementPol> sLastUpdated;  // 0xc8
    int iProjectId;  // 0xd8
    int iBranchId;  // 0xdc
    int iVersion;  // 0xe0
    unsigned __int64 uiFileSize;  // 0xe8
    bool bOnSale;  // 0xf0
    unsigned int uiPriceId;  // 0xf4
    unsigned __int64 uiOriginalPrice;  // 0xf8
    unsigned __int64 uiCurrentPrice;  // 0x100
};

class BSSearchParams {
public:
    enum SearchOrder {
        BNET_UNORDERED,
        BNET_MOST_POPULAR_ALL_TIME,
        BNET_MOST_POPULAR_DAY,
        BNET_MOST_POPULAR_WEEK,
        BNET_MOST_POPULAR_MONTH,
        BNET_MOST_DOWNLOADED_ALL_TIME,
        BNET_MOST_FOLLOWED_ALL_TIME,
        BNET_MOST_FOLLOWED_DAY,
        BNET_MOST_FOLLOWED_WEEK,
        BNET_MOST_FOLLOWED_MONTH,
        BNET_HIGHEST_RATED_ALL_TIME,
        BNET_HIGHEST_RATED_DAY,
        BNET_HIGHEST_RATED_WEEK,
        BNET_HIGHEST_RATED_MONTH,
        BNET_DATE_PUBLISHED,
        BNET_DATE_UPDATED,
        BNET_ALPHABETICAL,
    };
    BSSearchParams() : iPage(1), iCount(500), eSearchOrder(BNET_UNORDERED) {}
    int QPage() const { return iPage; }
    void SetPage(int aiPage) { iPage = aiPage > 0 ? aiPage : 1; }
    int QCount() const { return iCount; }
    void SetCount(int aiCount) { iCount = aiCount > 0 ? aiCount : 1; }
    BSPlatform::BSSearchParams::SearchOrder QSearchOrder() const { return eSearchOrder; }
    void SetSearchOrder(BSPlatform::BSSearchParams::SearchOrder aeSearchOrder) { eSearchOrder = aeSearchOrder; }
    const char *QSearchText() const { return sSearchText.QString(); }
    void SetSearchText(const char * apSearchText) { sSearchText.Set(apSearchText, 0); }
    const char *QSearchAuthor() const { return sSearchAuthor.QString(); }
    void SetSearchAuthor(const char *);
    void AddCategory(const char * apCategory);
    void GetCategories(BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> & arCategoriesOut) const;
    void ClearCategories();
    void Clear();
    static const int DEFAULT_NUM_RESULTS;
private:
    int iPage;  // 0x0
    int iCount;  // 0x4
    BSPlatform::BSSearchParams::SearchOrder eSearchOrder;  // 0x8
    BSStringT<char, -1, DynamicMemoryManagementPol> sSearchText;  // 0x10
    BSStringT<char, -1, DynamicMemoryManagementPol> sSearchAuthor;  // 0x20
    BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> Categories;  // 0x30
};

}  // namespace BSPlatform
