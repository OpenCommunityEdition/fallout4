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

// @f4 0x142bc5440
// `dynamic atexit destructor for 'GunTree''
namespace f4m_142bc5450 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char GunTree_f;
void CombatBehaviorTree_dtor(void *object);

void destroy_GunTree_2() { CombatBehaviorTree_dtor(&GunTree_f); }
}   // namespace f4m_142bc5450
