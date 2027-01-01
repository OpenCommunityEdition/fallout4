#include "bscore/memorymanager.h"
#include "bsmain/bspointerhandle.h"
#include "game/ai/actorpackagedata.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "shared/ai/packagedata.h"
#include "shared/ai/packagedatauseweapon.h"
#include "shared/ai/packagelocation.h"
#include "shared/ai/packagetarget.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/world/tesobjectrefr.h"

TESUseWeaponPackageData::TESUseWeaponPackageData() : bAlwaysHit(false), bDoNoDamage(false), bCrouch(true), bHoldFire(true),
    bVolleyFire(false), bRepeatFire(false), sBurstCount(1), sVolleyShotsMin(1), sVolleyShotsMax(6) {
    pAttackTarget = 0;
    pTargetLocation = 0;
    pWeapon = 0;
    fVolleyWaitMin = 1.0f;
    fVolleyWaitMax = 2.0f;
}

TESUseWeaponPackageData::TESUseWeaponPackageData(PACK_USE_WEAPON_DATA_PKW2 eDialData) {
    pAttackTarget = 0;
    pTargetLocation = 0;
    pWeapon = 0;
    bAlwaysHit = eDialData.bAlwaysHit;
    bDoNoDamage = eDialData.bDoNoDamage;
    bCrouch = eDialData.bCrouch;
    bHoldFire = eDialData.bHoldFire;
    bool bResult = eDialData.bVolleyFire;
    bVolleyFire = bResult;
    bRepeatFire = static_cast<unsigned char>(static_cast<unsigned __int64>(static_cast<unsigned int>(bResult)) & 0xFFFFFFFFFFFFFF00 | eDialData.sBurstCount <= 0);
    sBurstCount = eDialData.sBurstCount;
    sVolleyShotsMin = eDialData.sVolleyShotsMin;
    sVolleyShotsMax = eDialData.sVolleyShotsMax;
    fVolleyWaitMin = eDialData.fVolleyWaitMin;
    fVolleyWaitMax = eDialData.fVolleyWaitMax;
}

TESUseWeaponPackageData::~TESUseWeaponPackageData() {
    PackageTarget *pAttackTarget2 = pAttackTarget;
    delete pAttackTarget2;
    pAttackTarget = 0;
    delete pTargetLocation;
    pTargetLocation = 0;
}

void TESUseWeaponPackageData::Copy(TESPackageData *apCopy, TESForm *) {
    TESUseWeaponPackageData *pcopy = dynamic_cast<TESUseWeaponPackageData *>(apCopy);
    if (!pcopy)
        return;
    PackageTarget *old = pAttackTarget;
    if (old) {
        old->~PackageTarget();
        MemoryManager::Instance().Deallocate(old);
    }
    pAttackTarget = 0;
    if (pcopy->pAttackTarget) {
        pAttackTarget = new PackageTarget;
        pAttackTarget->Copy(pcopy->pAttackTarget);
    }
    pWeapon = pcopy->pWeapon;
    delete pTargetLocation;
    pTargetLocation = 0;
    if (pcopy->pTargetLocation) {
        pTargetLocation = new PackageLocation;
        pTargetLocation->Copy(pcopy->pTargetLocation, false);
    }
    bAlwaysHit = pcopy->bAlwaysHit;
    bDoNoDamage = pcopy->bDoNoDamage;
    bCrouch = pcopy->bCrouch;
    bHoldFire = pcopy->bHoldFire;
    bVolleyFire = pcopy->bVolleyFire;
    bRepeatFire = pcopy->bRepeatFire;
    sBurstCount = pcopy->sBurstCount;
    sVolleyShotsMin = pcopy->sVolleyShotsMin;
    sVolleyShotsMax = pcopy->sVolleyShotsMax;
    fVolleyWaitMin = pcopy->fVolleyWaitMin;
    fVolleyWaitMax = pcopy->fVolleyWaitMax;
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
