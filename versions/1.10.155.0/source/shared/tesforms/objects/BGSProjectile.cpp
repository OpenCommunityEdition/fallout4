#include "bshavok/bhkcollisionfilterdefs.h"
#include "bsmain/setting.h"
#include "shared/formcomponents/tesmodel.h"
#include "shared/formulas/aiformulas.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/gameplay/bgscollisionlayer.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/gameplay/bgssounddescriptorform.h"
#include "shared/tesforms/objects/bgsprojectile.h"
#include "shared/tesforms/objects/bgsprojectile.local.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#ifdef BETAVERSION
#include "bssystem/bsfixedstring.h"
#endif

extern BGSDefaultObject DefaultRicochetSound_DO;
extern SettingT<GameSettingCollection> fDefaultRelaunchInterval;

namespace {

#ifdef BETAVERSION
BSFixedString gravTag("fGravity");

BSFixedString speedTag("fSpeed");

BSFixedString rangeTag("fRange");

BSFixedString projForceTag("fForce");

BSFixedString expProxTag("fExplosionProximity");

BSFixedString expTimerTag("fExplosionTimer");

BSFixedString launchIntTag("fRelaunchInterval");

BSFixedString flagTag("iFlags");

BSFixedString expTypeTag("pExplosionType");

BSFixedString projLightTag("pLight");

BSFixedString muzFlashTag("pMuzzleFlashLight");

BSFixedString muzFlashDurTag("fMuzzleFlashDuration");

BSFixedString countSoundTag("pCountdownSound");

BSFixedString deactivateSoundTag("pDeactivateSound");

BSFixedString coneSpreadTag("fConeSpread");

BSFixedString colRadiusTag("fCollisionRadius");

BSFixedString lifetimeTag("fLifetime");

BSFixedString decalDataTag("pDecalData");
#endif

}  // namespace

BGSProjectileData::BGSProjectileData() {
    iFlags = 0x10000;
    fGravity = 0.0f;
    fSpeed = 1000.0f;
    fRange = 4000.0f;
    fExplosionProximity = 0.0f;
    fExplosionTimer = 0.0f;
    pLight = nullptr;
    pMuzzleFlashLight = nullptr;
    pExplosionType = nullptr;
    pActiveSoundLoop = nullptr;
    fMuzzleFlashDuration = 0.0f;
    fFadeOutTime = 0.0f;
    fForce = 0.0f;
    pCountdownSound = nullptr;
    pDeactivateSound = nullptr;
    pDefaultWeaponSource = nullptr;
    fConeSpread = 0.0f;
    fCollisionRadius = 10.0f;
    fLifetime = 0.0f;
    fRelaunchInterval = fDefaultRelaunchInterval.Float();
    pDecalData = nullptr;
    pCollisionLayer = nullptr;
    pVATSProjectile = nullptr;
    ucTracerFrequency = 0;
}

SettingT<GameSettingCollection> fDefaultRelaunchInterval("fDefaultRelaunchInterval", 0.25f);
SettingT<GameSettingCollection> fArrowWobbleCurve("fArrowWobbleCurve", 1.0f);
SettingT<GameSettingCollection> fArrowWobbleDuration("fArrowWobbleDuration", 1.0f);
SettingT<GameSettingCollection> fArrowWobbleAmplitude("fArrowWobbleAmplitude", 0.1f);
SettingT<GameSettingCollection> fArrowWobblePeriod("fArrowWobblePeriod", 0.05f);

void BGSProjectileData::Initialize() {
    iFlags = 0x10000;
    fGravity = 0.0f;
    fSpeed = 1000.0f;
    fRange = 4000.0f;
    fExplosionProximity = 0.0f;
    fExplosionTimer = 0.0f;
    pLight = nullptr;
    pMuzzleFlashLight = nullptr;
    pExplosionType = nullptr;
    pActiveSoundLoop = nullptr;
    fMuzzleFlashDuration = 0.0f;
    fFadeOutTime = 0.0f;
    fForce = 0.0f;
    pCountdownSound = nullptr;
    pDeactivateSound = nullptr;
    pDefaultWeaponSource = nullptr;
    fConeSpread = 0.0f;
    fCollisionRadius = 10.0f;
    fLifetime = 0.0f;
    fRelaunchInterval = fDefaultRelaunchInterval.Float();
    pDecalData = nullptr;
    pCollisionLayer = nullptr;
    pVATSProjectile = nullptr;
    ucTracerFrequency = 0;
}

BGSProjectile::~BGSProjectile() {
    MuzzleFlashModel.ClearDataComponent();
}

void BGSProjectile::ClearData() {
    MuzzleFlashModel.ClearDataComponent();
}

bool BGSProjectile::UsesCollisionRadius(BGSProjectile::BGSProjectileFlags aeMotionFlag) {
    return aeMotionFlag == MOTION_MISSILE || aeMotionFlag == MOTION_GRENADE || aeMotionFlag == MOTION_CONE || aeMotionFlag == MOTION_ARROW;
}

void BGSProjectile::UnClone3D(TESObjectREFR *apRequester) {
    ClearRequesterHandle(apRequester);
    if (apRequester)
        TESObject::UnClone3D(apRequester);
}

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

void BGSProjectile::SetFlag(BGSProjectile::BGSProjectileFlags aeFlag, bool abValue) {
    if (abValue)
        Data.iFlags |= aeFlag;
    else
        Data.iFlags &= ~aeFlag;
}

BGSDefaultObject DefaultRicochetSound_DO("DefaultRicochetSound_DO", 132, "Default sound played when a projectile ricochets.");

BGSSoundDescriptorForm *BGSProjectile::GetRicochetSound() const {
    return static_cast<BGSSoundDescriptorForm *>(DefaultRicochetSound_DO.QForm());
}

float BGSProjectile::GetRelaunchInterval(const BGSProjectile *apProjectile) {
    if (apProjectile)
        return apProjectile->Data.fRelaunchInterval;
    return fDefaultRelaunchInterval.Float();
}

COL_LAYER BGSProjectile::GetCollisionLayer() const {
    if (Data.pCollisionLayer)
        return static_cast<COL_LAYER>(Data.pCollisionLayer->QCollisionIdx());
    return L_PROJECTILE;
}

COL_LAYER BGSProjectile::GetDefaultCollisionLayer() const {
    return L_PROJECTILE;
}

int BGSProjectile::GetSoundLevelValue() const {
    return AiFormulas::GetSoundLevelValue(eSoundLevel, 1.0f);
}
