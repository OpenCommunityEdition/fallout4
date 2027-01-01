#include "game/ai/combat/combataimcontroller.h"
#include "game/ai/combat/combatbehaviorcontroller.h"
#include "game/ai/combat/combatbehaviorrangedgrenade.h"
#include "game/ai/combat/combatbehaviorthread.h"
#include "game/ai/combat/combatcontroller.h"
#include "game/ai/combat/combatstate.h"

void CombatBehaviorContextGrenade::FinishThrow() {
    if (spAimController)
        spAimController->StopFiring();
}

bool CombatBehaviorContextGrenade::CheckDetection() const {
    return CombatBehaviorController::QCurrentThread()->QController()->QCombatController()->GetCombatState()->QTargetKnown();
}
