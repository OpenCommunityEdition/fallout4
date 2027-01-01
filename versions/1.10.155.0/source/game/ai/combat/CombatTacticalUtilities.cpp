#include "bsmain/bspointerhandle.h"
#include "game/ai/actor.h"
#include "game/ai/combat/combatblackboard.h"
#include "game/ai/combat/combatcontroller.h"
#include "game/ai/combat/combatdefs.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combattacticalutilities.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern CombatBlackboardKey<CombatSuppressiveFireBehavior *> CombatSuppressiveFireBehaviorKey;

CombatBlackboardKey<CombatSuppressiveFireBehavior *> CombatSuppressiveFireBehaviorKey("SuppressiveFireBehavior");

namespace {

AutoRegisterCombatObject<CombatSuppressiveFireBehavior> registerCombatSuppressiveFireBehavior;

}  // namespace

CombatSuppressiveFireBehavior::~CombatSuppressiveFireBehavior() {
    ClearSuppressor();
}

bool CombatTacticalUtilities::IsSuppressing(Actor *apActor) {
    CombatSuppressiveFireBehavior *psuppressiveFireBehavior = 0;
    return apActor->QCombatController() && apActor->QCombatController()->QCombatBlackboard()->Get(CombatSuppressiveFireBehaviorKey,
        psuppressiveFireBehavior) && psuppressiveFireBehavior && psuppressiveFireBehavior->QSuppressor()
        && psuppressiveFireBehavior->GetRefCount() >= (psuppressiveFireBehavior->QSelfSuppression() ? 1 : 2);
}

bool CombatTacticalUtilities::CheckAlternateTarget(Actor &arActor, Actor &arTarget, TESObjectREFR &arAlternateTarget,
    const CombatRange &arRange) {
    float val = CalculateAlternateTargetDPS(arActor, arTarget, arAlternateTarget, arRange);
    return val > 0.0f;
}
