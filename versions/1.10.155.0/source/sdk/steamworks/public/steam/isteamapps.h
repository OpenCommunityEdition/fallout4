#pragma once
#include "sdk/steamworks/public/steam/isteamclient.h"

class CSteamID;

class ISteamApps {
public:
    virtual bool BIsSubscribed() = 0;
    virtual bool BIsLowViolence() = 0;
    virtual bool BIsCybercafe() = 0;
    virtual bool BIsVACBanned() = 0;
    virtual const char * GetCurrentGameLanguage() = 0;
    virtual const char * GetAvailableGameLanguages() = 0;
    virtual bool BIsSubscribedApp(unsigned int) = 0;
    virtual bool BIsDlcInstalled(unsigned int) = 0;
    virtual unsigned int GetEarliestPurchaseUnixTime(unsigned int) = 0;
    virtual bool BIsSubscribedFromFreeWeekend() = 0;
    virtual int GetDLCCount() = 0;
    virtual bool BGetDLCDataByIndex(int, unsigned int *, bool *, char *, int) = 0;
    virtual void InstallDLC(unsigned int) = 0;
    virtual void UninstallDLC(unsigned int) = 0;
    virtual void RequestAppProofOfPurchaseKey(unsigned int) = 0;
    virtual bool GetCurrentBetaName(char *, int) = 0;
    virtual bool MarkContentCorrupt(bool) = 0;
    virtual unsigned int GetInstalledDepots(unsigned int, unsigned int *, unsigned int) = 0;
    virtual unsigned int GetAppInstallDir(unsigned int, char *, unsigned int) = 0;
    virtual bool BIsAppInstalled(unsigned int) = 0;
    virtual CSteamID GetAppOwner() = 0;
    virtual const char * GetLaunchQueryParam(const char *) = 0;
    virtual bool GetDlcDownloadProgress(unsigned int, unsigned __int64 *, unsigned __int64 *) = 0;
    virtual int GetAppBuildId() = 0;
};

struct DlcInstalled_t {
    enum { k_iCallback = k_iSteamAppsCallbacks + 5 };
    unsigned int m_nAppID;  // 0x0
};
