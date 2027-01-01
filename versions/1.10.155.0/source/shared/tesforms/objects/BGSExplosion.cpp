#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/gameplay/bgsimpactdata.h"
#include "shared/tesforms/gameplay/bgsimpactdataset.h"
#include "shared/tesforms/objects/bgsexplosion.h"

BGSExplosionData::BGSExplosionData() {
    eSoundLevel = SOUND_LEVEL_NORMAL;
    pLight = 0;
    pSound1 = 0;
    pSound2 = 0;
    pImpactDataSet = 0;
    pImpactPlacedObject = 0;
    fForce = 0.0f;
    fDamage = 0.0f;
    fInnerRadius = 0.0f;
    fOuterRadius = 0.0f;
    fImageSpaceRadius = 0.0f;
    fVerticalOffsetMult = 0.0f;
    uiFlags = 0;
    pSpawnProjectile = 0;
    ProjectileVector = NiPoint3::ZERO;
    fProjectileSpread = 0.0f;
    uiProjectileCount = 0;
    fPlacedObjectFadeDelay = 0.0f;
    eStaggerMagnitude = STAGGER_NONE;
}

void BGSExplosionData::Initialize() {
    eSoundLevel = SOUND_LEVEL_NORMAL;
    pLight = 0;
    pSound1 = 0;
    pSound2 = 0;
    pImpactDataSet = 0;
    pImpactPlacedObject = 0;
    fForce = 0.0f;
    fDamage = 0.0f;
    fInnerRadius = 0.0f;
    fOuterRadius = 0.0f;
    fImageSpaceRadius = 0.0f;
    fVerticalOffsetMult = 0.0f;
    uiFlags = 0;
    pSpawnProjectile = 0;
    ProjectileVector = NiPoint3::ZERO;
    fProjectileSpread = 0.0f;
    uiProjectileCount = 0;
    fPlacedObjectFadeDelay = 0.0f;
    eStaggerMagnitude = STAGGER_NONE;
}

BGSImpactData *BGSExplosion::GetImpactData(unsigned int aehkMatType) {
    if (Data.pImpactDataSet)
        return Data.pImpactDataSet->GetImpactData(aehkMatType);
    return 0;
}
