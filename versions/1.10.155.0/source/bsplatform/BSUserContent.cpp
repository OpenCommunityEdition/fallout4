#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bsplatform/bsusercontent.h"

namespace BSPlatform {

bool BSUserContent::IsDownloadable() const {
    bool bResult = false;
    if (iProjectId != -1 && iBranchId != -1 && uiFileSize > 0)
        bResult = true;
    return bResult;
}

unsigned __int64 BSUserContent::GetDetailedImageSize(unsigned int auiImage) const {
    if (auiImage < DetailedImages.QSize())
        return DetailedImages[auiImage].QSize();
    return 0;
}

void BSUserContent::GetPlatforms(BSTArray<BNetPlatform, BSTArrayHeapAllocator> &arPlatformsOut) const {
    Platforms.CopyTo(arPlatformsOut);
}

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

void BSUserContent::ReleaseNote::Clear() {
    sDescription.Set("", 0);
    sVersionName.Set("", 0);
    sPublished.Set("", 0);
    sUpdated.Set("", 0);
    sId.Set("", 0);
    iVersion = 0;
}

unsigned __int64 BSCreation::GetDetailedImageSize(unsigned int auiImage) const {
    if (auiImage < DetailedImages.QSize())
        return DetailedImages[auiImage].QSize();
    return 0;
}

void BSCreation::GetCategories(BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> &arCategoriesOut) const {
    Categories.CopyTo(arCategoriesOut);
}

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
