#include "bsmain/xinisetting.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combatthreatmap.h"
#include "game/ai/combat/combatthreatmap.local.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/tesforms/world/tesobjectrefr.h"

SettingT<INISettingCollection> bDebugCombatThreats("bDebugCombatThreats:Combat", false);

namespace {

AutoRegisterCombatObject<CombatThreatExplosion> registerCombatThreatExplosion;
AutoRegisterCombatObject<CombatThreatProjectile> registerCombatThreatProjectile;
AutoRegisterCombatObject<CombatThreatLOF> registerCombatThreatLOF;
AutoRegisterCombatObject<CombatThreatMelee> registerCombatThreatMelee;

}  // namespace

CombatThreatData::CombatThreatData(unsigned int auiThreatType, TESObjectREFR *apThreat, float afDamage, float afRadius, float afStartTime,
                                   float afEndTime, float afLength, float afHeight, float afAngle, float afGravity,
                                   unsigned int auiFlags) : uiThreatType(auiThreatType), pThreat(apThreat), fDamage(afDamage),
                                   fRadius(afRadius), fStartTime(afStartTime), fEndTime(afEndTime), fLength(afLength), fHeight(afHeight),
                                   fAngle(afAngle), fGravity(afGravity), uiFlags(auiFlags) {}

float CombatThreat::GetThreatHeading() const {
    if (0.0f < fLength)
        return ThreatAngle.z;
    return CachedLinearVelocity.GetZAngleFromVector();
}

int SortThreatFunctor::operator()(const NiPointer<CombatThreat> &spThreat1, const NiPointer<CombatThreat> &spThreat2) const {
    return spThreat1->QDamage() > spThreat2->QDamage() ? -1 : 1;
}
