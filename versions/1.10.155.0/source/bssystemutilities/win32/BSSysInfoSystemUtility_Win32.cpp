#include "bssystemutilities/bssysinfosystemutility.h"

BSSysInfoSystemUtility &BSSysInfoSystemUtility::QInstance() {
    static BSSysInfoSystemUtility stsysInfoSystemUtility;
    return stsysInfoSystemUtility;
}
