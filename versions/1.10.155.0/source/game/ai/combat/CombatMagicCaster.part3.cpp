#include "f4_common.h"
#include <intrin.h>
#include <float.h>
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <emmintrin.h>
#include <stdint.h>

// @f4 0x141055750
// CombatMagicCasterWard::CheckStopCast   combatmagiccaster.cpp:952
namespace f4m_141055760 {
// Reference-counted handle base embedded in references at +0x20.
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

class TESForm
{
public:
    virtual ~TESForm();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// Strong reference produced by a handle lookup.
struct RefPointer
{
    TESObjectREFR* object;

    void Release()
    {
        if (object) {
            BSHandleRefObject* handleObject = object;
            if ((_InterlockedDecrement(&handleObject->refCount) & 0x3FF) == 0) {
                handleObject->DeleteThis();
            }
        }
    }
};

// Target reference resolved either from a cached pointer or from its handle.
struct TargetRef
{
    RefPointer locked;       // 00
    TESObjectREFR* ref;      // 08
    TESObjectREFR* cached;   // 10
    uint32_t handle;         // 18
};

// Game setting: vtable, value, name.
struct Setting
{
    const void* const* vtable;
    union
    {
        float f;
        uint32_t u;
    } value;
    const char* name;
};

// Only the target handle (+0x68) and the cached target pointer (+0x178) are used here.
struct CombatController
{
    uint32_t GetTargetHandle() const { return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const char*>(this) + 0x68); }
    TESObjectREFR* GetTarget() const { return *reinterpret_cast<TESObjectREFR* const*>(reinterpret_cast<const char*>(this) + 0x178); }
};

// Lazily created singleton returned by BSTSingletonImplicit_QInstance.
struct ReferenceHolder
{
    void* unk00;
    TESObjectREFR* reference;  // 08
};

extern uint32_t BSUntypedPointerHandle_hNull;  // the empty handle
extern Setting fCombatMagicWardMagickaCastLimit;
extern Setting fCombatMagicWardCooldownTime;
extern float AITimer_fTimer;

void BSPointerHandleManagerInterface_GetSmartPointer(const uint32_t* handle, RefPointer* out);
ReferenceHolder* BSTSingletonImplicit_QInstance();
float Actor_GetActorValuePercentage(TESObjectREFR* ref, TESObjectREFR* other);

// Countdown that is stopped while its duration is -FLT_MAX.
struct CombatTimer
{
    float startTime;  // 00
    float duration;   // 04

    bool IsStarted() const { return duration > -FLT_MAX; }
    bool IsExpired() const { return AITimer_fTimer - startTime >= duration; }
    void Start(float now, float length)
    {
        startTime = now;
        duration = length;
    }
    void Stop()
    {
        startTime = -FLT_MAX;
        duration = -FLT_MAX;
    }
};

class CombatMagicCasterWard
{
public:
    virtual ~CombatMagicCasterWard();

    bool CombatMagicCasterWard_CheckForHostileTarget(CombatController* controller, bool flag);
    bool CombatMagicCasterWard_CheckForIncomingProjectile(CombatController* controller);
    bool CombatMagicCasterWard_CheckStopCast(CombatController* controller);

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    CombatTimer timer;  // 20
};

// Returns true when Actor_GetActorValuePercentage for the target is below the first setting, or when the delay timer has run out
// while CombatMagicCasterWard_CheckForHostileTarget and CombatMagicCasterWard_CheckForIncomingProjectile both fail. Either of those succeeding stops the timer; a stopped timer is
// started with the second setting's value.
bool CombatMagicCasterWard::CombatMagicCasterWard_CheckStopCast(CombatController* controller)
{
    bool result = false;
    uint32_t targetHandle = controller->GetTargetHandle();
    TESObjectREFR* cached = controller->GetTarget();
    const uint32_t* handle = cached ? &BSUntypedPointerHandle_hNull : &targetHandle;

    TargetRef target;
    target.cached = cached;
    target.handle = *handle;
    target.locked.object = 0;
    if (target.handle) {
        BSPointerHandleManagerInterface_GetSmartPointer(&target.handle, &target.locked);
        target.ref = target.locked.object;
    } else {
        target.ref = target.cached;
    }
    TESObjectREFR* lockedObject = target.locked.object;
    TESObjectREFR* ref = target.ref;

    TESObjectREFR* other = BSTSingletonImplicit_QInstance()->reference;
    float threshold = fCombatMagicWardMagickaCastLimit.value.f;
    if (Actor_GetActorValuePercentage(ref, other) < threshold) {
        result = true;
    } else if (!timer.IsStarted() || timer.IsExpired()) {
        if (CombatMagicCasterWard_CheckForHostileTarget(controller, true) || CombatMagicCasterWard_CheckForIncomingProjectile(controller)) {
            timer.Stop();
        } else if (timer.IsStarted()) {
            result = true;
        } else {
            timer.Start(AITimer_fTimer, fCombatMagicWardCooldownTime.value.f);
        }
    }

    RefPointer locked = {lockedObject};
    locked.Release();
    return result;
}
}   // namespace f4m_141055760

// @f4 0x1410559b0
// CombatMagicCasterWard::CheckForHostileTarget   combatmagiccaster.cpp:1028
namespace f4m_1410559c0 {
class Actor;

class HandleManager;

template <class T> class NiPointer {
public:
  NiPointer() throw() : m_pObject(nullptr) {}
  ~NiPointer() throw() {
    if (m_pObject) {
      m_pObject->DecRefCount();
    }
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject) {
        apObject->IncRefCount();
      }
      m_pObject = apObject;
      if (pOld) {
        pOld->DecRefCount();
      }
    }
    return *this;
  }
  void reset() {
    if (m_pObject) {
      NiPointer previous;
      previous.m_pObject = m_pObject;
      m_pObject = nullptr;
    }
  }
  NiPointer &operator=(const NiPointer &arOther) {
    return *this = arOther.m_pObject;
  }
  T *operator->() const { return m_pObject; }
  operator T *() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) throw()
      : iBits(aRhs.iBits) {}
  unsigned int iBits;
};

template <class T, class Handle> class BSPointerHandle : public Handle {};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};

class HandleManager
    : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5>> {};

extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry
    BSPointerHandleManager_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut) throw();
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut) throw();
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        BSPointerHandleManager_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = nullptr;
    }
  } else {
    spSmartPointerOut.reset();
  }
  return spSmartPointerOut.m_pObject != nullptr;
}

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        BSPointerHandleManager_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = nullptr;
    }
  } else {
    spSmartPointerOut.reset();
  }
  return spSmartPointerOut.m_pObject != nullptr;
}

typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;

class BGSAttackData : public NiRefObject {};
class BGSEquipIndex {
public:
  unsigned int index;
};
class MagicItem;
class CheckForHostileCasterFunctor {
public:
  float distanceSquared;
  bool alreadyCast;
  bool hostile;
};
class Actor : public TESObjectREFR {
public:
  char actorState[0x130 - sizeof(TESObjectREFR)];
  unsigned nMoveAndLifeState : 25;
  unsigned nMeleeAttackState : 3;
  char combatState[0x380 - 0x134];
  ActorHandle hCurrentCombatTarget;
  bool IsPointInAimCone(const NiPoint3 &, float) const throw();
  bool IsMeleeAttacking() const throw();
  const NiPointer<BGSAttackData> &GetCurrentAttackData() const throw();
  bool IsRangedAttacking(BGSEquipIndex) const throw();
  float GetAimHeading() const throw();
  bool IsCasting(MagicItem *) throw();
  template <class F> void ForEachMagicCaster(F &) throw();
};
extern const ActorHandle BSUntypedPointerHandle_hNull;
struct ActorSource {
  Actor *pDirect;
  ActorHandle hActor;
  ActorSource(Actor *actor, ActorHandle handle) throw()
      : pDirect(actor), hActor(actor ? BSUntypedPointerHandle_hNull : handle) {}
};
struct ActorRef {
  NiPointer<Actor> spHeld;
  Actor *pActor;
  ActorRef(const ActorSource &source) throw() {
    if (source.hActor.iBits) {
      ActorManager::GetSmartPointer(source.hActor, spHeld);
      pActor = spHeld;
    } else
      pActor = source.pDirect;
  }
  ActorRef(ActorHandle handle) throw() {
    ActorManager::GetSmartPointer(handle, spHeld);
    pActor = spHeld;
  }
  operator Actor *() const throw() { return pActor; }
  Actor *operator->() const { return pActor; }
};
class CombatTarget {
public:
  ActorHandle hActor;
  char combatTargetState[0xcc];
};
class CombatGroup {
public:
  char groupState[8];
  struct TargetList : BSTArrayHeapAllocator, BSTArrayBase {
    const CombatTarget &operator[](unsigned i) const {
      return static_cast<CombatTarget *>(data)[i];
    }
  } TargetArray;
};
class CombatController {
public:
  char behaviorState[0x40];
  CombatGroup *pCombatGroup;
  char handleState[0x20];
  ActorHandle hAttacker;
  char cachedState[0x178 - 0x6c];
  Actor *spCachedAttacker;
};
class CombatUtilities {
public:
  static float CalculateDistanceSquared(const TESObjectREFR *,
                                        const NiPoint3 &) throw();
  static bool IsTargetWithinStrikeAngle(Actor *, TESObjectREFR *,
                                        BGSAttackData *, float, float *,
                                        bool) throw();
  static bool CheckFiringArc(const NiPoint3 &, const NiPoint3 &, float,
                             float) throw();
};
extern float CombatUtilities_CalculateMeleeAttackRange(Actor *, TESObjectREFR *) throw();
struct RangedAttackVisitor {};
extern int Actor_ForEachAttackState(Actor *, RangedAttackVisitor &) throw();
extern Actor *TESObjectREFR_pPlayerRefr;
extern BGSEquipIndex BGSEquipIndex_INVALID;
extern float DAT_14371cc28, DEG_90, DAT_14371e368, DEG_1,
    DAT_143721d40;
class CombatMagicCasterWard {
protected:
  bool CheckForHostileTarget(const CombatController *apCombatController,
                             bool abAlreadyCast) const throw();
};
inline bool IsStartingRangedAttack(Actor *actor) {
  RangedAttackVisitor visitor = {};
  return Actor_ForEachAttackState(actor, visitor) == 0;
}
inline float Square(float range) { return range * range; }
// src: PC_PDB_2019 0x1410559c0
bool CombatMagicCasterWard::CheckForHostileTarget(
    const CombatController *apCombatController, bool abAlreadyCast) const
    throw() {
  ActorHandle attacker = apCombatController->hAttacker;
  ActorRef spattacker(
      ActorSource(apCombatController->spCachedAttacker, attacker));
  const NiPoint3 &position = spattacker->data.Location;
  CombatGroup *group = apCombatController->pCombatGroup;
  bool hostile = false;
  for (unsigned i = 0; i < group->TargetArray.size && !hostile; ++i) {
    ActorRef sptarget(group->TargetArray[i].hActor);
    if (sptarget && (sptarget->hCurrentCombatTarget.iBits == attacker.iBits ||
                     sptarget == TESObjectREFR_pPlayerRefr)) {
      float distanceSquared =
          CombatUtilities::CalculateDistanceSquared(sptarget, position);
      if (distanceSquared <= DAT_14371cc28 * DAT_14371cc28 &&
          spattacker->IsPointInAimCone(sptarget->data.Location, DEG_90)) {
        if (sptarget->IsMeleeAttacking() &&
            (abAlreadyCast || sptarget->nMeleeAttackState == 1) &&
            CombatUtilities::IsTargetWithinStrikeAngle(
                sptarget, spattacker, sptarget->GetCurrentAttackData(), 1.0f, 0,
                false) &&
            distanceSquared < Square(CombatUtilities_CalculateMeleeAttackRange(sptarget, spattacker))) {
          hostile = true;
        } else if (sptarget->IsRangedAttacking(BGSEquipIndex_INVALID) &&
                   (abAlreadyCast || IsStartingRangedAttack(sptarget)) &&
                   CombatUtilities::CheckFiringArc(
                       sptarget->data.Location, position, sptarget->GetAimHeading(),
                       DEG_1 * DAT_14371e368)) {
          hostile = true;
        } else if (sptarget->IsCasting(0) &&
                   CombatUtilities::CheckFiringArc(
                       sptarget->data.Location, position, sptarget->GetAimHeading(),
                       DAT_143721d40 * DEG_1)) {
          CheckForHostileCasterFunctor functor = {distanceSquared,
                                                  abAlreadyCast, false};
          sptarget->ForEachMagicCaster(functor);
          hostile = functor.hostile;
        }
      }
    }
  }
  return hostile;
}
}   // namespace f4m_1410559c0

// @f4 0x141056340
// CombatMagicCasterRestore::NotifyStopCast   combatmagiccaster.cpp:1226
namespace f4m_141056350 {
extern float AITimer_fTimer;  // the current game time, in seconds

// src: reasoned layout: the caster's actor (slot 105 reports its state; 2 is the one restoring applies to)
class MagicCasterRestoreActor {
public:
    virtual void Slot000();
    virtual void Slot001();
    virtual void Slot002();
    virtual void Slot003();
    virtual void Slot004();
    virtual void Slot005();
    virtual void Slot006();
    virtual void Slot007();
    virtual void Slot008();
    virtual void Slot009();
    virtual void Slot010();
    virtual void Slot011();
    virtual void Slot012();
    virtual void Slot013();
    virtual void Slot014();
    virtual void Slot015();
    virtual void Slot016();
    virtual void Slot017();
    virtual void Slot018();
    virtual void Slot019();
    virtual void Slot020();
    virtual void Slot021();
    virtual void Slot022();
    virtual void Slot023();
    virtual void Slot024();
    virtual void Slot025();
    virtual void Slot026();
    virtual void Slot027();
    virtual void Slot028();
    virtual void Slot029();
    virtual void Slot030();
    virtual void Slot031();
    virtual void Slot032();
    virtual void Slot033();
    virtual void Slot034();
    virtual void Slot035();
    virtual void Slot036();
    virtual void Slot037();
    virtual void Slot038();
    virtual void Slot039();
    virtual void Slot040();
    virtual void Slot041();
    virtual void Slot042();
    virtual void Slot043();
    virtual void Slot044();
    virtual void Slot045();
    virtual void Slot046();
    virtual void Slot047();
    virtual void Slot048();
    virtual void Slot049();
    virtual void Slot050();
    virtual void Slot051();
    virtual void Slot052();
    virtual void Slot053();
    virtual void Slot054();
    virtual void Slot055();
    virtual void Slot056();
    virtual void Slot057();
    virtual void Slot058();
    virtual void Slot059();
    virtual void Slot060();
    virtual void Slot061();
    virtual void Slot062();
    virtual void Slot063();
    virtual void Slot064();
    virtual void Slot065();
    virtual void Slot066();
    virtual void Slot067();
    virtual void Slot068();
    virtual void Slot069();
    virtual void Slot070();
    virtual void Slot071();
    virtual void Slot072();
    virtual void Slot073();
    virtual void Slot074();
    virtual void Slot075();
    virtual void Slot076();
    virtual void Slot077();
    virtual void Slot078();
    virtual void Slot079();
    virtual void Slot080();
    virtual void Slot081();
    virtual void Slot082();
    virtual void Slot083();
    virtual void Slot084();
    virtual void Slot085();
    virtual void Slot086();
    virtual void Slot087();
    virtual void Slot088();
    virtual void Slot089();
    virtual void Slot090();
    virtual void Slot091();
    virtual void Slot092();
    virtual void Slot093();
    virtual void Slot094();
    virtual void Slot095();
    virtual void Slot096();
    virtual void Slot097();
    virtual void Slot098();
    virtual void Slot099();
    virtual void Slot100();
    virtual void Slot101();
    virtual void Slot102();
    virtual void Slot103();
    virtual void Slot104();
    virtual int Slot105();  // slot 105
};

// src: reasoned layout from this function: the restore rate at +0x44
struct MagicCasterRestoreData {
    uint8_t unk00[0x44];
    float rate;  // 44
};

// src: RTTI (.?AVCombatMagicCasterRestore@@); fields from this function
struct CombatMagicCasterRestoreView {
    void* vtable;
    void* unk08;
    MagicCasterRestoreData* data;      // 10
    MagicCasterRestoreActor* actor;    // 18
    float startTime;                   // 20 (-FLT_MAX when not running)
    float restored;                    // 24
};

void CombatMagicCasterRestore_CheckTotalMagnitude(CombatMagicCasterRestoreView* restore, void* target, float amount);  // applies what was restored

// src: RTTI (slot 12 of CombatMagicCasterRestore's vtable); the function's name is not known. When running and the
// actor is in state 2, adds the time since the start times the rate to the restored amount, applies it, and stops.
void CombatMagicCasterRestore_NotifyStopCast(CombatMagicCasterRestoreView* restore, void* target)
{
    if (restore->startTime != -FLT_MAX && restore->actor->Slot105() == 2) {
        restore->restored += (AITimer_fTimer - restore->startTime) * restore->data->rate;
        CombatMagicCasterRestore_CheckTotalMagnitude(restore, target, 0.0f);
        restore->startTime = -FLT_MAX;
    }
}
}   // namespace f4m_141056350

// @f4 0x141057480
// CombatMagicCasterCloak::CheckShouldEquip   combatmagiccaster.cpp:1560
namespace f4m_141057490 {
class TESObjectCELL;

class HandleManager;
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject() throw();
  virtual void DeleteThis() throw();
  long refCount;
  void Release() throw() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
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
class Actor : public TESObjectREFR {
public:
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

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    ObjectManager;

class CombatInventory {
public:
  char itemAndRangeState[0x1c4];
  float fEffectiveDistanceMin;
};
class CombatController {
public:
  char state[0x50];
  CombatInventory *pCombatInventory;
  char state2[0x10];
  unsigned hAttacker, hTarget;
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
  ActorSource Attacker() const throw() {
    return ActorSource(spCachedAttacker, ActorHandle(hAttacker));
  }
  ActorSource Target() const throw() {
    return ActorSource(spCachedTarget, ActorHandle(hTarget));
  }
  bool IsFleeing() const throw();
};
class EffectItem {
public:
  float GetMagnitude() const throw();
};
class MagicItem;
class CombatInventoryItemMagic {
public:
  struct Methods {
    void *inventoryItemMethods[22];
    MagicItem *(*GetMagicItem)(const CombatInventoryItemMagic *) throw();
  } *methods;
  char itemData[0x30];
  EffectItem *pEffectItem;
  float fDuration;
  MagicItem *GetMagicItem() const throw() {
    return methods->GetMagicItem(this);
  }
};
class CombatUtilities {
public:
  static float CalculateDesiredAttackRange(Actor *apAttacker,
                                           TESObjectREFR *apTarget) throw();
};
extern float DAT_143721d58, DAT_143722100, DAT_14372d328;
class CombatMagicCaster {
protected:
  static bool CheckCost(const CombatController *apCombatController,
                        const CombatInventoryItemMagic *apMagicItem) throw();
  static bool CheckAlreadyCast(Actor *apTarget,
                               const MagicItem *apMagic) throw();
};
class CombatMagicCasterCloak : public CombatMagicCaster {
public:
  static bool
  CheckShouldEquip(const CombatController *apCombatController,
                   const CombatInventoryItemMagic *apMagicItem) throw();
};
// src: PC_PDB_2019 0x141057490
bool CombatMagicCasterCloak::CheckShouldEquip(
    const CombatController *apCombatController,
    const CombatInventoryItemMagic *apMagicItem) throw() {
  bool result = false;
  if (!apCombatController->IsFleeing()) {
    ActorRef spattacker(apCombatController->Attacker());
    if (CheckCost(apCombatController, apMagicItem) &&
        !CheckAlreadyCast(spattacker.actor, apMagicItem->GetMagicItem())) {
      float scale = DAT_14372d328;
      float range =
          apMagicItem->pEffectItem->GetMagnitude() * scale + DAT_143722100;
      if (range > apCombatController->pCombatInventory->fEffectiveDistanceMin)
        result = true;
      else if (apMagicItem->fDuration >= DAT_143721d58) {
        ActorRef sptarget(apCombatController->Target());
        if (CombatUtilities::CalculateDesiredAttackRange(
                sptarget.actor, spattacker.actor) < range)
          result = true;
      }
    }
  }
  return result;
}
}   // namespace f4m_141057490

// @f4 0x141058830
// CombatMagicCasterTargetEffect::GetCategory   combatmagiccaster.cpp:152
namespace f4m_141058840 {
extern float DAT_143721d58;

uint32_t CombatMagicCasterTargetEffect_GetCategory(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    const float value41 = *reinterpret_cast<const float*>(value1 + 0x40);
    const float value91 = DAT_143721d58;
    if (value41 >= value91) {
        return 4;
    } else {
        if (value41 != _mm_cvtss_f32(_mm_setzero_ps())) {
            return 5;
        } else {
            return 4;
        }
    }
}
}   // namespace f4m_141058840

// @f4 0x1410599d0
// CombatMagicCasterScript::GetCategory   combatmagiccaster.cpp:159
namespace f4m_1410599e0 {
extern float DAT_143721d58; // the threshold

struct FUN_1410599e0_Data
{
    uint8_t unk00[0x40];
    float   value; // 0x40
};

// Reasoned: 0 when the data's value (0x10) is below the threshold, else 4.
struct FUN_1410599e0_Owner
{
    int32_t CombatMagicCasterScript_GetCategory() const;

    uint8_t             unk00[0x10];
    FUN_1410599e0_Data* data; // 0x10
};

int32_t FUN_1410599e0_Owner::CombatMagicCasterScript_GetCategory() const
{
    int32_t result = 0;
    if (DAT_143721d58 <= data->value)
        result = 4;
    return result;
}
}   // namespace f4m_1410599e0

// @f4 0x141059f00
// <lambda_3e44366572dffbf29d7070b448c653d1>::operator()   combatmagiccaster.cpp:715
namespace f4m_141059f10 {
struct Actor;
struct Target;
struct Group;
struct HandleList;

float CombatUtilities_CalculateDistanceSquared(Actor* actor, Target* target);
bool CombatMagicCaster_CheckTargetValid(Group* group, Actor* actor, void* data);
bool MagicCaster_RunExplosionLOSPick(Target* target, Actor* actor);
uint32_t* Actor_GetActorHandle(Actor* actor, uint32_t* handle);
void BSTArray_Add(HandleList* list, uint32_t* handle);

struct SearchOrigin {
    uint64_t unk00;
    Actor* self;
};

struct NearbyCollector {
    uint32_t lambda_3e443665_op_call(Actor* actor);

    SearchOrigin* origin;
    Target* target;
    float* radius;
    Group** group;
    void** data;
    bool* checkDetection;
    HandleList* results;
};

// Collects actors near the target that pass the group and detection checks.
uint32_t NearbyCollector::lambda_3e443665_op_call(Actor* actor) {
    if (actor != origin->self) {
        float distance = CombatUtilities_CalculateDistanceSquared(actor, target);
        if (distance < *radius * *radius) {
            if (CombatMagicCaster_CheckTargetValid(*group, actor, *data)) {
                if (!*checkDetection || MagicCaster_RunExplosionLOSPick(target, actor)) {
                    uint32_t handle;
                    BSTArray_Add(results, Actor_GetActorHandle(actor, &handle));
                }
            }
        }
    }
    return 1;
}
}   // namespace f4m_141059f10

// @f4 0x14107f540
// CombatInventoryItemMagicT<CombatInventoryItemMagic,CombatMagicCasterScript>::GetCategory   combatinventoryitem.h:453
namespace f4m_14107f550 {
// src: reasoned layout from this function: the inventory item (a float at +0x40)
struct CombatMagicItemView {
    uint8_t unk00[0x38];
    void* unk38;        // 38 (the item's magic data)
    float value;        // 40
};

extern float DAT_143721d58;   // the threshold

// src: RTTI (slot 20 of .?AV?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterScript@@@@'s vtable); the function's name is not known. It returns 0 when the threshold DAT_143721d58 is above the item's +0x40 value, else 4.
uint32_t CombatInventoryItemMagicT_GetCategory(CombatMagicItemView* item)
{
    return DAT_143721d58 <= item->value ? 4 : 0;
}
}   // namespace f4m_14107f550

// @f4 0x14107f5a0
// CombatInventoryItemMagicT<CombatInventoryItemMagic,CombatMagicCasterTargetEffect>::GetCategory   combatinventoryitem.h:453
namespace f4m_14107f5b0 {
extern "C" {
    extern float DAT_143721d58;
}

struct FUN_14107f5b0_Target {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    float value;
};

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_2(FUN_14107f5b0_Target* self)
{
    float val = self->value;

    if (val < DAT_143721d58)
    {
        if (val != 0.0f)
        {
            return 5;
        }
    }

    return 4;
}
}   // namespace f4m_14107f5b0

// @f4 0x14107f730
// CombatInventoryItemMagicT<CombatInventoryItemPotion,CombatMagicCasterScript>::GetCategory   combatinventoryitem.h:453
namespace f4m_14107f740 {
// src: reasoned layout from this function: the inventory item (a float at +0x40)
struct CombatMagicItemView {
    uint8_t unk00[0x38];
    void* unk38;        // 38 (the item's magic data)
    float value;        // 40
};

extern float DAT_143721d58;   // the threshold

// src: RTTI (slot 20 of .?AV?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterScript@@@@'s vtable); the function's name is not known. It returns 0 when the threshold DAT_143721d58 is above the item's +0x40 value, else 4.
uint32_t CombatInventoryItemMagicT_GetCategory_3(CombatMagicItemView* item)
{
    return DAT_143721d58 <= item->value ? 4 : 0;
}
}   // namespace f4m_14107f740

// @f4 0x14107f790
// CombatInventoryItemMagicT<CombatInventoryItemPotion,CombatMagicCasterTargetEffect>::GetCategory   combatinventoryitem.h:453
namespace f4m_14107f7a0 {
extern "C" {
    extern float DAT_143721d58;
}

struct FUN_14107f5b0_Target {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    float value;
};

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_4(FUN_14107f5b0_Target* self)
{
    float val = self->value;

    if (val < DAT_143721d58)
    {
        if (val != 0.0f)
        {
            return 5;
        }
    }

    return 4;
}
}   // namespace f4m_14107f7a0

// @f4 0x14107f920
// CombatInventoryItemMagicT<CombatInventoryItemScroll,CombatMagicCasterScript>::GetCategory   combatinventoryitem.h:453
namespace f4m_14107f930 {
// src: reasoned layout from this function: the inventory item (a float at +0x40)
struct CombatMagicItemView {
    uint8_t unk00[0x38];
    void* unk38;        // 38 (the item's magic data)
    float value;        // 40
};

extern float DAT_143721d58;   // the threshold

// src: RTTI (slot 20 of .?AV?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterScript@@@@'s vtable); the function's name is not known. It returns 0 when the threshold DAT_143721d58 is above the item's +0x40 value, else 4.
uint32_t CombatInventoryItemMagicT_GetCategory_5(CombatMagicItemView* item)
{
    return DAT_143721d58 <= item->value ? 4 : 0;
}
}   // namespace f4m_14107f930

// @f4 0x14107f980
// CombatInventoryItemMagicT<CombatInventoryItemScroll,CombatMagicCasterTargetEffect>::GetCategory   combatinventoryitem.h:453
namespace f4m_14107f990 {
extern "C" {
    extern float DAT_143721d58;
}

struct FUN_14107f5b0_Target {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    float value;
};

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_6(FUN_14107f5b0_Target* self)
{
    float val = self->value;

    if (val < DAT_143721d58)
    {
        if (val != 0.0f)
        {
            return 5;
        }
    }

    return 4;
}
}   // namespace f4m_14107f990

// @f4 0x14107fb10
// CombatInventoryItemMagicT<CombatInventoryItemStaff,CombatMagicCasterScript>::GetCategory   combatinventoryitem.h:453
namespace f4m_14107fb20 {
// src: reasoned layout from this function: the inventory item (a float at +0x40)
struct CombatMagicItemView {
    uint8_t unk00[0x38];
    void* unk38;        // 38 (the item's magic data)
    float value;        // 40
};

extern float DAT_143721d58;   // the threshold

// src: RTTI (slot 20 of .?AV?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterScript@@@@'s vtable); the function's name is not known. It returns 0 when the threshold DAT_143721d58 is above the item's +0x40 value, else 4.
uint32_t CombatInventoryItemMagicT_GetCategory_7(CombatMagicItemView* item)
{
    return DAT_143721d58 <= item->value ? 4 : 0;
}
}   // namespace f4m_14107fb20

// @f4 0x14107fb70
// CombatInventoryItemMagicT<CombatInventoryItemStaff,CombatMagicCasterTargetEffect>::GetCategory   combatinventoryitem.h:453
namespace f4m_14107fb80 {
extern "C" {
    extern float DAT_143721d58;
}

struct FUN_14107f5b0_Target {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    float value;
};

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_8(FUN_14107f5b0_Target* self)
{
    float val = self->value;

    if (val < DAT_143721d58)
    {
        if (val != 0.0f)
        {
            return 5;
        }
    }

    return 4;
}
}   // namespace f4m_14107fb80
