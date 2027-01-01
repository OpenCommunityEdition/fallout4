#include <string.h>
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/win32/bsmemoryutility_win32.inl"
#include "shared/extradata/extradataobjects.h"
#include "shared/extradata/teleportdata.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/tesforms/objects/doorlock.h"
#include "shared/tesforms/objects/doorlock.local.h"
#include "shared/tesforms/objects/teskey.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/world/tesobjectrefr.h"

DoorLock::DoorLock() {
    LockData.cBaseLevel = 0;
    LockData.pKey = 0;
    LockData.cFlags = 0;
    LockData.uiNumTries = 0;
    pDoorCell = 0;
    pTeleportDoorCell = 0;
    pOwnershipForm = 0;
    pOwnershipGlobal = 0;
    iOwnershipRank = -1;
}

void DoorLock::SetFromDoorRef(TESObjectREFR *apDoorRef) {
    pDoorCell = apDoorRef->GetParentCell();
    DoorTeleportData *ptel = apDoorRef->GetTeleport();
    if (ptel)
        pTeleportDoorCell = ptel->GetTeleportCell();
    else
        pTeleportDoorCell = 0;
    REFR_LOCK *pDoorLock = apDoorRef->GetLock();
    if (pDoorLock) {
        LockData.pKey = pDoorLock->pKey;
        LockData.cBaseLevel = pDoorLock->cBaseLevel;
        LockData.cFlags = pDoorLock->cFlags;
    } else {
        BSmemset(this, 0, 24);
    }
    pOwnershipForm = apDoorRef->GetOwnerRawForm();
    iOwnershipRank = apDoorRef->GetOwnershipRank();
    pOwnershipGlobal = apDoorRef->GetOwnershipGlobal();
}

bool DoorLock::IsLocked() const {
    return (LockData.cFlags & 1) != 0;
}

ActorLockData::ActorLockData() : pActorBase(0), pKey1(0), pKey2(0), pOtherKeysA(0), cOtherKeyCount(0), bHasLockPick(false),
                             bIsAlarmed(false), bIsGuard(false) {}

ActorLockData::ActorLockData(const ActorLockData &aData) : pActorBase(aData.pActorBase), pKey1(aData.pKey1), pKey2(aData.pKey2),
    cOtherKeyCount(aData.cOtherKeyCount) {
    if (cOtherKeyCount) {
        pOtherKeysA = reinterpret_cast<TESKey **>(new unsigned __int64[cOtherKeyCount]);
        BSmemcpy(pOtherKeysA, cOtherKeyCount * 4, aData.pOtherKeysA, cOtherKeyCount * 4);
    } else {
        pOtherKeysA = 0;
    }
    bHasLockPick = aData.bHasLockPick;
    bIsAlarmed = aData.bIsAlarmed;
    bIsGuard = aData.bIsGuard;
}

BSContainer::ForEachResult GatherKeysFunctor::operator()(const BGSInventoryItem &arItem) {
    if (arItem.QObject()) {
        if (arItem.QObject() == pLockpick)
            bHasLockpick = true;
        else if (arItem.QObject()->GetFormTypeAsChar() == 47)
            AllKeysA.Add(static_cast<TESKey *>(arItem.QObject()));
    }
    return BSContainer::Continue;
}

const BSScrapArray<TESKey *> &GatherKeysFunctor::QKeyData() const {
    return AllKeysA;
}
