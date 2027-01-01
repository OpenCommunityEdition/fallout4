#include "bssteam/bssteamawardssystemutility.h"
#include "bssystemutilities/bsawardssystemutility.h"

BSAwardsSystemUtility &BSAwardsSystemUtility::QInstance() {
    static BSSteamAwardsSystemUtility stawardsSystemUtility;
    return stawardsSystemUtility;
}
