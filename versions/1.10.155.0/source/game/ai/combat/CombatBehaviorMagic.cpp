#include "game/ai/combat/combatbehaviorcontroller.h"
#include "game/ai/combat/combatbehaviormagic.h"
#include "game/ai/combat/combatbehaviorthread.h"
#include "game/ai/combat/combatmagiccaster.h"
#include "game/magic/actormagiccaster.h"
#include "game/magic/magiccaster.h"

bool CombatBehaviorContextMagic::CheckReady() const {
    return pMagicCaster->QMagicCasterState() == MagicCaster::READY;
}

bool CombatBehaviorContextMagic::CheckFinished() const {
    return pMagicCaster->QMagicCasterState() == MagicCaster::NO_SPELL;
}

bool CombatBehaviorContextMagic::CheckCasting() const {
    return pMagicCaster->QMagicCasterState() != MagicCaster::NO_SPELL;
}

bool CombatBehaviorContextMagic::CheckStopCast() const {
    return spCaster->CheckStopCast(CombatBehaviorController::QCurrentThread()->QController()->QCombatController());
}

float CombatBehaviorContextMagic::CalcMagicHoldTime() const {
    return spCaster->CalcMagicHoldTime(CombatBehaviorController::QCurrentThread()->QController()->QCombatController());
}
