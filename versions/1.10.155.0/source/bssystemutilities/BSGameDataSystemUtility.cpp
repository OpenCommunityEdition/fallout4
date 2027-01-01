#include "bssystemutilities/bsgamedatasystemutility.h"

const char *BSGameDataSystemUtility::QCacheDrivePartitionPrefix(unsigned int auiPartitionIndex) const {
    if (pcCacheDrivePartitionPrefixesA && auiPartitionIndex < uiNumCacheDrivePartitions)
        return pcCacheDrivePartitionPrefixesA[auiPartitionIndex];
    return 0;
}
