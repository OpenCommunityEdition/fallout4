#include <ctype.h>
#include <float.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/ai/actorvalue.h"
#include "shared/formcomponents/tesmodel.h"
#include "shared/tesforms/character/bgsbodypart.h"
#include "shared/tesforms/character/bgsbodypart.local.h"
#include "shared/tesforms/character/bgsbodypartdefs.h"
#include "shared/tesforms/gameplay/bgsimpactdataset.h"
#include "shared/tesforms/objects/bgsdebris.h"
#include "shared/tesforms/objects/bgsexplosion.h"

void PART_DATA::Initialize() {
    fDamageMult = 1.0f;
    fExplosionGenericDebrisScale = 1.0f;
    fDismemberGenericDebrisScale = 1.0f;
    fOnCrippleGenericDebrisScale = 1.0f;
    pExplosionGenericDebris = 0;
    pExplosion = 0;
    pDismemberGenericDebris = 0;
    pDismemberExplosion = 0;
    pOnCrippleGenericDebris = 0;
    pOnCrippleExplosion = 0;
    kGoreTranslate = NiPoint3::ZERO;
    kGoreRotate = NiPoint3::ZERO;
    pDismemberImpactDataSet = 0;
    pExplosionImpactDataSet = 0;
    pOnCrippleImpactDataSet = 0;
    fExplosionSpecialDebrisScale = 1.0f;
    cFlags = 0;
    cType = 255;
    cHealthPercent = 5;
    cToHitChance = 100;
    cExplosionChance = 0;
    ucNonLethalDismembermentChance = 0;
    cDismemberGenericDebrisCount = 0;
    cOnCrippleGenericDebrisCount = 0;
    pActorValue = 0;
    pArtObject = 0;
    cExplosionGenericDebrisCount = 0;
    cDismemberDecalCount = 0;
    cOnCrippleDecalCount = 0;
    cExplosionDecalCount = 0;
    cGeometrySegmentIndex = 0;
}

namespace BGSBodyPartDefs {

bool HitReactionData::operator==(const HitReactionData &arData) const {
    return ChainStart == arData.ChainStart && ChainEnd == arData.ChainEnd && VariableX == arData.VariableX &&
        VariableY == arData.VariableY && VariableZ == arData.VariableZ;
}

}  // namespace BGSBodyPartDefs

bool BGSBodyPartDefs::HitReactionData::operator!=(const BGSBodyPartDefs::HitReactionData &arData) const {
    return !(*this == arData);
}

BGSBodyPart::BGSBodyPart() {
    memset(&Data, 0, 168);
    Data.Initialize();
    ExplosionSpecialDebris.InitializeDataComponent();
    pBloodImpactMaterial = 0;
    pOnCrippleBloodImpactMaterial = 0;
    pDismemberBlood = 0;
    pMeatCapTextureSet = 0;
    pMeatCollarTextureSet = 0;
}

BGSBodyPart::~BGSBodyPart() {
    ExplosionSpecialDebris.ClearDataComponent();
    pMeatCapTextureSet = 0;
    pMeatCollarTextureSet = 0;
}

void BGSBodyPart::InitializeData() {
    ExplosionSpecialDebris.InitializeDataComponent();
    pBloodImpactMaterial = 0;
    pOnCrippleBloodImpactMaterial = 0;
    pDismemberBlood = 0;
    pMeatCapTextureSet = 0;
    pMeatCollarTextureSet = 0;
}

void BGSBodyPart::ClearData() {
    ExplosionSpecialDebris.ClearDataComponent();
    pMeatCapTextureSet = 0;
    pMeatCollarTextureSet = 0;
}

OLD_PART_DATA::OLD_PART_DATA() : fDamageMult(1.0f), pExplosionGenericDebris(0), pExplosion(0), fExplosionGenericDebrisScale(1.0f),
                             pDismemberGenericDebris(0), pDismemberExplosion(0), fDismemberGenericDebrisScale(1.0f),
                             kGoreTranslate(NiPoint3::ZERO), kGoreRotate(NiPoint3::ZERO), pDismemberImpactDataSet(0),
                             pExplosionImpactDataSet(0), fExplosionSpecialDebrisScale(1.0f), cFlags(0), cType(255), cHealthPercent(5),
                             cActorValue(-1), cToHitChance(100), cExplosionChance(0), cDismemberGenericDebrisCount(0),
                             cExplosionGenericDebrisCount(0), cDismemberDecalCount(0), cExplosionDecalCount(0), cGeometrySegmentIndex(0) {}

bool BGSBodyPart::IsDamageable() const {
    bool bResult = false;
    if (Data.pActorValue && Data.pActorValue->QType() == ActorValue::CONDITION)
        bResult = true;
    return bResult;
}

void BGSBodyPart::TestHavokLayer() {
    if (ExplosionSpecialDebris.QModelAsFixedString().QLength() != 0)
        BGSDebris::TestHavokLayer(ExplosionSpecialDebris.GetModel());
    if (Data.pExplosionGenericDebris)
        Data.pExplosionGenericDebris->TestHavokLayer();
    if (Data.pExplosion)
        Data.pExplosion->TestHavokLayer();
    if (Data.pDismemberGenericDebris)
        Data.pDismemberGenericDebris->TestHavokLayer();
    if (Data.pDismemberExplosion)
        Data.pDismemberExplosion->TestHavokLayer();
    if (Data.pDismemberImpactDataSet)
        Data.pDismemberImpactDataSet->TestHavokLayer();
    if (Data.pExplosionImpactDataSet)
        Data.pExplosionImpactDataSet->TestHavokLayer();
}
