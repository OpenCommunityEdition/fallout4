#include "bscore/bsscraparray.h"
#include "shared/extradata/extradataobjects.h"
#include "shared/tesforms/objects/doorlock.h"
#include "shared/tesforms/objects/doorlock.local.h"
#include "shared/tesforms/objects/teskey.h"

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

bool DoorLock::IsLocked() const {
    return (LockData.cFlags & 1) != 0;
}

ActorLockData::ActorLockData() : pActorBase(0), pKey1(0), pKey2(0), pOtherKeysA(0), cOtherKeyCount(0), bHasLockPick(false),
                             bIsAlarmed(false), bIsGuard(false) {}

const BSScrapArray<TESKey *> &GatherKeysFunctor::QKeyData() const {
    return AllKeysA;
}
