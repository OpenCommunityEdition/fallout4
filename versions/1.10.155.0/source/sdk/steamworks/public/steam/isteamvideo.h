#pragma once
#include "sdk/sdkenums.h"
#include "sdk/steamworks/public/steam/isteamclient.h"

struct BroadcastUploadStart_t;
struct BroadcastUploadStop_t;
struct GetVideoURLResult_t;

struct BroadcastUploadStart_t : public SteamCallback_t {
    static BroadcastUploadStart_t * GetNullPointer();
    static const char * GetCallbackName();
    static unsigned int GetCallbackID();
    static unsigned int GetNumMemberVariables();
    static bool GetMemberVariable(unsigned int, unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
};

struct BroadcastUploadStop_t : public SteamCallback_t {
    static BroadcastUploadStop_t * GetNullPointer();
    static const char * GetCallbackName();
    static unsigned int GetCallbackID();
    static void GetMemberVar_0(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static unsigned int GetNumMemberVariables();
    static bool GetMemberVariable(unsigned int, unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    EBroadcastUploadResult m_eResult;  // 0x0
};

struct GetVideoURLResult_t : public SteamCallback_t {
    static GetVideoURLResult_t * GetNullPointer();
    static const char * GetCallbackName();
    static unsigned int GetCallbackID();
    static void GetMemberVar_0(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static void GetMemberVar_1(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static void GetMemberVar_2(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static unsigned int GetNumMemberVariables();
    static bool GetMemberVariable(unsigned int, unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    EResult m_eResult;  // 0x0
    unsigned int m_unVideoAppID;  // 0x4
    char m_rgchURL[256];  // 0x8
};
