#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1409b5540
// CombatSuppressiveFireRequest::CombatSuppressiveFireRequest   combattacticalutilities.cpp:200
namespace f4m_1409b5550 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
};
class Actor;

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis() throw();
  long refCount;
  void Release() {
    unsigned remaining = _InterlockedExchangeAdd(&refCount, -1) - 1;
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[160];
  NiPoint3 location;
};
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
  BSPointerHandle() { value = 0; }
  explicit BSPointerHandle(unsigned v) { value = v; }

  BSPointerHandle(const BSPointerHandle &h) { value = h.value; }
};
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> const &handle,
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

struct CombatController;
class Actor : public TESObjectREFR {
public:
  char actorData[0x328 - 0xe0];
  CombatController *pCombatController;
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandleManagerInterface<Actor, HandleManager>
    ActorHandleManager;
extern const ActorHandle BSUntypedPointerHandle_hNull;
class CombatState;
struct CombatController {
  char controllerData[0x40];
  void *pCombatGroup;
  CombatState *pCombatState;
  void *pInventory;
  char movementData[0x10];
  ActorHandle hAttacker, hTarget;
  char areaData[0x88];
  void *spCombatArea;
  char actorData[0x78];
  Actor *spCachedAttacker, *spCachedTarget;
};
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *a, ActorHandle h)
      : direct(a), handle(a ? BSUntypedPointerHandle_hNull : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  explicit ActorRef(const ActorSource &src) {
    if (src.handle.value) {
      ActorHandleManager::GetSmartPointer(src.handle, held);
      actor = held.ptr;
    } else
      actor = src.direct;
  }
};
extern float Actor_GetAimHeading(Actor const *self);
extern float NiPoint3_GetZAngleFromVector(NiPoint3 const *self);
extern bool CombatState_GetTargetLastSuspectedLocation(CombatState const *self,
                          class NiPoint3 &arLastSuspectedLocation);
extern bool Actor_IsPointInAimCone(Actor const *self, class NiPoint3 const &arPoint,
                          float afFOV) throw();
extern float CombatUtilities_CalculateRelativeDistance(class NiPoint3 const &arLocation1,
                           class NiPoint3 const &arLocation2,
                           class NiPoint3 const &arReferenceLocation) throw();
extern bool CombatCoverActorUtilities_IsActorUsingCover(class Actor const &arActor) throw();
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *);
extern void BSTArrayBase_ctor(BSTArrayBase *);
struct Suppressors {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase base;
  Suppressors() {
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&base);
  }
};
template <class T> class CombatFlagsT {
public:
  T value;
  CombatFlagsT(T v) : value(v) {}
  bool IsSet(int bit) const {
    return ((static_cast<unsigned>(value) >> bit) & 1) != 0;
  }
};
class CombatSuppressiveFireBehavior;
extern NiPoint3 NiPoint3_ZERO;
extern float DEG_360, DEG_180, DEG_1, DAT_1437211e8,
    DAT_1437211d0, DAT_143725598, DAT_143725580;
extern "C" float fmodf(float, float);
class CombatSuppressiveFireRequest {
public:
  Suppressors SuppressorArray;
  Actor *pActor;
  NiPoint3 ActorLocation, ThreatLocation;
  float fActorThreatAngle;
  CombatSuppressiveFireBehavior *spBehavior;
  int eType;
  CombatFlagsT<int> Flags;
  CombatSuppressiveFireRequest(Actor &, const NiPoint3 &, const NiPoint3 &,
                               CombatFlagsT<int>);
};
// src: PC_PDB_2019 0x1409b5550
CombatSuppressiveFireRequest::CombatSuppressiveFireRequest(
    Actor &arActor, const NiPoint3 &arThreatLocation,
    const NiPoint3 &arDestination, CombatFlagsT<int> aFlags)
    : pActor(&arActor), ActorLocation(arActor.location),
      ThreatLocation(arThreatLocation), spBehavior(0), Flags(aFlags.value) {
  eType = 0;
  NiPoint3 threatVec;
  threatVec.x = ActorLocation.x - ThreatLocation.x;
  threatVec.y = ActorLocation.y - ThreatLocation.y;
  threatVec.z = ActorLocation.z - ThreatLocation.z;
  if (threatVec.x == 0 && threatVec.y == 0) {
    float angle = fmodf(Actor_GetAimHeading(pActor) - DEG_180, DEG_360);
    if (angle < 0)
      angle += DEG_360;
    fActorThreatAngle = angle;
  } else
    fActorThreatAngle = NiPoint3_GetZAngleFromVector(&threatVec);
  if ((NiPoint3_ZERO.x == arDestination.x &&
       NiPoint3_ZERO.y == arDestination.y &&
       NiPoint3_ZERO.z == arDestination.z) ||
      Flags.IsSet(30))
    return;
  NiPoint3 targetLocation;
  if (arActor.pCombatController &&
      CombatState_GetTargetLastSuspectedLocation(arActor.pCombatController->pCombatState, targetLocation)) {
    CombatController *controller = arActor.pCombatController;
    ActorRef sptarget(
        ActorSource(controller->spCachedTarget, controller->hTarget));
    if (Actor_IsPointInAimCone(sptarget.actor, ActorLocation,
                      DEG_1 * DAT_1437211e8) &&
        !Actor_IsPointInAimCone(sptarget.actor, arDestination,
                       DAT_1437211d0 * DEG_1 * 2.0f)) {
      eType = 2;
    } else {
      float distance =
          CombatUtilities_CalculateRelativeDistance(ActorLocation, arDestination, targetLocation);
      int selected = 0;
      if (distance > DAT_143725598)
        selected = 3;
      else if (distance < -DAT_143725580)
        selected = 1;
      else if (!CombatCoverActorUtilities_IsActorUsingCover(arActor))
        selected = 4;
      eType = selected;
    }
  } else
    eType = CombatCoverActorUtilities_IsActorUsingCover(arActor) ? 1 : 4;
}
}   // namespace f4m_1409b5550
