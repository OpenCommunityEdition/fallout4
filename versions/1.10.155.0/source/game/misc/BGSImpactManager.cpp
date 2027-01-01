#include "bsmain/xinisetting.h"

SettingT<INISettingCollection> iCollisionSoundTimeDelta("iCollisionSoundTimeDelta:Audio", 100);
SettingT<INISettingCollection> fCollisionSoundHeavyThreshold("fCollisionSoundHeavyThreshold:Audio", 200.0f);

namespace {

SettingT<INISettingCollection> bFootstepSoundsEnabled("bFootstepSoundsEnabled:Audio", true);

}  // namespace
