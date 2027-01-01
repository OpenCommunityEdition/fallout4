#pragma once
#include "sdk/steamworks/public/steam/steamclientpublic.h"

class servernetadr_t;

struct MatchMakingKeyValuePair_t {
    MatchMakingKeyValuePair_t(const char *, const char *);
    MatchMakingKeyValuePair_t();
    char m_szKey[256];  // 0x0
    char m_szValue[256];  // 0x100
};

class servernetadr_t {
public:
    servernetadr_t();
    void Init(unsigned int, unsigned short, unsigned short);
    unsigned short GetQueryPort() const;
    void SetQueryPort(unsigned short);
    unsigned short GetConnectionPort() const;
    void SetConnectionPort(unsigned short);
    unsigned int GetIP() const;
    void SetIP(unsigned int);
    const char * GetConnectionAddressString() const;
    const char * GetQueryAddressString() const;
    bool operator<(const servernetadr_t &) const;
    void operator=(const servernetadr_t &);
private:
    const char * ToString(unsigned int, unsigned short) const;
    unsigned short m_usConnectionPort;  // 0x0
    unsigned short m_usQueryPort;  // 0x2
    unsigned int m_unIP;  // 0x4
};

class gameserveritem_t {
public:
    gameserveritem_t();
    const char * GetName() const;
    void SetName(const char *);
    servernetadr_t m_NetAdr;  // 0x0
    int m_nPing;  // 0x8
    bool m_bHadSuccessfulResponse;  // 0xc
    bool m_bDoNotRefresh;  // 0xd
    char m_szGameDir[32];  // 0xe
    char m_szMap[32];  // 0x2e
    char m_szGameDescription[64];  // 0x4e
    unsigned int m_nAppID;  // 0x90
    int m_nPlayers;  // 0x94
    int m_nMaxPlayers;  // 0x98
    int m_nBotPlayers;  // 0x9c
    bool m_bPassword;  // 0xa0
    bool m_bSecure;  // 0xa1
    unsigned int m_ulTimeLastPlayed;  // 0xa4
    int m_nServerVersion;  // 0xa8
private:
    char m_szServerName[64];  // 0xac
public:
    char m_szGameTags[128];  // 0xec
    CSteamID m_steamID;  // 0x16c
};
