#pragma once
#include "sdk/steamworks/public/steam/isteamclient.h"

struct SteamAppInstalled_t;
struct SteamAppUninstalled_t;

struct SteamAppInstalled_t : public SteamCallback_t {
    static SteamAppInstalled_t * GetNullPointer();
    static const char * GetCallbackName();
    static unsigned int GetCallbackID();
    static void GetMemberVar_0(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static unsigned int GetNumMemberVariables();
    static bool GetMemberVariable(unsigned int, unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    unsigned int m_nAppID;  // 0x0
};

struct SteamAppUninstalled_t : public SteamCallback_t {
    static SteamAppUninstalled_t * GetNullPointer();
    static const char * GetCallbackName();
    static unsigned int GetCallbackID();
    static void GetMemberVar_0(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static unsigned int GetNumMemberVariables();
    static bool GetMemberVariable(unsigned int, unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    unsigned int m_nAppID;  // 0x0
};
