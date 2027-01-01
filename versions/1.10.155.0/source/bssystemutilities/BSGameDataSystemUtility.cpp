#include "bscore/bstarray.h"
#include "bssystem/bsfixedstring.h"
#include "bssystemutilities/bsgamedatasystemutility.h"

namespace { void ReadInCCList(); }
namespace { extern BSTArray<BSFixedString, BSTArrayHeapAllocator> CCFileNamesA; }
namespace { extern const char *pDLCMasterFileNamesA[7]; }

void BSGameDataSystemUtility::Initialize() {
    DoDestroy();
    DoInitialize();
    ReadInCCList();
}

void BSGameDataSystemUtility::Destroy() {
    DoDestroy();
}

void BSGameDataSystemUtility::CheckSpace(int aiRequestSize) {
    if (!bIsActive) {
        bIsActive = true;
        DoCheckSpace(aiRequestSize);
        bIsActive = false;
    }
}

void BSGameDataSystemUtility::DataInit(int aiRequestSize) {
    if (!bIsActive) {
        bIsActive = true;
        DoDataInit(aiRequestSize);
        bIsActive = false;
    }
}

const char *BSGameDataSystemUtility::QCacheDrivePartitionPrefix(unsigned int auiPartitionIndex) const {
    if (pcCacheDrivePartitionPrefixesA && auiPartitionIndex < uiNumCacheDrivePartitions)
        return pcCacheDrivePartitionPrefixesA[auiPartitionIndex];
    return 0;
}

unsigned int BSGameDataSystemUtility::GetCCFileCount() {
    return CCFileNamesA.QSize();
}

const char *BSGameDataSystemUtility::GetCCFile(unsigned int aIndex) {
    if (aIndex < CCFileNamesA.QSize())
        return CCFileNamesA[aIndex].QString();
    return 0;
}

bool BSGameDataSystemUtility::IsDLCMasterOrCCFile(const char *apFilename) {
    return IsDLCMasterFile(apFilename) || IsCCFile(apFilename);
}

const char *BSGameDataSystemUtility::GetDLCMasterFile(unsigned int aIndex) {
    if (aIndex < 7)
        return pDLCMasterFileNamesA[aIndex];
    return "";
}
