#pragma once
#include "sdk/steamworks/public/steam/isteamclient.h"
#include "sdk/sdkenums.h"

class CGameID;
class CSteamID;

class ISteamUser {
public:
    virtual int GetHSteamUser() = 0;
    virtual bool BLoggedOn() = 0;
    virtual CSteamID GetSteamID() = 0;
    virtual int InitiateGameConnection(void *, int, CSteamID, unsigned int, unsigned short, bool) = 0;
    virtual void TerminateGameConnection(unsigned int, unsigned short) = 0;
    virtual void TrackAppUsageEvent(CGameID, int, const char *) = 0;
    virtual bool GetUserDataFolder(char *, int) = 0;
    virtual void StartVoiceRecording() = 0;
    virtual void StopVoiceRecording() = 0;
    virtual EVoiceResult GetAvailableVoice(unsigned int *, unsigned int *, unsigned int) = 0;
    virtual EVoiceResult GetVoice(bool, void *, unsigned int, unsigned int *, bool, void *, unsigned int, unsigned int *, unsigned int) = 0;
    virtual EVoiceResult DecompressVoice(const void *, unsigned int, void *, unsigned int, unsigned int *, unsigned int) = 0;
    virtual unsigned int GetVoiceOptimalSampleRate() = 0;
    virtual unsigned int GetAuthSessionTicket(void *, int, unsigned int *) = 0;
    virtual EBeginAuthSessionResult BeginAuthSession(const void *, int, CSteamID) = 0;
    virtual void EndAuthSession(CSteamID) = 0;
    virtual void CancelAuthTicket(unsigned int) = 0;
    virtual EUserHasLicenseForAppResult UserHasLicenseForApp(CSteamID, unsigned int) = 0;
    virtual bool BIsBehindNAT() = 0;
    virtual void AdvertiseGame(CSteamID, unsigned int, unsigned short) = 0;
    virtual unsigned __int64 RequestEncryptedAppTicket(void *, int) = 0;
    virtual bool GetEncryptedAppTicket(void *, int, unsigned int *) = 0;
    virtual int GetGameBadgeLevel(int, bool) = 0;
    virtual int GetPlayerSteamLevel() = 0;
    virtual unsigned __int64 RequestStoreAuthURL(const char *) = 0;
};

struct EncryptedAppTicketResponse_t {
    enum { k_iCallback = k_iSteamUserCallbacks + 54 };
    EResult m_eResult;  // 0x0
};
