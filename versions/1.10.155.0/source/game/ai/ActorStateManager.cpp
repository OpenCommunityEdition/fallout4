#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <xmmintrin.h>
#include "NiPoint3.h"

// @f4 0x140e23960
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140e23970 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140e23970

// @f4 0x140e239b0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140e239c0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140e239c0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140e239c0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140e239c0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140e239c0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry140e239c0** item)
{
    EntryManager140e239c0* manager = DAT_1458cd0a0;
    Entry140e239c0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140e239c0

// @f4 0x140e23a00
// ActorStateManger::SetSitSleepState   actorstatemanager.cpp:54
namespace f4m_140e23a10 {
struct Object;

class Member128_Object
{
public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35(unsigned int);
	char data[0x1d0];
};

struct Object
{
	char pad00[0x128];
	Member128_Object k128;
	unsigned __int64 u300;
};

unsigned int Actor_GetProcessLevel();
void AIProcess_SetSitSleepState(unsigned __int64, Object*, unsigned int);

void ActorStateManger_SetSitSleepState(Object* apThis, unsigned int auiArg1)
{
	if (apThis)
	{
	unsigned __int64 v0 = apThis->u300;
	if (v0)
	{
	unsigned int r0 = Actor_GetProcessLevel();
	if ((int)((unsigned int)r0) <= 1)
	{
	AIProcess_SetSitSleepState(v0, apThis, (unsigned int)auiArg1);
	return;
	}
	}
	apThis->k128.V35((unsigned int)auiArg1);
	}
}
}   // namespace f4m_140e23a10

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

// @f4 0x140e24450
// ActorStateManager::SetStatesBeforeAction   actorstatemanager.cpp:383
namespace f4m_140e24460 {
// src: RTTI and form header layout.
struct TESForm
{
    enum FormType
    {
        kAction = 6
    };

    const void* vtable;
    const void* sourceFiles;
    uint32_t flags;
    uint32_t formID;
    uint16_t runtimeFlags;
    uint8_t formType;
};

// src: RTTI and the reference's animation graph interface.
struct IAnimationGraphManagerHolder
{
    const void* vtable;
};

// src: RTTI and the reference event sink interfaces.
struct TESObjectREFR : TESForm
{
    const void* handleObjectVtable;
    uint32_t handleRefCount;
    const void* activeGraphEventSinkVtable;
    const void* animationGraphEventSinkVtable;
    const void* inventoryEventSinkVtable;
    IAnimationGraphManagerHolder animationGraphHolder;
};

// src: RTTI and the positions of the default forms in the manager.
struct BGSDefaultObjectManager : TESForm
{
    enum ObjectIndex
    {
        kActionIndex45 = 45,
        kActionIndex46 = 46,
        kActionIndex94 = 94,
        kActionIndex95 = 95,
        kActionIndex96 = 96,
        kActionIndex97 = 97,
        kActionIndex98 = 98,
        kActionIndex99 = 99,
        kActionIndex100 = 100,
        kActionIndex101 = 101,
        kActionIndex102 = 102
    };

    TESForm* objects[kActionIndex102 + 1];
};

// src: RTTI and the source, target and action carried by an action input.
struct TESActionData
{
    const void* vtable;
    TESObjectREFR* source;
    TESObjectREFR* target;
    TESForm* action;

    void ActorStateManager_SetStatesBeforeAction();
};

struct BSFixedString;
struct PlayerCharacter;

extern const BSFixedString FixedStrings_strSyncLocomotionState;
extern const BSFixedString FixedStrings_strSyncTurnState;
extern const BSFixedString FixedStrings_strSyncForwardState;
extern const BSFixedString FixedStrings_strSyncStrafeState;
extern const BSFixedString FixedStrings_strSyncJumpState;
extern const BSFixedString FixedStrings_strSyncSwimState;
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;
extern PlayerCharacter* pPlayer;
extern TESForm* DAT_145a014c0;
extern TESForm* DAT_145a01488;
extern __declspec(thread) uint32_t etMemContextS;

BGSDefaultObjectManager* BSTSingletonImplicit_QInstance_2() throw();
void IAnimationGraphManagerHolder_SetGraphVariable(IAnimationGraphManagerHolder* holder, const BSFixedString& variable, int value) throw();
bool Actor_IsOverEncumbered(PlayerCharacter* player) throw();
void Actor_ForceUpdateCachedMovementType(PlayerCharacter* player) throw();

// src: Reasoned from the comparison of an action input with a default form.
inline bool MatchesDefaultAction(TESForm* action, BGSDefaultObjectManager::ObjectIndex index) throw()
{
    return action == BSTSingletonImplicit_QInstance_2()->objects[index];
}

// src: Reasoned from the saved per-thread memory context.
struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }

    ~ScopedMemoryContext()
    {
        etMemContextS = previousContext;
    }

    uint32_t previousContext;
};

// src: Reasoned from the action comparisons and animation graph variable updates.
void TESActionData::ActorStateManager_SetStatesBeforeAction()
{
    const uint32_t actionGraphMemoryContext = 101;
    const ScopedMemoryContext memoryContext(actionGraphMemoryContext);

    if (source)
    {
        if (MatchesDefaultAction(action, BGSDefaultObjectManager::kActionIndex94))
        {
            IAnimationGraphManagerHolder_SetGraphVariable(&source->animationGraphHolder, FixedStrings_strSyncLocomotionState, 1);
            if (source == TESObjectREFR_pPlayerRefr && Actor_IsOverEncumbered(pPlayer))
            {
                Actor_ForceUpdateCachedMovementType(pPlayer);
            }
        }
        else
        {
            if (MatchesDefaultAction(action, BGSDefaultObjectManager::kActionIndex95))
            {
                IAnimationGraphManagerHolder_SetGraphVariable(&source->animationGraphHolder, FixedStrings_strSyncLocomotionState, 0);
            }
            else if (MatchesDefaultAction(action, BGSDefaultObjectManager::kActionIndex96))
            {
                IAnimationGraphManagerHolder_SetGraphVariable(&source->animationGraphHolder, FixedStrings_strSyncTurnState, 0);
            }
            else if (MatchesDefaultAction(action, BGSDefaultObjectManager::kActionIndex98))
            {
                IAnimationGraphManagerHolder_SetGraphVariable(&source->animationGraphHolder, FixedStrings_strSyncTurnState, 1);
            }
            else if (MatchesDefaultAction(action, BGSDefaultObjectManager::kActionIndex97))
            {
                IAnimationGraphManagerHolder_SetGraphVariable(&source->animationGraphHolder, FixedStrings_strSyncTurnState, 2);
            }
            else if (MatchesDefaultAction(action, BGSDefaultObjectManager::kActionIndex99))
            {
                IAnimationGraphManagerHolder_SetGraphVariable(&source->animationGraphHolder, FixedStrings_strSyncForwardState, 0);
            }
            else if (MatchesDefaultAction(action, BGSDefaultObjectManager::kActionIndex100))
            {
                IAnimationGraphManagerHolder_SetGraphVariable(&source->animationGraphHolder, FixedStrings_strSyncForwardState, 1);
            }
            else if (MatchesDefaultAction(action, BGSDefaultObjectManager::kActionIndex102))
            {
                IAnimationGraphManagerHolder_SetGraphVariable(&source->animationGraphHolder, FixedStrings_strSyncStrafeState, 0);
            }
            else if (MatchesDefaultAction(action, BGSDefaultObjectManager::kActionIndex101))
            {
                IAnimationGraphManagerHolder_SetGraphVariable(&source->animationGraphHolder, FixedStrings_strSyncStrafeState, 1);
            }
            else if (MatchesDefaultAction(action, BGSDefaultObjectManager::kActionIndex45))
            {
                IAnimationGraphManagerHolder_SetGraphVariable(&source->animationGraphHolder, FixedStrings_strSyncJumpState, 2);
            }
            else if (MatchesDefaultAction(action, BGSDefaultObjectManager::kActionIndex46))
            {
                IAnimationGraphManagerHolder_SetGraphVariable(&source->animationGraphHolder, FixedStrings_strSyncJumpState, 0);
            }
            else
            {
                TESForm* specialAction = DAT_145a014c0;
                TESForm* currentAction = action;
                if (currentAction == (specialAction && specialAction->formType == TESForm::kAction ? specialAction : nullptr))
                {
                    IAnimationGraphManagerHolder_SetGraphVariable(&source->animationGraphHolder, FixedStrings_strSyncSwimState, 0);
                }
                else
                {
                    specialAction = DAT_145a01488;
                    if (currentAction == (specialAction && specialAction->formType == TESForm::kAction ? specialAction : nullptr))
                    {
                        IAnimationGraphManagerHolder_SetGraphVariable(&source->animationGraphHolder, FixedStrings_strSyncJumpState, 0);
                        IAnimationGraphManagerHolder_SetGraphVariable(&source->animationGraphHolder, FixedStrings_strSyncSwimState, 1);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_140e24460

// @f4 0x140e24b00
// <lambda_10cda97c84dc2146b5b95962a7316d19>::operator()   aiprocess.h:1380
namespace f4m_140e24b10 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_10cda97c_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_140e24b10

// @f4 0x140e24b30
// <lambda_376a04083263e7292d25bae8ff7f087c>::operator()   aiprocess.h:1395
namespace f4m_140e24b40 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_376a0408_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_140e24b40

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

// @f4 0x140e24e80
// <lambda_1c49c6611075d13b6a38f29a93379152>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140e24e90 {
extern unsigned char* DAT_1458d0800;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_1c49c661_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140e24e90

// @f4 0x140e24f00
// <lambda_5c08300025da32c00ada94c406ebeec5>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140e24f10 {
extern unsigned char* DAT_1458cf070;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_5c083000_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1458cf070 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140e24f10

// @f4 0x140e24f80
// <lambda_191be32879aa4c5849ba9eee2ba27d67>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140e24f90 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_4(void* apList, void* apObject, unsigned int auiValue);

bool lambda_191be328_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_4(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140e24f90

// @f4 0x140e25000
// <lambda_d7f2caee705993eb350ed8da9a45db43>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140e25010 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_5(void* apList, void* apObject, unsigned int auiValue);

bool lambda_d7f2caee_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_5(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140e25010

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

// @f4 0x140e250e0
// <lambda_c741ead77d640e55e16fbe8e8e7f8ac2>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140e250f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_c741ead7(ManagedObject* const& object)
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
}   // namespace f4m_140e250f0

// @f4 0x140e25140
// <lambda_13e161d1374e4ebaf205fd96d8f7fc90>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140e25150 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_13e161d1_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_140e25150

// @f4 0x140e25160
// <lambda_13e161d1374e4ebaf205fd96d8f7fc90>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140e25170 {
extern void* DAT_1458d0800;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_13e161d1(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_140e25170

// @f4 0x140e25190
// <lambda_1ffa3c4802d2b8e4aef9ffed4b7bf0dd>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140e251a0 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void BSResource_EntryDB_Force_2(void* database, void** handle);

bool lambda_1ffa3c48_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_2(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_140e251a0

// @f4 0x140e251b0
// <lambda_1ffa3c4802d2b8e4aef9ffed4b7bf0dd>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140e251c0 {
extern void* DAT_1458cf070;
void BSResource_EntryDB_Force_2(void* apManager, void* apArg);

bool lambda_1ffa3c48(void* apArg)
{
	BSResource_EntryDB_Force_2(DAT_1458cf070, apArg);
	return true;
}
}   // namespace f4m_140e251c0

// @f4 0x140e25200
// <lambda_824ecf8def837ebfde2f0c621052cf0c>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140e25210 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_824ecf8d_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140e25210

// @f4 0x140e25250
// <lambda_824ecf8def837ebfde2f0c621052cf0c>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140e25260 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_824ecf8d(ManagedObject* const& object)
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
}   // namespace f4m_140e25260

// @f4 0x140e252d0
// <lambda_1c552f97b833c82cd83e6324d861ccfc>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140e252e0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force_3(void* database, void** handle);

bool lambda_1c552f97_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_3(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140e252e0

// @f4 0x140e252f0
// <lambda_1c552f97b833c82cd83e6324d861ccfc>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140e25300 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force_3(void* apManager, void* apArg);

bool lambda_1c552f97(void* apArg)
{
	BSResource_EntryDB_Force_3(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140e25300

// @f4 0x140e25340
// <lambda_ae3f6e45c556226d6c1f3daa5d04d122>::operator()   aiprocess.h:1441
namespace f4m_140e25350 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_ae3f6e45_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140e25350

// @f4 0x140e25380
// <lambda_882a41971c06f259e3ba5da519e9b1d1>::operator()   aiprocess.h:1453
namespace f4m_140e25390 {
void BSTArray_Add_2(void* apArg1);

int lambda_882a4197_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_140e25390

// @f4 0x140e253e0
// <lambda_ffd01c547b9613769ee3e343aced68ec>::operator()   aiprocess.h:1441
namespace f4m_140e253f0 {
struct Form_140e253f0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140e253f0
{
    void* unk00;
};

void BSTArray_Add_2(void* collector, Form_140e253f0** form);

struct Functor_140e253f0
{
    const uint8_t* formType;
    Collector_140e253f0** collector;

    uint32_t operator()(Form_140e253f0** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_Add_2((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_ffd01c54_op_call(Functor_140e253f0* self, Form_140e253f0** form)
{
    return (*self)(form);
}
}   // namespace f4m_140e253f0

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

// @f4 0x140e256e0
// BSTArray<IDLE_REPLAY_DELAY,BSTSmallArrayHeapAllocator<16> >::Add   bstarray.inl:584
namespace f4m_140e256f0 {
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    __forceinline void* GetData() { return (capacityAndFlags & 0x80000000) ? static_cast<void*>(local) : heap; }
    __forceinline uint32_t GetCapacity() const { return capacityAndFlags & 0x7fffffff; }

    uint32_t capacityAndFlags;
    uint32_t unk04;
    union {
        void* heap;
        uint8_t local[N];
    };
};

inline void* operator new(size_t, void* where) { return where; }

struct HandlePair {
    uint64_t first;
    uint64_t second;
};

struct HandlePairList {
    uint32_t BSTArray_Add_3(const HandlePair* pair);

    BSTSmallArrayHeapAllocator<16> allocator;
    BSTArrayBase base;
};

// Appends a copy of pair; returns its index.
uint32_t HandlePairList::BSTArray_Add_3(const HandlePair* pair) {
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> > functor(&allocator);
    uint32_t index = base.AddUninitialized(functor, allocator.GetCapacity(), sizeof(HandlePair));
    if (index != 0xffffffff) {
        new (&static_cast<HandlePair*>(allocator.GetData())[index]) HandlePair(*pair);
    }
    return index;
}
}   // namespace f4m_140e256f0

// @f4 0x140e25760
// BSTArray<IDLE_REPLAY_DELAY,BSTSmallArrayHeapAllocator<16> >::AddUninitialized   bstarray.inl:731
namespace f4m_140e25770 {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x10>, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x10> > functor(this);
    return AddUninitialized(functor, oldCapacity, 16);
}
}   // namespace f4m_140e25770

// @f4 0x142aa78f0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142aa7900 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142aa7900

// @f4 0x142aa7920
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142aa7930 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142aa7930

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

// @f4 0x142aa7980
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142aa7990 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142aa7990

// @f4 0x142aa7990
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142aa79a0 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142aa79a0

// @f4 0x142aa79a0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTrait   bsresourcestreamer.h:162
namespace f4m_142aa79b0 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142aa79b0

// @f4 0x142aa79b0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142aa79c0 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142aa79c0

// @f4 0x142aa79c0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142aa79d0 {
void destroy_MaxKeyValue_5();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142aa79d0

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

// @f4 0x142aa79e0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142aa79f0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142aa79f0

// @f4 0x142aa7a00
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142aa7a10 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142aa7a10

// @f4 0x142aa7a20
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142aa7a30 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142aa7a30

// @f4 0x142aa7a30
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142aa7a40 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142aa7a40

// @f4 0x142aa7a50
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142aa7a60 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142aa7a60

// @f4 0x142aa7a70
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142aa7a80 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142aa7a80

// @f4 0x142aa7a90
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142aa7aa0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142aa7aa0

// @f4 0x142aa7ab0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142aa7ac0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142aa7ac0

// @f4 0x142aa7ad0
// `dynamic initializer for 'fsAttackRelease''   actorstatemanager.cpp:37
namespace f4m_142aa7ae0 {
class BSFixedString;

extern BSFixedString fsAttackRelease_f;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_fsAttackRelease();

// src: The initializer's string literal supplies the name.
void InitializeAttackReleaseFixedString()
{
    BSFixedString_ctor(&fsAttackRelease_f, "attackRelease");
    atexit_f(destroy_fsAttackRelease);
}
}   // namespace f4m_142aa7ae0

// @f4 0x142aa7b00
// `dynamic initializer for 'fsAttackStartAuto''   actorstatemanager.cpp:38
namespace f4m_142aa7b10 {
class BSFixedString;

extern BSFixedString fsAttackStartAuto_f;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_fsAttackStartAuto();

// src: The initializer's string literal supplies the name.
void InitializeAttackStartAutoFixedString()
{
    BSFixedString_ctor(&fsAttackStartAuto_f, "attackStartAuto");
    atexit_f(destroy_fsAttackStartAuto);
}
}   // namespace f4m_142aa7b10

// @f4 0x142aa7b30
// `dynamic initializer for 'fsAttackStartAutoOver''   actorstatemanager.cpp:39
namespace f4m_142aa7b40 {
class BSFixedString;

extern BSFixedString fsAttackStartAutoOver_f;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_fsAttackStartAutoOver();

// src: The initializer's string literal supplies the name.
void InitializeAttackStartAutoOverFixedString()
{
    BSFixedString_ctor(&fsAttackStartAutoOver_f, "attackStartAutoOver");
    atexit_f(destroy_fsAttackStartAutoOver);
}
}   // namespace f4m_142aa7b40

// @f4 0x142aa7b60
// `dynamic initializer for 'fsBowAttackStart''   actorstatemanager.cpp:42
namespace f4m_142aa7b70 {
class BSFixedString;

extern BSFixedString fsBowAttackStart_f;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_fsBowAttackStart();

// src: The initializer's string literal supplies the name.
void InitializeBowAttackStartFixedString()
{
    BSFixedString_ctor(&fsBowAttackStart_f, "bowAttackStart");
    atexit_f(destroy_fsBowAttackStart);
}
}   // namespace f4m_142aa7b70

// @f4 0x142aa7b90
// `dynamic initializer for 'fsReloadStart''   actorstatemanager.cpp:43
namespace f4m_142aa7ba0 {
class BSFixedString;

extern BSFixedString fsReloadStart_f;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_fsReloadStart();

// src: The initializer's string literal supplies the name.
void InitializeReloadStartFixedString()
{
    BSFixedString_ctor(&fsReloadStart_f, "reloadStart");
    atexit_f(destroy_fsReloadStart);
}
}   // namespace f4m_142aa7ba0

// @f4 0x142aa7bc0
// `dynamic initializer for 'fsblockStart''   actorstatemanager.cpp:40
namespace f4m_142aa7bd0 {
class BSFixedString;

extern BSFixedString fsblockStart_f;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_fsblockStart();

// src: The initializer's string literal supplies the name.
void InitializeBlockStartFixedString()
{
    BSFixedString_ctor(&fsblockStart_f, "blockStart");
    atexit_f(destroy_fsblockStart);
}
}   // namespace f4m_142aa7bd0

// @f4 0x142aa7bf0
// `dynamic initializer for 'fsblockStop''   actorstatemanager.cpp:41
namespace f4m_142aa7c00 {
class BSFixedString;

extern BSFixedString fsblockStop_f;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_fsblockStop();

// src: The initializer's string literal supplies the name.
void InitializeBlockStopFixedString()
{
    BSFixedString_ctor(&fsblockStop_f, "blockStop");
    atexit_f(destroy_fsblockStop);
}
}   // namespace f4m_142aa7c00

// @f4 0x142aa7c20
// `dynamic initializer for 'fspa_KillingBlow''   actorstatemanager.cpp:36
namespace f4m_142aa7c30 {
class BSFixedString;

extern BSFixedString fspa_KillingBlow_f;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_fspa_KillingBlow();

// src: The initializer's string literal supplies the name.
void InitializePaKillingBlowFixedString()
{
    BSFixedString_ctor(&fspa_KillingBlow_f, "pa_KillingBlow");
    atexit_f(destroy_fspa_KillingBlow);
}
}   // namespace f4m_142aa7c30

// @f4 0x142aa7c50
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142aa7c60 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ac73d4;
extern float DAT_145ac73d8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145ac73d4 = fBS2HkScaleSC_f;
	DAT_145ac73d8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142aa7c60

// @f4 0x142aa7c80
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142aa7c90 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ac73c4;
extern float DAT_145ac73c8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145ac73c4 = fHk2BSScaleSC;
	DAT_145ac73c8 = fHk2BSScaleSC;
}
}   // namespace f4m_142aa7c90

// @f4 0x142bdf250
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bdf260 {
// Object whose low 10 bits of the count at 0x08 are its references (BSHandleRefObject).
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    long refCountAndFlags;  // 0x08

    void DecRef()
    {
        if ((_InterlockedDecrement(&refCountAndFlags) & 0x3ff) == 0)
            DeleteThis();
    }
};

// One slot of the handle table: the object and its handle bits.
struct HandleEntry
{
    BSHandleRefObject* object;
    uint64_t handleBits;  // 0x08

    ~HandleEntry()
    {
        if (object)
            object->DecRef();
    }
};

extern HandleEntry DAT_1438cd038[0x200000];

// At-exit destructor of the handle table: releases every slot, last to first.
void destroy_HandleEntries()
{
    int i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        entry->~HandleEntry();
    }
}
}   // namespace f4m_142bdf260

// @f4 0x142bdf2b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bdf2c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bdf2c0

// @f4 0x142bdf2c0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bdf2d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bdf2d0

// @f4 0x142bdf2d0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::D
namespace f4m_142bdf2e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bdf2e0

// @f4 0x142bdf2e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bdf2f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bdf2f0

// @f4 0x142bdf2f0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bdf300 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bdf300

// @f4 0x142bdf300
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureD
namespace f4m_142bdf310 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bdf310

// @f4 0x142bdf310
// `dynamic atexit destructor for 'fsAttackRelease''
namespace f4m_142bdf320 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char fsAttackRelease_f;
void BSFixedString_dtor(void *object);

void destroy_fsAttackRelease() { BSFixedString_dtor(&fsAttackRelease_f); }
}   // namespace f4m_142bdf320

// @f4 0x142bdf320
// `dynamic atexit destructor for 'fsAttackStartAuto''
namespace f4m_142bdf330 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char fsAttackStartAuto_f;
void BSFixedString_dtor(void *object);

void destroy_fsAttackStartAuto() { BSFixedString_dtor(&fsAttackStartAuto_f); }
}   // namespace f4m_142bdf330

// @f4 0x142bdf330
// `dynamic atexit destructor for 'fsAttackStartAutoOver''
namespace f4m_142bdf340 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char fsAttackStartAutoOver_f;
void BSFixedString_dtor(void *object);

void destroy_fsAttackStartAutoOver() { BSFixedString_dtor(&fsAttackStartAutoOver_f); }
}   // namespace f4m_142bdf340

// @f4 0x142bdf340
// `dynamic atexit destructor for 'fsBowAttackStart''
namespace f4m_142bdf350 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char fsBowAttackStart_f;
void BSFixedString_dtor(void *object);

void destroy_fsBowAttackStart() { BSFixedString_dtor(&fsBowAttackStart_f); }
}   // namespace f4m_142bdf350

// @f4 0x142bdf350
// `dynamic atexit destructor for 'fsReloadStart''
namespace f4m_142bdf360 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char fsReloadStart_f;
void BSFixedString_dtor(void *object);

void destroy_fsReloadStart() { BSFixedString_dtor(&fsReloadStart_f); }
}   // namespace f4m_142bdf360

// @f4 0x142bdf360
// `dynamic atexit destructor for 'fsblockStart''
namespace f4m_142bdf370 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char fsblockStart_f;
void BSFixedString_dtor(void *object);

void destroy_fsblockStart() { BSFixedString_dtor(&fsblockStart_f); }
}   // namespace f4m_142bdf370

// @f4 0x142bdf370
// `dynamic atexit destructor for 'fsblockStop''
namespace f4m_142bdf380 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char fsblockStop_f;
void BSFixedString_dtor(void *object);

void destroy_fsblockStop() { BSFixedString_dtor(&fsblockStop_f); }
}   // namespace f4m_142bdf380

// @f4 0x142bdf380
// `dynamic atexit destructor for 'fspa_KillingBlow''
namespace f4m_142bdf390 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char fspa_KillingBlow_f;
void BSFixedString_dtor(void *object);

void destroy_fspa_KillingBlow() { BSFixedString_dtor(&fspa_KillingBlow_f); }
}   // namespace f4m_142bdf390
