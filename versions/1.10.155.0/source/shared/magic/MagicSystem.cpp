#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bsmain/setting.h"
#include "bssystem/bsfixedstring.h"
#include "game/gameenums.h"
#include "shared/ai/actorvalue.h"
#include "shared/magic/effectsetting.h"
#include "shared/magic/magicitemtraversalfunctor.h"
#include "shared/magic/magicsystem.local.h"
#include "shared/magic/magicsystemdefs.h"
#include "shared/misc/xgamesetting.h"
#include "shared/sharedenums.h"

static BSTArray<const char * (*)()> EffectNoCastReasonsA;
namespace { extern bool bShowMagicStats; }
extern SettingT<GameSettingCollection> fInvisibilityMaxRefraction;
extern SettingT<GameSettingCollection> fInvisibilityMinRefraction;
extern SettingT<GameSettingCollection> fMagicBallOptimalDistance;
extern SettingT<GameSettingCollection> fMagicBallMaximumDistance;
extern SettingT<GameSettingCollection> fMagicFogOptimalDistance;
extern SettingT<GameSettingCollection> fMagicFogMaximumDistance;
extern SettingT<GameSettingCollection> fMagicSprayOptimalDistance;
extern SettingT<GameSettingCollection> fMagicSprayMaximumDistance;
extern SettingT<GameSettingCollection> fMagicBoltOptimalDistance;
extern SettingT<GameSettingCollection> fMagicBoltMaximumDistance;
namespace FixedStrings { extern BSFixedString strHeadMagicNode; }
namespace FixedStrings { extern BSFixedString strRightMagicNode; }
namespace FixedStrings { extern BSFixedString strLeftMagicNode; }
namespace { extern const char *pCastingSourceNames[4]; }
namespace { extern const char *pWardStateNames[3]; }
extern SettingT<GameSettingCollection> fMagicCasterTargetUpdateInterval;
namespace { extern SettingT<GameSettingCollection> *pSchoolNames[5]; }
namespace { extern SettingT<GameSettingCollection> *pSpellTypeNames[14]; }
namespace { extern SettingT<GameSettingCollection> *pCastingTypeNames[3]; }
namespace { extern SettingT<GameSettingCollection> *pDeliveryNames[5]; }
namespace { extern SettingT<GameSettingCollection> *pProjectileTypeNames[4]; }

SettingT<GameSettingCollection> fMagicDefaultCEBarterFactor("fMagicDefaultCEBarterFactor", 1.0f);

namespace MagicSystem {

const char *GetMagicSchoolName(School aeIndex) {
    return pSchoolNames[aeIndex]->String();
}

const char *GetMagicTypeName(SpellType aeIndex) {
    return pSpellTypeNames[aeIndex]->String();
}

const char *GetCastingName(CastingType aeIndex) {
    return pCastingTypeNames[aeIndex]->String();
}

const char *GetMagicDeliveryName(Delivery aeIndex) {
    return pDeliveryNames[aeIndex]->String();
}

const char *GetMagicProjectileTypeName(ProjectileType aeIndex) {
    return pProjectileTypeNames[aeIndex]->String();
}

void SetShowMagicStats(bool abShow) {
    bShowMagicStats = abShow;
}

bool GetShowMagicStats() {
    return bShowMagicStats;
}

const char *GetCastingSourceName(CastingSource aeCastingSource) {
    if (aeCastingSource < CASTING_SOURCE_COUNT)
        return pCastingSourceNames[aeCastingSource];
    return "unknown";
}

const char *GetWardStateName(WardState aeState) {
    if (aeState < WS_COUNT)
        return pWardStateNames[aeState];
    return "unknown";
}

const ActorValueInfo *MagicSchoolToSkill(School aeSchool) {
    return 0;
}

School MagicSkillToSchool(const ActorValueInfo *apSkill) {
    return SCHOOL_COUNT;
}

float GetInvisibilityMaxRefraction() {
    return fInvisibilityMaxRefraction.Float();
}

float GetInvisibilityMinRefraction() {
    return fInvisibilityMinRefraction.Float();
}

void GetProjectileDistance(ProjectileType aeProjectileType, float &afOptimalDistance, float &afMaximumDistance) {
    afOptimalDistance = 1000.0f;
    afMaximumDistance = 2000.0f;
    switch (aeProjectileType) {
    case FOG:
        afOptimalDistance = fMagicFogOptimalDistance.Float();
        afMaximumDistance = fMagicFogMaximumDistance.Float();
        break;
    case SPRAY:
        afOptimalDistance = fMagicSprayOptimalDistance.Float();
        afMaximumDistance = fMagicSprayMaximumDistance.Float();
        break;
    case BOLT:
        afOptimalDistance = fMagicBoltOptimalDistance.Float();
        afMaximumDistance = fMagicBoltMaximumDistance.Float();
        break;
    default:
        afOptimalDistance = fMagicBallOptimalDistance.Float();
        afMaximumDistance = fMagicBallMaximumDistance.Float();
        break;
    }
}

bool ShouldEffectFlare(FlareType aeFlareType) {
    return false;
}

FlareType CheckEffectFlares(const EffectSetting *apEffectSetting) {
    return FLARE_NONE;
}

FlareType CheckEffectTriggersFlare(const EffectSetting *apEffectSetting) {
    return FLARE_NONE;
}

const BSFixedString &GetMagicNodeName(CastingSource aeSource) {
    switch (aeSource) {
    case RIGHT_HAND:
        return FixedStrings::strRightMagicNode;
    case LEFT_HAND:
        return FixedStrings::strLeftMagicNode;
    }
    return FixedStrings::strHeadMagicNode;
}

}  // namespace MagicSystem

GetMagicItemDescriptionFunctor::GetMagicItemDescriptionFunctor(BSStringT<char, -1, DynamicMemoryManagementPol> &arBuffer,
                                                               const char *apBeginTagFormat, const char *apEndTagFormat) :
                                                               pBuffer(&arBuffer), pBeginTagFormat(apBeginTagFormat),
                                                               pEndTagFormat(apEndTagFormat), bHitDescription(false) {}

namespace MagicSystem {

float GetMagicCasterTargetUpdateInterval() {
    return fMagicCasterTargetUpdateInterval.Float();
}

unsigned int RegisterNoCastReason(const char * (*apNoCastStringFunction)()) {
    return EffectNoCastReasonsA.Add(apNoCastStringFunction) + 100;
}

}  // namespace MagicSystem
