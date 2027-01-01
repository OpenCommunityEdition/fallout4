#pragma once
#include "shared/extradata/extradataobjects.h"

class Actor;
class ActorLockData;
class DoorLock;
class TESActorBase;
class TESForm;
class TESGlobal;
class TESKey;
class TESObjectCELL;
class TESObjectREFR;

class DoorLock {
public:
    DoorLock(TESObjectREFR * apDoorRef);
    DoorLock();
    ~DoorLock();
    void SetFromDoorRef(TESObjectREFR * apDoorRef);
    bool CanActorIgnoreDoorLock(const ActorLockData & apActor, bool abmovement) const;
    bool CanActorIgnoreDoorLock(Actor *, bool, bool) const;
    bool CanActorUnlockDoorLock(const ActorLockData & apActor, TESObjectREFR * apDoorRef, bool & abOutMustPick) const;
    bool CanActorUnlockDoorLock(Actor * apActor, TESObjectREFR * apDoorRef, bool & abOutMustPick) const;
    bool IsAnOwner(const ActorLockData & apActor, bool abUseFaction) const;
    bool IsAnOwner(Actor * apActor, bool abUseFaction) const;
    bool IsLocked() const;
    DoorLock & operator=(const DoorLock & aDoorLock);
private:
    REFR_LOCK LockData;  // 0x0
    TESObjectCELL * pDoorCell;  // 0x18
    TESObjectCELL * pTeleportDoorCell;  // 0x20
    TESForm * pOwnershipForm;  // 0x28
    int iOwnershipRank;  // 0x30
    TESGlobal * pOwnershipGlobal;  // 0x38
};

class ActorLockData {
public:
    ActorLockData(Actor * aData);
    ActorLockData(const ActorLockData & aData);
    ActorLockData();
    ~ActorLockData();
    ActorLockData & operator=(const ActorLockData & aData);
    bool HasKey(TESKey * apKey) const;
    TESActorBase * pActorBase;  // 0x0
    TESKey * pKey1;  // 0x8
    TESKey * pKey2;  // 0x10
    TESKey ** pOtherKeysA;  // 0x18
    unsigned char cOtherKeyCount;  // 0x20
    bool bHasLockPick;  // 0x21
    bool bIsAlarmed;  // 0x22
    bool bIsGuard;  // 0x23
};
