#include "bsmain/xinisetting.h"
#include "game/misc/bgsimpactmanager.local.h"

SettingT<INISettingCollection> iCollisionSoundTimeDelta("iCollisionSoundTimeDelta:Audio", 100);
SettingT<INISettingCollection> fCollisionSoundHeavyThreshold("fCollisionSoundHeavyThreshold:Audio", 200.0f);

namespace {

SettingT<INISettingCollection> bFootstepSoundsEnabled("bFootstepSoundsEnabled:Audio", true);

FindImpactEffectFunctor::FindImpactEffectFunctor(const char *apEffectName) : EffectName(apEffectName), pFoundImpact(0) {}

}  // namespace
