#pragma once
#include "bscore/bssemaphore.h"
#include "bscore/bstevent.h"

class Movie;
struct BINK;
struct BINKTEXTURESET;
template <class T> class BSTEventSource;
namespace BSAudioUtil { struct MasterVolumeChangedEvent; }

struct BinkMovieStoppedPlayingEvent {
};

class Movie : public BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent> {
public:
    struct PlaybackSettings {
        enum OPTIONS : unsigned char {
            SKIP_WARNING = 1,
            LOOP,
            PRELOAD = 4,
            LETTER_BOXED = 8,
            MUTE_GAME_AUDIO = 16,
            PAUSE_GAME_MUSIC = 32,
            FORCE_PRELOAD = 64,
        };
        typedef unsigned char OptionsList;
        bool hasOptions(unsigned char aOption) const { return (Options & aOption) != 0; }
        void toggleOptions(unsigned char aOptions, bool aEnable) {
            if (aEnable)
                Options |= aOptions;
            else
                Options &= ~aOptions;
        }
        static Movie::PlaybackSettings Create(const char * apFilename, unsigned char aOptions, const char * apSuffix, unsigned int aPreferredAudioTrack);
        unsigned int PreferredAudioTrack;  // 0x0
        const char * pFilename;  // 0x8
        const char * pSuffix;  // 0x10
        unsigned char Options;  // 0x18
    };
    enum PLAYING_STATE {
        MOVIE_NOT_PLAYING,
        MOVIE_PLAYING,
        MOVIE_PLAYING_BACKGROUND,
    };
    Movie();
    virtual ~Movie();
    bool Play(const Movie::PlaybackSettings & arSettings);
    bool PlayBackground(const Movie::PlaybackSettings & aSettings);
    bool OpenBink(const Movie::PlaybackSettings & arSettings);
    bool LoadBink(const Movie::PlaybackSettings & arSettings);
    bool Update(bool abLoop, bool abLetterBoxed);
    void Stop();
    void Pause();
    void Resume();
    void ClearData();
    bool QPlaying() { return ePlayingState != MOVIE_NOT_PLAYING; }
    bool QPlayingBackground() { return ePlayingState == MOVIE_PLAYING_BACKGROUND; }
    bool QLoading() { return bLoading; }
    static void HandleDelete(BINKTEXTURESET * apTextureSet);
private:
    static void AppendSuffixToFilename(char * const apPath, const unsigned __int64 aPathSize, const char * const apSuffix);
    static void SelectSoundTrack(unsigned int aTrackID, unsigned int & aOpenFlags);
    static int GetPreloadSizeLimit();
    virtual BSEventNotifyControl ProcessEvent(const BSAudioUtil::MasterVolumeChangedEvent &, BSTEventSource<BSAudioUtil::MasterVolumeChangedEvent> *);
    void SetupAudioHandler(unsigned int aTrackID);
    void SetSoundVolume(float aVolume);
    static const int DEFAULT_SOUNDTRACK;
    BINK * pBink;  // 0x8
    BINKTEXTURESET * pTextureSet;  // 0x10
    unsigned int uiFrameCount;  // 0x18
    unsigned int uiNumFramesSkipped;  // 0x1c
    unsigned int PreferredAudioTrack;  // 0x20
    float fScale;  // 0x24
    float fXCoordOffset;  // 0x28
    float fYCoordOffset;  // 0x2c
    Movie::PLAYING_STATE ePlayingState;  // 0x30
    bool bLoading;  // 0x34
    bool Loop;  // 0x35
    bool IsStreamInstalling;  // 0x36
};

class MoviePlayer {
public:
    virtual ~MoviePlayer();
    virtual void MuteAudio() = 0;
    virtual void UnmuteAudio() = 0;
    virtual void PauseMusic() = 0;
    virtual void UnPauseMusic() = 0;
    virtual void SuspendAudioThread() = 0;
    virtual void ResumeAudioThread() = 0;
    virtual void LockRenderer() = 0;
    virtual void UnlockRenderer() = 0;
    virtual unsigned int GetScreenWidth() = 0;
    virtual unsigned int GetScreenHeight() = 0;
    virtual bool IsRendererInsideFrame() = 0;
    virtual void QueueResourceDeletion(BINKTEXTURESET *) = 0;
    virtual unsigned int GetMainThreadID() = 0;
    MoviePlayer();
    void Initialize(bool abAudioEnabled);
    void Shutdown();
    bool Open(const Movie::PlaybackSettings & arSettings);
    bool Play(const Movie::PlaybackSettings & arSettings, bool aAlreadyOpened);
    bool PlayBackground(const Movie::PlaybackSettings & aSettings);
    bool Update();
    void Stop();
    void ClearPreloaded();
    void Pause();
    void Resume();
    bool GetPlaying() { return pCurrentMovie ? pCurrentMovie->QPlaying() : false; }
    bool GetPlayingBackground() { return pCurrentMovie ? pCurrentMovie->QPlayingBackground() : false; }
    bool GetPlayingSequence();
    static unsigned long PlaySequenceThread(void * apString);
    void PlaySequence(char * apString);
    void StartSequence(const char * apString, bool abLetterBoxed, int aiSequencePriority);
    void StopSequence();
    void WaitForSequenceToBegin();
    void WaitForSequenceToEnd();
    float CalculateScale(unsigned int afWidth, unsigned int afHeight, bool abLetterBoxed);
    float CalculateXOffset(float afScale, unsigned int afWidth, bool abLetterBoxed);
    float CalculateYOffset(float afScale, unsigned int afHeight, bool abLetterBoxed);
    bool GetStopSequence() { return bStopSequence; }
    void SetSequenceThreadPriority(int aiPriority);
    void IncreaseSequenceThreadPriority();
    void DecreaseSequenceThreadPriority();
    static unsigned long MovieLoadingThread(void * apFileName);
    static unsigned long MovieLoadingThreadWithSettings(void * apSettings);
    void ThreadLoadMovie(const char * apFileName, void (*afpCallback)());
    void ThreadLoadMovieWithSettings(const Movie::PlaybackSettings * apSettings, void (*afpCallback)());
    void WaitForMovieLoadingThreadToFinish();
    void SetUseThreadLoadedMovie(bool);
    void SetThreadLoadedMovie(Movie * apMovie);
    void StopCurrentMovie();
    void SetStreamingInstallComplete(bool aDataAvailable) { StreamingInstallComplete = aDataAvailable; }
    bool GetStreamingInstallComplete() const;
    void WaitBinkOpen() { OpenBinkSema.Wait(); }
    void SignalBinkOpen() {
        if (!bBinkOpenSignaled) {
            OpenBinkSema.Signal();
            bBinkOpenSignaled = true;
        }
    }
protected:
    void * hMovieLoadingThreadHandle;  // 0x8
    void * hSequenceThreadHandle;  // 0x10
    Movie * pCurrentMovie;  // 0x18
    Movie * pPausedMovie;  // 0x20
    Movie * pThreadLoadedMovie;  // 0x28
    bool bUseThreadLoadedMovie;  // 0x30
    void (*fpThreadLoadCallback)();  // 0x38
    bool bWaitingForSequenceToEnd;  // 0x40
    bool bStopSequence;  // 0x41
    bool bLetterBoxedSequence;  // 0x42
    bool Loop;  // 0x43
    int iCurrentSequenceThreadPriority;  // 0x44
    BSSemaphore OpenBinkSema;  // 0x48
    bool bBinkOpenSignaled;  // 0x50
    bool StreamingInstallComplete;  // 0x51
};
