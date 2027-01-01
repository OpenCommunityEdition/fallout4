#include "bsaudio/bssoundhandle.h"
#include "bscore/bstarray.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsmusic/bsimusictrack.h"
#include "bsresource/bsresourceid.h"
#include "shared/tesforms/gameplay/bgsmusicsingletrack.h"

namespace BSAudioUtil { unsigned int SecondsToMilliseconds(float afSeconds); }
namespace { void DoCrossFade(BSSoundHandle &arTrack, BSSoundHandle &arFinale); }
namespace { extern SettingT<INISettingCollection> fMusicFinaleCrossFadeTimeOut; }
namespace BSAudioUtil { unsigned short ClampFadeTimeSeconds(float); }
namespace { extern SettingT<INISettingCollection> fMusicFinaleCrossFadeTimeIn; }
namespace { extern SettingT<INISettingCollection> fMusicDuckingSeconds; }
namespace { extern SettingT<INISettingCollection> fMusicUnDuckingSeconds; }

namespace {

SettingT<INISettingCollection> fMusicDuckingSeconds("fMusicDuckingSeconds:Audio", 6.0f);
SettingT<INISettingCollection> fMusicUnDuckingSeconds("fMusicUnDuckingSeconds:Audio", 8.0f);
SettingT<INISettingCollection> fMusicFinaleCrossFadeTimeIn("fMusicFinaleCrossFadeTimeIn:Audio", 3.0f);
SettingT<INISettingCollection> fMusicFinaleCrossFadeTimeOut("fMusicFinaleCrossFadeTimeOut:Audio", 6.0f);

unsigned int FindClosestCuePoint(const BSTArray<float> &arCuePointsA, float afCurrentTime) {
    unsigned int uiresult = 0;
    bool bfound = false;
    unsigned int i = 0;
    for (; i < arCuePointsA.QSize(); ++i) {
        if (bfound)
            break;
        if (afCurrentTime < (&arCuePointsA.GetFirst())[i]) {
            uiresult = i;
            bfound = true;
        }
    }
    return uiresult;
}

bool IsWithinTolerance(unsigned int auiTargetTime, unsigned int auiCurrentTime) {
    return auiCurrentTime >= auiTargetTime || auiTargetTime - auiCurrentTime < 50;
}

void DoCrossFade(BSSoundHandle &arTrack, BSSoundHandle &arFinale) {
    arTrack.FadeOutAndRelease(BSAudioUtil::ClampFadeTimeSeconds(fMusicFinaleCrossFadeTimeOut.Float()));
    arFinale.FadeInPlay(BSAudioUtil::ClampFadeTimeSeconds(fMusicFinaleCrossFadeTimeIn.Float()));
}

}  // namespace

void BGSMusicSingleTrack::DoUpdate() {
    unsigned int uicurrentTime = hTrackHandle.GetPlaybackPosition();
    if ((IsPlaying() || GetStatus() == MS_FINISHING) && !hTrackHandle.IsValid() && !hFinaleHandle.IsValid()) {
        SetTrackStatus(MS_FINISHED);
        uiNextCuePoint = 0;
        uiLastKnownPlaybackPosition = 0;
        return;
    }
    if (GetStatus() == MS_FINISHING) {
        unsigned int uicueTime = BSAudioUtil::SecondsToMilliseconds(CuePointsA[CuePointsA.QSize() - 1]);
        if (uicueTime > uiLastKnownPlaybackPosition) {
            unsigned int nextCue = BSAudioUtil::SecondsToMilliseconds(CuePointsA[uiNextCuePoint]);
            if (uicurrentTime >= nextCue || nextCue - uicurrentTime < 50) {
                if (ShouldPlayFinale())
                    DoCrossFade(hTrackHandle, hFinaleHandle);
                else
                    hTrackHandle.Seek(uicueTime);
                uiLastKnownPlaybackPosition = uicueTime;
            } else {
                uiLastKnownPlaybackPosition = uicurrentTime;
            }
        }
    } else if (IsPlaying() && uiLoopsRemaining && pLoopData && uiLastKnownPlaybackPosition != hTrackHandle.GetPlaybackPosition()) {
        unsigned int end = BSAudioUtil::SecondsToMilliseconds(pLoopData->fLoopEnd);
        if (uicurrentTime >= end || end - uicurrentTime < 50) {
            hTrackHandle.Seek(BSAudioUtil::SecondsToMilliseconds(pLoopData->fLoopBegin));
            --uiLoopsRemaining;
            uiLastKnownPlaybackPosition = uicurrentTime;
        }
    }
}

void BGSMusicSingleTrack::DoPause() {
    if (GetStatus() == MS_FINISHING) {
        SetTrackStatus(MS_FINISHED);
        hTrackHandle.FadeOutAndRelease(500);
        hFinaleHandle.FadeOutAndRelease(500);
    } else {
        SetTrackStatus(MS_PAUSED);
        hTrackHandle.Pause();
    }
}

void BGSMusicSingleTrack::DoSetDuckingAttenuation(unsigned short ausDucking) {
    hTrackHandle.FadeTo(ausDucking, BSAudioUtil::ClampFadeTimeSeconds(fMusicDuckingSeconds.Float()));
}

void BGSMusicSingleTrack::DoClearDucking() {
    hTrackHandle.FadeTo(0, BSAudioUtil::ClampFadeTimeSeconds(fMusicUnDuckingSeconds.Float()));
}

float BGSMusicSingleTrack::GetDurationImpl() const {
    static const float fSecondsPerMillisecondC = 0.001f;
    return hTrackHandle.GetDuration() * fSecondsPerMillisecondC;
}
