#include "bsaudio/bssoundhandle.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "shared/tesforms/gameplay/bgsmusicsingletrack.h"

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

bool IsWithinTolerance(unsigned int auiTargetTime, unsigned int auiCurrentTime) {
    return (auiCurrentTime >= auiTargetTime || auiTargetTime - auiCurrentTime < 50) ? true : false;
}

void DoCrossFade(BSSoundHandle &arTrack, BSSoundHandle &arFinale) {
    arTrack.FadeOutAndRelease(BSAudioUtil::ClampFadeTimeSeconds(fMusicFinaleCrossFadeTimeOut.Float()));
    arFinale.FadeInPlay(BSAudioUtil::ClampFadeTimeSeconds(fMusicFinaleCrossFadeTimeIn.Float()));
}

}  // namespace

void BGSMusicSingleTrack::DoSetDuckingAttenuation(unsigned short ausDucking) {
    hTrackHandle.FadeTo(ausDucking, BSAudioUtil::ClampFadeTimeSeconds(fMusicDuckingSeconds.Float()));
}

void BGSMusicSingleTrack::DoClearDucking() {
    hTrackHandle.FadeTo(0, BSAudioUtil::ClampFadeTimeSeconds(fMusicUnDuckingSeconds.Float()));
}
