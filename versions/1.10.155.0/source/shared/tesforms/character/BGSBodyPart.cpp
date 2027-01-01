#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/tesforms/character/bgsbodypart.local.h"
#include "shared/tesforms/character/bgsbodypartdefs.h"

namespace BGSBodyPartDefs {

bool HitReactionData::operator==(const HitReactionData &arData) const {
    return ChainStart == arData.ChainStart && ChainEnd == arData.ChainEnd && VariableX == arData.VariableX && VariableY == arData.VariableY && VariableZ == arData.VariableZ;
}

}  // namespace BGSBodyPartDefs

OLD_PART_DATA::OLD_PART_DATA() : fDamageMult(1.0f), pExplosionGenericDebris(0), pExplosion(0), fExplosionGenericDebrisScale(1.0f), pDismemberGenericDebris(0), pDismemberExplosion(0), fDismemberGenericDebrisScale(1.0f), kGoreTranslate(NiPoint3::ZERO), kGoreRotate(NiPoint3::ZERO), pDismemberImpactDataSet(0), pExplosionImpactDataSet(0), fExplosionSpecialDebrisScale(1.0f), cFlags(0), cType(255), cHealthPercent(5), cActorValue(-1), cToHitChance(100), cExplosionChance(0), cDismemberGenericDebrisCount(0), cExplosionGenericDebrisCount(0), cDismemberDecalCount(0), cExplosionDecalCount(0), cGeometrySegmentIndex(0) {}
