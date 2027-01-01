#include <string.h>
#include <windows.h>
#include "bsaudio/bsaudiomanager.h"
#include "bscore/bsstring.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bscore/newoverloads.h"
#include "bscore/win32/bscoreutils_win32.inl"
#include "bscore/win32/bsstring_win32.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsmovie/movieplayer.h"
#include "sdk/binksdk/bink.h"

extern MoviePlayer *pMoviePlayer;
#undef BS_FILE
#define BS_FILE "MoviePlayer.cpp"
extern SettingT<INISettingCollection> iIntroSequencePriority;
extern "C" __declspec(dllimport) int __stdcall BinkPause(BINK *apBink, int aiPause);
extern SettingT<INISettingCollection> bPreloadIntroSequence;

SettingT<INISettingCollection> bPreloadIntroSequence("bPreloadIntroSequence:General", true);
SettingT<INISettingCollection> iPreloadSizeLimit("iPreloadSizeLimit:General", 419430400);
SettingT<INISettingCollection> iPreloadSizeLimitDefault("iPreloadSizeLimitDefault:General", 26214400);
SettingT<INISettingCollection> iIntroSequencePriority("iIntroSequencePriority:General", 3);

Movie::PlaybackSettings Movie::PlaybackSettings::Create(const char *apFilename, unsigned char aOptions, const char *apSuffix, unsigned int aPreferredAudioTrack) {
    PlaybackSettings settings = {aPreferredAudioTrack, apFilename, apSuffix, aOptions};
    return settings;
}

Movie::Movie() : pBink(0), pTextureSet(0), uiFrameCount(0), uiNumFramesSkipped(0), PreferredAudioTrack(1), fScale(1.0f),
             fXCoordOffset(0.0f), fYCoordOffset(0.0f), ePlayingState(MOVIE_NOT_PLAYING), bLoading(false), Loop(false) {}

Movie::~Movie() {
    Stop();
    BSAudioManager::QInstance().MasterVolumeChangedSinkRegistrar(false, this);
}

void Movie::ClearData() {
    PreferredAudioTrack = 1;
    fScale = 1.0f;
    fXCoordOffset = 0.0f;
    pBink = 0;
    pTextureSet = 0;
    uiFrameCount = 0;
    uiNumFramesSkipped = 0;
    fYCoordOffset = 0.0f;
    ePlayingState = MOVIE_NOT_PLAYING;
    bLoading = false;
    Loop = false;
}

bool Movie::Play(const Movie::PlaybackSettings &arSettings) {
    ePlayingState = MOVIE_PLAYING;
    bLoading = true;
    bool bresult = LoadBink(arSettings);
    bLoading = false;
    if (bresult) {
        if (arSettings.hasOptions(0x10))
            pMoviePlayer->MuteAudio();
        if (arSettings.hasOptions(0x20))
            pMoviePlayer->PauseMusic();
        while (Update(arSettings.hasOptions(2), arSettings.hasOptions(8)))
            ;
        BINK *input = pBink;
        bool bplaying = uiFrameCount >= input->Frames;
        Stop();
        if (arSettings.hasOptions(0x10))
            pMoviePlayer->UnmuteAudio();
        if (arSettings.hasOptions(0x20))
            pMoviePlayer->UnPauseMusic();
        bresult = bplaying;
    }
    return bresult;
}

bool Movie::PlayBackground(const Movie::PlaybackSettings &aSettings) {
    bLoading = true;
    bool bLoadBink = LoadBink(aSettings);
    bLoading = false;
    if (!bLoadBink)
        return false;
    unsigned char ucOptions = aSettings.Options;
    ePlayingState = MOVIE_PLAYING_BACKGROUND;
    Loop = (ucOptions & 2) ? true : false;
    return true;
}

void Movie::Pause() { BinkPause(pBink, 1); }

void Movie::Resume() { BinkPause(pBink, 0); }

void *BinkAlloc(unsigned int num_bytes) {
    AutoMemContext tempMemContext(MC_UI_MOVIE, true, BS_FILE, 290);
    return ourMalloc(num_bytes);
}

void BinkFree(void *ptr) {
    ourFree(ptr);
}

MoviePlayer::~MoviePlayer() {}

void MoviePlayer::StopCurrentMovie() {
    while (pCurrentMovie)
        Stop();
}

bool MoviePlayer::GetStreamingInstallComplete() const {
    return StreamingInstallComplete;
}

bool MoviePlayer::PlayBackground(const Movie::PlaybackSettings &aSettings) {
    AutoMemContext tempMemContext24(MC_UI_MOVIE, true, "MoviePlayer.cpp", 379);
    Pause();
    if (bUseThreadLoadedMovie && pThreadLoadedMovie) {
        pCurrentMovie = pThreadLoadedMovie;
        pThreadLoadedMovie = nullptr;
        bUseThreadLoadedMovie = false;
    } else {
        pCurrentMovie = new Movie;
    }
    Loop = aSettings.hasOptions(Movie::PlaybackSettings::LOOP);
    bLetterBoxedSequence = aSettings.hasOptions(Movie::PlaybackSettings::LETTER_BOXED);
    bStopSequence = false;
    bool bplaying = pCurrentMovie->PlayBackground(aSettings);
    if (!bplaying)
        Stop();
    return bplaying;
}

void MoviePlayer::Stop() {
    if (pCurrentMovie) {
        delete pCurrentMovie;
        pCurrentMovie = nullptr;
    }
    Resume();
}

void MoviePlayer::ClearPreloaded() {
    if (pThreadLoadedMovie) {
        delete pThreadLoadedMovie;
        pThreadLoadedMovie = 0;
        bUseThreadLoadedMovie = false;
    }
}

#ifndef BETAVERSION
void MoviePlayer::PlaySequence(char *apString) {
    AutoMemContext tempMemContext26(MC_UI_MOVIE, true, "MoviePlayer.cpp", 452);
    LockRenderer();
    char *pstring = static_cast<char *>(ourMalloc(strlen(apString) + 1));
    ourStrcpy(pstring, apString);

    // The names of the movies, with commas between them.
    char *ptokContext = nullptr;
    char *pfilename = BSstrtok(pstring, ",", &ptokContext);
    bBinkOpenSignaled = false;
    Movie::PlaybackSettings settings = Movie::PlaybackSettings::Create(pfilename, Movie::PlaybackSettings::MUTE_GAME_AUDIO | Movie::PlaybackSettings::PAUSE_GAME_MUSIC, nullptr, 1);
    settings.toggleOptions(Movie::PlaybackSettings::SKIP_WARNING, true);
    settings.toggleOptions(Movie::PlaybackSettings::PRELOAD, bPreloadIntroSequence.Bool());
    settings.toggleOptions(Movie::PlaybackSettings::LETTER_BOXED, bLetterBoxedSequence);
    while (pfilename) {
        if (!bStopSequence) {
            char *pextension = pfilename + strlen(pfilename) - 3;
            if (BSstricmp(pextension, "bik") == 0 || BSstricmp(pextension, "bk2") == 0)
                Play(settings, false);
            else
                BSWARNING(WARN_MENUS, "Unknown file type on file %s", pfilename);
        }
        pfilename = BSstrtok(nullptr, ",", &ptokContext);
        settings.pFilename = pfilename;
    }
    ourFree(pstring);

    bStopSequence = false;
    if (!bWaitingForSequenceToEnd)
        hSequenceThreadHandle = nullptr;
    if (BSGetCurrentThreadID() != GetMainThreadID())
        SignalBinkOpen();
    UnlockRenderer();
}
#endif

void MoviePlayer::StopSequence() {
    bStopSequence = true;
}

void MoviePlayer::WaitForSequenceToBegin() {
    while (hSequenceThreadHandle) {
        if (pCurrentMovie && !pCurrentMovie->QLoading())
            return;
        Sleep(1);
    }
}

#ifndef BETAVERSION
void MoviePlayer::Pause() {
    if (pCurrentMovie) {
        if (pPausedMovie)
            BSWARNING(WARN_DEFAULT, "Trying to pause a movie while another movie is already paused.  This is not currently supported.");
        pCurrentMovie->Pause();
        pPausedMovie = pCurrentMovie;
        pCurrentMovie = nullptr;
    }
}
#endif

void MoviePlayer::Resume() {
    if (!pCurrentMovie) {
        if (pPausedMovie) {
            pCurrentMovie = pPausedMovie;
            pPausedMovie = nullptr;
            pCurrentMovie->Resume();
        }
    }
}

float MoviePlayer::CalculateScale(unsigned int afWidth, unsigned int afHeight, bool abLetterBoxed) {
    if (abLetterBoxed)
        return static_cast<float>(GetScreenWidth()) / static_cast<float>(afWidth);
    return static_cast<float>(GetScreenHeight()) / static_cast<float>(afHeight);
}

float MoviePlayer::CalculateXOffset(float afScale, unsigned int afWidth, bool abLetterBoxed) {
    if (abLetterBoxed)
        return 0.0f;
    return (static_cast<float>(GetScreenWidth()) - static_cast<float>(afWidth) * afScale) * 0.5f;
}

float MoviePlayer::CalculateYOffset(float afScale, unsigned int afHeight, bool abLetterBoxed) {
    if (!abLetterBoxed)
        return 0.0f;
    return (static_cast<float>(GetScreenHeight()) - static_cast<float>(afHeight) * afScale) * 0.5f;
}

void MoviePlayer::IncreaseSequenceThreadPriority() {
    if (iCurrentSequenceThreadPriority < 5)
        SetSequenceThreadPriority(iCurrentSequenceThreadPriority + 1);
}

void MoviePlayer::DecreaseSequenceThreadPriority() {
    if (iCurrentSequenceThreadPriority > iIntroSequencePriority.Int())
        SetSequenceThreadPriority(iCurrentSequenceThreadPriority - 1);
}

void MoviePlayer::SetThreadLoadedMovie(Movie *apMovie) {
    pThreadLoadedMovie = apMovie;
    hMovieLoadingThreadHandle = 0;
    bUseThreadLoadedMovie = apMovie != 0;
    fpThreadLoadCallback();
    fpThreadLoadCallback = 0;
}
