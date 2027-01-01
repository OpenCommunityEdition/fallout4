#include "bssystemutilities/bscachedrivesystemutility.h"

BSCacheDriveSystemUtility &BSCacheDriveSystemUtility::QInstance() {
    static BSCacheDriveSystemUtility stCacheDriveSystemUtility;
    return stCacheDriveSystemUtility;
}
