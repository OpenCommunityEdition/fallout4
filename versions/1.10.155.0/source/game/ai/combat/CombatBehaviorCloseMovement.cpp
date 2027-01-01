#include "game/ai/combat/combatbehaviorclosemovement.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combattargetmap.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"

void CombatBehaviorContextCloseMovement::SetTargetLocation(CombatTargetLocation *apTargetLocation) {
    spTargetLocation = apTargetLocation;
}

void CombatBehaviorCircleDistant::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer, spPath);
}
