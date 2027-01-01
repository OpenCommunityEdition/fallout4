#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <string.h>
#include "TESForm.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSSimpleList.h"
#include <intrin.h>

// @f4 0x14030a350
// DoorLock::DoorLock   doorlock.cpp:51
namespace f4m_14030a360 {
class TESKey;
class TESObjectCELL;
class TESForm;
class TESGlobal;

struct REFR_LOCK
{
    REFR_LOCK() : cBaseLevel(0), pKey(0), cFlags(0), uiNumTries(0) {}

    unsigned char cBaseLevel;
    TESKey* pKey;
    unsigned char cFlags;
    unsigned int uiNumTries;
};

class DoorTeleportData
{
public:
    TESObjectCELL* GetTeleportCell();
};

class TESObjectREFR
{
public:
    DoorTeleportData* GetTeleport() const;
    REFR_LOCK* GetLock() const;
    TESForm* GetOwnerRawForm() const;
    int GetOwnershipRank();
    TESGlobal* GetOwnershipGlobal();

    char refState[0xB8];
    TESObjectCELL* pParentCell;
};

class DoorLock
{
public:
    DoorLock(TESObjectREFR* apDoorRef);

    REFR_LOCK LockData;
    TESObjectCELL* pDoorCell;
    TESObjectCELL* pTeleportDoorCell;
    TESForm* pOwnershipForm;
    int iOwnershipRank;
    TESGlobal* pOwnershipGlobal;
};

// src: PC_PDB_2019 0x14030a360
DoorLock::DoorLock(TESObjectREFR* apDoorRef)
{
    pDoorCell = apDoorRef->pParentCell;

    DoorTeleportData* pTeleport = apDoorRef->GetTeleport();
    if (pTeleport)
        pTeleportDoorCell = pTeleport->GetTeleportCell();
    else
        pTeleportDoorCell = 0;

    REFR_LOCK* pLock = apDoorRef->GetLock();
    if (pLock)
    {
        LockData.pKey = pLock->pKey;
        LockData.cBaseLevel = pLock->cBaseLevel;
        LockData.cFlags = pLock->cFlags;
    }
    else
    {
        memset(&LockData, 0, sizeof(LockData));
    }

    pOwnershipForm = apDoorRef->GetOwnerRawForm();
    iOwnershipRank = apDoorRef->GetOwnershipRank();
    pOwnershipGlobal = apDoorRef->GetOwnershipGlobal();
}
}   // namespace f4m_14030a360

// @f4 0x14030a4b0
// DoorLock::CanActorIgnoreDoorLock   doorlock.cpp:144
namespace f4m_14030a4c0 {
struct Actor;

struct ActorGroup {
    uint8_t unk00[0x40];
    uint16_t flags40;

    bool IsFlag5Set() const { return (flags40 >> 5) & 1; }
    bool IsFlag0Set() const { return flags40 & 1; }
    void* TESObjectCELL_GetOwner();
    bool TESObjectCELL_IsActorCellOwner(Actor* actor);
};

struct Actor {
    uint8_t unk000[0xb8];
    ActorGroup* group;
    uint8_t unk0c0[0x210];
    uint32_t flags2d0;

    bool IsFlag30Set() const { return (flags2d0 >> 30) & 1; }
};

struct PlayerCharacter : Actor {
    uint8_t unk2d8[0x164];
    uint32_t flags43c;

    bool IsFlag12Set() const { return (flags43c >> 12) & 1; }
};

struct Requirement {
    uint8_t level;
    uint8_t unk01[0xf];
    uint8_t flags10;
    uint8_t unk11[0xf];
    ActorGroup* owner;
    void* unk28;

    bool DoorLock_IsAnOwner(Actor* actor, bool checkAll);
    bool DoorLock_CanActorIgnoreDoorLock(Actor* actor, void* unused, bool allowUnflagged);
};

extern PlayerCharacter* pPlayer;
extern int DAT_1436d2c60;

bool Actor_IsAlarmed(Actor* actor);

bool Requirement::DoorLock_CanActorIgnoreDoorLock(Actor* actor, void* unused, bool allowUnflagged)
{
    bool result = false;
    if (actor) {
        if ((flags10 & 1) == 0 && allowUnflagged)
            result = true;
        else if (actor != pPlayer && DoorLock_IsAnOwner(actor, true))
            result = true;
        else if (actor->IsFlag30Set() && Actor_IsAlarmed(actor) && level < DAT_1436d2c60)
            result = true;
        else {
            if (actor != pPlayer) {
                if ((owner == 0 && DoorLock_IsAnOwner(actor, true)) ||
                    ((unk28 == 0 || owner != 0) && actor->group && actor->group->TESObjectCELL_GetOwner() &&
                     actor->group->TESObjectCELL_IsActorCellOwner(actor))) {
                    if (!owner || !owner->TESObjectCELL_GetOwner() || owner->TESObjectCELL_IsActorCellOwner(actor))
                        result = true;
                    return result;
                }
            }
            if (actor == pPlayer && pPlayer->IsFlag12Set()) {
                if (owner && level != 100 && (!owner->IsFlag0Set() || owner->IsFlag5Set()))
                    result = true;
            }
        }
    }
    return result;
}
}   // namespace f4m_14030a4c0

// @f4 0x14030aae0
// DoorLock::CanActorUnlockDoorLock   doorlock.cpp:348
namespace f4m_14030aaf0 {
// DoorLock_CanActorUnlockDoorLock - DoorLock::CanActorUnlockDoorLock
// src: PC_PDB_2019 0x14030aaf0

// src: PDB 1.10.155
struct TESKey;
struct TESForm;
struct TESObjectCELL;
struct TESGlobal;
struct TESActorBase;
struct TESObjectREFR;

// src: PDB 1.10.155
struct REFR_LOCK {
    unsigned __int8 cBaseLevel;
    TESKey *pKey;
    char cFlags;
    unsigned int uiNumTries;
};

// src: PDB 1.10.155
struct ActorLockData {
    TESActorBase *pActorBase;
    TESKey *pKey1;
    TESKey *pKey2;
    TESKey **pOtherKeysA;
    unsigned __int8 cOtherKeyCount;
    bool bHasLockPick;
    bool bIsAlarmed;
    bool bIsGuard;
};

// src: PDB 1.10.155
struct DoorLock {
    REFR_LOCK LockData;
    TESObjectCELL *pDoorCell;
    TESObjectCELL *pTeleportDoorCell;
    TESForm *pOwnershipForm;
    int iOwnershipRank;
    TESGlobal *pOwnershipGlobal;

    bool CanActorUnlockDoorLock(const ActorLockData &arActorLockData, TESObjectREFR *apDoorRef, bool &abOutMustPick) const;
};

// DoorLock::CanActorIgnoreDoorLock  // src: PC_PDB_2019
bool DoorLock_CanActorIgnoreDoorLock_2(const DoorLock *this_, const ActorLockData *arActorLockData, bool aFlag);

// REFR_LOCK::GetLockLevel  // src: PDB 1.10.155
int REFR_LOCK_GetLockLevel(const REFR_LOCK *arLock, TESObjectREFR *apDoorRef);

bool DoorLock::CanActorUnlockDoorLock(const ActorLockData &arActorLockData, TESObjectREFR *apDoorRef, bool &abOutMustPick) const
{
    abOutMustPick = false;

    if (DoorLock_CanActorIgnoreDoorLock_2(this, &arActorLockData, false) || (LockData.cFlags & 1) == 0)
        return true;

    TESKey *pKey = LockData.pKey;
    if (pKey != nullptr)
    {
        if (pKey == arActorLockData.pKey1 || pKey == arActorLockData.pKey2)
            return true;

        TESKey **pOtherKeysA = arActorLockData.pOtherKeysA;
        char bFound = 0;
        if (pOtherKeysA != nullptr)
        {
            unsigned int count = arActorLockData.cOtherKeyCount;
            unsigned int i = 0;
            if (count != 0)
            {
                do
                {
                    if (pOtherKeysA[i] == pKey)
                    {
                        bFound = 1;
                        i = count;
                    }
                    i = i + 1;
                } while (i < count);

                if (bFound != 0)
                    return true;
            }
        }
    }

    if (REFR_LOCK_GetLockLevel(&LockData, apDoorRef) != 4 && arActorLockData.bHasLockPick)
    {
        abOutMustPick = true;
        return true;
    }

    return false;
}
}   // namespace f4m_14030aaf0

// @f4 0x14030afb0
// ActorLockData::~ActorLockData   doorlock.cpp:467
namespace f4m_14030afc0 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_14030afc0 {
    uint8_t unk00[0x18];
    void* ptr18;
};

extern "C" void ActorLockData_dtor(Cls_14030afc0* self)
{
    void* p = self->ptr18;
    if (DAT_1438cce00 != 2U) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, p, false);
    self->ptr18 = nullptr;
}
}   // namespace f4m_14030afc0

// @f4 0x14030b010
// ActorLockData::operator=   doorlock.cpp:473
namespace f4m_14030b020 {
// The engine heap.  src: PC_PDB_2019 (MemoryManager)
class MemoryManager {
public:
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0efd0
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* memory, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::Instance()
{
    if (DAT_1438cce00 != 2) {
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// One 8-byte entry of the lock data array.
struct ActorLockEntry_14030b020 {
    static void* operator new[](size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete[](void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    uint32_t unk00;
    uint32_t unk04;
};

// src: PC_PDB_2019 (ActorLockData)
class ActorLockData {
public:
    ActorLockData& operator=(const ActorLockData& other);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    ActorLockEntry_14030b020* entries;
    uint8_t entryCount;
    uint8_t unk21;
    uint8_t unk22;
    uint8_t unk23;
};

// Copies the header fields, reallocates the entry block when the counts differ, then copies the entries.
// src: PC_PDB_2019 0x14030b020
ActorLockData& ActorLockData::operator=(const ActorLockData& other)
{
    unk00 = other.unk00;
    unk08 = other.unk08;
    unk10 = other.unk10;
    if (entryCount != other.entryCount) {
        delete[] entries;
        if (entryCount) {
            entries = new ActorLockEntry_14030b020[entryCount];
        } else {
            entries = 0;
        }
    }
    if (entryCount) {
        memcpy_s(entries, entryCount * 4, other.entries, entryCount * 4);
    }
    unk21 = other.unk21;
    unk22 = other.unk22;
    unk23 = other.unk23;
    return *this;
}
}   // namespace f4m_14030b020
