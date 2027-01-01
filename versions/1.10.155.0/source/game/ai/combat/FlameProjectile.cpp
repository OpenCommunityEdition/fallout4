#include "bshavok/bhknpcollisionobject.h"
#include "bsmain/queuedfiles.h"
#include "game/ai/combat/flameprojectile.h"
#include "game/ai/combat/projectile.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nilight.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "shared/ai/actorcause.h"
#include "shared/extradata/extradatalist.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/world/tesobjectrefr.h"

FlameProjectile::FlameProjectile() {
    SetFormType(PFLA_ID);
    fExpirationTimer = 0.0f;
    fConeAngle = 0.0f;
}

bool FlameProjectile::IsFlameProjectile() const {
    return true;
}

void FlameProjectile::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) {
    Projectile::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveData(&fExpirationTimer, sizeof(fExpirationTimer), 0);
    apSaveGameBuffer->SaveData(&fConeAngle, sizeof(fConeAngle), 0);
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
