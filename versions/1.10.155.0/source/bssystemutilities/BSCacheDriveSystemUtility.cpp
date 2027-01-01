#include "bssystemutilities/bscachedrivesystemutility.h"

BSCacheDriveSystemUtility::BSCacheDriveSystemUtility() : pcPartitionPrefixesA(0), uiNumPartitions(0),
                                                     eCacheDriveStatus_(CACHEDRIVE_STATUS_NOT_READY), bIsActive(false),
                                                     bClearOnInit(false) {}

BSCacheDriveSystemUtility::~BSCacheDriveSystemUtility() {}

const char *BSCacheDriveSystemUtility::QPartitionPrefix(unsigned int auiPartitionIndex) const {
    if (pcPartitionPrefixesA && auiPartitionIndex < uiNumPartitions)
        return pcPartitionPrefixesA[auiPartitionIndex];
    return 0;
}

void BSCacheDriveSystemUtility::Destroy() {
    DoDestroy();
}
