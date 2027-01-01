#include "game/ai/combat/combatpath.h"

void CombatPath::RestartPath() {
    if (eState == REQUEUING)
        Queue();
    else
        Start();
}
