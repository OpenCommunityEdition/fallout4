#include "bsmain/xinisetting.h"
#include "shared/water/bgswateraudio.local.h"

namespace {

SettingT<INISettingCollection> fWaterAudioFadeInSeconds("fWaterAudioFadeInSeconds:Audio", 3.0f);
SettingT<INISettingCollection> fWaterAudioFadeOutSeconds("fWaterAudioFadeOutSeconds:Audio", 5.0f);
SettingT<INISettingCollection> uiWaterAudioSamplePointsToUse("uWaterAudioSamplePointsToUse:Audio", 8u);
SettingT<INISettingCollection> uiWaterAudioAxisSamplePoints("uWaterAudioAxisSamplePoints:Audio", 8u);
SettingT<INISettingCollection> uiWaterAudioAmbientAttenuation("uWaterAudioAmbientAttenuation:Audio", 2200u);

SoundIDReleaseFunc::SoundIDReleaseFunc() {}

UnderwaterCategoryManipulator::UnderwaterCategoryManipulator(bool abMute) {
    bMute = abMute;
}

}  // namespace
