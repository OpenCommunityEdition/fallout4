#include "game/ai/aitimer.h"
#include "game/ai/combat/combatdefs.h"
#include "game/ai/combat/combatevents.h"
#include "game/ai/combat/combatviewcontroller.h"

void CombatViewControllerPath::ProcessEvent(const CombatPathStateChangeEvent &arEvent) {
    if (arEvent.QNewState() == 2)
        Flags.Set(2, false);
    else if (arEvent.QOldState() >= 1 && arEvent.QOldState() <= 4 && arEvent.QNewState() >= 5) {
        Timer.Clear();
        Flags.Set(2, true);
    }
}
