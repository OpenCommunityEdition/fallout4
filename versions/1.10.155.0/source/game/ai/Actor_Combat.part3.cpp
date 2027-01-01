#include "f4_common.h"
#include "BSFixedString.h"
#include <math.h>
#include <xmmintrin.h>
#include "BSTArray.h"
#include <intrin.h>
#include "Actor.h"
#include "NiPoint3.h"
#include <float.h>

// @f4 0x140dfe670
// Actor::GetDamagePerSecond   actor_combat.cpp:3190
namespace f4m_140dfe680 {
extern const float DAT_142c4b1f4;

struct CachedValue {
    float ActorKnowledge_CalculateDamagePerSecond();
    float GetValue() const { return *reinterpret_cast<const float*>(reinterpret_cast<const uint8_t*>(this) + 0x20); }
};

struct ValueSource;

struct Actor {
    float CachedUtils_GetCachedDPS();
    CachedValue* Actor_CreateActorKnowledge(ValueSource* source);
    float Actor_CalculateDamagePerSecond(ValueSource* source);
    float Actor_GetDamagePerSecond(ValueSource* source);
};

// Returns the actor's value for the source: the cached value when set, otherwise it is computed.
float Actor::Actor_GetDamagePerSecond(ValueSource* source)
{
    float value;
    if (source) {
        CachedValue* cached = Actor_CreateActorKnowledge(source);
        if (cached) {
            value = cached->GetValue();
            if (value == DAT_142c4b1f4) {
                value = cached->ActorKnowledge_CalculateDamagePerSecond();
            }
        } else {
            value = Actor_CalculateDamagePerSecond(source);
        }
    } else {
        value = CachedUtils_GetCachedDPS();
    }
    return value;
}
}   // namespace f4m_140dfe680

// @f4 0x140dfea10
// Actor::CalculateCombatStrength   actor_combat.cpp:3277
namespace f4m_140dfea20 {
struct Item_140dfea20
{
    char pad00[0x20];
    float value;                // 0x20
};

struct Source_140dfea20
{
    char pad00[0xd8];
    uint64_t handle;            // 0xd8
};

class Curve_140dfea20
{
public:
    virtual void Slot0();
    virtual float Evaluate(uint64_t handle);
};

class Owner_140dfea20
{
public:
    float Actor_CalculateCombatStrength(void* key);

    Item_140dfea20* Actor_CreateActorKnowledge(void* key);
    float Actor_CalculateDamagePerSecond(void* key);
    float CachedUtils_GetCachedDPS();

    char pad00[0x58];
    Curve_140dfea20 curve;      // 0x58
};

extern float DAT_142c4b1f4;
Source_140dfea20* BSTSingletonImplicit_QInstance();
float ActorKnowledge_CalculateDamagePerSecond(Item_140dfea20* item);

float Owner_140dfea20::Actor_CalculateCombatStrength(void* key)
{
    float base;
    if (key)
    {
        Item_140dfea20* item = Actor_CreateActorKnowledge(key);
        if (item)
        {
            base = item->value;
            if (base == DAT_142c4b1f4)
                base = ActorKnowledge_CalculateDamagePerSecond(item);
        }
        else
        {
            base = Actor_CalculateDamagePerSecond(key);
        }
    }
    else
    {
        base = CachedUtils_GetCachedDPS();
    }
    Source_140dfea20* src = BSTSingletonImplicit_QInstance();
    return curve.Evaluate(src->handle) * base;
}
}   // namespace f4m_140dfea20

// @f4 0x140e00500
// Actor::CheckInCombat   actor_combat.cpp:3735
namespace f4m_140e00510 {
struct Object_140e00510
{
    char pad[0x300];
    uint32_t flags;

    bool IsLocked() const { return (flags >> 28) & 1; }
};

Object_140e00510* Actor_GetCharController(void* self);
float Actor_GetSpeedMult(void* self);
bool Actor_IsMovementAnimationDriven(void* self);

void Actor_CheckInCombat(void* self)
{
    Object_140e00510* object = Actor_GetCharController(self);
    if (object && !object->IsLocked())
    {
        if (Actor_GetSpeedMult(self) != 0.0f && !Actor_IsMovementAnimationDriven(self))
            object->flags &= ~0x4000;
        else
            object->flags |= 0x4000;
    }
}
}   // namespace f4m_140e00510

// @f4 0x140e011b0
// Actor::SetHitDirection   actor_combat.cpp:4710
namespace f4m_140e011c0 {
// src: PC_PDB_2019 0x140e011c0
extern const float DEG_360_f; // DEG_360
extern const float TWOPI_f; // TWOPI

class NiPoint3
{
public:
    float GetZAngleFromVector() const;
    float x, y, z;
};

class __declspec(align(16)) NiPoint3A
{
public:
    NiPoint3A(__m128 v) : m_v(v) {}
    NiPoint3A operator-(const NiPoint3A& rhs) const { return NiPoint3A(_mm_sub_ps(m_v, rhs.m_v)); }
    operator NiPoint3() const
    {
        NiPoint3 p;
        p.x = _mm_cvtss_f32(m_v);
        p.y = _mm_cvtss_f32(_mm_shuffle_ps(m_v, m_v, 0x55));
        p.z = _mm_cvtss_f32(_mm_shuffle_ps(m_v, m_v, 0xaa));
        return p;
    }
    __m128 m_v;
};

extern BSFixedString FixedStrings_strStaggerDirection; // staggerDirection
extern BSFixedString FixedStrings_strHitReactionDir; // iStaggerDirection

class IAnimationGraphManagerHolder
{
public:
    bool SetGraphVariable(const BSFixedString& arName, float afValue);
    bool IAnimationGraphManagerHolder_SetGraphVariable(const BSFixedString& arName, int aiValue); // SetGraphVariable(int)
};

class AIProcess
{
public:
    void AIProcess_SetStaggerDirection(float afMagnitude); // AIProcess::SetStaggerMagnitude
};

class TESObjectREFR
{
public:
    virtual void vf000();
    char pad08[0x40];
    IAnimationGraphManagerHolder kGraphHolder;  // +0x48
    char pad49[0x87];
    NiPoint3A kLocation;                        // +0xd0
};

class Actor : public TESObjectREFR
{
public:
    float GetHeading() const { return (*(float (**)(const Actor*))((*(char**)this) + 0x638))(this); } // slot 199
    void SetHitDirection(TESObjectREFR* apSource);
    char padE0[0x220];
    AIProcess* pCurrentProcess;                 // +0x300
};

void Actor::SetHitDirection(TESObjectREFR* apSource)
{
    AIProcess* pProcess = pCurrentProcess;
    if (pProcess)
    {
        float fDirection = 0.0f;
        if (apSource)
        {
            NiPoint3 vec = apSource->kLocation - kLocation;
            if (vec.x != 0.0f || vec.y != 0.0f)
            {
                float fAngle = vec.GetZAngleFromVector();
                fDirection = fmodf(GetHeading() - fAngle, DEG_360_f);
                if (fDirection < 0.0f)
                    fDirection += DEG_360_f;
                fDirection /= TWOPI_f;
            }
        }
        pProcess->AIProcess_SetStaggerDirection(fDirection);
        kGraphHolder.SetGraphVariable(FixedStrings_strStaggerDirection, fDirection);
        kGraphHolder.IAnimationGraphManagerHolder_SetGraphVariable(FixedStrings_strHitReactionDir, (int)(fDirection * 4.0f + 0.5f) % 4);
    }
}
}   // namespace f4m_140e011c0

// @f4 0x140e036f0
// Actor::DoMeleeAttack   actor_combat.cpp:919
namespace f4m_140e03700 {
// Actor::DoMeleeAttack  src: PDB 1.10.155
// Spends the attack's action points, picks the melee target (the VATS target, the melee target search or the
// object hit), runs the sweep attack perk entry point, applies the hit or the miss and fires the weapon event.

struct Actor;
struct TESObjectREFR;
struct TESForm;
struct TESNPC;
struct TESObjectWEAP;
struct ActorValueInfo;
struct AIProcess;
struct CombatController;
struct MagicItem;
struct ProcessLists;

// The reference count block of a reference (TESObjectREFR + 0x20).  src: PDB 1.10.155 (BSHandleRefObject)
struct BSHandleRefObject;
struct BSHandleRefObjectVtbl {
    void (*Destroy)(BSHandleRefObject* self);
    void (*DeleteThis)(BSHandleRefObject* self);
};
struct BSHandleRefObject {
    const BSHandleRefObjectVtbl* vtable;
    long refCount;

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
            vtable->DeleteThis(this);
    }
};

// The reference's virtual function table, as far as this function uses it.  src: PDB 1.10.155
struct ReferenceVtbl {
    void* earlierSlots[270];
    void (*StartPowerAttackCoolDown)(Actor* self);
};

struct TESObjectREFR {
    const ReferenceVtbl* vtable;     // 0x00
    char pad08[0x12];
    unsigned char formType;          // 0x1a
    char pad1b[0x05];
    BSHandleRefObject handleRefObject; // 0x20
};

struct ActorValueOwner;
struct ActorValueOwnerVtbl {
    void* slot0;
    float (*GetActorValue)(ActorValueOwner* self, ActorValueInfo* info);
    void* slots2to5[4];
    void (*ModActorValue)(ActorValueOwner* self, int modifier, ActorValueInfo* info, float delta);
};
struct ActorValueOwner {
    const ActorValueOwnerVtbl* vtable;
};

struct MagicTarget;
struct MagicTargetVtbl {
    void* slots0to3[4];
    bool (*IsInvulnerable)(MagicTarget* self);
};
struct MagicTarget {
    const MagicTargetVtbl* vtable;
};

struct Actor : TESObjectREFR {
    char pad30[0x28];
    ActorValueOwner actorValueOwner;      // 0x58  src: PDB 1.10.155
    char pad60[0xb0];
    MagicTarget magicTarget;              // 0x110 src: PDB 1.10.155
    char pad118[0x1e8];
    AIProcess* currentProcess;            // 0x300 src: PDB 1.10.155
    char pad308[0x20];
    CombatController* combatController;   // 0x328 src: PDB 1.10.155
    char pad330[0x50];
    unsigned int combatTargetHandle;      // 0x380 src: reasoned
};

struct BGSEquipIndex {
    unsigned int index;
};

struct BGSAttackData {
    char pad00[0x20];
    MagicItem* attackSpell;   // 0x20 src: PDB 1.10.155
    unsigned int flags;       // 0x28

    bool IsPowerAttack() const  // src: reasoned
    {
        return ((flags >> 2) & 1) != 0;
    }
};

struct TBO_InstanceData;
struct TBO_InstanceDataVtbl {
    void (*Destroy)(TBO_InstanceData* self, unsigned int deleteFlags);
};
struct TBO_InstanceData {
    const TBO_InstanceDataVtbl* vtable;
    long refCount;
};

// A weapon and its instance data.  src: PDB 1.10.155 (BGSObjectInstanceT<TESObjectWEAP>)
struct WeaponInstance {
    TESObjectWEAP* object;
    TBO_InstanceData* instanceData;

    void Release()
    {
        TBO_InstanceData* data = instanceData;
        if (data != nullptr && _InterlockedDecrement(&data->refCount) == 0)
            data->vtable->Destroy(data, 1);
    }
};

struct VATSCommand {
    char pad00[0x08];
    unsigned int targetHandle;  // 0x08
};

struct VATS {
    char pad00[0x40];
    int mode;                   // 0x40
    char pad44[0x54];
    Actor* attacker;            // 0x98
};

// A counted reference to a reference, released by hand.  src: PDB 1.10.155 (NiPointer<TESObjectREFR>)
struct ReferencePointer {
    TESObjectREFR* m_pObject;

    void Release()
    {
        if (m_pObject != nullptr) {
            BSHandleRefObject* refObject = &m_pObject->handleRefObject;
            refObject->DecRefCount();
        }
    }
};

struct BGSDefaultObjectManager {
    char pad00[0x20];
    TESForm* objects[64];
};

// Visits every high process actor that the sweep attack reaches.  src: PDB 1.10.155
struct SweepAttackFunctor {
    Actor* attacker;
    Actor* primaryTarget;
    BGSAttackData* attackData;
    BGSEquipIndex equipIndex;
    float reach;
};

class BSScrapArrayAllocator {
public:
    void* scrapHeap;
    void* data;
    unsigned int capacity;
};

// The projectiles the attack fired.  src: PDB 1.10.155 (BSScrapArray<NiPointer<Projectile> >)
struct ProjectileArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

struct WeaponFiredEvent {
    char data[0x18];
};

BGSAttackData** AIProcess_GetAttackData(AIProcess* process);
void Actor_GetCurrentItem(Actor* actor, WeaponInstance* out, BGSEquipIndex equipIndex);
ActorValueInfo* Actor_GetActionCostActorValue(Actor* actor);
float CombatFormulas_CalcAttackActionPointsDrain(ActorValueOwner* owner, BGSAttackData* attackData, WeaponInstance* weapon);
float Actor_GetRestoreActorValueRate(Actor* actor, ActorValueInfo* info);
void AIProcess_SetRegenDelay(AIProcess* process, ActorValueInfo* info, float delay);
BGSDefaultObjectManager* BSTSingletonImplicit_QInstance_2();
void Actor_PerformAction(Actor* actor, TESForm* action, TESObjectREFR* target);
void SendHUDMessage_SendFlashMeterMessage(ActorValueInfo* info);
bool PowerArmor_QActorInPowerArmor(Actor* actor);
void PowerArmor_DrainPlayerBattery(float drain);
int TESObjectWEAP_GetSoundLevelValue(TESObjectWEAP* weapon, TBO_InstanceData* instanceData);
TESNPC* Actor_GetNPC(Actor* actor);
int TESNPC_GetSoundLevelValue(TESNPC* npc);
void Actor_SetActionSoundValue(Actor* actor, int soundLevel);
bool VATS_GetCurrentAction(VATS* vats, VATSCommand** command);
void BSPointerHandleManagerInterface_GetSmartPointer(unsigned int* handle, TESObjectREFR** out);
void BSTSmartPointerIntrusiveRefCount_Release(VATSCommand* command);
Actor* Actor_FindMeleeTarget(Actor* actor, WeaponInstance* weapon);
bool Actor_GetGhost(Actor* actor);
Actor* Actor_ObjectHit(Actor* actor, BGSEquipIndex equipIndex);
unsigned int* TESObjectREFR_GetHandle(TESObjectREFR* ref, unsigned int* out);
void BGSEntryPoint_HandleEntryPoint(int entryPoint, Actor* actor, WeaponInstance* weapon, float* value);
float Actor_GetAttackReach(Actor* actor, WeaponInstance* weapon);
void ProcessLists_ForHighProcessArray(ProcessLists* lists, SweepAttackFunctor* functor);
void Actor_CombatHit(Actor* actor, Actor* target, BGSEquipIndex equipIndex, void* hitData);
void Actor_DispelAlteredStates(Actor* actor, int archetype);
void Actor_DoCombatSpellApply(Actor* actor, MagicItem* spell, TESObjectREFR* target);
void CombatController_PerformedMeleeAttack(CombatController* controller, Actor* target);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* functor, unsigned int count, unsigned int itemSize);
struct ReferencePointer;
void WeaponFiredEvent_ctor(WeaponFiredEvent* event, WeaponInstance* weapon, ReferencePointer* firingActor, ProjectileArray* projectiles);
void TESObjectWEAP_SendWeaponFiredEvent(WeaponFiredEvent* event);
void WeaponFiredEvent_dtor(WeaponFiredEvent* event);
void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator* allocator);
void BSTArrayBase_dtor(BSTArrayBase* base);

extern float DAT_14372c618;          // fPowerArmorPowerDrainPerMeleeAttack  src: PDB 1.10.155
extern Actor* TESObjectREFR_pPlayerRefr;         // the player  src: PDB 1.10.155
extern VATS* DAT_1458e2a30;          // src: PDB 1.10.155
extern ProcessLists* DAT_1458cee98;  // src: PDB 1.10.155
extern TESForm* DAT_1459dbf80;       // ActionAttackMissed  src: PDB 1.10.155

template <>
struct BSTArrayAllocatorFunctor<BSScrapArrayAllocator> : BSTArrayBase::IAllocatorFunctor {
    BSTArrayAllocatorFunctor(BSScrapArrayAllocator* allocator) : allocator(allocator) {}
    bool Allocate(unsigned int count, unsigned int itemSize);
    bool Reallocate(unsigned int minCount, unsigned int frontCount, unsigned int shiftCount, unsigned int backCount, unsigned int itemSize);
    void Deallocate();

    BSScrapArrayAllocator* allocator;
};

void Actor_DoMeleeAttack(Actor* actor, BGSEquipIndex equipIndex, bool inCombatAttack)
{
    if (actor->currentProcess == nullptr)
        return;

    BGSAttackData** attackData = AIProcess_GetAttackData(actor->currentProcess);
    WeaponInstance weapon;
    Actor_GetCurrentItem(actor, &weapon, equipIndex);

    if (*attackData != nullptr && !actor->magicTarget.vtable->IsInvulnerable(&actor->magicTarget)) {
        if ((*attackData)->IsPowerAttack())
            actor->vtable->StartPowerAttackCoolDown(actor);
        ActorValueInfo* costValue = Actor_GetActionCostActorValue(actor);
        float drain = CombatFormulas_CalcAttackActionPointsDrain(&actor->actorValueOwner, *attackData, &weapon);
        if (drain > 0.0f) {
            float before = actor->actorValueOwner.vtable->GetActorValue(&actor->actorValueOwner, costValue);
            actor->actorValueOwner.vtable->ModActorValue(&actor->actorValueOwner, 2, costValue, -drain);
            if (!(actor->actorValueOwner.vtable->GetActorValue(&actor->actorValueOwner, costValue) > 0.0f) && actor->currentProcess != nullptr) {
                float rate = Actor_GetRestoreActorValueRate(actor, costValue);
                AIProcess_SetRegenDelay(actor->currentProcess, costValue, (drain - before) / rate);
                Actor_PerformAction(actor, BSTSingletonImplicit_QInstance_2()->objects[39], nullptr);
                Actor_PerformAction(actor, BSTSingletonImplicit_QInstance_2()->objects[35], nullptr);
                Actor_PerformAction(actor, BSTSingletonImplicit_QInstance_2()->objects[42], nullptr);
                if (actor == TESObjectREFR_pPlayerRefr)
                    SendHUDMessage_SendFlashMeterMessage(costValue);
            }
        } else if (actor == TESObjectREFR_pPlayerRefr && PowerArmor_QActorInPowerArmor(actor)) {
            PowerArmor_DrainPlayerBattery(DAT_14372c618);
        }
    }

    int soundLevel;
    if (weapon.object != nullptr)
        soundLevel = TESObjectWEAP_GetSoundLevelValue(weapon.object, weapon.instanceData);
    else
        soundLevel = TESNPC_GetSoundLevelValue(Actor_GetNPC(actor));
    Actor_SetActionSoundValue(actor, soundLevel);

    if (inCombatAttack) {
        Actor* target = nullptr;
        if (DAT_1458e2a30->mode != 0 && DAT_1458e2a30->attacker != nullptr && actor == DAT_1458e2a30->attacker) {
            VATSCommand* command = nullptr;
            if (VATS_GetCurrentAction(DAT_1458e2a30, &command)) {
                TESObjectREFR* targetRef = nullptr;
                BSPointerHandleManagerInterface_GetSmartPointer(&command->targetHandle, &targetRef);
                if (targetRef != nullptr) {
                    BSHandleRefObject* targetRefCount = &targetRef->handleRefObject;
                    if (targetRef->formType == 0x41)
                        target = static_cast<Actor*>(targetRef);
                    targetRefCount->DecRefCount();
                }
            }
            BSTSmartPointerIntrusiveRefCount_Release(command);
        }
        if (target == nullptr && DAT_1458e2a30->mode == 0)
            target = Actor_FindMeleeTarget(actor, &weapon);
        if (target == nullptr || Actor_GetGhost(target)) {
            target = Actor_ObjectHit(actor, equipIndex);
            if (actor != TESObjectREFR_pPlayerRefr && target != nullptr) {
                unsigned int combatTarget = actor->combatTargetHandle;
                unsigned int targetHandle;
                if (*TESObjectREFR_GetHandle(target, &targetHandle) != combatTarget)
                    target = nullptr;
            }
        }
        if (target != nullptr && (Actor_GetGhost(target) || target == actor))
            target = nullptr;

        float sweep = 0.0f;
        BGSEntryPoint_HandleEntryPoint(50, actor, &weapon, &sweep);
        if (sweep != 0.0f) {
            SweepAttackFunctor visitor;
            visitor.attackData = *attackData;
            visitor.equipIndex = equipIndex;
            visitor.attacker = actor;
            visitor.primaryTarget = target;
            {
                WeaponInstance currentWeapon;
                Actor_GetCurrentItem(actor, &currentWeapon, equipIndex);
                visitor.reach = Actor_GetAttackReach(actor, &currentWeapon);
                currentWeapon.Release();
            }
            ProcessLists_ForHighProcessArray(DAT_1458cee98, &visitor);
        }

        if (target != nullptr) {
            Actor_CombatHit(actor, target, equipIndex, nullptr);
            Actor_DispelAlteredStates(actor, -1);
        } else {
            Actor_PerformAction(actor, DAT_1459dbf80, nullptr);
            if (*attackData != nullptr && (*attackData)->attackSpell != nullptr)
                Actor_DoCombatSpellApply(actor, (*attackData)->attackSpell, nullptr);
        }
        if (actor->combatController != nullptr)
            CombatController_PerformedMeleeAttack(actor->combatController, target);

        ProjectileArray projectiles;
        projectiles.allocator.scrapHeap = nullptr;
        projectiles.allocator.data = nullptr;
        projectiles.allocator.capacity = 0;
        BSTArrayBase_ctor(&projectiles.base);
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&projectiles.allocator);
        BSTArrayBase_InitialReserve(&projectiles.base, &functor, 0, 8);

        WeaponFiredEvent firedEvent;
        ReferencePointer firingActor;
        firingActor.m_pObject = actor;
        _InterlockedIncrement(&actor->handleRefObject.refCount);
        WeaponFiredEvent_ctor(&firedEvent, &weapon, &firingActor, &projectiles);
        firingActor.Release();
        TESObjectWEAP_SendWeaponFiredEvent(&firedEvent);
        WeaponFiredEvent_dtor(&firedEvent);

        if (projectiles.allocator.data != nullptr) {
            TESObjectREFR** fired = static_cast<TESObjectREFR**>(projectiles.allocator.data);
            unsigned int count = projectiles.base.size;
            for (unsigned int i = 0; i < count; ++i) {
                if (fired[i] != nullptr)
                    fired[i]->handleRefObject.DecRefCount();
            }
            BSScrapArrayAllocator_Deallocate(&projectiles.allocator);
            projectiles.base.size = 0;
        }
        BSTArrayBase_dtor(&projectiles.base);
    }
    weapon.Release();
}
}   // namespace f4m_140e03700

// @f4 0x140e03c40
// Actor::WouldKill   actor_combat.cpp:540
namespace f4m_140e03c50 {
struct Data_140e03c50
{
    uint8_t unk00[0xd8];
    void*   key; // 0xd8
};

// An embedded evaluator: slot 1 returns a value for a key.
struct Evaluator_140e03c50
{
    virtual void  unk00();
    virtual float Evaluate(void* key); // slot 1
};

struct Object_140e03c50;
Data_140e03c50* BSTSingletonImplicit_QInstance(Object_140e03c50* object);

struct Object_140e03c50
{
    bool Actor_WouldKill(float threshold);

    uint8_t             unk00[0x58];
    Evaluator_140e03c50 evaluator; // 0x58
};

// True when the evaluated value does not exceed the threshold.
bool Object_140e03c50::Actor_WouldKill(float threshold)
{
    Data_140e03c50* data = BSTSingletonImplicit_QInstance(this);
    return evaluator.Evaluate(data->key) - threshold <= 0.0f;
}
}   // namespace f4m_140e03c50

// @f4 0x140e040b0
// Actor::CanUseCover   actor_combat.cpp:4350
namespace f4m_140e040c0 {
// src: PC_PDB_2019 0x140e040c0
// bool Actor::CanUseCover() const (Game/AI/Actor_Combat.cpp): an actor can use cover when its combat style allows
// it (a positive cover value) and it either has a height for stance 5 in its current process or can sneak.

// src: PC_PDB_2019 (TESCombatStyle, reduced)
class TESCombatStyle
{
public:
    char unk000[0xbc];
    float fCoverSearchDistanceMult;   // bc (reasoned name: the cover value of the combat style data)
};

// src: PC_PDB_2019 (ActorStance, reduced: three byte fields, the stance first)
class ActorStance
{
public:
    explicit ActorStance(unsigned char aeStance) : eStance(aeStance), eSubStance(0), bFlag(0) {}

    unsigned char eStance;      // 00
    unsigned char eSubStance;   // 01
    unsigned char bFlag;        // 02
};

// src: PC_PDB_2019 (AIProcess, reduced)
class AIProcess
{
public:
    float GetStanceHeight(const ActorStance& arStance) const;
};

// src: PC_PDB_2019 (Actor, reduced)
class Actor
{
public:
    TESCombatStyle* GetCombatStyle() const;
    bool CanSneak() const;
    bool CanUseCover() const;

    char unk000[0x300];
    AIProcess* pCurrentProcess;   // 300
};

bool Actor::CanUseCover() const
{
    return GetCombatStyle()->fCoverSearchDistanceMult > 0.0f &&
           ((pCurrentProcess && pCurrentProcess->GetStanceHeight(ActorStance(5)) > 0.0f) || CanSneak());
}
}   // namespace f4m_140e040c0

// @f4 0x140e04cd0
// Actor::GetStanceLocationOffset   actor_combat.cpp:4581
namespace f4m_140e04ce0 {
// src: PDB 1.10.155
struct ActorStance {
    unsigned char ucStance;
    unsigned char ucStanceModifier;
    bool bMirrored;
};

// src: PDB 1.10.155
struct AnimationStanceNodeLocationData {
    NiPoint3 NodeLocationArray[1];
};


extern const NiPoint3 NiPoint3_ZERO;  // NiPoint3::ZERO
extern const float DAT_142c4b1f0;     // -1.0f
extern const float DAT_142c48d60;     // 1.0f

uint32_t GetStanceKey(unsigned char stance, unsigned char stanceModifier);
AnimationStanceNodeLocationData* AIProcess_GetNodeLocationData(AIProcess* process, uint32_t stanceKey);

// Actor::GetStanceLocationOffset: the stance bone offset for one stance location,
// mirrored on the character's local x when the stance is mirrored.
bool Actor_GetStanceLocationOffset(Actor* actor, unsigned int aeStanceLocation, const ActorStance* arStance,
                   NiPoint3* arStanceLocationOffset) {
    bool result = false;
    if (actor->pCurrentProcess != nullptr) {
        uint32_t stanceKey = GetStanceKey(arStance->ucStance, arStance->ucStanceModifier);
        AnimationStanceNodeLocationData* nodeLocationData = AIProcess_GetNodeLocationData(actor->pCurrentProcess, stanceKey);
        if (nodeLocationData != nullptr) {
            float x = nodeLocationData->NodeLocationArray[aeStanceLocation].x;
            if (!(x == NiPoint3_ZERO.x
                  && NiPoint3_ZERO.y == nodeLocationData->NodeLocationArray[aeStanceLocation].y
                  && NiPoint3_ZERO.z == nodeLocationData->NodeLocationArray[aeStanceLocation].z)) {
                arStanceLocationOffset->x = x;
                arStanceLocationOffset->y = nodeLocationData->NodeLocationArray[aeStanceLocation].y;
                arStanceLocationOffset->z = nodeLocationData->NodeLocationArray[aeStanceLocation].z;
                if (arStance->bMirrored) {
                    arStanceLocationOffset->x = DAT_142c4b1f0 * x;
                } else {
                    arStanceLocationOffset->x = DAT_142c48d60 * x;
                }
                return true;
            }
        }
    }
    return result;
}
}   // namespace f4m_140e04ce0

// @f4 0x140e0d700
// ActorKnowledge::GetDamagePerSecond   actorknowledge.h:56
namespace f4m_140e0d710 {
class ActorKnowledge
{
public:
    float GetDamagePerSecond();  // src: PC_PDB_2019 0x140e0d710
protected:
    float CalculateDamagePerSecond();  // src: PC_PDB_2019 0x140f5df50
private:
    char pad0[0x20];
    float fDamagePerSecond;
};

float ActorKnowledge::GetDamagePerSecond()
{
    float result = this->fDamagePerSecond;
    if (result == -FLT_MAX)
        return this->CalculateDamagePerSecond();
    return result;
}
}   // namespace f4m_140e0d710
