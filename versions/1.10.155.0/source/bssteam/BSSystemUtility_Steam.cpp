#include "bssteam/bssteamsystemutility.h"
#include "bssystemutilities/bssystemutility.h"

BSSystemUtility &BSSystemUtility::QInstance() {
    static BSSteamSystemUtility stutility;
    return stutility;
}
