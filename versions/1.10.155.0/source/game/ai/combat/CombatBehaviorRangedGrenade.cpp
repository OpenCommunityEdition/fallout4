#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <windows.h>
#include <intrin.h>
#include <emmintrin.h>
#include "Setting.h"
#include <float.h>
#include "Actor.h"
#include "BSScrapArray.h"
#include <new>
#include <string.h>
#include "TESForm.h"
#include "NiPoint3.h"
#include "BSFixedString.h"

// @f4 0x140886e10
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_140886e20 {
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
}   // namespace f4m_140886e20

// @f4 0x140886e30
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_140886e40 {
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
}   // namespace f4m_140886e40

// @f4 0x140886e70
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_140886e80 {
// src: reasoned name. A 32-bit handle or value wrapper.
struct Handle32 {
    Handle32& lambda_3917b636_ctor(const Handle32& other);

    uint32_t value;  // 00
};

// Copies the other's value (one instance of the wrapper's assignment).
Handle32& Handle32::lambda_3917b636_ctor(const Handle32& other)
{
    value = other.value;
    return *this;
}
}   // namespace f4m_140886e80

// @f4 0x140886e80
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140886e90 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1458cd0a0;  // the host singleton

void BSResource_Streamer_RescheduleEntry(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_3917b636_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140886e90

// @f4 0x140886ed0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140886ee0 {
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
}   // namespace f4m_140886ee0

// @f4 0x140886f20
// CombatBehaviorContextGrenade::CombatBehaviorContextGrenade   combatbehaviorrangedgrenade.cpp:97
namespace f4m_140886f30 {
struct Object;

struct Member1_Object
{
	char data[0x7];
};

struct Member10_Object
{
	char data[0x10];
};

struct Object
{
	char pad00[0x1];
	Member1_Object k1;
	unsigned __int64 u8;
	Member10_Object k10;
	unsigned int u20;
	char pad24[0x4];
	unsigned int u28;
};

void CombatStaticBlackboard_ctor();
void CombatBehaviorEventSink_ctor(void*);
void BGSObjectInstance_ctor(void*, unsigned int, unsigned int);

Object* CombatBehaviorContextGrenade_ctor(Object* apThis)
{
	CombatStaticBlackboard_ctor();
	CombatBehaviorEventSink_ctor(&apThis->k1);
	apThis->u8 = 0;
	BGSObjectInstance_ctor(&apThis->k10, 0, 0);
	apThis->u20 = 0xffffffff;
	apThis->u28 = 0xff7fffff;
	return apThis;
}
}   // namespace f4m_140886f30

// @f4 0x1408874e0
// CombatBehaviorContextGrenade::CheckShouldThrow   combatbehaviorrangedgrenade.cpp:163
namespace f4m_1408874f0 {
class Actor;
class CombatProjectileAimController;
class TESObjectWEAP;
extern float AITimer_fTimer;

// src: reasoned layouts for the members accessed by the grenade behavior.
class AITimeStamp {
public:
    float GetElapsedTime() const { return AITimer_fTimer - fTime; }

private:
    float fTime;
};

template <class T>
class CombatBlackboardKey;

class CombatBlackboard {
public:
    template <class T>
    T GetValue(const CombatBlackboardKey<T>& key) const; // src: PC_PDB_2019 0x14088a390
};

class CombatState {
public:
    float GetUnreachableTargetDistance(Actor* target) const; // src: PC_PDB_2019 0x14108e920
};

class CombatGroup {
public:
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    CombatBlackboard* blackboard;
};

class CombatController {
public:
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    CombatGroup* group;
    CombatState* state;
};

class CombatBehaviorController {
public:
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    CombatController* combatController;
};

class CombatBehaviorThread {
public:
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    CombatBehaviorController* behaviorController;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
extern CombatBlackboardKey<AITimeStamp> LastGrenadeThrowTimeStampKey_f;

// src: PC_PDB_2019 game setting symbols
extern SettingT<GameSettingCollection> fCombatRangedGrenadeThrowDelay;
extern SettingT<GameSettingCollection> fCombatRangedGrenadeThrowGroupDelay;
extern SettingT<GameSettingCollection> fCombatRangedGrenadeThrowUnreachableDelay;

template <class T>
class NiPointer {
    T* ptr;
};

template <class T>
class BGSObjectInstanceT {
    T* object;
    void* instanceData;
};

struct BGSEquipIndex {
    uint32_t index;
};

template <class T>
class CombatBehaviorContext {};

class CombatSuppressiveFireRequest;

template <class Context, class Event>
class CombatBehaviorEventSink {};

// src: PC_PDB_2019 0x1408874f0
class CombatBehaviorContextGrenade
    : public CombatBehaviorContext<CombatBehaviorContextGrenade>,
      public CombatBehaviorEventSink<CombatBehaviorContextGrenade, CombatSuppressiveFireRequest> {
public:
    bool CheckShouldThrow() const;

private:
    NiPointer<CombatProjectileAimController> spAimController;
    BGSObjectInstanceT<TESObjectWEAP> Weapon;
    BGSEquipIndex EquipIndex;
    float fExplosionRadius;
    AITimeStamp fLastThrowTimeStamp;
};

// src: PC_PDB_2019 0x1408874f0
bool CombatBehaviorContextGrenade::CheckShouldThrow() const
{
    bool shouldThrow = false;
    const CombatController* controller = CombatBehaviorController_pCurrentThread->behaviorController->combatController;
    const CombatState* combatState = controller->state;
    const auto getUnreachableTargetDistance = &CombatState::GetUnreachableTargetDistance;
    float unreachableDistance = (combatState->*getUnreachableTargetDistance)(nullptr);
    float throwDelay = unreachableDistance > 0.0f ? fCombatRangedGrenadeThrowUnreachableDelay.uValue.f
                                                  : fCombatRangedGrenadeThrowDelay.uValue.f;

    AITimeStamp lastThrowTime = fLastThrowTimeStamp;
    if (lastThrowTime.GetElapsedTime() >= throwDelay)
    {
        float groupDelay = fCombatRangedGrenadeThrowGroupDelay.uValue.f;
        if (throwDelay >= groupDelay)
            throwDelay = groupDelay;

        const CombatBlackboard* blackboard = CombatBehaviorController_pCurrentThread->behaviorController->combatController->group->blackboard;
        if (blackboard->GetValue(LastGrenadeThrowTimeStampKey_f).GetElapsedTime() >= throwDelay)
            shouldThrow = true;
    }
    return shouldThrow;
}
}   // namespace f4m_1408874f0

// @f4 0x140887670
// CombatBehaviorContextGrenade::CalcThrowChance   combatbehaviorrangedgrenade.cpp:202
namespace f4m_140887680 {
struct HandleBase {
  virtual ~HandleBase();
  virtual void destroy();
  volatile long count;
  void release() {
    if (!(_InterlockedDecrement(&count) & 0x3ff))
      destroy();
  }
};
class Actor {
public:
  char objectData[0x20];
  HandleBase handle;
  char referenceAndActorState[0x134 - 0x30];
  unsigned actorFlags;
};

extern bool BSPointerHandleManagerInterface_GetSmartPointer(const unsigned &, Actor *&);

extern float AITimer_fTimer;
struct AITimeStamp {
  float fTime;
  bool IsValid() const { return fTime > -FLT_MAX; }
  float GetElapsedTime() const { return AITimer_fTimer - fTime; }
};
struct CombatController {
  char behaviorState[0x68];
  unsigned hAttacker, hTarget;
  char timeState[0x88 - 0x70];
  AITimeStamp StartTimeStamp;
  char actorState[0x178 - 0x8c];
  Actor *spCachedAttacker, *spCachedTarget;
};
struct CombatBehaviorController {
  char state[0x68];
  CombatController *pCombatController;
};
struct CombatBehaviorThread {
  char stackAndExecutionState[0x158];
  CombatBehaviorController *pController;
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;
struct ActorHandle {
  unsigned value;
  ActorHandle(unsigned v) : value(v) {}
  ActorHandle(const ActorHandle &h) : value(h.value) {}
  operator unsigned() const { return value; }
};
extern const ActorHandle BSUntypedPointerHandle_hNull;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *a, const ActorHandle &h)
      : direct(a), handle(a ? BSUntypedPointerHandle_hNull : h) {}
};

struct ActorRef {
  Actor *held;
  Actor *actor;
  ActorRef(const ActorSource &source) : held(0) {
    if (source.handle) {
      BSPointerHandleManagerInterface_GetSmartPointer(source.handle.value, held);
      actor = held;
    } else
      actor = source.direct;
  }
};

extern SettingT<GameSettingCollection> fCombatRangedGrenadeThrowChanceMultMin;
extern SettingT<GameSettingCollection> fCombatRangedGrenadeThrowChanceMultMax;
extern SettingT<GameSettingCollection> fCombatRangedGrenadeThrowChanceMultInitial;
extern SettingT<GameSettingCollection> fCombatRangedGrenadeThrowChanceMultTimeMin;
extern SettingT<GameSettingCollection> fCombatRangedGrenadeThrowChanceMultTimeMax;
extern SettingT<GameSettingCollection> fCombatRangedGrenadeThrowChanceMultCover;
extern SettingT<GameSettingCollection> fCombatRangedGrenadeThrowChanceMultSuppressing;
extern SettingT<GameSettingCollection> fCombatRangedGrenadeThrowChanceMultLimited;

extern float CombatAIFormulas_CalcRangedGrenadeThrowChance(Actor *apActor);
class CombatTacticalUtilities {
public:
  static bool IsSuppressing(Actor *apActor);
};
class TESObjectWEAP;
template <class T> class BGSObjectInstanceT {
public:
  void *pObject;
  void *spInstanceData;
};
extern bool Actor_ShouldUseAmmo(Actor *self, const BGSObjectInstanceT<TESObjectWEAP> &arWeapon);
extern float CombatAIFormulas_Interpolate(float afValue, float afInputRangeMin, float afInputRangeMax,
                           float afOutputRangeMin, float afOutputRangeMax);


class CombatProjectileAimController;
class CombatBehaviorContextGrenade {
public:
  void *vtable;
  CombatProjectileAimController *spAimController;
  BGSObjectInstanceT<TESObjectWEAP> Weapon;
  unsigned EquipIndex;
  float fExplosionRadius;
  AITimeStamp fLastThrowTimeStamp;
  float CalcThrowChance() const;
};

// src: PC_PDB_2019 0x140887680
float CombatBehaviorContextGrenade::CalcThrowChance() const {
  CombatController *state = CombatBehaviorController_pCurrentThread->pController->pCombatController;
  ActorRef spattacker(
      ActorSource(state->spCachedAttacker, ActorHandle(state->hAttacker)));
  Actor *retained = spattacker.held;
  Actor *attacker = spattacker.actor;
  float fBaseChance = CombatAIFormulas_CalcRangedGrenadeThrowChance(attacker);
  float fElapsed =
      fLastThrowTimeStamp.IsValid()
          ? fLastThrowTimeStamp.GetElapsedTime()
          : CombatBehaviorController_pCurrentThread->pController->pCombatController->StartTimeStamp
                .GetElapsedTime();
  float fChance = CombatAIFormulas_Interpolate(fElapsed,
                    fCombatRangedGrenadeThrowChanceMultTimeMin.uValue.f,
                    fCombatRangedGrenadeThrowChanceMultTimeMax.uValue.f,
                    fLastThrowTimeStamp.IsValid()
                        ? fCombatRangedGrenadeThrowChanceMultMin.uValue.f
                        : fCombatRangedGrenadeThrowChanceMultInitial.uValue.f,
                    fCombatRangedGrenadeThrowChanceMultMax.uValue.f) * fBaseChance;
  fChance *= ((attacker->actorFlags >> 11) & 7) - 2 <= 3 ? fCombatRangedGrenadeThrowChanceMultCover.uValue.f : 1.0f;
  fChance *= CombatTacticalUtilities::IsSuppressing(attacker) ? fCombatRangedGrenadeThrowChanceMultSuppressing.uValue.f : 1.0f;
  float fResult = (Actor_ShouldUseAmmo(attacker, Weapon) ? fCombatRangedGrenadeThrowChanceMultLimited.uValue.f : 1.0f) * fChance;
  if (retained)
    retained->handle.release();
  return fResult;
}
}   // namespace f4m_140887680

// @f4 0x140887b60
// CombatBehaviorContextGrenade::SaveGame   combatbehaviorrangedgrenade.cpp:254
namespace f4m_140887b70 {
extern "C" void CombatStaticBlackboard_SaveGame(void* self);
extern "C" void CombatObjectT_Save(void* self, void* a);
extern "C" void BGSObjectInstance_SaveGame(void* self, void* a);
extern "C" void BGSEquipIndex_SaveGame(void* self, void* a);
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t count);
extern "C" void AITimeStamp_SaveGame(void* self, void* a);

struct Cls_140887b70 {
    uint8_t unk00[8];
    void* unk08;
    uint8_t unk10[0x10];
    uint8_t unk20[4];
    float unk24;
    uint8_t unk28[8];
};

struct Dst_140887b70 {
    uint8_t unk00[8];
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" void CombatBehaviorContextGrenade_SaveGame(Cls_140887b70* self, Dst_140887b70* dst)
{
    CombatStaticBlackboard_SaveGame(self);
    CombatObjectT_Save(dst, self->unk08);
    BGSObjectInstance_SaveGame(&self->unk10, dst);
    BGSEquipIndex_SaveGame(&self->unk20, dst);

    uint32_t idx = dst->size + 4;
    float f = self->unk24;
    if (idx > dst->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(dst, idx);
    }
    *reinterpret_cast<float*>(dst->data + dst->size) = f;
    dst->size = idx;

    AITimeStamp_SaveGame(&self->unk28, dst);
}
}   // namespace f4m_140887b70

// @f4 0x140887c00
// CombatBehaviorContextGrenade::LoadGame   combatbehaviorrangedgrenade.cpp:267
namespace f4m_140887c10 {
// A save game being read.  src: PC_PDB_2019 BGSLoadGameBuffer
class BGSLoadGameBuffer {
public:
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiEndianSize);
};

// A save game being read, form by form.  src: PC_PDB_2019 BGSLoadFormBuffer
class BGSLoadFormBuffer : public BGSLoadGameBuffer {
};

class BGSSaveGameBuffer;

// A reference-counted object.  src: RTTI (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount));
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A counted reference.  src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}

    NiPointer& operator=(T* object)
    {
        T* old = m_pObject;
        if (old != object) {
            if (object) {
                object->IncRefCount();
            }
            m_pObject = object;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    T* m_pObject;
};

// src: PC_PDB_2019 (CombatObject)
class CombatObject : public NiRefObject {
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath : public CombatObject {
};

// src: PC_PDB_2019 (CombatObjectSaveLoadManager)
class CombatObjectSaveLoadManager;

// Saves and loads combat objects by their ids.  src: PC_PDB_2019 CombatObjectT
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT {
public:
    static Object* Load(LoadBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 (CombatProjectileAimController)
class CombatProjectileAimController : public CombatObject {
};

class TESForm;
class TESObjectWEAP;
class TBO_InstanceData;

// An object with its instance data.  src: PC_PDB_2019 BGSObjectInstance
class BGSObjectInstance {
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
};

// An object instance of one form type.  src: PC_PDB_2019 BGSObjectInstanceT
template <class T>
class BGSObjectInstanceT : public BGSObjectInstance {
};

// An equip slot index.  src: PC_PDB_2019 BGSEquipIndex
class BGSEquipIndex {
public:
    uint32_t uiIndex;
};

// A time on the combat AI clock.  src: PC_PDB_2019 AITimeStamp
class AITimeStamp {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    float fTimeStamp;
};

// Reads a four-byte value from a save game.  src: f4decomp_symbols.json (LoadFourByteField)
void LoadFourByteField(uint32_t& arValue, BGSLoadGameBuffer* apLoadGameBuffer);

// src: PC_PDB_2019 (CombatBehaviorContextBase)
class CombatBehaviorContextBase {
};

// The static blackboard data of a behavior context.  src: PC_PDB_2019 CombatBehaviorStaticBlackboardBase
template <class Context, class Base>
class CombatBehaviorStaticBlackboardBase : public Base {
};

// A blackboard of static members.  src: PC_PDB_2019 CombatStaticBlackboard
template <class Base>
class CombatStaticBlackboard : public Base {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 CombatBehaviorStaticBlackboard
template <class Context, class Base>
class CombatBehaviorStaticBlackboard : public CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<Context, Base> > {
};

// The base of a behavior context.  src: PC_PDB_2019 CombatBehaviorContext
template <class Context>
class CombatBehaviorContext : public CombatBehaviorStaticBlackboard<Context, CombatBehaviorContextBase> {
};

// src: PC_PDB_2019 (CombatSuppressiveFireRequest)
class CombatSuppressiveFireRequest;

// The event-sink base of a behavior.  src: PC_PDB_2019 CombatBehaviorEventSink
template <class Behavior, class Event>
class CombatBehaviorEventSink {
};

// The context of the grenade behaviors.  src: PC_PDB_2019 CombatBehaviorContextGrenade
class CombatBehaviorContextGrenade : public CombatBehaviorContext<CombatBehaviorContextGrenade>, public CombatBehaviorEventSink<CombatBehaviorContextGrenade, CombatSuppressiveFireRequest> {
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    NiPointer<CombatProjectileAimController> spAimController;
    BGSObjectInstanceT<TESObjectWEAP> Weapon;
    BGSEquipIndex EquipIndex;
    float fExplosionRadius;
    AITimeStamp fLastThrowTimeStamp;
};

// Reads the blackboard, the aim controller, the grenade and its throw state from a save game.  src: PC_PDB_2019 0x140887c10
void CombatBehaviorContextGrenade::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    CombatBehaviorContext<CombatBehaviorContextGrenade>::LoadGame(apLoadGameBuffer);
    spAimController = static_cast<CombatProjectileAimController*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    Weapon.LoadGame(apLoadGameBuffer);
    LoadFourByteField(EquipIndex.uiIndex, apLoadGameBuffer);
    apLoadGameBuffer->LoadDataEndian(&fExplosionRadius, sizeof(fExplosionRadius), sizeof(fExplosionRadius));
    fLastThrowTimeStamp.LoadGame(apLoadGameBuffer);
}
}   // namespace f4m_140887c10

// @f4 0x140887e20
// CombatBehaviorGrenadeThrow::Update   combatbehaviorrangedgrenade.cpp:299
namespace f4m_140887e30 {
// The weapon slot an attack state belongs to.  // src: PDB 1.10.155
struct BGSEquipIndex
{
    unsigned int uiIndex;
};

// src: PDB 1.10.155
enum ATTACK_STATE_ENUM
{
    ATTACK_STATE_NONE = 0x0,
    ATTACK_STATE_DRAW = 0x1,
    ATTACK_STATE_SWING = 0x2,
    ATTACK_STATE_HIT = 0x3,
    ATTACK_STATE_NEXT_ATTACK = 0x4,
    ATTACK_STATE_FOLLOW_THROUGH = 0x5,
    ATTACK_STATE_BASH = 0x6,
    ATTACK_STATE_BOW_DRAW = 0x8,
    ATTACK_STATE_BOW_ATTACHED = 0x9,
    ATTACK_STATE_BOW_DRAWN = 0xA,
    ATTACK_STATE_BOW_RELEASING = 0xB,
    ATTACK_STATE_BOW_RELEASED = 0xC,
    ATTACK_STATE_BOW_NEXT_ATTACK = 0xD,
    ATTACK_STATE_BOW_FOLLOW_THROUGH = 0xE,
    ATTACK_STATE_FIRE = 0xF,
    ATTACK_STATE_FIRING = 0x10,
    ATTACK_STATE_FIRED = 0x11,
    ATTACK_STATE_COUNT = 0x12
};

// src: PDB 1.10.155
template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

// Combat handle with its cached smart pointer, raw pointer and original target.  // src: reasoned
struct CombatHandlePtr
{
    Actor* spObject;
    Actor* pObject;
    Actor* savedAttacker;
    unsigned int handleBits;
};

// src: PDB 1.10.155
struct CombatBehaviorStack
{
    unsigned char* pBuffer;     // 0x00
    unsigned int uiBufferSize;  // 0x08
    unsigned int uiSize;        // 0x0c
};

// The small-array allocator of the stack frame array.  // src: PDB 1.10.155
struct BSTSmallArrayHeapAllocatorCore
{
    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union BSTSmallArrayBuffer
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// BSTTuple<CombatBehaviorTreeNode const *, unsigned int>  // src: PDB 1.10.155
struct CombatBehaviorStackFrame
{
    const void* pNode;
    unsigned int uiOffset;
    unsigned int uiPad;
};

// BSTSmallArray<BSTTuple<CombatBehaviorTreeNode const *, unsigned int>, 16>  // src: PDB 1.10.155
struct CombatBehaviorStackFrameArray
{
    BSTSmallArrayHeapAllocatorCore Allocator;                                             // 0x000
    unsigned char InternalStorage[0x108 - sizeof(BSTSmallArrayHeapAllocatorCore)];
    unsigned int uiSize;                                                                   // 0x108
};

struct CombatBehaviorThread;
struct CombatBehaviorController;

// A behaviour thread together with the stack index it was captured at.  // src: PDB 1.10.155
struct CombatBehaviorObjectPtr
{
    CombatBehaviorThread* pThread;   // 0x00
    union
    {
        unsigned int uiStackIndex;              // 0x08
        unsigned long long uiStackIndexAndPad;  // 0x08: carried with its padding as one value
    };
};

// src: PDB 1.10.155
struct CombatBehaviorThread
{
    CombatBehaviorStack Stack;                       // 0x000
    CombatBehaviorStackFrameArray StackFrameArray;   // 0x010
    unsigned int uiStackPosition;                    // 0x120
    unsigned int uiReserved;                         // 0x124
    CombatBehaviorObjectPtr ContextPtr;              // 0x128
    const void* pCurrentNode;                        // 0x138
    const void* pPreviousNode;                       // 0x140
    unsigned int eStatus;                            // 0x148
    unsigned int eState;                             // 0x14c
    unsigned int uiFlags;                            // 0x150
    unsigned int uiThreadID;                         // 0x154
    CombatBehaviorController* pController;           // 0x158
};

// src: PDB 1.10.155
class CombatController
{
public:
    unsigned char pad000[0x68];
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hAttacker;   // 0x68
    unsigned char pad06c[0x178 - 0x6c];
    NiPointer<Actor> spCachedAttacker;                                 // 0x178
};

// src: PDB 1.10.155
struct CombatBehaviorController
{
    unsigned char pad00[0x68];
    CombatController* pCombatController;   // 0x68
};

// The grenade context a throw node keeps on the behaviour thread's stack.  // src: PDB 1.10.155
struct CombatBehaviorContextGrenade
{
    unsigned char pad00[0x20];
    BGSEquipIndex EquipIndex;   // 0x20
};

// Per-thread combat behaviour thread slot.  // src: PDB 1.10.155
extern "C" __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
// The null actor handle, used when the actor is known by pointer.  // src: PDB 1.10.155
extern "C" unsigned char BSUntypedPointerHandle_hNull[];

// BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer  // src: PDB 1.10.155
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >* ahHandle,
                              CombatHandlePtr* apResult);
// Actor::GetAttackState  // src: PDB 1.10.155
extern "C" ATTACK_STATE_ENUM Actor_GetAttackState(Actor* apActor, BGSEquipIndex aEquipIndex);
// CombatBehaviorThread::Ascend  // src: PDB 1.10.155
extern "C" void CombatBehaviorThread_Ascend(CombatBehaviorThread* apThread);
// CombatBehaviorThread::GetInitialUpdate  // src: PDB 1.10.155
extern "C" bool CombatBehaviorThread_GetInitialUpdate(CombatBehaviorThread* apThread);

class CombatBehaviorGrenadeThrow
{
public:
    void Update();
};

// src: PC_PDB_2019 0x140887e30
void CombatBehaviorGrenadeThrow::Update()
{
    if (!CombatBehaviorThread_GetInitialUpdate(CombatBehaviorController_pCurrentThread))
    {
        CombatController* controller = CombatBehaviorController_pCurrentThread->pController->pCombatController;

        unsigned int iBitsLocal = controller->hAttacker.iBits;
        Actor* attacker = controller->spCachedAttacker.m_pObject;

        unsigned int* selected = (unsigned int*)BSUntypedPointerHandle_hNull;
        if (attacker == nullptr)
            selected = &iBitsLocal;
        unsigned int iBits = *selected;

        CombatHandlePtr attackerPtr;
        attackerPtr.savedAttacker = attacker;
        attackerPtr.spObject = nullptr;
        attackerPtr.handleBits = iBits;

        Actor* heldActor = nullptr;
        Actor* current = attacker;

        if (iBits != 0)
        {
            BSPointerHandleManagerInterface_GetSmartPointer((BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >*)&attackerPtr.handleBits,
                          &attackerPtr);
            heldActor = attackerPtr.spObject;
            current = heldActor;
            attackerPtr.pObject = heldActor;
        }
        else
        {
            attackerPtr.pObject = current;
        }

        CombatBehaviorThread* contextThread = CombatBehaviorController_pCurrentThread->ContextPtr.pThread;
        CombatBehaviorStackFrame* frames =
            contextThread->StackFrameArray.Allocator.uiUsingInternalBuffer
                ? (CombatBehaviorStackFrame*)&contextThread->StackFrameArray.Allocator.Buffer
                : (CombatBehaviorStackFrame*)contextThread->StackFrameArray.Allocator.Buffer.pExternal;

        CombatBehaviorStackFrame& frame = frames[CombatBehaviorController_pCurrentThread->ContextPtr.uiStackIndex];

        // The frame's data is the grenade context the throw node pushed; its equip
        // index names the weapon slot whose attack state the throw waits for.
        if (Actor_GetAttackState(current, ((CombatBehaviorContextGrenade*)
                (contextThread->Stack.pBuffer + frame.uiOffset))->EquipIndex)
            != ATTACK_STATE_FIRE)
            CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);

        if (heldActor != nullptr)
            heldActor->DecRefCount();
    }
}
}   // namespace f4m_140887e30

// @f4 0x140888750
// CombatBehaviorTreeGrenade::Initialize   combatbehaviorrangedgrenade.cpp:76
namespace f4m_140888760 {
struct BehaviorTree;
struct MemoryManager;
struct FixedString { const char* text; };
struct TreeNode {
    const void* dispatch;
    FixedString name;
    TreeNode* parent;
    TreeNode** children;
    uint32_t count, capacity;
};
struct TreeBranch : BSTArrayHeapAllocator, BSTArrayBase {
    void Release();
};
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);
void BSTArrayBase_dtor(BSTArrayBase*);
inline void TreeBranch::Release() {
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager*, int32_t*);
void* MemoryManager_Allocate(MemoryManager*, size_t, uint32_t, bool);
void CombatBehaviorTreeNode_ctor(TreeNode*);
TreeBranch* CombatBehaviorTree_AddNode(TreeBranch*, const char*, TreeNode*);
TreeBranch* CombatBehaviorTree_TreeBuilder_op_convert(TreeBranch*, TreeBranch*);
TreeBranch* CombatBehaviorTree_TreeBuilder_op_at(TreeBranch*, TreeBranch*);
TreeNode* CombatBehaviorTree_TreeBuilder_GetNode(TreeBranch*);
void CombatBehaviorTreeNode_AddChild(TreeNode*, TreeNode*);
void CombatBehaviorTree_CreateTree(BehaviorTree*, TreeNode*);
FixedString* BSFixedString_ctor(FixedString*, const char*);
void BSFixedString_op_assign(FixedString*, const FixedString*);
void BSFixedString_dtor(FixedString*);
int FormatTextBuffer(char*, size_t, const char*, ...);

template<class T>
inline T* AllocateNode() {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return static_cast<T*>(MemoryManager_Allocate(&DAT_1438cc980, sizeof(T), 0, false));
}


extern const char DAT_142d0b948;
extern const char DAT_142d0d1d8;
extern const char DAT_142d0d118;
extern const char DAT_142d0d058;
extern const char DAT_142d0d298;
extern const char DAT_142d0d238;
extern const char DAT_142d0acd8;
extern const char DAT_142d0ac18;
extern const char DAT_142d0cf98;

class Actor;
struct BehaviorContext { virtual ~BehaviorContext(); };
struct GrenadeState { virtual ~GrenadeState(); };
struct GrenadeContext : BehaviorContext, GrenadeState { float CombatBehaviorContextGrenade_CalcThrowChance() const; };
class EquipContext;
struct InventoryItem;
struct Attacker {};
struct ChanceExpression { float (GrenadeContext::*evaluate)() const; };
struct RandomExpression { bool (*test)(float); ChanceExpression chance; };
struct AdvanceExpression { bool (*test)(Actor*); Attacker subject; };
struct AdvanceNode : TreeNode { AdvanceExpression expression; bool enabled; };
struct RandomNode : TreeNode { RandomExpression expression; bool enabled; };
struct IdleNode : TreeNode { float duration; };
struct ContextNode : TreeNode { const InventoryItem* (*item)(EquipContext*); };
bool IsActorAdvancing(Actor*);
bool RandomBoolChance(float);

const InventoryItem* CombatBehaviorEquipContext_QEquippedItem(EquipContext*);

void CombatBehaviorTreeGrenade_Initialize(BehaviorTree* tree) {
    ChanceExpression chance = { &GrenadeContext::CombatBehaviorContextGrenade_CalcThrowChance };
    Attacker attacker;
    IdleNode* idle;
    if (IdleNode* storage=AllocateNode<IdleNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&DAT_142d0b948;
        storage->duration=0.5f;
        idle=storage;
    } else {
        idle=0;
    }
    TreeNode* group;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&DAT_142d0d1d8;
        group=storage;
    } else {
        group=0;
    }
    TreeNode* flush;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&DAT_142d0d118;
        flush=storage;
    } else {
        flush=0;
    }
    TreeNode* advanceThrow;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&DAT_142d0d058;
        advanceThrow=storage;
    } else {
        advanceThrow=0;
    }
    AdvanceExpression advancePredicate={IsActorAdvancing,attacker};
    AdvanceNode* advance;
    if (AdvanceNode* storage=AllocateNode<AdvanceNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&DAT_142d0d298;
        storage->expression=advancePredicate;
        storage->enabled=true;
        advance=storage;
    } else {
        advance=0;
    }
    char advanceLabel[260];
    FormatTextBuffer(advanceLabel,sizeof(advanceLabel),"ConditionalNode - %s","Throw Grenade Advancing");
    FixedString advanceName;
    BSFixedString_op_assign(&advance->name,BSFixedString_ctor(&advanceName,advanceLabel));
    BSFixedString_dtor(&advanceName);
    CombatBehaviorTreeNode_AddChild(advance,advanceThrow);
    TreeBranch advanceBranch;
    CombatBehaviorTree_AddNode(&advanceBranch,"Throw Grenade Advancing",advanceThrow);
    TreeNode* regularThrow;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&DAT_142d0d058;
        regularThrow=storage;
    } else {
        regularThrow=0;
    }
    RandomExpression predicate={RandomBoolChance,chance};
    RandomNode* random;
    if (RandomNode* storage=AllocateNode<RandomNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&DAT_142d0d238;
        storage->expression=predicate;
        storage->enabled=true;
        random=storage;
    } else {
        random=0;
    }
    char randomLabel[260];
    FormatTextBuffer(randomLabel,sizeof(randomLabel),"RandomNode - %s","Throw Grenade");
    FixedString randomName;
    BSFixedString_op_assign(&random->name,BSFixedString_ctor(&randomName,randomLabel));
    BSFixedString_dtor(&randomName);
    CombatBehaviorTreeNode_AddChild(random,regularThrow);
    TreeBranch regularBranch;
    CombatBehaviorTree_AddNode(&regularBranch,"Throw Grenade",regularThrow);
    TreeNode* selector;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&DAT_142d0acd8;
        selector=storage;
    } else {
        selector=0;
    }
    TreeNode* repeat;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&DAT_142d0ac18;
        repeat=storage;
    } else {
        repeat=0;
    }
    ContextNode* context;
    if (ContextNode* storage=AllocateNode<ContextNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&DAT_142d0cf98;
        storage->item=CombatBehaviorEquipContext_QEquippedItem;
        context=storage;
    } else {
        context=0;
    }
    TreeBranch idleBranch,groupBranch,flushBranch;
    TreeBranch* idleChild=CombatBehaviorTree_AddNode(&idleBranch,"Grenade Idle",idle);
    TreeBranch* groupChild=CombatBehaviorTree_AddNode(&groupBranch,"Throw Grenade At Group",group);
    TreeBranch* flushChild=CombatBehaviorTree_AddNode(&flushBranch,"Flush Target",flush);
    TreeBranch* children=CombatBehaviorTree_TreeBuilder_op_convert(&regularBranch,&advanceBranch);
    children=CombatBehaviorTree_TreeBuilder_op_convert(children,flushChild);
    children=CombatBehaviorTree_TreeBuilder_op_convert(children,groupChild);
    children=CombatBehaviorTree_TreeBuilder_op_convert(children,idleChild);
    TreeBranch selectorBranch;
    children=CombatBehaviorTree_TreeBuilder_op_at(CombatBehaviorTree_AddNode(&selectorBranch,"Grenade Attack Selector",selector),children);
    TreeBranch repeatBranch;
    children=CombatBehaviorTree_TreeBuilder_op_at(CombatBehaviorTree_AddNode(&repeatBranch,"Grenade Repeat",repeat),children);
    TreeBranch contextBranch;
    children=CombatBehaviorTree_TreeBuilder_op_at(CombatBehaviorTree_AddNode(&contextBranch,"Grenade Context",context),children);
    CombatBehaviorTree_CreateTree(tree,CombatBehaviorTree_TreeBuilder_GetNode(children));
    contextBranch.Release();
    repeatBranch.Release();
    selectorBranch.Release();
    regularBranch.Release();
    advanceBranch.Release();
    flushBranch.Release();
    groupBranch.Release();
    idleBranch.Release();
}
}   // namespace f4m_140888760

// @f4 0x140888f20
// <lambda_08b76d7e81f8f1b1c5987a91f71e0bcb>::operator()   combatbehaviorrangedgrenade.cpp:384
namespace f4m_140888f30 {
// src: PC_PDB_2019 0x140888f30
//
// The predicate a grenade behaviour runs once per candidate target location: it asks the explosion code for a
// line of sight from the grenade's origin to the candidate's position, counts a hit, and reports whether the
// scan may continue (the hit count is still below the limit).

struct NiPoint3A {
    NiPoint3A() {}
    NiPoint3A(const NiPoint3A& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}

    float x;
    float y;
    float z;
};

class TESObjectREFR;

template <class T>
struct BSUntypedPointerHandle {
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : handle(arOther.handle) {}

    uint32_t handle;
};

template <class T, class H>
struct BSPointerHandle {
    H handle;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<TESObjectREFR> > REFRHandle;

// One candidate target: the reference to test and the point on it to test against.
struct TargetLocation {
    TESObjectREFR* ref;
    NiPoint3A location;
};

// The state the lambda captures: the grenade's origin and the hit counter with its limit.
struct RangedGrenadePickState {
    const NiPoint3A* origin;
    uint32_t* count;
    uint32_t* countMax;
};

extern const NiPoint3A NiPoint3_UNIT_Z;
extern const REFRHandle BSUntypedPointerHandle_hNull;

bool Explosion_RunLOSPick(const void* explosion, const NiPoint3A& arFrom, TESObjectREFR* target,
                   const NiPoint3A& arPosition, const NiPoint3A& arUp, const REFRHandle& arHandle);

int lambda_08b76d7e_op_call(RangedGrenadePickState* self, const TargetLocation& arTargetLocation)
{
    const NiPoint3A up(NiPoint3_UNIT_Z);
    const NiPoint3A position(arTargetLocation.location);
    const NiPoint3A from(*self->origin);
    const REFRHandle handle(BSUntypedPointerHandle_hNull);

    if (Explosion_RunLOSPick(0, from, arTargetLocation.ref, position, up, handle))
        ++*self->count;
    return *self->count < *self->countMax;
}
}   // namespace f4m_140888f30

// @f4 0x140889000
// <lambda_67109e6299e5214a2e84d7839f0a440d>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140889010 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd8;  // the host singleton

void BSResource_Streamer_RescheduleEntry_2(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_67109e62_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140889010

// @f4 0x140889080
// <lambda_c2f96fe0e0c55e8088c1efe41ab2f5fe>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140889090 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd0;  // the host singleton

void BSResource_Streamer_RescheduleEntry_3(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_c2f96fe0_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140889090

// @f4 0x140889110
// <lambda_b9a736aaa8862a21ab1d1fc4ebe73da0>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140889120 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_b9a736aa_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140889120

// @f4 0x140889130
// <lambda_b9a736aaa8862a21ab1d1fc4ebe73da0>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140889140 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_b9a736aa(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140889140

// @f4 0x140889180
// <lambda_55fe303d46fbb227dcba6d9b84e1ddf6>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140889190 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_55fe303d_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140889190

// @f4 0x1408891d0
// <lambda_55fe303d46fbb227dcba6d9b84e1ddf6>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1408891e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_55fe303d(ManagedObject* const& object)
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
}   // namespace f4m_1408891e0

// @f4 0x1408892f0
// CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext,NiPointer<CombatInventoryItem> const & (__cdecl CombatBehaviorEquipContext::*)(void)const> >::operator<CombatInventoryItem    combatbehaviorexpression.h:63
namespace f4m_140889300 {
// A small intrusive smart pointer (only what this unit uses).
template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// The heap or in-place block of a small array.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetBuffer() const { return bLocal ? (void*)&acLocal : pHeap; }

    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    union {
        void* pHeap;
        char acLocal[N];
    };
};

// The objects a combat behavior thread creates, packed into one buffer.
class CombatBehaviorStack {
public:
    struct ObjectEntry {
        uint64_t uiTypeData;
        uint32_t uiOffset;
    };

    // Names one object on a stack by its index.
    class ObjectPtr {
    public:
        template <class T>
        T* GetObject() const {
            const ObjectEntry* pEntries = static_cast<const ObjectEntry*>(pStack->kObjects.GetBuffer());
            return reinterpret_cast<T*>(pStack->pBuffer + pEntries[uiIndex].uiOffset);
        }

        CombatBehaviorStack* pStack;
        uint32_t uiIndex;
    };

    char* pBuffer;
    uint64_t uiBufferSize;
    BSTSmallArrayHeapAllocator<0x100> kObjects;
};

class CombatBehaviorThread {
public:
    uint8_t aUnknown[0x128];
    CombatBehaviorStack::ObjectPtr kCurrentObject;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatInventoryItem;

class CombatBehaviorEquipContext {
public:
    const NiPointer<CombatInventoryItem>& GetItem() const;
};

// Calls a member function of the current thread's context object of type T.
template <class T, class F>
class CombatBehaviorMemberFunc {
public:
    F pFunction;
};

template <class E>
class CombatBehaviorExpression;

template <class T, class F>
class CombatBehaviorExpression<CombatBehaviorMemberFunc<T, F> > {
public:
    template <class R>
    operator R() const {
        T* pContext = CombatBehaviorController_pCurrentThread->kCurrentObject.GetObject<T>();
        return (pContext->*kFunction.pFunction)();
    }

    CombatBehaviorMemberFunc<T, F> kFunction;
};

typedef CombatBehaviorMemberFunc<CombatBehaviorEquipContext, const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*)() const> EquipItemFunc;

// Returns the item the current equip context holds.
// src: PC_PDB_2019 0x140889300
template <>
template <>
CombatBehaviorExpression<EquipItemFunc>::operator const CombatInventoryItem*() const {
    CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
    CombatBehaviorStack::ObjectPtr kObject = pThread->kCurrentObject;
    CombatBehaviorEquipContext* pContext = kObject.GetObject<CombatBehaviorEquipContext>();
    return (pContext->*kFunction.pFunction)();
}
}   // namespace f4m_140889300

// @f4 0x140889350
// CombatBehaviorMemberFunc<CombatBehaviorEquipContext,NiPointer<CombatInventoryItem> const & (__cdecl CombatBehaviorEquipContext::*)(void)const>::operator<CombatInventoryItem const *> CombatInventoryIte   combatbehaviorexpression.h:144
namespace f4m_140889360 {
// A small intrusive smart pointer (only what this unit uses).
template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// The heap or in-place block of a small array.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetBuffer() const { return bLocal ? (void*)&acLocal : pHeap; }

    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    union {
        void* pHeap;
        char acLocal[N];
    };
};

// The objects a combat behavior thread creates, packed into one buffer.
class CombatBehaviorStack {
public:
    struct ObjectEntry {
        uint64_t uiTypeData;
        uint32_t uiOffset;
    };

    // Names one object on a stack by its index.
    class ObjectPtr {
    public:
        template <class T>
        T* GetObject() const {
            const ObjectEntry* pEntries = static_cast<const ObjectEntry*>(pStack->kObjects.GetBuffer());
            return reinterpret_cast<T*>(pStack->pBuffer + pEntries[uiIndex].uiOffset);
        }

        CombatBehaviorStack* pStack;
        uint32_t uiIndex;
    };

    char* pBuffer;
    uint64_t uiBufferSize;
    BSTSmallArrayHeapAllocator<0x100> kObjects;
};

class CombatBehaviorThread {
public:
    uint8_t aUnknown[0x128];
    CombatBehaviorStack::ObjectPtr kCurrentObject;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatInventoryItem;

class CombatBehaviorEquipContext {
public:
    const NiPointer<CombatInventoryItem>& GetItem() const;
};

// Calls a member function of the current thread context object of type T.
template <class T, class F>
class CombatBehaviorMemberFunc {
public:
    template <class R>
    operator R() const {
        T* pContext = CombatBehaviorController_pCurrentThread->kCurrentObject.GetObject<T>();
        return (pContext->*pFunction)();
    }

    F pFunction;
};

typedef CombatBehaviorMemberFunc<CombatBehaviorEquipContext, const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*)() const> EquipItemFunc;

// Returns the item the current equip context holds.
// src: PC_PDB_2019 0x140889360
template <>
template <>
EquipItemFunc::operator const CombatInventoryItem*() const {
    CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
    CombatBehaviorStack::ObjectPtr kObject = pThread->kCurrentObject;
    CombatBehaviorEquipContext* pContext = kObject.GetObject<CombatBehaviorEquipContext>();
    return (pContext->*pFunction)();
}
}   // namespace f4m_140889360

// @f4 0x1408893c0
// CombatBehaviorExpression<CombatBehaviorFunc1<bool (__cdecl*)(float),CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGrenade,float (__cdecl CombatBehaviorContextGrenade::*)(void)   combatbehaviorexpression.h:63
namespace f4m_1408893d0 {
// addr: 0x1408893d0
// src: reasoned; PC_PDB_2019 0x1408893d0 (CombatBehaviorExpression conversion to bool)

struct ValueEntry1408893d0
{
    void* unk00;
    uint32_t offset;
    uint32_t unk0C;
};

struct ValueArray1408893d0
{
    uint64_t base;
    uint64_t unk08;
    uint32_t flags;
    uint32_t unk14;
    union
    {
        ValueEntry1408893d0* heapEntries;
        ValueEntry1408893d0 localEntries[1];
    };

    ValueEntry1408893d0* GetEntries() // inlined accessor
    {
        return (flags & 0x80000000) ? localEntries : heapEntries;
    }
};

struct ValueHandle1408893d0
{
    ValueArray1408893d0* values;
    uint32_t index;
};

struct ThreadContext1408893d0
{
    char pad000[0x128];
    ValueHandle1408893d0 handle;
};

extern __declspec(thread) ThreadContext1408893d0* CombatBehaviorController_pCurrentThread;

inline void* GetValuePointer1408893d0(ValueArray1408893d0* const& values, const uint32_t& index) // inlined accessor
{
    return (void*)(values->GetEntries()[index].offset + values->base);
}

struct ContextBaseA1408893d0
{
    uint64_t unk00;
};

struct ContextBaseB1408893d0
{
    uint64_t unk00;
};

struct CombatBehaviorContextGrenade : ContextBaseA1408893d0, ContextBaseB1408893d0
{
    float Test() const;
};

typedef float (CombatBehaviorContextGrenade::*MemberFunc1408893d0)() const;

struct Expression1408893d0
{
    bool (*func)(float);
    MemberFunc1408893d0 member;
};

bool CombatBehaviorExpression_op_lessbool(const Expression1408893d0* expr)
{
    return expr->func((((CombatBehaviorContextGrenade*)GetValuePointer1408893d0(CombatBehaviorController_pCurrentThread->handle.values, CombatBehaviorController_pCurrentThread->handle.index))->*expr->member)());
}
}   // namespace f4m_1408893d0

// @f4 0x140889430
// CombatBehaviorExpression<CombatBehaviorFunc1<bool (__cdecl*)(Actor *),CombatBehaviorTree::CombatBehaviorAttacker> >::operator<bool> bool   combatbehaviorexpression.h:63
namespace f4m_140889440 {
void* CombatBehaviorTree_CombatBehaviorAttacker_op_convert(void* context); // the callback argument

// src: reasoned (a bound callback)
struct Callback_140889440
{
    void* CombatBehaviorExpression_op_lessbool_2();

    void* (*function)(void* argument); // 0x00
    uint8_t context[8];                // 0x08
};

// Calls the callback with the argument its context gives.
void* Callback_140889440::CombatBehaviorExpression_op_lessbool_2()
{
    return function(CombatBehaviorTree_CombatBehaviorAttacker_op_convert(context));
}
}   // namespace f4m_140889440

// @f4 0x140889450
// CombatBehaviorFunc1<bool (__cdecl*)(float),CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGrenade,float (__cdecl CombatBehaviorContextGrenade::*)(void)const> > >::operator<bool   combatbehaviorexpression.h:99
namespace f4m_140889460 {
// addr: 0x1408893d0
// src: reasoned; PC_PDB_2019 0x1408893d0 (CombatBehaviorExpression conversion to bool)

struct ValueEntry1408893d0
{
    void* unk00;
    uint32_t offset;
    uint32_t unk0C;
};

struct ValueArray1408893d0
{
    uint64_t base;
    uint64_t unk08;
    uint32_t flags;
    uint32_t unk14;
    union
    {
        ValueEntry1408893d0* heapEntries;
        ValueEntry1408893d0 localEntries[1];
    };

    ValueEntry1408893d0* GetEntries() // inlined accessor
    {
        return (flags & 0x80000000) ? localEntries : heapEntries;
    }
};

struct ValueHandle1408893d0
{
    ValueArray1408893d0* values;
    uint32_t index;
};

struct ThreadContext1408893d0
{
    char pad000[0x128];
    ValueHandle1408893d0 handle;
};

extern __declspec(thread) ThreadContext1408893d0* CombatBehaviorController_pCurrentThread;

inline void* GetValuePointer1408893d0(ValueArray1408893d0* const& values, const uint32_t& index) // inlined accessor
{
    return (void*)(values->GetEntries()[index].offset + values->base);
}

struct ContextBaseA1408893d0
{
    uint64_t unk00;
};

struct ContextBaseB1408893d0
{
    uint64_t unk00;
};

struct CombatBehaviorContextGrenade : ContextBaseA1408893d0, ContextBaseB1408893d0
{
    float Test() const;
};

typedef float (CombatBehaviorContextGrenade::*MemberFunc1408893d0)() const;

struct Expression1408893d0
{
    bool (*func)(float);
    MemberFunc1408893d0 member;
};

bool CombatBehaviorFunc1_op_lessbool(const Expression1408893d0* expr)
{
    return expr->func((((CombatBehaviorContextGrenade*)GetValuePointer1408893d0(CombatBehaviorController_pCurrentThread->handle.values, CombatBehaviorController_pCurrentThread->handle.index))->*expr->member)());
}
}   // namespace f4m_140889460

// @f4 0x1408894c0
// CombatBehaviorFunc1<bool (__cdecl*)(Actor *),CombatBehaviorTree::CombatBehaviorAttacker>::operator<bool> bool   combatbehaviorexpression.h:99
namespace f4m_1408894d0 {
// An object holding a callback pointer first and a sub-object at 0x08.
struct CallbackObject
{
    void (*callback)(void* value);  // 00
    int unk08;                      // 08
    int unk0C;
};

void* CombatBehaviorTree_CombatBehaviorAttacker_op_convert(void* slot);

// Hands the sub-object's value to the object's callback.
void CombatBehaviorFunc1_op_lessbool_2(CallbackObject* self)
{
    self->callback(CombatBehaviorTree_CombatBehaviorAttacker_op_convert(&self->unk08));
}
}   // namespace f4m_1408894d0

// @f4 0x1408894e0
// BSTArray<BSTTuple<float,CombatController *>,BSTArrayHeapAllocator>::Add<float,CombatController *>   bstarray.inl:641
namespace f4m_1408894f0 {
struct Object;
struct Elem1_0;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Elem1_0
{
	float f0;
	char pad04[0x4];
	unsigned __int64 u8;
};



unsigned int BSTArray_Add(Object* apThis, float afArg1, unsigned __int64 auiArg2)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm28(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm28, v0, 0x10);
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem1_0* v1 = (Elem1_0*)&((Elem1_0*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->f0 = afArg1;
	v1->u8 = auiArg2;
	}
	}
	return r0;
}
}   // namespace f4m_1408894f0

// @f4 0x140889550
// BSTArray<BSTTuple<NiPointer<Actor>,NiPoint3>,BSScrapArrayAllocator>::Add<Actor *,NiPoint3>   bstarray.inl:641
namespace f4m_140889560 {
class Actor;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
};

template <class T>
class NiPointer {
public:
    T* object;
};

template <class A, class B>
struct BSTTuple {
public:
    A first;
    B second;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class A, class B>
    uint32_t Add(A a, B b);

private:
    template <class A, class B>
    void ConstructItems(uint32_t index, uint32_t count, A a, B b);

public:
};

typedef BSTArray<BSTTuple<NiPointer<Actor>, NiPoint3>, BSScrapArrayAllocator> ActorPointArray;

template <class T, class Allocator>
template <class A, class B>
uint32_t BSTArray<T, Allocator>::Add(A actor, B point)  // src: PC_PDB_2019 0x140889560
{
    uint32_t index;
    {
        uint32_t cap = capacity;
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        index = AddUninitialized(functor, cap, sizeof(T));
    }
    if (index != 0xFFFFFFFF) {
        ConstructItems<A, B>(index, 1, actor, point);
    }
    return index;
}

template uint32_t ActorPointArray::Add<Actor*, NiPoint3>(Actor*, NiPoint3);
}   // namespace f4m_140889560

// @f4 0x1408897c0
// CombatBehaviorStack::Allocate<CombatBehaviorContextGrenade>   combatbehaviorstack.inl:74
namespace f4m_1408897d0 {
extern "C" void* BSTSingletonImplicit_QInstance(void* self);
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatStaticBlackboard_ctor(void* object);
extern "C" void CombatBehaviorEventSink_ctor(void* object);
extern "C" void BGSObjectInstance_ctor(void* slot, void* first, void* second);

// The pool descriptor returned by BSTSingletonImplicit_QInstance.  src: reasoned name
struct PoolDescriptor
{
    uint8_t* m_pData;       // 0x00
    uint8_t m_auGap08[8];   // 0x08
    uint32_t m_uCount;      // 0x10
    uint32_t m_uPad14;      // 0x14
    uint32_t m_uItemSize;   // 0x18
};

// The bump allocator the object is carved from.  src: reasoned name
struct BumpAllocator
{
    uint8_t* m_pBase;       // 0x00
    uint32_t m_uCapacity;   // 0x08
    uint32_t m_uOffset;     // 0x0c
};

// The handle returned to the caller.  src: reasoned name
struct AllocationHandle
{
    BumpAllocator* m_pAllocator;  // 0x00
    uint32_t m_uOffset;           // 0x08
};

// src: reasoned name — carves a new entry out of the allocator.
AllocationHandle* CombatBehaviorStack_Allocate(BumpAllocator* self, AllocationHandle* result)
{
    PoolDescriptor* pool = (PoolDescriptor*)BSTSingletonImplicit_QInstance(self);

    uint32_t size = (pool->m_uItemSize + 3) & ~3u;
    size = (size + 0x30) & ~3u;
    size += self->m_uOffset;

    CombatBehaviorStack_CheckBuffer(self, size);

    uint32_t previous = self->m_uOffset;
    self->m_uOffset = size;
    result->m_pAllocator = self;
    result->m_uOffset = previous;

    uint8_t* object = self->m_pBase + previous;
    if (object)
    {
        CombatStaticBlackboard_ctor(object);
        CombatBehaviorEventSink_ctor(object + 1);
        *(void**)(object + 8) = NULL;
        BGSObjectInstance_ctor(object + 0x10, NULL, NULL);
        *(uint32_t*)(object + 0x20) = 0xffffffffu;
        *(float*)(object + 0x28) = -FLT_MAX;
    }

    return result;
}
}   // namespace f4m_1408897d0

// @f4 0x140889860
// CombatBehaviorStack::Allocate<CombatBehaviorContextGrenade,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext,NiPointer<CombatInventoryItem> const & (__cdecl CombatBehaviorEq   combatbehaviorstack.inl:86
namespace f4m_140889870 {
struct Info {
    uint8_t pad0[0x18];
    uint32_t size;
};

struct Entry {
    uint64_t a;
    uint32_t offset;
    uint32_t pad;
};

struct Table {
    uint8_t* base;
    uint64_t pad8;
    uint32_t flags;
    uint32_t pad14;
    Entry* ptr;
};

struct ThreadData {
    uint8_t pad0[0x128];
    Table* table;
    volatile uint64_t index;
};

extern __declspec(thread) ThreadData* CombatBehaviorController_pCurrentThread;

struct Ret {
    void* buf;
    uint32_t offset;
};

struct Callback {
    void** (*fn)(void*);
};

struct Buffer {
    uint8_t* data;
    uint32_t pad8;
    uint32_t used;

    Ret CombatBehaviorStack_Allocate_2(Callback* cb);
};

Info* BSTSingletonImplicit_QInstance(Buffer* b) throw();
void CombatBehaviorStack_CheckBuffer(Buffer* b, uint32_t size) throw();
void CombatBehaviorContextGrenade_ctor_2(void* p, void* val) throw();

static inline uint32_t Align4(uint32_t v)
{
    return (v + 3) & 0xfffffffc;
}

Ret Buffer::CombatBehaviorStack_Allocate_2(Callback* cb)
{
    Info* info = BSTSingletonImplicit_QInstance(this);
    uint32_t newUsed = Align4(Align4(info->size) + 0x30) + this->used;
    CombatBehaviorStack_CheckBuffer(this, newUsed);
    uint32_t oldUsed = this->used;
    this->used = newUsed;
    Ret r;
    r.buf = this;
    r.offset = oldUsed;
    uint8_t* ptr = this->data + oldUsed;
    if (ptr) {
        ThreadData* td = CombatBehaviorController_pCurrentThread;
        Table* table = td->table;
        uint32_t idx = (uint32_t)td->index;
        Entry* entries = (table->flags & 0x80000000) ? (Entry*)&table->ptr : table->ptr;
        void* item = table->base + entries[idx].offset;
        void** res = cb->fn(item);
        CombatBehaviorContextGrenade_ctor_2(ptr, *res);
    }
    return r;
}
}   // namespace f4m_140889870

// @f4 0x140889920
// CombatBehaviorStack::Allocate<CombatBehaviorGrenadeFlushTarget>   combatbehaviorstack.inl:74
namespace f4m_140889930 {
// A growable buffer with its used size at +0x0c.  src: reasoned name
struct Buffer {
    char unknown000[0xc];
    uint32_t size;
};

// Where a reserved field lives.  src: reasoned name
struct Cursor {
    Buffer* buffer;
    uint32_t offset;
};

void CombatBehaviorStack_CheckBuffer(Buffer* buffer, uint32_t size);

// Reserves four bytes at the end and returns where they are.
Cursor* CombatBehaviorStack_Allocate_3(Buffer* buffer, Cursor* out)
{
    uint32_t newSize = buffer->size + 4;
    CombatBehaviorStack_CheckBuffer(buffer, newSize);
    uint32_t offset = buffer->size;
    out->buffer = buffer;
    out->offset = offset;
    buffer->size = newSize;
    return out;
}
}   // namespace f4m_140889930

// @f4 0x140889970
// CombatBehaviorStack::Allocate<CombatBehaviorGrenadeThrow>   combatbehaviorstack.inl:74
namespace f4m_140889980 {
// A growable buffer with its used size at +0x0c.  src: reasoned name
struct Buffer {
    char unknown000[0xc];
    uint32_t size;
};

// Where a reserved field lives.  src: reasoned name
struct Cursor {
    Buffer* buffer;
    uint32_t offset;
};

void CombatBehaviorStack_CheckBuffer(Buffer* buffer, uint32_t size);

// Reserves four bytes at the end and returns where they are.
Cursor* CombatBehaviorStack_Allocate_4(Buffer* buffer, Cursor* out)
{
    uint32_t newSize = buffer->size + 4;
    CombatBehaviorStack_CheckBuffer(buffer, newSize);
    uint32_t offset = buffer->size;
    out->buffer = buffer;
    out->offset = offset;
    buffer->size = newSize;
    return out;
}
}   // namespace f4m_140889980

// @f4 0x1408899c0
// CombatBehaviorStack::Allocate<CombatBehaviorGrenadeThrowAtGroup>   combatbehaviorstack.inl:74
namespace f4m_1408899d0 {
// CombatBehaviorStack  // src: PDB 1.10.155
struct CombatBehaviorStack {
    unsigned __int8* pBuffer;    // +0x00
    unsigned int uiBufferSize;   // +0x08
    unsigned int uiSize;         // +0x0C

    // CombatBehaviorStack::ObjectPtr  // src: PDB 1.10.155
    struct ObjectPtr {
        CombatBehaviorStack* pStack;    // +0x00
        unsigned int uiPosition;        // +0x08
    };

    // CombatBehaviorStack::CheckBuffer  // src: PDB 1.10.155
    void CombatBehaviorStack_CheckBuffer(unsigned int uiRequiredSize);

    // CombatBehaviorStack::Allocate<CombatBehaviorGrenadeThrowAtGroup>  // src: PDB 1.10.155
    ObjectPtr CombatBehaviorStack_Allocate_5();
};

// Makes room for one more 4-byte slot on the behavior stack and returns an ObjectPtr
// that pins the stack and remembers the offset the new slot starts at.
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::CombatBehaviorStack_Allocate_5()
{
    unsigned int uiNewSize = uiSize + 4;
    CombatBehaviorStack_CheckBuffer(uiNewSize);
    CombatBehaviorStack::ObjectPtr result;
    result.pStack = this;
    result.uiPosition = uiSize;
    uiSize = uiNewSize;
    return result;
}
}   // namespace f4m_1408899d0

// @f4 0x140889a10
// BSCRC32::CRC<CombatBlackboardMemberBase const *>   bscrc32.h:107
namespace f4m_140889a20 {
extern "C" {
void BSCRC32_GenerateCRC(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_140889a20

// @f4 0x140889a30
// BSCRC32::CRC<CombatBlackboardMemberBase const *>   bscrc32.h:96
namespace f4m_140889a40 {
void BSCRC32_GenerateCRC(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_2(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC(&value, *source, scale);
    return value;
}
}   // namespace f4m_140889a40

// @f4 0x140889a80
// BSTArray<BSTTuple<NiPointer<Actor>,NiPoint3>,BSScrapArrayAllocator>::ConstructItems<Actor *,NiPoint3>   bstarray.inl:1366
namespace f4m_140889a90 {
class TESForm {
public:
    virtual ~TESForm();
    void* sourceFiles;
    unsigned formFlags, formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    long refCount;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {};


template<class T>
class NiPointer {
    T* ptr;
public:
    NiPointer(T* value) : ptr(value) {
        if (value)
            _InterlockedIncrement(&value->refCount);
    }
    NiPointer(const NiPointer& other) : ptr(other.ptr) {
        T* object = other.ptr;
        if (object)
            _InterlockedIncrement(&object->refCount);
        ptr = object;
    }
    ~NiPointer() {
        if (ptr) {
            BSHandleRefObject* handle = ptr;
            if ((_InterlockedDecrement(&handle->refCount) & 0x3ff) == 0)
                handle->DeleteThis();
        }
    }
};

class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
};

template<class T, class U>
struct BSTTuple {
    T first;
    U second;
    BSTTuple(const T& a, const U& b) : first(a), second(b) {}
};


class ScrapHeap;
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned uiAllocSize;
};
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0, class P1> void ConstructItems(unsigned, unsigned, P0, P1);
};


typedef BSTTuple<NiPointer<Actor>, NiPoint3> ActorPoint;

template<> template<>
// src: PC_PDB_2019 0x140889a90
void BSTArray<ActorPoint, BSScrapArrayAllocator>::ConstructItems<Actor*, NiPoint3>(
    unsigned aiStartIndex, unsigned aiCount, Actor* aP0, NiPoint3 aP1)
{
    ActorPoint* next = static_cast<ActorPoint*>(pBuffer) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) ActorPoint(aP0, aP1);
}
}   // namespace f4m_140889a90

// @f4 0x140889b60
// CombatBehaviorTree::CreateConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (__cdecl*)(float),CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGrenade,float (__cd   combatbehaviortree.inl:178
namespace f4m_140889b70 {
// Type from PDB 1.10.155: CombatBehaviorTreeNode, size 0x48
struct CombatBehaviorTreeNode // src: PDB 1.10.155
{
    uint64_t _vftable;      // +0x00
    char pad_0x08[0x20];    // +0x08
    uint64_t field_0x28;    // +0x28
    uint64_t field_0x30;    // +0x30
    uint64_t field_0x38;    // +0x38
    uint8_t field_0x40;     // +0x40 (bool flag)
    char pad_0x41[0x7];     // +0x41
};

struct CombatBehaviorExpression_Base // src: PDB 1.10.155
{
    uint64_t Value[3];
};

// Callee declarations
extern CombatBehaviorTreeNode *CombatBehaviorTreeNode_ctor(CombatBehaviorTreeNode *thisPtr);
extern void *MemoryManager_Allocate(void *cbuffer, size_t size, unsigned align, bool zero);
extern void MemoryManager_UpdateInitState(void *cbuffer, void *initFence);

// Globals from DECLS.txt
extern const unsigned char DAT_142d0d238[];
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

CombatBehaviorTreeNode *CombatBehaviorTree_CreateConditionalNode(CombatBehaviorExpression_Base *arCondition, bool abFail)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    CombatBehaviorTreeNode *node = (CombatBehaviorTreeNode *)MemoryManager_Allocate(DAT_1438cc980, 0x48, 0, false);
    if (node != nullptr)
    {
        CombatBehaviorTreeNode_ctor(node);
        node->_vftable = (uint64_t)DAT_142d0d238;
        node->field_0x28 = arCondition->Value[0];
        node->field_0x30 = arCondition->Value[1];
        node->field_0x38 = arCondition->Value[2];
        node->field_0x40 = abFail;
        return node;
    }
    return nullptr;
}
}   // namespace f4m_140889b70

// @f4 0x140889c00
// CombatBehaviorTree::CreateConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (__cdecl*)(Actor *),CombatBehaviorTree::CombatBehaviorAttacker> > >   combatbehaviortree.inl:178
namespace f4m_140889c10 {
// The engine's heap.  src: reasoned name
struct MemoryManager {
    char unknown000[1];
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// The condition a node tests: a function and its target.  src: reasoned name
struct NodeExpression {
    void* function;
    void* target;
};

// The behaviour tree's node base.  src: reasoned name
struct NodeBase {
    void** vtable;
    char unknown008[0x20];
};

void CombatBehaviorTreeNode_ctor(NodeBase* node) throw();

// The conditional node's vtable.  src: RTTI CombatBehaviorTreeConditionalNode
extern void* DAT_142d0d298[];

// A node that runs when its expression holds (or fails, when negated).  src: RTTI CombatBehaviorTreeConditionalNode
struct ConditionalNode : NodeBase {
    ConditionalNode(const NodeExpression& condition, bool negated)
    {
        CombatBehaviorTreeNode_ctor(this);
        vtable = DAT_142d0d298;
        expression = condition;
        negate = negated;
    }

    NodeExpression expression;
    bool negate;
};

// Creates a conditional node for the expression.
ConditionalNode* CombatBehaviorTree_CreateConditionalNode_2(const NodeExpression* condition, bool negated)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(ConditionalNode), 0, false);
    return memory ? new (memory) ConditionalNode(*condition, negated) : nullptr;
}
}   // namespace f4m_140889c10

// @f4 0x140889ca0
// CombatBehaviorTree::CreateContext<CombatBehaviorContextGrenade,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext,NiPointer<CombatInventoryItem> const & (__cdecl CombatBehavi   combatbehaviortree.inl:195
namespace f4m_140889cb0 {
struct Node {
    void* vtable;
    uint8_t field_08[0x20];
    uint64_t field_28;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142d0cf98;

extern void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool flag);
extern void MemoryManager_UpdateInitState(void* heap, void* state);
extern void CombatBehaviorTreeNode_ctor(Node* node);

// Allocates and constructs a node holding a copy of the source value.
Node* CombatBehaviorTree_CreateContext(uint64_t* source)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    Node* node = static_cast<Node*>(MemoryManager_Allocate(&DAT_1438cc980, 0x30, 0, false));
    if (node != 0) {
        CombatBehaviorTreeNode_ctor(node);
        node->vtable = &DAT_142d0cf98;
        node->field_28 = *source;
        return node;
    }
    return 0;
}
}   // namespace f4m_140889cb0

// @f4 0x140889d40
// CombatBehaviorTree::CreateExpression<bool (__cdecl*)(Actor *),CombatBehaviorTree::CombatBehaviorAttacker>   combatbehaviortree.inl:276
namespace f4m_140889d50 {
struct Pair {
    void* first;
    uint64_t second;
};

// CombatBehaviorTree_CreateExpression: returns a pair holding the given pointer, copied from a local.  src: reasoned name (placeholder kept)
Pair* CombatBehaviorTree_CreateExpression(Pair* result, void* first)
{
    Pair local;
    local.first = first;
    *result = local;
    return result;
}
}   // namespace f4m_140889d50

// @f4 0x140889d90
// CombatBehaviorTree::CreateObject<CombatBehaviorGrenadeFlushTarget>   combatbehaviortree.inl:100
namespace f4m_140889da0 {
extern int DAT_1438cce00;   // MemoryManager singleton init state
extern char DAT_1438cc980;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorGrenadeFlushTarget;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorGrenadeFlushTarget>::Create();
}   // namespace f4m_140889da0

// @f4 0x140889e00
// CombatBehaviorTree::CreateObject<CombatBehaviorGrenadeThrow>   combatbehaviortree.inl:100
namespace f4m_140889e10 {
extern int DAT_1438cce00;   // MemoryManager singleton init state
extern char DAT_1438cc980;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorGrenadeThrow;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorGrenadeThrow>::Create();
}   // namespace f4m_140889e10

// @f4 0x140889e70
// CombatBehaviorTree::CreateObject<CombatBehaviorGrenadeThrowAtGroup>   combatbehaviortree.inl:100
namespace f4m_140889e80 {
extern int DAT_1438cce00;   // MemoryManager singleton init state
extern char DAT_1438cc980;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorGrenadeThrowAtGroup;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorGrenadeThrowAtGroup>::Create();
}   // namespace f4m_140889e80

// @f4 0x140889ee0
// CombatBehaviorStack::Deallocate<CombatBehaviorContextGrenade>   combatbehaviorstack.inl:138
namespace f4m_140889ef0 {
extern "C" void* BSTSingletonImplicit_QInstance(void* self);
extern "C" void CombatBehaviorContextGrenade_dtor(void* ptr);

struct Cls_140889ef0 {
    void* data;
    uint32_t unk08;
    uint32_t offset;
};

extern "C" void CombatBehaviorStack_Deallocate(Cls_140889ef0* self)
{
    void* p = BSTSingletonImplicit_QInstance(self);
    uint32_t ebx = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p) + 0x18);
    ebx = (ebx + 3) & 0xFFFFFFFCU;
    ebx += 0x30;
    uint32_t ecx = self->offset;
    ecx -= ebx;
    CombatBehaviorContextGrenade_dtor(reinterpret_cast<uint8_t*>(self->data) + ecx);
    self->offset -= (ebx + 3) & 0xFFFFFFFCU;
}
}   // namespace f4m_140889ef0

// @f4 0x140889f50
// BSTArray<BSTTuple<NiPointer<Actor>,NiPoint3>,BSScrapArrayAllocator>::ForEach<<lambda_08b76d7e81f8f1b1c5987a91f71e0bcb> >   bstarray.h:700
namespace f4m_140889f60 {
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

struct SimpleValue_140889f60 { uint64_t a; uint64_t b; uint64_t c; };

// the lambda declared in BGSGameScriptObjectBindPolicy.cpp; its operator() is lambda_08b76d7e_op_call
struct Functor_140889f60
{
    BSContainer::ForEachResult lambda_08b76d7e_op_call(SimpleValue_140889f60& value) const;
};

struct BSScrapArrayAllocator_140889f60
{
    void* allocator;                 // 0x00
    SimpleValue_140889f60* data;     // 0x08
    uint32_t capacity;               // 0x10
};

struct Array_140889f60 : BSScrapArrayAllocator_140889f60, BSTArrayBase
{
    SimpleValue_140889f60* begin() { return size == 0 ? 0 : data; }
    SimpleValue_140889f60* end() { return size == 0 ? 0 : data + size; }
    BSContainer::ForEachResult ForEach(const Functor_140889f60& functor);
};

// src: PC_PDB_2019 0x140889f60
BSContainer::ForEachResult Array_140889f60::ForEach(const Functor_140889f60& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (SimpleValue_140889f60* it = begin(), *last = end(); it != last; ++it)
    {
        result = functor.lambda_08b76d7e_op_call(*it);
        if (result != BSContainer::kContinue)
            break;
    }
    return result;
}
}   // namespace f4m_140889f60

// @f4 0x140889fe0
// CombatGroup::ForEachTargetT<<lambda_e926cdb36990796fe631535ea3c090f9> const >   combatgroup.h:632
namespace f4m_140889ff0 {
// A reference-counted object whose second virtual slot runs when the count
// lands on a multiple of 0x400.  Layout: vtable at +0, count at +8.
// src: reasoned from the interlocked decrement and the virtual call
struct CountedLock {
    virtual void firstSlot() {}
    virtual void onCountReached() {}
    long count;                 // +8
};

// The object returned by the lookup carries the lock at offset 0x20.
struct FoundObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    CountedLock lock;           // +0x20
};

// One 0xd0-byte record in the owner's array.
struct Record {
    uint32_t key;               // +0
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
};

struct OwnerArray {
    void* unk00;                // +0
    Record* data;               // +8
    uint32_t unk10;             // +0x10
    uint32_t unk14;             // +0x14
    uint32_t size;              // +0x18
};

// Scratch result of one lookup: the raw out-pointer and the typed object.
struct LookupResult {
    void* ptr;
    FoundObject* found;
};

extern "C" void BSPointerHandleManagerInterface_GetSmartPointer_2(uint32_t* key, void** out);
extern "C" uint32_t lambda_e926cdb3_op_call(void* context, FoundObject* found);

uint32_t CombatGroup_ForEachTargetT(OwnerArray* owner, void* context, void* skip)
{
    uint32_t result = 1;
    for (uint32_t i = 0; i < owner->size; ++i)
    {
        if (result != 1)
            break;

        uint32_t key = owner->data[i].key;
        LookupResult r;
        r.ptr = nullptr;
        BSPointerHandleManagerInterface_GetSmartPointer_2(&key, &r.ptr);
        FoundObject* found = (FoundObject*)r.ptr;
        r.found = found;
        if (found)
        {
            if ((void*)found != skip)
                result = lambda_e926cdb3_op_call(context, found);

            CountedLock* lock = &found->lock;
            if ((_InterlockedDecrement(&lock->count) & 0x3ff) == 0)
                lock->onCountReached();
        }
    }
    return result;
}
}   // namespace f4m_140889ff0

// @f4 0x14088a0c0
// BSTScatterTableKernel<BSTScatterTableTraits<CombatBlackboardMemberBase const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<CombatBlackboardMemberBase const *>,BSTScat   bstscattertable.h:342
namespace f4m_14088a0d0 {
struct Entry {
    uint64_t key;
    uint32_t value;
    uint32_t pad;
    Entry* next;
};
struct Table {
    uint32_t pad0;
    uint32_t cap;
    void* pad8;
    Entry* sentinel;
};
bool BSTScatterTableKernel_GetAt(Table* t, Entry* entries, uint32_t hash, uint64_t* keyPtr, uint32_t* outVal) {
    Entry* found = 0;
    if (entries) {
        Entry* e = &entries[hash & (t->cap - 1)];
        if (e && e->next) {
            uint64_t k = *keyPtr;
            do {
                if (e->key == k) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != t->sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->value;
    }
    return ok;
}
}   // namespace f4m_14088a0d0

// @f4 0x14088a2e0
// CombatBehaviorStack::GetObjectSize<CombatBehaviorContextGrenade>   combatbehaviorstack.h:97
namespace f4m_14088a2f0 {
struct UnkStruct_14088d920 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct_14088d920* BSTSingletonImplicit_QInstance();

uint32_t CombatBehaviorStack_GetObjectSize()
{
    UnkStruct_14088d920* ptr = BSTSingletonImplicit_QInstance();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    val += 0x30;
    return val;
}
}   // namespace f4m_14088a2f0

// @f4 0x14088a300
// CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorContextGrenade>   combatbehaviorstack.h:50
namespace f4m_14088a310 {
struct UnkStruct_14088d920 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct_14088d920* BSTSingletonImplicit_QInstance();

uint32_t CombatBehaviorStackUtilities_GetObjectSize()
{
    UnkStruct_14088d920* ptr = BSTSingletonImplicit_QInstance();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    val += 0x30;
    return val;
}
}   // namespace f4m_14088a310

// @f4 0x14088a380
// CombatBlackboard::GetValue<AITimeStamp>   combatblackboard.inl:89
namespace f4m_14088a390 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(typename Traits::KeyType arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable::GetAt, inlined (copies the key's value out when it is there).  src: reasoned name
    __forceinline bool GetAt(const typename Traits::KeyType& arKey, typename Traits::ValueType& arValue) const
    {
        const typename Kernel::Entry* entry = Find(arKey);
        const bool bfound = entry != 0;
        if (bfound)
            arValue = entry->value;
        return bfound;
    }
    // Finds the key's entry.  src: reasoned name
    __forceinline const typename Kernel::Entry* Find(const typename Traits::KeyType& arKey) const
    {
        const uint32_t hash = this->CalcHash(arKey);
        const typename Kernel::Entry* result = 0;
        if (this->m_entries) {
            const typename Kernel::Entry* entry = &this->m_entries[hash & (this->m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == arKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != this->m_sentinel);
            }
        }
        return result;
    }
};

// src: PC_PDB_2019
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;    // 00
    volatile long iLock;        // 04
};

// Write-locks a BSReadWriteLock until Release().  src: reasoned name (BSAutoWriteLock)
struct BSAutoWriteLock
{
    BSAutoWriteLock(BSReadWriteLock* apLock) : m_lock(apLock) { m_lock->LockForWrite(); }
    void Release()
    {
        if (m_lock)
            m_lock->UnlockWrite();
    }
    BSReadWriteLock* m_lock;
};

// Read-locks a BSReadWriteLock until Release().  src: reasoned name (BSAutoReadLock)
struct BSAutoReadLock
{
    BSAutoReadLock(BSReadWriteLock* apLock) : m_lock(apLock) { m_lock->LockForRead(); }
    void Release()
    {
        if (m_lock)
            m_lock->UnlockRead();
    }
    BSReadWriteLock* m_lock;
};

// src: PC_PDB_2019 (vtable: dtor, then pure virtuals)
class CombatBlackboardMemberBase
{
public:
    virtual ~CombatBlackboardMemberBase();
    virtual uint32_t GetSize() const = 0;
    virtual uint32_t GetAlignment() const = 0;
    virtual void Construct(void* apData) const = 0;
    // Destroys the member's value stored at apData.  src: reasoned name
    virtual void Destroy(void* apData) const = 0;

    const char* pName;          // 08
};

// src: PC_PDB_2019
template <class T>
class CombatBlackboardKey : public CombatBlackboardMemberBase
{
};

// src: PC_PDB_2019
class AITimeStamp
{
public:
    AITimeStamp() : fTimeStamp(-FLT_MAX) {}

    float fTimeStamp;           // 00
};

typedef BSTScatterTableTraits<const CombatBlackboardMemberBase*, uint32_t, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const CombatBlackboardMemberBase*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const CombatBlackboardMemberBase*, uint32_t,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    BlackboardMemberTraits;

// src: PC_PDB_2019 (BSTHashMap<const CombatBlackboardMemberBase*, uint32_t, BSTDefaultScatterTable>)
struct BlackboardMemberMap
{
    uint8_t pad00[0x08];
    BSTScatterTable<BlackboardMemberTraits> m_table;    // 08
};

// src: PC_PDB_2019
class CombatBehaviorStack
{
public:
    void CheckBuffer(uint32_t auiSize);

    // Address of the value stored at auiOffset.  src: reasoned name
    void* GetData(uint32_t auiOffset) const { return pBuffer + auiOffset; }
    // Reserves auiSize bytes (rounded up to 4) on top of the stack.  src: reasoned name
    uint32_t Allocate(uint32_t auiSize)
    {
        const uint32_t uinewSize = ((auiSize + 3) & ~3) + uiSize;
        CheckBuffer(uinewSize);
        const uint32_t uioffset = uiSize;
        uiSize = uinewSize;
        return uioffset;
    }

    char* pBuffer;              // 00
    uint32_t uiCapacity;        // 08
    uint32_t uiSize;            // 0c
};

// src: PC_PDB_2019
class CombatBlackboard
{
public:
    template <class T>
    T GetValue(const CombatBlackboardKey<T>& arKey) const;

    BlackboardMemberMap Map;        // 00
    CombatBehaviorStack Stack;      // 30
    mutable BSReadWriteLock Lock;   // 40
    uint32_t uiFlags;               // 48
};

// src: PC_PDB_2019 0x14088a390
template <>
AITimeStamp CombatBlackboard::GetValue<AITimeStamp>(const CombatBlackboardKey<AITimeStamp>& arKey) const
{
    BSAutoReadLock lock(&Lock);
    uint32_t uiOffset = 0;
    char buffer[sizeof(AITimeStamp)];      // cleared storage for the default value
    memset(buffer, 0, sizeof(buffer));
    const AITimeStamp& rvalue = Map.m_table.GetAt(&arKey, uiOffset) && !(uiOffset & 0xf0000000)
                                    ? *(const AITimeStamp*)Stack.GetData(uiOffset)
                                    : *new (buffer) AITimeStamp();
    AITimeStamp value = rvalue;
    lock.Release();
    return value;
}
}   // namespace f4m_14088a390

// @f4 0x14088a450
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,CombatBlackboardFlag const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:962
namespace f4m_14088a460 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_14088a460

// @f4 0x14088a510
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,CombatBlackboardMemberBase const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<   bstscattertable.h:962
namespace f4m_14088a520 {
struct Slot {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Slot* data;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void BSFixedString_dtor(Slot* slot);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback over each occupied slot, optionally frees the storage, then syncs the counters.
void BSTScatterTableBase_KillTable_2(Container* container, void (*callback)(Slot*, void**), bool release)
{
    Slot* slot = container->data;
    if (slot) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (slot->field_10) {
                    callback(slot, &slot->field_08);
                    slot->field_10 = 0;
                    BSFixedString_dtor(slot);
                }
                ++slot;
            } while (remaining != 0);
        }
        if (release) {
            void* memory = container->data;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
            container->count = 0;
            container->data = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace f4m_14088a520

// @f4 0x14088a5d0
// CombatObjectT<CombatObject,CombatObjectSaveLoadManager,BGSSaveGameBuffer,BGSLoadGameBuffer>::Load<CombatProjectileAimController>   combatobject.h:47
namespace f4m_14088a5e0 {
// src: modding community (an NiRefObject seen through its first two virtual slots: destructor, then DeleteThis;
// reference count at +8). Named apart from the NiRefObject stand-ins already in these units.
class CountedRefObject {
public:
    virtual ~CountedRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct CountedRefHolder {
    CountedRefObject* object;
};

CountedRefObject* CombatObjectT_Load(void* owner);  // the owner's object

// src: reasoned name (one instance of a getter-into-NiPointer template). Stores the owner's object into the
// counted reference, taking a reference to it and dropping the old one.
void CombatObjectT_Load_2(void* owner, CountedRefHolder* result)
{
    CountedRefObject* object = CombatObjectT_Load(owner);
    CountedRefObject* old = result->object;
    if (old != object) {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
        result->object = object;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
}
}   // namespace f4m_14088a5e0

// @f4 0x14088a660
// CombatBlackboard::Set<AITimeStamp>   combatblackboard.inl:38
namespace f4m_14088a670 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(typename Traits::KeyType arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable::GetAt, inlined (copies the key's value out when it is there).  src: reasoned name
    __forceinline bool GetAt(const typename Traits::KeyType& arKey, typename Traits::ValueType& arValue) const
    {
        const typename Kernel::Entry* entry = Find(arKey);
        const bool bfound = entry != 0;
        if (bfound)
            arValue = entry->value;
        return bfound;
    }
    // Finds the key's entry.  src: reasoned name
    __forceinline const typename Kernel::Entry* Find(const typename Traits::KeyType& arKey) const
    {
        const uint32_t hash = this->CalcHash(arKey);
        const typename Kernel::Entry* result = 0;
        if (this->m_entries) {
            const typename Kernel::Entry* entry = &this->m_entries[hash & (this->m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == arKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != this->m_sentinel);
            }
        }
        return result;
    }
};

// src: PC_PDB_2019
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;    // 00
    volatile long iLock;        // 04
};

// Write-locks a BSReadWriteLock until Release().  src: reasoned name (BSAutoWriteLock)
struct BSAutoWriteLock
{
    BSAutoWriteLock(BSReadWriteLock* apLock) : m_lock(apLock) { m_lock->LockForWrite(); }
    void Release()
    {
        if (m_lock)
            m_lock->UnlockWrite();
    }
    BSReadWriteLock* m_lock;
};

// src: PC_PDB_2019 (vtable: dtor, then pure virtuals)
class CombatBlackboardMemberBase
{
public:
    virtual ~CombatBlackboardMemberBase();
    virtual uint32_t GetSize() const = 0;
    virtual uint32_t GetAlignment() const = 0;
    virtual void Construct(void* apData) const = 0;
    // Destroys the member's value stored at apData.  src: reasoned name
    virtual void Destroy(void* apData) const = 0;

    const char* pName;          // 08
};

// src: PC_PDB_2019
template <class T>
class CombatBlackboardKey : public CombatBlackboardMemberBase
{
};

// src: PC_PDB_2019
class AITimeStamp
{
public:
    float fTimeStamp;           // 00
};

typedef BSTScatterTableTraits<const CombatBlackboardMemberBase*, uint32_t, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const CombatBlackboardMemberBase*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const CombatBlackboardMemberBase*, uint32_t,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    BlackboardMemberTraits;

// src: PC_PDB_2019 (BSTHashMap<const CombatBlackboardMemberBase*, uint32_t, BSTDefaultScatterTable>)
struct BlackboardMemberMap
{
    uint8_t pad00[0x08];
    BSTScatterTable<BlackboardMemberTraits> m_table;    // 08
};

// src: PC_PDB_2019
class CombatBehaviorStack
{
public:
    void CheckBuffer(uint32_t auiSize);

    // Address of the value stored at auiOffset.  src: reasoned name
    void* GetData(uint32_t auiOffset) const { return pBuffer + auiOffset; }
    // Reserves auiSize bytes (rounded up to 4) on top of the stack.  src: reasoned name
    uint32_t Allocate(uint32_t auiSize)
    {
        const uint32_t uinewSize = ((auiSize + 3) & ~3) + uiSize;
        CheckBuffer(uinewSize);
        const uint32_t uioffset = uiSize;
        uiSize = uinewSize;
        return uioffset;
    }

    char* pBuffer;              // 00
    uint32_t uiCapacity;        // 08
    uint32_t uiSize;            // 0c
};

// src: PC_PDB_2019
class CombatBlackboard
{
public:
    template <class T>
    void Set(const CombatBlackboardKey<T>& arKey, const T& arData);

    BlackboardMemberMap Map;        // 00
    CombatBehaviorStack Stack;      // 30
    BSReadWriteLock Lock;           // 40
    uint32_t uiFlags;               // 48
};

// src: PC_PDB_2019 0x14088a670
template <>
void CombatBlackboard::Set<AITimeStamp>(const CombatBlackboardKey<AITimeStamp>& arKey, const AITimeStamp& arData)
{
    BSAutoWriteLock lock(&Lock);
    uint32_t uiOffset;
    const bool bfound = Map.m_table.GetAt(&arKey, uiOffset);
    if (!bfound || (uiOffset & 0xf0000000)) {
        if (bfound && uiOffset != 0xffffffff)
            uiOffset &= 0x0fffffff;
        else
            uiOffset = Stack.Allocate(arKey.GetSize());
        arKey.Construct(Stack.GetData(uiOffset));
        Map.m_table.SetAt(&arKey, uiOffset);
    }
    *(AITimeStamp*)Stack.GetData(uiOffset) = arData;
    lock.Release();
}
}   // namespace f4m_14088a670

// @f4 0x14088a850
// CombatBlackboard::Set<AITimeStamp,float>   combatblackboard.h:101
namespace f4m_14088a860 {
void CombatBlackboard_Set(void* first, void* second, float* value);  // takes the value by address

// src: reasoned name (one instance of a template). Copies the float and passes the copy by address.
void CombatBlackboard_Set_2(void* first, void* second, const float* value)
{
    float copy = *value;
    CombatBlackboard_Set(first, second, &copy);
}
}   // namespace f4m_14088a860

// @f4 0x14088a870
// BSTScatterTableKernel<BSTScatterTableTraits<CombatBlackboardMemberBase const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<CombatBlackboardMemberBase const *>,BSTScat   bstscattertable.h:438
namespace f4m_14088a880 {
struct HashEntry
{
    uint64_t key;
    uint32_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

inline void Construct(HashEntry* entry, const uint64_t* key, const uint32_t* value, HashEntry* next)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint64_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uint32_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Construct(bucket, key, value, table->chainEnd);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Construct(freeEntry, key, value, bucket->next);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Construct(bucket, key, value, table->chainEnd);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_14088a880

// @f4 0x14088a9e0
// BSTScatterTableBase<BSTScatterTableTraits<CombatBlackboardMemberBase const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<CombatBlackboardMemberBase const *>,BSTScatte   bstscattertable.h:1058
namespace f4m_14088a9f0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash(table);
    }
}
}   // namespace f4m_14088a9f0

// @f4 0x14088aa80
// BSScrapArray<BSTTuple<NiPointer<Actor>,NiPoint3> >::BSScrapArray<BSTTuple<NiPointer<Actor>,NiPoint3> >   bsscraparray.inl:35
namespace f4m_14088aa90 {
// A BSTArray of 0x18-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray18 : public BSScrapArrayAllocator, public BSTArrayBase {
};

void BSTArrayBase_ctor(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::BSScrapArray(uint32_t), one instance of the template, written out as a
// free function). Starts empty on the scrap heap and reserves room for the given number of 0x18-byte items.
ScrapArray18* BSScrapArray_ctor(ScrapArray18* array, uint32_t count)
{
    array->heap = 0;
    array->data = 0;
    array->capacity = 0;
    BSTArrayBase_ctor(array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    BSTArrayBase_InitialReserve(array, allocator, count, 0x18);
    return array;
}
}   // namespace f4m_14088aa90

// @f4 0x14088aaf0
// BSTArray<BSTTuple<NiPointer<Actor>,NiPoint3>,BSScrapArrayAllocator>::BSTArray<BSTTuple<NiPointer<Actor>,NiPoint3>,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_14088ab00 {
// A BSTArray of 0x18-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray18 : public BSScrapArrayAllocator, public BSTArrayBase {
};

void BSTArrayBase_ctor(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::BSScrapArray(uint32_t), one instance of the template, written out as a
// free function). Starts empty on the scrap heap and reserves room for the given number of 0x18-byte items.
ScrapArray18* BSTArray_ctor(ScrapArray18* array, uint32_t count)
{
    array->heap = 0;
    array->data = 0;
    array->capacity = 0;
    BSTArrayBase_ctor(array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    BSTArrayBase_InitialReserve(array, allocator, count, 0x18);
    return array;
}
}   // namespace f4m_14088ab00

// @f4 0x14088adb0
// CombatBehaviorContext<CombatBehaviorContextGrenade>::CombatBehaviorContext<CombatBehaviorContextGrenade>
namespace f4m_14088adc0 {
void CombatStaticBlackboard_ctor(void* apThis);

void* CombatBehaviorContext_ctor(void* apThis)
{
	CombatStaticBlackboard_ctor(apThis);
	return apThis;
}
}   // namespace f4m_14088adc0

// @f4 0x14088add0
// CombatBehaviorEventSink<CombatBehaviorContextGrenade,CombatSuppressiveFireRequest>::CombatBehaviorEventSink<CombatBehaviorContextGrenade,CombatSuppressiveFireRequest>   combatbehaviorflowcontrol.inl:336
namespace f4m_14088ade0 {
struct Target;

struct Manager {
    char field_000[0x68];
    Target* target;
};

struct Context {
    char field_000[0x158];
    Manager* manager;
};

struct Request {
    void* field_00;
    void* field_08;
    void* callback;
};

extern __declspec(thread) Context* CombatBehaviorController_pCurrentThread;
extern int CombatEventT_uiEventID;

void CombatPtr_ctor(Request* request, Context* context, char* item);
void CombatBehaviorEventSink_EvalBehaviorFunction();
void CombatEventSource_Register(Target* target, int id, Request* request);

// Builds a request for an item and its context and hands it to the context's target.
char* CombatBehaviorEventSink_ctor(char* object)
{
    Context* context = CombatBehaviorController_pCurrentThread;
    Request request;
    CombatPtr_ctor(&request, context, object ? object - 1 : 0);
    request.callback = CombatBehaviorEventSink_EvalBehaviorFunction;
    CombatEventSource_Register(context->manager->target, CombatEventT_uiEventID, &request);
    return object;
}
}   // namespace f4m_14088ade0

// @f4 0x14088af20
// CombatBehaviorStaticBlackboard<CombatBehaviorContextGrenade,CombatBehaviorContextBase>::CombatBehaviorStaticBlackboard<CombatBehaviorContextGrenade,CombatBehaviorContextBase>
namespace f4m_14088af30 {
void CombatStaticBlackboard_ctor(void* apThis);

void* CombatBehaviorStaticBlackboard_ctor(void* apThis)
{
	CombatStaticBlackboard_ctor(apThis);
	return apThis;
}
}   // namespace f4m_14088af30

// @f4 0x14088af40
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (__cdecl*)(float),CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGrenade,float (__cdecl Comb   combatbehaviortreenode.h:224
namespace f4m_14088af50 {
extern void* DAT_142d0d238[];  // the vtable of CombatBehaviorTreeConditionalNode<...> (decorated .?AV?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorFunc1@P6A_NM@ZV?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextGrenade@@P81@EBAMXZ@@@@@@@@@@) (src: RTTI)

// src: reasoned name. The 3 words copied into the object.
struct CopiedWords3 {
    void* words[3];
};

// src: RTTI (CombatBehaviorTreeConditionalNode<...> (decorated .?AV?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorFunc1@P6A_NM@ZV?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextGrenade@@P81@EBAMXZ@@@@@@@@@@)), seen as its vtable, the copied words and the flag.
struct CombatBehaviorTreeConditionalNodeView_14088af50 {
    void** vtable;  // 00
    char unk08[0x20];
    void* copied0;  // 28
    void* copied1;  // 30
    void* copied2;  // 38
    bool flag;  // 40
};

void CombatBehaviorTreeNode_ctor(CombatBehaviorTreeConditionalNodeView_14088af50* object);  // the base part's constructor

// src: RTTI (CombatBehaviorTreeConditionalNode<...> (decorated .?AV?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorFunc1@P6A_NM@ZV?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextGrenade@@P81@EBAMXZ@@@@@@@@@@)'s constructor, written out as a free function). Builds the base part, sets the vtable,
// copies the 3 words and stores the flag; returns the object.
CombatBehaviorTreeConditionalNodeView_14088af50* CombatBehaviorTreeConditionalNode_ctor(CombatBehaviorTreeConditionalNodeView_14088af50* object, const CopiedWords3* words, bool flag)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = DAT_142d0d238;
    object->copied0 = words->words[0];
    object->copied1 = words->words[1];
    object->copied2 = words->words[2];
    object->flag = flag;
    return object;
}
}   // namespace f4m_14088af50

// @f4 0x14088afa0
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (__cdecl*)(Actor *),CombatBehaviorTree::CombatBehaviorAttacker> > >::CombatBehaviorTreeConditionalNode<CombatBehavio   combatbehaviortreenode.h:224
namespace f4m_14088afb0 {
// Stand-in for CombatBehaviorTreeCreateContextNodeBase (src: RTTI); its default constructor is CombatBehaviorTreeNode_ctor.
class CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900
{
public:
    CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900();
    virtual ~CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900();

    char pad08[0x28 - 0x8];
};

class Actor;

namespace CombatBehaviorTree
{
    class CombatBehaviorAttacker
    {
    public:
        void* value;
    };
}

template <class Function, class Argument>
class CombatBehaviorFunc1
{
public:
    Function function;
    Argument argument;
};

template <class Expression>
class CombatBehaviorExpression
{
public:
    Expression expression;
};

template <class Expression>
class CombatBehaviorTreeConditionalNode : public CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900
{
public:
    CombatBehaviorTreeConditionalNode(const Expression& expression, bool negate);
    virtual ~CombatBehaviorTreeConditionalNode();

    Expression expression;   // 0x28
    bool negate;             // 0x38
};

typedef CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(Actor*), CombatBehaviorTree::CombatBehaviorAttacker> >
    AttackerExpression_14088afb0;

template <>
CombatBehaviorTreeConditionalNode<AttackerExpression_14088afb0>::CombatBehaviorTreeConditionalNode(const AttackerExpression_14088afb0& expression, bool negate)
    : expression(expression), negate(negate)
{
}
}   // namespace f4m_14088afb0

// @f4 0x14088aff0
// CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextGrenade,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext,NiPointer<CombatInventoryItem> const & (__cdecl CombatBeh   combatbehaviortreenode.h:351
namespace f4m_14088b000 {
extern void* DAT_142d0cf98[];
void CombatBehaviorTreeNode_ctor(void* apThis);

void** CombatBehaviorTreeCreateContextNode1_ctor(void** apThis, void* const* apFunc)
{
	CombatBehaviorTreeNode_ctor(apThis);
	*apThis = DAT_142d0cf98;
	apThis[5] = *apFunc;
	return apThis;
}
}   // namespace f4m_14088b000

// @f4 0x14088b030
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextGrenade>::CombatBehaviorTreeCreateContextNode<CombatBehaviorContextGrenade>
namespace f4m_14088b040 {
extern char DAT_142d0cf38;

struct VtableObject {
    void* vtable;
};

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeCreateContextNode_ctor(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &DAT_142d0cf38;
    return object;
}
}   // namespace f4m_14088b040

// @f4 0x14088b060
// CombatBehaviorTreeNodeObject<CombatBehaviorGrenadeFlushTarget>::CombatBehaviorTreeNodeObject<CombatBehaviorGrenadeFlushTarget>
namespace f4m_14088b070 {
extern char DAT_142d0d118;

struct VtableObject {
    void* vtable;
};

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObject_ctor(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &DAT_142d0d118;
    return object;
}
}   // namespace f4m_14088b070

// @f4 0x14088b090
// CombatBehaviorTreeNodeObject<CombatBehaviorGrenadeThrow>::CombatBehaviorTreeNodeObject<CombatBehaviorGrenadeThrow>
namespace f4m_14088b0a0 {
extern char DAT_142d0d058;

struct VtableObject {
    void* vtable;
};

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObject_ctor_2(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &DAT_142d0d058;
    return object;
}
}   // namespace f4m_14088b0a0

// @f4 0x14088b0c0
// CombatBehaviorTreeNodeObject<CombatBehaviorGrenadeThrowAtGroup>::CombatBehaviorTreeNodeObject<CombatBehaviorGrenadeThrowAtGroup>
namespace f4m_14088b0d0 {
extern char DAT_142d0d1d8;

struct VtableObject {
    void* vtable;
};

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObject_ctor_3(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &DAT_142d0d1d8;
    return object;
}
}   // namespace f4m_14088b0d0

// @f4 0x14088b0f0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeFlushTarget>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeFlushTarget>
namespace f4m_14088b100 {
extern char DAT_142d0d0b8;

struct VtableObject {
    void* vtable;
};

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObjectBase_ctor(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &DAT_142d0d0b8;
    return object;
}
}   // namespace f4m_14088b100

// @f4 0x14088b120
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrow>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrow>
namespace f4m_14088b130 {
extern char DAT_142d0cff8;

struct VtableObject {
    void* vtable;
};

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObjectBase_ctor_2(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &DAT_142d0cff8;
    return object;
}
}   // namespace f4m_14088b130

// @f4 0x14088b150
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrowAtGroup>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrowAtGroup>
namespace f4m_14088b160 {
// Behavior tree node wrapping the grenade-throw-at-group behavior.  src: RTTI
struct CombatGrenadeThrowAtGroupNode {
    const void* const* vtable;
};

// Vtable of CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrowAtGroup>.
extern const void* const DAT_142d0d178[];

void CombatBehaviorTreeNode_ctor(CombatGrenadeThrowAtGroupNode* node);

// Constructs the grenade-throw-at-group behavior node on top of its base.  src: RTTI
CombatGrenadeThrowAtGroupNode* CombatBehaviorTreeNodeObjectBase_ctor_3(CombatGrenadeThrowAtGroupNode* node)
{
    CombatBehaviorTreeNode_ctor(node);
    node->vtable = DAT_142d0d178;
    return node;
}
}   // namespace f4m_14088b160

// @f4 0x14088b180
// CombatBlackboardKey<AITimeStamp>::CombatBlackboardKey<AITimeStamp>   combatblackboard.inl:513
namespace f4m_14088b190 {
extern void* DAT_142d0ce28[];  // the vtable of CombatBlackboardKey<AITimeStamp> (src: RTTI)
extern __declspec(thread) uint32_t etMemContextS;  // this thread's context word

class CombatBlackboardKeyRegistry;

// src: RTTI (CombatBlackboardKey<AITimeStamp>), seen as its vtable.
struct CombatBlackboardKeyView_AITimeStamp {
    void** vtable;  // 00
};

void CombatBlackboardMemberBase_ctor(CombatBlackboardKeyView_AITimeStamp* key);  // the base part's constructor
CombatBlackboardKeyRegistry* BSTSingletonImplicit_QInstance_2();  // the registry
void CombatBlackboardManager_AddMember(CombatBlackboardKeyRegistry* registry, CombatBlackboardKeyView_AITimeStamp* key);  // registers the key

// src: RTTI (CombatBlackboardKey<AITimeStamp>'s constructor, written out as a free function). Builds the base part,
// sets the vtable and registers the key with the thread's context word set to 0x71 for the call; returns it.
CombatBlackboardKeyView_AITimeStamp* CombatBlackboardKey_ctor(CombatBlackboardKeyView_AITimeStamp* key)
{
    CombatBlackboardMemberBase_ctor(key);
    key->vtable = DAT_142d0ce28;
    uint32_t saved = etMemContextS;
    etMemContextS = 0x71;
    CombatBlackboardManager_AddMember(BSTSingletonImplicit_QInstance_2(), key);
    etMemContextS = saved;
    return key;
}
}   // namespace f4m_14088b190

// @f4 0x14088b1f0
// CombatBlackboardMember<CombatBlackboardMemberBase,AITimeStamp>::CombatBlackboardMember<CombatBlackboardMemberBase,AITimeStamp>   combatblackboard.h:54
namespace f4m_14088b200 {
extern char DAT_142d0cdd8;

struct VtableObject {
    void* vtable;
};

void CombatBlackboardMemberBase_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBlackboardMember_ctor(VtableObject* object)
{
    CombatBlackboardMemberBase_ctor(object);
    object->vtable = &DAT_142d0cdd8;
    return object;
}
}   // namespace f4m_14088b200

// @f4 0x14088b220
// CombatDelegate<void __cdecl(CombatSuppressiveFireRequest &)>::CombatDelegate<void __cdecl(CombatSuppressiveFireRequest &)>   combatdelegate.h:87
namespace f4m_14088b230 {
struct IndexedRange
{
    const int32_t* firstIndex;
    int32_t length;
};

struct RangeView
{
    IndexedRange range;
    const void* owner;
};

IndexedRange* CombatPtr_ctor(IndexedRange* range, const int32_t* firstIndex, int32_t endIndex);

RangeView* CombatDelegate_ctor(RangeView* view, const int32_t* firstIndex, int32_t endIndex,
                         const void* owner)
{
    CombatPtr_ctor(&view->range, firstIndex, endIndex);
    view->owner = owner;
    return view;
}
}   // namespace f4m_14088b230

// @f4 0x14088b250
// CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGrenade,CombatBehaviorContextBase> >::CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGren   combatblackboard.inl:580
namespace f4m_14088b260 {
// src: reasoned name. One field of a data layout: it constructs its part of the block (virtual slot 3).
class LayoutField {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Construct(void* part);  // 03 (reasoned name)

    char unk08[8];
    uint32_t offset;  // 10
};

// src: reasoned name. A data layout: its fields and the size of the block they describe.
struct DataLayout {
    LayoutField** fields;  // 00
    uint32_t capacity;     // 08
    char unk0C[4];
    uint32_t count;        // 10
    char unk14[4];
    uint32_t size;         // 18
};

// src: reasoned name. An object whose data block at +0x30 is described by a layout.
struct LayoutData30 {
    char unk00[0x30];
    char block[1];  // 30
};

DataLayout* BSTSingletonImplicit_QInstance();  // the layout of the block

// src: reasoned name (one instance of a template). Clears the block and lets every field of the layout construct
// its part; returns the object.
LayoutData30* CombatStaticBlackboard_ctor(LayoutData30* object)
{
    DataLayout* layout = BSTSingletonImplicit_QInstance();
    if (layout->count) {
        memset(object->block, 0, layout->size);
        for (uint32_t i = 0; i < layout->count; ++i) {
            LayoutField* field = layout->fields[i];
            field->Construct(reinterpret_cast<char*>(object) + field->offset);
        }
    }
    return object;
}
}   // namespace f4m_14088b260

// @f4 0x14088b2d0
// CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGrenade,CombatBehaviorContextBase> >::CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<Com
namespace f4m_14088b2e0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* CombatStaticBlackboardMemberArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_14088b2e0

// @f4 0x14088b300
// CombatBehaviorTreeGrenade::CombatBehaviorTreeGrenade   combatbehaviorrangedgrenade.cpp:70
namespace f4m_14088b310 {
// The behavior tree object constructed here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeGrenade {
    const void* const* vtable;
};

// vtable of CombatBehaviorTreeGrenade (src: RTTI)
extern const void* const DAT_142d0ce90[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);

// src: RTTI + STRING "Grenade": constructor of CombatBehaviorTreeGrenade
CombatBehaviorTreeGrenade* ConstructCombatBehaviorTreeGrenade(CombatBehaviorTreeGrenade* tree)
{
    CombatBehaviorTree_ctor(tree, "Grenade");
    tree->vtable = DAT_142d0ce90;
    return tree;
}
}   // namespace f4m_14088b310

// @f4 0x14088b380
// BSTArray<BSTTuple<NiPointer<Actor>,NiPoint3>,BSScrapArrayAllocator>::~BSTArray<BSTTuple<NiPointer<Actor>,NiPoint3>,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_14088b390 {
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }

    long uiRefCount;  // 08
};

class Actor : public TESForm, public BSHandleRefObject
{
};

template <class T>
class NiPointer
{
public:
    NiPointer() : pObject(0) {}
    ~NiPointer()
    {
        if (pObject) {
            pObject->DecRefCount();
        }
    }

    T* pObject;  // 00
};

// A two-member value type, as the array stores it.
// src: PC_PDB_2019 0x14088b390
template <class First, class Second>
struct BSTTuple
{
    First first;    // 00
    Second second;  // sizeof(First)
};

// The scrap heap block a BSTArray's elements come from.  src: RTTI
class BSScrapArrayAllocator
{
public:
    void Deallocate();

    void* pScrapHeap;   // 00
    void* data;         // 08
    uint32_t capacity;  // 10
};

// The base's out-of-line destructor (not declared in BSTArray.h yet).
void BSTArrayBase_dtor(BSTArrayBase* apArray);

// The engine's dynamic array.
// src: PC_PDB_2019 0x14088b390 (Game/AI/Combat/CombatBehaviorRangedGrenade.cpp)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        T* pItems = static_cast<T*>(Allocator::data);
        if (pItems) {
            const uint32_t uiCount = size;
            for (uint32_t i = 0; i < uiCount; ++i) {
                pItems[i].first.~NiPointer<Actor>();
            }
            Allocator::Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(static_cast<BSTArrayBase*>(this));
    }
};

template class BSTArray<BSTTuple<NiPointer<Actor>, NiPoint3>, BSScrapArrayAllocator>;
}   // namespace f4m_14088b390

// @f4 0x14088b4a0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,CombatBlackboardFlag const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:1024
namespace f4m_14088b4b0 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_14088b4b0

// @f4 0x14088b560
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,CombatBlackboardMemberBase const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<   bstscattertable.h:1024
namespace f4m_14088b570 {
struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

struct EntryTable
{
    uint32_t unknown000;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint8_t unknown010[0x10];
    TableEntry* entries;
};

struct MemoryPool;

void BSTScatterTableKernel_NoOpFunctor_2(TableEntry* entry, void** value);
void BSFixedString_dtor(TableEntry* entry);
void MemoryManager_UpdateInitState(MemoryPool* pool, int* initState);
void MemoryManager_Deallocate(MemoryPool* pool, void* memory, int flags);  // MemoryManager::Deallocate (src: CommonLibF4 id 1582181)

extern MemoryPool DAT_1438cc980;  // g_mainHeap (src: F4SE 0.6.23 GameAPI.cpp)
extern int DAT_1438cce00;

inline void FreeMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
}

// Releases every used entry, frees the entry block and leaves the table empty.
void BSTScatterTableBase_dtor_2(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry != NULL)
    {
        uint32_t remaining = table->capacity;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                BSTScatterTableKernel_NoOpFunctor_2(entry, &entry->value);
                entry->next = NULL;
                BSFixedString_dtor(entry);
            }
            ++entry;
        }

        FreeMemory(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = NULL;
        table->lastFree = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->lastFree = 0;
    }
}
}   // namespace f4m_14088b570

// @f4 0x14088b6f0
// CombatBehaviorContext<CombatBehaviorContextGrenade>::~CombatBehaviorContext<CombatBehaviorContextGrenade>
namespace f4m_14088b700 {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An object called through a virtual slot with its address inside the owner.
struct ChildLink {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4(void* target) = 0;

    uint64_t field_8;
    uint32_t offset;
};

PointerArray* BSTSingletonImplicit_QInstance(void* object);

void CombatBehaviorContext_dtor(void* object) {
    PointerArray* children = BSTSingletonImplicit_QInstance(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace f4m_14088b700

// @f4 0x14088b750
// CombatBehaviorEventSink<CombatBehaviorContextGrenade,CombatSuppressiveFireRequest>::~CombatBehaviorEventSink<CombatBehaviorContextGrenade,CombatSuppressiveFireRequest>   combatbehaviorflowcontrol.inl:349
namespace f4m_14088b760 {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* CombatBehaviorController_pCurrentThread;  // this thread's current state object

class EventHandler;

// src: reasoned name. What the state object leads to: the event handler at +0x68.
struct ThreadStateOwner {
    char unk00[0x68];
    EventHandler* handler;  // 68
};

// src: reasoned name. The part of the state object holding the owner.
struct ThreadStateView158 {
    char unk000[0x158];
    ThreadStateOwner* owner;  // 158
};

// src: reasoned name. The part of the object before the one the caller holds (0x1 bytes).
struct EventObjectFront1 {
    char unk[0x1];
};

// src: reasoned name. The part of the object the caller holds.
struct EventObjectBack {
    char unk;
};

// src: reasoned name. The object the event is about, reached from the part the caller holds.
struct EventObject1 : public EventObjectFront1, public EventObjectBack {
};

// src: reasoned name. A handle to the object, built for the event.
struct EventObjectHandle {
    void* value;  // 00
    void* unk08;  // 08
};

EventObjectHandle* CombatPtr_ctor(EventObjectHandle* handle, ThreadState* state, void* object);  // makes the handle
void CombatEventSource_Unregister(EventHandler* handler, uint32_t event, EventObjectHandle* handle);  // sends the event

extern uint32_t CombatEventT_uiEventID;  // the event's id

// src: reasoned name (one instance of a template). Makes a handle to the whole object with the running thread's state
// and sends the event to that state's event handler.
void CombatBehaviorEventSink_dtor(EventObjectBack* part)
{
    ThreadState* state = CombatBehaviorController_pCurrentThread;
    EventObject1* object = static_cast<EventObject1*>(part);
    EventHandler* handler = reinterpret_cast<ThreadStateView158*>(state)->owner->handler;
    EventObjectHandle handle;
    CombatEventSource_Unregister(handler, CombatEventT_uiEventID, CombatPtr_ctor(&handle, state, object));
}
}   // namespace f4m_14088b760

// @f4 0x14088b7b0
// CombatBehaviorStaticBlackboard<CombatBehaviorContextGrenade,CombatBehaviorContextBase>::~CombatBehaviorStaticBlackboard<CombatBehaviorContextGrenade,CombatBehaviorContextBase>
namespace f4m_14088b7c0 {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An object called through a virtual slot with its address inside the owner.
struct ChildLink {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4(void* target) = 0;

    uint64_t field_8;
    uint32_t offset;
};

PointerArray* BSTSingletonImplicit_QInstance(void* object);

void CombatBehaviorStaticBlackboard_dtor(void* object) {
    PointerArray* children = BSTSingletonImplicit_QInstance(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace f4m_14088b7c0

// @f4 0x14088b8d0
// CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGrenade,CombatBehaviorContextBase> >::~CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGre   combatblackboard.inl:601
namespace f4m_14088b8e0 {
struct FieldDescriptor;
struct FieldDispatch
{
    void* metadataMethods[4];
    void (*visit)(FieldDescriptor* descriptor, void* field);
};

struct FieldDescriptor
{
    FieldDispatch* dispatch;
    const char* name;
    uint32_t offset;
};

struct FieldArray
{
    FieldDescriptor** entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;
};

struct FieldOwner
{
    void CombatStaticBlackboard_dtor();
};

FieldArray* BSTSingletonImplicit_QInstance(FieldOwner* owner);

void FieldOwner::CombatStaticBlackboard_dtor()
{
    FieldArray* fields = BSTSingletonImplicit_QInstance(this);
    if (fields->count)
    {
        for (uint32_t index = 0; index < fields->count; ++index)
        {
            FieldDescriptor* descriptor = fields->entries[index];
            descriptor->dispatch->visit(descriptor, reinterpret_cast<unsigned char*>(this) + descriptor->offset);
        }
    }
}
}   // namespace f4m_14088b8e0

// @f4 0x14088b930
// CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGrenade,CombatBehaviorContextBase> >::~CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<Co
namespace f4m_14088b940 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void CombatStaticBlackboardMemberArray_dtor(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_14088b940

// @f4 0x14088b990
// CombatBehaviorContextGrenade::~CombatBehaviorContextGrenade
namespace f4m_14088b9a0 {
extern unsigned CombatEventT_uiEventID;
extern unsigned tls_index;

struct CombatBehaviorThread;
struct CombatController;

struct CombatProjectileAimController
{
    virtual void unk00();
    virtual void DeleteThis() = 0;
    long m_uiRefCount; // +8  // src: PDB 1.10.155
};

struct WeaponInstanceData
{
    virtual void Release(int flags) = 0;
    long BSIntrusiveRefCounted; // +8  // src: PDB 1.10.155
};

struct CombatPtr
{
    void* ptr;
    void* extension;
};

struct CombatBehaviorThread
{
    char pad[0x158];
    CombatController* pController; // +0x158  // src: PDB 1.10.155
};

struct CombatController
{
    char pad[0x68];
    void* pCombatController; // +0x68  // src: PDB 1.10.155
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

CombatPtr* CombatPtr_ctor(CombatPtr* out, CombatBehaviorThread* thread, void* context);
void CombatEventSource_Unregister(void* controller, unsigned int eventId, const CombatPtr* combatPtr);

struct CombatBlackboardMember
{
    virtual void unk0();
    virtual void unk1();
    virtual void unk2();
    virtual void unk3();
    virtual void apply(void* target) = 0;
    unsigned long long pad; // +8
    unsigned int field10; // +0x10
};

struct SingletonArray
{
    CombatBlackboardMember** pBuffer; // +0
    char pad[8];
    int iSize; // +0x10
};

SingletonArray* BSTSingletonImplicit_QInstance();

class CombatBehaviorContextGrenade
{
public:
    ~CombatBehaviorContextGrenade(); // src: PC_PDB_2019 0x14088b9a0
private:
    char gap0; // +0  // src: PDB 1.10.155
    char pad1[7];
    CombatProjectileAimController* spAimController; // +8  // src: PDB 1.10.155
    struct WeaponInstance
    {
        void* pObject;
        WeaponInstanceData* spInstanceData; // +8
    };
    WeaponInstance Weapon; // +0x10  // src: PDB 1.10.155
};

CombatBehaviorContextGrenade::~CombatBehaviorContextGrenade()
{
    WeaponInstanceData* instanceData = Weapon.spInstanceData;
    if (instanceData != nullptr)
    {
        unsigned int newRefCount = _InterlockedDecrement(&instanceData->BSIntrusiveRefCounted);
        if (newRefCount == 0)
            instanceData->Release(1);
    }

    CombatProjectileAimController* aimController = spAimController;
    if (aimController != nullptr)
    {
        unsigned int newRefCount = _InterlockedDecrement(&aimController->m_uiRefCount);
        if (newRefCount == 0)
            aimController->DeleteThis();
    }

    uintptr_t contextAddress = reinterpret_cast<uintptr_t>(this) + 1;
    unsigned int zero = 0;
    CombatBehaviorThread* thread = CombatBehaviorController_pCurrentThread;
    CombatBehaviorContextGrenade* context;
    if (contextAddress != 0)
        context = reinterpret_cast<CombatBehaviorContextGrenade*>(contextAddress - 1);
    else
        context = reinterpret_cast<CombatBehaviorContextGrenade*>(zero);

    void* combatController = thread->pController->pCombatController;
    CombatPtr combatPtr;
    CombatPtr* result = CombatPtr_ctor(&combatPtr, thread, context);
    CombatEventSource_Unregister(combatController, CombatEventT_uiEventID, result);

    SingletonArray* array = BSTSingletonImplicit_QInstance();
    bool hasMembers = array->iSize != 0;
    if (hasMembers)
    {
        for (unsigned int memberIndex = 0; memberIndex < (unsigned int)array->iSize; ++memberIndex)
        {
            CombatBlackboardMember* member = array->pBuffer[memberIndex];
            char* target = &this->gap0 + member->field10;
            member->apply(target);
        }
    }
}
}   // namespace f4m_14088b9a0

// @f4 0x14088ba80
// CombatBlackboardManager::~CombatBlackboardManager
namespace f4m_14088ba90 {
// src: reasoned name. The part at +0x38, handled first.
class Part38 {
public:
    void BSTScatterTableBase_dtor();
};

// src: reasoned name. The part at +8, handled second.
class Part08 {
public:
    void BSTScatterTableBase_dtor_2();
};

// src: reasoned name. An object with two embedded parts.
class TwoPartOwner {
public:
    void CombatBlackboardManager_dtor();

    void* unk00;    // 00
    Part08 second;  // 08
    char unk09[0x38 - 9];
    Part38 first;  // 38
};

// Handles the part at +0x38, then the part at +8.
void TwoPartOwner::CombatBlackboardManager_dtor()
{
    first.BSTScatterTableBase_dtor();
    second.BSTScatterTableBase_dtor_2();
}
}   // namespace f4m_14088ba90

// @f4 0x14088baa0
// NiPointer<CombatProjectileAimController>::operator=   nismartpointer.h:155
namespace f4m_14088bab0 {
// src: modding community (NiRefObject: virtual destructor, DeleteThis at slot 1, reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct NiPointer {
    NiRefObject* object;
};

// src: reasoned name (NiPointer<T>::operator=(T*), one instance of the template). Takes a reference to other,
// stores it and drops the old reference, deleting the old object when it was the last.
NiPointer* NiPointer_op_assign(NiPointer* self, NiRefObject* other)
{
    NiRefObject* old = self->object;
    if (old != other) {
        if (other) {
            _InterlockedIncrement(&other->refCount);
        }
        self->object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
    return self;
}
}   // namespace f4m_14088bab0

// @f4 0x14088bbc0
// BSTScatterTableEntry<unsigned int,CombatBlackboardFlag const *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_14088bbd0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_destructor(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14088bbd0

// @f4 0x14088bc10
// BSTScatterTableEntry<BSFixedString,CombatBlackboardMemberBase const *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_14088bc20 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedString_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14088bc20

// @f4 0x14088bc70
// BSTTuple<NiPointer<Actor>,NiPoint3>::`scalar deleting destructor'
namespace f4m_14088bc80 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

typedef void (*FUN_VTABLE_DTOR_140108ae0)(void*);

struct RefCounted_140108ae0 {
    void** vtable;
    volatile long refCount;
};

struct FUN_140108ae0_Struct {
    RefCounted_140108ae0* ptr;
};

extern "C" FUN_140108ae0_Struct* BSTTuple_scalar_deleting_destructor(FUN_140108ae0_Struct* self, int flags)
{
    RefCounted_140108ae0* obj = self->ptr;
    if (obj != nullptr) {
        RefCounted_140108ae0* base = reinterpret_cast<RefCounted_140108ae0*>(
            reinterpret_cast<uint8_t*>(obj) + 0x20);
        long prev = _InterlockedExchangeAdd(&base->refCount, -1);
        if (((prev - 1) & 0x3ff) == 0) {
            FUN_VTABLE_DTOR_140108ae0 dtor =
                reinterpret_cast<FUN_VTABLE_DTOR_140108ae0>(base->vtable[1]);
            dtor(base);
        }
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_14088bc80

// @f4 0x14088bcf0
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (__cdecl*)(float),CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGrenade,float (__cdecl Comb
namespace f4m_14088bd00 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeConditionalNode_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14088bd00

// @f4 0x14088bd50
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (__cdecl*)(Actor *),CombatBehaviorTree::CombatBehaviorAttacker> > >::`scalar deleting destructor'
namespace f4m_14088bd60 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeConditionalNode_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14088bd60

// @f4 0x14088bdb0
// CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextGrenade,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext,NiPointer<CombatInventoryItem> const & (__cdecl CombatBeh
namespace f4m_14088bdc0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeCreateContextNode1_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14088bdc0

// @f4 0x14088be10
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextGrenade>::`scalar deleting destructor'
namespace f4m_14088be20 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeCreateContextNode_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14088be20

// @f4 0x14088be70
// CombatBehaviorTreeNodeObject<CombatBehaviorGrenadeFlushTarget>::`scalar deleting destructor'
namespace f4m_14088be80 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14088be80

// @f4 0x14088bed0
// CombatBehaviorTreeNodeObject<CombatBehaviorGrenadeThrow>::`scalar deleting destructor'
namespace f4m_14088bee0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14088bee0

// @f4 0x14088bf30
// CombatBehaviorTreeNodeObject<CombatBehaviorGrenadeThrowAtGroup>::`scalar deleting destructor'
namespace f4m_14088bf40 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject_scalar_deleting_destructor_3(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14088bf40

// @f4 0x14088bf90
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeFlushTarget>::`scalar deleting destructor'
namespace f4m_14088bfa0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObjectBase_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14088bfa0

// @f4 0x14088bff0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrow>::`scalar deleting destructor'
namespace f4m_14088c000 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObjectBase_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14088c000

// @f4 0x14088c050
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrowAtGroup>::`scalar deleting destructor'
namespace f4m_14088c060 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObjectBase_scalar_deleting_destructor_3(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14088c060

// @f4 0x14088c0b0
// CombatBlackboardKey<AITimeStamp>::`scalar deleting destructor'
namespace f4m_14088c0c0 {
struct MemoryManager;
class CombatBlackboardMemberBase;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void CombatBlackboardMemberBase_dtor(CombatBlackboardMemberBase* member);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

CombatBlackboardMemberBase* CombatBlackboardKey_scalar_deleting_destructor(CombatBlackboardMemberBase* member, uint32_t flags)
{
    CombatBlackboardMemberBase_dtor(member);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, member, false);
    }
    return member;
}
}   // namespace f4m_14088c0c0

// @f4 0x14088c110
// CombatBlackboardMember<CombatBlackboardMemberBase,AITimeStamp>::`scalar deleting destructor'
namespace f4m_14088c120 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBlackboardMemberBase_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBlackboardMember_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    CombatBlackboardMemberBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14088c120

// @f4 0x14088c170
// CombatBehaviorContextGrenade::`scalar deleting destructor'
namespace f4m_14088c180 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorContextGrenade_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorContextGrenade_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    CombatBehaviorContextGrenade_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14088c180

// @f4 0x14088c1d0
// CombatBehaviorContext<CombatBehaviorContextGrenade>::Abort   combatbehaviorcontext.inl:23
namespace f4m_14088c1e0 {
// Per-thread state with a pending mode and its parent's state.  src: reasoned name
struct ThreadState {
    char unknown000[0x148];
    int32_t mode;
    char unknown14c[4];
    uint32_t flags;
    char unknown154[0xc];
    ThreadState* parent;

    bool IsPending() const { return (flags >> 3) & 1; }
};

extern __declspec(thread) ThreadState* CombatBehaviorController_pCurrentThread;

// src: reasoned name
struct Worker {
    char unknown000[1];

    void CombatBehaviorContext_Abort();
    void CombatBehaviorContext_Fail();
};

// Drops the thread's pending mode unless its parent is in the same mode, then carries on.
void Worker::CombatBehaviorContext_Abort()
{
    ThreadState* state = CombatBehaviorController_pCurrentThread;
    if (state->mode == 2 && state->IsPending() && (!state->parent || state->parent->mode != 2)) {
        state->mode = 0;
        state->flags &= ~8u;
    }
    CombatBehaviorContext_Fail();
}
}   // namespace f4m_14088c1e0

// @f4 0x14088c240
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextGrenade>::Abort   combatbehaviortreenode.inl:287
namespace f4m_14088c250 {
struct Ptr {
    unsigned __int64 m_base;
    char m_pad_0x8[0x118];
    unsigned m_off;
};

extern "C" void CombatBehaviorContext_Abort(unsigned __int64, Ptr*);
void CombatBehaviorTreeCreateContextNode_Abort(int, Ptr* p) { CombatBehaviorContext_Abort(p->m_off + p->m_base, p); }
}   // namespace f4m_14088c250

// @f4 0x14088c250
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeFlushTarget>::Abort   combatbehaviortreenode.inl:48
namespace f4m_14088c260 {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void CombatBehaviorTreeNodeObjectBase_Abort()
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_14088c260

// @f4 0x14088c280
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrow>::Abort   combatbehaviortreenode.inl:48
namespace f4m_14088c290 {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void CombatBehaviorTreeNodeObjectBase_Abort_2()
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_14088c290

// @f4 0x14088c2b0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrowAtGroup>::Abort   combatbehaviortreenode.inl:48
namespace f4m_14088c2c0 {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void CombatBehaviorTreeNodeObjectBase_Abort_3()
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_14088c2c0

// @f4 0x14088c2e0
// NiPointer<CombatProjectileAimController>::Acquire   nismartpointer.h:72
namespace f4m_14088c2f0 {
// src: modding community (NiRefObject: reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();

    long refCount;  // 08
};

// src: reasoned name (one instance of a smart-pointer helper template). Takes a reference to the object, if any,
// and returns it; the first argument is unused.
NiRefObject* NiPointer_Acquire(void* unused, NiRefObject* object)
{
    if (object) {
        _InterlockedIncrement(&object->refCount);
    }
    return object;
}
}   // namespace f4m_14088c2f0

// @f4 0x14088c2f0
// CombatSuppressiveFireRequest::AddSuppressor   combattacticalutilities.h:89
namespace f4m_14088c300 {
// Reasoned: updates only for a positive time step.
struct FUN_14088c300_Object
{
    void BSTArray_Add(float step);
    void CombatSuppressiveFireRequest_AddSuppressor(float step);
};

void FUN_14088c300_Object::CombatSuppressiveFireRequest_AddSuppressor(float step)
{
    if (step > 0.0f)
        BSTArray_Add(step);
}
}   // namespace f4m_14088c300

// @f4 0x14088c300
// BSTArray<BSTTuple<float,CombatController *>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14088c310 {
// A BSTArray of 0x10-byte items on the engine heap (allocator at +0, count at +0x10).
struct HeapArray10 : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0x10-byte item through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized(HeapArray10* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, 0x10);
}
}   // namespace f4m_14088c310

// @f4 0x14088c340
// BSTArray<BSTTuple<NiPointer<Actor>,NiPoint3>,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14088c350 {
// A BSTArray of 0x18-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray18 : public BSScrapArrayAllocator, public BSTArrayBase {
};

// src: reasoned name (BSScrapArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0x18-byte item through the scrap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_2(ScrapArray18* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, 0x18);
}
}   // namespace f4m_14088c350

// @f4 0x14088c380
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<CombatBlackboardMemberBase const *,unsigned int,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_14088c390 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_14088c390

// @f4 0x14088c450
// BSTArray<BSTTuple<NiPointer<Actor>,NiPoint3>,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_14088c460 {
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }

    long uiRefCount;  // 08
};

class Actor : public TESForm, public BSHandleRefObject
{
};

template <class T>
class NiPointer
{
public:
    NiPointer() : pObject(0) {}
    ~NiPointer()
    {
        if (pObject) {
            pObject->DecRefCount();
        }
    }

    T* pObject;  // 00
};

// A two-member value type, as the array stores it.
// src: RTTI
template <class First, class Second>
struct BSTTuple
{
    First first;    // 00
    Second second;  // sizeof(First)
};

// The scrap heap block a BSTArray's elements come from.  src: RTTI
class BSScrapArrayAllocator
{
public:
    void Deallocate();

    void* pScrapHeap;   // 00
    void* data;         // 08
    uint32_t capacity;  // 10
};

// The engine's dynamic array.  src: RTTI
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear(bool abFreeMemory);
};

// Releases every element; a free request returns the block to the scrap heap.
// src: PC_PDB_2019 0x14088c460 (Game/AI/Combat/CombatBehaviorRangedGrenade.cpp)
template <class T, class Allocator>
void BSTArray<T, Allocator>::Clear(bool abFreeMemory)
{
    T* pItems = static_cast<T*>(Allocator::data);
    if (pItems) {
        const uint32_t uiCount = size;
        for (uint32_t i = 0; i < uiCount; ++i) {
            pItems[i].first.~NiPointer<Actor>();
        }
        if (abFreeMemory) {
            Allocator::Deallocate();
        }
        size = 0;
    }
}

template class BSTArray<BSTTuple<NiPointer<Actor>, NiPoint3>, BSScrapArrayAllocator>;
}   // namespace f4m_14088c460

// @f4 0x14088c500
// CombatBlackboardMember<CombatBlackboardMemberBase,AITimeStamp>::CreateObject   combatblackboard.h:58
namespace f4m_14088c510 {
// src: reasoned name (one instance of a container template; the first parameter is the unused owner). Copies the
// 32-bit value into the slot when there is one (placement new).
void CombatBlackboardMember_CreateObject(void* owner, uint32_t* slot, const uint32_t* value)
{
    new (slot) uint32_t(*value);
}
}   // namespace f4m_14088c510

// @f4 0x14088c510
// CombatBlackboardMember<CombatBlackboardMemberBase,AITimeStamp>::CreateObject   combatblackboard.h:57
namespace f4m_14088c520 {
// src: reasoned name (one instance of a container template; the first parameter is the unused owner). Puts -FLT_MAX
// in the slot when there is one (placement new).
void CombatBlackboardMember_CreateObject_2(void* owner, float* slot)
{
    new (slot) float(-FLT_MAX);
}
}   // namespace f4m_14088c520

// @f4 0x14088c520
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,CombatBlackboardFlag const *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_14088c530 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14088c530

// @f4 0x14088c560
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<CombatBlackboardMemberBase const *,unsigned int,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_14088c570 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_2(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14088c570

// @f4 0x14088c5a0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString,CombatBlackboardMemberBase const *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_14088c5b0 {
struct MemoryManager;
struct EntryAllocator;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_3(EntryAllocator*, void* allocation)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Deallocate(&DAT_1438cc980, allocation, false);
}
}   // namespace f4m_14088c5b0

// @f4 0x14088c5f0
// CombatBlackboardMember<CombatBlackboardMemberBase,AITimeStamp>::DestroyObject   combatblackboard.h:59
namespace f4m_14088c600 {
// Does nothing (an empty override or callback).
void CombatBlackboardMember_DestroyObject()
{
}
}   // namespace f4m_14088c600

// @f4 0x14088c600
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,CombatBlackboardFlag const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:211
namespace f4m_14088c610 {
void BSTScatterTableKernel_DestructEntry(void* rcx)
{
    *(void**)((char*)rcx + 0x10) = nullptr;
}
}   // namespace f4m_14088c610

// @f4 0x14088c610
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,CombatBlackboardMemberBase const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocato   bstscattertable.h:211
namespace f4m_14088c620 {
void BSFixedString_dtor(void*);

class TESObjectREFR {
public:
    void BSTScatterTableKernel_DestructEntry_2();
};

void TESObjectREFR::BSTScatterTableKernel_DestructEntry_2()
{
    *reinterpret_cast<void**>(reinterpret_cast<char*>(this) + 0x10) = nullptr;
    BSFixedString_dtor(this);
}
}   // namespace f4m_14088c620

// @f4 0x14088c620
// BSTArray<BSTTuple<NiPointer<Actor>,NiPoint3>,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_14088c630 {
class HandleReference
{
public:
    virtual ~HandleReference();
    virtual void DeleteThis() throw();

    long references;
};

struct FormHeader
{
    void* vtable;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t runtimeFlags;
    uint8_t formType;
};

struct WorldReference
{
    FormHeader form;
    HandleReference handle;
};

struct ReferenceEntry
{
    WorldReference* reference;

    ~ReferenceEntry() throw()
    {
        WorldReference* object = reference;
        if (object)
        {
            HandleReference* handle = &object->handle;
            if (!(_InterlockedDecrement(&handle->references) & 0x3ff))
                handle->DeleteThis();
        }
    }

    void* owner;
    uint64_t flags;
};

struct ReferenceArray
{
    void* allocator;
    ReferenceEntry* entries;
};

void BSTArray_DestructItems(ReferenceArray* array, uint32_t first, uint32_t count)
{
    ReferenceEntry* entry = array->entries + first;
    if (count != 0)
    {
        size_t remaining = count;
        do
        {
            entry->~ReferenceEntry();
            ++entry;
        } while (--remaining != 0);
    }
}
}   // namespace f4m_14088c630

// @f4 0x14088c690
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (__cdecl*)(float),CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGrenade,float (__cdecl Comb   combatbehaviortreenode.inl:214
namespace f4m_14088c6a0 {
// addr: 0x14088c6a0
// src: reasoned from PC_PDB_2019 0x14088c6a0 (CombatBehaviorTreeConditionalNode grenade expression Enter)

struct ValueEntry14088c6a0
{
    void* unk00;
    uint32_t offset;
    uint32_t unk0C;
};

struct ValueArray14088c6a0
{
    uint64_t base;
    uint64_t unk08;
    uint32_t flags;
    uint32_t unk14;
    union
    {
        ValueEntry14088c6a0* heapEntries;
        ValueEntry14088c6a0 localEntries[1];
    };

    ValueEntry14088c6a0* GetEntries() // inlined accessor
    {
        return (flags & 0x80000000) ? localEntries : heapEntries;
    }
};

struct ValueHandle14088c6a0
{
    ValueArray14088c6a0* values;
    uint32_t index;
};

struct CombatBehaviorThread14088c6a0
{
    char pad000[0x128];
    ValueHandle14088c6a0 handle;
    char pad138[0x148 - 0x138];
    int eState;
};

// CombatBehaviorThread::Ascend
void CombatBehaviorThread_Ascend(CombatBehaviorThread14088c6a0* apThread);
// CombatBehaviorThread::Descend
void CombatBehaviorThread_Descend(CombatBehaviorThread14088c6a0* apThread, unsigned int aChild);

extern __declspec(thread) CombatBehaviorThread14088c6a0* CombatBehaviorController_pCurrentThread;

inline void* GetValuePointer14088c6a0(ValueArray14088c6a0* const& values, const uint32_t& index) // inlined accessor
{
    return (void*)(values->GetEntries()[index].offset + values->base);
}

struct ContextBaseA14088c6a0
{
    uint64_t unk00;
};

struct ContextBaseB14088c6a0
{
    uint64_t unk00;
};

struct CombatBehaviorContextGrenade : ContextBaseA14088c6a0, ContextBaseB14088c6a0
{
    float Test() const;
};

typedef float (CombatBehaviorContextGrenade::*MemberFunc14088c6a0)() const;

struct Expression14088c6a0
{
    bool (*func)(float);
    MemberFunc14088c6a0 member;

    operator bool() const // inlined accessor
    {
        CombatBehaviorThread14088c6a0* pThread = CombatBehaviorController_pCurrentThread;
        ValueHandle14088c6a0 handle = pThread->handle;
        return func((((CombatBehaviorContextGrenade*)GetValuePointer14088c6a0(handle.values, handle.index))->*member)());
    }
};

struct ConditionalNode14088c6a0
{
    char pad00[0x28];
    Expression14088c6a0 expression;
    bool bFailState;
};

void CombatBehaviorTreeConditionalNode_Enter(const ConditionalNode14088c6a0* node, CombatBehaviorThread14088c6a0* apThread)
{
    if (node->expression)
    {
        CombatBehaviorThread_Descend(apThread, 0);
        return;
    }
    if (node->bFailState)
        apThread->eState = 1;
    CombatBehaviorThread_Ascend(apThread);
}
}   // namespace f4m_14088c6a0

// @f4 0x14088c730
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (__cdecl*)(Actor *),CombatBehaviorTree::CombatBehaviorAttacker> > >::Enter   combatbehaviortreenode.inl:214
namespace f4m_14088c740 {
extern "C" void* CombatBehaviorTree_CombatBehaviorAttacker_op_convert(void* self);
extern "C" void CombatBehaviorThread_Descend(void* self, int value);
extern "C" void CombatBehaviorThread_Ascend(void* self);

struct Cls_14088c740 {
    uint8_t unk00[0x28];
    bool (__fastcall* fn28)(void*);
    uint8_t unk30[0x08];
    uint8_t unk38;
};

struct Cls_14088c740_arg {
    uint8_t unk00[0x148];
    uint32_t field148;
};

extern "C" void CombatBehaviorTreeConditionalNode_Enter_2(Cls_14088c740* self, Cls_14088c740_arg* arg)
{
    void* p = CombatBehaviorTree_CombatBehaviorAttacker_op_convert(reinterpret_cast<uint8_t*>(self) + 0x30);
    if (self->fn28(p)) {
        CombatBehaviorThread_Descend(arg, 0);
        return;
    }
    if (self->unk38 != 0) {
        arg->field148 = 1;
    }
    CombatBehaviorThread_Ascend(arg);
}
}   // namespace f4m_14088c740

// @f4 0x14088c790
// CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextGrenade,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext,NiPointer<CombatInventoryItem> const & (__cdecl CombatBeh   combatbehaviortreenode.inl:379
namespace f4m_14088c7a0 {
class CombatBehaviorContextGrenade;
class CombatBehaviorEquipContext;
class CombatInventoryItem;
class CombatBehaviorThread;
class CombatBehaviorTreeNode;

template <class T>
class NiPointer;

template <class T, class Func>
class CombatBehaviorMemberFunc;

template <class Func>
class CombatBehaviorExpression {
public:
    uint64_t func;
};

class CombatBehaviorStack {
public:
    class ObjectPtr {
    public:
        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    void CombatBehaviorStack_CheckBuffer(uint32_t size);
    ObjectPtr CombatBehaviorStack_Allocate_2(const void* expr);

    template <class T>
    void Push(const T& value);

    char* data;
    uint32_t capacity;
    uint32_t size;
};

template <class T>
inline void CombatBehaviorStack::Push(const T& value) {
    uint32_t newSize = size + sizeof(T);
    CombatBehaviorStack_CheckBuffer(newSize);
    char* dest = data + size;
    size = newSize;
    *reinterpret_cast<T*>(dest) = value;
}

struct CombatBehaviorNodeFrame {
    CombatBehaviorTreeNode* node;
    uint32_t stackOffset;
};

class CombatBehaviorThread {
public:
    void CombatBehaviorThread_Descend(uint32_t childIndex);

    CombatBehaviorStack stack;
    uint32_t frameCapacity;
    uint32_t unk14;
    CombatBehaviorNodeFrame inlineFrames[16];
    BSTArrayBase frameCount;
    uint32_t unk11C;
    uint32_t stackFrameOffset;
    uint32_t unk124;
    CombatBehaviorStack::ObjectPtr currentContext;
    CombatBehaviorTreeNode* currentNode;
    CombatBehaviorTreeNode* previousNode;
    uint32_t mode;
    uint32_t status;
};

class CombatBehaviorTreeNode {
public:
    virtual ~CombatBehaviorTreeNode();
    virtual void* GetName();
    virtual void Enter(CombatBehaviorThread* thread);

    uint64_t name;
    CombatBehaviorTreeNode* parent;
    CombatBehaviorTreeNode** children;
    uint32_t childCount;
    uint32_t unk24;
};

class CombatBehaviorTreeCreateContextNodeBase : public CombatBehaviorTreeNode {
};

template <class Context>
class CombatBehaviorTreeCreateContextNode : public CombatBehaviorTreeCreateContextNodeBase {
};

template <class Context, class Expr>
class CombatBehaviorTreeCreateContextNode1 : public CombatBehaviorTreeCreateContextNode<Context> {
public:
    virtual void Enter(CombatBehaviorThread* thread);

    Expr expr;
};

typedef CombatBehaviorExpression<CombatBehaviorMemberFunc<
    CombatBehaviorEquipContext,
    const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*)() const> >
    GrenadeItemExpr;

// Allocates the grenade context on the thread's stack, pushes the previous context, and descends into child 0.
// src: RTTI (CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextGrenade, ...>, vtable slot 2)
template <>
void CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextGrenade, GrenadeItemExpr>::Enter(
    CombatBehaviorThread* thread) {
    thread->stack.CombatBehaviorStack_Allocate_2(&expr);
    thread->stack.Push(thread->currentContext);

    CombatBehaviorStack::ObjectPtr ref;
    ref.stack = &thread->stack;
    ref.offset = thread->frameCount.size - 1;
    thread->currentContext = ref;

    if (thread->mode != 1) {
        thread->CombatBehaviorThread_Descend(0);
    }
}
}   // namespace f4m_14088c7a0

// @f4 0x14088c820
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextGrenade>::Enter   combatbehaviortreenode.inl:260
namespace f4m_14088c830 {
struct SourceInfo_14088c830
{
    uint8_t unk00[0x18];          
    uint32_t size;                
};

struct Item_14088c830
{
    uint8_t unk00;                
    uint8_t unk01;                
    uint8_t unk02[6];             
    uint64_t unk08;               
    uint8_t unk10;                
    uint8_t unk11[0xf];           
    uint32_t unk20;               
    uint32_t unk24;               
    uint32_t unk28;               
};

struct Pair_14088c830
{
    uint64_t first;               
    uint64_t second;              
};

struct __declspec(align(16)) IndexSlot_14088c830
{
    uint64_t padding;             
    uint64_t value;               
};

struct Context_14088c830
{
    uint8_t* buffer;              
    uint32_t unk08;               
    uint32_t offset;              
    uint8_t unk10[0x108];         
    uint32_t count;               
    uint8_t unk11c[0xc];          
    uint64_t field128;            
    uint64_t field130;            
    uint8_t unk138[0x10];         
    uint32_t field148;            
};

extern "C" {
SourceInfo_14088c830* BSTSingletonImplicit_QInstance(const void* source);
void CombatBehaviorStack_CheckBuffer(Context_14088c830* context, uint32_t size);
void CombatStaticBlackboard_ctor(Item_14088c830* item);
void CombatBehaviorEventSink_ctor(uint8_t* data);
void BGSObjectInstance_ctor(void* data, int first, int second);
void CombatBehaviorThread_Descend(Context_14088c830* context, int mode);
}

void CombatBehaviorTreeCreateContextNode_Enter(const void* source, Context_14088c830* context)
{
    SourceInfo_14088c830* info = BSTSingletonImplicit_QInstance(source);
    uint32_t aligned = (info->size + 3) & ~3u;
    uint32_t padded = (aligned + 0x30) & ~3u;
    uint32_t newOffset = padded + context->offset;
    CombatBehaviorStack_CheckBuffer(context, newOffset);
    uint32_t oldOffset = context->offset;
    context->offset = newOffset;
    Item_14088c830* item = reinterpret_cast<Item_14088c830*>(context->buffer + oldOffset);
    if (item != 0)
    {
        CombatStaticBlackboard_ctor(item);
        CombatBehaviorEventSink_ctor(&item->unk01);
        item->unk08 = 0;
        BGSObjectInstance_ctor(&item->unk10, 0, 0);
        item->unk20 = 0xffffffffu;
        item->unk28 = 0xff7fffffu;
    }
    uint32_t newOffset2 = context->offset + 0x10;
    CombatBehaviorStack_CheckBuffer(context, newOffset2);
    uint32_t oldOffset2 = (&context->offset)[0];
    context->offset = newOffset2;
    Pair_14088c830* dest = reinterpret_cast<Pair_14088c830*>(context->buffer + oldOffset2);
    dest->first = context->field128;
    dest->second = context->field130;
    IndexSlot_14088c830 slot;
    *reinterpret_cast<uint32_t*>(&slot.value) = context->count - 1;
    (&context->field128)[0] = reinterpret_cast<uint64_t>(context);
    context->field130 = slot.value;
    if (context->field148 != 1)
        CombatBehaviorThread_Descend(context, 0);
}
}   // namespace f4m_14088c830

// @f4 0x14088c900
// CombatBehaviorTreeNodeObject<CombatBehaviorGrenadeFlushTarget>::Enter   combatbehaviortreenode.inl:95
namespace f4m_14088c910 {
inline void* operator new(size_t, void* where) throw() { return where; }
inline void operator delete(void*, void*) throw() {}

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // CombatBehaviorStack::CheckBuffer  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t newSize);

    // Pushes a new T (its size rounded up to 4 bytes).  src: reasoned
    template <class T>
    T* Allocate()
    {
        uint32_t newSize = size + ((sizeof(T) + 3) & ~3u);
        CombatBehaviorStack_CheckBuffer(newSize);
        uint32_t offset = size;
        size = newSize;
        return new (buffer + offset) T;
    }

    uint8_t* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    // Stack offset of the current node's object.  src: reasoned
    uint32_t objectOffset;

    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }
};

// class key unknown (no RTTI)
class CombatBehaviorGrenadeFlushTarget {
public:
    // The data it keeps on the behavior stack (4 bytes).  src: reasoned
    struct Context {
    };

    // CombatBehaviorGrenadeFlushTarget::Enter  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorGrenadeFlushTarget_Enter();
};

// A behavior tree node that runs a T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(CombatBehaviorThread* thread);
};

// Pushes T's data and enters the current T.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorGrenadeFlushTarget>::Enter(CombatBehaviorThread* thread)
{
    thread->stack.Allocate<CombatBehaviorGrenadeFlushTarget::Context>();
    thread->GetObject<CombatBehaviorGrenadeFlushTarget>()->CombatBehaviorGrenadeFlushTarget_Enter();
}
}   // namespace f4m_14088c910

// @f4 0x14088c940
// CombatBehaviorTreeNodeObject<CombatBehaviorGrenadeThrow>::Enter   combatbehaviortreenode.inl:95
namespace f4m_14088c950 {
inline void* operator new(size_t, void* where) throw() { return where; }
inline void operator delete(void*, void*) throw() {}

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // CombatBehaviorStack::CheckBuffer  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t newSize);

    // Pushes a new T (its size rounded up to 4 bytes).  src: reasoned
    template <class T>
    T* Allocate()
    {
        uint32_t newSize = size + ((sizeof(T) + 3) & ~3u);
        CombatBehaviorStack_CheckBuffer(newSize);
        uint32_t offset = size;
        size = newSize;
        return new (buffer + offset) T;
    }

    uint8_t* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    // Stack offset of the current node's object.  src: reasoned
    uint32_t objectOffset;

    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }
};

// class key unknown (no RTTI)
class CombatBehaviorGrenadeThrow {
public:
    // The data it keeps on the behavior stack (4 bytes).  src: reasoned
    struct Context {
    };

    // CombatBehaviorGrenadeThrow::Enter  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorGrenadeThrow_Enter();
};

// A behavior tree node that runs a T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(CombatBehaviorThread* thread);
};

// Pushes T's data and enters the current T.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorGrenadeThrow>::Enter(CombatBehaviorThread* thread)
{
    thread->stack.Allocate<CombatBehaviorGrenadeThrow::Context>();
    thread->GetObject<CombatBehaviorGrenadeThrow>()->CombatBehaviorGrenadeThrow_Enter();
}
}   // namespace f4m_14088c950

// @f4 0x14088c980
// CombatBehaviorTreeNodeObject<CombatBehaviorGrenadeThrowAtGroup>::Enter   combatbehaviortreenode.inl:95
namespace f4m_14088c990 {
// src: reasoned layout from this function: the behavior stack (byte data, capacity, used size; the frame offset at +0x120;
// both volatile: the size is stored before the frame offset is read)
struct GrowStack4 {
    uint8_t* data;        // 00
    uint32_t capacity;    // 08
    volatile uint32_t size;    // 0C
    uint8_t unk10[0x110];
    volatile uint32_t frame;   // 120
};

void CombatBehaviorStack_CheckBuffer(GrowStack4* stack, uint32_t size);   // makes room for the new size
void CombatBehaviorGrenadeThrowAtGroup_Enter(void* frame);                        // works on the current frame

// src: the function's name is not known. Grows the stack by a 4-byte element, then runs CombatBehaviorGrenadeThrowAtGroup_Enter on the current
// frame.
void CombatBehaviorTreeNodeObject_Enter(void* owner, GrowStack4* stack)
{
    uint32_t size = stack->size + 4;
    CombatBehaviorStack_CheckBuffer(stack, size);
    stack->size = size;
    CombatBehaviorGrenadeThrowAtGroup_Enter(stack->data + stack->frame);
}
}   // namespace f4m_14088c990

// @f4 0x14088c9c0
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextGrenade>::EnterContext   combatbehaviortreenode.inl:332
namespace f4m_14088c9d0 {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        // The object, or none when the pointer has no stack.  src: reasoned
        template <class T>
        T* Get() const { return stack ? reinterpret_cast<T*>(stack->buffer + offset) : 0; }

        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    // Puts a copy of value on top of the stack.  src: reasoned
    template <class T>
    void Push(const T& value)
    {
        uint32_t newSize = size + sizeof(T);
        CombatBehaviorStack_CheckBuffer(newSize);
        T* slot = reinterpret_cast<T*>(buffer + size);
        size = newSize;
        *slot = value;
    }

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend(uint32_t child);

    CombatBehaviorStack stack;
    uint8_t pad010[0x108];
    uint32_t lastObjectOffset;  // src: reasoned (the new context is the object at this offset minus one)
    uint8_t pad11c[0xC];
    CombatBehaviorStack::ObjectPtr context;
    void* activeNode;  // src: reasoned (compared before and after the context's Enter)
    uint8_t pad140[0x8];
    uint32_t state;  // src: reasoned (1: do not descend)
};

// The context CombatBehaviorContextGrenade behaviors run in.  src: RTTI
class CombatBehaviorContextGrenade {
public:
    // Nothing to do here for this context.  src: reasoned
    void Enter() {}
    // Nothing to do here for this context.  src: reasoned
    void Update() {}
};

// A tree node that makes a new context for its children.  src: RTTI
template <class Context>
class CombatBehaviorTreeCreateContextNode {
public:
    void EnterContext(CombatBehaviorThread* thread, CombatBehaviorStack::ObjectPtr object);
};

// Saves the thread's context and makes the newest stack object the context. The context starts; unless that changed
// the thread's node, it updates once and the thread enters the first child.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextGrenade>::EnterContext(CombatBehaviorThread* thread, CombatBehaviorStack::ObjectPtr object)
{
    thread->stack.Push(thread->context);
    CombatBehaviorStack::ObjectPtr newContext = { &thread->stack, thread->lastObjectOffset - 1 };
    thread->context = newContext;
    void* node = thread->activeNode;
    CombatBehaviorContextGrenade* context = object.Get<CombatBehaviorContextGrenade>();
    context->Enter();
    if (node == thread->activeNode) {
        context->Update();
        if (thread->state != 1) {
            thread->CombatBehaviorThread_Descend(0);
        }
    }
}
}   // namespace f4m_14088c9d0

// @f4 0x14088ca40
// CombatBehaviorEventSink<CombatBehaviorContextGrenade,CombatSuppressiveFireRequest>::EvalBehaviorFunction   combatbehaviorflowcontrol.inl:329
namespace f4m_14088ca50 {
struct SerializedBuffer;
struct ObjectData;
struct LoadParameters;

struct DataReference
{
    SerializedBuffer* buffer;
    uint32_t offset;

    void CombatBehaviorEventSink_EvalBehaviorFunction(LoadParameters* parameters);
};

struct ScopedBufferContext
{
    SerializedBuffer* previous;
};

void AutoSetCurrentCombatBehaviorThread_ctor(ScopedBufferContext* context, SerializedBuffer* buffer);
void AutoSetCurrentCombatBehaviorThread_dtor(ScopedBufferContext* context);
ObjectData* CombatPtr_GetObjectA(DataReference* reference);
void CombatBehaviorContextGrenade_ProcessEvent(ObjectData* object, LoadParameters* parameters);

void DataReference::CombatBehaviorEventSink_EvalBehaviorFunction(LoadParameters* parameters)
{
    ScopedBufferContext context;
    AutoSetCurrentCombatBehaviorThread_ctor(&context, buffer);
    CombatBehaviorContextGrenade_ProcessEvent(CombatPtr_GetObjectA(this), parameters);
    AutoSetCurrentCombatBehaviorThread_dtor(&context);
}
}   // namespace f4m_14088ca50

// @f4 0x14088caa0
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextGrenade>::Exit   combatbehaviortreenode.inl:297
namespace f4m_14088cab0 {
class CombatBehaviorContextBase;
template <class T, class Base> class CombatBehaviorStaticBlackboardBase;
template <class T> class CombatStaticBlackboardMemberArray;

class CombatBehaviorContextGrenade
{
public:
    ~CombatBehaviorContextGrenade();
};

template <class T>
class CombatStaticBlackboardMemberArray
{
public:
    char pad00[0x18];
    uint32_t uiSize;            // 0x18
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

class CombatBehaviorStack
{
public:
    template <class T>
    void Pop(T& arValue)
    {
        const T* p = (const T*)(pBuffer + (uint32_t)(uiSize - sizeof(T)));
        arValue = *p;
        uiSize -= sizeof(T);
    }

    template <class T>
    void Deallocate()
    {
        uint32_t size = ((BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<T, CombatBehaviorContextBase> > >::QInstance().uiSize + 3) & ~3u) + 0x30;
        ((T*)(pBuffer + (uiSize - size)))->~T();
        uiSize -= (size + 3) & ~3u;
    }

    unsigned char* pBuffer;     // 0x00
    uint32_t uiBufferSize;      // 0x08
    uint32_t uiSize;            // 0x0c
};

class CombatBehaviorThread
{
public:
    class ObjectPtr
    {
    public:
        CombatBehaviorThread* pThread;  // 0x00
        uint32_t uiFrame;               // 0x08
    };

    CombatBehaviorStack Stack;          // 0x000
    char pad010[0x128 - 0x10];
    ObjectPtr ContextPtr;               // 0x128
};

class CombatBehaviorTreeCreateContextNodeBase
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    char pad08[0x28 - 0x8];
};

template <class Context>
class CombatBehaviorTreeCreateContextNode : public CombatBehaviorTreeCreateContextNodeBase
{
public:
    virtual void Exit(CombatBehaviorThread* apThread) const;
};

// src: PC_PDB_2019 0x14088cab0
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextGrenade>::Exit(CombatBehaviorThread* apThread) const
{
    CombatBehaviorThread::ObjectPtr contextPtr;
    apThread->Stack.Pop(contextPtr);
    apThread->Stack.Deallocate<CombatBehaviorContextGrenade>();
    apThread->ContextPtr = contextPtr;
}
}   // namespace f4m_14088cab0

// @f4 0x14088cb20
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeFlushTarget>::Exit   combatbehaviortreenode.inl:25
namespace f4m_14088cb30 {
class CombatBehaviorGrenadeFlushTarget;
class CombatInventoryItem;
extern void CombatProjectileAimController_StopFiring(CombatInventoryItem*);

struct CombatBehaviorStack {
    unsigned char* pBuffer;
    unsigned uiBufferSize;
    unsigned uiSize;
};

struct BehaviorFrame {
    const void* node;
    unsigned stackOffset;
    unsigned state;
};

struct BehaviorFrames {
    CombatBehaviorStack stack;
    unsigned capacity;
    union {
        BehaviorFrame* heap;
        BehaviorFrame local[1];
    };
};

struct BehaviorCursor {
    BehaviorFrames* frames;
    unsigned index;
    unsigned depth;
};

struct CombatBehaviorThread {
    CombatBehaviorStack stack;
    unsigned char executionState[0x118];
    BehaviorCursor current;
    BehaviorCursor GetCurrent() const { return current; }
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatBehaviorTreeNode {
public:
    virtual void Exit(CombatBehaviorThread*) const = 0;
    const char* Name;
    CombatBehaviorTreeNode* pParent;
    CombatBehaviorTreeNode** pChildArray;
    unsigned uiChildCount;
};

class CombatBehaviorGrenadeFlushTarget {
    unsigned state;
};

template <class T>
class CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
public:
    virtual void Exit(CombatBehaviorThread* apThread) const;
};

template <>
// src: PC_PDB_2019 0x14088cb30
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeFlushTarget>::Exit(CombatBehaviorThread* apThread) const {
    BehaviorCursor current = CombatBehaviorController_pCurrentThread->GetCurrent();
    BehaviorFrames* frames = current.frames;
    BehaviorFrame* entries = (frames->capacity & 0x80000000u) ? frames->local : frames->heap;
    struct GrenadeContext {
        void* owner;
        CombatInventoryItem* item;
    };
    GrenadeContext* context = reinterpret_cast<GrenadeContext*>(frames->stack.pBuffer + entries[current.index].stackOffset);
    if (context->item)
        CombatProjectileAimController_StopFiring(context->item);
    apThread->stack.uiSize -= sizeof(CombatBehaviorGrenadeFlushTarget);
}
}   // namespace f4m_14088cb30

// @f4 0x14088cb90
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrow>::Exit   combatbehaviortreenode.inl:25
namespace f4m_14088cba0 {
class CombatBehaviorGrenadeThrow;
class CombatInventoryItem;
extern void CombatProjectileAimController_StopFiring(CombatInventoryItem*);

struct CombatBehaviorStack {
    unsigned char* pBuffer;
    unsigned uiBufferSize;
    unsigned uiSize;
};

struct BehaviorFrame {
    const void* node;
    unsigned stackOffset;
    unsigned state;
};

struct BehaviorFrames {
    CombatBehaviorStack stack;
    unsigned capacity;
    union {
        BehaviorFrame* heap;
        BehaviorFrame local[1];
    };
};

struct BehaviorCursor {
    BehaviorFrames* frames;
    unsigned index;
    unsigned depth;
};

struct CombatBehaviorThread {
    CombatBehaviorStack stack;
    unsigned char executionState[0x118];
    BehaviorCursor current;
    BehaviorCursor GetCurrent() const { return current; }
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatBehaviorTreeNode {
public:
    virtual void Exit(CombatBehaviorThread*) const = 0;
    const char* Name;
    CombatBehaviorTreeNode* pParent;
    CombatBehaviorTreeNode** pChildArray;
    unsigned uiChildCount;
};

class CombatBehaviorGrenadeThrow {
    unsigned state;
};

template <class T>
class CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
public:
    virtual void Exit(CombatBehaviorThread* apThread) const;
};

template <>
// src: PC_PDB_2019 0x14088cba0
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrow>::Exit(CombatBehaviorThread* apThread) const {
    BehaviorCursor current = CombatBehaviorController_pCurrentThread->GetCurrent();
    BehaviorFrames* frames = current.frames;
    BehaviorFrame* entries = (frames->capacity & 0x80000000u) ? frames->local : frames->heap;
    struct GrenadeContext {
        void* owner;
        CombatInventoryItem* item;
    };
    GrenadeContext* context = reinterpret_cast<GrenadeContext*>(frames->stack.pBuffer + entries[current.index].stackOffset);
    if (context->item)
        CombatProjectileAimController_StopFiring(context->item);
    apThread->stack.uiSize -= sizeof(CombatBehaviorGrenadeThrow);
}
}   // namespace f4m_14088cba0

// @f4 0x14088cc00
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrowAtGroup>::Exit   combatbehaviortreenode.inl:25
namespace f4m_14088cc10 {
class CombatBehaviorGrenadeThrowAtGroup;
class CombatInventoryItem;
extern void CombatProjectileAimController_StopFiring(CombatInventoryItem*);

struct CombatBehaviorStack {
    unsigned char* pBuffer;
    unsigned uiBufferSize;
    unsigned uiSize;
};

struct BehaviorFrame {
    const void* node;
    unsigned stackOffset;
    unsigned state;
};

struct BehaviorFrames {
    CombatBehaviorStack stack;
    unsigned capacity;
    union {
        BehaviorFrame* heap;
        BehaviorFrame local[1];
    };
};

struct BehaviorCursor {
    BehaviorFrames* frames;
    unsigned index;
    unsigned depth;
};

struct CombatBehaviorThread {
    CombatBehaviorStack stack;
    unsigned char executionState[0x118];
    BehaviorCursor current;
    BehaviorCursor GetCurrent() const { return current; }
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatBehaviorTreeNode {
public:
    virtual void Exit(CombatBehaviorThread*) const = 0;
    const char* Name;
    CombatBehaviorTreeNode* pParent;
    CombatBehaviorTreeNode** pChildArray;
    unsigned uiChildCount;
};

class CombatBehaviorGrenadeThrowAtGroup {
    unsigned state;
};

template <class T>
class CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
public:
    virtual void Exit(CombatBehaviorThread* apThread) const;
};

template <>
// src: PC_PDB_2019 0x14088cc10
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrowAtGroup>::Exit(CombatBehaviorThread* apThread) const {
    BehaviorCursor current = CombatBehaviorController_pCurrentThread->GetCurrent();
    BehaviorFrames* frames = current.frames;
    BehaviorFrame* entries = (frames->capacity & 0x80000000u) ? frames->local : frames->heap;
    struct GrenadeContext {
        void* owner;
        CombatInventoryItem* item;
    };
    GrenadeContext* context = reinterpret_cast<GrenadeContext*>(frames->stack.pBuffer + entries[current.index].stackOffset);
    if (context->item)
        CombatProjectileAimController_StopFiring(context->item);
    apThread->stack.uiSize -= sizeof(CombatBehaviorGrenadeThrowAtGroup);
}
}   // namespace f4m_14088cc10

// @f4 0x14088cc70
// CombatBehaviorContext<CombatBehaviorContextGrenade>::Fail   combatbehaviorcontext.inl:35
namespace f4m_14088cc80 {
struct ScrapStackEntry_14088cc80
{
    void* data;            // 00
    unsigned int offset;   // 08
    unsigned int pad0C;    // 0C
};

struct ScrapStackEntryArray_14088cc80
{
    unsigned int capacity;        // 00, high bit set while the entries are stored locally
    unsigned int pad04;           // 04
    union
    {
        ScrapStackEntry_14088cc80* heap;
        ScrapStackEntry_14088cc80 local[16];
    } storage;                    // 08
    unsigned int size;            // 108

    ScrapStackEntry_14088cc80* GetData() { return (capacity & 0x80000000) ? storage.local : storage.heap; }
    ScrapStackEntry_14088cc80& operator[](unsigned int i) { return GetData()[i]; }
};

struct ScrapStack_14088cc80
{
    char* base;                   // 000
    unsigned long long unk08;     // 008
    ScrapStackEntryArray_14088cc80 entries; // 010
};

__declspec(thread) extern ScrapStack_14088cc80* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_SetFailed(ScrapStack_14088cc80* stack, bool flag);
void CombatBehaviorThread_Ascend(ScrapStack_14088cc80* stack);
void CombatBehaviorThread_Abort(ScrapStack_14088cc80* stack);

void CombatBehaviorContext_Fail(void* address)
{
    ScrapStack_14088cc80* stack = CombatBehaviorController_pCurrentThread;
    unsigned int index = stack->entries.size - 1;
    if (stack->base + stack->entries[index].offset == address)
    {
        CombatBehaviorThread_SetFailed(stack, true);
        CombatBehaviorThread_Ascend(stack);
    }
    else
    {
        CombatBehaviorThread_Abort(stack);
    }
}
}   // namespace f4m_14088cc80

// @f4 0x14088cce0
// CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGrenade,CombatBehaviorContextBase> >::FindMember   combatblackboard.inl:568
namespace f4m_14088ccf0 {
struct Entry;

struct EntryArray
{
    BSTArrayHeapAllocator storage;
    BSTArrayBase base;
};

bool FindCombatBlackboardMember(Entry* entry, void* key);

Entry* CombatStaticBlackboardMemberArray_FindMember(EntryArray* array, void* key)
{
    uint32_t found = 0xFFFFFFFF;
    uint32_t count = array->base.size;
    for (uint32_t i = 0; i < count && found == 0xFFFFFFFF; ++i) {
        Entry** entries = static_cast<Entry**>(array->storage.data);
        if (FindCombatBlackboardMember(entries[i], key)) {
            found = i;
        }
    }
    return found != 0xFFFFFFFF ? static_cast<Entry**>(array->storage.data)[found] : 0;
}
}   // namespace f4m_14088ccf0

// @f4 0x14088cd70
// BSTScatterTableKernel<BSTScatterTableTraits<CombatBlackboardMemberBase const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<CombatBlackboardMemberBase const *>,BSTScat   bstscattertable.h:301
namespace f4m_14088cd80 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_2(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_14088cd80

// @f4 0x14088cdd0
// BSTScatterTableBase<BSTScatterTableTraits<CombatBlackboardMemberBase const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<CombatBlackboardMemberBase const *>,BSTScatte   bstscattertable.h:1133
namespace f4m_14088cde0 {
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);  // the CRC32 of an eight-byte key

// src: modding community (BSTScatterTable entry: key, value, next link).
struct ScatterEntryU64V32 {
    uint64_t key;            // 00
    uint32_t value;          // 08
    uint32_t pad0C;          // 0C
    ScatterEntryU64V32* next;   // 10  null for an empty slot
};

// src: modding community (BSTScatterTable / BSTHashMap with eight-byte keys and four-byte values).
struct ScatterTableU64V32 {
    uint32_t unk00;              // 00
    uint32_t capacity;           // 04  a power of two
    uint32_t free;               // 08
    uint32_t unk0C;              // 0C
    ScatterEntryU64V32* sentinel;   // 10  ends every chain
    void* unk18;                 // 18
    ScatterEntryU64V32* entries;    // 20
};

// src: modding community (BSTScatterTable::find with the value copied out, one instance of the template). Looks
// the key up; when it is there, copies its value out and returns true.
bool BSTScatterTableBase_GetAtImpl(ScatterTableU64V32* table, const uint64_t* key, uint32_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    ScatterEntryU64V32* found = 0;
    if (table->entries) {
        ScatterEntryU64V32* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    bool ok = found != 0;
    if (ok) {
        *value = found->value;
    }
    return ok;
}
}   // namespace f4m_14088cde0

// @f4 0x14088cee0
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (__cdecl*)(float),CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGrenade,float (__cdecl Comb   combatbehaviortreenode.h:231
namespace f4m_14088cef0 {
extern int DAT_145a5ca58;
extern unsigned char DAT_145a5ca50[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type();

void* CombatBehaviorTreeConditionalNode_GetClassType()
{
    if ((DAT_145a5ca58 & 1) == 0)
    {
        DAT_145a5ca58 = DAT_145a5ca58 | 1;
        BSFixedString_ctor(DAT_145a5ca50, "CombatBehaviorTreeConditionalNode");
        atexit_f(GetClassType_2_destroy_type);
    }
    return DAT_145a5ca50;
}
}   // namespace f4m_14088cef0

// @f4 0x14088cf40
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (__cdecl*)(Actor *),CombatBehaviorTree::CombatBehaviorAttacker> > >::GetClassType   combatbehaviortreenode.h:231
namespace f4m_14088cf50 {
extern int DAT_145a5ca68;
extern unsigned char DAT_145a5ca60[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_2();

void* CombatBehaviorTreeConditionalNode_GetClassType_2()
{
    if ((DAT_145a5ca68 & 1) == 0)
    {
        DAT_145a5ca68 = DAT_145a5ca68 | 1;
        BSFixedString_ctor(DAT_145a5ca60, "CombatBehaviorTreeConditionalNode");
        atexit_f(GetClassType_2_destroy_type_2);
    }
    return DAT_145a5ca60;
}
}   // namespace f4m_14088cf50

// @f4 0x14088cfa0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeFlushTarget>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_14088cfb0 {
extern int DAT_145a5ca38;
extern unsigned char DAT_145a5ca30[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_3();

void* CombatBehaviorTreeNodeObjectBase_GetClassType()
{
    if ((DAT_145a5ca38 & 1) == 0)
    {
        DAT_145a5ca38 = DAT_145a5ca38 | 1;
        BSFixedString_ctor(DAT_145a5ca30, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_3);
    }
    return DAT_145a5ca30;
}
}   // namespace f4m_14088cfb0

// @f4 0x14088d000
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrow>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_14088d010 {
struct FixedString;
extern FixedString DAT_145a5ca20;
extern uint32_t DAT_145a5ca28;
extern void GetClassType_2_destroy_type_4();

void BSFixedString_ctor(FixedString* string, const char* text);
int atexit_f(void (*cleanup)());

const FixedString* CombatBehaviorTreeNodeObjectBase_GetClassType_2()
{
    const FixedString* result;
    if ((DAT_145a5ca28 & 1) == 0)
    {
        DAT_145a5ca28 |= 1;
        FixedString* typeName = &DAT_145a5ca20;
        BSFixedString_ctor(typeName, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_4);
        result = typeName;
    }
    else
        result = &DAT_145a5ca20;
    return result;
}
}   // namespace f4m_14088d010

// @f4 0x14088d060
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrowAtGroup>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_14088d070 {
extern int DAT_145a5ca48;
extern unsigned char DAT_145a5ca40[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_5();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_3()
{
    if ((DAT_145a5ca48 & 1) == 0)
    {
        DAT_145a5ca48 = DAT_145a5ca48 | 1;
        BSFixedString_ctor(DAT_145a5ca40, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_5);
    }
    return DAT_145a5ca40;
}
}   // namespace f4m_14088d070

// @f4 0x14088d1b0
// CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGrenade,CombatBehaviorContextBase>::GetMemberSize   combatblackboard.inl:733
namespace f4m_14088d1c0 {
struct Object
{
    uint8_t pad0[0x18];
    int field;
};

Object* BSTSingletonImplicit_QInstance();

int CombatBehaviorStaticBlackboardBase_GetMemberSize()
{
    Object* obj = BSTSingletonImplicit_QInstance();
    return obj->field;
}
}   // namespace f4m_14088d1c0

// @f4 0x14088d1d0
// BSTScatterTableKernel<BSTScatterTableTraits<CombatBlackboardMemberBase const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<CombatBlackboardMemberBase const *>,BSTScat   bstscattertable.h:236
namespace f4m_14088d1e0 {
// BSTScatterTableEntry<CombatBlackboardMemberBase*, uint>: one slot of the hash table.
struct CombatBlackboardMemberBaseUintEntry {
    void* key;
    uint32_t value;
    CombatBlackboardMemberBaseUintEntry* next;
};

// BSTScatterTableKernel for keys CombatBlackboardMemberBase* and values uint: the counts of a hash table.
struct CombatBlackboardMemberBaseUintEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    CombatBlackboardMemberBaseUintEntry* GetNewEntry(CombatBlackboardMemberBaseUintEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
CombatBlackboardMemberBaseUintEntry* CombatBlackboardMemberBaseUintEntryKernel::GetNewEntry(CombatBlackboardMemberBaseUintEntry* entries)
{
    CombatBlackboardMemberBaseUintEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_14088d1e0

// @f4 0x14088d230
// CombatBehaviorContext<CombatBehaviorContextGrenade>::GetObjectExtraSize   combatbehaviorcontext.inl:67
namespace f4m_14088d240 {
class SizedSource;

// src: reasoned name. A description whose 32-bit size is at +0x18.
struct SizedInfo {
    char unk00[0x18];
    uint32_t size;  // 18
};

SizedInfo* BSTSingletonImplicit_QInstance(SizedSource* source);  // the description of the source

// src: reasoned name (one instance of a size getter template). Returns the source's size rounded up to a multiple
// of 4.
uint32_t CombatBehaviorContext_GetObjectExtraSize(SizedSource* source)
{
    return (BSTSingletonImplicit_QInstance(source)->size + 3) & ~3u;
}
}   // namespace f4m_14088d240

// @f4 0x14088d250
// CombatBlackboardMember<CombatBlackboardMemberBase,AITimeStamp>::GetObjectSize   combatblackboard.h:56
namespace f4m_14088d260 {
// src: reasoned — constant 4
int CombatBlackboardMember_GetObjectSize()
{
    return 4;
}
}   // namespace f4m_14088d260

// @f4 0x14088d260
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (__cdecl*)(float),CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGrenade,float (__cdecl Comb   combatbehaviortreenode.h:230
namespace f4m_14088d270 {
struct NodeName
{
    uint64_t storage;
};

extern NodeName DAT_145a5ca50;
extern uint32_t DAT_145a5ca58; // initialisation flags of the function-local name object

void BSFixedString_ctor(NodeName* name, const char* text);
int atexit_f(void (*function)());
void GetClassType_2_destroy_type_6();

NodeName* CombatBehaviorTreeConditionalNode_GetType()
{
    if (!(DAT_145a5ca58 & 1))
    {
        DAT_145a5ca58 |= 1;
        BSFixedString_ctor(&DAT_145a5ca50, "CombatBehaviorTreeConditionalNode");
        atexit_f(GetClassType_2_destroy_type_6);
    }
    return &DAT_145a5ca50;
}
}   // namespace f4m_14088d270

// @f4 0x14088d2c0
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (__cdecl*)(Actor *),CombatBehaviorTree::CombatBehaviorAttacker> > >::GetType   combatbehaviortreenode.h:230
namespace f4m_14088d2d0 {
extern int DAT_145a5ca68;
extern unsigned char DAT_145a5ca60[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_2();

void* CombatBehaviorTreeConditionalNode_GetType_2()
{
    if ((DAT_145a5ca68 & 1) == 0)
    {
        DAT_145a5ca68 = DAT_145a5ca68 | 1;
        BSFixedString_ctor(DAT_145a5ca60, "CombatBehaviorTreeConditionalNode");
        atexit_f(GetClassType_2_destroy_type_2);
    }
    return DAT_145a5ca60;
}
}   // namespace f4m_14088d2d0

// @f4 0x14088d320
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeFlushTarget>::GetType   combatbehaviortreenode.h:91
namespace f4m_14088d330 {
extern int DAT_145a5ca38;
extern unsigned char DAT_145a5ca30[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_3();

void* CombatBehaviorTreeNodeObjectBase_GetType()
{
    if ((DAT_145a5ca38 & 1) == 0)
    {
        DAT_145a5ca38 = DAT_145a5ca38 | 1;
        BSFixedString_ctor(DAT_145a5ca30, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_3);
    }
    return DAT_145a5ca30;
}
}   // namespace f4m_14088d330

// @f4 0x14088d380
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrow>::GetType   combatbehaviortreenode.h:91
namespace f4m_14088d390 {
extern int DAT_145a5ca28;
extern unsigned char DAT_145a5ca20[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_7();

void* CombatBehaviorTreeNodeObjectBase_GetType_2()
{
    if ((DAT_145a5ca28 & 1) == 0)
    {
        DAT_145a5ca28 = DAT_145a5ca28 | 1;
        BSFixedString_ctor(DAT_145a5ca20, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_7);
    }
    return DAT_145a5ca20;
}
}   // namespace f4m_14088d390

// @f4 0x14088d3e0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrowAtGroup>::GetType   combatbehaviortreenode.h:91
namespace f4m_14088d3f0 {
extern int DAT_145a5ca48;
extern unsigned char DAT_145a5ca40[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_5();

void* CombatBehaviorTreeNodeObjectBase_GetType_3()
{
    if ((DAT_145a5ca48 & 1) == 0)
    {
        DAT_145a5ca48 = DAT_145a5ca48 | 1;
        BSFixedString_ctor(DAT_145a5ca40, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_5);
    }
    return DAT_145a5ca40;
}
}   // namespace f4m_14088d3f0

// @f4 0x14088d440
// BSTScatterTableDefaultHashPolicy<CombatBlackboardMemberBase const *>::Hash   bstscattertable.h:1634
namespace f4m_14088d450 {
void BSCRC32_GenerateCRC(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t BSTScatterTableDefaultHashPolicy_Hash(void* unused, const uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_14088d450

// @f4 0x14088d4b0
// BSTArray<BSTTuple<NiPointer<Actor>,NiPoint3>,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_14088d4c0 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 24);
}
}   // namespace f4m_14088d4c0

// @f4 0x14088d510
// ActorState::IsInCover   actorstate.h:123
namespace f4m_14088d520 {
struct Record_14088d520 { unsigned char unknown[12]; unsigned flags; };

bool ActorState_IsInCover(const Record_14088d520* self)
{
    unsigned char kind = (self->flags >> 11) & 7;
    return kind - 2u <= 3u;
}
}   // namespace f4m_14088d520

// @f4 0x14088d550
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextGrenade>::LoadGame   combatbehaviortreenode.inl:367
namespace f4m_14088d560 {
// src: PC_PDB_2019 0x14088d560

class BGSLoadFormBuffer;
class CombatBehaviorThread;
class CombatBehaviorContextGrenade;

// The per-type static blackboard storage: a BSTArray of member descriptions
// (count at 0x10) and the byte size of one context's per-instance data (0x18).
struct SingletonArray_14088d920
{
    void*    pData;          // 0x00
    uint32_t uiCapacity;     // 0x08
    uint32_t uiReserved;     // 0x0C
    uint32_t uiMemberCount;  // 0x10
    uint32_t uiUnk14;        // 0x14
    uint32_t uiDataSize;     // 0x18
};

SingletonArray_14088d920* GetSingletonArray_14088d920();

// Constructors of the context's parts; the context's own constructor is inline
// in Game/AI/Combat/CombatBehaviorRangedGrenade.cpp and expands to these.
extern "C" void CombatStaticBlackboard_ctor(void* apBlackboard);  // CombatStaticBlackboard<...>::CombatStaticBlackboard()
extern "C" void CombatBehaviorEventSink_ctor(void* apSink);        // CombatBehaviorEventSink<...>::CombatBehaviorEventSink()
extern "C" void BGSObjectInstance_ctor(void* apInstance, void* apForm, void* apInstanceData);  // BGSObjectInstance::BGSObjectInstance(TESForm*, TBO_InstanceData*)

class CombatBehaviorStack
{
public:
    void CheckBuffer(uint32_t auiSize);

    void*    pData;       // 0x00
    uint32_t uiCapacity;  // 0x08
    uint32_t uiPosition;  // 0x0C
};

class CombatBehaviorThread
{
public:
    CombatBehaviorStack Stack;          // 0x000
    uint8_t            aucFrames[0x108];// 0x010  StackFrameArray
    uint32_t           uiFrameCount;    // 0x118
    uint8_t            aucUnk11C[0x0C]; // 0x11C
    uint64_t           auiContext[2];   // 0x128  ContextPtr
};

class CombatBehaviorContextGrenade
{
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
};

class CombatBehaviorTreeCreateContextNodeBase
{
public:
    virtual void Unk00(CombatBehaviorThread* apThread) const;
    virtual void Unk01(CombatBehaviorThread* apThread) const;
    virtual void Unk02(CombatBehaviorThread* apThread) const;
    virtual void Unk03(CombatBehaviorThread* apThread) const;
    virtual void Unk04(CombatBehaviorThread* apThread) const;
    virtual void Unk05(CombatBehaviorThread* apThread) const;
    virtual void Unk06(CombatBehaviorThread* apThread) const;
    virtual void LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apLoadGameBuffer) const;
};

template <class T>
class CombatBehaviorTreeCreateContextNode : public CombatBehaviorTreeCreateContextNodeBase
{
public:
    virtual void LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apLoadGameBuffer) const;
};

template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextGrenade>::LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apLoadGameBuffer) const
{
    CombatBehaviorStack& rStack = apThread->Stack;

    // One record is the context header plus the static blackboard's per-instance data.
    uint32_t uiSize = (GetSingletonArray_14088d920()->uiDataSize + 3) & ~3u;
    uiSize = (uiSize + 0x30) & ~3u;

    uint32_t uiNewPosition = uiSize + rStack.uiPosition;
    rStack.CheckBuffer(uiNewPosition);
    uint32_t uiOffset = rStack.uiPosition;
    rStack.uiPosition = uiNewPosition;

    char* pRecord = (char*)rStack.pData + uiOffset;
    if (pRecord)
    {
        // Build the context in place: its blackboard, the suppressive-fire sink,
        // the combat object slot, the instance, the source form and the timestamp.
        CombatStaticBlackboard_ctor(pRecord);
        CombatBehaviorEventSink_ctor(pRecord + 1);
        *(uint64_t*)(pRecord + 8) = 0;
        BGSObjectInstance_ctor(pRecord + 0x10, 0, 0);
        *(uint32_t*)(pRecord + 0x20) = 0xFFFFFFFF;
        *(float*)(pRecord + 0x28) = -3.402823466e+38F;
    }
    ((CombatBehaviorContextGrenade*)((char*)rStack.pData + uiOffset))->LoadGame(apLoadGameBuffer);

    // Save the thread's current context in the stack, then make this context current.
    uint32_t uiNewPosition2 = rStack.uiPosition + 0x10;
    rStack.CheckBuffer(uiNewPosition2);
    uint32_t* pStackPosition = &rStack.uiPosition;
    uint32_t uiSavedOffset = *pStackPosition;
    *pStackPosition = uiNewPosition2;
    uint64_t* pSavedContext = (uint64_t*)((char*)rStack.pData + uiSavedOffset);
    pSavedContext[0] = apThread->auiContext[0];
    pSavedContext[1] = apThread->auiContext[1];

    // The new context slot records the owning thread and the frame being loaded.
    uint64_t auiContextValue[2];
    auiContextValue[0] = (uint64_t)apThread;
    *(uint32_t*)&auiContextValue[1] = apThread->uiFrameCount - 1;
    apThread->auiContext[0] = auiContextValue[0];
    apThread->auiContext[1] = auiContextValue[1];
}
}   // namespace f4m_14088d560

// @f4 0x14088d640
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeFlushTarget>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_14088d650 {
void CombatBehaviorStack_CheckBuffer(void*, int);

void CombatBehaviorTreeNodeObjectBase_LoadGame(void* apArg1, void* apArg2)
{
    int offset = *(int*)((uintptr_t)apArg2 + 0xc);
    offset += 4;
    CombatBehaviorStack_CheckBuffer(apArg2, offset);
    *(int*)((uintptr_t)apArg2 + 0xc) = offset;
}
}   // namespace f4m_14088d650

// @f4 0x14088d670
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrow>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_14088d680 {
void CombatBehaviorStack_CheckBuffer(void*, int);

void CombatBehaviorTreeNodeObjectBase_LoadGame_2(void* apArg1, void* apArg2)
{
    int offset = *(int*)((uintptr_t)apArg2 + 0xc);
    offset += 4;
    CombatBehaviorStack_CheckBuffer(apArg2, offset);
    *(int*)((uintptr_t)apArg2 + 0xc) = offset;
}
}   // namespace f4m_14088d680

// @f4 0x14088d6a0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrowAtGroup>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_14088d6b0 {
void CombatBehaviorStack_CheckBuffer(void*, int);

void CombatBehaviorTreeNodeObjectBase_LoadGame_3(void* apArg1, void* apArg2)
{
    int offset = *(int*)((uintptr_t)apArg2 + 0xc);
    offset += 4;
    CombatBehaviorStack_CheckBuffer(apArg2, offset);
    *(int*)((uintptr_t)apArg2 + 0xc) = offset;
}
}   // namespace f4m_14088d6b0

// @f4 0x14088d6d0
// CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGrenade,CombatBehaviorContextBase> >::LoadGame   combatblackboard.inl:644
namespace f4m_14088d6e0 {
// addr: 0x140886780
// src: reasoned name

extern "C" {
void* BSTSingletonImplicit_QInstance(void*);
uint32_t BGSLoadGameBuffer_LoadVariableSizedValue(void*);
void BSFixedString_ctor_2(void*);
void BGSLoadGameBuffer_LoadStringA(void*, void*);
bool FindCombatBlackboardMember(void*, void*);
void BSFixedString_dtor(void*);
}

static inline bool cmpslot(void** data, uint64_t off, void* local) { return FindCombatBlackboardMember(*(void**)((char*)data+off), local); }
struct ShapeList140886780 {
    void** data;
    char pad[8];
    uint32_t count;
};

struct ShapeOwner140886780 {
    char pad[0x24];
    uint32_t value;
};

struct Context140886780 {
    void CombatStaticBlackboard_LoadGame(void* arg2);
};

void Context140886780::CombatStaticBlackboard_LoadGame(void* arg2)
{
    void* arg1 = this;
    uint64_t local;
    ShapeList140886780* list = (ShapeList140886780*)BSTSingletonImplicit_QInstance(arg1);
    uint32_t num = BGSLoadGameBuffer_LoadVariableSizedValue(arg2);
    if (num == 0) return;

    uint64_t count = num;
    do {
        BSFixedString_ctor_2(&local);
        BGSLoadGameBuffer_LoadStringA(arg2, &local);

        uint32_t n = list->count;
        uint32_t index = 0xffffffff;
        for (uint32_t i = 0; i < n && index == 0xffffffff; ++i) {
            if (cmpslot(list->data, (uint64_t)i*8, &local))
                index = i;
        }

        void* item;
        if (index != 0xffffffff)
            item = *(void**)((char*)list->data + (uint64_t)index*8);
        else
            item = nullptr;

        uint32_t newVal = BGSLoadGameBuffer_LoadVariableSizedValue(arg2);
        uint32_t oldVal = ((ShapeOwner140886780*)arg2)->value;
        if (item) {
            void** vt = *(void***)item;
            uintptr_t off = *(uint32_t*)((char*)item + 0x10) + (uintptr_t)arg1;
            ((void(*)(void*, void*, uintptr_t))vt[7])(item, arg2, off);
        }
        uint32_t total = oldVal + newVal;
        if (((ShapeOwner140886780*)arg2)->value < total)
            ((ShapeOwner140886780*)arg2)->value = total;

        BSFixedString_dtor(&local);
    } while (--count != 0);
}
}   // namespace f4m_14088d6e0

// @f4 0x14088d7e0
// CombatBlackboardMember<CombatBlackboardMemberBase,AITimeStamp>::LoadObject   combatblackboard.inl:488
namespace f4m_14088d7f0 {
void AITimeStamp_LoadGame(void*, void*, void*);

void CombatBlackboardMember_LoadObject(void* apArg1, void* apArg2, void* apArg3)
{
    AITimeStamp_LoadGame(apArg3, apArg2, apArg3);
}
}   // namespace f4m_14088d7f0

// @f4 0x14088d810
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,CombatBlackboardFlag const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:148
namespace f4m_14088d820 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_14088d820

// @f4 0x14088d820
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,CombatBlackboardMemberBase const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocato   bstscattertable.h:148
namespace f4m_14088d830 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_2()
{
}
}   // namespace f4m_14088d830

// @f4 0x14088d830
// CombatBehaviorContextGrenade::QAimController   combatbehaviorrangedgrenade.h:58
namespace f4m_14088d840 {
// src: reasoned name. An owner with an embedded member at +0x8.
struct MemberOwner8 {
    char unk00[0x8];
    char member[1];  // 8
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* CombatBehaviorContextGrenade_QAimController(MemberOwner8* owner)
{
    return owner->member;
}
}   // namespace f4m_14088d840

// @f4 0x14088d840
// CombatGroup::QCombatBlackboard   combatgroup.h:338
namespace f4m_14088d850 {
// src: reasoned name. An object with a void* field at +0x78.
struct FieldHolder_ptr_78 {
    char unk00[0x78];
    void* field;  // 78
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* CombatGroup_QCombatBlackboard(const FieldHolder_ptr_78* holder)
{
    return holder->field;
}
}   // namespace f4m_14088d850

// @f4 0x14088d850
// CombatController::QCombatStartTimeStamp   combatcontroller.h:166
namespace f4m_14088d860 {
// CombatController_QCombatStartTimeStamp: returns the 32-bit handle at +0x88 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle_14088d860 {
    Handle_14088d860(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct Object_14088d860 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint32_t handle;  // 88

    Handle_14088d860 CombatController_QCombatStartTimeStamp();
};

Handle_14088d860 Object_14088d860::CombatController_QCombatStartTimeStamp()
{
    return Handle_14088d860(handle);
}
}   // namespace f4m_14088d860

// @f4 0x14088d860
// CombatInventory::QEffectiveDistanceMin   combatinventory.h:140
namespace f4m_14088d870 {
// src: reasoned name. An object with a float field at +0x1c4.
struct FieldHolder_f32_1c4 {
    char unk00[0x1c4];
    float field;  // 1c4
};

// src: reasoned name (one instance of a field getter). Returns the field.
float CombatInventory_QEffectiveDistanceMin(const FieldHolder_f32_1c4* holder)
{
    return holder->field;
}
}   // namespace f4m_14088d870

// @f4 0x14088d870
// CombatAimController::QEnabled   combataimcontroller.h:82
namespace f4m_14088d880 {
// src: reasoned name. An object with a flags word at +0x34.
struct FlagsAt34 {
    char unk00[0x34];
    uint32_t flags;  // 34
};

// src: reasoned name (one instance of a flag-test template). 1 when bit 1 of the flags is clear.
uint32_t CombatAimController_QEnabled(const FlagsAt34* object)
{
    return (uint8_t)~(object->flags >> 1) & 1;
}
}   // namespace f4m_14088d880

// @f4 0x14088d880
// CombatBehaviorContextGrenade::QEquipIndex   combatbehaviorrangedgrenade.h:57
namespace f4m_14088d890 {
// CombatBehaviorContextGrenade_QEquipIndex: returns the 32-bit handle at +0x20 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle_14088d890 {
    Handle_14088d890(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct Object_14088d890 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t handle;  // 20

    Handle_14088d890 CombatBehaviorContextGrenade_QEquipIndex();
};

Handle_14088d890 Object_14088d890::CombatBehaviorContextGrenade_QEquipIndex()
{
    return Handle_14088d890(handle);
}
}   // namespace f4m_14088d890

// @f4 0x14088d890
// CombatInventoryItemSlot::QEquipSlot   combatinventoryitem.h:48
namespace f4m_14088d8a0 {
// src: reasoned name. An object with a void* field at +0x0.
struct FieldHolder_ptr_0 {
    void* field;  // 0
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* CombatInventoryItemSlot_QEquipSlot(const FieldHolder_ptr_0* holder)
{
    return holder->field;
}
}   // namespace f4m_14088d8a0

// @f4 0x14088d8a0
// CombatBehaviorEquipContext::QEquippedItem   combatbehaviorequip.h:36
namespace f4m_14088d8b0 {
// src: reasoned name. An owner with an embedded member at +0x8.
struct MemberOwner8 {
    char unk00[0x8];
    char member[1];  // 8
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* CombatBehaviorEquipContext_QEquippedItem(MemberOwner8* owner)
{
    return owner->member;
}
}   // namespace f4m_14088d8b0

// @f4 0x14088d8b0
// CombatEventT<CombatSuppressiveFireRequest>::QEventID   combatevent.h:38
namespace f4m_14088d8c0 {
extern uint32_t CombatEventT_uiEventID;  // a 32-bit setting or counter

// src: reasoned name (one instance of a value getter). Returns the value.
uint32_t CombatEventT_QEventID()
{
    return CombatEventT_uiEventID;
}
}   // namespace f4m_14088d8c0

// @f4 0x14088d8c0
// CombatBehaviorContextGrenade::QExplosionRadius   combatbehaviorrangedgrenade.h:59
namespace f4m_14088d8d0 {
// src: reasoned name. An object with a float field at +0x24.
struct FieldHolder_f32_24 {
    char unk00[0x24];
    float field;  // 24
};

// src: reasoned name (one instance of a field getter). Returns the field.
float CombatBehaviorContextGrenade_QExplosionRadius(const FieldHolder_f32_24* holder)
{
    return holder->field;
}
}   // namespace f4m_14088d8d0

// @f4 0x14088d8d0
// CombatAimController::QFlag   combataimcontroller.h:50
namespace f4m_14088d8e0 {
// Stand-in for the object whose flag word at 0x34 is tested against a mask.
struct MaskedFlags_14088d8e0
{
    uint8_t unk00[0x34];
    uint32_t unk34;                 // 0x34
};

// Reports whether any of the masked flag bits is set.
bool CombatAimController_QFlag(const MaskedFlags_14088d8e0* self, uint32_t mask)
{
    return (self->unk34 & mask) != 0;
}
}   // namespace f4m_14088d8e0

// @f4 0x14088d8e0
// CombatSuppressiveFireRequest::QFlag   combattacticalutilities.h:96
namespace f4m_14088d8f0 {
// Stand-in for the object whose flag word at 0x4c is tested against a mask.
struct MaskedFlags_14088d8f0
{
    uint8_t unk00[0x4c];
    uint32_t unk4c;                 // 0x4c
};

// Reports whether any of the masked flag bits is set.
bool CombatSuppressiveFireRequest_QFlag(const MaskedFlags_14088d8f0* self, uint32_t mask)
{
    return (self->unk4c & mask) != 0;
}
}   // namespace f4m_14088d8f0

// @f4 0x14088d8f0
// CombatProjectileAimController::QImpactLocation   combataimcontroller.h:241
namespace f4m_14088d900 {
// src: reasoned name. An owner with an embedded member at +0x80.
struct MemberOwner80 {
    char unk00[0x80];
    char member[1];  // 80
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* CombatProjectileAimController_QImpactLocation(MemberOwner80* owner)
{
    return owner->member;
}
}   // namespace f4m_14088d900

// @f4 0x14088d900
// CombatProjectileAimController::QImpactTime   combataimcontroller.h:242
namespace f4m_14088d910 {
// src: reasoned name. An object with a float field at +0xa4.
struct FieldHolder_f32_a4 {
    char unk00[0xa4];
    float field;  // a4
};

// src: reasoned name (one instance of a field getter). Returns the field.
float CombatProjectileAimController_QImpactTime(const FieldHolder_f32_a4* holder)
{
    return holder->field;
}
}   // namespace f4m_14088d910

// @f4 0x14088d910
// BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGrenade,CombatBehaviorContextBase> > >::QInstance   bstsingleton.h:412
namespace f4m_14088d920 {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);
extern "C" int atexit_f(void (*function)());
void QInstance_10_destroy_instance();

// BSTArray<T> with the heap allocator.  src: shared header layout
struct SingletonArray_14088d920 {
    SingletonArray_14088d920() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// one-time initialization state: 0 = not started, 1 = in progress, 2 = done; shared between threads.  src: reasoned
extern volatile long DAT_145a5c9f4;
extern uint32_t DAT_145a5ca18;
extern SingletonArray_14088d920 DAT_145a5c9f8;

// src: reasoned name (thread-safe accessor of a function-static BSTArray singleton)
SingletonArray_14088d920* GetSingletonArray_14088d920()
{
    long state = DAT_145a5c9f4;
    if (state != 2) {
        state = _InterlockedCompareExchange(&DAT_145a5c9f4, 1, 0);
        if (state == 1) {
            uint32_t spins = 0;
            do {
                Sleep(spins < 10000 ? (++spins, 0) : 1);
                state = DAT_145a5c9f4;
            } while (state == 1);
        }
    }
    if (!(DAT_145a5ca18 & 1)) {
        DAT_145a5ca18 |= 1;
        DAT_145a5c9f8.SingletonArray_14088d920::SingletonArray_14088d920();
        atexit_f(QInstance_10_destroy_instance);
    }
    if (state == 0) {
        _mm_mfence();
        DAT_145a5c9f4 = 2;
    }
    return &DAT_145a5c9f8;
}
}   // namespace f4m_14088d920

// @f4 0x14088d9c0
// BSTSingletonImplicit<CombatBlackboardManager>::QInstance   bstsingleton.h:412
namespace f4m_14088d9d0 {
class CombatBlackboardMemberBase;
class CombatBlackboardFlag;

// The game's hash map: its allocator block, then the indexed table (counts, the end of the entry chain, the entries).
template <class K, class V>
class BSTHashMap
{
public:
    BSTHashMap(const void* a_pEndOfChain)
        : m_size(0), m_freeCount(0), m_growThreshold(0), m_chainEnd(a_pEndOfChain), m_table(0)
    {
    }

    void* m_pAllocator;             // 0x00  (the constructor leaves it alone)
    unsigned int m_pad08;           // 0x08
    unsigned int m_size;            // 0x0C
    unsigned int m_freeCount;       // 0x10
    unsigned int m_growThreshold;   // 0x14
    const void* m_chainEnd;         // 0x18  (the marker that ends a full chain)
    void* m_pad20;                  // 0x20
    void* m_table;                  // 0x28  (the entries)
};

extern unsigned int DAT_143754490;                 // deadbeef: the member map's end-of-chain marker
extern unsigned int DAT_143754494;                 // deadbeef: the flag map's end-of-chain marker

// Something only one of exists: the first caller constructs it, other threads wait for it.
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// Keeps the combat data that scripts and combat styles can read.
class CombatBlackboardManager : public BSTSingletonImplicit<CombatBlackboardManager>
{
public:
    CombatBlackboardManager()
        : MemberMap(&DAT_143754490), FlagMap(&DAT_143754494)
    {
    }

    BSTHashMap<BSFixedString, const CombatBlackboardMemberBase*> MemberMap;   // 0x00
    BSTHashMap<unsigned int, const CombatBlackboardFlag*> FlagMap;            // 0x30
};

extern long DAT_145a5c980;                         // initBarrier: 0 not built, 1 being built, 2 built
extern CombatBlackboardManager DAT_145a5c990;      // instance
extern unsigned int DAT_145a5c9f0;                 // instance's constructed flag
extern void QInstance_10_destroy_instance_2();                       // destroys the instance at exit

// src: PC_PDB_2019 0x14088d9d0
template <class T>
T& BSTSingletonImplicit<T>::QInstance()
{
    long state = DAT_145a5c980;
    if (state != 2)
    {
        state = _InterlockedCompareExchange(&DAT_145a5c980, 1, 0);
        if (state == 1)
        {
            // Another thread is still constructing the instance: let it run.
            unsigned int spin = 0;
            for (;;)
            {
                if (spin < 10000)
                {
                    ++spin;
                    Sleep(0);
                }
                else
                    Sleep(1);
                const long newState = DAT_145a5c980;
                state = newState;
                if (newState != 1)
                    break;
            }
        }
    }

    // Q14: the construction flag and the exit registration are written out here in the order the bytes need.
    unsigned int flags = DAT_145a5c9f0;
    if ((flags & 1) == 0)
    {
        flags |= 1;
        DAT_145a5c9f0 = flags;
        new (&DAT_145a5c990) CombatBlackboardManager();
        atexit(QInstance_10_destroy_instance_2);
    }

    if (state == 0)
    {
        _mm_mfence();
        DAT_145a5c980 = 2;
    }
    return DAT_145a5c990;
}

template class BSTSingletonImplicit<CombatBlackboardManager>;
}   // namespace f4m_14088d9d0

// @f4 0x14088daf0
// CombatInventoryItem::QItem   combatinventoryitem.h:98
namespace f4m_14088db00 {
extern "C" {
    void BGSObjectInstance_ctor_2(void* param1, void* param2);
}

void* CombatInventoryItem_QItem(void* param1, void* param2) {
    BGSObjectInstance_ctor_2(param2, (uint8_t*)param1 + 0x10);
    return param2;
}
}   // namespace f4m_14088db00

// @f4 0x14088dc90
// BSTScatterTableBase<BSTScatterTableTraits<CombatBlackboardMemberBase const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<CombatBlackboardMemberBase const *>,BSTScatte   bstscattertable.h:916
namespace f4m_14088dca0 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint64_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_2(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash();
};

void BSTScatterTable::BSTScatterTableBase_Rehash() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_2(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_14088dca0

// @f4 0x14088ddd0
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextGrenade>::SaveGame   combatbehaviortreenode.inl:357
namespace f4m_14088dde0 {
struct Context;
struct Arg;

// A block with a base pointer and a stored offset at +0x120.  src: reasoned name
struct Blob {
    char* base;
    char unknown008[0x118];
    uint32_t offset;
};

void CombatBehaviorContextGrenade_SaveGame(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void CombatBehaviorTreeCreateContextNode_SaveGame(Context* context, Blob* blob, Arg* arg)
{
    CombatBehaviorContextGrenade_SaveGame(blob->base + blob->offset, arg);
}
}   // namespace f4m_14088dde0

// @f4 0x14088ddf0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeFlushTarget>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_14088de00 {
// Does nothing (an empty override or callback).
void CombatBehaviorTreeNodeObjectBase_SaveGame()
{
}
}   // namespace f4m_14088de00

// @f4 0x14088de00
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrow>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_14088de10 {
// Does nothing (an empty override or callback).
void CombatBehaviorTreeNodeObjectBase_SaveGame_2()
{
}
}   // namespace f4m_14088de10

// @f4 0x14088de10
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrowAtGroup>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_14088de20 {
// Does nothing (an empty override or callback).
void CombatBehaviorTreeNodeObjectBase_SaveGame_3()
{
}
}   // namespace f4m_14088de20

// @f4 0x14088de20
// CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGrenade,CombatBehaviorContextBase> >::SaveGame   combatblackboard.inl:623
namespace f4m_14088de30 {
struct Stream {
    uint8_t field_00[0x14];
    uint32_t position;
};

struct Entry;

struct EntryVtable {
    void* slots_00[6];
    void (*write)(Entry* entry, Stream* stream, uintptr_t base);
};

struct Entry {
    EntryVtable* vtable;
    uint8_t field_08[8];
    uint32_t offset;
};

struct EntryList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry** begin() { return static_cast<Entry**>(allocator.data); }
};

struct Owner;

EntryList* BSTSingletonImplicit_QInstance(Owner* owner);
void* BSFixedString_QString(void* object);
void BGSSaveGameBuffer_SaveString(Stream* stream, void* value, int flag);
uint32_t BGSSaveGameBuffer_StartVariableSizedValue(Stream* stream);
void BGSSaveGameBuffer_SaveVariableSizedValue(Stream* stream, uint32_t count);
void BGSSaveGameBuffer_SaveVariableSizedValue_2(Stream* stream, uint32_t size, uint32_t mark);

// Writes every entry of the owner's list to a stream, bracketed by its element count.
void CombatStaticBlackboard_SaveGame(Owner* owner, Stream* stream)
{
    EntryList* list = BSTSingletonImplicit_QInstance(owner);
    BGSSaveGameBuffer_SaveVariableSizedValue(stream, list->base.size);
    for (uint32_t index = 0; index < list->base.size; ++index) {
        Entry* entry = list->begin()[index];
        BGSSaveGameBuffer_SaveString(stream, BSFixedString_QString(&entry->field_08), 0);
        uint32_t mark = BGSSaveGameBuffer_StartVariableSizedValue(stream);
        uint32_t start = stream->position;
        entry->vtable->write(entry, stream, entry->offset + reinterpret_cast<uintptr_t>(owner));
        BGSSaveGameBuffer_SaveVariableSizedValue_2(stream, stream->position - start, mark);
    }
}
}   // namespace f4m_14088de30

// @f4 0x14088dee0
// CombatBlackboardMember<CombatBlackboardMemberBase,AITimeStamp>::SaveObject   combatblackboard.inl:479
namespace f4m_14088def0 {
void AITimeStamp_SaveGame(void*, void*, void*);

void CombatBlackboardMember_SaveObject(void* apArg1, void* apArg2, void* apArg3)
{
    AITimeStamp_SaveGame(apArg3, apArg2, apArg3);
}
}   // namespace f4m_14088def0

// @f4 0x14088def0
// BSTHashMapBase<BSTHashMapTraits<CombatBlackboardMemberBase const *,unsigned int,BSTDefaultScatterTable<CombatBlackboardMemberBase const *,unsigned int> > >::SetAt   bsthashmap.h:182
namespace f4m_14088df00 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_SetAtImpl_2(void*);

void BSTHashMapBase_SetAt(Object* apArg1)
{
    BSTScatterTableBase_SetAtImpl_2(&apArg1->m8);
}
}   // namespace f4m_14088df00

// @f4 0x14088df00
// BSTScatterTableKernel<BSTScatterTableTraits<CombatBlackboardMemberBase const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<CombatBlackboardMemberBase const *>,BSTScat   bstscattertable.h:370
namespace f4m_14088df10 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
class BSTScatterTable {
public:
    // src: modding community
    struct Entry {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertNoGrow instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_2(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* BSTScatterTableKernel_GetNewEntry(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::BSTScatterTableKernel_SetAt_2(Entry* entries, uint32_t hash, const Entry* entry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = BSTScatterTableKernel_GetNewEntry(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC(&existingHash, bucket->key, 0);
            Entry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(Entry), entry, sizeof(Entry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(Entry), bucket, sizeof(Entry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace f4m_14088df10

// @f4 0x14088e050
// BSTScatterTableBase<BSTScatterTableTraits<CombatBlackboardMemberBase const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<CombatBlackboardMemberBase const *>,BSTScatte   bstscattertable.h:1077
namespace f4m_14088e060 {
struct HashMap_14088e060
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_14088e060* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_14088e060* map);

void BSTScatterTableBase_SetAtImpl_2(HashMap_14088e060* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_14088e060

// @f4 0x14088e180
// CombatAimController::Start   combataimcontroller.h:91
namespace f4m_14088e190 {
extern float AITimer_fTimer;  // the current game time, in seconds

// src: reasoned name. A timed object: it acts (vtable slot 13) once its duration has passed, unless finished.
class TimedActor {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void Act();  // 68

    bool IsRunning() const { return !((flags >> 1) & 1); }

    char unk08[0x2c];
    uint32_t flags;   // 34
    float start;      // 38
    float duration;   // 3C
};

// src: reasoned name. Acts once the duration has passed since the start, unless finished.
void CombatAimController_Start(TimedActor* actor)
{
    if (AITimer_fTimer - actor->start >= actor->duration && actor->IsRunning()) {
        actor->Act();
    }
}
}   // namespace f4m_14088e190

// @f4 0x14088e1b0
// CombatBehaviorContext<CombatBehaviorContextGrenade>::Update   combatbehaviorcontext.h:55
namespace f4m_14088e1c0 {
// Does nothing (an empty override or callback).
void CombatBehaviorContext_Update()
{
}
}   // namespace f4m_14088e1c0

// @f4 0x14088e1c0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeFlushTarget>::Update   combatbehaviortreenode.inl:38
namespace f4m_14088e1d0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread14088e1d0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorGrenadeThrow_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode14088e1d0 {
    void CombatBehaviorTreeNodeObjectBase_Update(BehaviorThread14088e1d0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode14088e1d0::CombatBehaviorTreeNodeObjectBase_Update(BehaviorThread14088e1d0* thread)
{
    CombatBehaviorGrenadeThrow_Update(thread->stack + thread->frameOffset);
}
}   // namespace f4m_14088e1d0

// @f4 0x14088e1d0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrow>::Update   combatbehaviortreenode.inl:38
namespace f4m_14088e1e0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread14088e1e0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorGrenadeThrow_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode14088e1e0 {
    void CombatBehaviorTreeNodeObjectBase_Update_2(BehaviorThread14088e1e0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode14088e1e0::CombatBehaviorTreeNodeObjectBase_Update_2(BehaviorThread14088e1e0* thread)
{
    CombatBehaviorGrenadeThrow_Update(thread->stack + thread->frameOffset);
}
}   // namespace f4m_14088e1e0

// @f4 0x14088e1e0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrowAtGroup>::Update   combatbehaviortreenode.inl:38
namespace f4m_14088e1f0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread14088e1f0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorGrenadeThrow_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode14088e1f0 {
    void CombatBehaviorTreeNodeObjectBase_Update_3(BehaviorThread14088e1f0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode14088e1f0::CombatBehaviorTreeNodeObjectBase_Update_3(BehaviorThread14088e1f0* thread)
{
    CombatBehaviorGrenadeThrow_Update(thread->stack + thread->frameOffset);
}
}   // namespace f4m_14088e1f0

// @f4 0x14088e1f0
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextGrenade>::UpdateContext   combatbehaviortreenode.inl:271
namespace f4m_14088e200 {
extern __declspec(thread) void* volatile CombatBehaviorController_pCurrentThread;
void CreateContextNode_Grenade_SyncThreadSlot() { CombatBehaviorController_pCurrentThread = CombatBehaviorController_pCurrentThread; }
}   // namespace f4m_14088e200

// @f4 0x14088e220
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (__cdecl*)(float),CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGrenade,float (__cdecl Comb   combatbehaviortreenode.inl:231
namespace f4m_14088e230 {
// src: reasoned name. A record whose 32-bit field at +0x20 holds its state.
struct StateRecord {
    char unk00[0x20];
    uint32_t state;  // 20
};

// src: reasoned name (one instance of a filter functor template). Whether the record's state is 1; the functor
// itself is unused.
struct StateIsOneFilter {
    bool CombatBehaviorTreeConditionalNode_Validate(const StateRecord* record) const;
};

bool StateIsOneFilter::CombatBehaviorTreeConditionalNode_Validate(const StateRecord* record) const
{
    return record->state == 1;
}
}   // namespace f4m_14088e230

// @f4 0x14088e230
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (__cdecl*)(Actor *),CombatBehaviorTree::CombatBehaviorAttacker> > >::Validate   combatbehaviortreenode.inl:231
namespace f4m_14088e240 {
// src: reasoned name. A record whose 32-bit field at +0x20 holds its state.
struct StateRecord {
    char unk00[0x20];
    uint32_t state;  // 20
};

// src: reasoned name (one instance of a filter functor template). Whether the record's state is 1; the functor
// itself is unused.
struct StateIsOneFilter {
    bool CombatBehaviorTreeConditionalNode_Validate_2(const StateRecord* record) const;
};

bool StateIsOneFilter::CombatBehaviorTreeConditionalNode_Validate_2(const StateRecord* record) const
{
    return record->state == 1;
}
}   // namespace f4m_14088e240

// @f4 0x14088e240
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextGrenade>::Validate   combatbehaviortreenode.inl:319
namespace f4m_14088e250 {
// src: reasoned name. A record whose 32-bit field at +0x20 holds its state.
struct StateRecord {
    char unk00[0x20];
    uint32_t state;  // 20
};

// src: reasoned name (one instance of a filter functor template). Whether the record's state is 1; the functor
// itself is unused.
struct StateIsOneFilter {
    bool CombatBehaviorTreeCreateContextNode_Validate(const StateRecord* record) const;
};

bool StateIsOneFilter::CombatBehaviorTreeCreateContextNode_Validate(const StateRecord* record) const
{
    return record->state == 1;
}
}   // namespace f4m_14088e250

// @f4 0x14088e250
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeFlushTarget>::Validate   combatbehaviortreenode.h:89
namespace f4m_14088e260 {
extern void CombatBehaviorAction_Validate(void* value);

void CombatBehaviorTreeNodeObjectBase_Validate(void*, void* value)
{
    CombatBehaviorAction_Validate(value);
}
}   // namespace f4m_14088e260

// @f4 0x14088e260
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrow>::Validate   combatbehaviortreenode.h:89
namespace f4m_14088e270 {
extern void CombatBehaviorAction_Validate(void* value);

void CombatBehaviorTreeNodeObjectBase_Validate_2(void*, void* value)
{
    CombatBehaviorAction_Validate(value);
}
}   // namespace f4m_14088e270

// @f4 0x14088e270
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrowAtGroup>::Validate   combatbehaviortreenode.h:89
namespace f4m_14088e280 {
extern void CombatBehaviorAction_Validate(void* value);

void CombatBehaviorTreeNodeObjectBase_Validate_3(void*, void* value)
{
    CombatBehaviorAction_Validate(value);
}
}   // namespace f4m_14088e280

// @f4 0x14088e280
// BSTArray<BSTTuple<NiPointer<Actor>,NiPoint3>,BSScrapArrayAllocator>::begin   bstarray.inl:286
namespace f4m_14088e290 {
struct SourceStruct
{
    uint8_t unk00[24];
};

extern "C" uint64_t* BSTArray_begin(SourceStruct* self, uint64_t* dest)
{
    SourceStruct* pSelf = self;
    uint32_t* pUnk18 = (uint32_t*)((uint8_t*)pSelf + 0x18);

    if (*pUnk18 == 0)
    {
        *dest = 0;
    }
    else
    {
        uint64_t* pUnk08 = (uint64_t*)((uint8_t*)pSelf + 0x8);
        uint64_t val = *pUnk08;
        *dest = val;
    }
    return dest;
}
}   // namespace f4m_14088e290

// @f4 0x14088e2a0
// BSTArray<BSTTuple<NiPointer<Actor>,NiPoint3>,BSScrapArrayAllocator>::end   bstarray.inl:308
namespace f4m_14088e2b0 {
// src: reasoned name. A 0x18-byte item.
struct ScrapItem18 {
    char bytes[0x18];
};

// src: reasoned name. The iterator handed back (one item pointer).
struct ScrapItem18Iterator {
    ScrapItem18* item;
};

// src: reasoned name (the class exists only to make the target a member). A scrap-heap array of 0x18-byte
// items (block at +8, count at +0x18).
class ScrapItem18Array_14088e2b0 {
public:
    ScrapItem18Iterator BSTArray_end();

    void* heap;          // 00
    ScrapItem18* data;   // 08
    uint32_t capacity;   // 10
    uint32_t pad14;      // 14
    uint32_t size;       // 18
};

// src: reasoned name (BSTArray<T>::end, one instance of the template). The iterator past the last item, or a
// null one when the array is empty.
ScrapItem18Iterator ScrapItem18Array_14088e2b0::BSTArray_end()
{
    ScrapItem18Iterator result;
    result.item = size == 0 ? 0 : data + size;
    return result;
}
}   // namespace f4m_14088e2b0

// @f4 0x142a715a0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a715b0 {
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
}   // namespace f4m_142a715b0

// @f4 0x142a715d0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a715e0 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a715e0

// @f4 0x142a715e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a715f0 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a715f0

// @f4 0x142a715f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a71600 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a71600

// @f4 0x142a71600
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a71610 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a71610

// @f4 0x142a71610
// `dynamic initializer for 'CombatEventT<CombatSuppressiveFireRequest>::uiEventID''   combatevent.inl:23
namespace f4m_142a71620 {
extern uint32_t DAT_145a594e0;
extern uint32_t CombatEventT_uiEventID;

void init_uiEventID()
{
    uint32_t value = DAT_145a594e0;
    CombatEventT_uiEventID = value;
    DAT_145a594e0 = value + 1;
}
}   // namespace f4m_142a71620

// @f4 0x142a71630
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a71640 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a71640

// @f4 0x142a71650
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a71660 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a71660

// @f4 0x142a71670
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a71680 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a71680

// @f4 0x142a71680
// `dynamic initializer for 'GrenadeTree''   combatbehaviorrangedgrenade.cpp:93
namespace f4m_142a71690 {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeGrenade {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeGrenade GrenadeTree_f;
// vtable of CombatBehaviorTreeGrenade (src: RTTI)
extern const void* const DAT_142d0ce90[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);
// destroys the global tree at exit
extern void destroy_GrenadeTree();
int atexit_f(void (*func)());

// src: RTTI + STRING "Grenade": dynamic initializer of the global CombatBehaviorTreeGrenade
void InitCombatBehaviorTreeGrenade()
{
    CombatBehaviorTree_ctor(&GrenadeTree_f, "Grenade");
    GrenadeTree_f.vtable = DAT_142d0ce90;
    atexit_f(destroy_GrenadeTree);
}
}   // namespace f4m_142a71690

// @f4 0x142a716c0
// `dynamic initializer for 'LastGrenadeThrowTimeStampKey''   combatbehaviorrangedgrenade.cpp:55
namespace f4m_142a716d0 {
struct Blackboard;
struct TimestampKey
{
    const void* dispatch;
};

extern TimestampKey LastGrenadeThrowTimeStampKey_f;
extern const void* const DAT_142d0ce28[];
extern __declspec(thread) int32_t etMemContextS;

void CombatBlackboardMemberBase_ctor(TimestampKey* key, const char* name);
Blackboard* BSTSingletonImplicit_QInstance_2();
void CombatBlackboardManager_AddMember(Blackboard* blackboard, TimestampKey* key);
int atexit_f(void (*cleanup)());
void destroy_LastGrenadeThrowTimeStampKey();

int init_LastGrenadeThrowTimeStampKey()
{
    CombatBlackboardMemberBase_ctor(&LastGrenadeThrowTimeStampKey_f, "LastGrenadeThrowTimeStamp");
    LastGrenadeThrowTimeStampKey_f.dispatch = DAT_142d0ce28;

    int32_t* context = &etMemContextS;
    const int32_t previous = etMemContextS;
    *context = 0x71;
    CombatBlackboardManager_AddMember(BSTSingletonImplicit_QInstance_2(), &LastGrenadeThrowTimeStampKey_f);
    *context = previous;

    return atexit_f(destroy_LastGrenadeThrowTimeStampKey);
}
}   // namespace f4m_142a716d0

// @f4 0x142a71740
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a71750 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a71750

// @f4 0x142a71760
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a71770 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a71770

// @f4 0x142a71780
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a71790 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a71790

// @f4 0x142a717a0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a717b0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a717b0

// @f4 0x142a717c0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a717d0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a5c964;
extern float DAT_145a5c968;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a5c964 = fBS2HkScaleSC_f;
	DAT_145a5c968 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a717d0

// @f4 0x142a717f0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a71800 {
extern const float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a5c954;
extern float DAT_145a5c958;

void bhkConvert_init_vHk2BSScaleSC()
{
    const float initialValue = fHk2BSScaleSC;
    vHk2BSScaleSC_f = initialValue;
    DAT_145a5c954 = initialValue;
    DAT_145a5c958 = initialValue;
}
}   // namespace f4m_142a71800

// @f4 0x142bc5230
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc5240 {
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
void DestroyNiPtrArray_142bc5240() {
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
}   // namespace f4m_142bc5240

// @f4 0x142bc5290
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bc52a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bc52a0

// @f4 0x142bc52a0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bc52b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bc52b0

// @f4 0x142bc52b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bc52c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bc52c0

// @f4 0x142bc52c0
// `dynamic atexit destructor for 'GrenadeTree''
namespace f4m_142bc52d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char GrenadeTree_f;
void CombatBehaviorTree_dtor(void *object);

void destroy_GrenadeTree_2() { CombatBehaviorTree_dtor(&GrenadeTree_f); }
}   // namespace f4m_142bc52d0

// @f4 0x142bc52d0
// `dynamic atexit destructor for 'LastGrenadeThrowTimeStampKey''
namespace f4m_142bc52e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char LastGrenadeThrowTimeStampKey_f;
void CombatBlackboardMemberBase_dtor(void *object);

void destroy_LastGrenadeThrowTimeStampKey_2() { CombatBlackboardMemberBase_dtor(&LastGrenadeThrowTimeStampKey_f); }
}   // namespace f4m_142bc52e0

// @f4 0x142bc52e0
// `BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGrenade,CombatBehaviorContextBase> > >::QInstance'::`10'::`dynamic atexit destructor for
namespace f4m_142bc52f0 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray DAT_145a5c9f8;
void BSTArray_DestructItems_2(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void QInstance_10_destroy_instance()
{
    if (DAT_145a5c9f8.heap.data) {
        BSTArray_DestructItems_2(&DAT_145a5c9f8, 0, DAT_145a5c9f8.base.size);
        DAT_145a5c9f8.heap.Deallocate();
        DAT_145a5c9f8.base.size = 0;
    }
    BSTArrayBase_dtor(&DAT_145a5c9f8.base);
    BSTArrayHeapAllocator_dtor(&DAT_145a5c9f8.heap);
}
}   // namespace f4m_142bc52f0

// @f4 0x142bc5340
// `BSTSingletonImplicit<CombatBlackboardManager>::QInstance'::`10'::`dynamic atexit destructor for 'instance''
namespace f4m_142bc5350 {
struct GlobalObject;
extern GlobalObject DAT_145a5c9c8;
void BSTScatterTableBase_dtor(GlobalObject* object);
void FUN_145a5c998();
int BSTScatterTableBase_dtor_2(void (*function)());

// Constructs a global object and schedules its destruction.
int QInstance_10_destroy_instance_2()
{
    BSTScatterTableBase_dtor(&DAT_145a5c9c8);
    return BSTScatterTableBase_dtor_2(FUN_145a5c998);
}
}   // namespace f4m_142bc5350

// @f4 0x142bc5360
// `CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (__cdecl*)(float),CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGrenade,float (__cdecl Com
namespace f4m_142bc5370 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5ca50;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type() { BSFixedString_dtor(&DAT_145a5ca50); }
}   // namespace f4m_142bc5370

// @f4 0x142bc5370
// `CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (__cdecl*)(Actor *),CombatBehaviorTree::CombatBehaviorAttacker> > >::GetClassType'::`2'::`dynamic atexit destructor
namespace f4m_142bc5380 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5ca60;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_2() { BSFixedString_dtor(&DAT_145a5ca60); }
}   // namespace f4m_142bc5380

// @f4 0x142bc5380
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeFlushTarget>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bc5390 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5ca30;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_3() { BSFixedString_dtor(&DAT_145a5ca30); }
}   // namespace f4m_142bc5390

// @f4 0x142bc5390
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrow>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bc53a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5ca20;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_7() { BSFixedString_dtor(&DAT_145a5ca20); }
}   // namespace f4m_142bc53a0

// @f4 0x142bc53a0
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrowAtGroup>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bc53b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5ca40;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_5() { BSFixedString_dtor(&DAT_145a5ca40); }
}   // namespace f4m_142bc53b0
