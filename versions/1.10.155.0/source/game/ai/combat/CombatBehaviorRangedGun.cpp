#include "game/ai/combat/combatbehaviorrangedgun.h"

bool CombatBehaviorContextGun::IsSuppressing() const {
    return pCurrentAimController != spAimController;
}

void CombatBehaviorGunFire::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    WaitTimer.SaveGame(apSaveGameBuffer);
}

void CombatBehaviorGunFire::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    WaitTimer.LoadGame(apLoadGameBuffer);
}
