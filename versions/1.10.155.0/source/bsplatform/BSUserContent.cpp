#include <stdlib.h>
#include <string.h>
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/win32/bsstring_win32.h"
#include "bsplatform/bsplatformenums.h"
#include "bsplatform/bsusercontent.h"

namespace BSPlatform {

bool BSUserContent::IsDownloadable() const {
    bool bResult = false;
    if (iProjectId != -1 && iBranchId != -1 && uiFileSize > 0)
        bResult = true;
    return bResult;
}

}  // namespace BSPlatform

void BSPlatform::BSUserContent::SetContentIdString(const char *apContentId) {
    if (apContentId && *apContentId) {
        sContentId.Set(apContentId, 0);
        iContentId = BSstrtol(apContentId, 0, 10);
        return;
    }
    sContentId.Set("", 0);
    iContentId = 0;
}

namespace BSPlatform {

unsigned __int64 BSUserContent::GetDetailedImageSize(unsigned int auiImage) const {
    if (auiImage < DetailedImages.QSize())
        return DetailedImages[auiImage].QSize();
    return 0;
}

void BSUserContent::GetPlatforms(BSTArray<BNetPlatform, BSTArrayHeapAllocator> &arPlatformsOut) const {
    Platforms.CopyTo(arPlatformsOut);
}

}  // namespace BSPlatform

void BSPlatform::BSUserContent::ClearPlatforms() {
    Platforms.Clear(true);
}

namespace BSPlatform {

void BSUserContent::GetCategories(BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> &arCategoriesOut) const {
    Categories.CopyTo(arCategoriesOut);
}

void BSUserContent::GetRequiredMods(BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>,
                                    BSTArrayHeapAllocator> &apRequiredModsOut) const {
    RequiredMods.CopyTo(apRequiredModsOut);
}

void BSUserContent::GetRequiredDLC(BSTArray<BSUserContent::DLC, BSTArrayHeapAllocator> &arRequiredDLCOut) const {
    RequiredDLC.CopyTo(arRequiredDLCOut);
}

}  // namespace BSPlatform

void BSPlatform::BSUserContent::ClearRequiredDLC() {
    RequiredDLC.Clear(true);
}

BSPlatform::BSUserContent &BSPlatform::BSUserContent::operator=(const BSPlatform::BSUserContent &rhs) {
    if (this != &rhs) {
        bIsBrief = rhs.bIsBrief;
        sTitle = rhs.sTitle;
        sDescription = rhs.sDescription;
        sAuthorName = rhs.sAuthorName;
        sAuthorId = rhs.sAuthorId;
        sContentId = rhs.sContentId;
        iContentId = rhs.iContentId;
        iEntitlementId = rhs.iEntitlementId;
        bIsPublished = rhs.bIsPublished;
        bIsPublic = rhs.bIsPublic;
        bIsWIP = rhs.bIsWIP;
        sLastUpdated = rhs.sLastUpdated;
        iProjectId = rhs.iProjectId;
        iBranchId = rhs.iBranchId;
        iVersion = rhs.iVersion;
        uiFileSize = rhs.uiFileSize;
        fRating = rhs.fRating;
        iRatingCount = rhs.iRatingCount;
        iViewCount = rhs.iViewCount;
        iLikeCount = rhs.iLikeCount;
        iFollowerCount = rhs.iFollowerCount;
        iTotalDownloadCount = rhs.iTotalDownloadCount;
        iWeekDownloadCount = rhs.iWeekDownloadCount;
        PreviewImage = rhs.PreviewImage;
        rhs.DetailedImages.CopyTo(DetailedImages);
        rhs.Platforms.CopyTo(Platforms);
        rhs.Categories.CopyTo(Categories);
        rhs.RequiredMods.CopyTo(RequiredMods);
        rhs.RequiredDLC.CopyTo(RequiredDLC);
        rhs.ReleaseNotes.CopyTo(ReleaseNotes);
    }
    return *this;
}

namespace BSPlatform {

void BSUserContent::ReleaseNote::Clear() {
    sDescription.Set("", 0);
    sVersionName.Set("", 0);
    sPublished.Set("", 0);
    sUpdated.Set("", 0);
    sId.Set("", 0);
    iVersion = 0;
}

}  // namespace BSPlatform

BSPlatform::BSUserContent::DLC BSPlatform::BSUserContent::ConvertDLC(const char *apDLC) const {
    DLC eresult = UGC_DLC_NONE;
    if (apDLC && *apDLC) {
        if (!BSstricmp(apDLC, "automatron"))
            return UGC_AUTOMATRON;
        if (!BSstricmp(apDLC, "wasteland_workshop"))
            return UGC_WASTELAND_WORKSHOP;
        if (!BSstricmp(apDLC, "far_harbor"))
            return UGC_FAR_HARBOR;
        if (!BSstricmp(apDLC, "contraptions"))
            return UGC_CONTRAPTIONS;
        if (!BSstricmp(apDLC, "vault-tec"))
            return UGC_VAULT_TEC;
        if (!BSstricmp(apDLC, "nuka-world"))
            eresult = UGC_NUKA_WORLD;
    }
    return eresult;
}

namespace BSPlatform {

unsigned __int64 BSCreation::GetDetailedImageSize(unsigned int auiImage) const {
    if (auiImage < DetailedImages.QSize())
        return DetailedImages[auiImage].QSize();
    return 0;
}

void BSCreation::GetCategories(BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> &arCategoriesOut) const {
    Categories.CopyTo(arCategoriesOut);
}

}  // namespace BSPlatform

void BSPlatform::BSCreation::SetContentIdString(const char *apContentId) {
    if (apContentId && *apContentId) {
        sContentId.Set(apContentId, 0);
        iContentId = BSstrtol(apContentId, 0, 10);
    } else {
        sContentId.Set("", 0);
        iContentId = 0;
    }
}

namespace BSPlatform {

bool BSCreation::IsDownloadable() const {
    bool bResult = false;
    if (iProjectId != -1 && iBranchId != -1 && uiFileSize > 0)
        bResult = true;
    return bResult;
}

void BSSearchParams::GetCategories(BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>,
                                   BSTArrayHeapAllocator> &arCategoriesOut) const {
    Categories.CopyTo(arCategoriesOut);
}

void BSSearchParams::Clear() {
    iPage = 0;
    iCount = 0;
    eSearchOrder = BNET_UNORDERED;
    sSearchText.Set("", 0);
    sSearchAuthor.Set("", 0);
    ClearCategories();
}

}  // namespace BSPlatform
