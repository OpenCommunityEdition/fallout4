#include "game/ai/combat/flameprojectile.h"
#include "game/ai/combat/projectile.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"

bool FlameProjectile::IsFlameProjectile() const {
    return true;
}

void FlameProjectile::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    Projectile::LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadDataEndian(&fExpirationTimer, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&fConeAngle, 4, 4);
}

void FlameProjectile::InitLoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    Projectile::InitLoadGame(apLoadGameBuffer);
}

void FlameProjectile::FinishLoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    Projectile::FinishLoadGame(apLoadGameBuffer);
}

void FlameProjectile::Revert(BGSLoadFormBuffer *apLoadGameBuffer) {
    Projectile::Revert(apLoadGameBuffer);
    fExpirationTimer = 0.0f;
    fConeAngle = 0.0f;
}
