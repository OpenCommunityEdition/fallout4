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
    DoorLock(TESObjectREFR *apDoorRef);
    DoorLock();
    ~DoorLock() {}
    void SetFromDoorRef(TESObjectREFR *apDoorRef);
    bool CanActorIgnoreDoorLock(const ActorLockData &apActor, bool abmovement) const;
    bool CanActorIgnoreDoorLock(Actor *, bool, bool) const;
    bool CanActorUnlockDoorLock(const ActorLockData &apActor, TESObjectREFR *apDoorRef, bool &abOutMustPick) const;
    bool CanActorUnlockDoorLock(Actor *apActor, TESObjectREFR *apDoorRef, bool &abOutMustPick) const;
    bool IsAnOwner(const ActorLockData &apActor, bool abUseFaction) const;
    bool IsAnOwner(Actor *apActor, bool abUseFaction) const;
    bool IsLocked() const;
    DoorLock &operator=(const DoorLock &aDoorLock);
private:
    REFR_LOCK LockData;
    TESObjectCELL *pDoorCell;
    TESObjectCELL *pTeleportDoorCell;
    TESForm *pOwnershipForm;
    int iOwnershipRank;
    TESGlobal *pOwnershipGlobal;
};

class ActorLockData {
public:
    ActorLockData(Actor *aData);
    ActorLockData(const ActorLockData &aData);
    ActorLockData();
    ~ActorLockData();
    ActorLockData &operator=(const ActorLockData &aData);
    bool HasKey(TESKey *apKey) const;
    TESActorBase *pActorBase;
    TESKey *pKey1;
    TESKey *pKey2;
    TESKey **pOtherKeysA;
    unsigned char cOtherKeyCount;
    bool bHasLockPick;
    bool bIsAlarmed;
    bool bIsGuard;
};
