#include "bssteam/bssteamsystemutility.h"
#include "bssystemutilities/bssystemutility.h"
#include "sdk/steamworks/public/steam/isteamapps.h"

namespace { extern char _UserAuthID[260]; }
namespace { extern unsigned int _UserAuthIDSize; }

void BSSteamSystemUtility::DoDestroy() {}

void BSSteamSystemUtility::GetAuthenticationInfo(char *&astrAuthID, unsigned __int64 &aAuthIDSize) {
    astrAuthID = _UserAuthID;
    aAuthIDSize = _UserAuthIDSize;
}

void BSSteamSystemUtility::OnDLCInstalled(DlcInstalled_t *apDlcInstalled_t) {
    DLCNewlyInstalled = true;
}
