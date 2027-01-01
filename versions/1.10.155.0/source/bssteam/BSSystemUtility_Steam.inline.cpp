// The inline functions and templates of headers that the original's compiler wrote out for BSSystemUtility_Steam.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bssteam/bssteamsystemutility.h"
#include "sdk/steamworks/public/steam/isteamapps.h"
#include "sdk/steamworks/public/steam/isteamfriends.h"
#include "sdk/steamworks/public/steam/isteamuser.h"
#include "sdk/steamworks/public/steam/steam_api.h"

template CCallResult<BSSteamSystemUtility, EncryptedAppTicketResponse_t>::~CCallResult();
template CCallback<BSSteamSystemUtility, DlcInstalled_t, 0>::~CCallback();
template CCallback<BSSteamSystemUtility, GameOverlayActivated_t, 0>::~CCallback();
template void CCallResult<BSSteamSystemUtility, EncryptedAppTicketResponse_t>::Cancel();
template int CCallResult<BSSteamSystemUtility, EncryptedAppTicketResponse_t>::GetCallbackSizeBytes();
template int CCallback<BSSteamSystemUtility, DlcInstalled_t, 0>::GetCallbackSizeBytes();
template int CCallback<BSSteamSystemUtility, GameOverlayActivated_t, 0>::GetCallbackSizeBytes();
template void CCallResult<BSSteamSystemUtility, EncryptedAppTicketResponse_t>::Run(void *);
template void CCallResult<BSSteamSystemUtility, EncryptedAppTicketResponse_t>::Run(void *, bool, unsigned __int64);
template void CCallback<BSSteamSystemUtility, DlcInstalled_t, 0>::Run(void *);
template void CCallback<BSSteamSystemUtility, DlcInstalled_t, 0>::Run(void *, bool, unsigned __int64);
template void CCallback<BSSteamSystemUtility, GameOverlayActivated_t, 0>::Run(void *);
template void CCallback<BSSteamSystemUtility, GameOverlayActivated_t, 0>::Run(void *, bool, unsigned __int64);
template void CCallback<BSSteamSystemUtility, DlcInstalled_t, 0>::Unregister();
template void CCallback<BSSteamSystemUtility, GameOverlayActivated_t, 0>::Unregister();
