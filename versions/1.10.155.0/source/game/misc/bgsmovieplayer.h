#pragma once
#include "bsmovie/movieplayer.h"

class INISettingCollection;
struct BINKTEXTURESET;
template <class T> class SettingT;

struct MovieResource {
    MovieResource(BINKTEXTURESET * apTextureSet, unsigned int auiQueueFrame);
    MovieResource();
    BINKTEXTURESET * pTextureSet;  // 0x0
    unsigned int uiQueueFrame;  // 0x8
};

class BGSMoviePlayer : public MoviePlayer {
public:
    static void Create();
    static void Destroy();
    BGSMoviePlayer();
    virtual ~BGSMoviePlayer();
    virtual void MuteAudio();
    virtual void UnmuteAudio();
    virtual void PauseMusic();
    virtual void UnPauseMusic();
    virtual void SuspendAudioThread();
    virtual void ResumeAudioThread();
    virtual void LockRenderer();
    virtual void UnlockRenderer();
    virtual unsigned int GetScreenWidth();
    virtual unsigned int GetScreenHeight();
    virtual bool IsRendererInsideFrame();
    virtual void QueueResourceDeletion(BINKTEXTURESET * apTextureSet);
    virtual unsigned int GetMainThreadID();
    static SettingT<INISettingCollection> sIntroSequence;
    static SettingT<INISettingCollection> sIntroMovie;
    static SettingT<INISettingCollection> fChancesToPlayAlternateIntro;
};
