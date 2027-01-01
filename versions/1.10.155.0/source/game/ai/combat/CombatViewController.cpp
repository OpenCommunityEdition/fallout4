#include "game/ai/aitimer.h"
#include "game/ai/combat/combatdefs.h"
#include "game/ai/combat/combatevents.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combatviewcontroller.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"

namespace {

AutoRegisterCombatObject<CombatViewControllerStandard> registerCombatViewControllerStandard;
AutoRegisterCombatObject<CombatViewControllerGlance> registerCombatViewControllerGlance;
AutoRegisterCombatObject<CombatViewControllerPath> registerCombatViewControllerPath;

}  // namespace

void CombatViewController::Update() {
}

void CombatViewController::FinishLoadGame(BGSLoadGameBuffer *) {
}

void CombatViewControllerPath::ProcessEvent(const CombatPathStateChangeEvent &arEvent) {
    if (arEvent.QNewState() == 2)
        Flags.Set(2, false);
    else if (arEvent.QOldState() >= 1 && arEvent.QOldState() <= 4 && arEvent.QNewState() >= 5) {
        Timer.Clear();
        Flags.Set(2, true);
    }
}

void CombatViewControllerPath::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const {
    CombatViewController::SaveGame(apSaveGameBuffer);
    Timer.SaveGame(apSaveGameBuffer);
}
