#pragma once
#include "bsmovie/movieplayer.h"

class INISettingCollection;
struct BINKTEXTURESET;
template <class T> class SettingT;

struct MovieResource {
    MovieResource(BINKTEXTURESET *apTextureSet, unsigned int auiQueueFrame) : pTextureSet(apTextureSet), uiQueueFrame(auiQueueFrame) {}
    MovieResource() : pTextureSet(nullptr), uiQueueFrame(0) {}
    BINKTEXTURESET *pTextureSet;
    unsigned int uiQueueFrame;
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
    virtual void SuspendAudioThread() {}
    virtual void ResumeAudioThread() {}
    virtual void LockRenderer();
    virtual void UnlockRenderer();
    virtual unsigned int GetScreenWidth();
    virtual unsigned int GetScreenHeight();
    virtual bool IsRendererInsideFrame();
    virtual void QueueResourceDeletion(BINKTEXTURESET *apTextureSet);
    virtual unsigned int GetMainThreadID();
    static SettingT<INISettingCollection> sIntroSequence;
    static SettingT<INISettingCollection> sIntroMovie;
    static SettingT<INISettingCollection> fChancesToPlayAlternateIntro;
};
