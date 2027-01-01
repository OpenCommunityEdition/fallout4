#include "bscore/bstarray.h"
#include "bshavok/bhknpcollisionobject.h"
#include "bsmain/queuedfiles.h"
#include "bsmain/setting.h"
#include "game/ai/combat/barrierprojectile.h"
#include "game/ai/combat/projectile.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nilight.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "shared/ai/actorcause.h"
#include "shared/extradata/extradatalist.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern SettingT<GameSettingCollection> fMagicUnitsPerFoot;
extern SettingT<GameSettingCollection> fMagicBarrierSpacing;

BarrierProjectile::BarrierProjectile() : fWidth(0.0f) {
    SetFormType(PBAR_ID);
}

BarrierProjectile::BarrierProjectile(const ProjectileLaunchData &arLaunchData, int aiArea) : Projectile(arLaunchData),
    fWidth(aiArea * fMagicUnitsPerFoot.uValue.f) {
    SetFormType(PBAR_ID);
    SetAngleOnReferenceX(0.0f);
}

BarrierProjectile::~BarrierProjectile() {
    while (CollisionDataA.QSize())
        OnLeaveBarrier(0);
    TESObjectREFR::Predestroy();
}

bool BarrierProjectile::IsBarrierProjectile() const {
    return true;
}

bool BarrierProjectile::GetKillOnCollision() const {
    return false;
}

void BarrierProjectile::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) {
    Projectile::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveData(&fWidth, sizeof(fWidth), 0);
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
