#include "game/ai/actor.h"
#include "game/ai/combat/grenadeprojectile.h"
#include "game/ai/combat/projectile.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/misc/bgsdecalmanager.h"
#include "shared/tesforms/world/tesobjectrefr.h"

bool GrenadeProjectile::IsGrenadeProjectile() const {
    return true;
}

bool GrenadeProjectile::TargetsWholeBody() const {
    return true;
}

void GrenadeProjectile::OnKill() {
    if (pDecalGroup)
        pDecalGroup->RemoveAllDecals();
    Set3D(0, true);
}

void GrenadeProjectile::KillDecalGroup() {
    if (pDecalGroup)
        pDecalGroup->RemoveAllDecals();
}

bool GrenadeProjectile::TurnOff(Actor *apActionActor, bool abSilent) {
    bool bTurnOff = Projectile::TurnOff(apActionActor, abSilent);
    Process3D();
    return bTurnOff;
}

void GrenadeProjectile::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) {
    Projectile::SaveGame(apSaveGameBuffer);
    pDecalGroup->SaveDecalGroup(apSaveGameBuffer);
}

void GrenadeProjectile::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    Projectile::LoadGame(apLoadGameBuffer);
    pDecalGroup->LoadDecalGroup(apLoadGameBuffer);
}

void GrenadeProjectile::InitLoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    Projectile::InitLoadGame(apLoadGameBuffer);
}

void GrenadeProjectile::Revert(BGSLoadFormBuffer *apLoadGameBuffer) {
    Projectile::Revert(apLoadGameBuffer);
    bCollisionGroupReset = false;
}

bool GrenadeProjectile::IsPermanent() {
    return IsMine() || Projectile::IsPermanent();
}

BGSDecalGroup *GrenadeProjectile::GetDecalGroup() const {
    return pDecalGroup;
}

void GrenadeProjectile::GetLinearVelocity(NiPoint3 &arVelocity) const {
    TESObjectREFR::GetLinearVelocity(arVelocity);
}
