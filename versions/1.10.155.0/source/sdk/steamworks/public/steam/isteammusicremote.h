#pragma once
#include "sdk/steamworks/public/steam/isteamclient.h"

struct MusicPlayerRemoteToFront_t;
struct MusicPlayerRemoteWillActivate_t;
struct MusicPlayerRemoteWillDeactivate_t;
struct MusicPlayerSelectsPlaylistEntry_t;
struct MusicPlayerSelectsQueueEntry_t;
struct MusicPlayerWantsLooped_t;
struct MusicPlayerWantsPause_t;
struct MusicPlayerWantsPlayNext_t;
struct MusicPlayerWantsPlayPrevious_t;
struct MusicPlayerWantsPlay_t;
struct MusicPlayerWantsPlayingRepeatStatus_t;
struct MusicPlayerWantsShuffled_t;
struct MusicPlayerWantsVolume_t;
struct MusicPlayerWillQuit_t;

struct MusicPlayerRemoteWillActivate_t : public SteamCallback_t {
    static MusicPlayerRemoteWillActivate_t * GetNullPointer();
    static const char * GetCallbackName();
    static unsigned int GetCallbackID();
    static unsigned int GetNumMemberVariables();
    static bool GetMemberVariable(unsigned int, unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
};

struct MusicPlayerRemoteWillDeactivate_t : public SteamCallback_t {
    static MusicPlayerRemoteWillDeactivate_t * GetNullPointer();
    static const char * GetCallbackName();
    static unsigned int GetCallbackID();
    static unsigned int GetNumMemberVariables();
    static bool GetMemberVariable(unsigned int, unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
};

struct MusicPlayerRemoteToFront_t : public SteamCallback_t {
    static MusicPlayerRemoteToFront_t * GetNullPointer();
    static const char * GetCallbackName();
    static unsigned int GetCallbackID();
    static unsigned int GetNumMemberVariables();
    static bool GetMemberVariable(unsigned int, unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
};

struct MusicPlayerWillQuit_t : public SteamCallback_t {
    static MusicPlayerWillQuit_t * GetNullPointer();
    static const char * GetCallbackName();
    static unsigned int GetCallbackID();
    static unsigned int GetNumMemberVariables();
    static bool GetMemberVariable(unsigned int, unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
};

struct MusicPlayerWantsPlay_t : public SteamCallback_t {
    static MusicPlayerWantsPlay_t * GetNullPointer();
    static const char * GetCallbackName();
    static unsigned int GetCallbackID();
    static unsigned int GetNumMemberVariables();
    static bool GetMemberVariable(unsigned int, unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
};

struct MusicPlayerWantsPause_t : public SteamCallback_t {
    static MusicPlayerWantsPause_t * GetNullPointer();
    static const char * GetCallbackName();
    static unsigned int GetCallbackID();
    static unsigned int GetNumMemberVariables();
    static bool GetMemberVariable(unsigned int, unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
};

struct MusicPlayerWantsPlayPrevious_t : public SteamCallback_t {
    static MusicPlayerWantsPlayPrevious_t * GetNullPointer();
    static const char * GetCallbackName();
    static unsigned int GetCallbackID();
    static unsigned int GetNumMemberVariables();
    static bool GetMemberVariable(unsigned int, unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
};

struct MusicPlayerWantsPlayNext_t : public SteamCallback_t {
    static MusicPlayerWantsPlayNext_t * GetNullPointer();
    static const char * GetCallbackName();
    static unsigned int GetCallbackID();
    static unsigned int GetNumMemberVariables();
    static bool GetMemberVariable(unsigned int, unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
};

struct MusicPlayerWantsShuffled_t : public SteamCallback_t {
    static MusicPlayerWantsShuffled_t * GetNullPointer();
    static const char * GetCallbackName();
    static unsigned int GetCallbackID();
    static void GetMemberVar_0(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static unsigned int GetNumMemberVariables();
    static bool GetMemberVariable(unsigned int, unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    bool m_bShuffled;  // 0x0
};

struct MusicPlayerWantsLooped_t : public SteamCallback_t {
    static MusicPlayerWantsLooped_t * GetNullPointer();
    static const char * GetCallbackName();
    static unsigned int GetCallbackID();
    static void GetMemberVar_0(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static unsigned int GetNumMemberVariables();
    static bool GetMemberVariable(unsigned int, unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    bool m_bLooped;  // 0x0
};

struct MusicPlayerWantsVolume_t : public SteamCallback_t {
    static MusicPlayerWantsVolume_t * GetNullPointer();
    static const char * GetCallbackName();
    static unsigned int GetCallbackID();
    static void GetMemberVar_0(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static unsigned int GetNumMemberVariables();
    static bool GetMemberVariable(unsigned int, unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    float m_flNewVolume;  // 0x0
};

struct MusicPlayerSelectsQueueEntry_t : public SteamCallback_t {
    static MusicPlayerSelectsQueueEntry_t * GetNullPointer();
    static const char * GetCallbackName();
    static unsigned int GetCallbackID();
    static void GetMemberVar_0(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static unsigned int GetNumMemberVariables();
    static bool GetMemberVariable(unsigned int, unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    int nID;  // 0x0
};

struct MusicPlayerSelectsPlaylistEntry_t : public SteamCallback_t {
    static MusicPlayerSelectsPlaylistEntry_t * GetNullPointer();
    static const char * GetCallbackName();
    static unsigned int GetCallbackID();
    static void GetMemberVar_0(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static unsigned int GetNumMemberVariables();
    static bool GetMemberVariable(unsigned int, unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    int nID;  // 0x0
};

struct MusicPlayerWantsPlayingRepeatStatus_t : public SteamCallback_t {
    static MusicPlayerWantsPlayingRepeatStatus_t * GetNullPointer();
    static const char * GetCallbackName();
    static unsigned int GetCallbackID();
    static void GetMemberVar_0(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static unsigned int GetNumMemberVariables();
    static bool GetMemberVariable(unsigned int, unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    int m_nPlayingRepeatStatus;  // 0x0
};
