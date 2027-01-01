#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <string.h>
#include "TESForm.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSSimpleList.h"
#include <intrin.h>

// @f4 0x14030a210
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_14030a220 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_14030a220

// @f4 0x14030a230
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_14030a240 {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool lambda_3763db3e_op_call(void **item);
};

bool HolderStub::lambda_3763db3e_op_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_14030a240

// @f4 0x14030a270
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_14030a280 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_14030a280

// @f4 0x14030a280
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14030a290 {
extern void* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3917b636_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14030a290

// @f4 0x14030a2d0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14030a2e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14030a2e0

// @f4 0x14030a320
// DoorLock::DoorLock   doorlock.cpp:40
namespace f4m_14030a330 {
struct Object
{
	volatile unsigned char u0;
	char pad01[0x7];
	volatile unsigned __int64 u8;
	volatile unsigned char u10;
	char pad11[0x3];
	volatile unsigned int u14;
	volatile unsigned __int64 u18;
	volatile unsigned __int64 u20;
	volatile unsigned __int64 u28;
	volatile unsigned int u30;
	char pad34[0x4];
	volatile unsigned __int64 u38;
};


Object* DoorLock_ctor(Object* apThis)
{
	apThis->u0 = 0;
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->u14 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u28 = 0;
	apThis->u38 = 0;
	apThis->u30 = 0xffffffff;
	return apThis;
}
}   // namespace f4m_14030a330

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

// @f4 0x14030a410
// DoorLock::SetFromDoorRef   doorlock.cpp:105
namespace f4m_14030a420 {
struct Info_14030a420
{
    union { uint8_t b; uint64_t w; } kind;      // 0x00
    uint64_t value;                             // 0x08
    union { uint8_t b; uint64_t w; } flag;      // 0x10
};

struct Source_14030a420
{
    char pad00[0xb8];
    uint64_t field_b8;
};

void* TESObjectREFR_GetTeleport(Source_14030a420* src);
uint64_t DoorTeleportData_GetTeleportCell(void* p);
Info_14030a420* TESObjectREFR_GetLock(Source_14030a420* src);
uint64_t TESObjectREFR_GetOwnerRawForm(Source_14030a420* src);
uint32_t TESObjectREFR_GetOwnershipRank(Source_14030a420* src);
uint64_t TESObjectREFR_GetOwnershipGlobal(Source_14030a420* src);

struct Target_14030a420
{
    Info_14030a420 info;        // 0x00
    uint64_t f18;               // 0x18
    uint64_t f20;               // 0x20
    uint64_t f28;               // 0x28
    uint32_t f30;               // 0x30
    uint32_t pad34;
    uint64_t f38;               // 0x38

    void DoorLock_SetFromDoorRef(Source_14030a420* src);
};

void Target_14030a420::DoorLock_SetFromDoorRef(Source_14030a420* src)
{
    f18 = src->field_b8;
    void* p = TESObjectREFR_GetTeleport(src);
    if (p)
        f20 = DoorTeleportData_GetTeleportCell(p);
    else
        f20 = 0;
    Info_14030a420* q = TESObjectREFR_GetLock(src);
    if (q) {
        info.value = q->value;
        info.kind.b = q->kind.b;
        info.flag.b = q->flag.b;
    } else {
        memset(&info, 0, sizeof(info));
    }
    f28 = TESObjectREFR_GetOwnerRawForm(src);
    f30 = TESObjectREFR_GetOwnershipRank(src);
    f38 = TESObjectREFR_GetOwnershipGlobal(src);
}
}   // namespace f4m_14030a420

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

// @f4 0x14030acb0
// ActorLockData::ActorLockData   doorlock.cpp:437
namespace f4m_14030acc0 {
// src: REASONED initializes the selected object fields to their observed default values.
uint8_t* InitializeFields0And8And10And18And20(uint8_t* fields) {
    *reinterpret_cast<uint64_t*>(fields + 0) = 0;
    *reinterpret_cast<uint64_t*>(fields + 8) = 0;
    *reinterpret_cast<uint64_t*>(fields + 16) = 0;
    *reinterpret_cast<uint64_t*>(fields + 24) = 0;
    *reinterpret_cast<uint32_t*>(fields + 32) = 0;
    return fields;
}
}   // namespace f4m_14030acc0

// @f4 0x14030acd0
// ActorLockData::ActorLockData   doorlock.cpp:449
namespace f4m_14030ace0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// Array allocations of the game go through its memory manager.
void* operator new[](size_t size)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

// Description with a small table of values copied by value.
struct ValueTableData
{
    uint64_t header;
    uint64_t source;
    uint64_t target;
    uint64_t* values;
    uint8_t valueCount;
    uint8_t mode;
    uint8_t priority;
    uint8_t flags;

    ValueTableData* ActorLockData_ctor(const ValueTableData& other);
};

// Copies other into this object, giving it its own copy of the value table.
ValueTableData* ValueTableData::ActorLockData_ctor(const ValueTableData& other)
{
    header = other.header;
    source = other.source;
    target = other.target;
    valueCount = other.valueCount;
    if (valueCount)
    {
        values = new uint64_t[valueCount];
        // Only four bytes per entry are copied.
        memcpy_s(values, valueCount * 4, other.values, valueCount * 4);
    }
    else
    {
        values = 0;
    }
    mode = other.mode;
    priority = other.priority;
    flags = other.flags;
    return this;
}
}   // namespace f4m_14030ace0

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

// @f4 0x14030b190
// <lambda_14e3f42437e4787402942418bcaaf437>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14030b1a0 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_14e3f424_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14030b1a0

// @f4 0x14030b210
// <lambda_54bd2da8ab40cac7425783a9a10aa780>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14030b220 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_54bd2da8_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14030b220

// @f4 0x14030b2c0
// <lambda_05e82cbbbea0c8f3ddadcd18d811fb68>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14030b2d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_05e82cbb_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14030b2d0

// @f4 0x14030b310
// <lambda_05e82cbbbea0c8f3ddadcd18d811fb68>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14030b320 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_05e82cbb(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14030b320

// @f4 0x14030b390
// <lambda_12bbc860d0216c864343df4cfba8440c>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14030b3a0 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_12bbc860_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14030b3a0

// @f4 0x14030b3b0
// <lambda_12bbc860d0216c864343df4cfba8440c>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14030b3c0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_12bbc860(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14030b3c0

// @f4 0x14030b480
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<GatherKeysFunctor>   bstarray.h:688
namespace f4m_14030b490 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// src: RTTI (TESBoundObject)
class TESBoundObject : public TESForm {
};

// An object and its stacks.  src: PC_PDB_2019 (BGSInventoryItem)
class BGSInventoryItem {
public:
    TESBoundObject* pObject;
    void* pStackData;
};

// The result of one visit.  src: PC_PDB_2019 BSContainer::ForEachResult
enum Unknown14030b490Result {
    kStop = 0,
    kContinue = 1,
};

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown14030b490Allocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown14030b490Functor {
    const void* const* vtable;
    Unknown14030b490Allocator* allocator;
};

// Gathers the keys of an inventory, and whether the lock's own key is among them.  src: PC_PDB_2019 GatherKeysFunctor
struct Unknown14030b490Gather {
    Unknown14030b490Result operator()(BGSInventoryItem& item)
    {
        TESBoundObject* object = item.pObject;
        if (object) {
            if (object == key) {
                hasKey = true;
            } else if (object->cFormType == 0x2f) {
                Unknown14030b490Functor functor;
                functor.vtable = DAT_142c49db8;
                functor.allocator = &allocator;
                uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(TESBoundObject*));
                functor.vtable = DAT_142c496c8;
                TESBoundObject** slot = static_cast<TESBoundObject**>(allocator.data) + index;
                if (slot) {
                    *slot = object;
                }
            }
        }
        return kContinue;
    }

    Unknown14030b490Allocator allocator;
    BSTArrayBase base;
    TESForm* key;
    bool hasKey;
};
// A position in the array.
class Unknown14030b490Iterator {
public:
    explicit Unknown14030b490Iterator(BGSInventoryItem* item) : item(item) {}
    BGSInventoryItem*& Get() { return item; }
    BGSInventoryItem& operator*() const { return *item; }
    Unknown14030b490Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown14030b490Iterator& other) const { return item != other.item; }

    BGSInventoryItem* item;
};

// A BSTArray<BGSInventoryItem> on the heap allocator.
class Unknown14030b490Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown14030b490Iterator begin()
    {
        BGSInventoryItem* first = nullptr;
        if (size) {
            first = static_cast<BGSInventoryItem*>(data);
        }
        return Unknown14030b490Iterator(first);
    }
    Unknown14030b490Iterator end()
    {
        BGSInventoryItem* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<BGSInventoryItem*>(data) + size;
        }
        return Unknown14030b490Iterator(last);
    }

    // Visits every item until the functor stops.  src: PC_PDB_2019 0x14030b490 (BSTArray::ForEach)
    Unknown14030b490Result BSTArray_ForEach(Unknown14030b490Gather& functor);
};

Unknown14030b490Result Unknown14030b490Array::BSTArray_ForEach(Unknown14030b490Gather& functor)
{
    Unknown14030b490Result result = kContinue;
    for (auto& item : *this) {
        result = functor(item);
        if (result != kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_14030b490

// @f4 0x14030b540
// BGSInventoryList::ForEach<GatherKeysFunctor>   bgsinventorylist.h:147
namespace f4m_14030b550 {
struct BSReadWriteLock_14030b550
{
    void BSReadWriteLock_LockForRead() throw(); // locks for reading
    void BSReadWriteLock_UnlockRead() throw(); // unlocks for reading

    uint64_t unk00;
};

// Holds a read lock for a scope.
struct ReadLocker_14030b550
{
    ReadLocker_14030b550(BSReadWriteLock_14030b550* lock) : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~ReadLocker_14030b550()
    {
        if (lock)
        {
            lock->BSReadWriteLock_UnlockRead();
        }
    }

    BSReadWriteLock_14030b550* lock;
};

struct Table_14030b550
{
    void BSTArray_ForEach(void* argument) throw(); // the unlocked operation
};

struct Owner_14030b550
{
    void BGSInventoryList_ForEach(void* argument);

    uint8_t                   unk00[0x58];
    Table_14030b550           table; // 0x58
    uint8_t                   unk59[0x1F];
    BSReadWriteLock_14030b550 lock;  // 0x78
};

// Runs the table operation under the read lock.
void Owner_14030b550::BGSInventoryList_ForEach(void* argument)
{
    ReadLocker_14030b550 locker(&lock);
    table.BSTArray_ForEach(argument);
}
}   // namespace f4m_14030b550

// @f4 0x14030b590
// TESContainer::ForEachContainerObject<<lambda_2172e9858ef6486668f2dbb48b30a270> >   tescontainer.h:183
namespace f4m_14030b5a0 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class ContainerItemExtra;

// src: RTTI (TESBoundObject)
class TESBoundObject : public TESForm {
};

// One entry of a container.  src: PC_PDB_2019 ContainerObject
struct ContainerObject {
    int32_t i_count;
    TESBoundObject* pObj;
    ContainerItemExtra* pItemExtra;
};

namespace BSContainer {
enum ForEachResult {
    FER_STOP = 0,
    FER_CONTINUE = 1
};
}

// An object and its stacks.  src: PC_PDB_2019 (BGSInventoryItem)
class BGSInventoryItem {
public:
    // One stack of the item.  src: PC_PDB_2019 BGSInventoryItem::Stack
    class Stack {
    public:
        void* vtable;
        uint32_t refCount;
        Stack* spNextStack;
        void* spExtra;
        uint32_t uiCount;
        uint16_t usFlags;
    };

    void SetObject(TESBoundObject* apObject, uint32_t auiCount)
    {
        pObject = apObject;
        if (pStackData) {
            pStackData->uiCount = auiCount < 1 ? 1 : auiCount;
        }
    }

    TESBoundObject* pObject;
    Stack* pStackData;
};

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown14030b5a0Allocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown14030b5a0Functor {
    const void* const* vtable;
    Unknown14030b5a0Allocator* allocator;
};

// The keys found in a container, and whether the lock's own key is among them.
struct Unknown14030b5a0Keys {
    void Add(TESBoundObject* const& key)
    {
        Unknown14030b5a0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(TESBoundObject*));
        functor.vtable = DAT_142c496c8;
        new (static_cast<TESBoundObject**>(allocator.data) + index) TESBoundObject*(key);
    }

    Unknown14030b5a0Allocator allocator;
    BSTArrayBase base;
    TESForm* key;
    bool hasKey;
};

// What the visit captures: an item to fill from each entry, and the keys found.
struct Unknown14030b5a0 {
    BGSInventoryItem& item;
    Unknown14030b5a0Keys& keys;

    BSContainer::ForEachResult operator()(const ContainerObject& arObject) const
    {
        item.SetObject(arObject.pObj, arObject.i_count);
        TESBoundObject* object = item.pObject;
        Unknown14030b5a0Keys& found = keys;
        if (object) {
            if (object == found.key) {
                found.hasKey = true;
            } else if (object->cFormType == 0x2f) {
                found.Add(object);
            }
        }
        return BSContainer::FER_CONTINUE;
    }
};

// The objects a container starts with.  src: PC_PDB_2019 (TESContainer)
class TESContainer {
public:
    virtual ~TESContainer();

    // Calls arFunc on each entry until it stops.  src: PC_PDB_2019 0x14030b5a0
    BSContainer::ForEachResult TESContainer_ForEachContainerObject(Unknown14030b5a0& arFunc) const;

    ContainerObject** pContainerObjectsA;
    uint32_t uiNumContainerObjects;
};

BSContainer::ForEachResult TESContainer::TESContainer_ForEachContainerObject(Unknown14030b5a0& arFunc) const
{
    BSContainer::ForEachResult result = BSContainer::FER_CONTINUE;
    for (uint32_t i = 0; i < uiNumContainerObjects && result == BSContainer::FER_CONTINUE; ++i) {
        ContainerObject* object = pContainerObjectsA[i];
        if (object) {
            result = arFunc(*object);
        }
    }
    return result;
}
}   // namespace f4m_14030b5a0

// @f4 0x14030b740
// BSScrapArray<TESKey *>::BSScrapArray<TESKey *>   bsscraparray.inl:35
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_14030b750 {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSScrapArray_ctor(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, count, 8);
    return storage;
}
}   // namespace f4m_14030b750
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x14030b7b0
// BSTArray<TESKey *,BSScrapArrayAllocator>::BSTArray<TESKey *,BSScrapArrayAllocator>   bstarray.inl:56
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_14030b7c0 {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSTArray_ctor(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, count, 8);
    return storage;
}
}   // namespace f4m_14030b7c0
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x14030b820
// GatherKeysFunctor::GatherKeysFunctor   doorlock.cpp:523
namespace f4m_14030b830 {
uint64_t BSTArrayBase_ctor(uint64_t);
uint64_t BSTArrayBase_InitialReserve(uint64_t, uint64_t, uint32_t, uint32_t);
uint64_t BSTSingletonImplicit_QInstance();

extern unsigned char DAT_142c49db8[];

uint64_t GatherKeysFunctor_ctor(uint64_t arg1)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    *reinterpret_cast<uint64_t*>((arg1 + 0x18) - 0x18) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>((arg1 + 0x18) - 0x10) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>((arg1 + 0x18) - 0x8) = 0;
    BSTArrayBase_ctor((arg1 + 0x18));
    localState1.value1 = reinterpret_cast<uintptr_t>(DAT_142c49db8);
    localState1.value2 = arg1;
    BSTArrayBase_InitialReserve(arg1 + 0x18, reinterpret_cast<uintptr_t>(&localState1), static_cast<uint32_t>(static_cast<uint64_t>(8) - 0x6), 8);
    *reinterpret_cast<uint8_t*>(arg1 + 0x28) = 0;
    const uint64_t callResult3 = BSTSingletonImplicit_QInstance();
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(callResult3 + 0x40);
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = value10;
    return arg1;
}
}   // namespace f4m_14030b830

// @f4 0x14030b890
// BSScrapArray<TESKey *>::~BSScrapArray<TESKey *>
namespace f4m_14030b8a0 {
struct TESKey;  // TESKey
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<TESKey*, BSScrapArrayAllocator>
struct TESKeyPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void TESKeyPtrArrayScrap::BSScrapArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_14030b8a0

// @f4 0x14030b8c0
// BSTArray<TESKey *,BSScrapArrayAllocator>::~BSTArray<TESKey *,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_14030b8d0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_14030b8d0

// @f4 0x14030b8f0
// GatherKeysFunctor::~GatherKeysFunctor
namespace f4m_14030b900 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void GatherKeysFunctor_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::GatherKeysFunctor_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_14030b900

// @f4 0x14030b930
// GatherKeysFunctor::operator()   doorlock.cpp:528
namespace f4m_14030b940 {
extern uint8_t DAT_142c49db8;

struct Form {
    uint8_t pad0[0x1a];
    uint8_t type;
};

struct Functor {
    void* vt;
    void* alloc;
};

struct Obj {
    uint8_t pad0[0x8];
    void* data;
    uint32_t cap;
    uint8_t pad14[0x4];
    uint8_t arr[8];
    Form* target;
    uint8_t flag;
};

uint32_t BSTArrayBase_AddUninitialized(void* arr, Functor* f, uint32_t cap, uint32_t itemSize);

uint32_t GatherKeysFunctor_op_call(Obj* self, Form** pp)
{
    Form* item = *pp;
    if (item != nullptr)
    {
        if (item == self->target)
        {
            self->flag = 1;
        }
        else if (item->type == 0x2f)
        {
            Functor functor;
            ((void**)&functor)[0] = &DAT_142c49db8;
            functor.alloc = self;
            uint32_t idx = BSTArrayBase_AddUninitialized((uint8_t*)self + 0x18, &functor, self->cap, 8);
            Form** slot = (Form**)((uint8_t*)self->data + (uint64_t)idx * 8);
            if (slot != nullptr)
                *slot = item;
        }
    }
    return 1;
}
}   // namespace f4m_14030b940

// @f4 0x14030b9b0
// BSTArray<TESKey *,BSScrapArrayAllocator>::Add   bstarray.inl:602
namespace f4m_14030b9c0 {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    void* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator
{
    BSTArrayBase count;
};

// Appends a pointer and hands back its index.
uint32_t BSTArray_Add(ScrapPointerArray* array, void* const& value)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->count.AddUninitialized(allocator, available, sizeof(value));
    new (array->elements + index) void*(value);
    return index;
}
}   // namespace f4m_14030b9c0

// @f4 0x14030ba10
// BSTArray<TESKey *,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14030ba20 {
struct TESKey;  // TESKey
class ScrapHeap;

// BSTArray<TESKey*, BSScrapArrayAllocator>
struct TESKeyPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESKeyPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESKey*));
}
}   // namespace f4m_14030ba20

// @f4 0x14030ba50
// BSTArray<TESKey *,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_14030ba60 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear(bool enable);
};

void NiCamera::BSTArray_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_14030ba60

// @f4 0x14030baa0
// BSTArray<TESKey *,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_14030bab0 {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray14030bab0 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray14030bab0::BSTArray_InitialReserve(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_14030bab0

// @f4 0x1429c2fa0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429c2fb0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_1429c2fb0

// @f4 0x1429c2fc0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429c2fd0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429c2fd0

// @f4 0x1429c2fe0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429c2ff0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429c2ff0

// @f4 0x1429c2ff0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429c3000 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429c3000

// @f4 0x1429c3010
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429c3020 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429c3020

// @f4 0x1429c3030
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429c3040 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429c3040

// @f4 0x1429c3050
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429c3060 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429c3060

// @f4 0x1429c3070
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429c3080 {
extern "C" float fBS2HkScaleSC_f;
extern "C" float vBS2HkScaleSC_f;
extern "C" float DAT_1458e3224;
extern "C" float DAT_1458e3228;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vBS2HkScaleSC()
{
    float v = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = v;
    DAT_1458e3224 = v;
    DAT_1458e3228 = v;
}
}   // namespace f4m_1429c3080

// @f4 0x1429c30a0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429c30b0 {
extern "C" float fHk2BSScaleSC;
extern "C" float vHk2BSScaleSC_f;
extern "C" float DAT_1458e3214;
extern "C" float DAT_1458e3218;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vHk2BSScaleSC()
{
    float v = fHk2BSScaleSC;
    vHk2BSScaleSC_f = v;
    DAT_1458e3214 = v;
    DAT_1458e3218 = v;
}
}   // namespace f4m_1429c30b0

// @f4 0x142b639f0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b63a00 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142b63a00() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142b63a00
