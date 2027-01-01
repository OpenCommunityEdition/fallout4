#include "bscore/bstarray.h"
#include "bsmain/xinisetting.h"
#include "game/magic/magiccaster.h"
#include "game/magic/magiccaster.local.h"
#include "shared/magic/magicitem.h"
#include "shared/magic/magicsystemdefs.h"

ReleaseSoundFunctor::ReleaseSoundFunctor(MagicCaster &arCaster) : rCaster(arCaster) {}

void MagicCaster::RequestCast() {
    eState = REQUEST;
    RequestCastImpl();
}

SettingT<INISettingCollection> fMagicTargetLocationNormalActorRadius("fMagicTargetLocationNormalActorRadius:Gameplay", 32.0f);
SettingT<INISettingCollection> fMagicTargetLocationExtraLargeActorRadius("fMagicTargetLocationExtraLargeActorRadius:Gameplay", 256.0f);
SettingT<INISettingCollection> bMagicDebug("bMagicDebug:Combat", false);

PrepareSoundFunctor::PrepareSoundFunctor(MagicCaster &arCaster, MagicItem *apSpell) : rCaster(arCaster), pSpell(apSpell) {}

StopSoundFunctor::StopSoundFunctor(MagicCaster &arCaster) : rCaster(arCaster) {}

void MagicCaster::StopSound(MagicSystem::SoundID aeID) {
    hSounds[aeID].Stop();
}
