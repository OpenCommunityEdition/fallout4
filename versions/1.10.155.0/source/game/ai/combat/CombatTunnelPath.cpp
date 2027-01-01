#include <intrin.h>
#include "bsmain/bspointerhandle.h"
#include "bspathfinding/bspathingsolution.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combatblackboard.h"
#include "game/ai/combat/combatdefs.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combatpath.h"
#include "game/ai/combat/combattargetselector.h"
#include "game/ai/combat/combattunnelpath.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

CombatBlackboardKey<AITimer> CombatTunnelPathRestrictTimerKey("CombatTunnelPathRestrictTimer");

namespace {

AutoRegisterCombatObject<CombatTunnelPathController> registerCombatTunnelPathController;

}  // namespace

CombatTunnelPathController::CombatTunnelPathController() : Flags(0) {}

CombatTunnelPathController::CombatTunnelPathController(Actor *apActor) : hActor(apActor->GetActorHandle()), Flags(0) {
}
