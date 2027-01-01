#include "bssystemutilities/bssavedatasystemutility.h"

BSSaveDataSystemUtility &BSSaveDataSystemUtility::QInstance() {
    static BSSaveDataSystemUtility stsaveDataSystemUtility;
    return stsaveDataSystemUtility;
}
