#pragma once
#include "bssystemutilities/bssystemutility.h"
#include "sdk/steamworks/public/steam/isteamapps.h"
#include "sdk/steamworks/public/steam/isteamfriends.h"
#include "sdk/steamworks/public/steam/isteamuser.h"
#include "sdk/steamworks/public/steam/steam_api.h"

class BSSteamSystemUtility;

class BSSteamSystemUtility : public BSSystemUtility {
public:
    BSSteamSystemUtility();
    void OnOverlayActivated(GameOverlayActivated_t * apCallback);
    void OnDLCInstalled(DlcInstalled_t *);
    void OnUserAuthenticated(EncryptedAppTicketResponse_t * pParam, bool aIOFailure);
    virtual void GetAuthenticationInfo(char *& astrAuthID, unsigned __int64 & aAuthIDSize);
private:
    virtual void DoInitialize(const char * apcTitle, const char * apcDefaultTitleID, unsigned int auiDefaultParentalLevel, bool abAllowDiscEjectChange, bool abClearCacheDrive);
    virtual void DoDestroy();
    virtual void DoUpdate();
    virtual void DoAuthenticateUser();
    virtual void DoDisplayMarketplaceDialog(unsigned int aDLCIndex);
    virtual bool DoGetAdditionalContentIsOwned(unsigned int aDLCIndex) const;
    virtual bool DoGetAdditionalContentIsInstalled(unsigned int aDLCIndex) const;
    virtual bool DoGetAdditionalContentIsAvailable(unsigned int aDLCIndex) const;
    virtual bool DoGetAdditionalContentIsDownloaded(unsigned int aDLCIndex) const;
public:
    CCallback<BSSteamSystemUtility, GameOverlayActivated_t, 0> OverlayActivatedCallback;  // 0xe8
    CCallback<BSSteamSystemUtility, DlcInstalled_t, 0> DlcInstalledCallback;  // 0x108
private:
    bool bSteamInitialized;  // 0x128
    CCallResult<BSSteamSystemUtility, EncryptedAppTicketResponse_t> UserAuthenticatedCallback;  // 0x130
};
