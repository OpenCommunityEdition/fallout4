#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/formcomponents/tesmodel.h"
#include "shared/formulas/aiformulas.h"
#include "shared/tesforms/gameplay/bgsimpactdata.h"
#include "shared/tesforms/gameplay/bgsimpactdataset.h"
#include "shared/tesforms/gameplay/bgstextureset.h"
#include "shared/tesforms/objects/bgsdebris.h"
#include "shared/tesforms/objects/bgsexplosion.h"
#ifdef BETAVERSION
#include "bssystem/bsfixedstring.h"
#endif

namespace {

#ifdef BETAVERSION
BSFixedString lightTag("pLight");

BSFixedString snd1Tag("pSound1");

BSFixedString snd2Tag("pSound2");

BSFixedString impactSetTag("pImpactDataSet");

BSFixedString placedObjectTag("pImpactPlacedObject");

BSFixedString spawnProjTag("pSpawnProjectile");

BSFixedString spawnProjVector("ProjectileVector");

BSFixedString spawnProjSpread("fProjectileSpread");

BSFixedString spawnProjCount("uiProjectileCount");

BSFixedString forceTag("fForce");

BSFixedString damageTag("fDamage");

BSFixedString radiusTag("fRadius");

BSFixedString imageSpaceRadiusTag("fImageSpaceRadius");

BSFixedString vertOffsetTag("fVerticalOffsetMult");

BSFixedString expFlagsTag("uiFlags");

BSFixedString soundLevelTag("eSoundLevel");
#endif

}  // namespace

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

BGSExplosion::~BGSExplosion() {}

BGSExplosionData *BGSExplosion::GetData() {
    return &Data;
}

void BGSExplosion::InitializeData() {
    Data.eSoundLevel = SOUND_LEVEL_NORMAL;
    Data.pLight = 0;
    Data.pSound1 = 0;
    Data.pSound2 = 0;
    Data.pImpactDataSet = 0;
    Data.pImpactPlacedObject = 0;
    Data.fForce = 0.0f;
    Data.fDamage = 0.0f;
    Data.fInnerRadius = 0.0f;
    Data.fOuterRadius = 0.0f;
    Data.fImageSpaceRadius = 0.0f;
    Data.fVerticalOffsetMult = 0.0f;
    Data.uiFlags = 0;
    Data.pSpawnProjectile = 0;
    Data.ProjectileVector = NiPoint3::ZERO;
    Data.fProjectileSpread = 0.0f;
    Data.uiProjectileCount = 0;
    Data.fPlacedObjectFadeDelay = 0.0f;
    Data.eStaggerMagnitude = STAGGER_NONE;
}

void BGSExplosion::TestHavokLayer() {
    if (QModelAsFixedString().QLength() != 0)
        BGSDebris::TestHavokLayer(GetModel());
}

void BGSExplosion::SetFlag(BGSExplosion::BGSExplosionFlags aeFlag, bool abValue) {
    if (abValue)
        Data.uiFlags |= aeFlag;
    else
        Data.uiFlags &= ~aeFlag;
}

BGSTextureSet *BGSExplosion::GetDecalTextureSet(unsigned int aehkMatType) {
    if (Data.pImpactDataSet) {
        BGSImpactData *pImpactData = Data.pImpactDataSet->GetImpactData(aehkMatType);
        if (pImpactData)
            return pImpactData->GetDecalTextureSet();
        return 0;
    }
    return 0;
}

BGSImpactData *BGSExplosion::GetImpactData(unsigned int aehkMatType) {
    if (Data.pImpactDataSet)
        return Data.pImpactDataSet->GetImpactData(aehkMatType);
    return 0;
}

int BGSExplosion::GetSoundLevelValue() const {
    return AiFormulas::GetSoundLevelValue(Data.eSoundLevel, 1.0f);
}
