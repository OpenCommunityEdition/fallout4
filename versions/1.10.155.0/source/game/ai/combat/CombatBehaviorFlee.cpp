#include "game/ai/combat/combatbehaviorcontext.h"
#include "game/ai/combat/combatbehaviorcontroller.h"
#include "game/ai/combat/combatbehaviorflee.h"
#include "game/ai/combat/combatbehaviorthread.h"
#include "game/ai/combat/combatblackboard.h"
#include "game/ai/combat/combatcontroller.h"
#include "game/ai/combat/combatpath.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"

void CombatBehaviorContextFlee::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextFlee, CombatBehaviorContextBase> >::SaveGame(apSaveGameBuffer);
}

void CombatBehaviorContextFlee::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextFlee, CombatBehaviorContextBase> >::LoadGame(apLoadGameBuffer);
}

void CombatBehaviorFleeToCover::Exit() {
    if (spPath && CombatBehaviorController::QCurrentThread()->QStatus() == CombatBehaviorThread::FAILED)
        spPath->Fail();
}

void CombatBehaviorHide::Exit() {
    CombatBehaviorController::QCurrentThread()->QController()->QCombatController()->ClearStance();
}
