#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "TESForm.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "NiObject.h"
#include "BSFixedString.h"
#include <emmintrin.h>
#include "BSTArray.h"
#include <float.h>
#include <new>
#include <string.h>
#include <atomic>
#include <windows.h>

// @f4 0x14088e2d0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_14088e2e0 {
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
}   // namespace f4m_14088e2e0

// @f4 0x14088e2f0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_14088e300 {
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
}   // namespace f4m_14088e300

// @f4 0x14088e330
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_14088e340 {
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
}   // namespace f4m_14088e340

// @f4 0x14088e340
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14088e350 {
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
}   // namespace f4m_14088e350

// @f4 0x14088e390
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14088e3a0 {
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
}   // namespace f4m_14088e3a0

// @f4 0x14088e3e0
// CombatBehaviorContextGun::CombatBehaviorContextGun   combatbehaviorrangedgun.cpp:120
namespace f4m_14088e3f0 {
void CombatStaticBlackboard_ctor();
void BGSObjectInstance_ctor(uint64_t, uint64_t, uint64_t);

uint32_t * CombatBehaviorContextGun_ctor(uint32_t *argument1)



{

  CombatStaticBlackboard_ctor();

  *argument1 = 0xff7fffff;

  argument1[1] = 0xff7fffff;

  *(uint64_t *)(argument1 + 4) = 0;

  *(uint64_t *)(argument1 + 6) = 0;

  argument1[2] = 0xff7fffff;

  argument1[3] = 0xff7fffff;

  *(uint64_t *)(argument1 + 8) = 0;

  BGSObjectInstance_ctor((uint64_t)(argument1 + 10),(uint64_t)(0),(uint64_t)(0));

  argument1[0xe] = 0xffffffff;

  return argument1;

}
}   // namespace f4m_14088e3f0

// @f4 0x14088eed0
// CombatBehaviorContextGun::Exit   combatbehaviorrangedgun.cpp:218
namespace f4m_14088eee0 {
struct Actor;
struct CombatHolder;
struct CombatContext;
struct CombatBehaviorContextGun;

// A 32-bit pointer handle.  // src: PDB 1.10.155
struct ActorHandle
{
    unsigned iBits;
};

// The handle plus its cached smart pointer, saved actor and raw bits.
// src: PDB 1.10.155
struct CombatHandlePtr
{
    Actor* spObject;
    Actor* volatile pObject;
    Actor* savedAttacker;
    unsigned handleBits;
};

extern unsigned char BSUntypedPointerHandle_hNull[];  // hNull handle bits  // src: PDB 1.10.155

extern "C" void __declspec(noalias) BSPointerHandleManagerInterface_GetSmartPointer(ActorHandle* handle, CombatHandlePtr* result);  // GetSmartPointer
extern "C" void Actor_ChangeGunState(Actor* actor, int state);                       // ChangeGunState

// The refcounted subobject embedded in Actor; slot 1 is DeleteThis.
// src: PDB 1.10.155
struct RefCountedObject
{
    virtual void firstVirtual() {}
    virtual void DeleteThis() {}
    volatile long m_uiRefCount;
};

// Actor state words.  // src: PDB 1.10.155
struct ActorState
{
    void* vtable;
    unsigned moveFlags;
    volatile unsigned actionFlags;  // nStance at bits 11-13, nGunState at bits 14-17
};

struct Actor
{
    char pad0[0x20];
    RefCountedObject handleRefObject;  // src: PDB 1.10.155
    char pad30[0xF8];
    ActorState actorState;  // src: PDB 1.10.155
};

struct CombatHolder
{
    char pad0[0x68];
    CombatContext* context;
};

struct CombatContext
{
    char pad0[0x68];
    unsigned handleBits;
    char pad6C[0x178 - 0x6C];
    Actor* attacker;
};

struct CombatState
{
    char pad0[0x158];
    CombatHolder* holder;
};

// Per-thread combat state slot.  // src: PDB 1.10.155
extern __declspec(thread) CombatState* CombatBehaviorController_pCurrentThread;

struct CombatBehaviorContextGun
{
    void Exit();  // src: PC_PDB_2019 0x14088eee0
};

// CombatBehaviorContextGun::Exit  // src: PC_PDB_2019 0x14088eee0
void CombatBehaviorContextGun::Exit()
{
    CombatState* state = CombatBehaviorController_pCurrentThread;
    CombatContext* context = state->holder->context;

    unsigned rawBits = context->handleBits;
    Actor* attacker = context->attacker;

    ActorHandle bitsHandle;
    bitsHandle.iBits = rawBits;

    ActorHandle* selected = (ActorHandle*)BSUntypedPointerHandle_hNull;
    if (attacker == nullptr)
        selected = &bitsHandle;
    unsigned iBits = selected->iBits;

    CombatHandlePtr spattacker;
    spattacker.savedAttacker = attacker;
    spattacker.spObject = nullptr;
    ActorHandle* handle = (ActorHandle*)&spattacker.handleBits;
    handle->iBits = iBits;

    Actor* heldActor = nullptr;
    Actor* current = attacker;

    if (iBits != 0)
    {
        BSPointerHandleManagerInterface_GetSmartPointer(handle, &spattacker);
        heldActor = spattacker.spObject;
        current = heldActor;
        spattacker.pObject = heldActor;
    }
    else
    {
        spattacker.pObject = current;
    }

    if (current != nullptr && (unsigned)(((current->actorState.actionFlags >> 11) & 7) - 2) > 3 &&
        ((((current->actorState.actionFlags >> 14) & 0xF) - 6) & 0xFFFFFFFDu) == 0)
        Actor_ChangeGunState(current, 0);

    if (heldActor != nullptr)
    {
        RefCountedObject* ref = &heldActor->handleRefObject;
        if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0)
            ref->DeleteThis();
    }
}
}   // namespace f4m_14088eee0

// @f4 0x14088efd0
// CombatBehaviorContextGun::GetAttackType   combatbehaviorrangedgun.cpp:228
namespace f4m_14088efe0 {
struct WeaponFlags
{
	uint32_t pad00_10 : 11;
	uint32_t flag11 : 1;
	uint32_t pad12_14 : 3;
	uint32_t flag15 : 1;
	uint32_t pad16_31 : 16;
};

struct TESObjectWEAP
{
	struct InstanceData
	{
		bool IsFlag15() const { return flags.flag15 != 0; }
		bool IsFlag11() const { return flags.flag11 != 0; }

		uint64_t unk00[0x110 / 8];
		WeaponFlags flags;
	};

	bool IsFlag15() const { return flags.flag15 != 0; }
	bool IsFlag11() const { return flags.flag11 != 0; }

	uint64_t unk00[0x2a8 / 8];
	WeaponFlags flags;
};

template <class T>
struct BGSObjectInstanceT
{
	T* object;
	typename T::InstanceData* instanceData;

	bool IsFlag15() const
	{
		return instanceData ? instanceData->IsFlag15() : object->IsFlag15();
	}

	bool IsFlag11() const
	{
		return instanceData ? instanceData->IsFlag11() : object->IsFlag11();
	}
};

template <class T>
class CombatBehaviorContext
{
};

class CombatBehaviorContextGun : public CombatBehaviorContext<CombatBehaviorContextGun>
{
public:
	enum ATTACK_TYPE
	{
		ATTACK_TYPE_0 = 0,
		ATTACK_TYPE_1 = 1,
		ATTACK_TYPE_2 = 2
	};

	ATTACK_TYPE GetAttackType() const;

	uint64_t TargetUpdateTimer;
	uint64_t GunStateUpdateTimer;
	void* spAimController;
	void* spSuppressionAimController;
	void* pCurrentAimController;
	BGSObjectInstanceT<TESObjectWEAP> Weapon;
	uint32_t EquipIndex;
};

// src: PC_PDB_2019 0x14088efe0
CombatBehaviorContextGun::ATTACK_TYPE CombatBehaviorContextGun::GetAttackType() const
{
	if (Weapon.IsFlag15())
	{
		return ATTACK_TYPE_1;
	}
	if (Weapon.IsFlag11())
	{
		return ATTACK_TYPE_2;
	}
	return ATTACK_TYPE_0;
}
}   // namespace f4m_14088efe0

// @f4 0x14088f350
// CombatBehaviorContextGun::StartFiring   combatbehaviorrangedgun.cpp:275
namespace f4m_14088f360 {
class TESObjectCELL;
class BGSEquipIndex {
public:
  unsigned uiIndex;
  BGSEquipIndex(const BGSEquipIndex &r) throw() : uiIndex(r.uiIndex) {}
};

class BSFixedString;

class HandleManager;
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject() throw();
  virtual void DeleteThis() throw();
  long refCount;
  void Release() throw() {
    unsigned remaining = _InterlockedDecrement(&refCount);
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}

  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) throw() {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) throw() { this->value = bits; }
  BSPointerHandle(const BSPointerHandle &h) throw() { this->value = h.value; }
  const unsigned *Raw() const { return &this->value; }
};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0xb8 - 0x30];
  TESObjectCELL *parentCell;
};
class ActorState {
public:
  virtual ~ActorState() throw();
  unsigned stateFlags1, stateFlags2;
  unsigned GetStance() const { return (stateFlags2 >> 11) & 7; }
  unsigned GetGunState() const { return (stateFlags2 >> 14) & 0xf; }
};
class Actor : public TESObjectREFR {
public:
  char actorData[0x128 - 0xc0];
  ActorState state;
  bool IsAttacking(BGSEquipIndex aEquipIndex) const throw();
  bool IsMovementAnimationDriven() const throw();
  float GetAmmoClipPercentage(BGSEquipIndex aEquipIndex) const throw();
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
extern const ActorHandle BSUntypedPointerHandle_hNull;

struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, ActorHandle h) throw()
      : direct(ptr), handle(ptr ? BSUntypedPointerHandle_hNull : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  ~ActorRef() throw() {}
  explicit ActorRef(const ActorSource &source) throw() {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};

struct AITimeStamp {
  float fTime;
};
class CombatState {
public:
  void CombatState_StartedRangedAttack() throw();
};
struct CombatController {
  char state[0x48];
  CombatState *pCombatState;
  char state50[0x68 - 0x50];
  unsigned hAttacker, hTarget;
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
  ActorSource Attacker() throw() {
    return ActorSource(spCachedAttacker, ActorHandle(hAttacker));
  }
};
struct CombatBehaviorController {
  char state[0x68];
  CombatController *pCombatController;
};
struct CombatBehaviorThread {
  char stack[0x158];
  CombatBehaviorController *pController;
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;
static inline CombatController *CurrentController() throw() {
  return CombatBehaviorController_pCurrentThread->pController->pCombatController;
}

class TESObjectWEAP {
public:
  class InstanceData {
  public:
    char data[0x110];
    unsigned flags;
    bool GetFlag(unsigned bit) const { return (flags >> bit) & 1; }
  };
  char formData[0x198];
  InstanceData weaponData;
};
template <class T> class BGSObjectInstanceT {
public:
  T *pObject;
  typename T::InstanceData *pInstanceData;
  bool GetFlag(unsigned bit) const { return pInstanceData ? pInstanceData->GetFlag(bit) : pObject->weaponData.GetFlag(bit); }
  int GetFireType() const {
    if (GetFlag(15))
      return 1;
    return GetFlag(11) ? 2 : 0;
  }
};
template <class T> class CombatBehaviorContext {
public:
  static T *GetContext() throw();
};
class CombatProjectileAimController {
public:
  void CombatProjectileAimController_StartFiring() throw();
};
class ActionInput {
public:
  struct Data {
    unsigned value;
    Data(BGSEquipIndex i) throw() : value(i.uiIndex) {}
  };
};
class CombatAnimation {
public:
  enum ANIM {};
  static bool CombatAnimation_Execute(Actor *apActor, ANIM aeAnim, ActionInput::Data aActionData) throw();
};
class CombatBehaviorContextGun : public CombatBehaviorContext<CombatBehaviorContextGun> {
public:
  float TargetUpdateTimer[2];
  float GunStateUpdateTimer[2];
  NiPointer<CombatProjectileAimController> *spAimController, *spSuppressionAimController;
  CombatProjectileAimController *pCurrentAimController;
  BGSObjectInstanceT<TESObjectWEAP> Weapon;
  BGSEquipIndex EquipIndex;
  bool StartFiring();
};

// src: PC_PDB_2019 0x14088f360
bool CombatBehaviorContextGun::StartFiring() {
  ActorRef spattacker(CurrentController()->Attacker());
  int eanim;
  int etype = Weapon.GetFireType();
  if (etype == 1)
    eanim = Weapon.GetFlag(9) ? 0x11 : 0xf;
  else
    eanim = etype == 0 ? 0xe : 0x13;
  bool bstarted = CombatAnimation::CombatAnimation_Execute(spattacker.actor, static_cast<CombatAnimation::ANIM>(eanim),
                                                 ActionInput::Data(EquipIndex));
  if (bstarted && pCurrentAimController) {
    CurrentController()->pCombatState->CombatState_StartedRangedAttack();
    pCurrentAimController->CombatProjectileAimController_StartFiring();
  }
  return bstarted;
}
}   // namespace f4m_14088f360

// @f4 0x14088f4f0
// CombatBehaviorContextGun::StopFiring   combatbehaviorrangedgun.cpp:291
namespace f4m_14088f500 {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

// A reference-counted object that can be reached through a handle (the low 10 bits of the count are references).
// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager;
class Actor;

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};

// src: PC_PDB_2019 (BGSEquipIndex)
class BGSEquipIndex
{
public:
    unsigned int uiIndex;
};

// src: PC_PDB_2019 (ATTACK_STATE_ENUM; the bow states assumed)
enum ATTACK_STATE_ENUM
{
    ATTACK_STATE_BOW_ATTACHED = 8,
    ATTACK_STATE_BOW_DRAWN = 9,
    ATTACK_STATE_BOW_RELEASING = 10
};

// src: PC_PDB_2019 (Actor: its BSHandleRefObject at 0x20)
class Actor
{
public:
    __declspec(noalias) ATTACK_STATE_ENUM GetAttackState(BGSEquipIndex aEquipIndex) const throw();
    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    char cFormData[0x20];
    BSHandleRefObject kHandleRefObject;   // 0x20
};

extern const BSPointerHandle<Actor> BSUntypedPointerHandle_hNull;   // the invalid actor handle

// A combat actor given either directly or by its handle (the handle only when there is no pointer).
struct CombatTargetPtrProxy
{
    CombatTargetPtrProxy(Actor* apActor, BSPointerHandle<Actor> ahActor) : pActor(apActor), hActor(apActor ? BSUntypedPointerHandle_hNull : ahActor) {}

    Actor* pActor;
    BSPointerHandle<Actor> hActor;
};

// The actor of a proxy, held for the scope.
class CombatTargetPtr
{
public:
    explicit CombatTargetPtr(const CombatTargetPtrProxy& arProxy)
    {
        if (arProxy.hActor.kHandle.uiBits)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(arProxy.hActor, spActor);
            pActor = spActor;
        }
        else
            pActor = arProxy.pActor;
    }
    Actor* operator->() const { return pActor; }

    NiPointer<Actor> spActor;
    Actor* pActor;
};

// src: PC_PDB_2019 (CombatController: the attacker handle at 0x68, the cached attacker at 0x178)
class CombatController
{
public:
    CombatTargetPtrProxy GetAttacker() const { return CombatTargetPtrProxy(pCachedAttacker, hAttacker); }

    char cControllerData[0x68];
    BSPointerHandle<Actor> hAttacker;       // 0x68
    char cControllerData2[0x178 - 0x6c];
    Actor* pCachedAttacker;                 // 0x178
};

// src: PC_PDB_2019 (the behavior tree's current context; its controller at 0x68)
struct CombatBehaviorTreeContext
{
    char cData[0x68];
    CombatController* pController;          // 0x68
};

// src: PC_PDB_2019 (CombatBehaviorThread: the tree context at 0x158)
struct CombatBehaviorThread
{
    char cData[0x158];
    CombatBehaviorTreeContext* pContext;    // 0x158
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;   // the thread's current combat behavior thread



namespace ActionInput
{
    // The data an action input carries (here the equip slot it acts with).  src: PC_PDB_2019 (ActionInput::Data)
    struct Data
    {
        Data(const BGSEquipIndex& aIndex) : kEquipIndex(aIndex) {}

        BGSEquipIndex kEquipIndex;
    };
}

// src: PC_PDB_2019 (CombatAnimation::Execute)
class CombatAnimation
{
public:
    enum ANIM
    {
        ANIM_STOP_FIRING = 16
    };

    __declspec(noalias) static bool Execute(Actor* apActor, ANIM aeAnim, ActionInput::Data aData) throw();
};

// src: PC_PDB_2019 (CombatProjectileAimController::StopFiring)
class CombatProjectileAimController
{
public:
    void StopFiring() throw();
};

// src: PC_PDB_2019 (CombatBehaviorContextGun, 64 bytes: pCurrentAimController at 0x20, EquipIndex at 0x38)
class CombatBehaviorContextGun
{
public:
    enum ATTACK_TYPE
    {
        ATTACK_TYPE_NONE = 0
    };

    __declspec(noalias) ATTACK_TYPE GetAttackType() const throw();
    void StopFiring();

    char cContextData[0x20];
    CombatProjectileAimController* pCurrentAimController;   // 0x20
    char cContextData28[0x38 - 0x28];
    BGSEquipIndex EquipIndex;                               // 0x38
};

// Plays the attacker's stop-firing animation when it has an attack type, then stops the current aim controller firing.
// src: PC_PDB_2019 0x14088f500
void CombatBehaviorContextGun::StopFiring()
{
    CombatTargetPtr spattacker(CombatBehaviorController_pCurrentThread->pContext->pController->GetAttacker());
    if (spattacker.pActor)
    {
        if (GetAttackType() != ATTACK_TYPE_NONE)
            CombatAnimation::Execute(spattacker.pActor, CombatAnimation::ANIM_STOP_FIRING, EquipIndex);
        if (pCurrentAimController)
            pCurrentAimController->StopFiring();
    }
}
}   // namespace f4m_14088f500

// @f4 0x14088f5f0
// CombatBehaviorContextGun::StartCharge   combatbehaviorrangedgun.cpp:308
namespace f4m_14088f600 {
// src: PC_PDB_2019 0x14088f600
// CombatBehaviorContextGun::StartCharge: plays the combat charge animation (CombatAnimation 0x12) for the weapon in
// this context's equip slot on the thread's current combat attacker.

// src: RTTI (BSHandleRefObject: NiRefObject whose low 10 count bits are the reference count)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject() throw();
    virtual void DeleteThis() throw();

    void DecRefCount() throw()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long refCount;  // 08
};

// src: RTTI (Actor; its BSHandleRefObject base sits at +0x20)
class Actor
{
public:
    void* vtable;                  // 00
    void* formData[3];             // 08
    BSHandleRefObject handleRef;   // 20
};

// src: PC_PDB_2019 (BSPointerHandle<Actor>)
struct ActorHandle
{
    ActorHandle(const ActorHandle& rhs) : handle(rhs.handle) {}
    operator bool() const { return handle != 0; }

    uint32_t handle;
};

extern const ActorHandle BSUntypedPointerHandle_hNull;   // the empty handle

// src: PC_PDB_2019 (NiPointer<Actor>, released through the handle ref count)
struct ActorPtr
{
    ActorPtr() throw() : ptr(0) {}
    ActorPtr& operator=(ActorPtr&& rhs) throw() { Actor* p = rhs.ptr; rhs.ptr = 0; ptr = p; return *this; }
    ~ActorPtr() throw()
    {
        if (ptr)
            ptr->handleRef.DecRefCount();
    }

    Actor* ptr;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>::GetSmartPointer)
bool BSPointerHandleManagerInterface_GetSmartPointer(const ActorHandle& ahHandle, ActorPtr& aspSmartPointerOut) throw();

// Reasoned: a cached actor pointer, or the handle to look it up through when nothing is cached.
struct CachedActorReference
{
    CachedActorReference(Actor* apActor, ActorHandle ahActor) : pActor(apActor), hActor(apActor ? BSUntypedPointerHandle_hNull : ahActor) {}

    Actor* pActor;          // 00
    ActorHandle hActor;     // 08
};

// Reasoned: resolves a CachedActorReference: the looked-up actor (kept alive) or the cached one.
struct ActorLookup
{
    ActorLookup(const CachedActorReference& arReference)
    {
        if (arReference.hActor) {
            BSPointerHandleManagerInterface_GetSmartPointer(arReference.hActor, spActor);
            pActor = spActor.ptr;
        } else {
            pActor = arReference.pActor;
        }
    }

    ActorPtr spActor;   // 00
    Actor* pActor;      // 08
};

// Reasoned: keeps the actor of a CachedActorReference alive while it is used.
struct ActorReferenceLock
{
    ActorReferenceLock(const CachedActorReference& arReference)
    {
        ActorLookup lookup(arReference);
        pActor = lookup.pActor;
        spActor = static_cast<ActorPtr&&>(lookup.spActor);
    }

    ActorPtr spActor;   // 00
    Actor* pActor;      // 08
};

// Reasoned: the combat controller of the actor whose behavior tree runs on this thread.
struct CombatController
{
    CachedActorReference GetAttacker() const { return CachedActorReference(pAttacker, hAttacker); }

    char unk000[0x68];
    ActorHandle hAttacker;      // 068
    char unk06c[0x178 - 0x6c];
    Actor* pAttacker;           // 178
};

struct CombatBehaviorTreeData
{
    char unk00[0x68];
    CombatController* pCombatController;   // 68
};

struct CombatBehaviorThread
{
    char unk000[0x158];
    CombatBehaviorTreeData* pTreeData;     // 158
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;   // the thread's current behavior-tree run

// src: PC_PDB_2019 (BGSEquipIndex)
struct BGSEquipIndex
{
    unsigned int uiIndex;
};

// src: PC_PDB_2019 (ActionInput::Data)
class ActionInput
{
public:
    struct Data
    {
        union
        {
            float fData;
            int iData;
            unsigned int uiData;
        };
    };
};

// src: PC_PDB_2019 (CombatAnimation::Execute)
class CombatAnimation
{
public:
    enum ANIM
    {
        ANIM_CHARGE = 0x12
    };

    static bool Execute(Actor* apActor, ANIM aeAnim, ActionInput::Data aData) throw();
};

class CombatBehaviorContextGun
{
public:
    bool StartCharge() throw();

    char unk00[0x38];
    BGSEquipIndex EquipIndex;   // 38
};

bool CombatBehaviorContextGun::StartCharge() throw()
{
    ActorReferenceLock spattacker(CombatBehaviorController_pCurrentThread->pTreeData->pCombatController->GetAttacker());
    ActionInput::Data data;
    data.uiData = EquipIndex.uiIndex;
    ActionInput::Data& rData = data;   // passed on through a reference, which keeps data in memory
    return CombatAnimation::Execute(spattacker.pActor, CombatAnimation::ANIM_CHARGE, rData);
}
}   // namespace f4m_14088f600

// @f4 0x14088fd10
// CombatBehaviorContextGun::StopSuppression   combatbehaviorrangedgun.cpp:408
namespace f4m_14088fd20 {
extern "C" void CombatAimController_ClearAim(void* self);

struct FUN_14088fd20_Struct {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
    void* unk18;
    void* unk20;
};

extern "C" void CombatBehaviorContextGun_StopSuppression(FUN_14088fd20_Struct* self)
{
    void* p10 = self->unk10;
    if (p10 != nullptr && self->unk18 != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p10) + 0x34) &= 0xFFFFBFFFU;
        void* p18 = self->unk18;
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p18) + 0x34) |= 2U;
        CombatAimController_ClearAim(p18);
        self->unk20 = self->unk10;
    }
}
}   // namespace f4m_14088fd20

// @f4 0x14088fd80
// CombatBehaviorContextGun::ShouldStartSuppression   combatbehaviorrangedgun.cpp:428
namespace f4m_14088fd90 {
class CombatState {
public:
    char precedingStateData[0x26];
    bool targetDetected;
};

class CombatController {
public:
    char precedingControllerData[0x48];
    CombatState* state;
};

class CombatBehaviorController {
public:
    char precedingControllerData[0x68];
    CombatController* combatController;
};

class CombatBehaviorThread {
public:
    char precedingThreadData[0x158];
    CombatBehaviorController* behaviorController;
};

extern "C" __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class BGSSaveGameBuffer;
class BGSLoadGameBuffer;
class ActorStance;
class NiPoint3;
class TESObjectREFR;
class NiAVObject;

class CombatProjectileAimController {
public:
    virtual ~CombatProjectileAimController();
    virtual void DeleteThis();
    virtual unsigned GetObjectType() const;
    virtual void SaveGame(BGSSaveGameBuffer*) const;
    virtual void LoadGame(BGSLoadGameBuffer*);
    virtual bool CheckAim(float tolerance);
    virtual bool CheckAim(const NiPoint3&);
    virtual bool CheckAim(const NiPoint3&, const NiPoint3&);
    virtual bool CheckAim(const ActorStance&, TESObjectREFR&);
    virtual bool CheckAim(const ActorStance&, TESObjectREFR&, const NiPoint3&);
    virtual bool CheckAim(const ActorStance&, const NiPoint3&, TESObjectREFR&);

    bool CheckRange();
};

class CombatBehaviorContextGun {
public:
    bool ShouldStartSuppression() const;
    float CalcSuppressiveFireTime() const;

private:
    float firingTimes[4];
    CombatProjectileAimController* aimController;
    CombatProjectileAimController* suppressionAimController;
    CombatProjectileAimController* currentAimController;
};

// src: PC_PDB_2019 0x14088fd90
bool CombatBehaviorContextGun::ShouldStartSuppression() const
{
    return suppressionAimController && currentAimController == aimController &&
           !CombatBehaviorController_pCurrentThread->behaviorController->combatController->state->targetDetected &&
           CalcSuppressiveFireTime() > 0.0f && suppressionAimController->CheckRange() &&
           suppressionAimController->CheckAim(45.0f);
}
}   // namespace f4m_14088fd90

// @f4 0x14088fe20
// CombatBehaviorContextGun::ShouldStopSuppression   combatbehaviorrangedgun.cpp:438
namespace f4m_14088fe30 {
class CombatState
{
public:
    char precedingStateData[0x26];
    bool targetDetected;
};

class CombatController
{
public:
    char precedingControllerData[0x48];
    CombatState* state;
};

class CombatBehaviorController
{
public:
    char precedingControllerData[0x68];
    CombatController* combatController;
};

class CombatBehaviorThread
{
public:
    char precedingThreadData[0x158];
    CombatBehaviorController* behaviorController;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatProjectileAimController
{
public:
    bool CheckRange();
    bool CheckAim(float tolerance) { return vtable->checkAim(this, tolerance); }

private:
    struct VTable
    {
        void* precedingMethods[0x50 / sizeof(void*)];
        bool (*checkAim)(CombatProjectileAimController*, float);
    };
    const VTable* vtable;
};

class CombatBehaviorContextGun
{
public:
    bool ShouldStopSuppression() const;

private:
    float firingTimes[4];
    CombatProjectileAimController* aimController;
    CombatProjectileAimController* suppressionAimController;
    CombatProjectileAimController* currentAimController;
};

// src: PC_PDB_2019 0x14088fe30
bool CombatBehaviorContextGun::ShouldStopSuppression() const
{
    return currentAimController != aimController &&
           CombatBehaviorController_pCurrentThread->behaviorController->combatController->state->targetDetected &&
           aimController->CheckRange() && aimController->CheckAim(30.0f);
}
}   // namespace f4m_14088fe30

// @f4 0x140890290
// CombatBehaviorContextGun::CalcFireChargeTime   combatbehaviorrangedgun.cpp:475
namespace f4m_1408902a0 {
extern const float DAT_14371df90;
extern const float DAT_14371df78;
extern const float DAT_14371df60;
extern const float DAT_14371df48;

float BSRandom_Float(float a, float b);

struct Stats_1408902a0
{
    char pad[0xf8];
    float rate;
};

struct Fallback_1408902a0
{
    char pad[0x290];
    float rate;
};

struct Owner_1408902a0
{
    char pad10[0x10];
    void* begin;
    char pad18[8];
    void* end;
    Fallback_1408902a0* fallback;
    Stats_1408902a0* stats;

    float CombatBehaviorContextGun_CalcFireChargeTime();
};

float Owner_1408902a0::CombatBehaviorContextGun_CalcFireChargeTime()
{
    float scale;
    if (end != begin)
        scale = BSRandom_Float(DAT_14371df78, DAT_14371df90);
    else
        scale = BSRandom_Float(DAT_14371df48, DAT_14371df60);
    float rate;
    if (stats)
        rate = stats->rate;
    else
        rate = fallback->rate;
    return rate * scale;
}
}   // namespace f4m_1408902a0

// @f4 0x140890460
// CombatBehaviorContextGun::SaveGame   combatbehaviorrangedgun.cpp:492
namespace f4m_140890470 {
uint64_t CombatStaticBlackboard_SaveGame();
uint64_t CombatObjectT_Save(uint64_t, uint64_t);
uint64_t BGSObjectInstance_SaveGame(uint64_t, uint64_t);
uint64_t BGSEquipIndex_SaveGame(uint64_t, uint64_t);
uint64_t AITimer_SaveGame(uint64_t, uint64_t);

uint64_t CombatBehaviorContextGun_SaveGame(uint64_t arg1, uint64_t arg2)
{
    CombatStaticBlackboard_SaveGame();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    CombatObjectT_Save(arg2, value2);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    CombatObjectT_Save(arg2, value4);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    CombatObjectT_Save(arg2, value6);
    BGSObjectInstance_SaveGame(arg1 + 0x28, arg2);
    BGSEquipIndex_SaveGame(arg1 + 0x38, arg2);
    AITimer_SaveGame(arg1, arg2);
    return AITimer_SaveGame(arg1 + 0x8, arg2);
}
}   // namespace f4m_140890470

// @f4 0x1408904e0
// CombatBehaviorContextGun::LoadGame   combatbehaviorrangedgun.cpp:508
namespace f4m_1408904f0 {
// A save game being read.  src: PC_PDB_2019 BGSLoadGameBuffer
class BGSLoadGameBuffer {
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

// A timer on the combat AI clock.  src: PC_PDB_2019 AITimer
class AITimer {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    float fStartTime;
    float fTargetTime;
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

// The context of the gun behaviors.  src: PC_PDB_2019 CombatBehaviorContextGun
class CombatBehaviorContextGun : public CombatBehaviorContext<CombatBehaviorContextGun> {
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    AITimer TargetUpdateTimer;
    AITimer GunStateUpdateTimer;
    NiPointer<CombatProjectileAimController> spAimController;
    NiPointer<CombatProjectileAimController> spSuppressionAimController;
    CombatProjectileAimController* pCurrentAimController;
    BGSObjectInstanceT<TESObjectWEAP> Weapon;
    BGSEquipIndex EquipIndex;
};

// Reads the blackboard, the aim controllers, the gun and its timers from a save game.  src: PC_PDB_2019 0x1408904f0
void CombatBehaviorContextGun::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    CombatBehaviorContext<CombatBehaviorContextGun>::LoadGame(apLoadGameBuffer);
    spAimController = static_cast<CombatProjectileAimController*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    spSuppressionAimController = static_cast<CombatProjectileAimController*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    pCurrentAimController = static_cast<CombatProjectileAimController*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    Weapon.LoadGame(apLoadGameBuffer);
    LoadFourByteField(EquipIndex.uiIndex, apLoadGameBuffer);
    TargetUpdateTimer.LoadGame(apLoadGameBuffer);
    GunStateUpdateTimer.LoadGame(apLoadGameBuffer);
}
}   // namespace f4m_1408904f0

// @f4 0x1408905b0
// CombatBehaviorGunBurstFire::Enter   combatbehaviorrangedgun.cpp:524
namespace f4m_1408905c0 {
class TESObjectCELL;
class BGSEquipIndex {
public:
  unsigned uiIndex;
};

class HandleManager;
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject() throw();
  virtual void DeleteThis() throw();
  long refCount;
  void Release() throw() {
    unsigned remaining = _InterlockedDecrement(&refCount);
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}
  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  NiPointer &operator=(T *value) throw() {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
    return *this;
  }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) throw() { this->value = bits; }
  BSPointerHandle(const BSPointerHandle &h) throw() { this->value = h.value; }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0xb8 - 0x30];
  TESObjectCELL *parentCell;
};
class Actor : public TESObjectREFR {
public:
  bool CanRangedAttack(BGSEquipIndex aEquipIndex) const throw();
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &handle,
      NiPointer<T> &out) throw();
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
extern const ActorHandle BSUntypedPointerHandle_hNull;

struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, ActorHandle h) throw()
      : direct(ptr), handle(ptr ? BSUntypedPointerHandle_hNull : h) {}
};
struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pPointer;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned iBits = aHandle.value;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pPointer);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.ptr != 0;
}

struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  explicit ActorRef(const ActorSource &source) throw() {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};

struct CombatTargetState {
  char state[0x27];
  bool bTargetDetected;
};
struct CombatController {
  char state[0x48];
  CombatTargetState *pTargetState;
  char state50[0x18];
  unsigned hAttacker, hTarget;
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
  ActorSource Attacker() throw() {
    return ActorSource(spCachedAttacker, ActorHandle(hAttacker));
  }
};
struct CombatBehaviorController {
  char state[0x68];
  CombatController *pCombatController;
};
class CombatProjectileAimController {
public:
  bool CheckRange() throw();
};
struct AITimer {
  float fStartTime, fTargetTime;
  void Start(float t) throw();
};
class CombatBehaviorContextGun {
public:
  AITimer TargetUpdateTimer, GunStateUpdateTimer;
  NiPointer<CombatProjectileAimController> spAimController,
      spSuppressionAimController;
  CombatProjectileAimController *pCurrentAimController;
  char weaponState[0x10];
  BGSEquipIndex EquipIndex;
  bool CheckAmmo() const throw();
  bool CheckDetection() const throw();
  bool CheckAim() const throw();
  bool StartFiring() throw();
  float CalcBurstFireTime() const throw();
};
struct ContextEntry {
  unsigned __int64 node;
  unsigned offset, size;
};
struct ContextStore {
  char *data;
  unsigned __int64 capacity;
  unsigned entryCapacity;
  union {
    ContextEntry local[4];
    ContextEntry *heap;
  };
  ContextEntry *Entries() { return entryCapacity & 0x80000000u ? local : heap; }
};
struct CombatBehaviorThread {
  char stack[0x128];
  ContextStore *context;
  unsigned index;
  char nodeState[0x24];
  CombatBehaviorController *pController;
  CombatBehaviorContextGun *Context() throw() {
    return reinterpret_cast<CombatBehaviorContextGun *>(
        context->data + context->Entries()[index].offset);
  }
  void SetFailed(bool abFailed) throw();
  void Ascend() throw();
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;
extern float AITimer_fTimer;
inline void AITimer::Start(float t) throw() {
  fStartTime = AITimer_fTimer;
  fTargetTime = t;
}
extern float DAT_14371d900;
template <class T> class CombatBehaviorContextAction {};
class CombatBehaviorGunBurstFire
    : public CombatBehaviorContextAction<CombatBehaviorContextGun> {
  AITimer UpdateTimer;
  AITimer FireTimer;
  AITimer CooldownTimer;

public:
  void Enter() throw();
};
// src: PC_PDB_2019 0x1408905c0
void CombatBehaviorGunBurstFire::Enter() throw() {
  ActorRef spattacker(
      CombatBehaviorController_pCurrentThread->pController->pCombatController->Attacker());
  CombatBehaviorContextGun *context = CombatBehaviorController_pCurrentThread->Context();
  if (spattacker.actor->CanRangedAttack(context->EquipIndex) &&
      context->CheckAmmo() && context->CheckDetection() &&
      (!context->pCurrentAimController ||
       context->pCurrentAimController->CheckRange()) &&
      context->CheckAim() && context->StartFiring()) {
    FireTimer.Start(context->CalcBurstFireTime());
    UpdateTimer.Start(DAT_14371d900);
  } else {
    CombatBehaviorThread *thread = CombatBehaviorController_pCurrentThread;
    thread->SetFailed(true);
    thread->Ascend();
  }
}
}   // namespace f4m_1408905c0

// @f4 0x140890a10
// CombatBehaviorGunBurstFire::SaveGame   combatbehaviorrangedgun.cpp:595
namespace f4m_140890a20 {
// src: reasoned name. Three pointer-sized parts handled the same way.
struct ThreeSameParts {
    void* first;   // 00
    void* second;  // 08
    void* third;   // 10
};

void AITimer_SaveGame(void* part, void* argument);  // handles one part

// src: reasoned name (one instance of a template). Hands each of the three parts and the argument to 0x140e8f060.
void CombatBehaviorGunBurstFire_SaveGame(ThreeSameParts* parts, void* argument)
{
    AITimer_SaveGame(&parts->first, argument);
    AITimer_SaveGame(&parts->second, argument);
    AITimer_SaveGame(&parts->third, argument);
}
}   // namespace f4m_140890a20

// @f4 0x140890a50
// CombatBehaviorGunBurstFire::LoadGame   combatbehaviorrangedgun.cpp:606
namespace f4m_140890a60 {
// src: reasoned name. Three pointer-sized parts handled the same way.
struct ThreeSameParts {
    void* first;   // 00
    void* second;  // 08
    void* third;   // 10
};

void AITimer_LoadGame(void* part, void* argument);  // handles one part

// src: reasoned name (one instance of a template). Hands each of the three parts and the argument to 0x140e8f110.
void CombatBehaviorGunBurstFire_LoadGame(ThreeSameParts* parts, void* argument)
{
    AITimer_LoadGame(&parts->first, argument);
    AITimer_LoadGame(&parts->second, argument);
    AITimer_LoadGame(&parts->third, argument);
}
}   // namespace f4m_140890a60

// @f4 0x140890a90
// CombatBehaviorGunSuppressiveBurstFire::Enter   combatbehaviorrangedgun.cpp:633
namespace f4m_140890aa0 {
struct CombatBehaviorStackFrame_140890aa0
{
    uint64_t unk00;
    uint32_t uiDataOffset;
    uint32_t unk0c;
};

struct CombatBehaviorStack_140890aa0
{
    char* pDataBuffer;
    uint64_t unk08;
    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    uint32_t unk14;
    union
    {
        CombatBehaviorStackFrame_140890aa0* pHeap;
        CombatBehaviorStackFrame_140890aa0 kLocal[1];
    };

    CombatBehaviorStackFrame_140890aa0* GetFrames() { return bLocal ? kLocal : pHeap; }
    template <class T> T* GetData(uint32_t uiFrame) { return (T*)(pDataBuffer + GetFrames()[uiFrame].uiDataOffset); }
};

struct CombatBehaviorStackObjectPtr_140890aa0
{
    CombatBehaviorStack_140890aa0* pStack;
    uint32_t uiIndex;

    template <class T> T* Get() const { return pStack->GetData<T>(uiIndex); }
};

class CombatBehaviorThread
{
public:
    void SetFailed(bool abFailed);
    void Ascend();

    CombatBehaviorStackObjectPtr_140890aa0 GetCurrentObject() const { return kCurrentObject; }

    uint8_t pad00[0x128];
    CombatBehaviorStackObjectPtr_140890aa0 kCurrentObject;
};

// The combat behavior thread running on this OS thread.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

struct CombatTarget_140890aa0
{
    uint8_t pad00[0x6c];
    uint32_t uiId;
};

struct CombatAim_140890aa0
{
    uint8_t pad00[0x10];
    CombatTarget_140890aa0* pTarget;
    uint8_t pad18[0xc];
    uint32_t uiTargetId;
    uint8_t pad28[0xc];
    uint32_t uiFlags;
};

struct GunData_140890aa0
{
    uint8_t pad00[0x10];
    CombatAim_140890aa0* pAim;
    CombatAim_140890aa0* pFire;
    CombatAim_140890aa0* pPrevFire;
};

class CombatBehaviorGunBurstFire
{
public:
    void Enter();
};

class CombatBehaviorGunSuppressiveBurstFire : public CombatBehaviorGunBurstFire
{
public:
    void Enter();
};

// src: PC_PDB_2019 0x140890aa0
void CombatBehaviorGunSuppressiveBurstFire::Enter()
{
    CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
    GunData_140890aa0* pData = pThread->GetCurrentObject().Get<GunData_140890aa0>();
    CombatAim_140890aa0* pAim = pData->pAim;
    if (pAim && pData->pFire)
    {
        uint32_t uiId = pAim->uiTargetId;
        if (!uiId || (pAim->pTarget && pAim->pTarget->uiId == uiId))
        {
            pAim->uiFlags |= 0x4000;
            pData->pFire->uiFlags &= ~2u;
            pData->pPrevFire = pData->pFire;
            CombatBehaviorGunBurstFire::Enter();
            return;
        }
    }
    pThread->SetFailed(true);
    pThread->Ascend();
}
}   // namespace f4m_140890aa0

// @f4 0x140890b50
// CombatBehaviorGunSuppressiveBurstFire::Exit   combatbehaviorrangedgun.cpp:643
namespace f4m_140890b60 {
struct CombatBehaviorStackFrame_140890b60
{
    uint64_t unk00;
    uint32_t uiDataOffset;
    uint32_t unk0c;
};

struct CombatBehaviorStack_140890b60
{
    char* pDataBuffer;
    uint64_t unk08;
    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    uint32_t unk14;
    union
    {
        CombatBehaviorStackFrame_140890b60* pHeap;
        CombatBehaviorStackFrame_140890b60 kLocal[1];
    };

    CombatBehaviorStackFrame_140890b60* GetFrames() { return bLocal ? kLocal : pHeap; }
    template <class T> T* GetData(uint32_t uiFrame) { return (T*)(pDataBuffer + GetFrames()[uiFrame].uiDataOffset); }
};

struct CombatBehaviorStackObjectPtr_140890b60
{
    CombatBehaviorStack_140890b60* pStack;
    uint32_t uiIndex;

    template <class T> T* Get() const { return pStack->GetData<T>(uiIndex); }
};

class CombatBehaviorThread
{
public:
    CombatBehaviorStackObjectPtr_140890b60 GetCurrentObject() const { return kCurrentObject; }

    uint8_t pad00[0x128];
    CombatBehaviorStackObjectPtr_140890b60 kCurrentObject;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatAimController
{
public:
    void ClearAim();
    uint8_t pad00[0x34];
    uint32_t uiFlags;
};

class CombatBehaviorContextGun
{
public:
    void StopFiring();
    uint8_t pad00[0x10];
    CombatAimController* pAim;
    CombatAimController* pFire;
    CombatAimController* pPrevFire;
};

extern float DAT_142c4b1f4;

class CombatBehaviorGunBurstFire
{
public:
    uint8_t pad00[0xc];
    float fBurstTime;
};

class CombatBehaviorGunSuppressiveBurstFire : public CombatBehaviorGunBurstFire
{
public:
    void Exit();
};

// src: PC_PDB_2019 0x140890b60
void CombatBehaviorGunSuppressiveBurstFire::Exit()
{
    if (!(fBurstTime <= DAT_142c4b1f4))
    {
        CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
        uint32_t uiIndex = pThread->kCurrentObject.uiIndex;
        pThread->kCurrentObject.pStack->GetData<CombatBehaviorContextGun>(uiIndex)->StopFiring();
    }
    CombatBehaviorContextGun* pData = CombatBehaviorController_pCurrentThread->GetCurrentObject().Get<CombatBehaviorContextGun>();
    if (pData->pAim && pData->pFire)
    {
        pData->pAim->uiFlags &= ~0x4000u;
        CombatAimController* pFire = pData->pFire;
        pFire->uiFlags |= 2;
        pFire->ClearAim();
        pData->pPrevFire = pData->pAim;
    }
}
}   // namespace f4m_140890b60

// @f4 0x140890c30
// CombatBehaviorGunFire::Enter   combatbehaviorrangedgun.cpp:653
namespace f4m_140890c40 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class Actor;
class CombatBehaviorTreeNode;
class HandleManager;
template <int A, int B> class BSUntypedPointerHandle;
template <class T> class NiPointer;

class BGSEquipIndex
{
public:
    uint32_t uiIndex;
};

template <class T, class H>
class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle) : iBits(arHandle.iBits) {}
    uint32_t iBits;
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

class BSHandleRefObject
{
public:
    virtual void Slot0();
    virtual void DeleteThis() throw();

    void DecRefHandle() throw()
    {
        if ((AtomicDecrement(&iRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long iRefCount;
};

class Actor
{
public:
    bool CanRangedAttack(BGSEquipIndex aEquipIndex) const;

    char pad00[0x20];
    BSHandleRefObject handleRef;    // 0x20
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    T* m_pObject;
};

template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointerOut);
};

extern const ActorHandle BSUntypedPointerHandle_hNull;    // the null handle

// Actor source as held by the combat controller: the cached actor wins over the handle.
struct CombatActorSource_140890c40
{
    Actor* pCached;
    ActorHandle hActor;

    CombatActorSource_140890c40(Actor* apCached, ActorHandle ahActor)
        : pCached(apCached), hActor(apCached ? BSUntypedPointerHandle_hNull : ahActor) {}
};

struct CombatActorResolver_140890c40
{
    NiPointer<Actor> spActor;
    Actor* pActor;

    void Resolve(const CombatActorSource_140890c40& arSource)
    {
        if (arSource.hActor.iBits)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(arSource.hActor, spActor);
            pActor = spActor.m_pObject;
        }
        else
        {
            pActor = arSource.pCached;
        }
    }
};

class CombatController
{
public:
    char pad000[0x68];
    ActorHandle hAttacker;      // 0x68
    char pad06c[0x178 - 0x6c];
    Actor* pCachedAttacker;     // 0x178
};

class CombatProjectileAimController
{
public:
    bool CheckRange();
};

class CombatBehaviorContextGun
{
public:
    bool StartFiring();
    bool CheckAmmo() const;
    bool CheckDetection() const;
    bool CheckAim() const;

    char pad00[0x20];
    CombatProjectileAimController* pAimController;  // 0x20
    char pad28[0x38 - 0x28];
    BGSEquipIndex EquipIndex;                       // 0x38
};

template <class A, class B>
struct BSTTuple
{
    A first;
    B second;
};

class CombatBehaviorStack
{
public:
    unsigned char* pBuffer;     // 0x00
    uint32_t uiBufferSize;      // 0x08
    uint32_t uiSize;            // 0x0c
};

// BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, 16>
struct StackFrameArray_140890c40
{
    typedef BSTTuple<const CombatBehaviorTreeNode*, unsigned int> Frame;

    Frame* GetData() const { return (uiCapacity & 0x80000000) ? (Frame*)&pHeap : pHeap; }

    uint32_t uiCapacity;        // 0x00 (flag 0x80000000: local storage)
    uint32_t pad04;
    Frame* pHeap;               // 0x08 (or the first local element)
};

struct CombatBlackboard_140890c40
{
    char pad00[0x68];
    CombatController* pCombatController;    // 0x68
};

class CombatBehaviorThread
{
public:
    class ObjectPtr
    {
    public:
        template <class T>
        T* Get() const
        {
            return (T*)(pThread->Stack.pBuffer + pThread->StackFrameArray.GetData()[uiFrame].second);
        }

        CombatBehaviorThread* pThread;  // 0x00
        uint32_t uiFrame;               // 0x08
    };

    void SetFailed(bool abFailed);
    void Ascend();

    CombatBehaviorStack Stack;                      // 0x000
    StackFrameArray_140890c40 StackFrameArray;      // 0x010
    char pad020[0x128 - 0x20];
    ObjectPtr ContextPtr;                           // 0x128
    char pad138[0x158 - 0x138];
    CombatBlackboard_140890c40* pBlackboard;        // 0x158
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatBehaviorGunFire
{
public:
    void Enter();
};

// src: PC_PDB_2019 0x140890c40
void CombatBehaviorGunFire::Enter()
{
    CombatController* controller = CombatBehaviorController_pCurrentThread->pBlackboard->pCombatController;
    CombatActorSource_140890c40 source(controller->pCachedAttacker, controller->hAttacker);
    CombatActorResolver_140890c40 spattacker;
    spattacker.Resolve(source);
    Actor* held = spattacker.spActor.m_pObject;
    Actor* attacker = spattacker.pActor;
    CombatBehaviorContextGun* context = CombatBehaviorController_pCurrentThread->ContextPtr.Get<CombatBehaviorContextGun>();
    if (!attacker->CanRangedAttack(context->EquipIndex) || !context->CheckAmmo() || !context->CheckDetection()
        || (context->pAimController && !context->pAimController->CheckRange()) || !context->CheckAim()
        || !context->StartFiring())
    {
        CombatBehaviorThread* thread = CombatBehaviorController_pCurrentThread;
        thread->SetFailed(true);
        thread->Ascend();
    }
    if (held)
        held->handleRef.DecRefHandle();
}
}   // namespace f4m_140890c40

// @f4 0x140891020
// CombatBehaviorGunSuppressiveFire::Enter   combatbehaviorrangedgun.cpp:734
namespace f4m_140891030 {
struct CombatBehaviorStackFrame_140891030
{
    uint64_t unk00;
    uint32_t uiDataOffset;
    uint32_t unk0c;
};

struct CombatBehaviorStack_140891030
{
    char* pDataBuffer;
    uint64_t unk08;
    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    uint32_t unk14;
    union
    {
        CombatBehaviorStackFrame_140891030* pHeap;
        CombatBehaviorStackFrame_140891030 kLocal[1];
    };

    CombatBehaviorStackFrame_140891030* GetFrames() { return bLocal ? kLocal : pHeap; }
    template <class T> T* GetData(uint32_t uiFrame) { return (T*)(pDataBuffer + GetFrames()[uiFrame].uiDataOffset); }
};

struct CombatBehaviorStackObjectPtr_140891030
{
    CombatBehaviorStack_140891030* pStack;
    uint32_t uiIndex;

    template <class T> T* Get() const { return pStack->GetData<T>(uiIndex); }
};

class CombatBehaviorThread
{
public:
    void SetFailed(bool abFailed);
    void Ascend();

    CombatBehaviorStackObjectPtr_140891030 GetCurrentObject() const { return kCurrentObject; }

    uint8_t pad00[0x128];
    CombatBehaviorStackObjectPtr_140891030 kCurrentObject;
};

// The combat behavior thread running on this OS thread.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

struct CombatTarget_140891030
{
    uint8_t pad00[0x6c];
    uint32_t uiId;
};

struct CombatAim_140891030
{
    uint8_t pad00[0x10];
    CombatTarget_140891030* pTarget;
    uint8_t pad18[0xc];
    uint32_t uiTargetId;
    uint8_t pad28[0xc];
    uint32_t uiFlags;
};

struct GunData_140891030
{
    uint8_t pad00[0x10];
    CombatAim_140891030* pAim;
    CombatAim_140891030* pFire;
    CombatAim_140891030* pPrevFire;
};

class CombatBehaviorGunFire
{
public:
    void Enter();
};

class CombatBehaviorGunSuppressiveFire : public CombatBehaviorGunFire
{
public:
    void Enter();
};

// src: PC_PDB_2019 0x140891030
void CombatBehaviorGunSuppressiveFire::Enter()
{
    CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
    GunData_140891030* pData = pThread->GetCurrentObject().Get<GunData_140891030>();
    CombatAim_140891030* pAim = pData->pAim;
    if (pAim && pData->pFire)
    {
        uint32_t uiId = pAim->uiTargetId;
        if (!uiId || (pAim->pTarget && pAim->pTarget->uiId == uiId))
        {
            pAim->uiFlags |= 0x4000;
            pData->pFire->uiFlags &= ~2u;
            pData->pPrevFire = pData->pFire;
            CombatBehaviorGunFire::Enter();
            return;
        }
    }
    pThread->SetFailed(true);
    pThread->Ascend();
}
}   // namespace f4m_140891030

// @f4 0x1408910e0
// CombatBehaviorGunSuppressiveFire::Exit   combatbehaviorrangedgun.cpp:744
namespace f4m_1408910f0 {
// src: PC_PDB_2019 0x1408910f0
struct CombatObjectEntry_1408910f0
{
    void* pType;
    unsigned int uiOffset;
    unsigned int pad;
};

struct CombatBehaviorStack_1408910f0
{
    char* pBuffer;                 // +0x00
    char pad08[8];
    unsigned int uiCapacityAndFlag; // +0x10
    unsigned int pad14;
    union
    {
        CombatObjectEntry_1408910f0* pHeap;           // +0x18
        CombatObjectEntry_1408910f0 aLocal[1];
    };
    CombatObjectEntry_1408910f0* GetEntries() { return (uiCapacityAndFlag & 0x80000000) ? aLocal : pHeap; }
};

class CombatAimController
{
public:
    void ClearAim();
    char pad[0x34];
    unsigned int uiFlags; // +0x34
};

class CombatBehaviorContextGun
{
public:
    void StopFiring();
    char pad[0x10];
    CombatAimController* pAimController;   // +0x10
    CombatAimController* pFireController;  // +0x18
    CombatAimController* pLastController;  // +0x20
};

class CombatBehaviorThread
{
public:
    char pad[0x128];
    CombatBehaviorStack_1408910f0* pContextStack; // +0x128
    unsigned int uiContextIndex;                  // +0x130
    template <class T> T* GetContext()
    {
        CombatBehaviorStack_1408910f0* pStack = pContextStack;
        return (T*)(pStack->pBuffer + pStack->GetEntries()[uiContextIndex].uiOffset);
    }
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread; // the running behaviour thread

class CombatBehaviorGunFire {};

class CombatBehaviorGunSuppressiveFire : public CombatBehaviorGunFire
{
public:
    char pad[8];
    void Exit();
};

void CombatBehaviorGunSuppressiveFire::Exit()
{
    CombatBehaviorController_pCurrentThread->GetContext<CombatBehaviorContextGun>()->StopFiring();
    CombatBehaviorContextGun* pContext = CombatBehaviorController_pCurrentThread->GetContext<CombatBehaviorContextGun>();
    if (pContext->pAimController && pContext->pFireController)
    {
        pContext->pAimController->uiFlags &= ~0x4000u;
        CombatAimController* pFire = pContext->pFireController;
        pFire->uiFlags |= 2;
        pFire->ClearAim();
        pContext->pLastController = pContext->pAimController;
    }
}
}   // namespace f4m_1408910f0

// @f4 0x1408911a0
// CombatBehaviorGunFireCharge::Enter   combatbehaviorrangedgun.cpp:753
namespace f4m_1408911b0 {
class TESObjectCELL;
class BGSEquipIndex {
public:
  unsigned uiIndex;
};

class HandleManager;
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject() throw();
  virtual void DeleteThis() throw();
  long refCount;
  void Release() throw() {
    unsigned remaining = _InterlockedDecrement(&refCount);
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}
  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  NiPointer &operator=(T *value) throw() {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
    return *this;
  }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) throw() { this->value = bits; }
  BSPointerHandle(const BSPointerHandle &h) throw() { this->value = h.value; }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0xb8 - 0x30];
  TESObjectCELL *parentCell;
};
class Actor : public TESObjectREFR {
public:
  bool CanRangedAttack(BGSEquipIndex aEquipIndex) const throw();
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &handle,
      NiPointer<T> &out) throw();
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
extern const ActorHandle BSUntypedPointerHandle_hNull;

struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, ActorHandle h) throw()
      : direct(ptr), handle(ptr ? BSUntypedPointerHandle_hNull : h) {}
};
struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pPointer;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned iBits = aHandle.value;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pPointer);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.ptr != 0;
}

struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  explicit ActorRef(const ActorSource &source) throw() {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};

struct CombatTargetState {
  char state[0x27];
  bool bTargetDetected;
};
struct CombatController {
  char state[0x48];
  CombatTargetState *pTargetState;
  char state50[0x18];
  unsigned hAttacker, hTarget;
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
  ActorSource Attacker() throw() {
    return ActorSource(spCachedAttacker, ActorHandle(hAttacker));
  }
};
struct CombatBehaviorController {
  char state[0x68];
  CombatController *pCombatController;
};
class CombatProjectileAimController {
public:
  bool CheckRange() throw();
};
struct AITimer {
  float fStartTime, fTargetTime;
  void Start(float t) throw();
};
class CombatBehaviorContextGun {
public:
  AITimer TargetUpdateTimer, GunStateUpdateTimer;
  NiPointer<CombatProjectileAimController> spAimController,
      spSuppressionAimController;
  CombatProjectileAimController *pCurrentAimController;
  char weaponState[0x10];
  BGSEquipIndex EquipIndex;
  bool CheckAmmo() const throw();
  bool CheckDetection() const throw();
  bool StartCharge() throw();
  float CalcFireChargeTime() const throw();
};
struct ContextEntry {
  unsigned __int64 node;
  unsigned offset, size;
};
struct ContextStore {
  char *data;
  unsigned __int64 capacity;
  unsigned entryCapacity;
  union {
    ContextEntry local[4];
    ContextEntry *heap;
  };
  ContextEntry *Entries() { return entryCapacity & 0x80000000u ? local : heap; }
};
struct CombatBehaviorThread {
  char stack[0x128];
  ContextStore *context;
  unsigned index;
  char nodeState[0x24];
  CombatBehaviorController *pController;
  CombatBehaviorContextGun *Context() throw() {
    return reinterpret_cast<CombatBehaviorContextGun *>(
        context->data + context->Entries()[index].offset);
  }
  void SetFailed(bool abFailed) throw();
  void Ascend() throw();
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;
extern float AITimer_fTimer;
inline void AITimer::Start(float t) throw() {
  fStartTime = AITimer_fTimer;
  fTargetTime = t;
}
class CombatBehaviorGunFire {
  void *vtbl;
};
class CombatBehaviorGunFireCharge : public CombatBehaviorGunFire {
  AITimer ChargeTimer;

public:
  void Enter() throw();
};
// src: PC_PDB_2019 0x1408911b0
void CombatBehaviorGunFireCharge::Enter() throw() {
  ActorRef spattacker(
      CombatBehaviorController_pCurrentThread->pController->pCombatController->Attacker());
  CombatBehaviorContextGun *context = CombatBehaviorController_pCurrentThread->Context();
  bool bStarted = false;
  if (spattacker.actor->CanRangedAttack(context->EquipIndex) &&
      context->CheckAmmo() &&
      (context->pCurrentAimController != context->spAimController.ptr ||
       CombatBehaviorController_pCurrentThread->pController->pCombatController->pTargetState
           ->bTargetDetected) &&
      context->CheckDetection() &&
      (!context->pCurrentAimController ||
       context->pCurrentAimController->CheckRange())) {
    bStarted = context->StartCharge();
    ChargeTimer.Start(context->CalcFireChargeTime());
  }
  if (!bStarted) {
    CombatBehaviorThread *thread = CombatBehaviorController_pCurrentThread;
    thread->SetFailed(true);
    thread->Ascend();
  }
}
}   // namespace f4m_1408911b0

// @f4 0x140891350
// CombatBehaviorGunFireCharge::Update   combatbehaviorrangedgun.cpp:776
namespace f4m_140891360 {
// src: PC_PDB_2019 0x140891360

struct AITimer {
    float m_start;
    float m_end;
};

class CombatProjectileAimController {
public:
    bool CheckRange();
};

class CombatBehaviorGunFire {
public:
    char m_pad00[8];
    void Update();
};

class CombatBehaviorGunFireCharge : public CombatBehaviorGunFire {
public:
    AITimer ChargeTimer;
    void Update();
};

struct CombatBehaviorStack {
    void* m_base;
    char m_pad00[8];
    unsigned int m_flags;
    unsigned int m_pad01;
    void* m_storage;
};

struct ContextHandle {
    CombatBehaviorStack* m_stack;
    unsigned int m_index;
};

struct CombatBehaviorThread {
    char m_pad00[0x128];
    ContextHandle m_context;
};

class CombatBehaviorContextGun {
public:
    char m_pad00[0x20];
    CombatProjectileAimController* pCurrentAimController;
    bool CheckDetection() const;
    bool CheckAim() const;
    bool ShouldStartSuppression() const;
    bool StartFiring();
};

class CombatBehaviorAccessors {
public:
    static void Fail();
};

extern "C" __declspec(thread) char tls_pad_0[0x8f0];
extern "C" __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
extern "C" const float DAT_142c4b1f4;
extern "C" const float AITimer_fTimer;
extern "C" const float DAT_14371dfa8;

static __forceinline bool TimerIsSet(const AITimer& timer)
{
    return timer.m_end > DAT_142c4b1f4;
}

static __forceinline bool TimerIsExpired(const AITimer& timer)
{
    return (AITimer_fTimer - timer.m_start) >= timer.m_end;
}

void CombatBehaviorGunFireCharge::Update()
{
    if (TimerIsSet(ChargeTimer))
    {
        if (TimerIsExpired(ChargeTimer))
        {
            CombatBehaviorThread* thread = CombatBehaviorController_pCurrentThread;
            ContextHandle handle = thread->m_context;
            CombatBehaviorStack* stack = handle.m_stack;
            unsigned int index = handle.m_index;
            char* elems = (stack->m_flags & 0x80000000u) ? (char*)&stack->m_storage : (char*)stack->m_storage;
            unsigned int offset = *(unsigned int*)(elems + (unsigned long long)index * 16 + 8);
            CombatBehaviorContextGun* context = (CombatBehaviorContextGun*)((char*)stack->m_base + offset);

            if (context->CheckDetection() &&
                (!context->pCurrentAimController || context->pCurrentAimController->CheckRange()) &&
                context->CheckAim())
            {
                if (context->StartFiring())
                {
                    ChargeTimer.m_start = -3.402823466e+38f;
                    ChargeTimer.m_end = -3.402823466e+38f;
                    return;
                }
                return CombatBehaviorAccessors::Fail();
            }

            if (context->ShouldStartSuppression())
                return CombatBehaviorAccessors::Fail();

            ChargeTimer.m_end = AITimer_fTimer + DAT_14371dfa8 - ChargeTimer.m_start;
            return;
        }
    }

    if (!TimerIsSet(ChargeTimer))
        CombatBehaviorGunFire::Update();
}
}   // namespace f4m_140891360

// @f4 0x140891480
// CombatBehaviorGunFireCharge::SaveGame   combatbehaviorrangedgun.cpp:800
namespace f4m_140891490 {
struct Object
{
    uint8_t unknown000[0x8];
    uint8_t unknown008;
};

void AITimer_SaveGame(void* object, void* data);

void CombatBehaviorGunFireCharge_SaveGame(Object* object, void* data)
{
    AITimer_SaveGame(object, data);
    AITimer_SaveGame(&object->unknown008, data);
}
}   // namespace f4m_140891490

// @f4 0x1408914c0
// CombatBehaviorGunFireCharge::LoadGame   combatbehaviorrangedgun.cpp:809
namespace f4m_1408914d0 {
void AITimer_LoadGame(NiObject* object, void* arg);

void CombatBehaviorGunFireCharge_LoadGame(NiObject* object, void* arg)
{
    AITimer_LoadGame(object, arg);
    AITimer_LoadGame(reinterpret_cast<NiObject*>(reinterpret_cast<uintptr_t>(object) + 8), arg);
}
}   // namespace f4m_1408914d0

// @f4 0x140891500
// CombatBehaviorGunSuppressiveFireCharge::Enter   combatbehaviorrangedgun.cpp:832
namespace f4m_140891510 {
struct CombatBehaviorStackFrame_140891510
{
    uint64_t unk00;
    uint32_t uiDataOffset;
    uint32_t unk0c;
};

struct CombatBehaviorStack_140891510
{
    char* pDataBuffer;
    uint64_t unk08;
    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    uint32_t unk14;
    union
    {
        CombatBehaviorStackFrame_140891510* pHeap;
        CombatBehaviorStackFrame_140891510 kLocal[1];
    };

    CombatBehaviorStackFrame_140891510* GetFrames() { return bLocal ? kLocal : pHeap; }
    template <class T> T* GetData(uint32_t uiFrame) { return (T*)(pDataBuffer + GetFrames()[uiFrame].uiDataOffset); }
};

struct CombatBehaviorStackObjectPtr_140891510
{
    CombatBehaviorStack_140891510* pStack;
    uint32_t uiIndex;

    template <class T> T* Get() const { return pStack->GetData<T>(uiIndex); }
};

class CombatBehaviorThread
{
public:
    void SetFailed(bool abFailed);
    void Ascend();

    CombatBehaviorStackObjectPtr_140891510 GetCurrentObject() const { return kCurrentObject; }

    uint8_t pad00[0x128];
    CombatBehaviorStackObjectPtr_140891510 kCurrentObject;
};

// The combat behavior thread running on this OS thread.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

struct CombatTarget_140891510
{
    uint8_t pad00[0x6c];
    uint32_t uiId;
};

struct CombatAim_140891510
{
    uint8_t pad00[0x10];
    CombatTarget_140891510* pTarget;
    uint8_t pad18[0xc];
    uint32_t uiTargetId;
    uint8_t pad28[0xc];
    uint32_t uiFlags;
};

struct GunData_140891510
{
    uint8_t pad00[0x10];
    CombatAim_140891510* pAim;
    CombatAim_140891510* pFire;
    CombatAim_140891510* pPrevFire;
};

class CombatBehaviorGunFireCharge
{
public:
    void Enter();
};

class CombatBehaviorGunSuppressiveFireCharge : public CombatBehaviorGunFireCharge
{
public:
    void Enter();
};

// src: PC_PDB_2019 0x140891510
void CombatBehaviorGunSuppressiveFireCharge::Enter()
{
    CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
    GunData_140891510* pData = pThread->GetCurrentObject().Get<GunData_140891510>();
    CombatAim_140891510* pAim = pData->pAim;
    if (pAim && pData->pFire)
    {
        uint32_t uiId = pAim->uiTargetId;
        if (!uiId || (pAim->pTarget && pAim->pTarget->uiId == uiId))
        {
            pAim->uiFlags |= 0x4000;
            pData->pFire->uiFlags &= ~2u;
            pData->pPrevFire = pData->pFire;
            CombatBehaviorGunFireCharge::Enter();
            return;
        }
    }
    pThread->SetFailed(true);
    pThread->Ascend();
}
}   // namespace f4m_140891510

// @f4 0x1408915c0
// CombatBehaviorGunSuppressiveFireCharge::Exit   combatbehaviorrangedgun.cpp:842
namespace f4m_1408915d0 {
// src: PC_PDB_2019 0x1408915d0
// CombatBehaviorGunSuppressiveFireCharge::Exit() (Game/AI/Combat/CombatBehaviorRangedGun.cpp): stops firing and, when
// a charge aim controller was swapped in, hands aiming back to the regular aim controller.

// src: PC_PDB_2019 (CombatAimController, reduced)
class CombatAimController
{
public:
    void ClearAim();

    char unk00[0x34];
    unsigned int uiFlags;   // 34
};

// src: PC_PDB_2019 (CombatBehaviorContextGun, reduced)
class CombatBehaviorContextGun
{
public:
    void StopFiring();

    char unk00[0x10];
    CombatAimController* pAimController;          // 10
    CombatAimController* pChargeAimController;    // 18
    CombatAimController* pCurrentAimController;   // 20
};

// One frame of the behavior stack: the object and the offset of its data in the stack buffer.
struct CombatBehaviorStackEntry
{
    void* pObject;          // 00
    unsigned int uiOffset;  // 08
};

// src: PC_PDB_2019 (CombatBehaviorStack, reduced): the data buffer and its frames (small array, local storage when the
// top bit of the capacity word is set)
class CombatBehaviorStack
{
public:
    CombatBehaviorStackEntry* GetEntries() { return (uiCapacity & 0x80000000) ? (CombatBehaviorStackEntry*)&pEntries : pEntries; }

    template <class T>
    T* GetData(unsigned int auiIndex) { return (T*)(pBuffer + GetEntries()[auiIndex].uiOffset); }

    char* pBuffer;                         // 00
    char unk08[0x10 - 0x08];
    unsigned int uiCapacity;               // 10
    CombatBehaviorStackEntry* pEntries;    // 18
};

// src: PC_PDB_2019 (CombatBehaviorThread, reduced)
class CombatBehaviorThread
{
public:
    template <class T>
    T* GetCurrentContext() { return pStack->GetData<T>(uiCurrentFrame); }

    char unk000[0x128];
    CombatBehaviorStack* pStack;   // 128
    unsigned int uiCurrentFrame;   // 130
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;   // the running combat behavior thread

// src: PC_PDB_2019 (CombatBehaviorGunFireCharge / CombatBehaviorGunSuppressiveFireCharge)
class CombatBehaviorGunFireCharge
{
public:
    void Exit();
};

class CombatBehaviorGunSuppressiveFireCharge : public CombatBehaviorGunFireCharge
{
public:
    void Exit();
};

void CombatBehaviorGunSuppressiveFireCharge::Exit()
{
    CombatBehaviorController_pCurrentThread->GetCurrentContext<CombatBehaviorContextGun>()->StopFiring();

    CombatBehaviorContextGun* pContext = CombatBehaviorController_pCurrentThread->GetCurrentContext<CombatBehaviorContextGun>();
    if (pContext->pAimController && pContext->pChargeAimController) {
        pContext->pAimController->uiFlags &= ~0x4000;
        CombatAimController* pChargeAimController = pContext->pChargeAimController;
        pChargeAimController->uiFlags |= 2;
        pChargeAimController->ClearAim();
        pContext->pCurrentAimController = pContext->pAimController;
    }
}
}   // namespace f4m_1408915d0

// @f4 0x140891870
// CombatBehaviorGunReload::ProcessEvent   combatbehaviorrangedgun.cpp:869
namespace f4m_140891880 {
class Actor;
struct BGSEquipIndex {
  unsigned int uiIndex;
};

class Actor {
public:
  unsigned int GetCurrentAmmoCount(BGSEquipIndex aIndex);
};

namespace ActionInput {
struct Data {
  float fValue;
  Data(float a = 0.0f) : fValue(a) {}
};
}

class CombatAnimation {
public:
  enum ANIM { ANIM_RELOAD = 0x1a };
  static bool Execute(Actor *apActor, ANIM aAnim, ActionInput::Data aData);
};

namespace BSRandom {
float Float0To1();
}

struct WeaponData {
  char pad0[0x110];
  unsigned int uiFlags;
  char pad114[0x130 - 0x114];
  unsigned short usAmmoCapacity;

  bool GetChargingReload() const { return (uiFlags >> 3) & 1; }
};

struct TESObjectWEAP {
  char pad0[0x198];
  WeaponData weapData;
};

struct CombatBehaviorContextGun {
  char pad0[0x28];
  TESObjectWEAP *pWeapon;
  WeaponData *pInstanceData;
  BGSEquipIndex EquipIndex;

  bool GetChargingReload() const {
    return pInstanceData ? pInstanceData->GetChargingReload()
                         : pWeapon->weapData.GetChargingReload();
  }
  unsigned short GetAmmoCapacity() const {
    return pInstanceData ? pInstanceData->usAmmoCapacity
                         : pWeapon->weapData.usAmmoCapacity;
  }
};

struct CombatBehaviorStackEntry {
  void *pNode;
  unsigned int uiContextOffset;
};

struct CombatBehaviorStack {
  char *pContextData;
  char pad8[8];
  struct EntryArray {
    unsigned int uiFlags;
    union {
      CombatBehaviorStackEntry *pEntries;
      CombatBehaviorStackEntry InlineEntries[1];
    };
    CombatBehaviorStackEntry *GetEntries() {
      return (uiFlags & 0x80000000) ? InlineEntries : pEntries;
    }
    CombatBehaviorStackEntry &operator[](unsigned int i) { return GetEntries()[i]; }
  } Entries;
};

struct CombatBehaviorStackPos {
  CombatBehaviorStack *pStack;
  unsigned int uiIndex;

  template <class T> T *GetContext() const {
    return (T *)(pStack->pContextData + pStack->Entries[uiIndex].uiContextOffset);
  }
};

struct CombatBehaviorThread {
  char pad0[0x128];
  CombatBehaviorStackPos CurrentPos;

  CombatBehaviorStackPos GetCurrentPos() const { return CurrentPos; }
};

extern "C" __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;

class CombatAnimationEvent {
public:
  Actor &rActor;
  BSFixedString Event;
  BSFixedString Payload;
};

extern "C" BSFixedString FixedStrings_strReloadComplete;
extern "C" float DAT_14371e0e0;

class CombatBehaviorGunReload {
public:
  void ProcessEvent(CombatAnimationEvent const &arEvent);
};

// src: PC_PDB_2019 0x140891880
void CombatBehaviorGunReload::ProcessEvent(CombatAnimationEvent const &arEvent) {
  if (arEvent.Event.pData == FixedStrings_strReloadComplete.pData) {
    CombatBehaviorContextGun *pContext =
        CombatBehaviorController_pCurrentThread->GetCurrentPos().GetContext<CombatBehaviorContextGun>();
    float fChance = DAT_14371e0e0;
    if (!(BSRandom::Float0To1() > fChance) &&
        pContext->GetChargingReload()) {
      unsigned short usCapacity = pContext->GetAmmoCapacity();
      if (arEvent.rActor.GetCurrentAmmoCount(pContext->EquipIndex) < usCapacity)
        CombatAnimation::Execute(&arEvent.rActor, CombatAnimation::ANIM_RELOAD,
                                 ActionInput::Data(0.0f));
    }
  }
}
}   // namespace f4m_140891880

// @f4 0x140892620
// CombatBehaviorGunReloadBehindCover::Exit   combatbehaviorrangedgun.cpp:992
namespace f4m_140892630 {
// src: PC_PDB_2019 0x140892630 (declaration types; members are read and written at byte offsets)

extern __declspec(thread) uint8_t CombatBehaviorController_pCurrentThread[];
extern uint8_t CombatMovementResource[];
bool CombatBehaviorController_GetResource(uint8_t*, uint8_t*, uint8_t*);
void CombatBehaviorResource_ForceReleaseResource(uint8_t*, uint8_t*);

void CombatBehaviorGunReloadBehindCover_Exit(uint8_t* self)
{
    uint64_t h18;
    uint64_t t0;
    uint64_t t1;
    bool r2;
    uint64_t t3;
    int32_t r4;
    h18 = (uint64_t)0;
    t0 = *(uint64_t*)(CombatBehaviorController_pCurrentThread);
    t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x158);
    r2 = CombatBehaviorController_GetResource((uint8_t*)t1, CombatMovementResource, (uint8_t*)&h18);
    if (((uint8_t)r2 != (uint8_t)0x0)) {
        CombatBehaviorResource_ForceReleaseResource((uint8_t*)h18, (uint8_t*)*(uint64_t*)(CombatBehaviorController_pCurrentThread));
    }
    t3 = h18;
    if ((t3 != (uint64_t)0)) {
        r4 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t3 + 0x8));
        if ((r4 == 0)) {
            ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t3) + 0x8))();
        }
    }
}
}   // namespace f4m_140892630

// @f4 0x1408926a0
// CombatBehaviorGunReloadBehindCover::SaveGame   combatbehaviorrangedgun.cpp:1013
namespace f4m_1408926b0 {
extern "C" void CombatObjectT_Save(void* self, void* data);
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t size);

struct Target_1408926b0 {
    uint64_t unk00;
    void* unk08;
    float unk10;
    float unk14;
    float unk18;
};

struct Buffer_1408926b0 {
    uint64_t unk00;
    uint8_t* data;
    uint32_t unk10;
    uint32_t unk14;
};

extern "C" void CombatBehaviorGunReloadBehindCover_SaveGame(Target_1408926b0* self, Buffer_1408926b0* buffer)
{
    CombatObjectT_Save(buffer, self->unk08);
    float x = self->unk10;
    float y = self->unk14;
    float z = self->unk18;
    uint32_t newSize = buffer->unk14 + 0xc;
    if (newSize > buffer->unk10) {
        BGSSaveGameBuffer_ExpandBuffer(buffer, newSize);
    }
    uint8_t* dst = buffer->data + buffer->unk14;
    *reinterpret_cast<float*>(dst) = x;
    *reinterpret_cast<float*>(dst + 4) = y;
    *reinterpret_cast<float*>(dst + 8) = z;
    buffer->unk14 = newSize;
}
}   // namespace f4m_1408926b0

// @f4 0x140892730
// CombatBehaviorGunReloadBehindCover::LoadGame   combatbehaviorrangedgun.cpp:1023
namespace f4m_140892740 {
class BGSLoadFormBuffer;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class CombatObjectSaveLoadManager;

// The engine's reference-counted base: a private stand-in.
// src: PDB 1.10.155 (class name, member names)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    uint32_t IncRefCount() { return _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    uint32_t DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (newRefCount == 0)
        {
            DeleteThis();
        }
        return newRefCount;
    }

    uint32_t m_uiRefCount;
};

// The engine's counted pointer: a private stand-in. It releases its object through its own Release member.
// src: PDB 1.10.155 (class name, member names, Acquire, Release and their parameter name)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(NULL) {}
    NiPointer(const NiPointer& other) : m_pObject(other.m_pObject)
    {
        if (m_pObject)
        {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer() { Release(m_pObject); }

    T* Acquire(T* apObject)
    {
        if (apObject)
        {
            apObject->IncRefCount();
        }
        return apObject;
    }
    void Release(T* apObject)
    {
        if (apObject)
        {
            apObject->DecRefCount();
        }
    }

    NiPointer& operator=(const NiPointer& rhs)
    {
        if (m_pObject != rhs.m_pObject)
        {
            T* pOld = m_pObject;
            m_pObject = Acquire(rhs.m_pObject);
            Release(pOld);
        }
        return *this;
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOld);
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class CombatBehaviorGunReloadBehindCover;
class CombatPath;

class CombatBehaviorGunReloadBehindCover
{
public:
    void LoadGame(BGSLoadFormBuffer*);

    uint8_t unknown000[0x8];
    NiPointer<CombatPath> spPath;
    uint8_t unknown010[0xc];
};

class CombatObject : public NiRefObject
{
public:
};

class CombatPath : public CombatObject
{
public:
};

class BGSLoadGameBuffer
{
public:
    // src: PC_PDB_2019 0x140d06e20
    void LoadDataEndian(void*, unsigned int, unsigned int);
};

template <class, class, class, class> class CombatObjectT;
template <>
class CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>
{
public:
    // src: PC_PDB_2019 0x14108b190
    static CombatObject* Load(BGSLoadGameBuffer*);
};

class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
};

// src: PC_PDB_2019 0x140892740 (function name)
// src: PDB 1.10.155 (parameter names, class names, member names, member types, base classes)
void CombatBehaviorGunReloadBehindCover::LoadGame(BGSLoadFormBuffer* loadGameBuffer)
{
    CombatObject* entry;

    entry = CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(loadGameBuffer);
    this->spPath = static_cast<CombatPath*>(entry);
    loadGameBuffer->LoadDataEndian(this->unknown010, 0xc, 4);
}
}   // namespace f4m_140892740

// @f4 0x1408927e0
// <lambda_f4ba842ce9b1bd86c7e4ea90339e9414>::operator()   combatpathingrequest.h:70
namespace f4m_1408927f0 {
struct Condition
{
    uint16_t value;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*ConditionTest)(const Condition* condition, const Condition* input);
extern ConditionTest** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct ConditionInput
{
    const Condition* input;

    int32_t lambda_f4ba842c_op_call(const Condition* condition) const;
};

int32_t ConditionInput::lambda_f4ba842c_op_call(const Condition* condition) const
{
    if (!(condition->flags & 0x80))
    {
        const Condition* argument = input;
        const size_t conditionType = condition->type;
        const size_t argumentType = argument->type;
        const bool result = CombatMathUtilities_pCheckIntersectionFunctionArray[conditionType][argumentType](condition, argument);
        if (result == (condition->flags & 1))
            return 0;
    }
    return 1;
}
}   // namespace f4m_1408927f0

// @f4 0x140892850
// <lambda_1e35682c799c8530e988fa9f4c079f90>::operator()   combatpathingrequest.h:71
namespace f4m_140892860 {
struct Node_140892860
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_140892860* a_node, Node_140892860* a_other);

extern MatchFunc** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct NodeRef_140892860
{
    Node_140892860* node;
};

uint32_t lambda_1e35682c_op_call(NodeRef_140892860* a_this, Node_140892860* a_node)
{
    if ((a_node->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_140892860

// @f4 0x1408928c0
// <lambda_7324678f83209302f6ba94e5abf651a2>::operator()   combatpathingrequest.h:72
namespace f4m_1408928d0 {
// src: reasoned name. A collision pair handler (the dispatch tables hold one per pair of shape types).
typedef void (*CollisionPairHandler)();

extern CollisionPairHandler** CombatMathUtilities_pCheckIntersectionFunctionArray;  // a collision pair dispatch table, indexed by the two shape types

// src: reasoned name. The head of a collision shape: its type index at +2 and flags at +3.
struct CollisionShapeHeader {
    uint16_t unk00;  // 00
    uint8_t type;    // 02
    uint8_t flags;   // 03
};

// src: reasoned name. A query holding the shape tested against.
struct CollisionPairQuery {
    CollisionShapeHeader* other;  // 00
};

// Looks up the pair handler for the two shape types and asks it about the pair.
inline bool Handle_145a5cf50(CollisionShapeHeader* shape, CollisionShapeHeader* other)
{
    return reinterpret_cast<bool (*)(CollisionShapeHeader*, CollisionShapeHeader*)>(
        CombatMathUtilities_pCheckIntersectionFunctionArray[shape->type][other->type])(shape, other);
}

// src: reasoned name (one instance of a collision filter template). 1 unless the shape takes part (flag 0x80) and the pair handler disagrees with its expected answer (flag bit 0).
uint32_t lambda_7324678f_op_call(CollisionPairQuery* query, CollisionShapeHeader* shape)
{
    if (shape->flags & 0x80) {
        if (Handle_145a5cf50(shape, query->other) != (shape->flags & 1)) {
            return 0;
        }
    }
    return 1;
}
}   // namespace f4m_1408928d0

// @f4 0x140892920
// CombatBehaviorTreeGun::Initialize   combatbehaviorrangedgun.cpp:80
namespace f4m_140892930 {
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
extern const char DAT_142d0ddc8;
extern const char DAT_142d0dd08;
extern const char DAT_142d0de88;
extern const char DAT_142d0acd8;
extern const char DAT_142d0dee8;
extern const char DAT_142d0dc48;
extern const char DAT_142d0db88;
extern const char DAT_142d0dac8;
extern const char DAT_142d0da08;
extern const char DAT_142d0d7c8;
extern const char DAT_142d0d948;
extern const char DAT_142d0d888;
extern const char DAT_142d0d708;
extern const char DAT_142d0de28;
extern const char DAT_142d0ac18;
extern const char DAT_142d0d648;

struct Actor;
struct EquipContext;
struct InventoryItem;
struct GunContext;
struct Attacker {};
struct ChanceExpression { float (*evaluate)(Actor*); Attacker subject; };
struct RandomExpression { bool (*test)(float); ChanceExpression chance; };
struct RandomNode : TreeNode { RandomExpression expression; bool enabled; };
struct IdleNode : TreeNode { float duration; };
struct ConditionNode : TreeNode { bool (*test)(const GunContext*); bool enabled; };
struct ValueNode : TreeNode { TreeNode* child; unsigned (*select)(const GunContext*); };
struct ContextNode : TreeNode { const InventoryItem* (*item)(EquipContext*); };
bool RandomBoolChance(float);
const InventoryItem* CombatBehaviorEquipContext_QEquippedItem(EquipContext*);
unsigned CombatBehaviorContextGun_GetAttackType(const GunContext*);
bool CombatBehaviorContextGun_CheckShouldReload(const GunContext*);
float CombatAIFormulas_CalcRangedGunReloadBehindCoverChance(Actor*);
float CombatAIFormulas_CalcRangedGunAttackChance(Actor*);

void CombatBehaviorTreeGun_Initialize(BehaviorTree* tree) {
    IdleNode* idle;
    if (IdleNode* storage=AllocateNode<IdleNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&DAT_142d0b948;
        storage->duration=0.25f;
        idle=storage;
    } else {
        idle=0;
    }
    TreeNode* reload;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&DAT_142d0ddc8;
        reload=storage;
    } else {
        reload=0;
    }
    TreeNode* coveredReload;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&DAT_142d0dd08;
        coveredReload=storage;
    } else {
        coveredReload=0;
    }
    ChanceExpression randomReloadChance;
    randomReloadChance.evaluate=CombatAIFormulas_CalcRangedGunReloadBehindCoverChance;
    RandomExpression randomReloadPredicate={RandomBoolChance,randomReloadChance};
    RandomNode* randomReload;
    if (RandomNode* storage=AllocateNode<RandomNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&DAT_142d0de88;
        storage->expression=randomReloadPredicate;
        storage->enabled=true;
        randomReload=storage;
    } else {
        randomReload=0;
    }
    char randomReloadLabel[260];
    FormatTextBuffer(randomReloadLabel,sizeof(randomReloadLabel),"RandomNode - %s","Reload Behind Cover");
    FixedString randomReloadName;
    BSFixedString_op_assign(&randomReload->name,BSFixedString_ctor(&randomReloadName,randomReloadLabel));
    BSFixedString_dtor(&randomReloadName);
    CombatBehaviorTreeNode_AddChild(randomReload,coveredReload);
    TreeBranch coveredReloadBranch;
    CombatBehaviorTree_AddNode(&coveredReloadBranch,"Reload Behind Cover",coveredReload);
    TreeNode* reloadSelector;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&DAT_142d0acd8;
        reloadSelector=storage;
    } else {
        reloadSelector=0;
    }
    ConditionNode* checkReload;
    if (ConditionNode* storage=AllocateNode<ConditionNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&DAT_142d0dee8;
        storage->test=CombatBehaviorContextGun_CheckShouldReload;
        storage->enabled=true;
        checkReload=storage;
    } else {
        checkReload=0;
    }
    char checkReloadLabel[260];
    FormatTextBuffer(checkReloadLabel,sizeof(checkReloadLabel),"ConditionalNode - %s","Reload Selector");
    FixedString checkReloadName;
    BSFixedString_op_assign(&checkReload->name,BSFixedString_ctor(&checkReloadName,checkReloadLabel));
    BSFixedString_dtor(&checkReloadName);
    CombatBehaviorTreeNode_AddChild(checkReload,reloadSelector);
    TreeBranch reloadSelectorBranch;
    CombatBehaviorTree_AddNode(&reloadSelectorBranch,"Reload Selector",reloadSelector);
    TreeNode* suppressCharge;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&DAT_142d0dc48;
        suppressCharge=storage;
    } else {
        suppressCharge=0;
    }
    TreeNode* fireCharge;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&DAT_142d0db88;
        fireCharge=storage;
    } else {
        fireCharge=0;
    }
    TreeNode* chargeSelector;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&DAT_142d0acd8;
        chargeSelector=storage;
    } else {
        chargeSelector=0;
    }
    ChanceExpression randomChargeChance;
    randomChargeChance.evaluate=CombatAIFormulas_CalcRangedGunAttackChance;
    RandomExpression randomChargePredicate={RandomBoolChance,randomChargeChance};
    RandomNode* randomCharge;
    if (RandomNode* storage=AllocateNode<RandomNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&DAT_142d0de88;
        storage->expression=randomChargePredicate;
        storage->enabled=true;
        randomCharge=storage;
    } else {
        randomCharge=0;
    }
    char randomChargeLabel[260];
    FormatTextBuffer(randomChargeLabel,sizeof(randomChargeLabel),"RandomNode - %s","Fire Charge Selector");
    FixedString randomChargeName;
    BSFixedString_op_assign(&randomCharge->name,BSFixedString_ctor(&randomChargeName,randomChargeLabel));
    BSFixedString_dtor(&randomChargeName);
    CombatBehaviorTreeNode_AddChild(randomCharge,chargeSelector);
    TreeBranch chargeSelectorBranch;
    CombatBehaviorTree_AddNode(&chargeSelectorBranch,"Fire Charge Selector",chargeSelector);
    TreeNode* suppressBurst;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&DAT_142d0dac8;
        suppressBurst=storage;
    } else {
        suppressBurst=0;
    }
    TreeNode* fireBurst;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&DAT_142d0da08;
        fireBurst=storage;
    } else {
        fireBurst=0;
    }
    TreeNode* burstSelector;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&DAT_142d0d7c8;
        burstSelector=storage;
    } else {
        burstSelector=0;
    }
    ChanceExpression randomBurstChance;
    randomBurstChance.evaluate=CombatAIFormulas_CalcRangedGunAttackChance;
    RandomExpression randomBurstPredicate={RandomBoolChance,randomBurstChance};
    RandomNode* randomBurst;
    if (RandomNode* storage=AllocateNode<RandomNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&DAT_142d0de88;
        storage->expression=randomBurstPredicate;
        storage->enabled=true;
        randomBurst=storage;
    } else {
        randomBurst=0;
    }
    char randomBurstLabel[260];
    FormatTextBuffer(randomBurstLabel,sizeof(randomBurstLabel),"RandomNode - %s","Burst Fire Selector");
    FixedString randomBurstName;
    BSFixedString_op_assign(&randomBurst->name,BSFixedString_ctor(&randomBurstName,randomBurstLabel));
    BSFixedString_dtor(&randomBurstName);
    CombatBehaviorTreeNode_AddChild(randomBurst,burstSelector);
    TreeBranch burstSelectorBranch;
    CombatBehaviorTree_AddNode(&burstSelectorBranch,"Burst Fire Selector",burstSelector);
    TreeNode* suppressFire;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&DAT_142d0d948;
        suppressFire=storage;
    } else {
        suppressFire=0;
    }
    TreeNode* fire;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&DAT_142d0d888;
        fire=storage;
    } else {
        fire=0;
    }
    TreeNode* fireSelector;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&DAT_142d0d7c8;
        fireSelector=storage;
    } else {
        fireSelector=0;
    }
    ChanceExpression randomFireChance;
    randomFireChance.evaluate=CombatAIFormulas_CalcRangedGunAttackChance;
    RandomExpression randomFirePredicate={RandomBoolChance,randomFireChance};
    RandomNode* randomFire;
    if (RandomNode* storage=AllocateNode<RandomNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&DAT_142d0de88;
        storage->expression=randomFirePredicate;
        storage->enabled=true;
        randomFire=storage;
    } else {
        randomFire=0;
    }
    char randomFireLabel[260];
    FormatTextBuffer(randomFireLabel,sizeof(randomFireLabel),"RandomNode - %s","Fire Selector");
    FixedString randomFireName;
    BSFixedString_op_assign(&randomFire->name,BSFixedString_ctor(&randomFireName,randomFireLabel));
    BSFixedString_dtor(&randomFireName);
    CombatBehaviorTreeNode_AddChild(randomFire,fireSelector);
    TreeBranch fireSelectorBranch;
    CombatBehaviorTree_AddNode(&fireSelectorBranch,"Fire Selector",fireSelector);
    TreeNode* selector;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&DAT_142d0d708;
        selector=storage;
    } else {
        selector=0;
    }
    ValueNode* mode;
    if (ValueNode* storage=AllocateNode<ValueNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&DAT_142d0de28;
        storage->child=selector;
        storage->select=CombatBehaviorContextGun_GetAttackType;
        mode=storage;
    } else {
        mode=0;
    }
    FixedString modeName;
    BSFixedString_op_assign(&selector->name,BSFixedString_ctor(&modeName,"Gun Attack Type Selector"));
    BSFixedString_dtor(&modeName);
    char modeLabel[260];
    FormatTextBuffer(modeLabel,sizeof(modeLabel),"ValueNode - %s","Gun Attack Type Selector");
    TreeBranch modeBranch;
    CombatBehaviorTree_AddNode(&modeBranch,modeLabel,mode);
    TreeNode* attackSelector;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&DAT_142d0acd8;
        attackSelector=storage;
    } else {
        attackSelector=0;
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
        storage->dispatch=&DAT_142d0d648;
        storage->item=CombatBehaviorEquipContext_QEquippedItem;
        context=storage;
    } else {
        context=0;
    }
    TreeBranch idleBranch;
    TreeBranch* idleBranchLink=CombatBehaviorTree_AddNode(&idleBranch,"Gun Attack Idle",idle);
    TreeBranch reloadBranch;
    TreeBranch* reloadBranchLink=CombatBehaviorTree_AddNode(&reloadBranch,"Reload",reload);
    TreeBranch* coveredReloadChildren=CombatBehaviorTree_TreeBuilder_op_convert(&coveredReloadBranch,reloadBranchLink);
    TreeBranch* reloadSelectorChildren=CombatBehaviorTree_TreeBuilder_op_at(&reloadSelectorBranch,coveredReloadChildren);
    TreeBranch suppressChargeBranch;
    TreeBranch* suppressChargeBranchLink=CombatBehaviorTree_AddNode(&suppressChargeBranch,"Suppressive Fire Charge",suppressCharge);
    TreeBranch fireChargeBranch;
    TreeBranch* fireChargeBranchLink=CombatBehaviorTree_AddNode(&fireChargeBranch,"Fire Charge",fireCharge);
    TreeBranch* fireChargeChildren=CombatBehaviorTree_TreeBuilder_op_convert(fireChargeBranchLink,suppressChargeBranchLink);
    TreeBranch* chargeSelectorChildren=CombatBehaviorTree_TreeBuilder_op_at(&chargeSelectorBranch,fireChargeChildren);
    TreeBranch suppressBurstBranch;
    TreeBranch* suppressBurstBranchLink=CombatBehaviorTree_AddNode(&suppressBurstBranch,"Suppressive Burst Fire",suppressBurst);
    TreeBranch fireBurstBranch;
    TreeBranch* fireBurstBranchLink=CombatBehaviorTree_AddNode(&fireBurstBranch,"Burst Fire",fireBurst);
    TreeBranch* fireBurstChildren=CombatBehaviorTree_TreeBuilder_op_convert(fireBurstBranchLink,suppressBurstBranchLink);
    TreeBranch* burstSelectorChildren=CombatBehaviorTree_TreeBuilder_op_at(&burstSelectorBranch,fireBurstChildren);
    TreeBranch suppressFireBranch;
    TreeBranch* suppressFireBranchLink=CombatBehaviorTree_AddNode(&suppressFireBranch,"Suppressive Fire",suppressFire);
    TreeBranch fireBranch;
    TreeBranch* fireBranchLink=CombatBehaviorTree_AddNode(&fireBranch,"Fire",fire);
    TreeBranch* fireChildren=CombatBehaviorTree_TreeBuilder_op_convert(fireBranchLink,suppressFireBranchLink);
    TreeBranch* fireSelectorChildren=CombatBehaviorTree_TreeBuilder_op_at(&fireSelectorBranch,fireChildren);
    fireSelectorChildren=CombatBehaviorTree_TreeBuilder_op_convert(fireSelectorChildren,burstSelectorChildren);
    fireSelectorChildren=CombatBehaviorTree_TreeBuilder_op_convert(fireSelectorChildren,chargeSelectorChildren);
    TreeBranch* modeChildren=CombatBehaviorTree_TreeBuilder_op_at(&modeBranch,fireSelectorChildren);
    modeChildren=CombatBehaviorTree_TreeBuilder_op_convert(modeChildren,reloadSelectorChildren);
    modeChildren=CombatBehaviorTree_TreeBuilder_op_convert(modeChildren,idleBranchLink);
    TreeBranch attackSelectorBranch;
    TreeBranch* attackSelectorBranchLink=CombatBehaviorTree_AddNode(&attackSelectorBranch,"Gun Attack Selector",attackSelector);
    TreeBranch* attackSelectorChildren=CombatBehaviorTree_TreeBuilder_op_at(attackSelectorBranchLink,modeChildren);
    TreeBranch repeatBranch;
    TreeBranch* repeatBranchLink=CombatBehaviorTree_AddNode(&repeatBranch,"Gun Attack Repeat",repeat);
    TreeBranch* repeatChildren=CombatBehaviorTree_TreeBuilder_op_at(repeatBranchLink,attackSelectorChildren);
    TreeBranch contextBranch;
    TreeBranch* contextBranchLink=CombatBehaviorTree_AddNode(&contextBranch,"Gun Context",context);
    TreeBranch* contextChildren=CombatBehaviorTree_TreeBuilder_op_at(contextBranchLink,repeatChildren);
    CombatBehaviorTree_CreateTree(tree,CombatBehaviorTree_TreeBuilder_GetNode(contextChildren));
    contextBranch.Release();
    repeatBranch.Release();
    attackSelectorBranch.Release();
    modeBranch.Release();
    fireSelectorBranch.Release();
    fireBranch.Release();
    suppressFireBranch.Release();
    burstSelectorBranch.Release();
    fireBurstBranch.Release();
    suppressBurstBranch.Release();
    chargeSelectorBranch.Release();
    fireChargeBranch.Release();
    suppressChargeBranch.Release();
    reloadSelectorBranch.Release();
    coveredReloadBranch.Release();
    reloadBranch.Release();
    idleBranch.Release();
}
}   // namespace f4m_140892930

// @f4 0x1408938a0
// <lambda_39337aff6ff92915a5d4067422a20ca7>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1408938b0 {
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
bool lambda_39337aff_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1408938b0

// @f4 0x140893920
// <lambda_5a53ff3474c6a357175291a9bd08ab87>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140893930 {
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
bool lambda_5a53ff34_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140893930

// @f4 0x1408939a0
// <lambda_ce27b37c1c2e3db39dcd57e7f74c9247>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1408939b0 {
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
bool lambda_ce27b37c_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1408939b0

// @f4 0x140893a30
// <lambda_eee8c2daa25b4d919ab5ef24dc3e74ab>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140893a40 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_eee8c2da_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140893a40

// @f4 0x140893a50
// <lambda_eee8c2daa25b4d919ab5ef24dc3e74ab>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140893a60 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_eee8c2da(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140893a60

// @f4 0x140893aa0
// <lambda_e2768f5839693950e77f7817338472d2>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140893ab0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140893ab0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140893ab0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140893ab0* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry140893ab0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_e2768f58_op_call(void* context, Entry140893ab0** item)
{
    EntryManager140893ab0* manager = DAT_1438ccfd0;
    Entry140893ab0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140893ab0

// @f4 0x140893af0
// <lambda_e2768f5839693950e77f7817338472d2>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140893b00 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_e2768f58(ManagedObject* const& object)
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
}   // namespace f4m_140893b00

// @f4 0x140893b50
// <lambda_c0dd3cba5e96b57344da00b4db58564a>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140893b60 {
// Control word of a model database entry. // src: PDB 1.10.155
struct ModelDBEntry
{
    char Reserved[0xC];
    volatile uint32_t Ctrl;
};

extern unsigned __int64 DAT_1458cd0a0;

extern "C" void BSResource_EntryDBBase_ForceLoadEntry(void* aDatabase, ModelDBEntry* aEntry);

// Force-loads the model entry when its control word is in the pending state.
// src: PDB 1.10.155 (<lambda_c0dd3cba5e96b57344da00b4db58564a>::operator())
char lambda_c0dd3cba_op_call(void* aHandle, ModelDBEntry** aEntryPtr)
{
    (void)aHandle;
    ModelDBEntry* entry = *aEntryPtr;
    unsigned __int64 databasePtr = DAT_1458cd0a0;
    uint32_t state = entry->Ctrl & 0x70000000u;
    state += 0xF0000000u;
    if ((state & 0xEFFFFFFFu) == 0)
    {
        BSResource_EntryDBBase_ForceLoadEntry((void*)(databasePtr + 0x100), entry);
        (void)entry->Ctrl;
    }
    return 1;
}
}   // namespace f4m_140893b60

// @f4 0x140893ba0
// <lambda_c0dd3cba5e96b57344da00b4db58564a>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140893bb0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_c0dd3cba(ManagedObject* const& object)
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
}   // namespace f4m_140893bb0

// @f4 0x140893ce0
// CombatBehaviorExpression<CombatBehaviorFunc1<bool (__cdecl*)(float),CombatBehaviorExpression<CombatBehaviorFunc1<float (__cdecl*)(Actor *),CombatBehaviorTree::CombatBehaviorAttacker> > > >::operator<b   combatbehaviorexpression.h:63
namespace f4m_140893cf0 {
class StepTarget;

// src: reasoned name. A step: a follow-up to run, a function run on a resolved target, and the target's source.
struct ResolvedStep {
    void (*next)();                   // 00
    void (*run)(StepTarget* target);  // 08
    char source[8];                   // 10
};

StepTarget* CombatBehaviorTree_CombatBehaviorAttacker_op_convert(void* source);  // resolves the target

// src: reasoned name (one instance of a template). Runs the function on the resolved target, then the follow-up.
void CombatBehaviorExpression_op_lessbool(ResolvedStep* step)
{
    step->run(CombatBehaviorTree_CombatBehaviorAttacker_op_convert(step->source));
    step->next();
}
}   // namespace f4m_140893cf0

// @f4 0x140893d60
// CombatBehaviorFunc1<bool (__cdecl*)(float),CombatBehaviorExpression<CombatBehaviorFunc1<float (__cdecl*)(Actor *),CombatBehaviorTree::CombatBehaviorAttacker> > >::operator<bool> bool   combatbehaviorexpression.h:99
namespace f4m_140893d70 {
class StepTarget;

// src: reasoned name. A step: a follow-up to run, a function run on a resolved target, and the target's source.
struct ResolvedStep {
    void (*next)();                   // 00
    void (*run)(StepTarget* target);  // 08
    char source[8];                   // 10
};

StepTarget* CombatBehaviorTree_CombatBehaviorAttacker_op_convert(void* source);  // resolves the target

// src: reasoned name (one instance of a template). Runs the function on the resolved target, then the follow-up.
void CombatBehaviorFunc1_op_lessbool(ResolvedStep* step)
{
    step->run(CombatBehaviorTree_CombatBehaviorAttacker_op_convert(step->source));
    step->next();
}
}   // namespace f4m_140893d70

// @f4 0x140893fa0
// CombatBehaviorTree::AddValueNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGun,enum CombatBehaviorContextGun::ATTACK_TYPE (__cdecl CombatBehaviorContextGun::*)(void)const>   combatbehaviortree.h:72
namespace f4m_140893fb0 {
void CombatBehaviorTree_AddValueNodeT(void* apThis);

void* CombatBehaviorTree_AddValueNode(void* apThis)
{
	CombatBehaviorTree_AddValueNodeT(apThis);
	return apThis;
}
}   // namespace f4m_140893fb0

// @f4 0x140893fc0
// CombatBehaviorTree::AddValueNodeT<unsigned int,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGun,enum CombatBehaviorContextGun::ATTACK_TYPE (__cdecl CombatBehaviorContextGun::   combatbehaviortree.inl:86
namespace f4m_140893fd0 {
struct Allocator {
    uint32_t state;
};

struct FixedString {
    const char* data;
};

struct Node {
    void* vtable;
    char field_08[0x20];
    void* field_28;
    void* field_30;
};

struct Owner {
    char field_00[8];
    FixedString field_08;
};

extern Allocator DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142d0de28;

void MemoryManager_UpdateInitState(Allocator* allocator, int* guard);
void* MemoryManager_Allocate(Allocator* allocator, size_t size, uint32_t alignment, bool flag);
void CombatBehaviorTreeNode_ctor(Node* node);
FixedString* BSFixedString_ctor(FixedString* string, const char* text);
void BSFixedString_op_assign(FixedString* target, FixedString* source);
void BSFixedString_dtor(FixedString* string);
int BSsprintf(char* buffer, size_t size, const char* format, ...);
void CombatBehaviorTree_AddNode(void* result, const char* text, Node* node);

// Builds a node, registers the name on the owner and hands the node to the result.
void* CombatBehaviorTree_AddValueNodeT(void* result, const char* name, void** value, Owner* owner)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Node* memory = static_cast<Node*>(MemoryManager_Allocate(&DAT_1438cc980, 0x38, 0, false));
    Node* node;
    if (memory) {
        CombatBehaviorTreeNode_ctor(memory);
        memory->vtable = &DAT_142d0de28;
        memory->field_28 = owner;
        memory->field_30 = *value;
        node = memory;
    } else {
        node = 0;
    }
    FixedString string;
    BSFixedString_op_assign(&owner->field_08, BSFixedString_ctor(&string, name));
    BSFixedString_dtor(&string);
    char buffer[0x104];
    BSsprintf(buffer, 0x104, "ValueNode - %s", name);
    CombatBehaviorTree_AddNode(result, buffer, node);
    return result;
}
}   // namespace f4m_140893fd0

// @f4 0x1408940b0
// CombatBehaviorStack::Allocate<CombatBehaviorChildSelector<IndexChildSelector> >   combatbehaviorstack.inl:74
namespace f4m_1408940c0 {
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
Cursor* CombatBehaviorStack_Allocate(Buffer* buffer, Cursor* out)
{
    uint32_t newSize = buffer->size + 4;
    CombatBehaviorStack_CheckBuffer(buffer, newSize);
    uint32_t offset = buffer->size;
    out->buffer = buffer;
    out->offset = offset;
    buffer->size = newSize;
    return out;
}
}   // namespace f4m_1408940c0

// @f4 0x140894100
// CombatBehaviorStack::Allocate<CombatBehaviorLoopFallbackSelector<NextChildSelector> >   combatbehaviorstack.inl:74
namespace f4m_140894110 {
struct Elem8_140894110 { int32_t unk00; int32_t unk04; };

struct Iter_140894110 {
    void* arr;
    uint32_t off;
    Iter_140894110(void* a, uint32_t o) : arr(a), off(o) {}
};

struct Arr_140894110 {
    uint8_t* data;
    uint32_t cap;
    uint32_t sizeBytes;

    void CombatBehaviorStack_CheckBuffer(uint32_t newSize);
    Iter_140894110 CombatBehaviorStack_Allocate_2();
};

// src: reasoned name (reserve 8 bytes, append element, return iterator)
Iter_140894110 Arr_140894110::CombatBehaviorStack_Allocate_2() {
    uint32_t newSize = sizeBytes + 8;
    CombatBehaviorStack_CheckBuffer(newSize);
    uint32_t oldSize = sizeBytes;
    Iter_140894110 it(this, oldSize);
    sizeBytes = newSize;
    Elem8_140894110* p = reinterpret_cast<Elem8_140894110*>(data + oldSize);
    if (p) {
        p->unk04 = -1;
    }
    return it;
}
}   // namespace f4m_140894110

// @f4 0x140894200
// CombatBehaviorStack::Allocate<CombatBehaviorContextGun,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext,NiPointer<CombatInventoryItem> const & (__cdecl CombatBehaviorEquipC   combatbehaviorstack.inl:86
namespace f4m_140894210 {
struct StackBuffer;

// A position in a byte stack: the buffer and the offset of the item.
struct StackRef {
    StackBuffer* buffer;
    uint32_t offset;

    StackRef(StackBuffer* b, uint32_t o) : buffer(b), offset(o) {}
};

// A growable byte stack.
struct StackBuffer {
    uint8_t* data;       // 0x00
    uint32_t capacity;   // 0x08
    uint32_t size;       // 0x0C

    void CombatBehaviorStack_CheckBuffer(uint32_t required);
    StackRef CombatBehaviorStack_Allocate_3(void** (*const& getter)(void*));
};

// A saved frame position.
struct FrameEntry {
    StackBuffer* buffer;
    uint32_t offset;
};

// Byte stack plus the offsets of its frames (inline storage while bit 31 of capacity is set).
struct FrameStack {
    StackBuffer bytes;        // 0x00
    uint32_t frameCapacity;   // 0x10
    uint32_t pad14;
    union {
        FrameEntry* heapFrames;
        FrameEntry localFrames[1];
    };

    FrameEntry* GetFrames() { return (frameCapacity & 0x80000000) ? localFrames : heapFrames; }
};

// The current frame: its stack and index.
struct FrameRef {
    FrameStack* stack;
    uint32_t index;

    void* Get() { return stack->bytes.data + stack->GetFrames()[index].offset; }
};

struct ThreadContext {
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    FrameRef frame;   // 0x128
};

extern __declspec(thread) ThreadContext* CombatBehaviorController_pCurrentThread;

struct SingletonArray_140898ec0 {
    void* data;
    uint32_t capacity;
    uint32_t pad0C;
    uint32_t size;
    uint32_t pad14;
    uint32_t extraSize;   // 0x18
};
SingletonArray_140898ec0* GetSingletonArray_140898ec0();

void CombatBehaviorContextGun_ctor_2(void* memory, void* source);

inline uint32_t AlignUp4(uint32_t value) { return (value + 3) & ~3u; }

// Pushes a node record (0x40 bytes plus the shared extra data) built from the current frame.
StackRef StackBuffer::CombatBehaviorStack_Allocate_3(void** (*const& getter)(void*))
{
    uint32_t required = AlignUp4(AlignUp4(GetSingletonArray_140898ec0()->extraSize) + 0x40) + size;
    CombatBehaviorStack_CheckBuffer(required);
    uint32_t start = size;
    size = required;
    StackRef result(this, start);
    void* memory = data + start;
    if (memory) {
        ThreadContext* context = CombatBehaviorController_pCurrentThread;
        FrameRef frame = context->frame;
        CombatBehaviorContextGun_ctor_2(memory, *getter(frame.Get()));
    }
    return result;
}
}   // namespace f4m_140894210

// @f4 0x1408942c0
// CombatBehaviorStack::Allocate<CombatBehaviorGunBurstFire>   combatbehaviorstack.inl:74
namespace f4m_1408942d0 {
// An append-only byte buffer.
struct Buffer {
    uint8_t* data;      // 0x00
    uint32_t capacity;  // 0x08
    uint32_t size;      // 0x0C
};

// A position inside a buffer: the buffer and a byte offset.
struct Cursor {
    Buffer* buffer;   // 0x00
    uint32_t offset;  // 0x08
};

void CombatBehaviorStack_CheckBuffer(Buffer* buffer, uint32_t newSize);

Cursor* CombatBehaviorStack_Allocate_4(Buffer* __restrict buffer, Cursor* __restrict result)
{
    uint32_t newSize = buffer->size + 24;

    CombatBehaviorStack_CheckBuffer(buffer, newSize);

    uint32_t offset = buffer->size;
    result->buffer = buffer;
    result->offset = offset;
    buffer->size = newSize;

    float* values = (float*)(buffer->data + offset);
    if (values) {
        values[0] = -3.402823466e+38f;
        values[1] = -3.402823466e+38f;
        values[2] = -3.402823466e+38f;
        values[3] = -3.402823466e+38f;
        values[4] = -3.402823466e+38f;
        values[5] = -3.402823466e+38f;
    }

    return result;
}
}   // namespace f4m_1408942d0

// @f4 0x140894340
// CombatBehaviorStack::Allocate<CombatBehaviorGunFire>   combatbehaviorstack.inl:74
namespace f4m_140894350 {
// CombatBehaviorStack_Allocate_5: appends a new 8-byte record to a byte buffer: makes room for it (CombatBehaviorStack_CheckBuffer), builds it in place
// (two floats at the lowest finite value) and returns a handle of the buffer and the record's offset. The buffer, the record and the handle are private stand-ins in own words; the record's fields are named by
// their offsets.

struct Record
{
    Record() : unknown00(-FLT_MAX), unknown04(-FLT_MAX) {}

    float unknown00;
    float unknown04;
};

struct ByteBuffer;

struct RecordHandle
{
    ByteBuffer* buffer;
    uint32_t offset;
};

struct ByteBuffer
{
    RecordHandle CombatBehaviorStack_Allocate_5();
    void CombatBehaviorStack_CheckBuffer(uint32_t size);   // makes room for the given size

    uint8_t* data;
    uint32_t unknown008;
    uint32_t size;
};

RecordHandle ByteBuffer::CombatBehaviorStack_Allocate_5()
{
    uint32_t newSize = size + sizeof(Record);
    CombatBehaviorStack_CheckBuffer(newSize);
    RecordHandle handle = { this, size };
    size = newSize;
    new (data + handle.offset) Record;
    return handle;
}
}   // namespace f4m_140894350

// @f4 0x1408943a0
// CombatBehaviorStack::Allocate<CombatBehaviorGunFireCharge>   combatbehaviorstack.inl:74
namespace f4m_1408943b0 {
// CombatBehaviorStack_Allocate_6: appends a new 16-byte record to a byte buffer: makes room for it (CombatBehaviorStack_CheckBuffer), builds it in place
// (four floats at the lowest finite value) and returns a handle of the buffer and the record's offset. The buffer, the record and the handle are private stand-ins in own words; the record's fields are named by
// their offsets.

struct Record
{
    Record() : unknown00(-FLT_MAX), unknown04(-FLT_MAX), unknown08(-FLT_MAX), unknown0c(-FLT_MAX) {}

    float unknown00;
    float unknown04;
    float unknown08;
    float unknown0c;
};

struct ByteBuffer;

struct RecordHandle
{
    ByteBuffer* buffer;
    uint32_t offset;
};

struct ByteBuffer
{
    RecordHandle CombatBehaviorStack_Allocate_6();
    void CombatBehaviorStack_CheckBuffer(uint32_t size);   // makes room for the given size

    uint8_t* data;
    uint32_t unknown008;
    uint32_t size;
};

RecordHandle ByteBuffer::CombatBehaviorStack_Allocate_6()
{
    uint32_t newSize = size + sizeof(Record);
    CombatBehaviorStack_CheckBuffer(newSize);
    RecordHandle handle = { this, size };
    size = newSize;
    new (data + handle.offset) Record;
    return handle;
}
}   // namespace f4m_1408943b0

// @f4 0x140894460
// CombatBehaviorStack::Allocate<CombatBehaviorGunReloadBehindCover>   combatbehaviorstack.inl:74
namespace f4m_140894470 {
uint64_t CombatBehaviorStack_CheckBuffer(uint64_t, uint32_t);
uint64_t CombatBehaviorEventSink_ctor(uint64_t);

extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

uint64_t CombatBehaviorStack_Allocate_7(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    CombatBehaviorStack_CheckBuffer(arg1, (value1 + 0x20));
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = (value1 + 0x20);
    *reinterpret_cast<uint64_t*>(arg2) = arg1;
    *reinterpret_cast<uint32_t*>(arg2 + 0x8) = value3;
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1);
    if ((static_cast<uint64_t>(value3) + value7) == 0) {
        return arg2;
    }
    CombatBehaviorEventSink_ctor((static_cast<uint64_t>(value3) + value7) + 0x1);
    *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(value3) + value7) + 0x8) = 0;
    const float value10 = NiPoint3_ZERO;
    *reinterpret_cast<float*>((static_cast<uint64_t>(value3) + value7) + 0x10) = value10;
    const float value12 = DAT_145c08da4;
    *reinterpret_cast<float*>((static_cast<uint64_t>(value3) + value7) + 0x14) = value12;
    const float value14 = DAT_145c08da8;
    *reinterpret_cast<float*>((static_cast<uint64_t>(value3) + value7) + 0x18) = value14;
    return arg2;
}
}   // namespace f4m_140894470

// @f4 0x1408944e0
// CombatBehaviorStack::Allocate<CombatBehaviorGunSuppressiveBurstFire>   combatbehaviorstack.inl:74
namespace f4m_1408944f0 {
// An append-only byte buffer.
struct Buffer {
    uint8_t* data;      // 0x00
    uint32_t capacity;  // 0x08
    uint32_t size;      // 0x0C
};

// A position inside a buffer: the buffer and a byte offset.
struct Cursor {
    Buffer* buffer;   // 0x00
    uint32_t offset;  // 0x08
};

void CombatBehaviorStack_CheckBuffer(Buffer* buffer, uint32_t newSize);

Cursor* CombatBehaviorStack_Allocate_8(Buffer* __restrict buffer, Cursor* __restrict result)
{
    uint32_t newSize = buffer->size + 24;

    CombatBehaviorStack_CheckBuffer(buffer, newSize);

    uint32_t offset = buffer->size;
    result->buffer = buffer;
    result->offset = offset;
    buffer->size = newSize;

    float* values = (float*)(buffer->data + offset);
    if (values) {
        values[0] = -3.402823466e+38f;
        values[1] = -3.402823466e+38f;
        values[2] = -3.402823466e+38f;
        values[3] = -3.402823466e+38f;
        values[4] = -3.402823466e+38f;
        values[5] = -3.402823466e+38f;
    }

    return result;
}
}   // namespace f4m_1408944f0

// @f4 0x140894560
// CombatBehaviorStack::Allocate<CombatBehaviorGunSuppressiveFire>   combatbehaviorstack.inl:74
namespace f4m_140894570 {
// CombatBehaviorStack_Allocate_9: appends a new 8-byte record to a byte buffer: makes room for it (CombatBehaviorStack_CheckBuffer), builds it in place
// (two floats at the lowest finite value) and returns a handle of the buffer and the record's offset. The buffer, the record and the handle are private stand-ins in own words; the record's fields are named by
// their offsets.

struct Record
{
    Record() : unknown00(-FLT_MAX), unknown04(-FLT_MAX) {}

    float unknown00;
    float unknown04;
};

struct ByteBuffer;

struct RecordHandle
{
    ByteBuffer* buffer;
    uint32_t offset;
};

struct ByteBuffer
{
    RecordHandle CombatBehaviorStack_Allocate_9();
    void CombatBehaviorStack_CheckBuffer(uint32_t size);   // makes room for the given size

    uint8_t* data;
    uint32_t unknown008;
    uint32_t size;
};

RecordHandle ByteBuffer::CombatBehaviorStack_Allocate_9()
{
    uint32_t newSize = size + sizeof(Record);
    CombatBehaviorStack_CheckBuffer(newSize);
    RecordHandle handle = { this, size };
    size = newSize;
    new (data + handle.offset) Record;
    return handle;
}
}   // namespace f4m_140894570

// @f4 0x1408945c0
// CombatBehaviorStack::Allocate<CombatBehaviorGunSuppressiveFireCharge>   combatbehaviorstack.inl:74
namespace f4m_1408945d0 {
// CombatBehaviorStack_Allocate_10: appends a new 16-byte record to a byte buffer: makes room for it (CombatBehaviorStack_CheckBuffer), builds it in place
// (four floats at the lowest finite value) and returns a handle of the buffer and the record's offset. The buffer, the record and the handle are private stand-ins in own words; the record's fields are named by
// their offsets.

struct Record
{
    Record() : unknown00(-FLT_MAX), unknown04(-FLT_MAX), unknown08(-FLT_MAX), unknown0c(-FLT_MAX) {}

    float unknown00;
    float unknown04;
    float unknown08;
    float unknown0c;
};

struct ByteBuffer;

struct RecordHandle
{
    ByteBuffer* buffer;
    uint32_t offset;
};

struct ByteBuffer
{
    RecordHandle CombatBehaviorStack_Allocate_10();
    void CombatBehaviorStack_CheckBuffer(uint32_t size);   // makes room for the given size

    uint8_t* data;
    uint32_t unknown008;
    uint32_t size;
};

RecordHandle ByteBuffer::CombatBehaviorStack_Allocate_10()
{
    uint32_t newSize = size + sizeof(Record);
    CombatBehaviorStack_CheckBuffer(newSize);
    RecordHandle handle = { this, size };
    size = newSize;
    new (data + handle.offset) Record;
    return handle;
}
}   // namespace f4m_1408945d0

// @f4 0x1408946d0
// CombatBehaviorTree::CreateConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGun,bool (__cdecl CombatBehaviorContextGun::*)(void)const> > >   combatbehaviortree.inl:178
namespace f4m_1408946e0 {
// Heap that node allocations come from, and its initialisation flag.
extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142d0dee8;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint32_t size, uint32_t alignment, bool clear);
void CombatBehaviorTreeNode_ctor(void* node);

// Node with a vtable, a 64-bit value and a flag byte, 0x38 bytes.
struct TreeNode {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    uint64_t value;
    bool flag;
};

static inline void* AllocateFromHeap(uint32_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

// Allocates a node, constructs its base, and stores the flag and a copy of the source value.
TreeNode* CombatBehaviorTree_CreateConditionalNode(const uint64_t* source, bool flag)
{
    TreeNode* node = static_cast<TreeNode*>(AllocateFromHeap(0x38));
    if (node != 0) {
        CombatBehaviorTreeNode_ctor(node);
        node->vtable = &DAT_142d0dee8;
        node->value = *source;
        node->flag = flag;
        return node;
    }
    return 0;
}
}   // namespace f4m_1408946e0

// @f4 0x140894760
// CombatBehaviorTree::CreateContext<CombatBehaviorContextGun,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext,NiPointer<CombatInventoryItem> const & (__cdecl CombatBehaviorEq   combatbehaviortree.inl:195
namespace f4m_140894770 {
struct Node {
    void* vtable;
    uint8_t field_08[0x20];
    uint64_t field_28;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142d0d648;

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
        node->vtable = &DAT_142d0d648;
        node->field_28 = *source;
        return node;
    }
    return 0;
}
}   // namespace f4m_140894770

// @f4 0x140894820
// CombatBehaviorTree::CreateObject<CombatBehaviorChildSelector<IndexChildSelector> >   combatbehaviortree.inl:100
namespace f4m_140894830 {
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

// src: RTTI
class IndexChildSelector;
// src: RTTI
template <class Selector>
class CombatBehaviorChildSelector;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorChildSelector<IndexChildSelector> >::Create();
}   // namespace f4m_140894830

// @f4 0x140894890
// CombatBehaviorTree::CreateObject<CombatBehaviorLoopFallbackSelector<NextChildSelector> >   combatbehaviortree.inl:100
namespace f4m_1408948a0 {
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

// src: RTTI
class NextChildSelector;
// src: RTTI
template <class Selector>
class CombatBehaviorLoopFallbackSelector;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorLoopFallbackSelector<NextChildSelector> >::Create();
}   // namespace f4m_1408948a0

// @f4 0x140894900
// CombatBehaviorTree::CreateObject<CombatBehaviorGunBurstFire>   combatbehaviortree.inl:100
namespace f4m_140894910 {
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

class CombatBehaviorGunBurstFire;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorGunBurstFire>::Create();
}   // namespace f4m_140894910

// @f4 0x140894970
// CombatBehaviorTree::CreateObject<CombatBehaviorGunFire>   combatbehaviortree.inl:100
namespace f4m_140894980 {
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

class CombatBehaviorGunFire;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorGunFire>::Create();
}   // namespace f4m_140894980

// @f4 0x1408949e0
// CombatBehaviorTree::CreateObject<CombatBehaviorGunFireCharge>   combatbehaviortree.inl:100
namespace f4m_1408949f0 {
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

class CombatBehaviorGunFireCharge;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorGunFireCharge>::Create();
}   // namespace f4m_1408949f0

// @f4 0x140894a50
// CombatBehaviorTree::CreateObject<CombatBehaviorGunReload>   combatbehaviortree.inl:100
namespace f4m_140894a60 {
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

class CombatBehaviorGunReload;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorGunReload>::Create();
}   // namespace f4m_140894a60

// @f4 0x140894ac0
// CombatBehaviorTree::CreateObject<CombatBehaviorGunReloadBehindCover>   combatbehaviortree.inl:100
namespace f4m_140894ad0 {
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

class CombatBehaviorGunReloadBehindCover;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorGunReloadBehindCover>::Create();
}   // namespace f4m_140894ad0

// @f4 0x140894b30
// CombatBehaviorTree::CreateObject<CombatBehaviorGunSuppressiveBurstFire>   combatbehaviortree.inl:100
namespace f4m_140894b40 {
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

class CombatBehaviorGunSuppressiveBurstFire;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorGunSuppressiveBurstFire>::Create();
}   // namespace f4m_140894b40

// @f4 0x140894ba0
// CombatBehaviorTree::CreateObject<CombatBehaviorGunSuppressiveFire>   combatbehaviortree.inl:100
namespace f4m_140894bb0 {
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

class CombatBehaviorGunSuppressiveFire;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorGunSuppressiveFire>::Create();
}   // namespace f4m_140894bb0

// @f4 0x140894c10
// CombatBehaviorTree::CreateObject<CombatBehaviorGunSuppressiveFireCharge>   combatbehaviortree.inl:100
namespace f4m_140894c20 {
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

class CombatBehaviorGunSuppressiveFireCharge;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorGunSuppressiveFireCharge>::Create();
}   // namespace f4m_140894c20

// @f4 0x140894ca0
// CombatBehaviorStack::Deallocate<CombatBehaviorContextGun>   combatbehaviorstack.inl:138
namespace f4m_140894cb0 {
struct Info_140894cb0
{
    uint8_t unk00[0x18];
    uint32_t size;
};

struct Buffer_140894cb0
{
    uint8_t* data;
    uint32_t unk08;
    uint32_t remaining;
};

Info_140894cb0* BSTSingletonImplicit_QInstance(Buffer_140894cb0* buffer);
void CombatBehaviorContextGun_dtor(uint8_t* where);

void CombatBehaviorStack_Deallocate(Buffer_140894cb0* buffer)
{
    Info_140894cb0* info = BSTSingletonImplicit_QInstance(buffer);
    uint32_t aligned = (info->size + 3) & 0xfffffffc;
    uint32_t reserved = aligned + 0x40;
    CombatBehaviorContextGun_dtor(buffer->data + (buffer->remaining - reserved));
    buffer->remaining -= (reserved + 3) & 0xfffffffc;
}
}   // namespace f4m_140894cb0

// @f4 0x140894d10
// CombatBehaviorStack::Deallocate<CombatBehaviorGunReload>   combatbehaviorstack.inl:138
namespace f4m_140894d20 {
// src: reasoned name. A byte stack of fixed-size entries: the block and the byte offset past the top entry.
struct EntryByteStackTop {
    char* data;      // 00
    uint32_t unk08;  // 08
    uint32_t top;    // 0C  byte offset past the top entry
};

void CombatBehaviorGunReload_scalar_deleting_destructor(void* entry, uint32_t unk);  // destroys one 0x4-byte entry

// src: reasoned name (one instance of a template). Destroys the top 0x4-byte entry and pops it.
void CombatBehaviorStack_Deallocate_2(EntryByteStackTop* stack)
{
    CombatBehaviorGunReload_scalar_deleting_destructor(stack->data + (stack->top - 0x4), 0);
    stack->top -= 0x4;
}
}   // namespace f4m_140894d20

// @f4 0x140894d40
// CombatBehaviorStack::Deallocate<CombatBehaviorGunReloadBehindCover>   combatbehaviorstack.inl:138
namespace f4m_140894d50 {
// src: reasoned name. A 0x20-byte element of a byte stack; 0x140895f80 destroys one.
struct StackElement_140895f80 {
    char bytes[0x20];

    void CombatBehaviorGunReloadBehindCover_dtor();
};

// src: reasoned name. A byte stack: the block at +0 and the used size in bytes at +0xc.
struct ByteStack {
    char* block;     // 00
    uint32_t unk08;  // 08
    uint32_t used;   // 0c
};

// src: reasoned name (one instance of a stack pop template). Destroys the top 0x20-byte element and pops it.
void CombatBehaviorStack_Deallocate_3(ByteStack* stack)
{
    reinterpret_cast<StackElement_140895f80*>(stack->block + (stack->used - 0x20))->CombatBehaviorGunReloadBehindCover_dtor();
    stack->used -= 0x20;
}
}   // namespace f4m_140894d50

// @f4 0x140894f40
// CombatBehaviorStack::GetObjectSize<CombatBehaviorContextGun>   combatbehaviorstack.h:97
namespace f4m_140894f50 {
// src: reasoned name. The record whose size field (+0x18) is used.
struct SizedInfoF50 {
    char unk00[0x18];
    uint32_t size;  // 18
};

SizedInfoF50* BSTSingletonImplicit_QInstance(void* object);  // the info for the object

// src: reasoned name. The 4-byte aligned size plus a 0x40-byte header.
uint32_t CombatBehaviorStack_GetObjectSize(void* object)
{
    return ((BSTSingletonImplicit_QInstance(object)->size + 3) & ~3u) + 0x40;
}
}   // namespace f4m_140894f50

// @f4 0x140894f60
// CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorContextGun>   combatbehaviorstack.h:50
namespace f4m_140894f70 {
class SizedSource;

// src: reasoned name. A description whose 32-bit size is at +0x18.
struct SizedInfo {
    char unk00[0x18];
    uint32_t size;  // 18
};

SizedInfo* BSTSingletonImplicit_QInstance(SizedSource* source);  // the description of the source

// src: reasoned name. Returns the source's size rounded up to a multiple of 4, plus a 0x40-byte header.
uint32_t CombatBehaviorStackUtilities_GetObjectSize(SizedSource* source)
{
    return ((BSTSingletonImplicit_QInstance(source)->size + 3) & ~3u) + 0x40;
}
}   // namespace f4m_140894f70

// @f4 0x140895080
// CombatObjectT<CombatObject,CombatObjectSaveLoadManager,BGSSaveGameBuffer,BGSLoadGameBuffer>::Load<CombatProjectileAimController>   combatobject.h:46
namespace f4m_140895090 {
class ResultSource;
class ResultValue;

ResultValue* CombatObjectT_Load(ResultSource* source);  // computes the value

// src: reasoned name (one instance of an out-parameter getter template). Stores the computed value into *out.
void CombatObjectT_Load_2(ResultSource* source, ResultValue** out)
{
    *out = CombatObjectT_Load(source);
}
}   // namespace f4m_140895090

// @f4 0x1408950d0
// CombatBehaviorContext<CombatBehaviorContextGun>::CombatBehaviorContext<CombatBehaviorContextGun>
namespace f4m_1408950e0 {
void CombatStaticBlackboard_ctor(void* apThis);

void* CombatBehaviorContext_ctor(void* apThis)
{
	CombatStaticBlackboard_ctor(apThis);
	return apThis;
}
}   // namespace f4m_1408950e0

// @f4 0x1408950f0
// CombatBehaviorEventSink<CombatBehaviorGunReload,CombatAnimationEvent>::CombatBehaviorEventSink<CombatBehaviorGunReload,CombatAnimationEvent>   combatbehaviorflowcontrol.inl:336
namespace f4m_140895100 {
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
}   // namespace f4m_140895100

// @f4 0x140895200
// CombatBehaviorStaticBlackboard<CombatBehaviorContextGun,CombatBehaviorContextBase>::CombatBehaviorStaticBlackboard<CombatBehaviorContextGun,CombatBehaviorContextBase>
namespace f4m_140895210 {
void CombatStaticBlackboard_ctor(void* apThis);

void* CombatBehaviorStaticBlackboard_ctor(void* apThis)
{
	CombatStaticBlackboard_ctor(apThis);
	return apThis;
}
}   // namespace f4m_140895210

// @f4 0x140895220
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (__cdecl*)(float),CombatBehaviorExpression<CombatBehaviorFunc1<float (__cdecl*)(Actor *),CombatBehaviorTree::CombatB   combatbehaviortreenode.h:224
namespace f4m_140895230 {
extern void* DAT_142d0de88[];  // the vtable of CombatBehaviorTreeConditionalNode<...> (decorated .?AV?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorFunc1@P6A_NM@ZV?$CombatBehaviorExpression@V?$CombatBehaviorFunc1@P6AMPEAVActor@@@ZVCombatBehaviorAttacker@CombatBehaviorTree@@@@@@@@@@@@) (src: RTTI)

// src: reasoned name. The 3 words copied into the object.
struct CopiedWords3 {
    void* words[3];
};

// src: RTTI (CombatBehaviorTreeConditionalNode<...> (decorated .?AV?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorFunc1@P6A_NM@ZV?$CombatBehaviorExpression@V?$CombatBehaviorFunc1@P6AMPEAVActor@@@ZVCombatBehaviorAttacker@CombatBehaviorTree@@@@@@@@@@@@)), seen as its vtable, the copied words and the flag.
struct CombatBehaviorTreeConditionalNodeView_140895230 {
    void** vtable;  // 00
    char unk08[0x20];
    void* copied0;  // 28
    void* copied1;  // 30
    void* copied2;  // 38
    bool flag;  // 40
};

void CombatBehaviorTreeNode_ctor(CombatBehaviorTreeConditionalNodeView_140895230* object);  // the base part's constructor

// src: RTTI (CombatBehaviorTreeConditionalNode<...> (decorated .?AV?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorFunc1@P6A_NM@ZV?$CombatBehaviorExpression@V?$CombatBehaviorFunc1@P6AMPEAVActor@@@ZVCombatBehaviorAttacker@CombatBehaviorTree@@@@@@@@@@@@)'s constructor, written out as a free function). Builds the base part, sets the vtable,
// copies the 3 words and stores the flag; returns the object.
CombatBehaviorTreeConditionalNodeView_140895230* CombatBehaviorTreeConditionalNode_ctor(CombatBehaviorTreeConditionalNodeView_140895230* object, const CopiedWords3* words, bool flag)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = DAT_142d0de88;
    object->copied0 = words->words[0];
    object->copied1 = words->words[1];
    object->copied2 = words->words[2];
    object->flag = flag;
    return object;
}
}   // namespace f4m_140895230

// @f4 0x140895280
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGun,bool (__cdecl CombatBehaviorContextGun::*)(void)const> > >::CombatBehaviorTreeConditionalNo   combatbehaviortreenode.h:224
namespace f4m_140895290 {
extern "C" void CombatBehaviorTreeNode_ctor(void* self);
extern "C" void* DAT_142d0dee8;

struct FUN_140895290_Struct
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

extern "C" FUN_140895290_Struct* CombatBehaviorTreeConditionalNode_ctor_2(FUN_140895290_Struct* self, void** src, uint8_t flag)
{
    CombatBehaviorTreeNode_ctor(self);
    self->vtable = &DAT_142d0dee8;
    self->unk28 = *reinterpret_cast<uint64_t*>(src);
    self->unk30 = flag;
    return self;
}
}   // namespace f4m_140895290

// @f4 0x1408952d0
// CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextGun,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext,NiPointer<CombatInventoryItem> const & (__cdecl CombatBehavio   combatbehaviortreenode.h:351
namespace f4m_1408952e0 {
extern void* DAT_142d0d648[];
void CombatBehaviorTreeNode_ctor(void* apThis);

void** CombatBehaviorTreeCreateContextNode1_ctor(void** apThis, void* const* apFunc)
{
	CombatBehaviorTreeNode_ctor(apThis);
	*apThis = DAT_142d0d648;
	apThis[5] = *apFunc;
	return apThis;
}
}   // namespace f4m_1408952e0

// @f4 0x140895310
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextGun>::CombatBehaviorTreeCreateContextNode<CombatBehaviorContextGun>
namespace f4m_140895320 {
extern char DAT_142d0d5e8;

struct VtableObject {
    void* vtable;
};

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeCreateContextNode_ctor(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &DAT_142d0d5e8;
    return object;
}
}   // namespace f4m_140895320

// @f4 0x140895340
// CombatBehaviorTreeNodeObject<CombatBehaviorChildSelector<IndexChildSelector> >::CombatBehaviorTreeNodeObject<CombatBehaviorChildSelector<IndexChildSelector> >
namespace f4m_140895350 {
extern char DAT_142d0d708;

struct VtableObject {
    void* vtable;
};

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObject_ctor(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &DAT_142d0d708;
    return object;
}
}   // namespace f4m_140895350

// @f4 0x140895370
// CombatBehaviorTreeNodeObject<CombatBehaviorLoopFallbackSelector<NextChildSelector> >::CombatBehaviorTreeNodeObject<CombatBehaviorLoopFallbackSelector<NextChildSelector> >
namespace f4m_140895380 {
extern char DAT_142d0d7c8;

struct VtableObject {
    void* vtable;
};

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObject_ctor_2(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &DAT_142d0d7c8;
    return object;
}
}   // namespace f4m_140895380

// @f4 0x1408953a0
// CombatBehaviorTreeNodeObject<CombatBehaviorGunBurstFire>::CombatBehaviorTreeNodeObject<CombatBehaviorGunBurstFire>
namespace f4m_1408953b0 {
extern char DAT_142d0da08;

struct VtableObject {
    void* vtable;
};

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObject_ctor_3(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &DAT_142d0da08;
    return object;
}
}   // namespace f4m_1408953b0

// @f4 0x1408953d0
// CombatBehaviorTreeNodeObject<CombatBehaviorGunFire>::CombatBehaviorTreeNodeObject<CombatBehaviorGunFire>
namespace f4m_1408953e0 {
extern char DAT_142d0d888;

struct VtableObject {
    void* vtable;
};

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObject_ctor_4(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &DAT_142d0d888;
    return object;
}
}   // namespace f4m_1408953e0

// @f4 0x140895400
// CombatBehaviorTreeNodeObject<CombatBehaviorGunFireCharge>::CombatBehaviorTreeNodeObject<CombatBehaviorGunFireCharge>
namespace f4m_140895410 {
struct CombatBehaviorNode {
    const void* const* dispatch;
};

extern "C" {
    extern const void* const DAT_142d0db88[];
    void CombatBehaviorTreeNode_ctor(CombatBehaviorNode*);
}

CombatBehaviorNode* CombatBehaviorTreeNodeObject_ctor_5(CombatBehaviorNode* node)
{
    CombatBehaviorTreeNode_ctor(node);
    node->dispatch = DAT_142d0db88;
    return node;
}
}   // namespace f4m_140895410

// @f4 0x140895430
// CombatBehaviorTreeNodeObject<CombatBehaviorGunReload>::CombatBehaviorTreeNodeObject<CombatBehaviorGunReload>
namespace f4m_140895440 {
extern char DAT_142d0ddc8;

struct VtableObject {
    void* vtable;
};

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObject_ctor_6(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &DAT_142d0ddc8;
    return object;
}
}   // namespace f4m_140895440

// @f4 0x140895460
// CombatBehaviorTreeNodeObject<CombatBehaviorGunReloadBehindCover>::CombatBehaviorTreeNodeObject<CombatBehaviorGunReloadBehindCover>
namespace f4m_140895470 {
extern char DAT_142d0dd08;

struct VtableObject {
    void* vtable;
};

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObject_ctor_7(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &DAT_142d0dd08;
    return object;
}
}   // namespace f4m_140895470

// @f4 0x140895490
// CombatBehaviorTreeNodeObject<CombatBehaviorGunSuppressiveBurstFire>::CombatBehaviorTreeNodeObject<CombatBehaviorGunSuppressiveBurstFire>
namespace f4m_1408954a0 {
extern char DAT_142d0dac8;

struct VtableObject {
    void* vtable;
};

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObject_ctor_8(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &DAT_142d0dac8;
    return object;
}
}   // namespace f4m_1408954a0

// @f4 0x1408954c0
// CombatBehaviorTreeNodeObject<CombatBehaviorGunSuppressiveFire>::CombatBehaviorTreeNodeObject<CombatBehaviorGunSuppressiveFire>
namespace f4m_1408954d0 {
extern char DAT_142d0d948;

struct VtableObject {
    void* vtable;
};

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObject_ctor_9(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &DAT_142d0d948;
    return object;
}
}   // namespace f4m_1408954d0

// @f4 0x1408954f0
// CombatBehaviorTreeNodeObject<CombatBehaviorGunSuppressiveFireCharge>::CombatBehaviorTreeNodeObject<CombatBehaviorGunSuppressiveFireCharge>
namespace f4m_140895500 {
extern char DAT_142d0dc48;

struct VtableObject {
    void* vtable;
};

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObject_ctor_10(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &DAT_142d0dc48;
    return object;
}
}   // namespace f4m_140895500

// @f4 0x140895520
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<IndexChildSelector> >::CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<IndexChildSelector> >
namespace f4m_140895530 {
extern char DAT_142d0d6a8;

struct VtableObject {
    void* vtable;
};

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObjectBase_ctor(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &DAT_142d0d6a8;
    return object;
}
}   // namespace f4m_140895530

// @f4 0x140895550
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorLoopFallbackSelector<NextChildSelector> >::CombatBehaviorTreeNodeObjectBase<CombatBehaviorLoopFallbackSelector<NextChildSelector> >
namespace f4m_140895560 {
extern char DAT_142d0d768;

struct VtableObject {
    void* vtable;
};

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObjectBase_ctor_2(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &DAT_142d0d768;
    return object;
}
}   // namespace f4m_140895560

// @f4 0x140895580
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunBurstFire>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunBurstFire>
namespace f4m_140895590 {
extern char DAT_142d0d9a8;

struct VtableObject {
    void* vtable;
};

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObjectBase_ctor_3(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &DAT_142d0d9a8;
    return object;
}
}   // namespace f4m_140895590

// @f4 0x1408955b0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunFire>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunFire>
namespace f4m_1408955c0 {
extern char DAT_142d0d828;

struct VtableObject {
    void* vtable;
};

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObjectBase_ctor_4(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &DAT_142d0d828;
    return object;
}
}   // namespace f4m_1408955c0

// @f4 0x1408955e0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunFireCharge>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunFireCharge>
namespace f4m_1408955f0 {
extern char DAT_142d0db28;

struct VtableObject {
    void* vtable;
};

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObjectBase_ctor_5(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &DAT_142d0db28;
    return object;
}
}   // namespace f4m_1408955f0

// @f4 0x140895610
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunReload>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunReload>
namespace f4m_140895620 {
extern char DAT_142d0dd68;

struct VtableObject {
    void* vtable;
};

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObjectBase_ctor_6(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &DAT_142d0dd68;
    return object;
}
}   // namespace f4m_140895620

// @f4 0x140895640
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunReloadBehindCover>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunReloadBehindCover>
namespace f4m_140895650 {
extern char DAT_142d0dca8;

struct VtableObject {
    void* vtable;
};

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObjectBase_ctor_7(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &DAT_142d0dca8;
    return object;
}
}   // namespace f4m_140895650

// @f4 0x140895670
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunSuppressiveBurstFire>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunSuppressiveBurstFire>
namespace f4m_140895680 {
extern char DAT_142d0da68;

struct VtableObject {
    void* vtable;
};

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObjectBase_ctor_8(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &DAT_142d0da68;
    return object;
}
}   // namespace f4m_140895680

// @f4 0x1408956a0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunSuppressiveFire>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunSuppressiveFire>
namespace f4m_1408956b0 {
extern char DAT_142d0d8e8;

struct VtableObject {
    void* vtable;
};

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObjectBase_ctor_9(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &DAT_142d0d8e8;
    return object;
}
}   // namespace f4m_1408956b0

// @f4 0x1408956d0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunSuppressiveFireCharge>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunSuppressiveFireCharge>
namespace f4m_1408956e0 {
extern char DAT_142d0dbe8;

struct VtableObject {
    void* vtable;
};

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObjectBase_ctor_10(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &DAT_142d0dbe8;
    return object;
}
}   // namespace f4m_1408956e0

// @f4 0x140895700
// CombatBehaviorTreeValueNodeT<unsigned int,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGun,enum CombatBehaviorContextGun::ATTACK_TYPE (__cdecl CombatBehaviorContextGun::*)(vo   combatbehaviortreenode.h:281
namespace f4m_140895710 {
// CombatBehaviorTreeValueNodeT<I, CombatBehaviorExpression<...>>: a behavior tree node that evaluates a bound
// member-function expression.  src: RTTI
struct CombatBehaviorExpressionMemberFunc8 {
    void* function;
};
struct CombatBehaviorTreeValueNodeT_140895710 {
    const void* const* vtable;
    uint8_t node[0x20];
    void* value;
    CombatBehaviorExpressionMemberFunc8 expression;
};

// vtable of this CombatBehaviorTreeValueNodeT instantiation (src: RTTI)
extern const void* const DAT_142d0de28[];
// CombatBehaviorTreeNode base constructor
void CombatBehaviorTreeNode_ctor(void* node);

// src: RTTI: constructor of
// ??_7?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextGun@@P81@EBA?AW4ATTACK_TYPE@1@XZ@@@@@@6B@
CombatBehaviorTreeValueNodeT_140895710* ConstructCombatBehaviorTreeValueNodeT_140895710(CombatBehaviorTreeValueNodeT_140895710* object, const CombatBehaviorExpressionMemberFunc8& expression, void* value)
{
    CombatBehaviorTreeNode_ctor(object);
    object->value = value;
    object->vtable = DAT_142d0de28;
    object->expression = expression;
    return object;
}
}   // namespace f4m_140895710

// @f4 0x140895750
// CombatDelegate<void __cdecl(CombatAnimationEvent &)>::CombatDelegate<void __cdecl(CombatAnimationEvent &)>   combatdelegate.h:87
namespace f4m_140895760 {
extern "C" {
    void CombatPtr_ctor(void* param1);
}

struct TargetObject {
    uint64_t unk_field_0;
    uint64_t unk_field_1;
    void* unk_field_2;
};

TargetObject* CombatDelegate_ctor(TargetObject* self, void* unk_arg1, void* unk_arg2, void* unk_arg3) {
    void* arg_r9 = unk_arg3;
    
    CombatPtr_ctor(self);
    
    self->unk_field_2 = arg_r9;
    
    return self;
}
}   // namespace f4m_140895760

// @f4 0x1408957d0
// CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGun,CombatBehaviorContextBase> >::CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGun,Comb   combatblackboard.inl:580
namespace f4m_1408957e0 {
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

// src: reasoned name. An object whose data block at +0x40 is described by a layout.
struct LayoutData40 {
    char unk00[0x40];
    char block[1];  // 40
};

DataLayout* BSTSingletonImplicit_QInstance();  // the layout of the block

// src: reasoned name (one instance of a template). Clears the block and lets every field of the layout construct
// its part; returns the object.
LayoutData40* CombatStaticBlackboard_ctor(LayoutData40* object)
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
}   // namespace f4m_1408957e0

// @f4 0x140895850
// CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGun,CombatBehaviorContextBase> >::CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatB
namespace f4m_140895860 {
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
}   // namespace f4m_140895860

// @f4 0x140895900
// CombatBehaviorGunReload::CombatBehaviorGunReload
namespace f4m_140895910 {
void CombatBehaviorEventSink_ctor(char* part);  // sets up the part

// src: reasoned name (a constructor, written out). Sets up the part at +1 and returns the object.
char* CombatBehaviorGunReload_ctor(char* object)
{
    CombatBehaviorEventSink_ctor(object + 1);
    return object;
}
}   // namespace f4m_140895910

// @f4 0x140895920
// CombatBehaviorGunReloadBehindCover::CombatBehaviorGunReloadBehindCover   combatbehaviorrangedgun.h:183
namespace f4m_140895930 {
extern "C" {
    void CombatBehaviorEventSink_ctor(char* base);
    extern float NiPoint3_ZERO;
    extern float DAT_145c08da4;
    extern float DAT_145c08da8;
}

struct Obj {
    char unk00;
    char unk01;
    __int64 unk08;
    float f10;
    float f14;
    float f18;
};

// CombatBehaviorGunReloadBehindCover_ctor: constructs an object with a tagged virtual-base pointer.
Obj* CombatBehaviorGunReloadBehindCover_ctor(Obj* self)
{
    CombatBehaviorEventSink_ctor(reinterpret_cast<char*>(self) + 1);
    self->unk08 = 0;
    self->f10 = NiPoint3_ZERO;
    self->f14 = DAT_145c08da4;
    self->f18 = DAT_145c08da8;
    return self;
}
}   // namespace f4m_140895930

// @f4 0x1408959e0
// CombatBehaviorTreeGun::CombatBehaviorTreeGun   combatbehaviorrangedgun.cpp:74
namespace f4m_1408959f0 {
// The behavior tree object constructed here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeGun {
    const void* const* vtable;
};

// vtable of CombatBehaviorTreeGun (src: RTTI)
extern const void* const DAT_142d0d488[];
// tree name "Gun"
extern const char DAT_142c53014[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);

// src: RTTI + STRING "Gun": constructor of CombatBehaviorTreeGun
CombatBehaviorTreeGun* ConstructCombatBehaviorTreeGun(CombatBehaviorTreeGun* tree)
{
    CombatBehaviorTree_ctor(tree, DAT_142c53014);
    tree->vtable = DAT_142d0d488;
    return tree;
}
}   // namespace f4m_1408959f0

// @f4 0x140895ad0
// CombatBehaviorContext<CombatBehaviorContextGun>::~CombatBehaviorContext<CombatBehaviorContextGun>
namespace f4m_140895ae0 {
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
}   // namespace f4m_140895ae0

// @f4 0x140895b30
// CombatBehaviorEventSink<CombatBehaviorGunReload,CombatAnimationEvent>::~CombatBehaviorEventSink<CombatBehaviorGunReload,CombatAnimationEvent>   combatbehaviorflowcontrol.inl:349
namespace f4m_140895b40 {
// The thread-local pointer at offset 0x8f0 holds the per-thread context used here.
extern __declspec(thread) void* CombatBehaviorController_pCurrentThread;
extern uint32_t CombatEventT_uiEventID;

uint64_t CombatPtr_ctor(void* out, void* context, uint64_t index);
uint64_t CombatEventSource_Unregister(void* object, uint32_t mode, uint64_t value);

struct LocalResult {
    uint64_t first;
    uint64_t second;
};

void CombatBehaviorEventSink_dtor(uint64_t count) {
    void* context = CombatBehaviorController_pCurrentThread;
    uint64_t index = count ? count - 1 : 0;
    void* holder = *reinterpret_cast<void**>(reinterpret_cast<char*>(context) + 0x158);
    void* object = *reinterpret_cast<void**>(reinterpret_cast<char*>(holder) + 0x68);
    LocalResult local;
    uint64_t value = CombatPtr_ctor(&local, context, index);
    CombatEventSource_Unregister(object, CombatEventT_uiEventID, value);
}
}   // namespace f4m_140895b40

// @f4 0x140895b90
// CombatBehaviorStaticBlackboard<CombatBehaviorContextGun,CombatBehaviorContextBase>::~CombatBehaviorStaticBlackboard<CombatBehaviorContextGun,CombatBehaviorContextBase>
namespace f4m_140895ba0 {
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
}   // namespace f4m_140895ba0

// @f4 0x140895db0
// CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGun,CombatBehaviorContextBase> >::~CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGun,Com   combatblackboard.inl:601
namespace f4m_140895dc0 {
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

void CombatStaticBlackboard_dtor(void* object) {
    PointerArray* children = BSTSingletonImplicit_QInstance(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace f4m_140895dc0

// @f4 0x140895e10
// CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGun,CombatBehaviorContextBase> >::~CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<Combat
namespace f4m_140895e20 {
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
}   // namespace f4m_140895e20

// @f4 0x140895e70
// CombatBehaviorContextGun::~CombatBehaviorContextGun
namespace f4m_140895e80 {
// addr: 0x140895e80
// src: PC_PDB_2019 0x140895e80
// src: public symbol name, PC_PDB_2019 0x140895e80
class NiRefObject_140895e80
{
public:
    virtual ~NiRefObject_140895e80();
    virtual void DeleteThis();
    long m_uiRefCount;
    void DecRefCount()
    {
        long n = _InterlockedDecrement(&m_uiRefCount);
        if (n == 0)
            DeleteThis();
    }
};

class CombatObject_140895e80
{
public:
    virtual ~CombatObject_140895e80();
    volatile long iRefCount;
};

struct BlackboardMember_140895e80
{
    struct VTable_140895e80
    {
        void* slots[4];
        void (*Destroy)(BlackboardMember_140895e80* self, void* apData); // +0x20
    };
    VTable_140895e80* vtbl;
    char pad08[8];
    unsigned int uiOffset; // +0x10
};

struct SingletonArray_140895e80
{
    BlackboardMember_140895e80** pData;
    unsigned int uiCapacity;
    unsigned int pad0c;
    unsigned int uiSize;
};

struct SingletonArray_140898ec0;
SingletonArray_140898ec0* GetSingletonArray_140898ec0() throw();

class CombatBehaviorContextGun_140895e80
{
public:
    void CombatBehaviorContextGun_dtor() throw();
    char pad00[0x10];
    NiRefObject_140895e80* spA;
    NiRefObject_140895e80* spB;
    char pad20[0x10];
    CombatObject_140895e80* spC;
    char pad38[8];
};

void CombatBehaviorContextGun_140895e80::CombatBehaviorContextGun_dtor() throw()
{
    CombatObject_140895e80* c = spC;
    if (c && _InterlockedDecrement(&c->iRefCount) == 0)
        delete c;
    NiRefObject_140895e80* b = spB;
    if (b)
        b->DecRefCount();
    NiRefObject_140895e80* a = spA;
    if (a)
        a->DecRefCount();
    SingletonArray_140895e80* pArray = reinterpret_cast<SingletonArray_140895e80*>(GetSingletonArray_140898ec0());
    if (pArray->uiSize)
    {
        for (unsigned int i = 0; i < pArray->uiSize; ++i)
        {
            BlackboardMember_140895e80* pMember = pArray->pData[i];
            pMember->vtbl->Destroy(pMember, (char*)this + pMember->uiOffset);
        }
    }
}
}   // namespace f4m_140895e80

// @f4 0x140895f10
// CombatBehaviorGunReload::~CombatBehaviorGunReload
namespace f4m_140895f20 {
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
struct EventObjectHeldPart {
    char unk;

    EventObjectHeldPart* Part()
    {
        return this;
    }
};

// src: reasoned name. The object the event is about, reached from the part the caller holds.
struct HeldEventObject1 : public EventObjectFront1, public EventObjectHeldPart {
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
void CombatBehaviorGunReload_dtor(HeldEventObject1* whole)
{
    EventObjectHeldPart* part = whole->Part();
    ThreadState* state = CombatBehaviorController_pCurrentThread;
    HeldEventObject1* object = static_cast<HeldEventObject1*>(part);
    EventHandler* handler = reinterpret_cast<ThreadStateView158*>(state)->owner->handler;
    EventObjectHandle handle;
    CombatEventSource_Unregister(handler, CombatEventT_uiEventID, CombatPtr_ctor(&handle, state, object));
}
}   // namespace f4m_140895f20

// @f4 0x140895f70
// CombatBehaviorGunReloadBehindCover::~CombatBehaviorGunReloadBehindCover
namespace f4m_140895f80 {
extern "C" unsigned tls_index;
extern "C" unsigned CombatEventT_uiEventID;

// src: PDB 1.10.155 (CombatPath refcounted object)
struct CombatPath;

struct CombatPathVTable
{
    char pad0[8];
    void (__fastcall* DeleteThis)(CombatPath* self);
};

struct CombatPath
{
    CombatPathVTable* vftable;
    volatile long m_uiRefCount;
    char pad10[0xF0];
};

// src: PDB 1.10.155 (CombatBehaviorGunReloadBehindCover)
struct CombatBehaviorGunReload
{
    char pad0;
};

struct CombatBehaviorGunReloadBehindCover : CombatBehaviorGunReload
{
    char pad1[7];
    CombatPath* spPath;
};

// src: PDB 1.10.155 (CombatBehaviorThread)
struct CombatBehaviorController
{
    char pad0[0x68];
    void* pCombatController;
};

struct CombatBehaviorThread
{
    char pad0[0x158];
    CombatBehaviorController* pController;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

extern "C" void* __fastcall CombatPtr_ctor(void* result, CombatBehaviorThread* thread, CombatBehaviorGunReload* node);
extern "C" void __fastcall CombatEventSource_Unregister(void* controller, unsigned eventID, void* combatPtr);

// CombatBehaviorGunReloadBehindCover::~CombatBehaviorGunReloadBehindCover  // src: PDB 1.10.155
void __fastcall CombatBehaviorGunReloadBehindCover_dtor(CombatBehaviorGunReloadBehindCover* thisptr)
{
    CombatPath* path = thisptr->spPath;
    if (path != nullptr && _InterlockedDecrement(&path->m_uiRefCount) == 0)
        path->vftable->DeleteThis(path);

    CombatBehaviorThread* thread = CombatBehaviorController_pCurrentThread;

    CombatBehaviorGunReload* afterBase = (CombatBehaviorGunReload*)thisptr + 1;
    CombatBehaviorGunReload* node;
    if (afterBase != nullptr)
        node = afterBase - 1;
    else
        node = nullptr;

    void* controller = thread->pController->pCombatController;

    struct CombatPtr
    {
        void* pObject;
        void* pOwner;
    } combatPtrStorage;
    void* combatPtr = CombatPtr_ctor(&combatPtrStorage, thread, node);

    CombatEventSource_Unregister(controller, CombatEventT_uiEventID, combatPtr);
}
}   // namespace f4m_140895f80

// @f4 0x140896130
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (__cdecl*)(float),CombatBehaviorExpression<CombatBehaviorFunc1<float (__cdecl*)(Actor *),CombatBehaviorTree::CombatB
namespace f4m_140896140 {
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
}   // namespace f4m_140896140

// @f4 0x140896190
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGun,bool (__cdecl CombatBehaviorContextGun::*)(void)const> > >::`scalar deleting destructor'
namespace f4m_1408961a0 {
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
}   // namespace f4m_1408961a0

// @f4 0x1408961f0
// CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextGun,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext,NiPointer<CombatInventoryItem> const & (__cdecl CombatBehavio
namespace f4m_140896200 {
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
}   // namespace f4m_140896200

// @f4 0x140896250
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextGun>::`scalar deleting destructor'
namespace f4m_140896260 {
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
}   // namespace f4m_140896260

// @f4 0x1408962b0
// CombatBehaviorTreeNodeObject<CombatBehaviorChildSelector<IndexChildSelector> >::`scalar deleting destructor'
namespace f4m_1408962c0 {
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
}   // namespace f4m_1408962c0

// @f4 0x140896310
// CombatBehaviorTreeNodeObject<CombatBehaviorLoopFallbackSelector<NextChildSelector> >::`scalar deleting destructor'
namespace f4m_140896320 {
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
}   // namespace f4m_140896320

// @f4 0x140896370
// CombatBehaviorTreeNodeObject<CombatBehaviorGunBurstFire>::`scalar deleting destructor'
namespace f4m_140896380 {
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
}   // namespace f4m_140896380

// @f4 0x1408963d0
// CombatBehaviorTreeNodeObject<CombatBehaviorGunFire>::`scalar deleting destructor'
namespace f4m_1408963e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject_scalar_deleting_destructor_4(void* apArg1, int apArg2)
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
}   // namespace f4m_1408963e0

// @f4 0x140896430
// CombatBehaviorTreeNodeObject<CombatBehaviorGunFireCharge>::`scalar deleting destructor'
namespace f4m_140896440 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject_scalar_deleting_destructor_5(void* apArg1, int apArg2)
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
}   // namespace f4m_140896440

// @f4 0x140896490
// CombatBehaviorTreeNodeObject<CombatBehaviorGunReload>::`scalar deleting destructor'
namespace f4m_1408964a0 {
struct MemoryManager;
class CombatBehaviorGunReload;
template <class Behavior> class CombatBehaviorTreeNodeObject;
typedef CombatBehaviorTreeNodeObject<CombatBehaviorGunReload> ReloadNode;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* object, bool aligned);
void CombatBehaviorTreeNode_dtor(ReloadNode* node);

ReloadNode* CombatBehaviorTreeNodeObject_scalar_deleting_destructor_6(ReloadNode* node, uint32_t deleteFlags)
{
    CombatBehaviorTreeNode_dtor(node);
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, node, false);
    }
    return node;
}
}   // namespace f4m_1408964a0

// @f4 0x1408964f0
// CombatBehaviorTreeNodeObject<CombatBehaviorGunReloadBehindCover>::`scalar deleting destructor'
namespace f4m_140896500 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject_scalar_deleting_destructor_7(void* apArg1, int apArg2)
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
}   // namespace f4m_140896500

// @f4 0x140896550
// CombatBehaviorTreeNodeObject<CombatBehaviorGunSuppressiveBurstFire>::`scalar deleting destructor'
namespace f4m_140896560 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject_scalar_deleting_destructor_8(void* apArg1, int apArg2)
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
}   // namespace f4m_140896560

// @f4 0x1408965b0
// CombatBehaviorTreeNodeObject<CombatBehaviorGunSuppressiveFire>::`scalar deleting destructor'
namespace f4m_1408965c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject_scalar_deleting_destructor_9(void* apArg1, int apArg2)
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
}   // namespace f4m_1408965c0

// @f4 0x140896610
// CombatBehaviorTreeNodeObject<CombatBehaviorGunSuppressiveFireCharge>::`scalar deleting destructor'
namespace f4m_140896620 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject_scalar_deleting_destructor_10(void* apArg1, int apArg2)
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
}   // namespace f4m_140896620

// @f4 0x140896670
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<IndexChildSelector> >::`scalar deleting destructor'
namespace f4m_140896680 {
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
}   // namespace f4m_140896680

// @f4 0x1408966d0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorLoopFallbackSelector<NextChildSelector> >::`scalar deleting destructor'
namespace f4m_1408966e0 {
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
}   // namespace f4m_1408966e0

// @f4 0x140896730
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunBurstFire>::`scalar deleting destructor'
namespace f4m_140896740 {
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
}   // namespace f4m_140896740

// @f4 0x140896790
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunFire>::`scalar deleting destructor'
namespace f4m_1408967a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObjectBase_scalar_deleting_destructor_4(void* apArg1, int apArg2)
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
}   // namespace f4m_1408967a0

// @f4 0x1408967f0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunFireCharge>::`scalar deleting destructor'
namespace f4m_140896800 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObjectBase_scalar_deleting_destructor_5(void* apArg1, int apArg2)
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
}   // namespace f4m_140896800

// @f4 0x140896850
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunReload>::`scalar deleting destructor'
namespace f4m_140896860 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObjectBase_scalar_deleting_destructor_6(void* apArg1, int apArg2)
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
}   // namespace f4m_140896860

// @f4 0x1408968b0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunReloadBehindCover>::`scalar deleting destructor'
namespace f4m_1408968c0 {
struct CombatBehaviorTreeNode;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNode* node);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

CombatBehaviorTreeNode* CombatBehaviorTreeNodeObjectBase_scalar_deleting_destructor_7(CombatBehaviorTreeNode* node, uint32_t flags)
{
    CombatBehaviorTreeNode_dtor(node);
    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, node, false);
    }
    return node;
}
}   // namespace f4m_1408968c0

// @f4 0x140896910
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunSuppressiveBurstFire>::`scalar deleting destructor'
namespace f4m_140896920 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObjectBase_scalar_deleting_destructor_8(void* apArg1, int apArg2)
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
}   // namespace f4m_140896920

// @f4 0x140896970
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunSuppressiveFire>::`scalar deleting destructor'
namespace f4m_140896980 {
struct MemoryManager;
struct SuppressiveFireNode;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);
void CombatBehaviorTreeNode_dtor(SuppressiveFireNode* node);

struct SuppressiveFireNode
{
    SuppressiveFireNode* CombatBehaviorTreeNodeObjectBase_scalar_deleting_destructor_9(uint32_t deletionFlags);
};

SuppressiveFireNode* SuppressiveFireNode::CombatBehaviorTreeNodeObjectBase_scalar_deleting_destructor_9(uint32_t deletionFlags)
{
    CombatBehaviorTreeNode_dtor(this);
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140896980

// @f4 0x1408969d0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunSuppressiveFireCharge>::`scalar deleting destructor'
namespace f4m_1408969e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObjectBase_scalar_deleting_destructor_10(void* apArg1, int apArg2)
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
}   // namespace f4m_1408969e0

// @f4 0x140896a30
// CombatBehaviorTreeValueNodeT<unsigned int,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGun,enum CombatBehaviorContextGun::ATTACK_TYPE (__cdecl CombatBehaviorContextGun::*)(vo
namespace f4m_140896a40 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeValueNodeT_scalar_deleting_destructor(void* apArg1, int apArg2)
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
}   // namespace f4m_140896a40

// @f4 0x140896a90
// CombatBehaviorContextGun::`scalar deleting destructor'
namespace f4m_140896aa0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorContextGun_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorContextGun_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    CombatBehaviorContextGun_dtor(apArg1, apArg2);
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
}   // namespace f4m_140896aa0

// @f4 0x140896af0
// CombatBehaviorGunReload::`scalar deleting destructor'
namespace f4m_140896b00 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern unsigned int CombatEventT_uiEventID;

class MemoryManager
{
public:
    friend class CombatBehaviorGunReload;
    void Deallocate(void* memory, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

class CombatBehaviorThread;
struct GunReloadListener;

class CombatPtr
{
public:
    void* thread;
    void* behavior;
};

class CombatEventSource
{
protected:
    friend struct GunReloadListener;
    void Unregister(unsigned int event, const CombatPtr& listener);
};

struct CombatEventState
{
    unsigned char state[0x68];
    CombatEventSource* source;
};

class CombatBehaviorThread
{
public:
    unsigned char threadState[0x158];
    CombatEventState* events;
};

struct GunReloadContext {};
struct GunReloadListener
{
    ~GunReloadListener();
};

class CombatBehaviorGunReload : public GunReloadContext, public GunReloadListener
{
public:
    void* CombatBehaviorGunReload_scalar_deleting_destructor(unsigned int flags);
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
const CombatPtr& CombatPtr_ctor(CombatPtr* listener, CombatBehaviorThread* thread, CombatBehaviorGunReload* behavior);

inline GunReloadListener::~GunReloadListener()
{
    CombatBehaviorThread* thread = CombatBehaviorController_pCurrentThread;
    CombatBehaviorGunReload* behavior = static_cast<CombatBehaviorGunReload*>(this);
    CombatEventSource* source = thread->events->source;
    CombatPtr listener;
    const CombatPtr& listenerPtr = CombatPtr_ctor(&listener, thread, behavior);
    source->Unregister(CombatEventT_uiEventID, listenerPtr);
}

// src: PC_PDB_2019 0x140896b00 (scalar deleting destructor)
void* CombatBehaviorGunReload::CombatBehaviorGunReload_scalar_deleting_destructor(unsigned int flags)
{
    this->~CombatBehaviorGunReload();
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager::UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_140896b00

// @f4 0x140896ba0
// CombatBehaviorGunReloadBehindCover::`scalar deleting destructor'
namespace f4m_140896bb0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorGunReloadBehindCover_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorGunReloadBehindCover_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    CombatBehaviorGunReloadBehindCover_dtor(apArg1, apArg2);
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
}   // namespace f4m_140896bb0

// @f4 0x140896c00
// CombatBehaviorContext<CombatBehaviorContextGun>::Abort   combatbehaviorcontext.inl:23
namespace f4m_140896c10 {
// Thread-local task state.  Stand-in: the shared headers do not define it yet.
struct ThreadState
{
    uint64_t unk000; uint64_t unk008; uint64_t unk010; uint64_t unk018;
    uint64_t unk020; uint64_t unk028; uint64_t unk030; uint64_t unk038;
    uint64_t unk040; uint64_t unk048; uint64_t unk050; uint64_t unk058;
    uint64_t unk060; uint64_t unk068; uint64_t unk070; uint64_t unk078;
    uint64_t unk080; uint64_t unk088; uint64_t unk090; uint64_t unk098;
    uint64_t unk0a0; uint64_t unk0a8; uint64_t unk0b0; uint64_t unk0b8;
    uint64_t unk0c0; uint64_t unk0c8; uint64_t unk0d0; uint64_t unk0d8;
    uint64_t unk0e0; uint64_t unk0e8; uint64_t unk0f0; uint64_t unk0f8;
    uint64_t unk100; uint64_t unk108; uint64_t unk110; uint64_t unk118;
    uint64_t unk120; uint64_t unk128; uint64_t unk130; uint64_t unk138;
    uint64_t unk140;
    uint32_t state;          // +0x148
    uint32_t unk14c;         // +0x14c
    uint32_t flags;          // +0x150
    uint32_t unk154; uint32_t unk158; uint32_t unk15c;  // +0x154..+0x15f
    ThreadState* dependent;  // +0x160
};

// Cancels the thread's queued task, then forwards the argument to the task routine.
extern __declspec(thread) ThreadState* CombatBehaviorController_pCurrentThread;
extern "C" void CombatBehaviorContext_Fail(void* arg);

void CombatBehaviorContext_Abort(void* arg)
{
    ThreadState* state = CombatBehaviorController_pCurrentThread;
    if (state->state == 2) {
        uint32_t flags = state->flags;
        bool active = (flags >> 3) & 1u;
        if (active) {
            ThreadState* dependent = state->dependent;
            if (!dependent || dependent->state != 2) {
                state->state = 0;
                flags &= ~8u;
                state->flags = flags;
            }
        }
    }
    CombatBehaviorContext_Fail(arg);
}
}   // namespace f4m_140896c10

// @f4 0x140896c70
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextGun>::Abort   combatbehaviortreenode.inl:287
namespace f4m_140896c80 {
struct Ptr {
    unsigned __int64 m_base;
    char m_pad_0x8[0x118];
    unsigned m_off;
};

extern "C" void CombatBehaviorContext_Abort(unsigned __int64, Ptr*);
void CombatBehaviorTreeCreateContextNode_Abort(int, Ptr* p) { CombatBehaviorContext_Abort(p->m_off + p->m_base, p); }
}   // namespace f4m_140896c80

// @f4 0x140896c80
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<IndexChildSelector> >::Abort   combatbehaviortreenode.inl:48
namespace f4m_140896c90 {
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
}   // namespace f4m_140896c90

// @f4 0x140896cb0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorLoopFallbackSelector<NextChildSelector> >::Abort   combatbehaviortreenode.inl:48
namespace f4m_140896cc0 {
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
}   // namespace f4m_140896cc0

// @f4 0x140896ce0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunBurstFire>::Abort   combatbehaviortreenode.inl:48
namespace f4m_140896cf0 {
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
}   // namespace f4m_140896cf0

// @f4 0x140896d10
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunFire>::Abort   combatbehaviortreenode.inl:48
namespace f4m_140896d20 {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void CombatBehaviorTreeNodeObjectBase_Abort_4()
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_140896d20

// @f4 0x140896d40
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunFireCharge>::Abort   combatbehaviortreenode.inl:48
namespace f4m_140896d50 {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void CombatBehaviorTreeNodeObjectBase_Abort_5()
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_140896d50

// @f4 0x140896d70
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunReload>::Abort   combatbehaviortreenode.inl:48
namespace f4m_140896d80 {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void CombatBehaviorTreeNodeObjectBase_Abort_6()
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_140896d80

// @f4 0x140896da0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunReloadBehindCover>::Abort   combatbehaviortreenode.inl:48
namespace f4m_140896db0 {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void CombatBehaviorTreeNodeObjectBase_Abort_7()
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_140896db0

// @f4 0x140896dd0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunSuppressiveBurstFire>::Abort   combatbehaviortreenode.inl:48
namespace f4m_140896de0 {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void CombatBehaviorTreeNodeObjectBase_Abort_8()
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_140896de0

// @f4 0x140896e00
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunSuppressiveFire>::Abort   combatbehaviortreenode.inl:48
namespace f4m_140896e10 {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void CombatBehaviorTreeNodeObjectBase_Abort_9()
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_140896e10

// @f4 0x140896e30
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunSuppressiveFireCharge>::Abort   combatbehaviortreenode.inl:48
namespace f4m_140896e40 {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void CombatBehaviorTreeNodeObjectBase_Abort_10()
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_140896e40

// @f4 0x140896e60
// CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGun,CombatBehaviorContextBase>::AllocateBuffer   combatblackboard.inl:697
namespace f4m_140896e70 {
struct Obj {
    char m_pad_0[0x40];
    char m_arr[1];
};

extern "C" void memset_f(void*, int, int);
void CombatBehaviorStaticBlackboardBase_AllocateBuffer(Obj* self, int a) { memset_f(self->m_arr, 0, a); }
}   // namespace f4m_140896e70

// @f4 0x140896e70
// AITimer::Clear   aitimer.h:45
namespace f4m_140896e80 {
// src: reasoned name. A pair of floats.
struct FloatPair {
    float first;   // 00
    float second;  // 04
};

// src: reasoned name. Sets both floats to -FLT_MAX.
void AITimer_Clear(FloatPair* pair)
{
    pair->first = -FLT_MAX;
    pair->second = -FLT_MAX;
}
}   // namespace f4m_140896e80

// @f4 0x140896e80
// CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGun,CombatBehaviorContextBase>::DeallocateBuffer   combatblackboard.inl:706
namespace f4m_140896e90 {
// Does nothing (an empty override or callback).
void CombatBehaviorStaticBlackboardBase_DeallocateBuffer()
{
}
}   // namespace f4m_140896e90

// @f4 0x140896e90
// CombatAimController::Disable   combataimcontroller.h:80
namespace f4m_140896ea0 {
struct Record_140896ea0
{
    unsigned __int64 field00, field08, field10, field18, field20, field28;
    unsigned int field30;
    unsigned int flags;
};
extern void CombatAimController_ClearAim(Record_140896ea0* record);

// src: reasoned - sets flag bit one before clearing flag bit zero through its helper.
void SetSecondFlagAndClearFirst(Record_140896ea0* record)
{
    record->flags |= 2;
    CombatAimController_ClearAim(record);
}
}   // namespace f4m_140896ea0

// @f4 0x140896ea0
// CombatAimController::Enable   combataimcontroller.h:79
namespace f4m_140896eb0 {
// stand-in: only the flag word at 0x34 is known; the fields before it are placeholders at their offsets
class UnknownFlagsOwner34 {
public:
    void CombatAimController_Enable();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t unk30;
    uint32_t flags34;
};

// clears bit 1 of the flag word at 0x34 (its neighbour at 0x140896ea0 sets it)
void UnknownFlagsOwner34::CombatAimController_Enable()
{
    flags34 &= ~2u;
}
}   // namespace f4m_140896eb0

// @f4 0x140896eb0
// CombatBehaviorChildSelector<IndexChildSelector>::Enter   combatbehaviorflowcontrol.inl:29
namespace f4m_140896ec0 {
// Per-thread context whose name table lives at +0x138.
struct ThreadContext140896ec0 {
    uint8_t unknown000[0x138];
    void* nameTable;
};

extern __declspec(thread) ThreadContext140896ec0* CombatBehaviorController_pCurrentThread; // current thread's context

int IndexChildSelector_SelectChild(const char* name, void* table, int length);
void CombatBehaviorThread_Descend(ThreadContext140896ec0* context, int index);
void CombatBehaviorThread_SetFailed(ThreadContext140896ec0* context, bool flag);
void CombatBehaviorThread_Ascend(ThreadContext140896ec0* context);

// Looks up the name (skipping its one-character prefix) in the current context's table and selects it; an unknown
// name falls back to the default entry.
void CombatBehaviorChildSelector_Enter(const char* prefixedName)
{
    void* table = CombatBehaviorController_pCurrentThread->nameTable;
    int index = IndexChildSelector_SelectChild(prefixedName + 1, table, -1);
    if (index != -1) {
        CombatBehaviorThread_Descend(CombatBehaviorController_pCurrentThread, index);
        return;
    }
    CombatBehaviorThread_SetFailed(CombatBehaviorController_pCurrentThread, true);
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_140896ec0

// @f4 0x140896f20
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (__cdecl*)(float),CombatBehaviorExpression<CombatBehaviorFunc1<float (__cdecl*)(Actor *),CombatBehaviorTree::CombatB   combatbehaviortreenode.inl:214
namespace f4m_140896f30 {
typedef uint64_t (*Callback0R)(void);
typedef void (*Callback1V)(uint64_t);
extern void CombatBehaviorThread_Ascend(uint64_t);
extern void CombatBehaviorThread_Descend(uint64_t, uint64_t);
extern uint64_t CombatBehaviorTree_CombatBehaviorAttacker_op_convert(uint64_t);

void CombatBehaviorTreeConditionalNode_Enter(int64_t argument1,int64_t argument2)
{
  uint64_t value1;
  char value2;

  value1 = CombatBehaviorTree_CombatBehaviorAttacker_op_convert((uint64_t)(argument1 + 0x38));
  ((Callback1V)(*(uint64_t *)(argument1 + 0x30)))((uint64_t)(value1));
  value2 = (char)(((Callback0R)(*(uint64_t *)(argument1 + 0x28)))());
  if (value2 != '\0') {
    CombatBehaviorThread_Descend((uint64_t)(argument2), (uint64_t)(0));
    return;
  }
  if (*(char *)(argument1 + 0x40) != '\0') {
    *(uint32_t *)(argument2 + 0x148) = 1;
  }
  CombatBehaviorThread_Ascend((uint64_t)(argument2));
  return;
}
}   // namespace f4m_140896f30

// @f4 0x140896f80
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGun,bool (__cdecl CombatBehaviorContextGun::*)(void)const> > >::Enter   combatbehaviortreenode.inl:214
namespace f4m_140896f90 {
typedef uint64_t code_t(...);


extern __declspec(thread) uint8_t CombatBehaviorController_pCurrentThread;
void CombatBehaviorThread_Ascend(int64_t a1);
void CombatBehaviorThread_Descend(int64_t a1,uint32_t a2);

void CombatBehaviorTreeConditionalNode_Enter_2(int64_t a1,int64_t a2)
{
  int64_t l1;
  int64_t *pl2;
  char c3;
  int64_t *pl4;
  
  l1 = *(int64_t *) ((int64_t)&CombatBehaviorController_pCurrentThread);
  pl2 = *(int64_t **)(l1 + 0x128);
  pl4 = pl2 + 3;
  if ((*(uint32_t *)(pl2 + 2) & 0x80000000) == 0) {
    pl4 = (int64_t *)(*(int64_t **)(l1 + 0x128))[3];
  }
  c3 = (char)((**(code_t **)(a1 + 0x28)) ((uint64_t)*(uint32_t *)(pl4 + (uint64_t)*(uint32_t *)(l1 + 0x130) * 2 + 1) + *(*(int64_t **)(l1 + 0x128))));
  if (c3 != '\0') {
    CombatBehaviorThread_Descend(a2,0);
    return;
  }
  if (*(char *)(a1 + 0x30) != '\0') {
    *(uint32_t *)(a2 + 0x148) = 1;
  }
  CombatBehaviorThread_Ascend(a2);
  return;
}
}   // namespace f4m_140896f90

// @f4 0x140897020
// CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextGun,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext,NiPointer<CombatInventoryItem> const & (__cdecl CombatBehavio   combatbehaviortreenode.inl:379
namespace f4m_140897030 {
struct CombatBehaviorThread;

struct CombatBehaviorStack                     // src: PDB 1.10.155
{
    uint8_t* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;

    struct ObjectPtr                            // src: PDB 1.10.155
    {
        const CombatBehaviorStack* pStack;
        uint32_t uiPosition;
    };
};

struct CombatBehaviorObjectPtr                 // src: PDB 1.10.155
{
    CombatBehaviorThread* pThread;
    uint32_t uiStackIndex;
};

struct CombatBehaviorStackFrameArray            // src: PDB 1.10.155
{
    uint8_t data[0x108];
    uint32_t uiSize;
    uint32_t pad;
};

struct CombatBehaviorThread                    // src: PDB 1.10.155
{
    CombatBehaviorStack Stack;                     // 0x000
    CombatBehaviorStackFrameArray StackFrameArray; // 0x010
    uint32_t uiStackPosition;                      // 0x120
    uint32_t uiReserved;                           // 0x124
    CombatBehaviorObjectPtr ContextPtr;            // 0x128
    uint8_t pad138[0x10];                          // 0x138
    uint32_t eStatus;                              // 0x148
};

struct ContextNode {
    uint8_t pad00[0x28];
    uint8_t Data1;
};

extern "C" void CombatBehaviorStack_Allocate_3(CombatBehaviorStack* stack, CombatBehaviorStack::ObjectPtr* out, const void* expr);
extern "C" void CombatBehaviorStack_CheckBuffer(CombatBehaviorStack* stack, uint32_t size);
extern "C" void CombatBehaviorContextGun_Update(uint64_t value);
extern "C" void CombatBehaviorThread_Descend(CombatBehaviorThread* thread, int childIndex);

void CombatBehaviorTreeCreateContextNode1_Enter(ContextNode* node, CombatBehaviorThread* apThread)
{
    CombatBehaviorStack::ObjectPtr pcontextPtr;
    CombatBehaviorStack_Allocate_3(&apThread->Stack, &pcontextPtr, &node->Data1);

    uint32_t newSize = apThread->Stack.uiSize + 16;
    CombatBehaviorStack_CheckBuffer(&apThread->Stack, newSize);

    uint32_t oldSize = apThread->Stack.uiSize;
    apThread->Stack.uiSize = newSize;
    std::atomic_signal_fence(std::memory_order_seq_cst);

    CombatBehaviorObjectPtr* dest = reinterpret_cast<CombatBehaviorObjectPtr*>(apThread->Stack.pBuffer + oldSize);
    std::atomic_signal_fence(std::memory_order_seq_cst);
    dest->pThread = apThread->ContextPtr.pThread;
    *reinterpret_cast<uint64_t*>(&dest->uiStackIndex) = *reinterpret_cast<const uint64_t*>(&apThread->ContextPtr.uiStackIndex);

    uint32_t frameIndex = apThread->StackFrameArray.uiSize - 1;
    CombatBehaviorObjectPtr newContext;
    newContext.pThread = apThread;
    newContext.uiStackIndex = frameIndex;
    apThread->ContextPtr = newContext;

    CombatBehaviorContextGun_Update(pcontextPtr.pStack
        ? static_cast<uint64_t>(pcontextPtr.uiPosition) + *reinterpret_cast<const uint64_t*>(pcontextPtr.pStack)
        : 0);

    if (apThread->eStatus != 1)
        CombatBehaviorThread_Descend(apThread, 0);
}
}   // namespace f4m_140897030

// @f4 0x1408971e0
// CombatBehaviorTreeNodeObject<CombatBehaviorChildSelector<IndexChildSelector> >::Enter   combatbehaviortreenode.inl:95
namespace f4m_1408971f0 {
// src: PDB 1.10.155
struct CombatBehaviorStack
{
    unsigned char* pBuffer;     // 0x00
    unsigned int uiBufferSize;  // 0x08
    unsigned int uiSize;        // 0x0c
};

// src: PDB 1.10.155
struct CombatBehaviorThread
{
    CombatBehaviorStack Stack;          // 0x000
    char pad010[0x110];                 // 0x010 - stack frame array
    unsigned int uiStackPosition;       // 0x120
    char pad124[0x14];                  // 0x124
    void* pCurrentNode;                 // 0x138
};

// The current combat behavior thread.  // src: PDB 1.10.155
extern __declspec(thread) struct CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// CheckBuffer (src: PDB 1.10.155)
extern "C" void __fastcall CombatBehaviorStack_CheckBuffer(CombatBehaviorStack* stack, unsigned int newSize);

// IndexChildSelector::SelectChild (src: PDB 1.10.155)
extern "C" int __fastcall IndexChildSelector_SelectChild(void* selector, void* currentNode, unsigned int index);

// CombatBehaviorThread::SetFailed (src: PDB 1.10.155)
extern "C" void __fastcall CombatBehaviorThread_SetFailed(CombatBehaviorThread* thread, bool failed);

// CombatBehaviorThread::Ascend (src: PDB 1.10.155)
extern "C" void __fastcall CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// CombatBehaviorThread::Descend (src: PDB 1.10.155)
extern "C" void __fastcall CombatBehaviorThread_Descend(CombatBehaviorThread* thread, int childIndex);

// CombatBehaviorTreeNodeObject<CombatBehaviorChildSelector<IndexChildSelector> >::Enter
// src: PDB 1.10.155 - RTTI virtual slot 2
void __fastcall CombatBehaviorTreeNodeObject_Enter(void* /*this*/, CombatBehaviorThread* apThread)
{
    unsigned int newSize = apThread->Stack.uiSize + 4;
    CombatBehaviorStack_CheckBuffer(&apThread->Stack, newSize);
    apThread->Stack.uiSize = newSize;

    const unsigned int& stackPosition = apThread->uiStackPosition;
    unsigned __int64 stackAddress = (unsigned __int64)apThread->Stack.pBuffer + stackPosition;
    CombatBehaviorThread* nodeThread = CombatBehaviorController_pCurrentThread;
    void* currentNode = nodeThread->pCurrentNode;
    unsigned int childIndex = IndexChildSelector_SelectChild((void*)(stackAddress + 1), currentNode, 0xFFFFFFFFu);

    if (childIndex != -1)
    {
        CombatBehaviorThread_Descend(CombatBehaviorController_pCurrentThread, childIndex);
    }
    else
    {
        CombatBehaviorThread_SetFailed(CombatBehaviorController_pCurrentThread, true);
        CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
    }
}
}   // namespace f4m_1408971f0

// @f4 0x140897270
// CombatBehaviorTreeNodeObject<CombatBehaviorLoopFallbackSelector<NextChildSelector> >::Enter   combatbehaviortreenode.inl:95
namespace f4m_140897280 {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorFallbackSelector_Enter(void* self);

struct BSSimpleList_140897280 {
    void* data;
    uint32_t unk08;
    uint32_t size;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

extern "C" void CombatBehaviorTreeNodeObject_Enter_2(void* self, BSSimpleList_140897280* list)
{
    uint32_t newSize = list->size + 8;
    CombatBehaviorStack_CheckBuffer(list, newSize);
    uint32_t oldSize = list->size;
    list->size = newSize;
    uint8_t* p = static_cast<uint8_t*>(list->data) + oldSize;
    if (p != nullptr) {
        *reinterpret_cast<uint32_t*>(p + 4) = 0xFFFFFFFF;
    }
    uint8_t* q = static_cast<uint8_t*>(list->data) + list->unk120;
    CombatBehaviorFallbackSelector_Enter(q);
}
}   // namespace f4m_140897280

// @f4 0x1408972c0
// CombatBehaviorTreeNodeObject<CombatBehaviorGunBurstFire>::Enter   combatbehaviortreenode.inl:95
namespace f4m_1408972d0 {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorGunBurstFire_Enter(void* self);

struct FUN_1408972d0_Struct
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10[0x22];
    uint32_t unk120;
};

extern "C" void CombatBehaviorTreeNodeObject_Enter_3(FUN_1408972d0_Struct* self, FUN_1408972d0_Struct* param_rdx)
{
    uint32_t newSize = param_rdx->unk0c + 0x18;
    CombatBehaviorStack_CheckBuffer(param_rdx, newSize);
    uint32_t oldSize = param_rdx->unk0c;
    param_rdx->unk0c = newSize;
    uint32_t* p = reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(param_rdx->unk00) + oldSize);
    if (p != nullptr)
    {
        p[0] = 0xff7fffff;
        p[1] = 0xff7fffff;
        p[2] = 0xff7fffff;
        p[3] = 0xff7fffff;
        p[4] = 0xff7fffff;
        p[5] = 0xff7fffff;
    }
    uint32_t offset = param_rdx->unk120;
    void* target = reinterpret_cast<void*>(reinterpret_cast<uint8_t*>(param_rdx->unk00) + offset);
    CombatBehaviorGunBurstFire_Enter(target);
}
}   // namespace f4m_1408972d0

// @f4 0x140897330
// CombatBehaviorTreeNodeObject<CombatBehaviorGunFire>::Enter   combatbehaviortreenode.inl:95
namespace f4m_140897340 {
// Byte stack that combat behavior nodes keep their state on.
struct BehaviorStack
{
    char* data;
    uint32_t capacity;       // 0x08
    uint32_t size;           // 0x0c
    uint8_t pad10[0x110];
    uint32_t contextOffset;  // 0x120
};

void CombatBehaviorStack_CheckBuffer(BehaviorStack* stack, uint32_t size);

void CombatBehaviorGunFire_Enter(char* context);

// Per-node state of the gun-fire behavior: two timestamps, unset by default.
struct GunFireState
{
    float lastFireTime;
    float nextFireTime;

    GunFireState() : lastFireTime(-FLT_MAX), nextFireTime(-FLT_MAX) {}
};

// Behavior tree node for gun fire.
struct GunFireNode
{
    void CombatBehaviorTreeNodeObject_Enter_4(BehaviorStack* stack);
};

// Enter: pushes a fresh gun-fire state onto the stack, then starts the behavior on the current context.
void GunFireNode::CombatBehaviorTreeNodeObject_Enter_4(BehaviorStack* stack)
{
    uint32_t newSize = stack->size + sizeof(GunFireState);
    CombatBehaviorStack_CheckBuffer(stack, newSize);
    uint32_t offset = stack->size;
    stack->size = newSize;
    new (stack->data + offset) GunFireState;
    CombatBehaviorGunFire_Enter(stack->data + stack->contextOffset);
}
}   // namespace f4m_140897340

// @f4 0x140897380
// CombatBehaviorTreeNodeObject<CombatBehaviorGunFireCharge>::Enter   combatbehaviortreenode.inl:95
namespace f4m_140897390 {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorGunFireCharge_Enter(void* self);

struct Container_140897390 {
    uint8_t* data;
    uint32_t unk08;
    uint32_t size;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

extern "C" void CombatBehaviorTreeNodeObject_Enter_5(void* unused_rcx, Container_140897390* self)
{
    uint32_t newSize = self->size + 0x10;
    CombatBehaviorStack_CheckBuffer(self, newSize);
    uint32_t oldSize = self->size;
    self->size = newSize;
    uint8_t* p = self->data + oldSize;
    if (p != nullptr) {
        *reinterpret_cast<uint32_t*>(p) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 4) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 8) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 0xc) = 0xff7fffff;
    }
    uint32_t off = self->unk120;
    CombatBehaviorGunFireCharge_Enter(self->data + off);
}
}   // namespace f4m_140897390

// @f4 0x1408973e0
// CombatBehaviorTreeNodeObject<CombatBehaviorGunReload>::Enter   combatbehaviortreenode.inl:95
namespace f4m_1408973f0 {
typedef struct CombatBehaviorGunReload CombatBehaviorGunReload;

struct CombatBehaviorThread
{
    void *pBuffer;
    char pad_c[0x04];
    unsigned int uiSize;
    char pad_10[0x120 - 0x10];
    unsigned int uiStackPosition;
};

void CombatBehaviorStack_CheckBuffer(CombatBehaviorThread *apThread, unsigned int a2);
void CombatBehaviorEventSink_ctor(void *thisptr);
void CombatBehaviorGunReload_Enter(CombatBehaviorGunReload *thisptr);

void CombatBehaviorTreeNodeObject_CombatBehaviorGunReload__Enter(
    void *pThis, CombatBehaviorThread *apThread)  // src: PDB 1.10.155
{
    unsigned int v3 = apThread->uiSize + 4;
    CombatBehaviorStack_CheckBuffer(apThread, v3);
    unsigned int oldSize = apThread->uiSize;
    apThread->uiSize = v3;
    uint8_t *p = (uint8_t *)apThread->pBuffer + oldSize;
    if (p != nullptr)
        CombatBehaviorEventSink_ctor((void *)(p + 1));
    CombatBehaviorGunReload *pReload = (CombatBehaviorGunReload *)((uint8_t *)apThread->pBuffer + apThread->uiStackPosition);
    CombatBehaviorGunReload_Enter(pReload);
}
}   // namespace f4m_1408973f0

// @f4 0x140897430
// CombatBehaviorTreeNodeObject<CombatBehaviorGunReloadBehindCover>::Enter   combatbehaviortreenode.inl:95
namespace f4m_140897440 {
struct ReloadNode;
struct ReloadState;

struct ReloadFlags
{
    uint8_t animationState[7];
};

struct ReloadParameters
{
    uint8_t status;
    ReloadFlags flags;
    void* cover;
    float coverX;
    float coverY;
    float coverZ;
};

struct BehaviorBuffer
{
    uint8_t* buffer;
    uint32_t capacity;
    uint32_t used;
    uint8_t behaviorState[0x110];
    uint32_t reloadStateOffset;
};

extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
void CombatBehaviorStack_CheckBuffer(BehaviorBuffer* buffer, uint32_t capacity);
void CombatBehaviorEventSink_ctor(ReloadFlags* flags);
void CombatBehaviorGunReloadBehindCover_Enter(ReloadState* state);

void CombatBehaviorTreeNodeObject_Enter_6(ReloadNode*, BehaviorBuffer* context)
{
    const uint32_t required = context->used + sizeof(ReloadParameters);
    CombatBehaviorStack_CheckBuffer(context, required);
    const uint32_t offset = context->used;
    context->used = required;

    ReloadParameters* parameters = reinterpret_cast<ReloadParameters*>(context->buffer + offset);
    if (parameters)
    {
        CombatBehaviorEventSink_ctor(&parameters->flags);
        parameters->cover = 0;
        parameters->coverX = NiPoint3_ZERO;
        parameters->coverY = DAT_145c08da4;
        parameters->coverZ = DAT_145c08da8;
    }
    return CombatBehaviorGunReloadBehindCover_Enter(reinterpret_cast<ReloadState*>(context->buffer + context->reloadStateOffset));
}
}   // namespace f4m_140897440

// @f4 0x1408974b0
// CombatBehaviorTreeNodeObject<CombatBehaviorGunSuppressiveBurstFire>::Enter   combatbehaviortreenode.inl:95
namespace f4m_1408974c0 {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorGunSuppressiveBurstFire_Enter(void* self);

struct FUN_1408972d0_Struct
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10[0x22];
    uint32_t unk120;
};

extern "C" void CombatBehaviorTreeNodeObject_Enter_7(FUN_1408972d0_Struct* self, FUN_1408972d0_Struct* param_rdx)
{
    uint32_t newSize = param_rdx->unk0c + 0x18;
    CombatBehaviorStack_CheckBuffer(param_rdx, newSize);
    uint32_t oldSize = param_rdx->unk0c;
    param_rdx->unk0c = newSize;
    uint32_t* p = reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(param_rdx->unk00) + oldSize);
    if (p != nullptr)
    {
        p[0] = 0xff7fffff;
        p[1] = 0xff7fffff;
        p[2] = 0xff7fffff;
        p[3] = 0xff7fffff;
        p[4] = 0xff7fffff;
        p[5] = 0xff7fffff;
    }
    uint32_t offset = param_rdx->unk120;
    void* target = reinterpret_cast<void*>(reinterpret_cast<uint8_t*>(param_rdx->unk00) + offset);
    CombatBehaviorGunSuppressiveBurstFire_Enter(target);
}
}   // namespace f4m_1408974c0

// @f4 0x140897520
// CombatBehaviorTreeNodeObject<CombatBehaviorGunSuppressiveFire>::Enter   combatbehaviortreenode.inl:95
namespace f4m_140897530 {
void CombatBehaviorStack_CheckBuffer(void* object, int value);
void CombatBehaviorGunSuppressiveFire_Enter(void* pointer);

struct Element
{
    uint32_t unknown000;
    uint32_t unknown004;
};

struct Object
{
    uint8_t* base;
    uint8_t unknown008[4];
    uint32_t unknown00c;
    uint8_t unknown010[0x110];
    uint32_t unknown120;
};

void CombatBehaviorTreeNodeObject_Enter_8(void* context, Object* object)
{
    uint32_t nextOffset = object->unknown00c + 8;
    CombatBehaviorStack_CheckBuffer(object, nextOffset);
    uint32_t currentOffset = object->unknown00c;
    object->unknown00c = nextOffset;
    Element* element = (Element*)(object->base + currentOffset);
    if (element != nullptr)
    {
        element->unknown000 = 0xff7fffff;
        element->unknown004 = 0xff7fffff;
    }
    CombatBehaviorGunSuppressiveFire_Enter(object->base + object->unknown120);
}
}   // namespace f4m_140897530

// @f4 0x140897570
// CombatBehaviorTreeNodeObject<CombatBehaviorGunSuppressiveFireCharge>::Enter   combatbehaviortreenode.inl:95
namespace f4m_140897580 {
struct Vec4Min_140897580
{
    Vec4Min_140897580() throw() : x(-3.402823466e+38f), y(-3.402823466e+38f), z(-3.402823466e+38f), w(-3.402823466e+38f) {}
    float x, y, z, w;
};

struct BehaviorStack_140897580
{
    char* data;                     // 0x000
    uint32_t pad08;
    uint32_t top;                   // 0x00C
    char pad010[0x120 - 0x10];
    uint32_t frame;                 // 0x120
};

void CombatBehaviorStack_CheckBuffer(BehaviorStack_140897580* stack, uint32_t size);
void CombatBehaviorGunSuppressiveFireCharge_Enter(void* frame);

void CombatBehaviorTreeNodeObject_Enter_9(void* node, BehaviorStack_140897580* stack)
{
    uint32_t top = stack->top + sizeof(Vec4Min_140897580);
    CombatBehaviorStack_CheckBuffer(stack, top);
    uint32_t offset = stack->top;
    stack->top = top;
    new (stack->data + offset) Vec4Min_140897580;
    CombatBehaviorGunSuppressiveFireCharge_Enter(stack->data + stack->frame);
}
}   // namespace f4m_140897580

// @f4 0x1408975d0
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextGun>::EnterContext   combatbehaviortreenode.inl:332
namespace f4m_1408975e0 {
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

// The context CombatBehaviorContextGun behaviors run in.  src: RTTI
class CombatBehaviorContextGun {
public:
    // Nothing to do here for this context.  src: reasoned
    void Enter() {}
    // CombatBehaviorContextGun::Update(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorContextGun_Update();
    void Update() { CombatBehaviorContextGun_Update(); }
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
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextGun>::EnterContext(CombatBehaviorThread* thread, CombatBehaviorStack::ObjectPtr object)
{
    thread->stack.Push(thread->context);
    CombatBehaviorStack::ObjectPtr newContext = { &thread->stack, thread->lastObjectOffset - 1 };
    thread->context = newContext;
    void* node = thread->activeNode;
    CombatBehaviorContextGun* context = object.Get<CombatBehaviorContextGun>();
    context->Enter();
    if (node == thread->activeNode) {
        context->Update();
        if (thread->state != 1) {
            thread->CombatBehaviorThread_Descend(0);
        }
    }
}
}   // namespace f4m_1408975e0

// @f4 0x140897670
// CombatBehaviorEventSink<CombatBehaviorGunReload,CombatAnimationEvent>::EvalBehaviorFunction   combatbehaviorflowcontrol.inl:329
namespace f4m_140897680 {
// src: reasoned name. A guard taken on the object's first word for the duration of a call (constructed by
// 0x1409b3c40, released by 0x1409b3c70).
struct ObjectCallGuard {
    void* unk00;
};

void AutoSetCurrentCombatBehaviorThread_ctor(ObjectCallGuard* guard, void* target);  // takes the guard
void AutoSetCurrentCombatBehaviorThread_dtor(ObjectCallGuard* guard);                // releases the guard
void* CombatPtr_GetObjectA(void* owner);                          // the object to call
void CombatBehaviorGunReload_ProcessEvent(void* object, void* argument);                // the call made under the guard

// src: reasoned name. An owner whose first word is guarded during the call.
struct GuardedCallOwner {
    void* target;  // 00
};

// src: reasoned name (one instance of a guarded-call template). Takes the guard on the owner's target, makes the
// call on the owner's object with the argument, then releases the guard.
void CombatBehaviorEventSink_EvalBehaviorFunction(GuardedCallOwner* owner, void* argument)
{
    ObjectCallGuard guard;
    AutoSetCurrentCombatBehaviorThread_ctor(&guard, owner->target);
    CombatBehaviorGunReload_ProcessEvent(CombatPtr_GetObjectA(owner), argument);
    AutoSetCurrentCombatBehaviorThread_dtor(&guard);
}
}   // namespace f4m_140897680

// @f4 0x1408976c0
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextGun>::Exit   combatbehaviortreenode.inl:297
namespace f4m_1408976d0 {
class CombatBehaviorContextBase;
class CombatBehaviorTreeNode;
template <class T, class Base> class CombatBehaviorStaticBlackboardBase;

class CombatBehaviorContextGun
{
public:
    void Exit();
    ~CombatBehaviorContextGun();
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

template <class A, class B>
struct BSTTuple
{
    A first;
    B second;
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
        uint32_t size = ((BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<T, CombatBehaviorContextBase> > >::QInstance().uiSize + 3) & ~3u) + 0x40;
        ((T*)(pBuffer + (uiSize - size)))->~T();
        uiSize -= (size + 3) & ~3u;
    }

    unsigned char* pBuffer;     // 0x00
    uint32_t uiBufferSize;      // 0x08
    uint32_t uiSize;            // 0x0c
};

// BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, 16>
struct StackFrameArray_1408976d0
{
    typedef BSTTuple<const CombatBehaviorTreeNode*, unsigned int> Frame;

    Frame* GetData() const { return (uiCapacity & 0x80000000) ? (Frame*)&pHeap : pHeap; }

    uint32_t uiCapacity;        // 0x00 (flag 0x80000000: local storage)
    uint32_t pad04;
    Frame* pHeap;               // 0x08 (or the first local element)
};

class CombatBehaviorThread
{
public:
    class ObjectPtr
    {
    public:
        template <class T>
        T* Get() const
        {
            return (T*)(pThread->Stack.pBuffer + pThread->StackFrameArray.GetData()[uiFrame].second);
        }

        CombatBehaviorThread* pThread;  // 0x00
        uint32_t uiFrame;               // 0x08
    };

    CombatBehaviorStack Stack;                  // 0x000
    StackFrameArray_1408976d0 StackFrameArray;  // 0x010
    char pad020[0x128 - 0x20];
    ObjectPtr ContextPtr;                       // 0x128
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

// src: PC_PDB_2019 0x1408976d0
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextGun>::Exit(CombatBehaviorThread* apThread) const
{
    CombatBehaviorThread::ObjectPtr contextPtr;
    apThread->Stack.Pop(contextPtr);
    apThread->ContextPtr.Get<CombatBehaviorContextGun>()->Exit();
    apThread->Stack.Deallocate<CombatBehaviorContextGun>();
    apThread->ContextPtr = contextPtr;
}
}   // namespace f4m_1408976d0

// @f4 0x140897770
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<IndexChildSelector> >::Exit   combatbehaviortreenode.inl:25
namespace f4m_140897780 {
// Virtual function slot 3 of a CombatBehavior child selector (RTTI): it shrinks the
// signed child counter at +0x0C of the node it is given by a fixed amount.
// src: RTTI

class CombatBehaviorTreeNodeObjectBase
{
public:
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void AdjustChildCount(void* node);
};

void CombatBehaviorTreeNodeObjectBase::AdjustChildCount(void* node)
{
    int* counter = static_cast<int*>(node);
    counter[3] += -4;
}
}   // namespace f4m_140897780

// @f4 0x140897780
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorLoopFallbackSelector<NextChildSelector> >::Exit   combatbehaviortreenode.inl:25
namespace f4m_140897790 {
// The combat behavior tree's execution stack: node records are pushed as raw bytes.
struct CombatBehaviorTreeStack {
    void* records;         // base of the record buffer
    uint32_t unk08;
    uint32_t recordBytes;  // total bytes of pushed records
};

static_assert(offsetof(CombatBehaviorTreeStack, recordBytes) == 0x0C, "recordBytes sits at 0x0C");

// src: RTTI ?$CombatBehaviorTreeNodeObjectBase@V?$CombatBehaviorLoopFallbackSelector@VNextChildSelector@@@@
class CombatBehaviorTreeNodeObjectBase {
public:
    virtual void CombatBehaviorTreeNodeObjectBase_Exit(CombatBehaviorTreeStack* stack);
};

// Pops the 8-byte record this node pushed on the execution stack.
void CombatBehaviorTreeNodeObjectBase::CombatBehaviorTreeNodeObjectBase_Exit(CombatBehaviorTreeStack* stack) {
    stack->recordBytes -= 8;
}
}   // namespace f4m_140897790

// @f4 0x140897820
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunFire>::Exit   combatbehaviortreenode.inl:25
namespace f4m_140897830 {
class CombatBehaviorGunFire;
extern void CombatBehaviorContextGun_StopFiring(CombatBehaviorGunFire*);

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

class CombatBehaviorGunFire {
    void* state;
};

template <class T>
class CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
public:
    virtual void Exit(CombatBehaviorThread* apThread) const;
};

template <>
// src: PC_PDB_2019 0x140897830
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunFire>::Exit(CombatBehaviorThread* apThread) const {
    BehaviorCursor current = CombatBehaviorController_pCurrentThread->GetCurrent();
    BehaviorFrames* frames = current.frames;
    BehaviorFrame* entries = (frames->capacity & 0x80000000u) ? frames->local : frames->heap;
    CombatBehaviorContextGun_StopFiring(reinterpret_cast<CombatBehaviorGunFire*>(frames->stack.pBuffer + entries[current.index].stackOffset));
    apThread->stack.uiSize -= sizeof(CombatBehaviorGunFire);
}
}   // namespace f4m_140897830

// @f4 0x140897880
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunFireCharge>::Exit   combatbehaviortreenode.inl:25
namespace f4m_140897890 {
// Behavior-tree node instance; its body is handled by CombatBehaviorContextGun_StopFiring.
struct CombatBehaviorNodeInstance;

void CombatBehaviorContextGun_StopFiring(CombatBehaviorNodeInstance* instance);

// One entry of a tree's node table: the instance lives at base + offset.
struct CombatBehaviorNodeEntry
{
    void* node;
    uint32_t offset;
};

// Node table of the running behavior tree. Bit 31 of flags means the entries are stored inline.
struct CombatBehaviorTreeData
{
    char* base;
    uint64_t unk08;
    uint32_t flags;
    union
    {
        CombatBehaviorNodeEntry* entries;
        CombatBehaviorNodeEntry inlineEntries[1];
    };

    CombatBehaviorNodeEntry* GetEntries() { return (flags & 0x80000000) ? inlineEntries : entries; }
};

// Reference to one node of a tree: the tree's node table and the node's index in it.
struct CombatBehaviorNodeRef
{
    CombatBehaviorTreeData* tree;
    uint32_t index;
};

// Per-thread behavior-tree execution context.
struct CombatBehaviorThreadContext
{
    char unk000[0x128];
    CombatBehaviorNodeRef current;
};

extern __declspec(thread) CombatBehaviorThreadContext* CombatBehaviorController_pCurrentThread;

// Stack of the running tree; each frame is 16 bytes.
struct CombatBehaviorStack
{
    uint64_t unk00;
    uint32_t unk08;
    int32_t top;
};

// Stands in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunFireCharge> (src: RTTI); this is its slot 3.
struct CombatBehaviorGunFireChargeNode
{
    virtual ~CombatBehaviorGunFireChargeNode();
    void CombatBehaviorTreeNodeObjectBase_Exit_2(CombatBehaviorStack* stack);
};

// Runs the current node's instance, then pops its frame.
void CombatBehaviorGunFireChargeNode::CombatBehaviorTreeNodeObjectBase_Exit_2(CombatBehaviorStack* stack)
{
    CombatBehaviorThreadContext* context = CombatBehaviorController_pCurrentThread;
    CombatBehaviorNodeRef current = context->current;
    CombatBehaviorNodeEntry* entries = current.tree->GetEntries();
    CombatBehaviorContextGun_StopFiring(reinterpret_cast<CombatBehaviorNodeInstance*>(current.tree->base + entries[current.index].offset));
    stack->top -= 16;
}
}   // namespace f4m_140897890

// @f4 0x1408978e0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunReload>::Exit   combatbehaviortreenode.inl:25
namespace f4m_1408978f0 {
// src: reasoned name. A byte stack of fixed-size entries: the block and the byte offset past the top entry.
struct EntryByteStackTop {
    char* data;      // 00
    uint32_t unk08;  // 08
    uint32_t top;    // 0C  byte offset past the top entry
};

void CombatBehaviorGunReload_scalar_deleting_destructor(void* entry, uint32_t unk);  // destroys one 0x4-byte entry

// src: reasoned name (one instance of a template; the first parameter is the unused owner). Destroys the top 0x4-byte entry and pops it.
void CombatBehaviorTreeNodeObjectBase_Exit_3(void* owner, EntryByteStackTop* stack)
{
    CombatBehaviorGunReload_scalar_deleting_destructor(stack->data + (stack->top - 0x4), 0);
    stack->top -= 0x4;
}
}   // namespace f4m_1408978f0

// @f4 0x140897910
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunReloadBehindCover>::Exit   combatbehaviortreenode.inl:25
namespace f4m_140897920 {
// src: reasoned name. A byte stack of fixed-size entries: the block, the byte offset past the top entry, and the
// offset of a marked entry.
struct EntryByteStack {
    char* data;           // 000
    uint32_t unk08;       // 008
    uint32_t top;         // 00C  byte offset past the top entry
    char pad010[0x110];   // 010
    uint32_t markOffset;  // 120  byte offset of the marked entry
};

void CombatBehaviorGunReloadBehindCover_Exit(void* entry);  // called on the marked entry
void CombatBehaviorGunReloadBehindCover_dtor(void* entry);  // destroys one 0x20-byte entry

// src: reasoned name (one instance of a template; the first parameter is the unused owner). Handles the marked
// entry, then destroys the top 0x20-byte entry and pops it.
void CombatBehaviorTreeNodeObjectBase_Exit_4(void* owner, EntryByteStack* stack)
{
    CombatBehaviorGunReloadBehindCover_Exit(stack->data + stack->markOffset);
    CombatBehaviorGunReloadBehindCover_dtor(stack->data + (stack->top - 0x20));
    stack->top -= 0x20;
}
}   // namespace f4m_140897920

// @f4 0x140897940
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunSuppressiveBurstFire>::Exit   combatbehaviortreenode.inl:25
namespace f4m_140897950 {
// src: reasoned name. A byte stack of fixed-size entries: the block, the byte offset past the top entry, and the
// offset of a marked entry.
struct EntryByteStack {
    char* data;           // 000
    uint32_t unk08;       // 008
    uint32_t top;         // 00C  byte offset past the top entry
    char pad010[0x110];   // 010
    uint32_t markOffset;  // 120  byte offset of the marked entry
};

void CombatBehaviorGunSuppressiveBurstFire_Exit(void* entry);  // called on the marked entry

// src: reasoned name (one instance of a template; the first parameter is the unused owner). Hands the marked entry
// to 0x140890b60, then pops the top 0x18 bytes.
void CombatBehaviorTreeNodeObjectBase_Exit_5(void* owner, EntryByteStack* stack)
{
    CombatBehaviorGunSuppressiveBurstFire_Exit(stack->data + stack->markOffset);
    stack->top -= 0x18;
}
}   // namespace f4m_140897950

// @f4 0x140897970
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunSuppressiveFire>::Exit   combatbehaviortreenode.inl:25
namespace f4m_140897980 {
// src: reasoned name. A byte stack of fixed-size entries: the block, the byte offset past the top entry, and the
// offset of a marked entry.
struct EntryByteStack {
    char* data;           // 000
    uint32_t unk08;       // 008
    uint32_t top;         // 00C  byte offset past the top entry
    char pad010[0x110];   // 010
    uint32_t markOffset;  // 120  byte offset of the marked entry
};

void CombatBehaviorGunSuppressiveFire_Exit(void* entry);  // called on the marked entry

// src: reasoned name (one instance of a template; the first parameter is the unused owner). Hands the marked entry
// to 0x1408910f0, then pops the top 0x8 bytes.
void CombatBehaviorTreeNodeObjectBase_Exit_6(void* owner, EntryByteStack* stack)
{
    CombatBehaviorGunSuppressiveFire_Exit(stack->data + stack->markOffset);
    stack->top -= 0x8;
}
}   // namespace f4m_140897980

// @f4 0x1408979a0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunSuppressiveFireCharge>::Exit   combatbehaviortreenode.inl:25
namespace f4m_1408979b0 {
// Virtual slot 3 of the suppressive-fire-charge behavior node: destroys the node's object in the context's object
// stack and pops its 16-byte slot.

struct NodeObject
{
	void CombatBehaviorGunSuppressiveFireCharge_Exit();

	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
};

struct BehaviorContext
{
	char* objectStack;     // 000
	uint32_t unk008;       // 008
	uint32_t stackSize;    // 00C
	uint64_t unk010;       // 010
	uint64_t unk018;       // 018
	uint64_t unk020;       // 020
	uint64_t unk028;       // 028
	uint64_t unk030;       // 030
	uint64_t unk038;       // 038
	uint64_t unk040;       // 040
	uint64_t unk048;       // 048
	uint64_t unk050;       // 050
	uint64_t unk058;       // 058
	uint64_t unk060;       // 060
	uint64_t unk068;       // 068
	uint64_t unk070;       // 070
	uint64_t unk078;       // 078
	uint64_t unk080;       // 080
	uint64_t unk088;       // 088
	uint64_t unk090;       // 090
	uint64_t unk098;       // 098
	uint64_t unk0A0;       // 0A0
	uint64_t unk0A8;       // 0A8
	uint64_t unk0B0;       // 0B0
	uint64_t unk0B8;       // 0B8
	uint64_t unk0C0;       // 0C0
	uint64_t unk0C8;       // 0C8
	uint64_t unk0D0;       // 0D0
	uint64_t unk0D8;       // 0D8
	uint64_t unk0E0;       // 0E0
	uint64_t unk0E8;       // 0E8
	uint64_t unk0F0;       // 0F0
	uint64_t unk0F8;       // 0F8
	uint64_t unk100;       // 100
	uint64_t unk108;       // 108
	uint64_t unk110;       // 110
	uint64_t unk118;       // 118
	uint32_t objectOffset; // 120
};

struct SuppressiveFireChargeNode
{
	void CombatBehaviorTreeNodeObjectBase_Exit_7(BehaviorContext* a_context);
};

void SuppressiveFireChargeNode::CombatBehaviorTreeNodeObjectBase_Exit_7(BehaviorContext* a_context)
{
	NodeObject* object = (NodeObject*)(a_context->objectStack + a_context->objectOffset);
	object->CombatBehaviorGunSuppressiveFireCharge_Exit();
	a_context->stackSize -= sizeof(NodeObject);
}
}   // namespace f4m_1408979b0

// @f4 0x1408979f0
// CombatBehaviorContext<CombatBehaviorContextGun>::Fail   combatbehaviorcontext.inl:35
namespace f4m_140897a00 {
struct ScrapStackEntry_140897a00
{
    void* data;            // 00
    unsigned int offset;   // 08
    unsigned int pad0C;    // 0C
};

struct ScrapStackEntryArray_140897a00
{
    unsigned int capacity;        // 00, high bit set while the entries are stored locally
    unsigned int pad04;           // 04
    union
    {
        ScrapStackEntry_140897a00* heap;
        ScrapStackEntry_140897a00 local[16];
    } storage;                    // 08
    unsigned int size;            // 108

    ScrapStackEntry_140897a00* GetData() { return (capacity & 0x80000000) ? storage.local : storage.heap; }
    ScrapStackEntry_140897a00& operator[](unsigned int i) { return GetData()[i]; }
};

struct ScrapStack_140897a00
{
    char* base;                   // 000
    unsigned long long unk08;     // 008
    ScrapStackEntryArray_140897a00 entries; // 010
};

__declspec(thread) extern ScrapStack_140897a00* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_SetFailed(ScrapStack_140897a00* stack, bool flag);
void CombatBehaviorThread_Ascend(ScrapStack_140897a00* stack);
void CombatBehaviorThread_Abort(ScrapStack_140897a00* stack);

void CombatBehaviorContext_Fail(void* address)
{
    ScrapStack_140897a00* stack = CombatBehaviorController_pCurrentThread;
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
}   // namespace f4m_140897a00

// @f4 0x140897a60
// CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGun,CombatBehaviorContextBase> >::FindMember   combatblackboard.inl:568
namespace f4m_140897a70 {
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
}   // namespace f4m_140897a70

// @f4 0x140897b50
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (__cdecl*)(float),CombatBehaviorExpression<CombatBehaviorFunc1<float (__cdecl*)(Actor *),CombatBehaviorTree::CombatB   combatbehaviortreenode.h:231
namespace f4m_140897b60 {
extern int DAT_145a5cbb0;
extern unsigned char DAT_145a5cba8[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type();

void* CombatBehaviorTreeConditionalNode_GetClassType()
{
    if ((DAT_145a5cbb0 & 1) == 0)
    {
        DAT_145a5cbb0 = DAT_145a5cbb0 | 1;
        BSFixedString_ctor(DAT_145a5cba8, "CombatBehaviorTreeConditionalNode");
        atexit_f(GetClassType_2_destroy_type);
    }
    return DAT_145a5cba8;
}
}   // namespace f4m_140897b60

// @f4 0x140897bb0
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGun,bool (__cdecl CombatBehaviorContextGun::*)(void)const> > >::GetClassType   combatbehaviortreenode.h:231
namespace f4m_140897bc0 {
extern int DAT_145a5cbc0;
extern unsigned char DAT_145a5cbb8[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_2();

void* CombatBehaviorTreeConditionalNode_GetClassType_2()
{
    if ((DAT_145a5cbc0 & 1) == 0)
    {
        DAT_145a5cbc0 = DAT_145a5cbc0 | 1;
        BSFixedString_ctor(DAT_145a5cbb8, "CombatBehaviorTreeConditionalNode");
        atexit_f(GetClassType_2_destroy_type_2);
    }
    return DAT_145a5cbb8;
}
}   // namespace f4m_140897bc0

// @f4 0x140897c10
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<IndexChildSelector> >::GetClassType   combatbehaviortreenode.h:92
namespace f4m_140897c20 {
extern int DAT_145a5cb10;
extern unsigned char DAT_145a5cb08[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_3();

void* CombatBehaviorTreeNodeObjectBase_GetClassType()
{
    if ((DAT_145a5cb10 & 1) == 0)
    {
        DAT_145a5cb10 = DAT_145a5cb10 | 1;
        BSFixedString_ctor(DAT_145a5cb08, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_3);
    }
    return DAT_145a5cb08;
}
}   // namespace f4m_140897c20

// @f4 0x140897c70
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorLoopFallbackSelector<NextChildSelector> >::GetClassType   combatbehaviortreenode.h:92
namespace f4m_140897c80 {
extern int DAT_145a5cb20;
extern unsigned char DAT_145a5cb18[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_4();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_2()
{
    if ((DAT_145a5cb20 & 1) == 0)
    {
        DAT_145a5cb20 = DAT_145a5cb20 | 1;
        BSFixedString_ctor(DAT_145a5cb18, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_4);
    }
    return DAT_145a5cb18;
}
}   // namespace f4m_140897c80

// @f4 0x140897cd0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunBurstFire>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_140897ce0 {
extern int DAT_145a5cb50;
extern unsigned char DAT_145a5cb48[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_5();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_3()
{
    if ((DAT_145a5cb50 & 1) == 0)
    {
        DAT_145a5cb50 = DAT_145a5cb50 | 1;
        BSFixedString_ctor(DAT_145a5cb48, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_5);
    }
    return DAT_145a5cb48;
}
}   // namespace f4m_140897ce0

// @f4 0x140897d30
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunFire>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_140897d40 {
extern int DAT_145a5cb30;
extern unsigned char DAT_145a5cb28[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_6();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_4()
{
    if ((DAT_145a5cb30 & 1) == 0)
    {
        DAT_145a5cb30 = DAT_145a5cb30 | 1;
        BSFixedString_ctor(DAT_145a5cb28, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_6);
    }
    return DAT_145a5cb28;
}
}   // namespace f4m_140897d40

// @f4 0x140897d90
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunFireCharge>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_140897da0 {
extern int DAT_145a5cb70;
extern unsigned char DAT_145a5cb68[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_7();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_5()
{
    if ((DAT_145a5cb70 & 1) == 0)
    {
        DAT_145a5cb70 = DAT_145a5cb70 | 1;
        BSFixedString_ctor(DAT_145a5cb68, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_7);
    }
    return DAT_145a5cb68;
}
}   // namespace f4m_140897da0

// @f4 0x140897df0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunReload>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_140897e00 {
void BSFixedString_ctor(void** text, const char* value);
int atexit_f(void (*func)());
void GetClassType_2_destroy_type_8();

extern uint32_t DAT_145a5cba0;
extern void* DAT_145a5cb98;

// Returns the cached "CombatBehaviorTreeNodeObject" string, creating it on first use.
void** CombatBehaviorTreeNodeObjectBase_GetClassType_6()
{
    if (!(DAT_145a5cba0 & 1)) {
        DAT_145a5cba0 |= 1;
        BSFixedString_ctor(&DAT_145a5cb98, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_8);
    }
    return &DAT_145a5cb98;
}
}   // namespace f4m_140897e00

// @f4 0x140897e50
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunReloadBehindCover>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_140897e60 {
extern int DAT_145a5cb90;
extern unsigned char DAT_145a5cb88[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_9();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_7()
{
    if ((DAT_145a5cb90 & 1) == 0)
    {
        DAT_145a5cb90 = DAT_145a5cb90 | 1;
        BSFixedString_ctor(DAT_145a5cb88, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_9);
    }
    return DAT_145a5cb88;
}
}   // namespace f4m_140897e60

// @f4 0x140897eb0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunSuppressiveBurstFire>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_140897ec0 {
extern int DAT_145a5cb60;
extern unsigned char DAT_145a5cb58[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_10();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_8()
{
    if ((DAT_145a5cb60 & 1) == 0)
    {
        DAT_145a5cb60 = DAT_145a5cb60 | 1;
        BSFixedString_ctor(DAT_145a5cb58, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_10);
    }
    return DAT_145a5cb58;
}
}   // namespace f4m_140897ec0

// @f4 0x140897f10
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunSuppressiveFire>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_140897f20 {
extern int DAT_145a5cb40;
extern unsigned char DAT_145a5cb38[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_11();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_9()
{
    if ((DAT_145a5cb40 & 1) == 0)
    {
        DAT_145a5cb40 = DAT_145a5cb40 | 1;
        BSFixedString_ctor(DAT_145a5cb38, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_11);
    }
    return DAT_145a5cb38;
}
}   // namespace f4m_140897f20

// @f4 0x140897f70
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunSuppressiveFireCharge>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_140897f80 {
extern int DAT_145a5cb80;
extern unsigned char DAT_145a5cb78[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_12();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_10()
{
    if ((DAT_145a5cb80 & 1) == 0)
    {
        DAT_145a5cb80 = DAT_145a5cb80 | 1;
        BSFixedString_ctor(DAT_145a5cb78, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_12);
    }
    return DAT_145a5cb78;
}
}   // namespace f4m_140897f80

// @f4 0x140897fd0
// CombatAnimatedPath::GetClassType   combatpath.h:726
namespace f4m_140897fe0 {
extern uint32_t DAT_145a5cad4;
extern const char DAT_142d0d468[];
extern uint32_t DAT_145a5cad0;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatAnimatedPath_GetClassType()
{
    if ((DAT_145a5cad4 & 1) == 0) {
        DAT_145a5cad4 |= 1;
        DAT_145a5cad0 = CombatObjectBase_GenerateClassType(DAT_142d0d468);
    }
    return DAT_145a5cad0;
}
}   // namespace f4m_140897fe0

// @f4 0x140898010
// CombatBehaviorContext<CombatBehaviorContextGun>::GetContext   combatbehaviorcontext.inl:58
namespace f4m_140898020 {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* CombatBehaviorController_pCurrentThread;  // this thread's current state object

// src: reasoned name. One entry of a script frame: the data offset at +8.
struct ScriptFrameEntry {
    uint32_t unk00;   // 00
    uint32_t unk04;   // 04
    uint32_t offset;  // 08
    uint32_t unk0C;   // 0C
};

// src: reasoned name. A script frame: its data block, then a small array of entries (inline when the top bit of
// the capacity word is set).
struct ScriptFrame {
    char* data;                  // 00
    char unk08[8];               // 08
    uint32_t capacityAndFlag;    // 10
    uint32_t pad14;              // 14
    union {
        ScriptFrameEntry* heapEntries;    // 18
        ScriptFrameEntry inlineEntries[1];  // 18
    };
};

// src: reasoned name. The part of the state object that tracks the current frame and entry.
struct ThreadStateFrame {
    char unk000[0x128];
    ScriptFrame* frame;   // 128
    uint64_t index;       // 130
};

// src: reasoned name (one instance of a template). The address of the current entry's data in the current frame.
char* CombatBehaviorContext_GetContext()
{
    ThreadStateFrame* state = reinterpret_cast<ThreadStateFrame*>(CombatBehaviorController_pCurrentThread);
    ScriptFrame* frame = state->frame;
    uint64_t index = state->index;
    ScriptFrameEntry* entries = (frame->capacityAndFlag & 0x80000000) ? frame->inlineEntries : frame->heapEntries;
    return frame->data + entries[static_cast<uint32_t>(index)].offset;
}
}   // namespace f4m_140898020

// @f4 0x140898060
// CombatBehaviorContextChild<CombatBehaviorContextGun,CombatBehaviorAction>::GetContext   combatbehaviorcontext.inl:16
namespace f4m_140898070 {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* CombatBehaviorController_pCurrentThread;  // this thread's current state object

// src: reasoned name. One entry of a script frame: the data offset at +8.
struct ScriptFrameEntry {
    uint32_t unk00;   // 00
    uint32_t unk04;   // 04
    uint32_t offset;  // 08
    uint32_t unk0C;   // 0C
};

// src: reasoned name. A script frame: its data block, then a small array of entries (inline when the top bit of
// the capacity word is set).
struct ScriptFrame {
    char* data;                  // 00
    char unk08[8];               // 08
    uint32_t capacityAndFlag;    // 10
    uint32_t pad14;              // 14
    union {
        ScriptFrameEntry* heapEntries;    // 18
        ScriptFrameEntry inlineEntries[1];  // 18
    };
};

// src: reasoned name. The part of the state object that tracks the current frame and entry.
struct ThreadStateFrame {
    char unk000[0x128];
    ScriptFrame* frame;   // 128
    uint64_t index;       // 130
};

// src: reasoned name (one instance of a template). The address of the current entry's data in the current frame.
char* CombatBehaviorContextChild_GetContext()
{
    ThreadStateFrame* state = reinterpret_cast<ThreadStateFrame*>(CombatBehaviorController_pCurrentThread);
    ScriptFrame* frame = state->frame;
    uint64_t index = state->index;
    ScriptFrameEntry* entries = (frame->capacityAndFlag & 0x80000000) ? frame->inlineEntries : frame->heapEntries;
    return frame->data + entries[static_cast<uint32_t>(index)].offset;
}
}   // namespace f4m_140898070

// @f4 0x1408980b0
// BSTArray<BSTTuple<unsigned int,CombatBehaviorThread *>,BSTArrayHeapAllocator>::GetLast   bstarray.inl:537
namespace f4m_1408980c0 {
// src: reasoned name. A 16-byte item.
struct Item16 {
    char bytes[0x10];
};

// src: reasoned name. An array of 16-byte items (block at +0, count at +0x10).
struct Item16Array {
    Item16* data;       // 00
    uint32_t capacity;  // 08
    uint32_t pad0C;     // 0C
    uint32_t size;      // 10
};

// src: reasoned name (BSTArray<T>::back, one instance of the template). Returns the last item.
Item16* BSTArray_GetLast(Item16Array* array)
{
    return &array->data[array->size - 1];
}
}   // namespace f4m_1408980c0

// @f4 0x1408980c0
// CombatState::GetLastAttackTimeStamp   combatstate.h:126
namespace f4m_1408980d0 {
// CombatState_GetLastAttackTimeStamp: returns the 32-bit handle at +0x58 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle_1408980d0 {
    Handle_1408980d0(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct Object_1408980d0 {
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
    uint32_t handle;  // 58

    Handle_1408980d0 CombatState_GetLastAttackTimeStamp();
};

Handle_1408980d0 Object_1408980d0::CombatState_GetLastAttackTimeStamp()
{
    return Handle_1408980d0(handle);
}
}   // namespace f4m_1408980d0

// @f4 0x1408980d0
// CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGun,CombatBehaviorContextBase>::GetMemberSize   combatblackboard.inl:733
namespace f4m_1408980e0 {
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
}   // namespace f4m_1408980e0

// @f4 0x1408980f0
// CombatBehaviorContext<CombatBehaviorContextGun>::GetObjectExtraSize   combatbehaviorcontext.inl:67
namespace f4m_140898100 {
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
}   // namespace f4m_140898100

// @f4 0x140898110
// CombatAimController::GetTarget   combataimcontroller.h:99
namespace f4m_140898120 {
class Actor;
class TESObjectREFR;

extern unsigned int BSUntypedPointerHandle_hNull;

template <unsigned int IDBits = 21, unsigned int AgeBits = 5>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : uiHandle(arOther.uiHandle) {}

    operator bool() const { return uiHandle != 0; }

    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}
};

template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy()
    {
        pCached = 0;
        hHandle.uiHandle = 0;
    }

    CombatHandlePtrProxy(BSPointerHandle<T> aHandle)
        : hHandle(aHandle)
    {
        pCached = 0;
    }

    CombatHandlePtrProxy(T* apCached, const BSPointerHandle<T>& arHandle)
        : pCached(apCached)
        , hHandle(apCached ? *reinterpret_cast<const BSPointerHandle<T>*>(&BSUntypedPointerHandle_hNull) : arHandle)
    {
    }

    T* pCached;
    BSPointerHandle<T> hHandle;
};

class CombatTargetPtrProxy
    : public CombatHandlePtrProxy<Actor>
    , public CombatHandlePtrProxy<TESObjectREFR>
{
public:
    CombatTargetPtrProxy()
        : CombatHandlePtrProxy<Actor>()
        , CombatHandlePtrProxy<TESObjectREFR>()
    {
    }

    CombatTargetPtrProxy(BSPointerHandle<TESObjectREFR> aHandle)
        : CombatHandlePtrProxy<Actor>()
        , CombatHandlePtrProxy<TESObjectREFR>(aHandle)
    {
    }

    CombatTargetPtrProxy(Actor* apActor, const BSPointerHandle<Actor>& arHandle)
        : CombatHandlePtrProxy<Actor>(apActor, arHandle)
        , CombatHandlePtrProxy<TESObjectREFR>()
    {
    }
};

class CombatController
{
public:
    void* pVtbl;
    void* pReserved08;
    void* pReserved10;
    void* pReserved18;
    void* pReserved20;
    void* pReserved28;
    void* pReserved30;
    void* pReserved38;
    void* pReserved40;
    void* pReserved48;
    void* pReserved50;
    void* pReserved58;
    void* pReserved60;
    unsigned int uiReserved68;
    BSPointerHandle<Actor> hTarget;
    void* pReserved70;
    void* pReserved78;
    void* pReserved80;
    void* pReserved88;
    void* pReserved90;
    void* pReserved98;
    void* pReservedA0;
    void* pReservedA8;
    void* pReservedB0;
    void* pReservedB8;
    void* pReservedC0;
    void* pReservedC8;
    void* pReservedD0;
    void* pReservedD8;
    void* pReservedE0;
    void* pReservedE8;
    void* pReservedF0;
    void* pReservedF8;
    void* pReserved100;
    void* pReserved108;
    void* pReserved110;
    void* pReserved118;
    void* pReserved120;
    void* pReserved128;
    void* pReserved130;
    void* pReserved138;
    void* pReserved140;
    void* pReserved148;
    void* pReserved150;
    void* pReserved158;
    void* pReserved160;
    void* pReserved168;
    void* pReserved170;
    void* pReserved178;
    Actor* pCachedTarget;

    BSPointerHandle<Actor> GetTargetHandle() const { return hTarget; }
    CombatTargetPtrProxy GetTarget() const
    {
        return CombatTargetPtrProxy(pCachedTarget, GetTargetHandle());
    }
};

class CombatAimControllerBase
{
public:
    void* pVtbl;
    unsigned __int64 uiRefCount;
};

class CombatAimController : public CombatAimControllerBase
{
public:
    CombatController* pCombatController;
    NiPoint3 AimLocation;
    BSPointerHandle<TESObjectREFR> hTarget;
    int ePriority;
    int eCurrentPriority;
    unsigned int uiOwnerID;
    int Flags;
    unsigned __int64 UpdateTimer;

    CombatTargetPtrProxy GetTarget() const;
};

// src: PC_PDB_2019 0x140898120
CombatTargetPtrProxy CombatAimController::GetTarget() const
{
    return hTarget
        ? CombatTargetPtrProxy(hTarget)
        : (pCombatController ? pCombatController->GetTarget() : CombatTargetPtrProxy());
}
}   // namespace f4m_140898120

// @f4 0x1408981d0
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (__cdecl*)(float),CombatBehaviorExpression<CombatBehaviorFunc1<float (__cdecl*)(Actor *),CombatBehaviorTree::CombatB   combatbehaviortreenode.h:230
namespace f4m_1408981e0 {
extern int DAT_145a5cbb0;
extern unsigned char DAT_145a5cba8[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type();

void* CombatBehaviorTreeConditionalNode_GetType()
{
    if ((DAT_145a5cbb0 & 1) == 0)
    {
        DAT_145a5cbb0 = DAT_145a5cbb0 | 1;
        BSFixedString_ctor(DAT_145a5cba8, "CombatBehaviorTreeConditionalNode");
        atexit_f(GetClassType_2_destroy_type);
    }
    return DAT_145a5cba8;
}
}   // namespace f4m_1408981e0

// @f4 0x140898230
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGun,bool (__cdecl CombatBehaviorContextGun::*)(void)const> > >::GetType   combatbehaviortreenode.h:230
namespace f4m_140898240 {
extern int DAT_145a5cbc0;
extern unsigned char DAT_145a5cbb8[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_2();

void* CombatBehaviorTreeConditionalNode_GetType_2()
{
    if ((DAT_145a5cbc0 & 1) == 0)
    {
        DAT_145a5cbc0 = DAT_145a5cbc0 | 1;
        BSFixedString_ctor(DAT_145a5cbb8, "CombatBehaviorTreeConditionalNode");
        atexit_f(GetClassType_2_destroy_type_2);
    }
    return DAT_145a5cbb8;
}
}   // namespace f4m_140898240

// @f4 0x140898290
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<IndexChildSelector> >::GetType   combatbehaviortreenode.h:91
namespace f4m_1408982a0 {
extern int DAT_145a5cb10;
extern unsigned char DAT_145a5cb08[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_3();

void* CombatBehaviorTreeNodeObjectBase_GetType()
{
    if ((DAT_145a5cb10 & 1) == 0)
    {
        DAT_145a5cb10 = DAT_145a5cb10 | 1;
        BSFixedString_ctor(DAT_145a5cb08, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_3);
    }
    return DAT_145a5cb08;
}
}   // namespace f4m_1408982a0

// @f4 0x1408982f0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorLoopFallbackSelector<NextChildSelector> >::GetType   combatbehaviortreenode.h:91
namespace f4m_140898300 {
extern int DAT_145a5cb20;
extern unsigned char DAT_145a5cb18[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_4();

void* CombatBehaviorTreeNodeObjectBase_GetType_2()
{
    if ((DAT_145a5cb20 & 1) == 0)
    {
        DAT_145a5cb20 = DAT_145a5cb20 | 1;
        BSFixedString_ctor(DAT_145a5cb18, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_4);
    }
    return DAT_145a5cb18;
}
}   // namespace f4m_140898300

// @f4 0x140898350
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunBurstFire>::GetType   combatbehaviortreenode.h:91
namespace f4m_140898360 {
extern int DAT_145a5cb50;
extern unsigned char DAT_145a5cb48[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_5();

void* CombatBehaviorTreeNodeObjectBase_GetType_3()
{
    if ((DAT_145a5cb50 & 1) == 0)
    {
        DAT_145a5cb50 = DAT_145a5cb50 | 1;
        BSFixedString_ctor(DAT_145a5cb48, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_5);
    }
    return DAT_145a5cb48;
}
}   // namespace f4m_140898360

// @f4 0x1408983b0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunFire>::GetType   combatbehaviortreenode.h:91
namespace f4m_1408983c0 {
struct NodeName
{
    uint64_t storage;
};

extern NodeName DAT_145a5cb28;
extern uint32_t DAT_145a5cb30; // initialisation flags of the function-local name object

void BSFixedString_ctor(NodeName* name, const char* text);
int atexit_f(void (*function)());
void GetClassType_2_destroy_type_13();

NodeName* CombatBehaviorTreeNodeObjectBase_GetType_4()
{
    if (!(DAT_145a5cb30 & 1))
    {
        DAT_145a5cb30 |= 1;
        BSFixedString_ctor(&DAT_145a5cb28, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_13);
    }
    return &DAT_145a5cb28;
}
}   // namespace f4m_1408983c0

// @f4 0x140898410
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunFireCharge>::GetType   combatbehaviortreenode.h:91
namespace f4m_140898420 {
extern int DAT_145a5cb70;
extern unsigned char DAT_145a5cb68[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_7();

void* CombatBehaviorTreeNodeObjectBase_GetType_5()
{
    if ((DAT_145a5cb70 & 1) == 0)
    {
        DAT_145a5cb70 = DAT_145a5cb70 | 1;
        BSFixedString_ctor(DAT_145a5cb68, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_7);
    }
    return DAT_145a5cb68;
}
}   // namespace f4m_140898420

// @f4 0x140898470
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunReload>::GetType   combatbehaviortreenode.h:91
namespace f4m_140898480 {
extern int DAT_145a5cba0;
extern unsigned char DAT_145a5cb98[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_8();

void* CombatBehaviorTreeNodeObjectBase_GetType_6()
{
    if ((DAT_145a5cba0 & 1) == 0)
    {
        DAT_145a5cba0 = DAT_145a5cba0 | 1;
        BSFixedString_ctor(DAT_145a5cb98, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_8);
    }
    return DAT_145a5cb98;
}
}   // namespace f4m_140898480

// @f4 0x1408984d0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunReloadBehindCover>::GetType   combatbehaviortreenode.h:91
namespace f4m_1408984e0 {
extern int DAT_145a5cb90;
extern unsigned char DAT_145a5cb88[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_9();

void* CombatBehaviorTreeNodeObjectBase_GetType_7()
{
    if ((DAT_145a5cb90 & 1) == 0)
    {
        DAT_145a5cb90 = DAT_145a5cb90 | 1;
        BSFixedString_ctor(DAT_145a5cb88, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_9);
    }
    return DAT_145a5cb88;
}
}   // namespace f4m_1408984e0

// @f4 0x140898530
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunSuppressiveBurstFire>::GetType   combatbehaviortreenode.h:91
namespace f4m_140898540 {
extern uint32_t DAT_145a5cb60;
extern void* DAT_145a5cb58;
extern void GetClassType_2_destroy_type_14();
void BSFixedString_ctor(void** str, const char* text);
int atexit_f(void (*func)());

// src: STRING "CombatBehaviorTreeNodeObject": returns the lazily constructed cached string.
void** GetCombatBehaviorTreeNodeObjectString()
{
    if (!(DAT_145a5cb60 & 1)) {
        DAT_145a5cb60 |= 1;
        BSFixedString_ctor(&DAT_145a5cb58, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_14);
    }
    return &DAT_145a5cb58;
}
}   // namespace f4m_140898540

// @f4 0x140898590
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunSuppressiveFire>::GetType   combatbehaviortreenode.h:91
namespace f4m_1408985a0 {
extern int DAT_145a5cb40;
extern unsigned char DAT_145a5cb38[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_11();

void* CombatBehaviorTreeNodeObjectBase_GetType_8()
{
    if ((DAT_145a5cb40 & 1) == 0)
    {
        DAT_145a5cb40 = DAT_145a5cb40 | 1;
        BSFixedString_ctor(DAT_145a5cb38, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_11);
    }
    return DAT_145a5cb38;
}
}   // namespace f4m_1408985a0

// @f4 0x1408985f0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunSuppressiveFireCharge>::GetType   combatbehaviortreenode.h:91
namespace f4m_140898600 {
extern int DAT_145a5cb80;
extern unsigned char DAT_145a5cb78[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_12();

void* CombatBehaviorTreeNodeObjectBase_GetType_9()
{
    if ((DAT_145a5cb80 & 1) == 0)
    {
        DAT_145a5cb80 = DAT_145a5cb80 | 1;
        BSFixedString_ctor(DAT_145a5cb78, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_12);
    }
    return DAT_145a5cb78;
}
}   // namespace f4m_140898600

// @f4 0x140898650
// CombatBehaviorTreeValueNodeT<unsigned int,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGun,enum CombatBehaviorContextGun::ATTACK_TYPE (__cdecl CombatBehaviorContextGun::*)(vo   combatbehaviortreenode.h:283
namespace f4m_140898660 {
struct CombatBehaviorTreeNode;
struct CombatBehaviorStack {
    unsigned char* pBuffer;
    unsigned int uiBufferSize, uiSize;
};
struct BehaviorFrame {
    const CombatBehaviorTreeNode* node;
    unsigned int offset;
};
struct BehaviorFrames {
    unsigned int capacity;
    union { BehaviorFrame* heap; BehaviorFrame local[16]; } storage;
    unsigned int size;
    const BehaviorFrame* data() const {
        return (capacity & 0x80000000) ? storage.local : storage.heap;
    }
};
class CombatBehaviorThread {
public:
    struct ObjectPtr {
        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };
    static CombatBehaviorThread* Current();
    CombatBehaviorStack Stack;
    BehaviorFrames StackFrameArray;
    unsigned int uiStackPosition;
    ObjectPtr ContextPtr;
};
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
inline CombatBehaviorThread* CombatBehaviorThread::Current(){return CombatBehaviorController_pCurrentThread;}
struct CombatBehaviorContextGun { public: enum ATTACK_TYPE { kTYPE }; };
template<class Context, class FunctionType> class CombatBehaviorMemberFunc {
public:
    FunctionType Function;
    template<class T> operator T() const;
};
template<class E> class CombatBehaviorExpression {
public:
    E Expression;
    template<class T> operator T() const;
};
template<class Context> inline Context* CurrentBehaviorContext() {
    CombatBehaviorThread::ObjectPtr c = CombatBehaviorThread::Current()->ContextPtr;
    return reinterpret_cast<Context*>(c.pThread->Stack.pBuffer + c.pThread->StackFrameArray.data()[c.uiStackIndex].offset);
}
template<class Context, class FunctionType> template<class T> inline CombatBehaviorMemberFunc<Context,FunctionType>::operator T() const {
    return (CurrentBehaviorContext<Context>()->*Function)();
}
struct CombatBehaviorTreeNode {
public:
    virtual ~CombatBehaviorTreeNode();
    char pad08[0x28];
};
template<class T, class E> class CombatBehaviorTreeValueNodeT : public CombatBehaviorTreeNode {
public:
    E Value;
    virtual T GetValue() const;
};
// src: PC_PDB_2019 0x140898660
template<>
unsigned int CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGun, CombatBehaviorContextGun::ATTACK_TYPE (CombatBehaviorContextGun::*)() const> > >::GetValue() const {
    return (CurrentBehaviorContext<CombatBehaviorContextGun>()->*Value.Expression.Function)();
}
}   // namespace f4m_140898660

// @f4 0x1408986a0
// CombatAimController::IsCombatTarget   combataimcontroller.h:101
namespace f4m_1408986b0 {
// src: reasoned name. The fields this function touches.
struct Record_1408986b0 {
    char unk0[0x10];
    void* target;  // 10
    char unk18[0xc];
    uint32_t id;  // 24
};

// src: reasoned name. The target compared by id (+0x6c).
struct IdTarget {
    char unk00[0x6c];
    uint32_t id;  // 6C
};

// src: reasoned name. True unless the record names an id that its target does not have.
bool CombatAimController_IsCombatTarget(const Record_1408986b0* record)
{
    uint32_t id = record->id;
    if (id) {
        const IdTarget* target = static_cast<const IdTarget*>(record->target);
        if (!target || target->id != id) {
            return false;
        }
    }
    return true;
}
}   // namespace f4m_1408986b0

// @f4 0x1408986c0
// ActorState::IsHidingBehindCover   actorstate.h:127
namespace f4m_1408986d0 {
// ActorState_IsHidingBehindCover: reads a packed bitfield and tests two sub-fields.
struct FUN_1408986d0_obj
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t field0c;
};

bool ActorState_IsHidingBehindCover(FUN_1408986d0_obj *p)
{
    uint32_t v = p->field0c;
    uint32_t a = (v >> 11) & 7u;
    uint32_t b = ((v >> 14) & 0xfu) - 6u;
    return (a - 2u <= 3u) && ((b & ~2u) != 0u);
}
}   // namespace f4m_1408986d0

// @f4 0x1408986f0
// CombatBehaviorChildSelector<IndexChildSelector>::LoadGame   combatbehaviorflowcontrol.inl:55
namespace f4m_140898700 {
// Does nothing (an empty override or callback).
void CombatBehaviorChildSelector_LoadGame()
{
}
}   // namespace f4m_140898700

// @f4 0x140898700
// CombatBehaviorContext<CombatBehaviorContextGun>::LoadGame   combatbehaviorcontext.inl:84
namespace f4m_140898710 {
void CombatStaticBlackboard_LoadGame();

void CombatBehaviorContext_LoadGame(void)
{
    CombatStaticBlackboard_LoadGame();
    return;
}
}   // namespace f4m_140898710

// @f4 0x140898820
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<IndexChildSelector> >::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_140898830 {
void CombatBehaviorStack_CheckBuffer(void*, int);

void CombatBehaviorTreeNodeObjectBase_LoadGame(void* apArg1, void* apArg2)
{
    int offset = *(int*)((uintptr_t)apArg2 + 0xc);
    offset += 4;
    CombatBehaviorStack_CheckBuffer(apArg2, offset);
    *(int*)((uintptr_t)apArg2 + 0xc) = offset;
}
}   // namespace f4m_140898830

// @f4 0x140898850
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorLoopFallbackSelector<NextChildSelector> >::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_140898860 {
void CombatBehaviorStack_CheckBuffer(void* object, int value);
void BGSLoadGameBuffer_LoadDataEndian(void* object, void* pointer, uint32_t count, uint32_t size);

struct Element
{
    uint32_t unknown000;
    uint32_t unknown004;
};

struct Object
{
    uint8_t* base;
    uint8_t unknown008[4];
    uint32_t unknown00c;
    uint8_t unknown010[0x110];
    uint32_t unknown120;
};

void CombatBehaviorTreeNodeObjectBase_LoadGame_2(void* context, Object* object, void* destination)
{
    uint32_t nextOffset = object->unknown00c + 8;
    CombatBehaviorStack_CheckBuffer(object, nextOffset);
    uint32_t currentOffset = object->unknown00c;
    object->unknown00c = nextOffset;
    Element* element = (Element*)(object->base + currentOffset);
    if (element != nullptr)
    {
        element->unknown004 = 0xffffffff;
    }
    BGSLoadGameBuffer_LoadDataEndian(destination, object->base + object->unknown120 + 4, 4, 4);
}
}   // namespace f4m_140898860

// @f4 0x1408988c0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunBurstFire>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_1408988d0 {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void AITimer_LoadGame(void* dst, void* src);

struct Cls_1408988d0 {
    uint8_t* data;
    uint32_t unk08;
    uint32_t size;
    uint8_t unk10[0x110];
    uint32_t offset120;
};

extern "C" void CombatBehaviorTreeNodeObjectBase_LoadGame_3(Cls_1408988d0* self, Cls_1408988d0* obj, void* src)
{
    uint32_t newSize = obj->size + 0x18;
    CombatBehaviorStack_CheckBuffer(obj, newSize);
    uint32_t oldSize = obj->size;
    obj->size = newSize;
    uint8_t* p = obj->data + oldSize;
    if (p != nullptr) {
        *reinterpret_cast<uint32_t*>(p + 0x00) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 0x04) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 0x08) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 0x0c) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 0x10) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 0x14) = 0xff7fffff;
    }
    uint8_t* q = obj->data + obj->offset120;
    AITimer_LoadGame(q, src);
    AITimer_LoadGame(q + 8, src);
    AITimer_LoadGame(q + 0x10, src);
}
}   // namespace f4m_1408988d0

// @f4 0x140898960
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunFire>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_140898970 {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void AITimer_LoadGame(void* dst, void* src);

struct Buffer_140898970 {
    uint8_t* data;
    uint32_t unk08;
    uint32_t size;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

extern "C" void CombatBehaviorTreeNodeObjectBase_LoadGame_4(void* self, Buffer_140898970* buf, void* src)
{
    uint32_t newSize = buf->size + 8;
    CombatBehaviorStack_CheckBuffer(buf, newSize);
    uint32_t oldSize = buf->size;
    buf->size = newSize;
    uint8_t* p = buf->data + oldSize;
    if (p != nullptr) {
        *(uint32_t*)p = 0xff7fffff;
        *(uint32_t*)(p + 4) = 0xff7fffff;
    }
    void* dst = buf->data + buf->unk120;
    AITimer_LoadGame(dst, src);
}
}   // namespace f4m_140898970

// @f4 0x1408989c0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunFireCharge>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_1408989d0 {
void CombatBehaviorStack_CheckBuffer(void* object, int value);
void AITimer_LoadGame(uint8_t* destination, void* source);

struct Element
{
    uint32_t unknown000;
    uint32_t unknown004;
    uint32_t unknown008;
    uint32_t unknown00c;
};

struct Object
{
    uint8_t* base;
    uint8_t unknown008[4];
    uint32_t unknown00c;
    uint8_t unknown010[0x110];
    uint32_t unknown120;
};

void CombatBehaviorTreeNodeObjectBase_LoadGame_5(void* context, Object* object, void* source)
{
    uint32_t nextOffset = object->unknown00c + 0x10;
    CombatBehaviorStack_CheckBuffer(object, nextOffset);
    uint32_t currentOffset = object->unknown00c;
    object->unknown00c = nextOffset;
    Element* element = (Element*)(object->base + currentOffset);
    if (element != nullptr)
    {
        element->unknown000 = 0xff7fffff;
        element->unknown004 = 0xff7fffff;
        element->unknown008 = 0xff7fffff;
        element->unknown00c = 0xff7fffff;
    }
    uint32_t finalOffset = object->unknown120;
    uint8_t* destination = object->base + finalOffset;
    AITimer_LoadGame(destination, source);
    AITimer_LoadGame(destination + 8, source);
}
}   // namespace f4m_1408989d0

// @f4 0x140898a40
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunReload>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_140898a50 {
// src: reasoned name. A byte stack: the block at +0 and the used size in bytes at +0xc.
struct ByteStack {
    char* block;     // 00
    uint32_t unk08;  // 08
    uint32_t used;   // 0c
};

// src: reasoned name. The part at +1 of the pushed entry.
struct EntryPart3 {
    char unk[3];
};

void CombatBehaviorEventSink_ctor(EntryPart3* part) throw();  // builds the part

// src: reasoned name. The 4-byte entry pushed here: its part is built in place.
struct PushedPartEntry {
    PushedPartEntry() { CombatBehaviorEventSink_ctor(&part); }

    char unk00;       // 00
    EntryPart3 part;  // 01
};

void CombatBehaviorStack_CheckBuffer(ByteStack* stack, uint32_t size);  // makes room for the given byte size

// src: reasoned name (one instance of a template; the first parameter is the unused owner). Pushes a 4-byte entry
// whose part is built in place.
void CombatBehaviorTreeNodeObjectBase_LoadGame_6(void* owner, ByteStack* stack)
{
    uint32_t used = stack->used + 4;
    CombatBehaviorStack_CheckBuffer(stack, used);
    uint32_t offset = stack->used;
    stack->used = used;
    new (stack->block + offset) PushedPartEntry;
}
}   // namespace f4m_140898a50

// @f4 0x140898b50
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunSuppressiveBurstFire>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_140898b60 {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void AITimer_LoadGame(void* dst, void* src);

struct Cls_1408988d0 {
    uint8_t* data;
    uint32_t unk08;
    uint32_t size;
    uint8_t unk10[0x110];
    uint32_t offset120;
};

extern "C" void CombatBehaviorTreeNodeObjectBase_LoadGame_7(Cls_1408988d0* self, Cls_1408988d0* obj, void* src)
{
    uint32_t newSize = obj->size + 0x18;
    CombatBehaviorStack_CheckBuffer(obj, newSize);
    uint32_t oldSize = obj->size;
    obj->size = newSize;
    uint8_t* p = obj->data + oldSize;
    if (p != nullptr) {
        *reinterpret_cast<uint32_t*>(p + 0x00) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 0x04) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 0x08) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 0x0c) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 0x10) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 0x14) = 0xff7fffff;
    }
    uint8_t* q = obj->data + obj->offset120;
    AITimer_LoadGame(q, src);
    AITimer_LoadGame(q + 8, src);
    AITimer_LoadGame(q + 0x10, src);
}
}   // namespace f4m_140898b60

// @f4 0x140898bf0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunSuppressiveFire>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_140898c00 {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void AITimer_LoadGame(void* dst, void* src);

struct Buffer_140898970 {
    uint8_t* data;
    uint32_t unk08;
    uint32_t size;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

extern "C" void CombatBehaviorTreeNodeObjectBase_LoadGame_8(void* self, Buffer_140898970* buf, void* src)
{
    uint32_t newSize = buf->size + 8;
    CombatBehaviorStack_CheckBuffer(buf, newSize);
    uint32_t oldSize = buf->size;
    buf->size = newSize;
    uint8_t* p = buf->data + oldSize;
    if (p != nullptr) {
        *(uint32_t*)p = 0xff7fffff;
        *(uint32_t*)(p + 4) = 0xff7fffff;
    }
    void* dst = buf->data + buf->unk120;
    AITimer_LoadGame(dst, src);
}
}   // namespace f4m_140898c00

// @f4 0x140898c50
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunSuppressiveFireCharge>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_140898c60 {
// src: PDB 1.10.155
struct AITimer
{
    float fStartTime;
    float fTargetTime;
};

// src: PDB 1.10.155
struct CombatBehaviorStack
{
    unsigned char* pBuffer;
    unsigned int uiBufferSize;
    unsigned int uiSize;
};

// src: PDB 1.10.155
struct CombatBehaviorThread
{
    CombatBehaviorStack Stack;
    unsigned char StackFrameArray[0x110];
    unsigned int uiStackPosition;
};

void CombatBehaviorStack_CheckBuffer(CombatBehaviorStack* stack, unsigned int newSize);
void AITimer_LoadGame(AITimer* timer, void* buffer);

// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunSuppressiveFireCharge>::LoadGame  // src: PDB 1.10.155
void CombatBehaviorTreeNodeObjectBase_LoadGame_9(void* aThis, CombatBehaviorThread* apThread, void* apLoadGameBuffer)
{
    unsigned int v5 = apThread->Stack.uiSize + 16;
    CombatBehaviorStack_CheckBuffer(&apThread->Stack, v5);
    unsigned int uiSize = apThread->Stack.uiSize;
    apThread->Stack.uiSize = v5;
    unsigned char* v7 = apThread->Stack.pBuffer + uiSize;
    if (v7 != nullptr)
    {
        AITimer* timers = (AITimer*)v7;
        timers[0].fStartTime = -FLT_MAX;
        timers[0].fTargetTime = -FLT_MAX;
        timers[1].fStartTime = -FLT_MAX;
        timers[1].fTargetTime = -FLT_MAX;
    }
    AITimer* v8 = (AITimer*)(apThread->Stack.pBuffer + apThread->uiStackPosition);
    AITimer_LoadGame(v8, apLoadGameBuffer);
    AITimer_LoadGame(v8 + 1, apLoadGameBuffer);
}
}   // namespace f4m_140898c60

// @f4 0x140898cd0
// CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGun,CombatBehaviorContextBase> >::LoadGame   combatblackboard.inl:644
namespace f4m_140898ce0 {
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
}   // namespace f4m_140898ce0

// @f4 0x140898eb0
// BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGun,CombatBehaviorContextBase> > >::QInstance   bstsingleton.h:412
namespace f4m_140898ec0 {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);
extern "C" int atexit_f(void (*function)());
void QInstance_10_destroy_instance();

// BSTArray<T> with the heap allocator.  src: shared header layout
struct SingletonArray_140898ec0 {
    SingletonArray_140898ec0() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// one-time initialization state: 0 = not started, 1 = in progress, 2 = done; shared between threads.  src: reasoned
extern volatile long DAT_145a5cadc;
extern uint32_t DAT_145a5cb00;
extern SingletonArray_140898ec0 DAT_145a5cae0;

// src: reasoned name (thread-safe accessor of a function-static BSTArray singleton)
SingletonArray_140898ec0* GetSingletonArray_140898ec0()
{
    long state = DAT_145a5cadc;
    if (state != 2) {
        state = _InterlockedCompareExchange(&DAT_145a5cadc, 1, 0);
        if (state == 1) {
            uint32_t spins = 0;
            do {
                Sleep(spins < 10000 ? (++spins, 0) : 1);
                state = DAT_145a5cadc;
            } while (state == 1);
        }
    }
    if (!(DAT_145a5cb00 & 1)) {
        DAT_145a5cb00 |= 1;
        DAT_145a5cae0.SingletonArray_140898ec0::SingletonArray_140898ec0();
        atexit_f(QInstance_10_destroy_instance);
    }
    if (state == 0) {
        _mm_mfence();
        DAT_145a5cadc = 2;
    }
    return &DAT_145a5cae0;
}
}   // namespace f4m_140898ec0

// @f4 0x1408990b0
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextGun>::SaveGame   combatbehaviortreenode.inl:357
namespace f4m_1408990c0 {
// Table that holds a base pointer and a 32-bit element index at 0x120.
struct LookupSource
{
    void* unk000;   // 0x000
    void* unk008;   // 0x008
    void* unk010;   // 0x010
    void* unk018;   // 0x018
    void* unk020;   // 0x020
    void* unk028;   // 0x028
    void* unk030;   // 0x030
    void* unk038;   // 0x038
    void* unk040;   // 0x040
    void* unk048;   // 0x048
    void* unk050;   // 0x050
    void* unk058;   // 0x058
    void* unk060;   // 0x060
    void* unk068;   // 0x068
    void* unk070;   // 0x070
    void* unk078;   // 0x078
    void* unk080;   // 0x080
    void* unk088;   // 0x088
    void* unk090;   // 0x090
    void* unk098;   // 0x098
    void* unk0a0;   // 0x0a0
    void* unk0a8;   // 0x0a8
    void* unk0b0;   // 0x0b0
    void* unk0b8;   // 0x0b8
    void* unk0c0;   // 0x0c0
    void* unk0c8;   // 0x0c8
    void* unk0d0;   // 0x0d0
    void* unk0d8;   // 0x0d8
    void* unk0e0;   // 0x0e0
    void* unk0e8;   // 0x0e8
    void* unk0f0;   // 0x0f0
    void* unk0f8;   // 0x0f8
    void* unk100;   // 0x100
    void* unk108;   // 0x108
    void* unk110;   // 0x110
    void* unk118;   // 0x118
    uint32_t unk120;   // 0x120
};

// Consumes one element of the table together with the caller's argument.
void CombatBehaviorContextGun_SaveGame(void* element, void* arg);

// Resolves the source's element and forwards it.
void CombatBehaviorTreeCreateContextNode_SaveGame(void* unused, LookupSource* source, void* arg)
{
    CombatBehaviorContextGun_SaveGame(static_cast<char*>(source->unk000) + source->unk120, arg);
}
}   // namespace f4m_1408990c0

// @f4 0x1408990d0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<IndexChildSelector> >::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_1408990e0 {
// Does nothing (an empty override or callback).
void CombatBehaviorTreeNodeObjectBase_SaveGame()
{
}
}   // namespace f4m_1408990e0

// @f4 0x1408990e0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorLoopFallbackSelector<NextChildSelector> >::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_1408990f0 {
uint64_t BGSSaveGameBuffer_ExpandBuffer(uint64_t, uint32_t);

uint64_t CombatBehaviorTreeNodeObjectBase_SaveGame_2(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint32_t value151 = *reinterpret_cast<const uint32_t*>(arg3 + 0x14);
    const uint32_t value191 = *reinterpret_cast<const uint32_t*>(arg2 + 0x120);
    const uint64_t value251 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint32_t value281 = *reinterpret_cast<const uint32_t*>(static_cast<uint64_t>(value191) + value251 + 0x4);
    const uint32_t value381 = *reinterpret_cast<const uint32_t*>(arg3 + 0x10);
    if (!((value151 + 4) <= value381)) {
        BGSSaveGameBuffer_ExpandBuffer(arg3, (value151 + 4));
    }
    const uint32_t value541 = *reinterpret_cast<const uint32_t*>(arg3 + 0x14);
    const uint64_t value571 = *reinterpret_cast<const uint64_t*>(arg3 + 0x8);
    *reinterpret_cast<uint32_t*>(static_cast<uint64_t>(value541) + value571) = value281;
    *reinterpret_cast<uint32_t*>(arg3 + 0x14) = (value151 + 4);
    return value571;
}
}   // namespace f4m_1408990f0

// @f4 0x140899140
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunBurstFire>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_140899150 {
// src: reasoned name. A byte stack of fixed-size entries: the block, the byte offset past the top entry, and the
// offset of a marked entry.
struct EntryByteStack {
    char* data;           // 000
    uint32_t unk08;       // 008
    uint32_t top;         // 00C  byte offset past the top entry
    char pad010[0x110];   // 010
    uint32_t markOffset;  // 120  byte offset of the marked entry
};

void AITimer_SaveGame(void* part, void* argument);  // handles one part

// src: reasoned name (one instance of a template; the first parameter is the unused owner). Hands each of the
// marked entry's three pointer-sized parts and the argument to 0x140e8f060.
void CombatBehaviorTreeNodeObjectBase_SaveGame_3(void* owner, EntryByteStack* stack, void* argument)
{
    char* entry = stack->data + stack->markOffset;
    AITimer_SaveGame(entry, argument);
    AITimer_SaveGame(entry + 8, argument);
    AITimer_SaveGame(entry + 0x10, argument);
}
}   // namespace f4m_140899150

// @f4 0x140899190
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunFire>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_1408991a0 {
struct Context;
struct Arg;

// A block with a base pointer and a stored offset at +0x120.  src: reasoned name
struct Blob {
    char* base;
    char unknown008[0x118];
    uint32_t offset;
};

void AITimer_SaveGame(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void CombatBehaviorTreeNodeObjectBase_SaveGame_4(Context* context, Blob* blob, Arg* arg)
{
    AITimer_SaveGame(blob->base + blob->offset, arg);
}
}   // namespace f4m_1408991a0

// @f4 0x1408991b0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunFireCharge>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_1408991c0 {
struct Object
{
    uint8_t* unknown000;
    uint8_t unknown008[0x118];
    uint32_t unknown120;
};

void AITimer_SaveGame(uint8_t* address, uint8_t* buffer);

void CombatBehaviorTreeNodeObjectBase_SaveGame_5(uint8_t* object, Object* source, uint8_t* buffer)
{
    uint32_t index = source->unknown120;
    uint8_t* first = source->unknown000 + index;
    AITimer_SaveGame(first, buffer);
    AITimer_SaveGame(first + 8, buffer);
}
}   // namespace f4m_1408991c0

// @f4 0x1408991f0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunReload>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_140899200 {
// Does nothing (an empty override or callback).
void CombatBehaviorTreeNodeObjectBase_SaveGame_6()
{
}
}   // namespace f4m_140899200

// @f4 0x140899200
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunReloadBehindCover>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_140899210 {
struct Context;
struct Arg;

// A block with a base pointer and a stored offset at +0x120.  src: reasoned name
struct Blob {
    char* base;
    char unknown008[0x118];
    uint32_t offset;
};

void CombatBehaviorGunReloadBehindCover_SaveGame(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void CombatBehaviorTreeNodeObjectBase_SaveGame_7(Context* context, Blob* blob, Arg* arg)
{
    CombatBehaviorGunReloadBehindCover_SaveGame(blob->base + blob->offset, arg);
}
}   // namespace f4m_140899210

// @f4 0x140899220
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunSuppressiveBurstFire>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_140899230 {
// src: reasoned name. A byte stack of fixed-size entries: the block, the byte offset past the top entry, and the
// offset of a marked entry.
struct EntryByteStack {
    char* data;           // 000
    uint32_t unk08;       // 008
    uint32_t top;         // 00C  byte offset past the top entry
    char pad010[0x110];   // 010
    uint32_t markOffset;  // 120  byte offset of the marked entry
};

void AITimer_SaveGame(void* part, void* argument);  // handles one part

// src: reasoned name (one instance of a template; the first parameter is the unused owner). Hands each of the
// marked entry's three pointer-sized parts and the argument to 0x140e8f060.
void CombatBehaviorTreeNodeObjectBase_SaveGame_8(void* owner, EntryByteStack* stack, void* argument)
{
    char* entry = stack->data + stack->markOffset;
    AITimer_SaveGame(entry, argument);
    AITimer_SaveGame(entry + 8, argument);
    AITimer_SaveGame(entry + 0x10, argument);
}
}   // namespace f4m_140899230

// @f4 0x140899270
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunSuppressiveFire>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_140899280 {
struct Context;
struct Arg;

// A block with a base pointer and a stored offset at +0x120.  src: reasoned name
struct Blob {
    char* base;
    char unknown008[0x118];
    uint32_t offset;
};

void AITimer_SaveGame(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void CombatBehaviorTreeNodeObjectBase_SaveGame_9(Context* context, Blob* blob, Arg* arg)
{
    AITimer_SaveGame(blob->base + blob->offset, arg);
}
}   // namespace f4m_140899280

// @f4 0x140899290
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunSuppressiveFireCharge>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_1408992a0 {
void AITimer_SaveGame(void* apThis, void* apArg);

void CombatBehaviorTreeNodeObjectBase_SaveGame_10(void* apThis, char* apStack, void* apArg)
{
	char* pValue = *reinterpret_cast<char**>(apStack) + *reinterpret_cast<unsigned int*>(apStack + 0x120);
	AITimer_SaveGame(pValue, apArg);
	AITimer_SaveGame(pValue + 8, apArg);
}
}   // namespace f4m_1408992a0

// @f4 0x1408992d0
// CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGun,CombatBehaviorContextBase> >::SaveGame   combatblackboard.inl:623
namespace f4m_1408992e0 {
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
}   // namespace f4m_1408992e0

// @f4 0x1408993f0
// CombatBehaviorLoopFallbackSelector<NextChildSelector>::Update   combatbehaviorflowcontrol.inl:165
namespace f4m_140899400 {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* CombatBehaviorController_pCurrentThread;  // this thread's current state object

// src: reasoned name. The part of the state object this test reads (+0x148).
struct ThreadStateMode {
    char unk000[0x148];
    uint32_t mode;  // 148
};

void CombatBehaviorThread_SetFailed(ThreadState* state, bool flag);  // the first step
void CombatBehaviorThread_Restart(ThreadState* state);  // the step outside mode 1
void CombatBehaviorFallbackSelector_Enter(void* object);  // the follow-up in mode 1

// src: reasoned name (one instance of a template). In mode 1 runs the first step (false) and hands the object to
// 0x14086ed10; otherwise runs the second step on the state.
void CombatBehaviorLoopFallbackSelector_Update(void* object)
{
    ThreadState* state = CombatBehaviorController_pCurrentThread;
    if (reinterpret_cast<ThreadStateMode*>(state)->mode != 1) {
        CombatBehaviorThread_Restart(state);
    } else {
        CombatBehaviorThread_SetFailed(state, false);
        CombatBehaviorFallbackSelector_Enter(object);
    }
}
}   // namespace f4m_140899400

// @f4 0x140899440
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<IndexChildSelector> >::Update   combatbehaviortreenode.inl:38
namespace f4m_140899450 {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void CombatBehaviorTreeNodeObjectBase_Update()
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_140899450

// @f4 0x140899470
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorLoopFallbackSelector<NextChildSelector> >::Update   combatbehaviortreenode.inl:38
namespace f4m_140899480 {
// CombatBehaviorTreeNodeObjectBase_Update_2: looks at the record at a byte buffer's current offset: when the thread's current context is in state
// 1 it runs CombatBehaviorThread_SetFailed on the context and hands the record to CombatBehaviorFallbackSelector_Enter, otherwise it runs CombatBehaviorThread_Restart on
// the context. The context is a thread-local placeholder global; the buffer, the context and the caller are private
// stand-ins in own words.

struct ThreadContext
{
    uint8_t unknown000[0x148];
    int32_t state;
};

extern __declspec(thread) ThreadContext* CombatBehaviorController_pCurrentThread;

struct RecordBuffer
{
    uint8_t* data;
    uint8_t unknown008[0x118];
    uint32_t offset;
};

void CombatBehaviorThread_SetFailed(ThreadContext* context, bool flag);
void CombatBehaviorThread_Restart(ThreadContext* context);
void CombatBehaviorFallbackSelector_Enter(void* record);

struct RecordVisitor
{
    void CombatBehaviorTreeNodeObjectBase_Update_2(RecordBuffer* buffer);
};

void RecordVisitor::CombatBehaviorTreeNodeObjectBase_Update_2(RecordBuffer* buffer)
{
    void* record = buffer->data + buffer->offset;
    ThreadContext* context = CombatBehaviorController_pCurrentThread;
    if (context->state != 1)
    {
        CombatBehaviorThread_Restart(context);
    }
    else
    {
        CombatBehaviorThread_SetFailed(context, false);
        CombatBehaviorFallbackSelector_Enter(record);
    }
}
}   // namespace f4m_140899480

// @f4 0x1408994d0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunBurstFire>::Update   combatbehaviortreenode.inl:38
namespace f4m_1408994e0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1408994e0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorGunBurstFire_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1408994e0 {
    void CombatBehaviorTreeNodeObjectBase_Update_3(BehaviorThread1408994e0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1408994e0::CombatBehaviorTreeNodeObjectBase_Update_3(BehaviorThread1408994e0* thread)
{
    CombatBehaviorGunBurstFire_Update(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1408994e0

// @f4 0x1408994e0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunFire>::Update   combatbehaviortreenode.inl:38
namespace f4m_1408994f0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1408994f0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorGunFire_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1408994f0 {
    void CombatBehaviorTreeNodeObjectBase_Update_4(BehaviorThread1408994f0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1408994f0::CombatBehaviorTreeNodeObjectBase_Update_4(BehaviorThread1408994f0* thread)
{
    CombatBehaviorGunFire_Update(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1408994f0

// @f4 0x1408994f0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunFireCharge>::Update   combatbehaviortreenode.inl:38
namespace f4m_140899500 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread140899500 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorGunFireCharge_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode140899500 {
    void CombatBehaviorTreeNodeObjectBase_Update_5(BehaviorThread140899500* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode140899500::CombatBehaviorTreeNodeObjectBase_Update_5(BehaviorThread140899500* thread)
{
    CombatBehaviorGunFireCharge_Update(thread->stack + thread->frameOffset);
}
}   // namespace f4m_140899500

// @f4 0x140899500
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunReload>::Update   combatbehaviortreenode.inl:38
namespace f4m_140899510 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread140899510 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorGunReload_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode140899510 {
    void CombatBehaviorTreeNodeObjectBase_Update_6(BehaviorThread140899510* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode140899510::CombatBehaviorTreeNodeObjectBase_Update_6(BehaviorThread140899510* thread)
{
    CombatBehaviorGunReload_Update(thread->stack + thread->frameOffset);
}
}   // namespace f4m_140899510

// @f4 0x140899510
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunReloadBehindCover>::Update   combatbehaviortreenode.inl:38
namespace f4m_140899520 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread140899520 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorGunReloadBehindCover_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode140899520 {
    void CombatBehaviorTreeNodeObjectBase_Update_7(BehaviorThread140899520* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode140899520::CombatBehaviorTreeNodeObjectBase_Update_7(BehaviorThread140899520* thread)
{
    CombatBehaviorGunReloadBehindCover_Update(thread->stack + thread->frameOffset);
}
}   // namespace f4m_140899520

// @f4 0x140899520
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunSuppressiveBurstFire>::Update   combatbehaviortreenode.inl:38
namespace f4m_140899530 {
struct Ptr {
    unsigned __int64 m_base;
    char m_pad_0x8[0x118];
    unsigned m_off;
};

extern "C" void CombatBehaviorGunBurstFire_Update(unsigned __int64, Ptr*);
void CombatBehaviorTreeNodeObjectBase_Update_8(int, Ptr* p) { CombatBehaviorGunBurstFire_Update(p->m_off + p->m_base, p); }
}   // namespace f4m_140899530

// @f4 0x140899530
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunSuppressiveFire>::Update   combatbehaviortreenode.inl:38
namespace f4m_140899540 {
struct Ptr {
    unsigned __int64 m_base;
    char m_pad_0x8[0x118];
    unsigned m_off;
};

extern "C" void CombatBehaviorGunFire_Update(unsigned __int64, Ptr*);
void CombatBehaviorTreeNodeObjectBase_Update_9(int, Ptr* p) { CombatBehaviorGunFire_Update(p->m_off + p->m_base, p); }
}   // namespace f4m_140899540

// @f4 0x140899540
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunSuppressiveFireCharge>::Update   combatbehaviortreenode.inl:38
namespace f4m_140899550 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread140899550 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorGunFireCharge_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode140899550 {
    void CombatBehaviorTreeNodeObjectBase_Update_10(BehaviorThread140899550* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode140899550::CombatBehaviorTreeNodeObjectBase_Update_10(BehaviorThread140899550* thread)
{
    CombatBehaviorGunFireCharge_Update(thread->stack + thread->frameOffset);
}
}   // namespace f4m_140899550

// @f4 0x140899550
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextGun>::UpdateContext   combatbehaviortreenode.inl:271
namespace f4m_140899560 {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* CombatBehaviorController_pCurrentThread;  // this thread's current state object

void CombatBehaviorContextGun_Update(void* argument);  // the call made with the state installed

// src: reasoned name (one instance of a template; the first parameter is unused). Installs the given state object
// for this thread, calls 0x14088e990 with the argument and puts the previous state back.
void CombatBehaviorTreeCreateContextNode_UpdateContext(void* owner, ThreadState* state, void* argument)
{
    ThreadState* saved = CombatBehaviorController_pCurrentThread;
    CombatBehaviorController_pCurrentThread = state;
    CombatBehaviorContextGun_Update(argument);
    CombatBehaviorController_pCurrentThread = saved;
}
}   // namespace f4m_140899560

// @f4 0x1408995a0
// CombatBehaviorChildSelector<IndexChildSelector>::Validate   combatbehaviorflowcontrol.inl:65
namespace f4m_1408995b0 {
bool CombatBehaviorNode_Validate(void* apThis);
bool IndexChildSelector_Validate(void* apThis);

bool CombatBehaviorChildSelector_Validate(void* apThis)
{
	bool bA = CombatBehaviorNode_Validate(apThis);
	if (!IndexChildSelector_Validate(apThis))
		bA = false;
	return bA;
}
}   // namespace f4m_1408995b0

// @f4 0x1408995e0
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (__cdecl*)(float),CombatBehaviorExpression<CombatBehaviorFunc1<float (__cdecl*)(Actor *),CombatBehaviorTree::CombatB   combatbehaviortreenode.inl:231
namespace f4m_1408995f0 {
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
}   // namespace f4m_1408995f0

// @f4 0x1408995f0
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGun,bool (__cdecl CombatBehaviorContextGun::*)(void)const> > >::Validate   combatbehaviortreenode.inl:231
namespace f4m_140899600 {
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
}   // namespace f4m_140899600

// @f4 0x140899600
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextGun>::Validate   combatbehaviortreenode.inl:319
namespace f4m_140899610 {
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
}   // namespace f4m_140899610

// @f4 0x140899610
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<IndexChildSelector> >::Validate   combatbehaviortreenode.h:89
namespace f4m_140899620 {
// CombatBehaviorTreeNodeObjectBase_Validate: a filter's test of an object: true when both CombatBehaviorNode_Validate and IndexChildSelector_Validate accept it (both are
// always asked). The filter's own fields are not used. The filter and the object are private stand-ins in own words.

struct TestedObject;

bool CombatBehaviorNode_Validate(TestedObject* object);
bool IndexChildSelector_Validate(TestedObject* object);

struct ObjectFilter
{
    bool CombatBehaviorTreeNodeObjectBase_Validate(TestedObject* object);
};

bool ObjectFilter::CombatBehaviorTreeNodeObjectBase_Validate(TestedObject* object)
{
    bool accepted = CombatBehaviorNode_Validate(object);
    if (!IndexChildSelector_Validate(object))
        accepted = false;
    return accepted;
}
}   // namespace f4m_140899620

// @f4 0x140899650
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorLoopFallbackSelector<NextChildSelector> >::Validate   combatbehaviortreenode.h:89
namespace f4m_140899660 {
extern void CombatBehaviorNode_Validate(void* value);

void CombatBehaviorTreeNodeObjectBase_Validate_2(void*, void* value)
{
    CombatBehaviorNode_Validate(value);
}
}   // namespace f4m_140899660

// @f4 0x140899660
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunBurstFire>::Validate   combatbehaviortreenode.h:89
namespace f4m_140899670 {
extern void CombatBehaviorAction_Validate(void* value);

void CombatBehaviorTreeNodeObjectBase_Validate_3(void*, void* value)
{
    CombatBehaviorAction_Validate(value);
}
}   // namespace f4m_140899670

// @f4 0x140899670
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunFire>::Validate   combatbehaviortreenode.h:89
namespace f4m_140899680 {
extern void CombatBehaviorAction_Validate(void* value);

void CombatBehaviorTreeNodeObjectBase_Validate_4(void*, void* value)
{
    CombatBehaviorAction_Validate(value);
}
}   // namespace f4m_140899680

// @f4 0x140899680
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunFireCharge>::Validate   combatbehaviortreenode.h:89
namespace f4m_140899690 {
extern void CombatBehaviorAction_Validate(void* value);

void CombatBehaviorTreeNodeObjectBase_Validate_5(void*, void* value)
{
    CombatBehaviorAction_Validate(value);
}
}   // namespace f4m_140899690

// @f4 0x140899690
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunReload>::Validate   combatbehaviortreenode.h:89
namespace f4m_1408996a0 {
extern void CombatBehaviorAction_Validate(void* value);

void CombatBehaviorTreeNodeObjectBase_Validate_6(void*, void* value)
{
    CombatBehaviorAction_Validate(value);
}
}   // namespace f4m_1408996a0

// @f4 0x1408996a0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunReloadBehindCover>::Validate   combatbehaviortreenode.h:89
namespace f4m_1408996b0 {
extern void CombatBehaviorAction_Validate(void* value);

void CombatBehaviorTreeNodeObjectBase_Validate_7(void*, void* value)
{
    CombatBehaviorAction_Validate(value);
}
}   // namespace f4m_1408996b0

// @f4 0x1408996b0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunSuppressiveBurstFire>::Validate   combatbehaviortreenode.h:89
namespace f4m_1408996c0 {
extern void CombatBehaviorAction_Validate(void* value);

void CombatBehaviorTreeNodeObjectBase_Validate_8(void*, void* value)
{
    CombatBehaviorAction_Validate(value);
}
}   // namespace f4m_1408996c0

// @f4 0x1408996c0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunSuppressiveFire>::Validate   combatbehaviortreenode.h:89
namespace f4m_1408996d0 {
extern void CombatBehaviorAction_Validate(void* value);

void CombatBehaviorTreeNodeObjectBase_Validate_9(void*, void* value)
{
    CombatBehaviorAction_Validate(value);
}
}   // namespace f4m_1408996d0

// @f4 0x1408996d0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunSuppressiveFireCharge>::Validate   combatbehaviortreenode.h:89
namespace f4m_1408996e0 {
extern void CombatBehaviorAction_Validate(void* value);

void CombatBehaviorTreeNodeObjectBase_Validate_10(void*, void* value)
{
    CombatBehaviorAction_Validate(value);
}
}   // namespace f4m_1408996e0

// @f4 0x142a71820
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a71830 {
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
}   // namespace f4m_142a71830

// @f4 0x142a71850
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a71860 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a71860

// @f4 0x142a71860
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a71870 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a71870

// @f4 0x142a71870
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a71880 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a71880

// @f4 0x142a71880
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a71890 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a71890

// @f4 0x142a71890
// `dynamic initializer for 'CombatEventT<CombatAnimationEvent>::uiEventID''   combatevent.inl:23
namespace f4m_142a718a0 {
extern uint32_t DAT_145a594e0;
extern uint32_t CombatEventT_uiEventID;

void init_uiEventID()
{
    uint32_t value = DAT_145a594e0;
    CombatEventT_uiEventID = value;
    DAT_145a594e0 = value + 1;
}
}   // namespace f4m_142a718a0

// @f4 0x142a718b0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a718c0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a718c0

// @f4 0x142a718d0
// `dynamic initializer for 'DEG_180''   bscoremath.h:56
namespace f4m_142a718e0 {
extern float DEG_1_f;
extern float DAT_142c54434;
extern float DEG_180_f;

void init_DEG_180()
{
	DEG_180_f = DAT_142c54434 * DEG_1_f;
}
}   // namespace f4m_142a718e0

// @f4 0x142a718f0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a71900 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a71900

// @f4 0x142a71910
// `dynamic initializer for 'DEG_45''   bscoremath.h:49
namespace f4m_142a71920 {
extern float DEG_1_f;
extern float DAT_142c9737c;
extern float DEG_45_f;

void init_DEG_45()
{
	DEG_45_f = DAT_142c9737c * DEG_1_f;
}
}   // namespace f4m_142a71920

// @f4 0x142a71930
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a71940 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a71940

// @f4 0x142a71940
// `dynamic initializer for 'GunTree''   combatbehaviorrangedgun.cpp:116
namespace f4m_142a71950 {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeGun {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeGun GunTree_f;
// vtable of CombatBehaviorTreeGun (src: RTTI)
extern const void* const DAT_142d0d488[];
// tree name "Gun"
extern const char DAT_142c53014[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);
// destroys the global tree at exit
extern void destroy_GunTree();
int atexit_f(void (*func)());

// src: RTTI + STRING "Gun": dynamic initializer of the global CombatBehaviorTreeGun
void InitCombatBehaviorTreeGun()
{
    CombatBehaviorTree_ctor(&GunTree_f, DAT_142c53014);
    GunTree_f.vtable = DAT_142d0d488;
    atexit_f(destroy_GunTree);
}
}   // namespace f4m_142a71950

// @f4 0x142a71980
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a71990 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a71990

// @f4 0x142a719a0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a719b0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a719b0

// @f4 0x142a719c0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a719d0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a719d0

// @f4 0x142a719e0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a719f0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a719f0

// @f4 0x142a71a00
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a71a10 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a5cac4;
extern float DAT_145a5cac8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a5cac4 = fBS2HkScaleSC_f;
	DAT_145a5cac8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a71a10

// @f4 0x142a71a30
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a71a40 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a5cab4;
extern float DAT_145a5cab8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a5cab4 = fHk2BSScaleSC;
	DAT_145a5cab8 = fHk2BSScaleSC;
}
}   // namespace f4m_142a71a40

// @f4 0x142bc53b0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc53c0 {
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
void DestroyNiPtrArray_142bc53c0() {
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
}   // namespace f4m_142bc53c0

// @f4 0x142bc5410
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bc5420 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bc5420

// @f4 0x142bc5420
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bc5430 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bc5430

// @f4 0x142bc5430
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bc5440 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bc5440

// @f4 0x142bc5440
// `dynamic atexit destructor for 'GunTree''
namespace f4m_142bc5450 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char GunTree_f;
void CombatBehaviorTree_dtor(void *object);

void destroy_GunTree_2() { CombatBehaviorTree_dtor(&GunTree_f); }
}   // namespace f4m_142bc5450

// @f4 0x142bc5450
// `BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGun,CombatBehaviorContextBase> > >::QInstance'::`10'::`dynamic atexit destructor for 'in
namespace f4m_142bc5460 {
void BSTArrayBase_dtor(BSTArrayBase* base);               // destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator); // destructor

struct Array_142bc5460 : BSTArrayHeapAllocator, BSTArrayBase
{
    void BSTArray_DestructItems(uint32_t first, uint32_t count); // destroys a range of elements
};

extern Array_142bc5460 DAT_145a5cae0;

// Static destructor of the array: destroys the elements and frees the storage.
void QInstance_10_destroy_instance()
{
    if (DAT_145a5cae0.data)
    {
        DAT_145a5cae0.BSTArray_DestructItems(0, DAT_145a5cae0.size);
        DAT_145a5cae0.Deallocate();
        DAT_145a5cae0.size = 0;
    }
    BSTArrayBase_dtor(&DAT_145a5cae0);
    BSTArrayHeapAllocator_dtor(&DAT_145a5cae0);
}
}   // namespace f4m_142bc5460

// @f4 0x142bc54b0
// `CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (__cdecl*)(float),CombatBehaviorExpression<CombatBehaviorFunc1<float (__cdecl*)(Actor *),CombatBehaviorTree::Combat
namespace f4m_142bc54c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5cba8;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type() { BSFixedString_dtor(&DAT_145a5cba8); }
}   // namespace f4m_142bc54c0

// @f4 0x142bc54c0
// `CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGun,bool (__cdecl CombatBehaviorContextGun::*)(void)const> > >::GetClassType'::`2'::`dynamic a
namespace f4m_142bc54d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5cbb8;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_2() { BSFixedString_dtor(&DAT_145a5cbb8); }
}   // namespace f4m_142bc54d0

// @f4 0x142bc54d0
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<IndexChildSelector> >::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bc54e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5cb08;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_3() { BSFixedString_dtor(&DAT_145a5cb08); }
}   // namespace f4m_142bc54e0

// @f4 0x142bc54e0
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorLoopFallbackSelector<NextChildSelector> >::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bc54f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5cb18;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_4() { BSFixedString_dtor(&DAT_145a5cb18); }
}   // namespace f4m_142bc54f0

// @f4 0x142bc54f0
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunBurstFire>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bc5500 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5cb48;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_5() { BSFixedString_dtor(&DAT_145a5cb48); }
}   // namespace f4m_142bc5500

// @f4 0x142bc5500
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunFire>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bc5510 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5cb28;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_6() { BSFixedString_dtor(&DAT_145a5cb28); }
}   // namespace f4m_142bc5510

// @f4 0x142bc5510
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunFireCharge>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bc5520 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5cb68;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_7() { BSFixedString_dtor(&DAT_145a5cb68); }
}   // namespace f4m_142bc5520

// @f4 0x142bc5520
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunReload>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bc5530 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5cb98;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_8() { BSFixedString_dtor(&DAT_145a5cb98); }
}   // namespace f4m_142bc5530

// @f4 0x142bc5530
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunReloadBehindCover>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bc5540 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5cb88;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_9() { BSFixedString_dtor(&DAT_145a5cb88); }
}   // namespace f4m_142bc5540

// @f4 0x142bc5540
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunSuppressiveBurstFire>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bc5550 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5cb58;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_10() { BSFixedString_dtor(&DAT_145a5cb58); }
}   // namespace f4m_142bc5550

// @f4 0x142bc5550
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunSuppressiveFire>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bc5560 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5cb38;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_11() { BSFixedString_dtor(&DAT_145a5cb38); }
}   // namespace f4m_142bc5560

// @f4 0x142bc5560
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunSuppressiveFireCharge>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bc5570 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5cb78;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_12() { BSFixedString_dtor(&DAT_145a5cb78); }
}   // namespace f4m_142bc5570
