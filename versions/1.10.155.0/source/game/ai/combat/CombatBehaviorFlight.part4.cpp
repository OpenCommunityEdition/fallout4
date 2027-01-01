#include "f4_common.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <float.h>
#include "Actor.h"
#include "AIProcess.h"

// @f4 0x141150cf0
// CombatBehaviorLand::Enter   combatbehaviorflight.cpp:862
namespace f4m_141150d00 {
class MemoryManager;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned *apuiInitFence);
extern void *MemoryManager_Allocate(MemoryManager *self, size_t aSize,
                           unsigned auiAlignment, bool abAlignmentRequired);

struct CombatPathFlag {
  __int64 iFlags;
  CombatPathFlag(__int64 f) : iFlags(f) {}
};
template <class T> class CombatFlagsT {
public:
  T flags;
  template <class F> CombatFlagsT(const F &f) : flags(f.iFlags) {}
};
class NiRefObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();
  volatile long refCount;
  void IncRefCount() { _InterlockedIncrement(&refCount); }
  void DecRefCount() {
    const unsigned left = _InterlockedDecrement(&refCount);
    if (!left)
      DeleteThis();
  }
};
template <class T> class IntrusivePtr {
public:
  T *ptr;
  IntrusivePtr() : ptr(0) {}
  IntrusivePtr(T *p) : ptr(p) {
    if (ptr)
      ptr->IncRefCount();
  }
  IntrusivePtr(const IntrusivePtr &o) : ptr(o.ptr) {
    if (ptr)
      ptr->IncRefCount();
  }
  ~IntrusivePtr() {
    if (ptr) {
      if (!_InterlockedDecrement(&ptr->refCount))
        ptr->DeleteThis();
    }
  }
  IntrusivePtr &operator=(T *p) {
    if (ptr != p) {
      T *old = ptr;
      if (p)
        p->IncRefCount();
      ptr = p;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};
class TESForm {
public:
  virtual ~TESForm();
  void *sourceFiles;
  unsigned flags;
  unsigned formID;
  char formState[8];
  bool HasFlag(unsigned bit) const { return (flags >> bit) & 1; }
};
class TESObjectCELL;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0xb8 - 0x30];
  TESObjectCELL *parentCell;
  char transformState[0x10];
  union {
    __m128 position;
    NiPoint3 location;
  };
};
class Actor : public TESObjectREFR {};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) {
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
  explicit BSPointerHandle(unsigned bits = 0) { value = bits; }
  BSPointerHandle(const BSPointerHandle &h) { value = h.value; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) {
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
  ActorSource(Actor *ptr, ActorHandle h)
      : direct(ptr), handle(ptr ? BSUntypedPointerHandle_hNull : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  explicit ActorRef(const ActorSource &source) {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};
class CombatController {
public:
  char behaviorState[0x48];
  void *pCombatState;
  struct Style {
    char combatParameters[0x1b4];
    float minHoverRange, maxHoverRange;
  };
  Style *pCombatStyle;
  char steering[0x10];
  unsigned hAttacker, hTarget;
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
};

class CombatBehaviorController {
public:
  char state[0x68];
  CombatController *pCombatController;
};
class CombatBehaviorThread {
public:
  void SetFailed(bool);
  void Ascend();
  char stackAndExecutionState[0x158];
  CombatBehaviorController *pController;
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;

extern unsigned CombatBehaviorTrackedFlightAction_uiActiveCount, CombatBehaviorTrackedFlightAction_uiActiveCount_2;
extern Actor *pPlayer;
extern bool Actor_GetInjured(const Actor *);
extern void Actor_FindClosestLandingZones(Actor *, const NiPoint3 &, TESObjectREFR *&,
                          TESObjectREFR *&);
extern TESObjectREFR *Actor_FindClosestLandingZone(Actor *, const NiPoint3 &, bool, bool);
extern bool TESObjectREFR_IsDragonCrashMarker(const TESObjectREFR *);
class CombatPath : public NiRefObject {
public:
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void Start();
};
class CombatDisableActionController : public NiRefObject {
public:
  void *actionState;
  CombatDisableActionController(Actor *);
  static void *operator new(size_t size) throw() {
    if (DAT_1438cce00 != 2)
      MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate((MemoryManager *)DAT_1438cc980, size, 0, false);
  }
};
extern CombatPath *CombatPathUtilities_CreateLandingPath(Actor *, TESObjectREFR *, int,
                                 CombatFlagsT<__int64>);
class CombatBehaviorLand {
public:
  IntrusivePtr<CombatPath> spPath;
  IntrusivePtr<CombatDisableActionController> spDisableActionController;
  float fDistance;
  void Enter();
};
struct AlignedPosition {
  union {
    __m128 vector;
    struct {
      float x, y, z, w;
    };
  };
  AlignedPosition(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
};
static inline float distanceSquared2D(const TESObjectREFR *marker,
                                      AlignedPosition position) {
  __m128 delta = _mm_sub_ps(marker->position, position.vector);
  return delta.m128_f32[0] * delta.m128_f32[0] +
         delta.m128_f32[1] * delta.m128_f32[1];
}
// src: PC_PDB_2019 0x141150d00
void CombatBehaviorLand::Enter() {
  if (CombatBehaviorTrackedFlightAction_uiActiveCount <= 1 && CombatBehaviorTrackedFlightAction_uiActiveCount_2 <= 1) {
    CombatController *c = CombatBehaviorController_pCurrentThread->pController->pCombatController;
    ActorRef spattacker(
        ActorSource(c->spCachedAttacker, ActorHandle(c->hAttacker)));
    bool injured = Actor_GetInjured(spattacker.actor);
    const NiPoint3 &position =
        injured ? pPlayer->location : spattacker.actor->location;
    TESObjectREFR *marker = 0;
    if (fDistance != FLT_MAX && injured) {
      TESObjectREFR *pclosestLandMarker = 0;
      TESObjectREFR *pclosestCrashMarker = 0;
      Actor_FindClosestLandingZones(spattacker.actor, position, pclosestLandMarker,
                    pclosestCrashMarker);
      if (pclosestCrashMarker &&
          distanceSquared2D(pclosestCrashMarker, position) <
              fDistance * fDistance)
        marker = pclosestCrashMarker;
      else if (pclosestLandMarker &&
               distanceSquared2D(pclosestLandMarker, position) <
                   fDistance * fDistance)
        marker = pclosestLandMarker;
    } else {
      TESObjectREFR *closest =
          Actor_FindClosestLandingZone(spattacker.actor, position, true, injured);
      if (closest &&
          distanceSquared2D(closest, position) < fDistance * fDistance)
        marker = closest;
    }
    if (marker) {

      int type = TESObjectREFR_IsDragonCrashMarker(marker) ? 2 : 0;
      spPath = CombatPathUtilities_CreateLandingPath(spattacker.actor, marker, type, CombatPathFlag(5));
      spPath.ptr->Start();
      spDisableActionController =
          new CombatDisableActionController(spattacker.actor);
    }
  }
  if (!spPath.ptr) {
    CombatBehaviorThread *t = CombatBehaviorController_pCurrentThread;
    t->SetFailed(true);
    t->Ascend();
  }
}
}   // namespace f4m_141150d00

// @f4 0x1411519e0
// CombatBehaviorPerchAttack::Update   combatbehaviorflight.cpp:729
namespace f4m_1411519f0 {
template <class T> class NiPointer {
public:
    T *ptr;
    NiPointer() : ptr(0) {}
    ~NiPointer() {
        if (ptr)
            ptr->DecRefCount();
    }
    void reset() {
        if (ptr) {
            NiPointer previous;
            previous.ptr = ptr;
            ptr = 0;
        }
    }
    NiPointer &operator=(T *p) {
        if (ptr != p) {
            T *old = ptr;
            if (p)
                p->IncRefCount();
            ptr = p;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
    unsigned state;
    BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ReferenceHandle;
template <class T, class Handle> static __forceinline bool ResolveHandle(const Handle &handle, NiPointer<T> &out) {
    if (handle.iBits) {
        unsigned index = handle.iBits & 0x1fffff;
        unsigned age = handle.iBits & 0x3e00000;
        HandleEntry &entry = BSPointerHandleManager_HandleEntries[index];
        out = static_cast<T *>(entry.object);
        if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
            (out.ptr->m_uiRefCount >> 11) != index) {
            out = 0;
        }
    } else
        out.reset();
    return out.ptr != 0;
}
// @f4-second-body 0x140023870
bool BSPointerHandleManagerInterface_GetSmartPointer(const ActorHandle &handle, NiPointer<Actor> &out) {
    return ResolveHandle(handle, out);
}
// @f4-second-body 0x14000ac90
bool BSPointerHandleManagerInterface_GetSmartPointer_2(const ReferenceHandle &handle, NiPointer<TESObjectREFR> &out) {
    return ResolveHandle(handle, out);
}
extern const ActorHandle BSUntypedPointerHandle_hNull;

struct ActorSource {
    Actor *direct;
    ActorHandle handle;
    ActorSource(Actor *ptr, ActorHandle h) : direct(ptr) { handle.iBits = (ptr ? BSUntypedPointerHandle_hNull : h).iBits; }
};
struct ActorRef {
    NiPointer<Actor> held;
    Actor *actor;
    explicit ActorRef(const ActorSource &source) {
        if (source.handle.iBits) {
            BSPointerHandleManagerInterface_GetSmartPointer(source.handle, held);
            actor = held.ptr;
        } else {
            actor = source.direct;
        }
    }
};

struct CombatState;
class CombatController {
public:
    char behaviorState[0x48];
    CombatState *pCombatState;
    char steering[0x18];
    ActorHandle hAttacker, hTarget;
    char actorState[0x108];
    Actor *spCachedAttacker, *spCachedTarget;
};
struct CombatBehaviorController {
    char state[0x68];
    CombatController *pCombatController;
};
class CombatBehaviorThread {
public:
    void SetFailed(bool);
    void Ascend();
    char stackAndExecutionState[0x158];
    CombatBehaviorController *pController;
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;
extern float AITimer_fTimer;
class CombatPath : public NiRefObject {
public:
    virtual void PathOperation02();
    virtual void PathOperation03();
    virtual void PathOperation04();
    virtual void Update();
    unsigned hActor;
    int eState;
    bool failed() const { return eState == 6; }
    bool running() const { return eState >= 1 && eState <= 4; }
};

struct CombatDisableActionController : NiRefObject {};
struct CombatTimer : AITimer {
    bool active() const { return -FLT_MAX < fTargetTime; }
    bool elapsed() const { return AITimer_fTimer - fStartTime >= fTargetTime; }
    void Start(float t) {
        fStartTime = AITimer_fTimer;
        fTargetTime = t;
    }
    void Reset() {
        fStartTime = -FLT_MAX;
        fTargetTime = -FLT_MAX;
    }
};
class CombatAIFormulas {
public:
    static float CalcPerchAttackTime(Actor *apActor);
};
class CombatBehaviorPerchAttack {
protected:
    bool CheckTargetAngle(TESObjectREFR *apPerch, Actor *apTarget) const;

public:
    NiPointer<CombatPath> spPath;
    NiPointer<CombatDisableActionController> spDisableActionController;
    CombatTimer WaitTimer, CheckTargetTimer;
    void Update();
};
// The direct actor calls use the actor as receiver. The shared class lacks these members.
extern bool Actor_HasRequestedFlight(Actor *self);       // HasRequestedFlight
extern bool Actor_EnterFurniture(Actor *self);       // EnterFurniture
extern bool Actor_IsMidAction(Actor *self);       // IsMidAction
extern bool Actor_CanFly(Actor const *self); // CanFly
extern void Actor_RequestFlight(Actor *self);       // RequestFlight
extern void Actor_ClearFurniture(Actor *self);       // ClearFurniture

// The shared process class omits this getter. The caller supplies the result buffer after the receiver.
extern const ReferenceHandle *AIProcess_GetCurrentFurniture(const AIProcess *, ReferenceHandle *);
// src: PC_PDB_2019 0x1411519f0
void CombatBehaviorPerchAttack::Update() {
    CombatController *state = CombatBehaviorController_pCurrentThread->pController->pCombatController;
    ActorRef spattacker(ActorSource(state->spCachedAttacker, state->hAttacker));
    if (!WaitTimer.active()) {
        if (spPath.ptr) {
            spPath.ptr->Update();
            if (spPath.ptr->failed()) {
                CombatBehaviorThread *thread = CombatBehaviorController_pCurrentThread;
                thread->SetFailed(true);
                thread->Ascend();
            } else if (!spPath.ptr->running())
                spPath = 0;
        } else {
            unsigned flyState = spattacker.actor->nFlyState;
            if (flyState == 5) {
                if (!Actor_HasRequestedFlight(spattacker.actor)) {
                    Actor_EnterFurniture(spattacker.actor);
                    spDisableActionController = 0;
                    WaitTimer.Start(CombatAIFormulas::CalcPerchAttackTime(spattacker.actor));
                }
            } else if (flyState == 2)
                CombatBehaviorController_pCurrentThread->Ascend();
        }
    }
    if (CheckTargetTimer.active() && CheckTargetTimer.elapsed()) {
        if (spPath.ptr || WaitTimer.active()) {
            state = CombatBehaviorController_pCurrentThread->pController->pCombatController;
            ActorRef sptarget(ActorSource(state->spCachedTarget, state->hTarget));
            ReferenceHandle handle;
            AIProcess *process = spattacker.actor->pCurrentProcess;
            const ReferenceHandle *occupied = AIProcess_GetCurrentFurniture(process, &handle);
            NiPointer<TESObjectREFR> spperch;
            BSPointerHandleManagerInterface_GetSmartPointer_2(*occupied, spperch);
            if (spperch.ptr && !CheckTargetAngle(spperch.ptr, sptarget.actor)) {
                if (WaitTimer.active())
                    WaitTimer.fTargetTime = -1.0f;
                else
                    CombatBehaviorController_pCurrentThread->Ascend();
            }
        }
        CheckTargetTimer.Start(1.0f);
    }
    if (WaitTimer.active() && WaitTimer.elapsed() && !Actor_IsMidAction(spattacker.actor) &&
        Actor_CanFly(spattacker.actor)) {
        spPath = 0;
        Actor_RequestFlight(spattacker.actor);
        Actor_ClearFurniture(spattacker.actor);
        WaitTimer.Reset();
        CheckTargetTimer.Reset();
    }
}
}   // namespace f4m_1411519f0
