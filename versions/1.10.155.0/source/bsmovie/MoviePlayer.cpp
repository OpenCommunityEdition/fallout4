#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsmovie/movieplayer.h"

extern SettingT<INISettingCollection> iIntroSequencePriority;

SettingT<INISettingCollection> bPreloadIntroSequence("bPreloadIntroSequence:General", true);
SettingT<INISettingCollection> iPreloadSizeLimit("iPreloadSizeLimit:General", 419430400);
SettingT<INISettingCollection> iPreloadSizeLimitDefault("iPreloadSizeLimitDefault:General", 26214400);
SettingT<INISettingCollection> iIntroSequencePriority("iIntroSequencePriority:General", 3);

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

bool MoviePlayer::GetStreamingInstallComplete() const {
    return StreamingInstallComplete;
}

void MoviePlayer::IncreaseSequenceThreadPriority() {
    if (iCurrentSequenceThreadPriority < 5)
        SetSequenceThreadPriority(iCurrentSequenceThreadPriority + 1);
}

void MoviePlayer::DecreaseSequenceThreadPriority() {
    if (iCurrentSequenceThreadPriority > iIntroSequencePriority.Int())
        SetSequenceThreadPriority(iCurrentSequenceThreadPriority - 1);
}
