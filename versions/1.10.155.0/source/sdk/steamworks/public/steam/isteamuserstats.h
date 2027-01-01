#pragma once
#include "sdk/sdkenums.h"
#include "sdk/steamworks/public/steam/steamclientpublic.h"

class CSteamID;
struct LeaderboardEntry_t;

struct LeaderboardEntry_t {
    CSteamID m_steamIDUser;  // 0x0
    int m_nGlobalRank;  // 0x8
    int m_nScore;  // 0xc
    int m_cDetails;  // 0x10
    unsigned __int64 m_hUGC;  // 0x18
};

class ISteamUserStats {
public:
    virtual bool RequestCurrentStats() = 0;
    virtual bool GetStat(const char *, int *) = 0;
    virtual bool GetStat(const char *, float *) = 0;
    virtual bool SetStat(const char *, int) = 0;
    virtual bool SetStat(const char *, float) = 0;
    virtual bool UpdateAvgRateStat(const char *, float, double) = 0;
    virtual bool GetAchievement(const char *, bool *) = 0;
    virtual bool SetAchievement(const char *) = 0;
    virtual bool ClearAchievement(const char *) = 0;
    virtual bool GetAchievementAndUnlockTime(const char *, bool *, unsigned int *) = 0;
    virtual bool StoreStats() = 0;
    virtual int GetAchievementIcon(const char *) = 0;
    virtual const char * GetAchievementDisplayAttribute(const char *, const char *) = 0;
    virtual bool IndicateAchievementProgress(const char *, unsigned int, unsigned int) = 0;
    virtual unsigned int GetNumAchievements() = 0;
    virtual const char * GetAchievementName(unsigned int) = 0;
    virtual unsigned __int64 RequestUserStats(CSteamID) = 0;
    virtual bool GetUserStat(CSteamID, const char *, int *) = 0;
    virtual bool GetUserStat(CSteamID, const char *, float *) = 0;
    virtual bool GetUserAchievement(CSteamID, const char *, bool *) = 0;
    virtual bool GetUserAchievementAndUnlockTime(CSteamID, const char *, bool *, unsigned int *) = 0;
    virtual bool ResetAllStats(bool) = 0;
    virtual unsigned __int64 FindOrCreateLeaderboard(const char *, ELeaderboardSortMethod, ELeaderboardDisplayType) = 0;
    virtual unsigned __int64 FindLeaderboard(const char *) = 0;
    virtual const char * GetLeaderboardName(unsigned __int64) = 0;
    virtual int GetLeaderboardEntryCount(unsigned __int64) = 0;
    virtual ELeaderboardSortMethod GetLeaderboardSortMethod(unsigned __int64) = 0;
    virtual ELeaderboardDisplayType GetLeaderboardDisplayType(unsigned __int64) = 0;
    virtual unsigned __int64 DownloadLeaderboardEntries(unsigned __int64, ELeaderboardDataRequest, int, int) = 0;
    virtual unsigned __int64 DownloadLeaderboardEntriesForUsers(unsigned __int64, CSteamID *, int) = 0;
    virtual bool GetDownloadedLeaderboardEntry(unsigned __int64, int, LeaderboardEntry_t *, int *, int) = 0;
    virtual unsigned __int64 UploadLeaderboardScore(unsigned __int64, ELeaderboardUploadScoreMethod, int, const int *, int) = 0;
    virtual unsigned __int64 AttachLeaderboardUGC(unsigned __int64, unsigned __int64) = 0;
    virtual unsigned __int64 GetNumberOfCurrentPlayers() = 0;
    virtual unsigned __int64 RequestGlobalAchievementPercentages() = 0;
    virtual int GetMostAchievedAchievementInfo(char *, unsigned int, float *, bool *) = 0;
    virtual int GetNextMostAchievedAchievementInfo(int, char *, unsigned int, float *, bool *) = 0;
    virtual bool GetAchievementAchievedPercent(const char *, float *) = 0;
    virtual unsigned __int64 RequestGlobalStats(int) = 0;
    virtual bool GetGlobalStat(const char *, __int64 *) = 0;
    virtual bool GetGlobalStat(const char *, double *) = 0;
    virtual int GetGlobalStatHistory(const char *, __int64 *, unsigned int) = 0;
    virtual int GetGlobalStatHistory(const char *, double *, unsigned int) = 0;
};
