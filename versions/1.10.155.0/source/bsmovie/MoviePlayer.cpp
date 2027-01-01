#include <windows.h>
#include "bsaudio/bsaudiomanager.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsmovie/movieplayer.h"

extern SettingT<INISettingCollection> iIntroSequencePriority;

SettingT<INISettingCollection> bPreloadIntroSequence("bPreloadIntroSequence:General", true);
SettingT<INISettingCollection> iPreloadSizeLimit("iPreloadSizeLimit:General", 419430400);
SettingT<INISettingCollection> iPreloadSizeLimitDefault("iPreloadSizeLimitDefault:General", 26214400);
SettingT<INISettingCollection> iIntroSequencePriority("iIntroSequencePriority:General", 3);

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

MoviePlayer::~MoviePlayer() {}

bool MoviePlayer::GetStreamingInstallComplete() const {
    return StreamingInstallComplete;
}

void MoviePlayer::ClearPreloaded() {
    if (pThreadLoadedMovie) {
        delete pThreadLoadedMovie;
        pThreadLoadedMovie = 0;
        bUseThreadLoadedMovie = false;
    }
}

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
