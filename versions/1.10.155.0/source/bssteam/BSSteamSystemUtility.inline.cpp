// The inline functions and templates of headers that the original's compiler wrote out for BSSteamSystemUtility.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) CCallbackBase;
class __declspec(dllexport) BSSystemUtility;

#include "bssteam/bssteamsystemutility.h"
#include "bssystemutilities/bssystemutility.h"
#include "sdk/steamworks/public/steam/isteamapps.h"
#include "sdk/steamworks/public/steam/isteamfriends.h"
#include "sdk/steamworks/public/steam/isteamuser.h"
#include "sdk/steamworks/public/steam/steam_api.h"

template CCallResult<BSSteamSystemUtility, EncryptedAppTicketResponse_t>::CCallResult();
template CCallback<BSSteamSystemUtility, DlcInstalled_t, 0>::CCallback(BSSteamSystemUtility *, void (BSSteamSystemUtility::*)(DlcInstalled_t *));
template CCallback<BSSteamSystemUtility, GameOverlayActivated_t, 0>::CCallback(BSSteamSystemUtility *, void (BSSteamSystemUtility::*)(GameOverlayActivated_t *));
template void CCallback<BSSteamSystemUtility, DlcInstalled_t, 0>::Register(BSSteamSystemUtility *, void (BSSteamSystemUtility::*)(DlcInstalled_t *));
template void CCallback<BSSteamSystemUtility, GameOverlayActivated_t, 0>::Register(BSSteamSystemUtility *, void (BSSteamSystemUtility::*)(GameOverlayActivated_t *));
template void CCallResult<BSSteamSystemUtility, EncryptedAppTicketResponse_t>::Set(unsigned __int64, BSSteamSystemUtility *, void (BSSteamSystemUtility::*)(EncryptedAppTicketResponse_t *, bool));
