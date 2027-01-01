#include "game/ai/combat/combatbehaviorusecover.h"

void CombatBehaviorChangeCoverDirection::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    WaitTimer.SaveGame(apSaveGameBuffer);
}

void CombatBehaviorChangeCoverDirection::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    WaitTimer.LoadGame(apLoadGameBuffer);
}
