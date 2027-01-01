#include <string.h>
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bsresource/bsresourceloosefiles.h"
#include "bssystem/bsfixedstring.h"
#include "bssystemutilities/bsgamedatasystemutility.h"

namespace { extern const char *pDLCMasterFileNamesA[7]; }
namespace { extern const char *pDLCTitlesA[7]; }
namespace { void ReadInCCList(); }
namespace { extern BSTArray<BSFixedString, BSTArrayHeapAllocator> CCFileNamesA; }

namespace {

BSTArray<BSFixedString, BSTArrayHeapAllocator> CCFileNamesA;

}  // namespace

BSGameDataSystemUtility::BSGameDataSystemUtility() : bBootCheck(false), bIsActive(false), bNewGameData(false),
    eGameDataStatus_(GAMEDATA_STATUS_NOT_READY), _TotalModSpaceKB(0), uiErrNeedSizeKB(0), pcCacheDrivePartitionPrefixesA(0),
    uiNumCacheDrivePartitions(0), uiAppType(0), uiAttributes(0), bPatchBoot(false), DLCNewlyInstalled(false),
    UnreservedDLCLocationsIndex(0) {
    cGameDataDir[0] = '\0';
    cModsStagingDirectory[0] = '\0';
    cTempDownloadDirectory[0] = '\0';
    BSResource::LooseFileLocation **ppLocation = DLCLocations;
    BSResource::LooseFileLocation **ppEnd = &ppLocation[7];
    for (; ppLocation != ppEnd; ++ppLocation)
        *ppLocation = 0;
}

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

namespace {

unsigned int GetIndexForDLCFilename(const char *apFilename) {
    int iValue = -1;
    unsigned int retval = 0;
    do {
        if (retval >= 7)
            break;
        if (!BSstricmp(pDLCMasterFileNamesA[retval], apFilename))
            iValue = retval;
        ++retval;
    } while (iValue == -1);
    return iValue;
}

}  // namespace

unsigned int BSGameDataSystemUtility::GetCCFileCount() {
    return CCFileNamesA.QSize();
}

const char *BSGameDataSystemUtility::GetCCFile(unsigned int aIndex) {
    if (aIndex < CCFileNamesA.QSize())
        return CCFileNamesA[aIndex].QString();
    return 0;
}

bool BSGameDataSystemUtility::IsDLCMasterFile(const char *apESMname) {
    int found = -1;
    unsigned int i = 0;
    do {
        if (i >= 7)
            break;
        const char *entry = pDLCMasterFileNamesA[i];
        if (!BSstricmp(entry, apESMname))
            found = i;
        ++i;
    } while (found == -1);
    return found != -1;
}

bool BSGameDataSystemUtility::IsDLCMasterOrCCFile(const char *apFilename) {
    return IsDLCMasterFile(apFilename) || IsCCFile(apFilename);
}

const char *BSGameDataSystemUtility::GetDLCMasterFile(unsigned int aIndex) {
    if (aIndex < 7)
        return pDLCMasterFileNamesA[aIndex];
    return "";
}

const char *BSGameDataSystemUtility::GetDLCTitleForDLCMasterFile(const char *apMasterFileName) {
    unsigned int retval = 0xFFFFFFFF;
    unsigned int i = 0;
    do {
        if (i >= 7)
            break;
        if (!BSstricmp(pDLCMasterFileNamesA[i], apMasterFileName))
            retval = i;
        ++i;
    } while (retval == 0xFFFFFFFF);
    if (retval < 7)
        return pDLCTitlesA[retval];
    return 0;
}
