#include "bsmain/xinisetting.h"
#include "game/ai/combat/projectile.h"

SettingT<INISettingCollection> bProjectileDebug("bProjectileDebug:Combat", false);
SettingT<INISettingCollection> fProjectileDebugDuration("fProjectileDebugDuration:Combat", 5.0f);
SettingT<INISettingCollection> bVATSProjectileDebug("bVATSProjectileDebug:Combat", false);
SettingT<INISettingCollection> Projectile::fMostCommonRadius1S("fMostCommonProjectileCollisionRadius1:Combat", 2.0f);
SettingT<INISettingCollection> Projectile::fMostCommonRadius2S("fMostCommonProjectileCollisionRadius2:Combat", 5.0f);
SettingT<INISettingCollection> Projectile::fMostCommonRadius3S("fMostCommonProjectileCollisionRadius3:Combat", 10.0f);
SettingT<INISettingCollection> fProjectileNearMissDist("fProjectileNearMissDist:Combat", 400.0f);
SettingT<INISettingCollection> fProjectileMaxPenetration("fProjectileMaxPenetration:Combat", 120.0f);
SettingT<INISettingCollection> fProjectileDefaultWaterSplashSize("fProjectileDefaultWaterSplashSize:Combat", 10.0f);

namespace {

SettingT<INISettingCollection> cImpactDecalMaxResults("cImpactDecalMaxResults:Combat", static_cast<char>(10));

}  // namespace

void Projectile::StopCountdownSound() {
    hSndCountdown.Stop();
}

void Projectile::StopMainSound() {
    hSndHandle.Stop();
}
