#include "bsaudio/bsaudiomanager.h"
#include "bsaudio/bssoundhandle.h"
#include "bshavok/bhkcollisionfilterdefs.h"
#include "bsmain/xinisetting.h"
#include "game/ai/combat/projectile.h"
#include "game/ai/combat/projectile.local.h"
#include "shared/magic/magicitemtraversalfunctor.h"
#include "shared/tesforms/gameplay/bgsmaterialtype.h"
#include "shared/tesforms/gameplay/bgssounddescriptorform.h"
#include "shared/tesforms/world/tesobjectrefr.h"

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

void SetupActiveSound(BSSoundHandle &arHandle, const BGSSoundDescriptorForm &arSound, float afDistance) {
    if (!arHandle.IsValid())
        BSAudioManager::QInstance().GetSoundHandle(arHandle, arSound, afDistance, 16, 0);
}

SettingT<INISettingCollection> cImpactDecalMaxResults("cImpactDecalMaxResults:Combat", static_cast<char>(10));

ApplyTypedDamageFunctor::ApplyTypedDamageFunctor(TESObjectREFR *apTarget) : pTarget(apTarget) {}

}  // namespace

void Projectile::StopCountdownSound() {
    hSndCountdown.Stop();
}

unsigned int Projectile::ImpactData::GetMaterialID() const {
    if (pMaterialType)
        return pMaterialType->QMaterialID();
    return 0;
}

void Projectile::StopMainSound() {
    hSndHandle.Stop();
}

bool Projectile::IsTriggerBoxCollisionLayer(COL_LAYER aeCollisionLayer) {
    bool bResult = false;
    if (aeCollisionLayer == L_TRIGGER || static_cast<unsigned int>(aeCollisionLayer - 23) <= 1)
        bResult = true;
    return bResult;
}
