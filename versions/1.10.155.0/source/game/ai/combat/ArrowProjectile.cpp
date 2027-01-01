#include "game/ai/combat/arrowprojectile.h"
#include "game/ai/combat/projectile.h"
#include "game/misc/bgscreatedobjectmanager.h"
#include "game/savegame/bgssaveloadgame.h"
#include "shared/formulas/combatformulas.h"
#include "shared/magic/alchemyitem.h"

extern BGSSaveLoadGame *pSaveLoadGame;

ArrowProjectile::~ArrowProjectile() {
    if (pPoison && pPoison->IsCreated() && (!pSaveLoadGame || !pSaveLoadGame->GetSaveGameLoading()))
        BGSCreatedObjectManager::QInstance().DecrementRef(pPoison);
}

bool ArrowProjectile::ShouldReorient() const {
    return true;
}

float ArrowProjectile::GetPowerSpeedMult() const {
    return CombatFormulas::GetArrowPowerSpeedMult(Projectile::GetPowerSpeedMult());
}

bool ArrowProjectile::GetStopMainSoundAfterImpact() const {
    return true;
}
