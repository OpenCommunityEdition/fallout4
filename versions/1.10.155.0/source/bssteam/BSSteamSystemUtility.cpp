#include <stdio.h>
#include "bscore/win32/bsstring_win32.h"
#include "bssteam/bssteamsystemutility.h"
#include "bssystemutilities/bsgamedatasystemutility.h"
#include "bssystemutilities/bssystemutility.h"
#include "sdk/steamworks/public/steam/isteamapps.h"
#include "sdk/steamworks/public/steam/isteamfriends.h"

namespace { extern char _UserAuthID[260]; }
namespace { extern unsigned int _UserAuthIDSize; }

void BSSteamSystemUtility::DoDestroy() {}

void BSSteamSystemUtility::OnOverlayActivated(GameOverlayActivated_t *apCallback) {
    BSSystemUtility::EVENT_NOTIFICATION event;
    if (apCallback->m_bActive)
        event = EVENT_NOTIFICATION_UTILITY_SYSTEM_MENU_OPEN;
    else
        event = EVENT_NOTIFICATION_UTILITY_SYSTEM_MENU_CLOSE;
    if (pEventNotificationCallback)
        pEventNotificationCallback(event);
}

void BSSteamSystemUtility::GetAuthenticationInfo(char *&astrAuthID, unsigned __int64 &aAuthIDSize) {
    astrAuthID = _UserAuthID;
    aAuthIDSize = _UserAuthIDSize;
}

void BSSteamSystemUtility::OnDLCInstalled(DlcInstalled_t *apDlcInstalled_t) {
    DLCNewlyInstalled = true;
}

bool BSSteamSystemUtility::DoGetAdditionalContentIsDownloaded(unsigned int aDLCIndex) const {
    bool isDownloaded = !aDLCIndex;
    if (aDLCIndex) {
        char filename[260];
        BSsprintf(filename, 260, "Data\\%s", BSGameDataSystemUtility::GetDLCMasterFile(aDLCIndex - 1));
        _iobuf *pfile = static_cast<_iobuf *>(fopen(filename, "r"));
        isDownloaded = pfile != 0;
        if (pfile)
            fclose(pfile);
    }
    return isDownloaded;
}
