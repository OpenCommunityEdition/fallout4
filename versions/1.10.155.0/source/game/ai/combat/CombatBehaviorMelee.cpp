#include "game/ai/aitimer.h"
#include "game/ai/combat/combatbehaviormelee.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/ai/bgsattackdata.h"

CombatAttackData::CombatAttackData() {}

CombatAttackData::CombatAttackData(BGSAttackData *apAttackData) : pAttackData(apAttackData), AttackVector(NiPoint3::ZERO), AttackTranslation(NiPoint3::ZERO), fAttackDistance(0.0f), fAttackTime(0.0f) {}

CombatAttackData::~CombatAttackData() {}

void CombatAttackData::SetAnimationData(float afAttackTime, float afAttackDistance, const NiPoint3 &arAttackVector, const NiPoint3 &arAttackTranslation) {
    fAttackTime = afAttackTime;
    fAttackDistance = afAttackDistance;
    AttackVector = arAttackVector;
    AttackTranslation = arAttackTranslation;
}

bool CombatAttackData::IsDirectionalAttack() const {
    return 0.0f != pAttackData->QAttackAngle();
}

bool CombatAttackData::IsValid() const {
    return 0.0f < fAttackTime && 0.0f < pAttackData->QAttackChance();
}

void CombatAttackData::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    RecoveryTimer.SaveGame(apSaveGameBuffer);
}

void CombatAttackData::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    RecoveryTimer.LoadGame(apLoadGameBuffer);
}

void CombatBehaviorContextMelee::Enter() {
    GatherAttackData();
}
