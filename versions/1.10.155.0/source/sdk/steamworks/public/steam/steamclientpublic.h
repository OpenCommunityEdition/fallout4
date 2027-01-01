#pragma once
#include "sdk/steamworks/public/steam/steamuniverse.h"

class CGameID;
class CSteamID;

enum EAccountType {
    k_EAccountTypeInvalid,
    k_EAccountTypeIndividual,
    k_EAccountTypeMultiseat,
    k_EAccountTypeGameServer,
    k_EAccountTypeAnonGameServer,
    k_EAccountTypePending,
    k_EAccountTypeContentServer,
    k_EAccountTypeClan,
    k_EAccountTypeChat,
    k_EAccountTypeConsoleUser,
    k_EAccountTypeAnonUser,
    k_EAccountTypeMax,
};

enum EChatSteamIDInstanceFlags {
    k_EChatAccountInstanceMask = 0xfff,
    k_EChatInstanceFlagClan = 0x80000,
    k_EChatInstanceFlagLobby = 0x40000,
    k_EChatInstanceFlagMMSLobby = 0x20000,
};

enum EMarketingMessageFlags {
    k_EMarketingMessageFlagsNone,
    k_EMarketingMessageFlagsHighPriority,
    k_EMarketingMessageFlagsPlatformWindows,
    k_EMarketingMessageFlagsPlatformMac = 4,
    k_EMarketingMessageFlagsPlatformLinux = 8,
    k_EMarketingMessageFlagsPlatformRestrictions = 14,
};

class CSteamID {
public:
    union SteamID_t {
        struct SteamIDComponent_t {
            unsigned int m_unAccountID : 32;  // 0x0
            unsigned int m_unAccountInstance : 20;  // 0x4
            unsigned int m_EAccountType : 4;  // 0x4
            EUniverse m_EUniverse : 8;  // 0x4
        };
        union {
            CSteamID::SteamID_t::SteamIDComponent_t m_comp;  // 0x0
            unsigned __int64 m_unAll64Bits;  // 0x0
        };
    };
private:
    CSteamID(int);
    CSteamID(unsigned int);
public:
    CSteamID(const char *, EUniverse);
    CSteamID(unsigned __int64);
    CSteamID(unsigned int, unsigned int, EUniverse, EAccountType);
    CSteamID(unsigned int, EUniverse, EAccountType);
    CSteamID();
    void Set(unsigned int, EUniverse, EAccountType);
    void InstancedSet(unsigned int, unsigned int, EUniverse, EAccountType);
    void FullSet(unsigned __int64, EUniverse, EAccountType);
    void SetFromUint64(unsigned __int64);
    void Clear();
    unsigned __int64 ConvertToUint64() const { return m_steamid.m_unAll64Bits; }
    unsigned __int64 GetStaticAccountKey() const;
    void CreateBlankAnonLogon(EUniverse);
    void CreateBlankAnonUserLogon(EUniverse);
    bool BBlankAnonAccount() const;
    bool BGameServerAccount() const;
    bool BPersistentGameServerAccount() const;
    bool BAnonGameServerAccount() const;
    bool BContentServerAccount() const;
    bool BClanAccount() const;
    bool BChatAccount() const;
    bool IsLobby() const;
    bool BIndividualAccount() const;
    bool BAnonAccount() const;
    bool BAnonUserAccount() const;
    bool BConsoleUserAccount() const;
    void SetAccountID(unsigned int);
    void SetAccountInstance(unsigned int);
    void ClearIndividualInstance();
    bool HasNoIndividualInstance() const;
    unsigned int GetAccountID() const;
    unsigned int GetUnAccountInstance() const;
    EAccountType GetEAccountType() const;
    EUniverse GetEUniverse() const;
    void SetEUniverse(EUniverse);
    bool IsValid() const;
    static const char * Render(unsigned __int64);
    const char * Render() const;
    void SetFromString(const char *, EUniverse);
    bool SetFromStringStrict(const char *, EUniverse);
    bool SetFromSteam2String(const char *, EUniverse);
    bool operator==(const CSteamID &) const;
    bool operator!=(const CSteamID &) const;
    bool operator<(const CSteamID &) const;
    bool operator>(const CSteamID &) const;
    bool BValidExternalSteamID() const;
private:
    CSteamID::SteamID_t m_steamid;  // 0x0
};

class CGameID {
public:
    enum EGameIDType {
        k_EGameIDTypeApp,
        k_EGameIDTypeGameMod,
        k_EGameIDTypeShortcut,
        k_EGameIDTypeP2P,
    };
    struct GameID_t {
        unsigned int m_nAppID : 24;  // 0x0
        unsigned int m_nType : 8;  // 0x0
        unsigned int m_nModID : 32;  // 0x4
    };
    CGameID(const char *);
    CGameID(unsigned int, unsigned int);
    CGameID(unsigned int);
    CGameID(int);
    CGameID(unsigned __int64);
    CGameID();
    static const char * Render(unsigned __int64);
    const char * Render() const;
    unsigned __int64 ToUint64() const;
    unsigned __int64 * GetUint64Ptr();
    void Set(unsigned __int64);
    bool IsMod() const;
    bool IsShortcut() const;
    bool IsP2PFile() const;
    bool IsSteamApp() const;
    unsigned int ModID() const;
    unsigned int AppID() const;
    bool operator==(const CGameID &) const;
    bool operator!=(const CGameID &) const;
    bool operator<(const CGameID &) const;
    bool IsValid() const;
    void Reset();
private:
    union {
        unsigned __int64 m_ulGameID;  // 0x0
        CGameID::GameID_t m_gameID;  // 0x0
    };
};
