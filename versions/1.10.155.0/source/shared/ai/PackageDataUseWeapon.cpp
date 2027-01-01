#include "bscore/memorymanager.h"
#include "bsmain/bspointerhandle.h"
#include "game/ai/actorpackagedata.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "shared/ai/packagedatauseweapon.h"
#include "shared/ai/packagelocation.h"
#include "shared/ai/packagetarget.h"
#include "shared/tesforms/world/tesobjectrefr.h"

TESUseWeaponPackageData::TESUseWeaponPackageData() : bAlwaysHit(false), bDoNoDamage(false), bCrouch(true), bHoldFire(true),
    bVolleyFire(false), bRepeatFire(false), sBurstCount(1), sVolleyShotsMin(1), sVolleyShotsMax(6) {
    pAttackTarget = 0;
    pTargetLocation = 0;
    pWeapon = 0;
    fVolleyWaitMin = 1.0f;
    fVolleyWaitMax = 2.0f;
}

TESUseWeaponPackageData::~TESUseWeaponPackageData() {
    PackageTarget *pAttackTarget2 = pAttackTarget;
    delete pAttackTarget2;
    pAttackTarget = 0;
    delete pTargetLocation;
    pTargetLocation = 0;
}

void TESUseWeaponPackageData::SetAttackTarget(PackageTarget *apTarg) {
    if (apTarg) {
        if (!pAttackTarget)
            pAttackTarget = new PackageTarget;
        pAttackTarget->Copy(apTarg);
    } else {
        PackageTarget *pAttackTarget2 = pAttackTarget;
        delete pAttackTarget2;
        pAttackTarget = 0;
    }
}

UseWeaponActorPackageData::UseWeaponActorPackageData() : hAttackTarget(BSUntypedPointerHandle<21, 5>::hNull) {}

UseWeaponActorPackageData::~UseWeaponActorPackageData() {
}

void UseWeaponActorPackageData::HandleDeletedReference(TESObjectREFR *pDeletedObj) {
}

void UseWeaponActorPackageData::SaveGame(BGSSaveFormBuffer *) {
}

void UseWeaponActorPackageData::LoadGame(ActorPackageLoadFormBuffer *apActorPackageLoadFormBuffer) {
    hAttackTarget = BSUntypedPointerHandle<21, 5>::hNull;
}

void UseWeaponActorPackageData::InitLoadGame(ActorPackageLoadFormBuffer *apActorPackageLoadFormBuffer) {
    hAttackTarget = BSUntypedPointerHandle<21, 5>::hNull;
}
