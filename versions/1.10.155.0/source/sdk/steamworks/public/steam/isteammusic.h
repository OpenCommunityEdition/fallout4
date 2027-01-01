#pragma once
#include "sdk/steamworks/public/steam/isteamclient.h"

struct PlaybackStatusHasChanged_t;
struct VolumeHasChanged_t;

struct PlaybackStatusHasChanged_t : public SteamCallback_t {
    static PlaybackStatusHasChanged_t * GetNullPointer();
    static const char * GetCallbackName();
    static unsigned int GetCallbackID();
    static unsigned int GetNumMemberVariables();
    static bool GetMemberVariable(unsigned int, unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
};

struct VolumeHasChanged_t : public SteamCallback_t {
    static VolumeHasChanged_t * GetNullPointer();
    static const char * GetCallbackName();
    static unsigned int GetCallbackID();
    static void GetMemberVar_0(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static unsigned int GetNumMemberVariables();
    static bool GetMemberVariable(unsigned int, unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    float m_flNewVolume;  // 0x0
};
