#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/objects/bgsprojectile.h"
#include "shared/tesforms/objects/bgsprojectile.local.h"

SettingT<GameSettingCollection> fDefaultRelaunchInterval("fDefaultRelaunchInterval", 0.25f);
SettingT<GameSettingCollection> fArrowWobbleCurve("fArrowWobbleCurve", 1.0f);
SettingT<GameSettingCollection> fArrowWobbleDuration("fArrowWobbleDuration", 1.0f);
SettingT<GameSettingCollection> fArrowWobbleAmplitude("fArrowWobbleAmplitude", 0.1f);
SettingT<GameSettingCollection> fArrowWobblePeriod("fArrowWobblePeriod", 0.05f);

namespace {

void OldLoadData::CopyTo(BGSProjectileData &arData) {
    arData.iFlags = uiFlags;
    arData.fGravity = fGravity;
    arData.fSpeed = fSpeed;
    arData.fRange = fRange;
    arData.pLight = pLight;
    arData.pMuzzleFlashLight = pMuzzleFlashLight;
    arData.fExplosionProximity = fExplosionProximity;
    arData.fExplosionTimer = fExplosionTimer;
    arData.pExplosionType = pExplosionType;
    arData.pActiveSoundLoop = pActiveSoundLoop;
    arData.fMuzzleFlashDuration = fMuzzleFlashDuration;
    arData.fFadeOutTime = fFadeOutTime;
    arData.fForce = fForce;
    arData.pCountdownSound = pCountdownSound;
    arData.pDeactivateSound = pDeactivateSound;
    arData.pDefaultWeaponSource = pDefaultWeaponSource;
    arData.fConeSpread = fConeSpread;
    arData.fCollisionRadius = fCollisionRadius;
    arData.fLifetime = fLifetime;
    arData.fRelaunchInterval = fRelaunchInterval;
    arData.pDecalData = pDecalData;
    arData.pCollisionLayer = pCollisionLayer;
}

}  // namespace
