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

// @f4 0x142bc5370
// `CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (__cdecl*)(Actor *),CombatBehaviorTree::CombatBehaviorAttacker> > >::GetClassType'::`2'::`dynamic atexit destructor
namespace f4m_142bc5380 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5ca60;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_2() { BSFixedString_dtor(&DAT_145a5ca60); }
}   // namespace f4m_142bc5380
