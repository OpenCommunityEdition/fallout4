#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <xmmintrin.h>
#include "NiPoint3.h"

// @f4 0x140e23a80
// ActorStateManager::TestAction   actorstatemanager.cpp:73
namespace f4m_140e23a90 {
struct BGSEquipIndex { unsigned int index; };

struct TESAmmo {
    char ammoData[0x16c];
    unsigned char flags;
};

struct TESObjectWEAP {
    char weapHeader[0x200];
    TESAmmo* defaultAmmo;
    char weapData[0x2cf - 0x208];
    unsigned char animType;
};

struct TBO_InstanceData {
    virtual void Destroy(unsigned flags);
    volatile long refCount;
    char instanceData[0x68 - 12];
    TESAmmo* ammo;
};

struct BGSObjectInstanceWeap {
    TESObjectWEAP* weapon;
    TBO_InstanceData* instanceData;

    void Release() {
        TBO_InstanceData* held = instanceData;
        if (held && !_InterlockedDecrement(&held->refCount)) {
            held->Destroy(1);
        }
    }

    TESAmmo* GetAmmo() const {
        return instanceData ? instanceData->ammo : weapon->defaultAmmo;
    }
};

struct Actor {
    char formHeader[0x1a];
    unsigned char formType;
    char refData[0x48 - 0x1b];
    void** graphMethods;
    void* graphState;
    void** valueMethods;
    char actorData[0x128 - 0x60];
    void** stateMethods;
    unsigned flags1;
    unsigned flags2;
    char processData[0x300 - 0x138];
    void* process;

    int WeaponState() const {
        return static_cast<int>((flags2 >> 1) & 7);
    }

    float GetActorValue(void* apAVInfo) {
        typedef float (*GetFn)(void*, void*);
        return reinterpret_cast<GetFn>(valueMethods[1])(&valueMethods, apAVInfo);
    }
};

struct PipboyManager {
    char stateData[0x1a8];
    unsigned pipboyMode;
    char flagsData[0x1c6 - 0x1ac];
    bool isOpen;
    bool isOpening;
};

extern PipboyManager* DAT_1459d9dd0;
extern Actor* TESObjectREFR_pPlayerRefr;
extern void* DAT_1458d0780;
extern void* DAT_143730c70;

extern void** BSTSingletonImplicit_QInstance();
extern void** BSTSingletonImplicit_QInstance_2();
extern void* AnimationSystemUtils_GetDefaultObjectForActionInitializeToBaseState();
extern void* AnimationSystemUtils_GetDefaultObjectForActionInstantInitializeToBaseState();
extern bool Actor_ShouldBeRagdolled(Actor*);
extern bool Actor_CanDrawWeapon(Actor*);
extern bool Actor_IsOnMount(Actor*);
extern bool Actor_IsInAir(Actor*);
extern bool Actor_FightsInWater(Actor*);
extern bool ActorState_DoGetMoveModeBits(void*, unsigned);
extern void* Actor_GetActionCostActorValue(Actor*);
extern bool BSInputEnableManager_OtherEventEnabled(void*, unsigned);
extern bool BSInputEnableManager_UserEventEnabled(void*, unsigned);
extern BGSObjectInstanceWeap* Actor_GetCurrentWeapon(Actor*, BGSObjectInstanceWeap*, BGSEquipIndex);
extern unsigned Actor_GetAttackState(Actor*, BGSEquipIndex);
extern TESAmmo* Actor_GetCurrentAmmo(Actor*, BGSEquipIndex);
extern unsigned Actor_GetCurrentAmmoCount(Actor*, BGSEquipIndex);
extern void SendHUDMessage_ShowHUDMessage(void*, unsigned, bool, bool);

struct ReloadEquipVisitor {
    bool* pbCanReload;
    Actor** ppActor;
};

extern void AIProcess_ForEachEquippedItem(void*, unsigned char, ReloadEquipVisitor**);

class BGSActionData {
public:
    void* vftable;
    Actor* source;
    void* target;
    void* action;
    unsigned actionFlags;
    BGSEquipIndex equipIndex;
    char outputData[0x38 - 0x28];
    int result;
    char tailData[96 - 0x3c];

    bool IsDefaultAction(unsigned auiIndex) const {
        void* pAction = action;
        return pAction == BSTSingletonImplicit_QInstance_2()[auiIndex];
    }

    bool IsSpecialAction(void* (*apLookup)()) const {
        void* pAction = action;
        return pAction == apLookup();
    }
};

extern void ActorStateManager_SetStatesBeforeAction(BGSActionData&);
extern void ActorStateManager_SetStatesAfterAction(BGSActionData&, bool);

namespace ActorStateManager {
    // src: PC_PDB_2019 0x140e23a90
    bool TestAction(BGSActionData& arData);
}

bool ActorStateManager::TestAction(BGSActionData& arData) {
    bool bAllowed = true;
    if (arData.source) {
        Actor* pactor = arData.source->formType == 0x41 ? arData.source : 0;
        bool bSpecial = false;
        if (pactor && (Actor_ShouldBeRagdolled(pactor) || ((pactor->flags1 >> 21 & 15) - 5 <= 1))) {
            bSpecial = arData.IsDefaultAction(107) || arData.IsDefaultAction(110);
            if (!arData.IsDefaultAction(108) && !arData.IsDefaultAction(95) && !arData.IsDefaultAction(96) &&
                !arData.IsSpecialAction(AnimationSystemUtils_GetDefaultObjectForActionInitializeToBaseState) && !arData.IsSpecialAction(AnimationSystemUtils_GetDefaultObjectForActionInstantInitializeToBaseState) && !bSpecial) {
                ActorStateManager_SetStatesBeforeAction(arData);
                ActorStateManager_SetStatesAfterAction(arData, false);
                bAllowed = false;
            }
        }
        bool bisGraphAnimated = false;
        if (pactor && (!Actor_ShouldBeRagdolled(pactor) || (bAllowed && !bSpecial)) &&
            !arData.IsSpecialAction(AnimationSystemUtils_GetDefaultObjectForActionInitializeToBaseState) && !arData.IsSpecialAction(AnimationSystemUtils_GetDefaultObjectForActionInstantInitializeToBaseState)) {
            typedef bool (*GetGraphVarBoolFn)(void*, unsigned, bool*);
            if (reinterpret_cast<GetGraphVarBoolFn>(arData.source->graphMethods[17])(&arData.source->graphMethods, 7, &bisGraphAnimated) &&
                bisGraphAnimated && static_cast<bool>((pactor->flags2 >> 21) & 1)) {
                ActorStateManager_SetStatesBeforeAction(arData);
                ActorStateManager_SetStatesAfterAction(arData, false);
                bAllowed = false;
            }
        }
        if (pactor && pactor == TESObjectREFR_pPlayerRefr && (DAT_1459d9dd0->isOpen || DAT_1459d9dd0->isOpening || DAT_1459d9dd0->pipboyMode) &&
            !arData.IsDefaultAction(127) && !arData.IsDefaultAction(128) && !arData.IsDefaultAction(129) && !arData.IsDefaultAction(130) &&
            !arData.IsDefaultAction(131) && !arData.IsDefaultAction(132) && !arData.IsDefaultAction(133) && !arData.IsDefaultAction(134) &&
            !arData.IsDefaultAction(135) && !arData.IsDefaultAction(136) && !arData.IsDefaultAction(137) && !arData.IsDefaultAction(138) &&
            !arData.IsDefaultAction(139) && !arData.IsDefaultAction(140) &&
            !arData.IsSpecialAction(AnimationSystemUtils_GetDefaultObjectForActionInitializeToBaseState) && !arData.IsSpecialAction(AnimationSystemUtils_GetDefaultObjectForActionInstantInitializeToBaseState)) {
            ActorStateManager_SetStatesBeforeAction(arData);
            ActorStateManager_SetStatesAfterAction(arData, false);
            bAllowed = false;
        }
        if (pactor && bAllowed) {
            if (arData.IsDefaultAction(58)) {
                if (!(pactor->GetActorValue(Actor_GetActionCostActorValue(pactor)) > 0.0f) ||
                    (pactor && pactor == TESObjectREFR_pPlayerRefr && (!BSInputEnableManager_OtherEventEnabled(DAT_1458d0780, 0x400) || !BSInputEnableManager_UserEventEnabled(DAT_1458d0780, 1)))) {
                    arData.result = -1;
                    bAllowed = false;
                }
            } else if (arData.IsDefaultAction(60)) {
                if (!Actor_CanDrawWeapon(pactor) && pactor->WeaponState() < 3) {
                    arData.result = -1;
                    bAllowed = false;
                }
            } else if (arData.IsDefaultAction(37)) {
                BGSEquipIndex slot = arData.equipIndex;
                BGSObjectInstanceWeap selection;
                TESObjectWEAP* weapon = Actor_GetCurrentWeapon(pactor, &selection, slot)->weapon;
                selection.Release();
                unsigned attackState = Actor_GetAttackState(pactor, slot);
                float value = pactor->GetActorValue(BSTSingletonImplicit_QInstance()[1]);
                if (pactor == TESObjectREFR_pPlayerRefr && weapon && weapon->animType == 7 && attackState && !(value > 0.0f)) {
                    arData.result = -1;
                    bAllowed = false;
                }
            } else if (arData.IsDefaultAction(41)) {
                BGSEquipIndex slot = arData.equipIndex;
                BGSObjectInstanceWeap selection;
                TESObjectWEAP* weapon = Actor_GetCurrentWeapon(pactor, &selection, slot)->weapon;
                selection.Release();
                if (weapon && weapon->animType == 7 && pactor->WeaponState() >= 3 && !Actor_GetCurrentAmmo(pactor, slot) && !static_cast<bool>((pactor->flags2 >> 4) & 1)) {
                    arData.result = -1;
                    bAllowed = false;
                    if (pactor == TESObjectREFR_pPlayerRefr) {
                        SendHUDMessage_ShowHUDMessage(DAT_143730c70, 0, true, true);
                    }
                }
            } else if (arData.IsDefaultAction(117) || arData.IsDefaultAction(120) || arData.IsDefaultAction(118) || arData.IsDefaultAction(119)) {
                BGSEquipIndex slot = arData.equipIndex;
                BGSObjectInstanceWeap selection;
                Actor_GetCurrentWeapon(pactor, &selection, slot);
                TESAmmo* equipped = Actor_GetCurrentAmmo(pactor, slot);
                bool bCorrectType = selection.weapon && selection.weapon->animType == 9;
                bool bHasAmmo = selection.weapon && selection.GetAmmo();
                bool bSameAmmo = selection.weapon && equipped && selection.GetAmmo() == equipped;
                bool bHasCount = Actor_GetCurrentAmmoCount(pactor, slot) != 0;
                if (!bCorrectType || (bHasAmmo && (!bSameAmmo || !bHasCount))) {
                    arData.result = -1;
                    bAllowed = false;
                }
                if (pactor == TESObjectREFR_pPlayerRefr && bCorrectType && bHasAmmo && !bSameAmmo &&
                    (static_cast<unsigned char>(~static_cast<unsigned char>(selection.GetAmmo()->flags >> 1)) & 1)) {
                    SendHUDMessage_ShowHUDMessage(DAT_143730c70, 0, true, true);
                }
                selection.Release();
            } else if (arData.IsDefaultAction(112) && pactor->process) {
                bool bcanReload = false;
                ReloadEquipVisitor visitor = { &bcanReload, &pactor };
                ReloadEquipVisitor* callback = &visitor;
                AIProcess_ForEachEquippedItem(pactor->process, 43, &callback);
                if (!bcanReload) {
                    arData.result = -1;
                    bAllowed = false;
                }
            } else if (arData.IsDefaultAction(52) && (pactor->flags2 & 0x3800) != 0x800 && (Actor_IsOnMount(pactor) || Actor_IsInAir(pactor))) {
                arData.result = -1;
                bAllowed = false;
            } else if (arData.IsDefaultAction(122) && ActorState_DoGetMoveModeBits(&pactor->stateMethods, 0x400) && !Actor_FightsInWater(pactor)) {
                arData.result = -1;
                bAllowed = false;
            }
        }
    } else {
        bAllowed = false;
    }
    return bAllowed;
}
}   // namespace f4m_140e23a90

// @f4 0x140e24b70
// <lambda_90ece5ea130faa2f03d2262448c96a2d>::operator()   actorstatemanager.cpp:231
namespace f4m_140e24b80 {
// lambda_90ece5ea_op_call: callback that decides whether a target's count goes over the
// allowed amount (scaled by two looked-up multipliers, capped by the item's limit),
// writes the answer to the caller's flag and returns 1 (keep going) while the flag is clear.

class RefCountedObject
{
public:
    virtual void DeleteThis(uint32_t flags);  // 00

    long refCount;                       // 08
};

struct CountTarget
{
    uint8_t pad000[0x168];
    uint32_t count;              // 168
};

struct TargetExtra
{
    uint8_t pad00[0x68];
    CountTarget* target;         // 68
    uint8_t pad70[0x130 - 0x70];
    uint16_t limit;              // 130
};

struct TargetOwner
{
    uint8_t pad000[0x200];
    CountTarget* target;         // 200
    uint8_t pad208[0x2c8 - 0x208];
    uint16_t limit;              // 2C8
};

struct CountLimit
{
    uint8_t pad00[0x18];
    uint32_t amount;             // 18
};

struct CountArgs
{
    TargetOwner* owner;          // 00
    TargetExtra* extra;          // 08
    uint8_t pad10[0x10];
    CountLimit* limit;           // 20
};

struct CountCallback
{
    bool* result;                // 00
    void** actor;                // 08
};

struct FloatSink
{
    float* value;                // 00
};

struct ModifierSource
{
    void* unk00;                 // 00
    RefCountedObject* object;    // 08
};

extern void* TESObjectREFR_pPlayerRefr;
extern float DAT_142c48d60;
bool TESAmmo_GetReloadsWithAmmoRef(CountTarget* target);
void* TESObjectREFR_GetInventoryItem(void* actor, CountTarget* target);
void BGSInventoryItem_ForEachStack(void* entry, FloatSink* sink);
void BGSObjectInstance_ctor(ModifierSource* source, CountTarget* target, void* extra);
void BGSEntryPoint_HandleEntryPoint(uint32_t id, void* actor, ModifierSource* source, float* value);
uint32_t TESObjectREFR_GetInventoryObjectCount(void* actor, CountTarget* target);
void SendHUDMessage_OnPlayerReloaded(void* player);

inline uint16_t ItemLimit(CountArgs* args)
{
    return args->extra ? args->extra->limit : args->owner->limit;
}

uint32_t lambda_90ece5ea_op_call(CountCallback* self, CountArgs* args)
{
    CountTarget* target;
    if (args->owner)
        target = args->extra ? args->extra->target : args->owner->target;
    else
        target = 0;
    if (TESAmmo_GetReloadsWithAmmoRef(target))
    {
        *self->result = true;
    }
    else if (target && target->count > 0)
    {
        void* entry = TESObjectREFR_GetInventoryItem(*self->actor, target);
        if (entry)
        {
            float scale = 0.0f;
            FloatSink sink;
            sink.value = &scale;
            BGSInventoryItem_ForEachStack(entry, &sink);
            float multiplier = DAT_142c48d60;
            ModifierSource source;
            BGSObjectInstance_ctor(&source, target, 0);
            BGSEntryPoint_HandleEntryPoint(0x7d, *self->actor, &source, &multiplier);
            uint32_t allowed = (uint32_t)(multiplier * scale * (float)target->count);
            if (args->owner)
            {
                uint32_t cap = ItemLimit(args);
                if (cap < allowed)
                    allowed = cap;
            }
            *self->result = allowed > args->limit->amount;
            RefCountedObject* object = source.object;
            if (object && _InterlockedDecrement(&object->refCount) == 0)
                object->DeleteThis(1);
        }
    }
    else
    {
        uint32_t amount = args->limit->amount;
        uint32_t current = TESObjectREFR_GetInventoryObjectCount(*self->actor, target);
        uint32_t cap;
        if (args->owner && ItemLimit(args) != 0)
            cap = ItemLimit(args);
        else
            cap = target ? 0xffffffff : 0;
        if (amount < cap)
            *self->result = current > amount;
    }
    if (*self->actor == TESObjectREFR_pPlayerRefr)
        SendHUDMessage_OnPlayerReloaded(TESObjectREFR_pPlayerRefr);
    return *self->result == false;
}
}   // namespace f4m_140e24b80

// @f4 0x140e24d90
// <lambda_81e8e7cbea1be36707c52aa4d7e3cc8a>::operator()   actorstatemanager.cpp:243
namespace f4m_140e24da0 {
// A list of extra data.  src: reasoned
class ExtraDataList {
public:
    float GetHealthPerc() const;
};

// A stack entry that holds an extra data list.  src: reasoned
struct StackEntry {
    uint8_t unknown00[0x18];
    ExtraDataList* extra;
};

extern const float DAT_142c48d60;

// Raises the tracked maximum health percentage.  src: PC_PDB_2019 0x140e24da0
struct HealthMaxFunctor {
    float* maxHealth;

    int operator()(StackEntry* entry) const
    {
        float health = entry->extra->GetHealthPerc();
        if (!(health >= 0.0f)) {
            health = DAT_142c48d60;
        }
        float current = *maxHealth;
        *maxHealth = (health > current) ? health : current;
        return 1;
    }
};

int lambda_81e8e7cb_op_call(HealthMaxFunctor* self, StackEntry* entry)
{
    return (*self)(entry);
}
}   // namespace f4m_140e24da0

// @f4 0x140e24e00
// <lambda_0021e69d1562e59515df093b53218231>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140e24e10 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_0021e69d_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140e24e10

// @f4 0x140e25090
// <lambda_c741ead77d640e55e16fbe8e8e7f8ac2>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140e250a0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140e250a0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140e250a0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140e250a0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140e250a0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_c741ead7_op_call(void* context, Entry140e250a0** item)
{
    EntryManager140e250a0* manager = DAT_1458cd0a0;
    Entry140e250a0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140e250a0

// @f4 0x140e254c0
// BSTArray<EquippedItem,BSTArrayHeapAllocator>::ForEach<<lambda_7536d0e82185ed7a1abeafe2fe8db958> >   bstarray.h:712
namespace f4m_140e254d0 {
// BSTArray_ForEach: hands each item of an array whose object has the filter's type to lambda_90ece5ea_op_call with the filter's
// target, stopping with that result when it is anything but 1 (continue); 1 otherwise. The array, its items and the
// filter are private stand-ins; BSTArray's begin/end are written as the shared header's fields allow.

struct TypedObject
{
    uint8_t unknown000[0x1a];
    uint8_t type;
};

struct Item
{
    TypedObject* object;
    uint8_t unknown008[0x20];
};

class Target;

uint32_t lambda_90ece5ea_op_call(Target* target, Item* item);

struct TypeFilter
{
    uint32_t operator()(Item& item) const
    {
        return item.object->type == *type ? lambda_90ece5ea_op_call(*target, &item) : 1;
    }

    const uint8_t* type;
    Target** target;
};

struct ItemArray
{
    bool empty() const { return base.size == 0; }
    Item* begin() { return empty() ? 0 : static_cast<Item*>(allocator.data); }
    Item* end() { return empty() ? 0 : static_cast<Item*>(allocator.data) + base.size; }

    uint32_t BSTArray_ForEach(TypeFilter& filter);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t ItemArray::BSTArray_ForEach(TypeFilter& filter)
{
    uint32_t result = 1;
    for (Item& item : *this)
    {
        result = filter(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140e254d0

// @f4 0x140e25560
// AIProcess::ForEachEquippedItem<<lambda_febc7d422e26ed81a63cb486e86d77b9> >   aiprocess.h:1438
namespace f4m_140e25570 {
// Holds the spin lock (if any) for its scope.
struct BSAutoLock_140e25570
{
    explicit BSAutoLock_140e25570(BSSpinLock* lock) throw() : lock(lock)
    {
        if (lock)
            lock->Lock();
    }
    ~BSAutoLock_140e25570() throw()
    {
        if (lock)
            lock->Unlock();
    }

    BSSpinLock* lock;
};

struct Target_140e25570
{
    char pad00[0x1a];
    uint8_t type;                   // 0x1a
};

struct Entry_140e25570
{
    Target_140e25570* target;       // 0x00
    char pad08[0x20];
};

struct EntryArray_140e25570
{
    Entry_140e25570* begin() { return size == 0 ? 0 : data; }
    Entry_140e25570* end() { return size == 0 ? 0 : data + size; }

    Entry_140e25570* data;          // 0x00
    uint32_t capacity;              // 0x08
    uint32_t pad0c;
    uint32_t size;                  // 0x10
};

struct Visitor_140e25570;

int lambda_90ece5ea_op_call(Visitor_140e25570* visitor, Entry_140e25570* entry) throw();

struct Owner_140e25570
{
    BSSpinLock* AIProcess_GetEquippedItemArrayLock() throw();
    EntryArray_140e25570* AIProcess_GetEquippedItemArray() throw();

    int AIProcess_ForEachEquippedItem(uint8_t type, Visitor_140e25570** visitor);
};

// Under the owner's lock, visits every entry whose target has this type until the visitor stops (result other than 1).
int Owner_140e25570::AIProcess_ForEachEquippedItem(uint8_t type, Visitor_140e25570** visitor)
{
    BSAutoLock_140e25570 guard(AIProcess_GetEquippedItemArrayLock());
    EntryArray_140e25570* entries = AIProcess_GetEquippedItemArray();
    if (entries)
    {
        int result = 1;
        Entry_140e25570* it = entries->begin();
        Entry_140e25570* last = entries->end();
        for (; it != last; ++it)
        {
            result = it->target->type == type ? lambda_90ece5ea_op_call(*visitor, it) : 1;
            if (result != 1)
                break;
        }
        return result;
    }
    return 1;
}
}   // namespace f4m_140e25570

// @f4 0x140e25650
// AIProcess::ForEachEquippedWeapon<<lambda_90ece5ea130faa2f03d2262448c96a2d> >   aiprocess.h:1452
namespace f4m_140e25660 {
// Walks the equipped weapons of the process, calling back for the given list.
int AIProcess_ForEachEquippedItem(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int AIProcess_ForEachEquippedWeapon(void* process, const void* callback)
{
    const void* slot = callback;
    return AIProcess_ForEachEquippedItem(process, 0x2b, &slot);
}
}   // namespace f4m_140e25660

// @f4 0x140e25670
// BGSInventoryItem::ForEachStack<<lambda_81e8e7cbea1be36707c52aa4d7e3cc8a> >   bgsinventoryitem.h:265
namespace f4m_140e25680 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A form.  src: RTTI
class TESForm;

// A base object that can be placed in the world.  src: RTTI
class TESBoundObject;

// The instance data of a base object (its mods).  src: RTTI
class TBO_InstanceData;

// src: RTTI
class ExtraDataList {
public:
    // ExtraDataList::GetHealthPerc  // src: modding community (Buffout 4 PDB)
    float ExtraDataList_GetHealthPerc();
};

// The state of one inventory stack.  src: modding community (Buffout 4 PDB, name)
struct InventoryStackState {
    // src: modding community (Buffout 4 PDB)
    bool HaveEquivalentStackData(const InventoryStackState* other) const;
};


// An item in an inventory.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (16 bytes)
struct BGSInventoryItem {
    // One stack of the item.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
    struct Stack : InventoryStackState {
        uint8_t pad00[0x10];
        Stack* nextStack;      // src: reasoned (+0x10)
        ExtraDataList* extra;  // src: reasoned (+0x18)
        uint32_t count;        // src: reasoned (+0x20)
        uint16_t flags;        // src: reasoned (+0x24)

        bool IsFlag20() const { return (flags & 0x20) != 0; }
    };

    // BGSInventoryItem::ForEachStack<_lambda_81e8e7cbea1be36707c52aa4d7e3cc8a_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult BGSInventoryItem_ForEachStack(F& functor);

    TESBoundObject* object;
    Stack* stacks;
};

// _lambda_81e8e7cbea1be36707c52aa4d7e3cc8a_: finds the highest health of the stacks (its type has no name in C++).
struct BestHealth81e8e7cb {
    BSContainer::ForEachResult operator()(BGSInventoryItem::Stack& stack)
    {
        float health = stack.extra->ExtraDataList_GetHealthPerc();
        if (!(health >= 0.0f)) {
            health = 1.0f;
        }
        best = health > best ? health : best;
        return BSContainer::kContinue;
    }

    float& best;
};

// Calls the lambda on each stack until it says to stop.
template <>
BSContainer::ForEachResult BGSInventoryItem::BGSInventoryItem_ForEachStack<BestHealth81e8e7cb>(BestHealth81e8e7cb& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    Stack* stack = stacks;
    while (result == BSContainer::kContinue && stack) {
        result = functor(*stack);
        stack = stack->nextStack;
    }
    return result;
}
}   // namespace f4m_140e25680

// @f4 0x142aa7930
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bstsingleton.h:138
namespace f4m_142aa7940 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142aa7940()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142aa7940

// @f4 0x142aa79d0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBT   bsresourcestreamer.h:162
namespace f4m_142aa79e0 {
void destroy_MaxKeyValue_6();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_6()
{
    atexit_f(destroy_MaxKeyValue_6);
}
}   // namespace f4m_142aa79e0

// @f4 0x142bdf300
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureD
namespace f4m_142bdf310 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bdf310
