#include <string.h>
#include "bscore/bsscraparray.h"
#include "bscore/win32/bsmemoryutility_win32.inl"
#include "game/ai/actor.h"
#include "shared/extradata/extradataobjects.h"
#include "shared/extradata/teleportdata.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/misc/bgsinventorylist.h"
#include "shared/tesforms/gameplay/bgsdefaultobjectmanager.h"
#include "shared/tesforms/objects/doorlock.h"
#include "shared/tesforms/objects/doorlock.local.h"
#include "shared/tesforms/objects/teskey.h"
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

DoorLock &DoorLock::operator=(const DoorLock &aDoorLock) {
    pDoorCell = aDoorLock.pDoorCell;
    pTeleportDoorCell = aDoorLock.pTeleportDoorCell;
    pOwnershipForm = aDoorLock.pOwnershipForm;
    iOwnershipRank = aDoorLock.iOwnershipRank;
    pOwnershipGlobal = aDoorLock.pOwnershipGlobal;
    LockData = aDoorLock.LockData;
    return *this;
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

ActorLockData::ActorLockData(Actor *apActor)
    : pActorBase(apActor->GetActorBase()),
      pKey1(nullptr),
      pKey2(nullptr),
      pOtherKeysA(nullptr),
      cOtherKeyCount(0),
      bHasLockPick(false),
      bIsAlarmed(apActor->IsAlarmed()),
      bIsGuard(apActor->IsActoraGuard()) {
    GatherKeysFunctor gatherKeys;
    apActor->ForEachInventoryItem(gatherKeys);
    const BSScrapArray<TESKey *> &keysA = gatherKeys.QKeyData();
    switch (keysA.QSize()) {
    case 0:
        break;
    default:
        cOtherKeyCount = static_cast<unsigned char>(keysA.QSize() - 2);
        pOtherKeysA = new TESKey *[cOtherKeyCount];
        memcpy_s(pOtherKeysA, cOtherKeyCount * sizeof(TESKey *), &keysA[2], cOtherKeyCount * sizeof(TESKey *));
    case 2:
        pKey2 = keysA[1];
    case 1:
        pKey1 = keysA[0];
        break;
    }
}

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

bool ActorLockData::HasKey(TESKey *apKey) const {
    bool bretval = apKey == pKey1 || apKey == pKey2;
    if (!bretval && pOtherKeysA) {
        for (unsigned int i = 0; i < cOtherKeyCount; ++i) {
            if (pOtherKeysA[i] == apKey) {
                bretval = true;
                i = cOtherKeyCount;
            }
        }
    }
    return bretval;
}

GatherKeysFunctor::GatherKeysFunctor()
    : AllKeysA(2), bHasLockpick(false) {
    pLockpick = BGSDefaultObjectManager::GetDefaultObject(DO_LOCKPICK);
}

BSContainer::ForEachResult GatherKeysFunctor::operator()(const BGSInventoryItem &arItem) {
    TESBoundObject *pobject = arItem.QObject();
    if (pobject) {
        if (pobject == pLockpick)
            bHasLockpick = true;
        else if (pobject->GetFormType() == KEYM_ID)
            AllKeysA.Add(static_cast<TESKey *>(pobject));
    }
    return BSContainer::Continue;
}

const BSScrapArray<TESKey *> &GatherKeysFunctor::QKeyData() const {
    return AllKeysA;
}
