#include "bsaudio/bssoundhandle.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstsmallarray.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/water/bgswateraudio.local.h"

namespace { extern BSSoundHandle hAWSound; }
namespace { extern SettingT<INISettingCollection> fWaterAudioFadeOutSeconds; }
namespace BSAudioUtil { unsigned short ClampFadeTimeSeconds(float); }
namespace { extern BSSoundHandle hAWSound2D; }

namespace {

SettingT<INISettingCollection> fWaterAudioFadeInSeconds("fWaterAudioFadeInSeconds:Audio", 3.0f);
SettingT<INISettingCollection> fWaterAudioFadeOutSeconds("fWaterAudioFadeOutSeconds:Audio", 5.0f);
SettingT<INISettingCollection> uiWaterAudioSamplePointsToUse("uWaterAudioSamplePointsToUse:Audio", 8u);
SettingT<INISettingCollection> uiWaterAudioAxisSamplePoints("uWaterAudioAxisSamplePoints:Audio", 8u);
SettingT<INISettingCollection> uiWaterAudioAmbientAttenuation("uWaterAudioAmbientAttenuation:Audio", 2200u);
BSTSmallArray<NiPoint3, 9> WaterPointsA;
BSSpinLock AudioRegistrationLock;
BSFixedString SoundNodeNameC("SoundNode");

SoundIDReleaseFunc::SoundIDReleaseFunc() {}

BSContainer::ForEachResult SoundIDReleaseFunc::operator()(BSSoundHandle &arHandle) {
    arHandle.Stop();
    arHandle.Release(true);
    return BSContainer::Continue;
}

void EndSoundsIfPlaying() {
    if (hAWSound.IsPlaying())
        hAWSound.FadeOutAndRelease(BSAudioUtil::ClampFadeTimeSeconds(fWaterAudioFadeOutSeconds.Float()));
    if (hAWSound2D.IsPlaying())
        hAWSound2D.FadeOutAndRelease(BSAudioUtil::ClampFadeTimeSeconds(fWaterAudioFadeOutSeconds.Float()));
}

UnderwaterCategoryManipulator::UnderwaterCategoryManipulator(bool abMute) {
    bMute = abMute;
}

}  // namespace
