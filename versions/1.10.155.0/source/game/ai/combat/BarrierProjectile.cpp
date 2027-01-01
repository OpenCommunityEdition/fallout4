#include "bsmain/setting.h"
#include "game/ai/combat/barrierprojectile.h"
#include "game/ai/combat/projectile.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "shared/misc/xgamesetting.h"

extern SettingT<GameSettingCollection> fMagicBarrierSpacing;

bool BarrierProjectile::IsBarrierProjectile() const {
    return true;
}

bool BarrierProjectile::GetKillOnCollision() const {
    return false;
}

void BarrierProjectile::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    Projectile::LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadDataEndian(&fWidth, 4, 4);
}

void BarrierProjectile::InitLoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    Projectile::InitLoadGame(apLoadGameBuffer);
}

void BarrierProjectile::FinishLoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    Projectile::FinishLoadGame(apLoadGameBuffer);
}

void BarrierProjectile::Revert(BGSLoadFormBuffer *apLoadGameBuffer) {
    Projectile::Revert(apLoadGameBuffer);
    fWidth = 0.0f;
}

float BarrierProjectile::GetXOffsetForPillar(unsigned int auiPillar) const {
    return static_cast<float>((auiPillar & 1) != 0 ? -1 : 1) * fMagicBarrierSpacing.Float() * static_cast<float>(auiPillar + 1 >> 1);
}
