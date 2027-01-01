#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <float.h>
#include "MemoryManager.h"
#include <stdint.h>
#include <new>
#include "NiRefObject.h"
#include <string.h>
#include "TESForm.h"
#include "BSFixedString.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "BSTArray.h"
#include <atomic>
#include "BSSpinLock.h"
#include <DirectXMath.h>

// @f4 0x140fef040
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140fef050 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140fef050

// @f4 0x140fef090
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140fef0a0 {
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
}   // namespace f4m_140fef0a0

// @f4 0x140fef270
// CombatAimController::~CombatAimController   combataimcontroller.cpp:143
namespace f4m_140fef280 {
extern "C" void* DAT_142d591a8;
extern "C" void* DAT_142d59178;
extern "C" void CombatController_RemoveAimController(void* ptr, void* self);
extern "C" void CombatObjectBase_dtor(void* self);

extern "C" void CombatAimController_dtor(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *reinterpret_cast<void**>(p) = &DAT_142d591a8;
    void* field = *reinterpret_cast<void**>(p + 0x10);
    if (field != nullptr) {
        CombatController_RemoveAimController(field, self);
    }
    *reinterpret_cast<void**>(p) = &DAT_142d59178;
    CombatObjectBase_dtor(self);
}
}   // namespace f4m_140fef280

// @f4 0x140fef440
// CombatAimController::CheckAim   combataimcontroller.cpp:101
namespace f4m_140fef450 {
class CombatAimController;

bool CombatAimController_CheckAim(const CombatAimController*)
{
    return true;
}
}   // namespace f4m_140fef450

// @f4 0x140fef450
// CombatAimController::CheckAim   combataimcontroller.cpp:102
namespace f4m_140fef460 {
class CombatAimController;

bool CombatAimController_CheckAim_2(const CombatAimController*)
{
    return true;
}
}   // namespace f4m_140fef460

// @f4 0x140fef460
// CombatAimController::CheckAim   combataimcontroller.cpp:103
namespace f4m_140fef470 {
class Object;

class Object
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
	virtual void V9(unsigned __int64);
};



void CombatAimController_CheckAim_3(Object* apThis, void*, unsigned __int64 auiArg2)
{
	apThis->V9(auiArg2);
}
}   // namespace f4m_140fef470

// @f4 0x140fef470
// CombatAimController::CheckAim   combataimcontroller.cpp:104
namespace f4m_140fef480 {
class Object;

class Object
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
	virtual void V8(unsigned __int64, unsigned __int64);
};



void CombatAimController_CheckAim_4(Object* apThis, void*, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	apThis->V8(auiArg2, auiArg3);
}
}   // namespace f4m_140fef480

// @f4 0x140fef490
// CombatAimController::CheckAim   combataimcontroller.cpp:105
namespace f4m_140fef4a0 {
class Object;
struct Arg3;

class Object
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
	virtual void V8(unsigned __int64, void*);
};

struct Memberd0_Arg3
{
	char data[0x8];
};

struct Arg3
{
	char pad00[0xd0];
	Memberd0_Arg3 kd0;
};



void CombatAimController_CheckAim_5(Object* apThis, void*, unsigned __int64 auiArg2, Arg3* apArg3)
{
	apThis->V8(auiArg2, &apArg3->kd0);
}
}   // namespace f4m_140fef4a0

// @f4 0x140fef4b0
// CombatAimController::CheckExactAim   combataimcontroller.cpp:106
namespace f4m_140fef4c0 {
class Object;

class Object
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
	virtual void V8(unsigned __int64, unsigned __int64);
};



void CombatAimController_CheckExactAim(Object* apThis, void*, unsigned __int64 auiArg2, void*, unsigned __int64 auiArg4)
{
	apThis->V8(auiArg2, auiArg4);
}
}   // namespace f4m_140fef4c0

// @f4 0x140fef4d0
// CombatAimController::SetAim   combataimcontroller.cpp:150
namespace f4m_140fef4e0 {
extern float AITimer_fTimer;

struct MoveTarget {
    void CombatAimController_SetAim(const NiPoint3& position);

    uint8_t unk00[0x18];
    NiPoint3 position;
    uint8_t unk24[0x10];
    volatile uint32_t flags;
    float startTime;
    float elapsed;
};

// Sets a new target position and restarts the timer.
void MoveTarget::CombatAimController_SetAim(const NiPoint3& target) {
    position = target;
    float now = AITimer_fTimer;
    elapsed = 0.0f;
    startTime = now;
    flags |= 1;
}
}   // namespace f4m_140fef4e0

// @f4 0x140fef500
// CombatAimController::ClearAim   combataimcontroller.cpp:159
namespace f4m_140fef510 {
// Clears the low bit of the flag word at +0x34.

class FlagWordHolder
{
public:
    void CombatAimController_ClearAim();

    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1c;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2c;
    unsigned int unk30;
    unsigned int flags;
};

void FlagWordHolder::CombatAimController_ClearAim()
{
    flags &= 0xfffffffe;
}
}   // namespace f4m_140fef510

// @f4 0x140fef510
// CombatAimController::CalculatePriority   combataimcontroller.cpp:210
namespace f4m_140fef520 {
class CombatAimControllerBase
{
public:
    uint8_t base[0x10];
};

class CombatAimController : public CombatAimControllerBase
{
public:
    enum PRIORITY : int
    {
        VERY_LOW = 1
    };

    void* pCombatController;
    float AimLocation[3];
    uint32_t hTarget;
    PRIORITY ePriority;
    PRIORITY eCurrentPriority;
    uint32_t uiOwnerID;
    uint32_t Flags;
    uint8_t pad3c[4];
    uint64_t UpdateTimer;

    unsigned int CalculatePriority(PRIORITY aePriority) const;
};

// src: PC_PDB_2019 0x140fef520
unsigned int CombatAimController::CalculatePriority(PRIORITY aePriority) const
{
    unsigned int flags = Flags;
    bool bonus = ((unsigned char)(flags >> 6) & 1) && !((unsigned char)(flags >> 13) & 1);
    unsigned int result;
    if (aePriority > 0)
    {
        unsigned int bit2 = (unsigned char)(flags >> 2) & 1;
        unsigned char bit8 = (unsigned char)(flags >> 8) & 1;
        unsigned int both = (flags & 0xc) == 0xc;
        result = (both << 2) + (bit8 << 1) + bit2 + (((unsigned char)bonus) << 24) + (aePriority << 16);
    }
    else
    {
        result = 0;
    }
    return result;
}
}   // namespace f4m_140fef520

// @f4 0x140fef580
// CombatAimController::Update   combataimcontroller.cpp:107
namespace f4m_140fef590 {
struct Object;

struct Object
{
	char pad00[0x38];
	float f38;
	unsigned int u3c;
};

extern float AITimer_fTimer;

void CombatAimController_Update(Object* apThis)
{
	float v0 = AITimer_fTimer;
	apThis->u3c = 0;
	apThis->f38 = v0;
}
}   // namespace f4m_140fef590

// @f4 0x140fef5a0
// CombatAimController::HasTargetLOS   combataimcontroller.cpp:220
namespace f4m_140fef5b0 {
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
class TESForm {
public:
  virtual ~TESForm() throw();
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
};
enum DETECTION_PRIORITY { DETECTION_PRIORITY_LOW = 0, DETECTION_PRIORITY_HIGH = 3 };
class Actor : public TESObjectREFR {
public:
  bool Request360LOS(Actor *apTarget, DETECTION_PRIORITY aePriority) throw();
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
  explicit BSPointerHandle(unsigned bits = 0) throw() { value = bits; }
  BSPointerHandle(const BSPointerHandle &h) throw() { value = h.value; }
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
  ActorSource() throw() : direct(0), handle(0) {}
  ActorSource(Actor *ptr, ActorHandle h) throw()
      : direct(ptr), handle(ptr ? BSUntypedPointerHandle_hNull : h) {}
};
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
class CombatTargetPtrProxy {
public:
  ActorSource attacker;
  TESObjectREFR *reference;
  unsigned referenceHandle;
};
class CombatTargetPtr {
public:
  NiPointer<TESObjectREFR> held;
  TESObjectREFR *ref;
  Actor *pActor;
  CombatTargetPtr(const CombatTargetPtrProxy &) throw();
};
struct TargetInfo {
  char infoData[0x27];
  bool bLOS;
};
struct CombatController {
  char controllerData[0x48];
  TargetInfo *pTargetInfo;
  char moreData[0x18];
  ActorHandle hAttacker;
  unsigned hTarget;
  char targetData[0x108];
  Actor *spCachedAttacker;
};
class CombatAimController {
public:
  virtual bool CheckAim(float);
  unsigned references, controllerID;
  CombatController *pCombatController;
  NiPoint3 AimLocation;
  unsigned hTarget, ePriority, eCurrentPriority, uiOwnerID;
  unsigned Flags;
  float UpdateTimer[2];
  CombatTargetPtrProxy GetTarget() const throw();
  ActorSource GetAttacker() const throw() {
    return pCombatController
               ? ActorSource(pCombatController->spCachedAttacker,
                             pCombatController->hAttacker)
               : ActorSource();
  }
  bool HasTargetLOS() const;
};
// src: PC_PDB_2019 0x140fef5b0
bool CombatAimController::HasTargetLOS() const {
  bool los;
  if (hTarget && !(pCombatController && pCombatController->hTarget == hTarget)) {
    ActorRef spattacker(GetAttacker());
    CombatTargetPtr sptarget(GetTarget());
    if (spattacker.actor && sptarget.ref && sptarget.pActor)
      los = spattacker.actor->Request360LOS(sptarget.pActor, DETECTION_PRIORITY_HIGH);
    else
      los = true;
  } else {
    los = pCombatController->pTargetInfo->bLOS;
  }
  return los;
}
}   // namespace f4m_140fef5b0

// @f4 0x140fefc80
// CombatAimController::IsTargetObstructed   combataimcontroller.cpp:295
namespace f4m_140fefc90 {
struct Actor;
struct ActorHandle;
struct TESObjectREFR;

extern "C" {
extern unsigned char BSUntypedPointerHandle_hNull[];  // null handle bits  // src: PDB 1.10.155
void BSPointerHandleManagerInterface_GetSmartPointer(ActorHandle* handle, void* result);  // GetSmartPointer
bool Actor_Request360LOS(Actor* self, Actor* target, int priority);  // Request360LOS
}

// 32-bit pointer handle.  // src: PDB 1.10.155
struct ActorHandle
{
    unsigned int iBits;
};

// Refcounted subobject embedded 0x20 bytes into the game's handle objects.
// src: PDB 1.10.155
struct RefCountedObject
{
    virtual void destroying();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

struct Actor
{
    char pad0[0x20];
    RefCountedObject handleRefObject;  // src: PDB 1.10.155
};

// Handle plus its resolved object.  // src: PDB 1.10.155
struct AttackerProxy
{
    Actor* pObject;
    ActorHandle hObject;
};

struct TargetProxyPart
{
    TESObjectREFR* pObject;
    ActorHandle hObject;
};

class CombatTargetPtrProxy
{
public:
    AttackerProxy actorPart;
    TargetProxyPart refrPart;
};

// Smart pointer to a combat target.  // src: PDB 1.10.155
class CombatTargetPtr
{
public:
    TESObjectREFR* spObject;
    TESObjectREFR* pObject;
    Actor* pActor;

    CombatTargetPtr(const CombatTargetPtrProxy& proxy);
};

// Attacker handle with its cached smart pointer.  // src: PDB 1.10.155
struct CombatHandlePtrActor
{
    Actor* spObject;
    Actor* pObject;
};

// Resolved attacker and the handle used to look it up.  // src: reasoned
struct AttackerState
{
    Actor* savedAttacker;
    ActorHandle handle;
};

struct CombatState
{
    char pad0[0x28];
    bool bTargetObstructed;  // src: PDB 1.10.155
};

struct CombatController
{
    char pad0[0x48];
    CombatState* pCombatState;  // src: PDB 1.10.155
    char pad1[0x68 - 0x50];
    ActorHandle hAttacker;  // src: PDB 1.10.155
    ActorHandle hTarget;    // src: PDB 1.10.155
    char pad2[0x178 - 0x70];
    Actor* spCachedAttacker;  // src: PDB 1.10.155
};

struct CombatAimController
{
    char pad0[0x10];
    CombatController* pCombatController;  // src: PDB 1.10.155
    char pad1[0x24 - 0x18];
    ActorHandle hTarget;  // src: PDB 1.10.155
    char pad2[0x40 - 0x28];

    CombatTargetPtrProxy GetTarget() const;  // src: PDB 1.10.155
    bool IsTargetObstructed() const;         // src: PC_PDB_2019 0x140fefc90
};

bool CombatAimController::IsTargetObstructed() const  // src: PC_PDB_2019 0x140fefc90
{
    CombatTargetPtr sptarget(GetTarget());

    unsigned int iBits = hTarget.iBits;
    bool bTargetObstructed;
    if (iBits == 0 ||
        (pCombatController != nullptr && pCombatController->hTarget.iBits == iBits))
    {
        bTargetObstructed = pCombatController->pCombatState->bTargetObstructed;
    }
    else
    {
        CombatHandlePtrActor spattacker;
        Actor* heldActor = nullptr;
        AttackerProxy* pProxy;
        if (pCombatController != nullptr)
        {
            ActorHandle attackerHandle = pCombatController->hAttacker;
            Actor* cached = pCombatController->spCachedAttacker;
            ActorHandle* pHandle = cached != nullptr ? (ActorHandle*)BSUntypedPointerHandle_hNull : &attackerHandle;
            AttackerProxy first;
            first.pObject = cached;
            first.hObject.iBits = pHandle->iBits;
            pProxy = &first;
        }
        else
        {
            AttackerProxy second;
            second.pObject = heldActor;
            second.hObject.iBits = 0;
            pProxy = &second;
        }

        spattacker.spObject = nullptr;
        AttackerState state;
        state.savedAttacker = pProxy->pObject;
        state.handle.iBits = pProxy->hObject.iBits;
        Actor* attacker = state.savedAttacker;
        unsigned int handleBits = state.handle.iBits;
        Actor* current = state.savedAttacker;
        if (handleBits != 0)
        {
            BSPointerHandleManagerInterface_GetSmartPointer(&state.handle, &spattacker);
            heldActor = spattacker.spObject;
            current = heldActor;
            spattacker.pObject = heldActor;
        }
        else
        {
            spattacker.pObject = current;
        }

        if (current != nullptr && sptarget.pObject != nullptr && sptarget.pActor != nullptr)
            bTargetObstructed = !Actor_Request360LOS(current, sptarget.pActor, 3);
        else
            bTargetObstructed = false;

        if (heldActor != nullptr)
        {
            RefCountedObject* ref = (RefCountedObject*)((char*)heldActor + 0x20);
            if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0)
                ref->DeleteThis();
        }
    }

    if (sptarget.spObject != nullptr)
    {
        RefCountedObject* ref = (RefCountedObject*)((char*)sptarget.spObject + 0x20);
        if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0)
            ref->DeleteThis();
    }
    return bTargetObstructed;
}
}   // namespace f4m_140fefc90

// @f4 0x140ff01e0
// CombatAimController::GetTargetLastVisibleLocation   combataimcontroller.cpp:361
namespace f4m_140ff01f0 {
struct HandleBase {
  virtual ~HandleBase();
  virtual void destroy();
  volatile long count;
  void release() {
    if (!(_InterlockedDecrement(&count) & 0x3ff))
      destroy();
  }
};
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
};
struct AITimeStamp {
  float time;
};
enum DETECTION_PRIORITY { DETECTION_PRIORITY_COMBAT = 3 };
class DetectionState {
public:
  char stateData[0x1c];
  NiPoint3 location;
  char timeData[0x18];
  AITimeStamp fLastSeenTime;
};
class TESObjectREFR {
public:
  char formData[0x20];
  HandleBase handle;
  char refData[0xa0];
  NiPoint3 location;
};
class Actor : public TESObjectREFR {
public:
  DetectionState *RequestDetectionState(Actor *apTarget,
                                         DETECTION_PRIORITY aePriority);
};
extern bool BSPointerHandleManagerInterface_GetSmartPointer(const unsigned &, Actor *&) throw();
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
  ActorSource() : direct(0), handle(0) {}
  ActorSource(const ActorSource &s) : direct(s.direct), handle(s.handle) {}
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
class CombatTargetPtrProxy {
public:
  ActorSource attacker;
  TESObjectREFR *reference;
  unsigned referenceHandle;
};
class CombatTargetPtr {
public:
  TESObjectREFR *held, *ref;
  Actor *pActor;
  CombatTargetPtr(const CombatTargetPtrProxy &);
  
};
struct CombatState {
  char stateData[0x3c];
  NiPoint3 lastVisibleLocation;
  AITimeStamp fLastVisibleTimeStamp;
};
struct CombatController {
  char controllerData[0x48];
  CombatState *pCombatState;
  char steeringData[0x18];
  unsigned hAttacker;
  unsigned hTarget;
  char targetData[0x108];
  Actor *spCachedAttacker;
};
class CombatAimController {
public:
  virtual bool CheckAim(float);
  unsigned references, controllerID;
  CombatController *pCombatController;
  NiPoint3 AimLocation;
  unsigned hTarget, ePriority, eCurrentPriority, uiOwnerID;
  unsigned Flags;
  float UpdateTimer[2];
  CombatTargetPtrProxy GetTarget() const;
  ActorSource GetAttacker() const {
    return pCombatController
               ? ActorSource(pCombatController->spCachedAttacker,
                             ActorHandle(pCombatController->hAttacker))
               : ActorSource();
  }
  bool GetTargetLastVisibleLocation(NiPoint3 &arLocation) const;
};
extern const float DAT_143722388;
extern float AITimer_fTimer;
static inline bool IsStale(AITimeStamp stamp) {
  return AITimer_fTimer - stamp.time >= DAT_143722388;
}
// src: PC_PDB_2019 0x140ff01f0
bool CombatAimController::GetTargetLastVisibleLocation(
    NiPoint3 &arLocation) const {
  bool found = false;
  if (!hTarget || (pCombatController && pCombatController->hTarget == hTarget)) {
    CombatState *state = pCombatController->pCombatState;
    if (!IsStale(state->fLastVisibleTimeStamp)) {
      arLocation = state->lastVisibleLocation;
      found = true;
    }
  } else {
    ActorRef spattacker(GetAttacker());
    Actor *held = spattacker.held;
    Actor *attacker = spattacker.actor;
    {
      CombatTargetPtr sptarget(GetTarget());
      if (attacker && sptarget.ref) {
        DetectionState *state = attacker->RequestDetectionState(
            sptarget.pActor, DETECTION_PRIORITY_COMBAT);
        if (!sptarget.pActor || (state && !IsStale(state->fLastSeenTime))) {
          arLocation = state ? state->location : sptarget.ref->location;
          found = true;
        }
      }
      if (sptarget.held) {
        sptarget.held->handle.release();
        held = spattacker.held;
      }
    }
    if (held)
      held->handle.release();
  }
  return found;
}
}   // namespace f4m_140ff01f0

// @f4 0x140ff0a70
// CombatAimController::TargetChanged   combataimcontroller.cpp:183
namespace f4m_140ff0a80 {
class Owner {
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual void Slot9() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void OnFlagsCleared() = 0;

    uint8_t pad8[0x1c];
    int32_t activeCount;
    uint8_t pad28[0xc];
    uint32_t flags;
};

void CombatAimController_TargetChanged(Owner* self)
{
    if (self->activeCount != 0)
        return;

    uint32_t value = self->flags;
    if ((static_cast<uint8_t>(~(value >> 1)) & 1) == 0)
        return;

    uint32_t& flagsRef = self->flags;
    flagsRef = value & 0xffffffdf;
    self->OnFlagsCleared();
}
}   // namespace f4m_140ff0a80

// @f4 0x140ff0aa0
// CombatAimController::Register   combataimcontroller.cpp:194
namespace f4m_140ff0ab0 {
class ForwardTarget;

// src: reasoned layout from this function: the owner (a target at +0x10)
struct ForwardOwner {
    uint8_t unk00[0x10];
    ForwardTarget* target;   // 10
};

void CombatController_AddAimController(ForwardTarget* target, ForwardOwner* owner);   // the target's handling of the owner

// src: the function's name is not known. Passes the owner to its +0x10 target (CombatController_AddAimController) when it has one.
void CombatAimController_Register(ForwardOwner* owner)
{
    if (owner->target) {
        CombatController_AddAimController(owner->target, owner);
    }
}
}   // namespace f4m_140ff0ab0

// @f4 0x140ff0ac0
// CombatAimController::Unregister   combataimcontroller.cpp:201
namespace f4m_140ff0ad0 {
class ForwardTarget;

// src: reasoned layout from this function: the owner (a target at +0x10)
struct ForwardOwner {
    uint8_t unk00[0x10];
    ForwardTarget* target;   // 10
};

void CombatController_RemoveAimController(ForwardTarget* target, ForwardOwner* owner);   // the target's handling of the owner

// src: the function's name is not known. Passes the owner to its +0x10 target (CombatController_RemoveAimController) when it has one.
void CombatAimController_Unregister(ForwardOwner* owner)
{
    if (owner->target) {
        CombatController_RemoveAimController(owner->target, owner);
    }
}
}   // namespace f4m_140ff0ad0

// @f4 0x140ff0ae0
// CombatAimController::Clone   combataimcontroller.cpp:108
namespace f4m_140ff0af0 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState) throw();

// The engine's heap, set up on first use.
inline MemoryManager* GetMemoryManager() throw()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

// How many counted objects exist.
extern long NiRefObject_ms_uiObjects;

// The base of the engine's counted objects.  src: RTTI; member names from Gamebryo
class NiRefObject {
public:
    NiRefObject() throw() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject() throw();

    void* operator new(size_t size) throw() { return GetMemoryManager()->Allocate(size, 0, false); }

    uint32_t m_uiRefCount;
};

class CombatController;
class CombatAimController;
void CombatController_AddAimController(CombatController* controller, CombatAimController* aimController) throw();

// Decides where an actor in combat aims.  src: RTTI
class CombatAimController : public NiRefObject {
public:
    CombatAimController(const CombatAimController& other) throw()
        : combatController(other.combatController),
          aimLocation(other.aimLocation),
          target(other.target),
          priority(other.priority),
          currentPriority(other.currentPriority),
          ownerID(other.ownerID),
          flags(other.flags),
          updateTimer(other.updateTimer)
    {
    }

    CombatAimController* CombatAimController_Clone();

    CombatController* combatController;
    NiPoint3 aimLocation;
    uint32_t target;
    uint32_t priority;
    uint32_t currentPriority;
    uint32_t ownerID;
    uint32_t flags;
    uint64_t updateTimer;
};

// Makes a copy of this controller and registers it with the same combat controller.
CombatAimController* CombatAimController::CombatAimController_Clone()
{
    CombatAimController* clone = new CombatAimController(*this);
    if (clone->combatController) {
        CombatController_AddAimController(clone->combatController, clone);
    }
    return clone;
}
}   // namespace f4m_140ff0af0

// @f4 0x140ff0bc0
// CombatAimController::SaveGame   combataimcontroller.cpp:482
namespace f4m_140ff0bd0 {
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: PC_PDB_2019
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

// src: PC_PDB_2019 (BSHandleRefObject; vtable slots from the code)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits count them)
    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;              // 08
};

// src: PC_PDB_2019
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PC_PDB_2019
class Actor : public TESObjectREFR
{
};

class HandleManager;

// src: PC_PDB_2019 (NiPointer<T>; released explicitly here)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: symbol map (BSPointerHandleManagerInterface<T, HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arPointer);
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// src: reasoned name (a looked-up pointer that holds one handle reference)
template <class T>
struct HandlePointer
{
    T* m_pointer;
};

// src: reasoned name (resolves a handle to a counted pointer)
template <class T>
inline HandlePointer<T> LookupHandle(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle)
{
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > handle = arHandle;
    NiPointer<T> sppointer;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, sppointer);
    HandlePointer<T> result;
    result.m_pointer = sppointer.m_pObject;
    return result;
}

// src: PC_PDB_2019
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* apForm, uint32_t auiFlags);
    void SaveDataEndian(const void* apData, uint32_t auiSize, uint32_t auiElementSize, uint32_t auiFlags);

    // writes count copies of a value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& aValue, uint32_t auiCount = 1)
    {
        for (uint32_t i = 0; i < auiCount; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&aValue, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(aValue);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T aValue)
    {
        const uint32_t uiSize = m_size + sizeof(T);
        if (uiSize > m_capacity)
            ExpandBuffer(uiSize);
        *(T*)(m_buffer + m_size) = aValue;
        m_size = uiSize;
    }

protected:
    void ExpandBuffer(uint32_t auiSize);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019
class NiPoint3
{
public:
    NiPoint3(const NiPoint3& arPoint) : x(arPoint.x), y(arPoint.y), z(arPoint.z) {}
    NiPoint3& operator=(const NiPoint3& arPoint) { x = arPoint.x; y = arPoint.y; z = arPoint.z; return *this; }

    float x, y, z;
};

// src: PC_PDB_2019 (CombatObject)
class CombatObject
{
public:
    virtual ~CombatObject();
    virtual void vf01();
    virtual void vf02();
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    uint32_t uiRefCount;        // 08
};

class CombatObjectSaveLoadManager;
class BGSLoadGameBuffer;
class CombatController;

// src: symbol map (CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>)
template <class T, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public T
{
public:
    virtual void SaveGame(SaveBuffer* apSaveGameBuffer) const;
};

// src: symbol map (CombatFlagsT<int>)
template <class T>
class CombatFlagsT
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    T iFlags;
};

// src: PC_PDB_2019
class AITimer
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    float fTimer;
};

// src: PC_PDB_2019
class CombatAimControllerBase : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>
{
};

// src: PC_PDB_2019
class CombatAimController : public CombatAimControllerBase
{
public:
    // src: PC_PDB_2019
    enum PRIORITY
    {
        PRIORITY_NONE = 0,
    };

    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    CombatController* pCombatController;    // 10
    NiPoint3 AimLocation;                   // 18
    ObjectRefHandle hTarget;                // 24
    PRIORITY ePriority;                     // 28
    PRIORITY eCurrentPriority;              // 2c
    uint32_t uiOwnerID;                     // 30
    CombatFlagsT<int> Flags;                // 34
    AITimer UpdateTimer;                    // 38
};

// src: PC_PDB_2019 0x140ff0bd0
void CombatAimController::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->Write(AimLocation);
    HandlePointer<TESObjectREFR> sptarget = LookupHandle(hTarget);
    apSaveGameBuffer->SaveFormID(sptarget.m_pointer, 0);
    if (sptarget.m_pointer)
        sptarget.m_pointer->DecRefHandle();
    apSaveGameBuffer->SaveDataEndian(&ePriority, 4, 4, 0);
    apSaveGameBuffer->SaveDataEndian(&eCurrentPriority, 4, 4, 0);
    apSaveGameBuffer->Write(uiOwnerID);
    Flags.SaveGame(apSaveGameBuffer);
    UpdateTimer.SaveGame(apSaveGameBuffer);
}
}   // namespace f4m_140ff0bd0

// @f4 0x140ff0d30
// CombatAimController::LoadGame   combataimcontroller.cpp:498
namespace f4m_140ff0d40 {
struct SaveStream;
struct Component;

void CombatObjectT_LoadGame(Component* component, SaveStream* stream);
void BGSLoadGameBuffer_LoadDataEndian(SaveStream* stream, void* destination, uint32_t size, uint32_t alignment);
void BGSLoadGameBuffer_LoadFormID(SaveStream* stream, void* destination);
void CombatFlagsT_LoadGame(void* member, SaveStream* stream);
void AITimer_LoadGame(void* member, SaveStream* stream);

struct Component
{
    void* vtable;
    void* unknown08;
    void* cleared10;
    uint8_t position[12];
    uint32_t unknown24;
    uint32_t value28;
    uint32_t value2c;
    uint32_t value30;
    uint32_t member34;
    uint32_t member38;

    void CombatAimController_LoadGame(SaveStream* stream);
};

// Reads the component's saved fields from the stream.
void Component::CombatAimController_LoadGame(SaveStream* stream)
{
    CombatObjectT_LoadGame(this, stream);
    cleared10 = 0;
    BGSLoadGameBuffer_LoadDataEndian(stream, position, 12, 4);
    BGSLoadGameBuffer_LoadFormID(stream, &unknown24);
    BGSLoadGameBuffer_LoadDataEndian(stream, &value28, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(stream, &value2c, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(stream, &value30, 4, 4);
    CombatFlagsT_LoadGame(&member34, stream);
    AITimer_LoadGame(&member38, stream);
}
}   // namespace f4m_140ff0d40

// @f4 0x140ff0de0
// CombatAimController::FinishLoadGame   combataimcontroller.cpp:110
namespace f4m_140ff0df0 {
class CombatAimController;

// src: RTTI (slot 16 of CombatAimController's vtable, shared with 4 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void CombatAimController_FinishLoadGame(CombatAimController* object)
{
}
}   // namespace f4m_140ff0df0

// @f4 0x140ff0df0
// CombatAimController::GetObjectType   combataimcontroller.cpp:109
namespace f4m_140ff0e00 {
extern uint32_t DAT_145ad7274;
extern const char DAT_142d59230[];
extern uint32_t DAT_145ad7270;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatAimController_GetObjectType()
{
    if ((DAT_145ad7274 & 1) == 0) {
        DAT_145ad7274 |= 1;
        DAT_145ad7270 = CombatObjectBase_GenerateClassType(DAT_142d59230);
    }
    return DAT_145ad7270;
}
}   // namespace f4m_140ff0e00

// @f4 0x140ff0e30
// CombatTrackTargetAimController::CombatTrackTargetAimController   combataimcontroller.cpp:584
namespace f4m_140ff0e40 {
// The derived class's vtable.  src: RTTI (??_7CombatTrackTargetAimController@@6B@)
extern "C" uint8_t DAT_142d59258[];

// Initialises the aim controller base.  src: reasoned name
extern "C" void CombatAimController_ctor(void* self, void* owner, int32_t mode);

// A combat aim controller that tracks a target: the value at 0x40 and the flag at 0x44.
// src: RTTI
struct CombatTrackTargetAimController {
    void* vtable;           // 0x00
    uint8_t pad008[0x38];   // 0x08
    float value;            // 0x40
    uint8_t enabled;        // 0x44
};

// Builds the tracking aim controller.  src: reasoned name
CombatTrackTargetAimController* CombatTrackTargetAimController_ctor(CombatTrackTargetAimController* self, void* owner,
                                              int32_t mode, float value, uint8_t enabled)
{
    CombatAimController_ctor(self, owner, mode);
    self->vtable = DAT_142d59258;
    self->value = value;
    self->enabled = enabled;
    return self;
}
}   // namespace f4m_140ff0e40

// @f4 0x140ff11b0
// CombatTrackTargetAimController::Clone   combataimcontroller.cpp:111
namespace f4m_140ff11c0 {
class MemoryManager;
class AimControllerOwner;
class CombatTrackTargetAimController;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern volatile long NiRefObject_ms_uiObjects;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void CombatController_AddAimController(AimControllerOwner* owner, CombatTrackTargetAimController* controller);

class NiRefObject {
public:
    NiRefObject(const NiRefObject&) : referenceCount(0)
    {
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    }

    virtual ~NiRefObject();

private:
    uint32_t referenceCount;
};

class CombatAimController : public NiRefObject {
public:
    CombatAimController(const CombatAimController& other)
        : NiRefObject(other), owner(other.owner), unknown18(other.unknown18), unknown1c(other.unknown1c),
          unknown20(other.unknown20), unknown24(other.unknown24), unknown28(other.unknown28),
          unknown2c(other.unknown2c), unknown30(other.unknown30), unknown34(other.unknown34),
          unknown38(other.unknown38)
    {}

protected:
    AimControllerOwner* owner;

private:
    uint32_t unknown18;
    uint32_t unknown1c;
    uint32_t unknown20;
    uint32_t unknown24;
    uint32_t unknown28;
    uint32_t unknown2c;
    uint32_t unknown30;
    uint32_t unknown34;
    const void* unknown38;
};

class CombatTrackTargetAimController : public CombatAimController {
public:
    CombatTrackTargetAimController(const CombatTrackTargetAimController& other)
        : CombatAimController(other), unknown40(other.unknown40), unknown44(other.unknown44)
    {}

    virtual CombatTrackTargetAimController* Clone();

private:
    uint32_t unknown40;
    bool unknown44;
};

// src: RTTI (owning class); reasoned name from copying the controller and registering the result.
CombatTrackTargetAimController* CombatTrackTargetAimController::Clone()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    void* storage = MemoryManager_Allocate(&DAT_1438cc980, sizeof(*this), 0, false);
    CombatTrackTargetAimController* clone = storage ? ::new (storage) CombatTrackTargetAimController(*this) : nullptr;
    if (clone->owner) {
        CombatController_AddAimController(clone->owner, clone);
    }
    return clone;
}
}   // namespace f4m_140ff11c0

// @f4 0x140ff12a0
// CombatTrackTargetAimController::SaveGame   combataimcontroller.cpp:626
namespace f4m_140ff12b0 {
// src: reasoned layout from these functions: the save buffer (data at +8, capacity at +0x10, size at +0x14)
struct AimControllerSaveBuffer {
    void* vtable;
    char* data;         // 08
    uint32_t capacity;  // 10
    uint32_t size;      // 14
};

void BGSSaveGameBuffer_ExpandBuffer(AimControllerSaveBuffer* buffer, uint32_t size);  // grows the buffer to at least the size

// src: reasoned name: appends one value to the buffer, growing it first when needed
template <class T>
inline void AimControllerWrite(AimControllerSaveBuffer* buffer, T value)
{
    uint32_t size = buffer->size + sizeof(T);
    if (size > buffer->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(buffer, size);
    }
    *reinterpret_cast<T*>(buffer->data + buffer->size) = value;
    buffer->size = size;
}

// src: RTTI (.?AVCombatTrackTargetAimController@@, a CombatAimController); fields from this function
struct TrackTargetAimControllerSaveView {
    uint8_t unk00[0x40];
    float unk40;   // 40
    bool unk44;    // 44
};

void CombatAimController_SaveGame(TrackTargetAimControllerSaveView* controller, AimControllerSaveBuffer* buffer);  // the base controller's save

// src: RTTI (slot 3 of CombatTrackTargetAimController's vtable); the function's name is not known. Saves the base
// controller, then its float at +0x40 and its flag at +0x44.
void CombatTrackTargetAimController_SaveGame(TrackTargetAimControllerSaveView* controller, AimControllerSaveBuffer* buffer)
{
    CombatAimController_SaveGame(controller, buffer);
    AimControllerWrite(buffer, controller->unk40);
    AimControllerWrite(buffer, controller->unk44);
}
}   // namespace f4m_140ff12b0

// @f4 0x140ff1330
// CombatTrackTargetAimController::LoadGame   combataimcontroller.cpp:636
namespace f4m_140ff1340 {
struct Object;

struct Member40_Object
{
	char data[0x4];
};

struct Member44_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x40];
	Member40_Object k40;
	Member44_Object k44;
};

void CombatAimController_LoadGame();
void BGSLoadGameBuffer_LoadDataEndian(unsigned __int64, void*, unsigned int, unsigned int);

void CombatTrackTargetAimController_LoadGame(Object* apThis, unsigned __int64 auiArg1)
{
	CombatAimController_LoadGame();
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->k40, 4, 4);
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->k44, 1, 1);
}
}   // namespace f4m_140ff1340

// @f4 0x140ff1380
// CombatTrackTargetAimController::GetObjectType   combataimcontroller.cpp:112
namespace f4m_140ff1390 {
extern uint32_t DAT_145ad727c;
extern const char DAT_142d592e0[];
extern uint32_t DAT_145ad7278;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatTrackTargetAimController_GetObjectType()
{
    if ((DAT_145ad727c & 1) == 0) {
        DAT_145ad727c |= 1;
        DAT_145ad7278 = CombatObjectBase_GenerateClassType(DAT_142d592e0);
    }
    return DAT_145ad7278;
}
}   // namespace f4m_140ff1390

// @f4 0x140ff13c0
// CombatMeleeAimController::CombatMeleeAimController   combataimcontroller.cpp:669
namespace f4m_140ff13d0 {
class CombatController;

extern uint8_t DAT_142d59308[];
void CombatAimController_ctor(void* apThis, CombatController* apCombatController, uint32_t aePriority);

class CombatMeleeAimController {
public:
    uint64_t reserved0;
    uint64_t reserved1;
    uint64_t reserved2;
    uint64_t reserved3;
    uint64_t reserved4;
    uint64_t reserved5;
    uint32_t reserved6;
    uint32_t uiFlags;
    uint32_t reserved7;
    uint32_t reserved8;
    float fMaxDistance;
    uint8_t bFlag;
    uint8_t pad45[0x3];
    float fMinDistance;

    CombatMeleeAimController* CombatMeleeAimController_ctor(CombatController* apCombatController, uint32_t aePriority, float afMinDistance, float afMaxDistance);
};

CombatMeleeAimController* CombatMeleeAimController::CombatMeleeAimController_ctor(CombatController* apCombatController, uint32_t aePriority, float afMinDistance, float afMaxDistance)
{
    CombatAimController_ctor(this, apCombatController, aePriority);
    bFlag = 0;
    fMinDistance = afMinDistance;
    fMaxDistance = afMaxDistance;
    ((void**)this)[0] = DAT_142d59308;
    uiFlags |= 0x804u;
    return this;
}
}   // namespace f4m_140ff13d0

// @f4 0x140ff1630
// CombatMeleeAimController::CheckAim   combataimcontroller.cpp:706
namespace f4m_140ff1640 {
// src: modding community (BSHandleRefObject: reference count in the low 10 bits at +8, DeleteThis is vtable slot 1)
class MeleeHandleRefObject {
public:
    virtual ~MeleeHandleRefObject();
    virtual void DeleteThis();

    volatile long handleRefCount;  // 08
};

// src: modding community (TESObjectREFR: its BSHandleRefObject base at +0x20)
struct MeleeReference {
    uint8_t unk00[0x20];
    MeleeHandleRefObject handleRef;  // 20
};

// src: reasoned layout from CombatTargetPtr_ctor: the target (a held reference, then two plain pointers)
struct MeleeTarget {
    MeleeReference* held;      // 00 (holds a handle reference)
    MeleeReference* actor;     // 08
    MeleeReference* other;     // 10

    // src: modding community (the held reference released by hand)
    void Release() throw()
    {
        if (held) {
            MeleeHandleRefObject* ref = &held->handleRef;
            if ((_InterlockedDecrement(&ref->handleRefCount) & 0x3FF) == 0) {
                ref->DeleteThis();
            }
        }
    }
};

// src: reasoned layout from CombatAimController_GetTarget: the 0x20-byte value it fills
struct MeleeTargetData {
    uint8_t unk00[0x20];
};

// src: RTTI (.?AVCombatMeleeAimController@@, a CombatAimController); slot 8 does the work
class CombatMeleeAimControllerView {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual bool v08(void* argument, void* actorData);
};

MeleeTargetData* CombatAimController_GetTarget(CombatMeleeAimControllerView* controller, MeleeTargetData* data) throw();  // fills the target data; returns it
void CombatTargetPtr_ctor(MeleeTarget* target, MeleeTargetData* data) throw();                                     // builds the target from it

// src: RTTI (slot 9 of CombatMeleeAimController's vtable); the function's name is not known. Builds the current
// target and, when it has an actor, returns slot 8's answer for the actor's data at +0xD0; true otherwise.
bool CombatMeleeAimController_CheckAim(CombatMeleeAimControllerView* controller, void* argument)
{
    MeleeTargetData data;
    MeleeTarget target;
    CombatTargetPtr_ctor(&target, CombatAimController_GetTarget(controller, &data));
    bool result;
    if (target.actor) {
        result = controller->v08(argument, reinterpret_cast<char*>(target.actor) + 0xd0);
    } else {
        result = true;
    }
    target.Release();
    return result;
}
}   // namespace f4m_140ff1640

// @f4 0x140ff16c0
// CombatMeleeAimController::CheckAim   combataimcontroller.cpp:717
#pragma push_macro("hNull")
namespace f4m_140ff16d0 {
// src: PDB 1.10.155
class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3 &operator=(const NiPoint3 &arOther)
	{
		x = arOther.x;
		y = arOther.y;
		z = arOther.z;
		return *this;
	}
};

// src: PDB 1.10.155
class BSHandleRefObject : public NiRefObject
{
public:
	enum
	{
		kMask_RefCount = 0x3FF
	};

	void DecRefHandle()
	{
		if ((_InterlockedDecrement((long *)&m_uiRefCount) & kMask_RefCount) == 0)
			DeleteThis();
	}
};

// src: PDB 1.10.155
class TESObjectREFR
{
public:
	unsigned char unk00[0x20];
	BSHandleRefObject refObject;	// +20
};

// src: PDB 1.10.155
class Actor : public TESObjectREFR
{
public:
	void DecRefHandle()
	{
		refObject.DecRefHandle();
	}
};

// src: PDB 1.10.155
template <unsigned int INDEX_BITS, unsigned int FLAG_BITS>
class BSUntypedPointerHandle
{
public:
	unsigned int iBits;	// +00

	BSUntypedPointerHandle() : iBits(0)
	{
	}

	BSUntypedPointerHandle(const BSUntypedPointerHandle &arOther) : iBits(arOther.iBits)	// src: F4SE
	{
	}

	BSUntypedPointerHandle &operator=(const BSUntypedPointerHandle &arOther)	// src: F4SE
	{
		iBits = arOther.iBits;
		return *this;
	}
};

// src: PDB 1.10.155
template <class T, class HANDLE = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public BSUntypedPointerHandle<21, 5>
{
};

// src: PDB 1.10.155
template <class T>
class NiPointer
{
public:
	T *m_pObject;	// +00

	NiPointer() : m_pObject(NULL) {}
};

// src: PDB 1.10.155
class CombatHandlePtrProxy
{
public:
	Actor *pObject;			// +00
	BSPointerHandle<Actor> hObject;	// +08

	CombatHandlePtrProxy() : pObject(NULL)
	{
	}
};

// src: PDB 1.10.155
class CombatHandlePtr
{
public:
	NiPointer<Actor> spObject;	// +00
	Actor *pObject;			// +08
};

// src: PDB 1.10.155
class CombatController
{
public:
	unsigned char unk00[0x68];
	BSPointerHandle<Actor> hAttacker;	// +68
	unsigned char unk6C[0x178 - 0x6C];
	NiPointer<Actor> spCachedAttacker;	// +178
};

extern unsigned char BSUntypedPointerHandle_hNull[];

// BSUntypedPointerHandle<21,5>::hNull  // src: PDB 1.10.155
#define hNull (*(const BSUntypedPointerHandle<21, 5> *)BSUntypedPointerHandle_hNull)

// src: PDB 1.10.155
class CombatAimController
{
public:
	void *vtable;				// +00
	unsigned int m_uiRefCount;		// +08
	unsigned char unk0C[0x10 - 0x0C];	// +0C
	CombatController *pCombatController;	// +10

	CombatHandlePtrProxy GetAttacker() const
	{
		CombatHandlePtrProxy result;
		result.pObject = NULL;
		result.hObject.iBits = 0;
		if (pCombatController != NULL)
		{
			BSPointerHandle<Actor> hAttacker = pCombatController->hAttacker;
			result.pObject = pCombatController->spCachedAttacker.m_pObject;
			result.hObject.iBits = (result.pObject != NULL ? hNull : hAttacker).iBits;
		}
		return result;
	}
};

// src: PDB 1.10.155
class CombatMeleeAimController : public CombatAimController
{
public:
	unsigned char unk18[0x48 - 0x18];
	float fMinDistance;	// +48

	bool CheckAim(const NiPoint3 &arLocation, const NiPoint3 &arTargetLocation);
};

// src: PDB 1.10.155
class HandleManager
{
};

// src: PDB 1.10.155
template <class T, class HANDLE>
class BSPointerHandleManagerInterface
{
public:
	static bool GetSmartPointer(const BSPointerHandle<T> &ahHandle, NiPointer<T> &aspObject);
};

// src: PDB 1.10.155
class CombatUtilities
{
public:
	static bool CheckStraightPathNavmesh(TESObjectREFR *apObject, const NiPoint3 &arLocation, NiPoint3 &arTargetLocation, float afDistance);
};

// src: PC_PDB_2019 0x140ff16d0
bool CombatMeleeAimController::CheckAim(const NiPoint3 &arLocation, const NiPoint3 &arTargetLocation)
{
	bool bResult = true;
	Actor *pSmartObject = NULL;

	CombatController *pController = pCombatController;
	CombatHandlePtrProxy hProxy = pController != NULL ? GetAttacker() : CombatHandlePtrProxy();

	CombatHandlePtr spattacker;
	if (hProxy.hObject.iBits != 0)
	{
		BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hProxy.hObject, spattacker.spObject);
		pSmartObject = spattacker.spObject.m_pObject;
		spattacker.pObject = pSmartObject;
	}
	else
	{
		spattacker.pObject = hProxy.pObject;
	}

	if (spattacker.pObject != NULL)
	{
		NiPoint3 targetLocation;
		targetLocation = arTargetLocation;
		bResult = CombatUtilities::CheckStraightPathNavmesh(spattacker.pObject, arLocation, targetLocation, -1.0f);
	}
	if (pSmartObject != NULL)
		pSmartObject->DecRefHandle();
	return bResult;
}
}   // namespace f4m_140ff16d0
#pragma pop_macro("hNull")

// @f4 0x140ff17e0
// CombatMeleeAimController::Clone   combataimcontroller.cpp:113
namespace f4m_140ff17f0 {
struct Object;
struct Object2;

extern "C" void CombatController_AddAimController(void*, Object*);
extern "C" void* MemoryManager_Allocate(void*, uint64_t, uint32_t, bool);
extern "C" void MemoryManager_UpdateInitState(void*, void*);

extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980[];
extern "C" long NiRefObject_ms_uiObjects;
extern "C" unsigned char DAT_142c4cc38[];
extern "C" unsigned char DAT_142d591a8[];
extern "C" unsigned char DAT_142d59258[];
extern "C" unsigned char DAT_142d59308[];

struct Object
{
    void* m0;
    int m8;
    uint8_t padc[0x4];
    void* m10;
    int m18;
    int m1c;
    int m20;
    int m24;
    int m28;
    int m2c;
    int m30;
    int m34;
    void* m38;
    int m40;
    uint8_t m44;
    uint8_t pad45[0x3];
    int m48;
};

struct Object2
{
    uint8_t pad0[0x10];
    void* m10;
    int m18;
    int m1c;
    int m20;
    int m24;
    int m28;
    int m2c;
    int m30;
    int m34;
    void* m38;
    int m40;
    uint8_t m44;
    uint8_t pad45[0x3];
    int m48;
};

Object* CombatMeleeAimController_Clone(Object2* apArg1)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

    Object* clone = (Object*)MemoryManager_Allocate(DAT_1438cc980, 0x50, 0, false);
    Object* result;

    if (clone != 0)
    {
        clone->m0 = DAT_142c4cc38;
        clone->m8 = 0;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
        clone->m0 = DAT_142d591a8;
        clone->m10 = apArg1->m10;
        clone->m18 = apArg1->m18;
        clone->m1c = apArg1->m1c;
        clone->m20 = apArg1->m20;
        clone->m24 = apArg1->m24;
        clone->m28 = apArg1->m28;
        clone->m2c = apArg1->m2c;
        clone->m30 = apArg1->m30;
        clone->m34 = apArg1->m34;
        clone->m38 = apArg1->m38;
        clone->m0 = DAT_142d59258;
        clone->m40 = apArg1->m40;
        clone->m44 = apArg1->m44;
        clone->m0 = DAT_142d59308;
        clone->m48 = apArg1->m48;
        result = clone;
    }
    else
    {
        result = 0;
    }

    if (result->m10 != 0)
        CombatController_AddAimController(result->m10, result);

    return result;
}
}   // namespace f4m_140ff17f0

// @f4 0x140ff18e0
// CombatMeleeAimController::SaveGame   combataimcontroller.cpp:733
namespace f4m_140ff18f0 {
extern "C" void CombatTrackTargetAimController_SaveGame(void* self);
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t count);

struct Cls_140ff18f0 {
    uint8_t unk00[0x48];
    float f48;
};

struct Buf_140ff18f0 {
    uint8_t unk00[8];
    void* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" void CombatMeleeAimController_SaveGame(Cls_140ff18f0* self, Buf_140ff18f0* buf)
{
    CombatTrackTargetAimController_SaveGame(self);
    float value = self->f48;
    uint32_t newSize = buf->size + 4;
    if (newSize > buf->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(buf, newSize);
    }
    uint32_t index = buf->size;
    *reinterpret_cast<float*>(static_cast<uint8_t*>(buf->data) + index) = value;
    buf->size = newSize;
}
}   // namespace f4m_140ff18f0

// @f4 0x140ff1940
// CombatMeleeAimController::LoadGame   combataimcontroller.cpp:742
namespace f4m_140ff1950 {
struct Object;

struct Member40_Object
{
	char data[0x4];
};

struct Member44_Object
{
	char data[0x4];
};

struct Member48_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x40];
	Member40_Object k40;
	Member44_Object k44;
	Member48_Object k48;
};

void CombatAimController_LoadGame();
void BGSLoadGameBuffer_LoadDataEndian(unsigned __int64, void*, unsigned int, unsigned int);

void CombatMeleeAimController_LoadGame(Object* apThis, unsigned __int64 auiArg1)
{
	CombatAimController_LoadGame();
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->k40, 4, 4);
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->k44, 1, 1);
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->k48, 4, 4);
}
}   // namespace f4m_140ff1950

// @f4 0x140ff19b0
// CombatMeleeAimController::GetObjectType   combataimcontroller.cpp:114
namespace f4m_140ff19c0 {
extern uint32_t DAT_145ad7284;
extern const char DAT_142d59390[];
extern uint32_t DAT_145ad7280;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatMeleeAimController_GetObjectType()
{
    if ((DAT_145ad7284 & 1) == 0) {
        DAT_145ad7284 |= 1;
        DAT_145ad7280 = CombatObjectBase_GenerateClassType(DAT_142d59390);
    }
    return DAT_145ad7280;
}
}   // namespace f4m_140ff19c0

// @f4 0x140ff1f80
// CombatProjectileAimController::SetAim   combataimcontroller.cpp:823
namespace f4m_140ff1f90 {
// Three-component float vector (NiPoint3 layout).
struct Point3
{
    float x;
    float y;
    float z;

    Point3() {}
    Point3(float px, float py, float pz) : x(px), y(py), z(pz) {}

    Point3& operator=(const Point3& other)
    {
        memcpy(this, &other, sizeof(Point3));
        return *this;
    }

    Point3 operator+(const Point3& other) const { return Point3(x + other.x, y + other.y, z + other.z); }
};

// A countdown: how long it runs and how much of that has passed.
struct Countdown
{
    void Start(float length)
    {
        duration = length;
        elapsed = 0;
    }

    float duration;
    uint32_t elapsed;
};

// Moving object: target position, timer and state flags; relativeTarget offsets targets by origin.
struct MovingObject
{
    uint8_t headerData[0x18];
    Point3 target;     // 0x18
    uint8_t pad24[0x10];
    uint32_t flags;    // 0x34

    bool IsRelative() const { return (flags >> 6) & 1; }
    Countdown countdown;  // 0x38
    uint8_t pad40[0x58];
    Point3 origin;     // 0x98
};

extern float AITimer_fTimer;

// Stores the new target.
inline void SetTarget(MovingObject* object, const Point3& target)
{
    object->target = target;
}

// Sets the target (offset by the origin when relative), restarts the timer and marks the target pending.
void CombatProjectileAimController_SetAim(MovingObject* object, const Point3* position)
{
    Point3 target = object->IsRelative() ? object->origin + *position : Point3(position->x, position->y, position->z);
    SetTarget(object, target);
    object->countdown.Start(AITimer_fTimer);
    object->flags |= 1;
}
}   // namespace f4m_140ff1f90

// @f4 0x140ff2020
// CombatProjectileAimController::CheckRange   combataimcontroller.cpp:832
namespace f4m_140ff2030 {
struct NiPoint3
{
    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3 operator-(const NiPoint3& o) const { return NiPoint3(x - o.x, y - o.y, z - o.z); }
    float SqrLength() const { return x * x + y * y + z * z; }
    float GetSquaredDistance(const NiPoint3& pt) const
    {
        float dx = x - pt.x;
        float dy = y - pt.y;
        float dz = z - pt.z;
        return dx * dx + dy * dy + dz * dz;
    }
    float x, y, z;
};

struct NiPoint2
{
    float x, y;
};

struct CombatRange
{
    bool InRangeSquared(float distSq, float radius) const
    {
        float minDist = radius + fMin;
        float maxDist = radius + fMax;
        return distSq >= minDist * minDist && distSq <= maxDist * maxDist;
    }
    float fMin;     // 0xac
    float fMax;     // 0xb0
};

struct ActorData
{
    char pad00[0x1bc];
    float fRadius;          // 0x1bc
};

struct CombatActor
{
    char pad00[0x50];
    ActorData* pData;       // 0x50
};

class CombatAimController
{
public:
    virtual ~CombatAimController();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void UpdateAim();               // 0x68

    char pad08[8];
    CombatActor* pActor;                    // 0x10
    char pad18[0x20];
    float fTimeToUpdate;                    // 0x38
    char pad3c[4];
};

extern const float AITimer_fTimer;

class CombatProjectileAimController : public CombatAimController
{
public:
    bool CheckRange();

    void* pProjectile;                      // 0x40
    float fProjectileSpeed;                 // 0x48
    float fProjectileRadius;                // 0x4c
    float fProjectileDelay;                 // 0x50
    NiPoint3 AnticipatedLocation;           // 0x54
    NiPoint3 AnticipatedRotation;           // 0x60
    NiPoint2 AnticipatedAimAngles;          // 0x6c
    NiPoint3 AnticipatedFireLocation;       // 0x74
    NiPoint3 TargetLocation;                // 0x80
    NiPoint3 TargetLocationOffset;          // 0x8c
    NiPoint3 AimOffset;                     // 0x98
    float fImpactTime;                      // 0xa4
    float fFireTime;                        // 0xa8
    CombatRange Range;                      // 0xac
};

// src: PC_PDB_2019 0x140ff2030
bool CombatProjectileAimController::CheckRange()
{
    if (fTimeToUpdate < AITimer_fTimer)
        UpdateAim();
    float radius = pActor->pData->fRadius;
    float maxDist = radius + Range.fMax;
    float minDist = radius + Range.fMin;
    float distSq = AnticipatedLocation.GetSquaredDistance(TargetLocation);
    return distSq >= minDist * minDist && !(distSq > maxDist * maxDist);
}
}   // namespace f4m_140ff2030

// @f4 0x140ff20d0
// CombatProjectileAimController::CheckFiringArc   combataimcontroller.cpp:845
namespace f4m_140ff20e0 {
// CombatProjectileAimController_CheckFiringArc: per-frame update: refreshes the object when the global time has passed its
// next-refresh time, then advances the interpolated value toward its target scaled by the
// global rate.

extern float AITimer_fTimer;
extern float DEG_1_f;

struct InterpRange
{
    float ActorUtils_GetActorAimHeading(const void* a_bounds);
};

struct InterpValue
{
    void CombatUtilities_CheckFiringArc(void* a_target, float a_amount, float a_step);
};

class TimedInterpolator
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Refresh();

    void CombatProjectileAimController_CheckFiringArc(float a_delta);

    unsigned char pad08[0x10];
    unsigned char target[0x20];
    float nextRefresh;
    unsigned char pad3c[0x24];
    InterpRange range;
    unsigned char pad61[0xb];
    unsigned char bounds[0x8];
    InterpValue value;
};

void TimedInterpolator::CombatProjectileAimController_CheckFiringArc(float a_delta)
{
    if (AITimer_fTimer > nextRefresh) {
        Refresh();
    }
    float amount = range.ActorUtils_GetActorAimHeading(bounds);
    value.CombatUtilities_CheckFiringArc(target, amount, DEG_1_f * a_delta);
}
}   // namespace f4m_140ff20e0

// @f4 0x140ff2620
// CombatProjectileAimController::CheckAim   combataimcontroller.cpp:917
namespace f4m_140ff2630 {
extern const float DAT_142c48d68;

// A 3D point.
struct Point_140ff2630
{
    float x;
    float y;
    float z;
};

struct Object_140ff2630
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk0A();
    virtual void Handle(void* a, void* b, Point_140ff2630* point, void* data); // slot 11

    void CombatProjectileAimController_CheckAim(void* a, void* b);

    uint8_t pad08[0x78];
    uint8_t data[8]; // 0x80
};

void Object_140ff2630::CombatProjectileAimController_CheckAim(void* a, void* b)
{
    Point_140ff2630 point;
    point.x = 0.0f;
    point.y = 0.0f;
    point.z = DAT_142c48d68;
    Handle(a, b, &point, data);
}
}   // namespace f4m_140ff2630

// @f4 0x140ff2660
// CombatProjectileAimController::CheckAim   combataimcontroller.cpp:927
namespace f4m_140ff2670 {
// src: modding community (NiPoint3)
struct NiPoint3 {
    NiPoint3() {}
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    NiPoint3 operator+(const NiPoint3& other) const { return NiPoint3(x + other.x, y + other.y, z + other.z); }

    float x;
    float y;
    float z;
};

// src: RTTI (.?AVCombatProjectileAimController@@); fields from this function
class CombatProjectileAimController {
public:
    virtual ~CombatProjectileAimController();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void AimAt(void* a, void* b, const NiPoint3& limits, const NiPoint3& target);

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    uint32_t unk88;
    NiPoint3 aimOffset;  // 8C
};

// src: RTTI (slot 6 of CombatProjectileAimController's vtable) and a reasoned name. Aims at the given point shifted by
// the controller's aim offset, with no limit on the vertical spread.
void AimAtOffset(CombatProjectileAimController* controller, void* a, void* b, const NiPoint3& point)
{
    controller->AimAt(a, b, NiPoint3(0.0f, 0.0f, FLT_MAX), point + controller->aimOffset);
}
}   // namespace f4m_140ff2670

// @f4 0x140ff2e40
// CombatProjectileAimController::StartFiring   combataimcontroller.cpp:1041
namespace f4m_140ff2e50 {
// Tracked entry: a key part at 0x18 and state flags at 0x34.
struct TrackedEntry
{
    uint8_t headerData[0x18];
    uint8_t key[0x1c];  // 0x18
    uint32_t flags;     // 0x34

    void CombatProjectileAimController_StartFiring();
};

void CombatProjectileAimController_SetAim(TrackedEntry* entry, void* key);

// Marks the entry as removed (clears bit 8, sets bit 6) and processes its key.
void TrackedEntry::CombatProjectileAimController_StartFiring()
{
    flags &= ~0x100u;
    flags |= 0x40;
    CombatProjectileAimController_SetAim(this, key);
}
}   // namespace f4m_140ff2e50

// @f4 0x140ff2e60
// CombatProjectileAimController::StopFiring   combataimcontroller.cpp:1058
namespace f4m_140ff2e70 {
// Clears the flag word at +0x34.
// src: reasoned name

class FlagWordOwner
{
public:
    void Apply();

    char pad00[0x34];
    unsigned int m_flags;   // +0x34
};

void FlagWordOwner::Apply()
{
    m_flags &= 0xffffffbf;
}
}   // namespace f4m_140ff2e70

// @f4 0x140ff2fe0
// CombatProjectileAimController::CalculateFireLocation   combataimcontroller.cpp:1337
namespace f4m_140ff2ff0 {
extern void ActorUtils_ApplyActorRotation(uint64_t, uint64_t);
extern uint8_t CombatProjectileAimController_CalculateFireLocationOffset(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

uint8_t CombatProjectileAimController_CalculateFireLocation(uint64_t argument1, uint64_t argument2, uint64_t argument3, float *argument4, uint64_t argument5, uint64_t argument6, float *argument7)
{
  uint32_t value1;

  value1 = CombatProjectileAimController_CalculateFireLocationOffset(argument1, argument2, argument3, argument6, (uint64_t)argument7);
  ActorUtils_ApplyActorRotation(argument5, (uint64_t)argument7);
  *argument7 = *argument4 + *argument7;
  argument7[1] = argument4[1] + argument7[1];
  argument7[2] = argument4[2] + argument7[2];
  return value1;
}
}   // namespace f4m_140ff2ff0

// @f4 0x140ff3170
// CombatProjectileAimController::Clone   combataimcontroller.cpp:115
namespace f4m_140ff3180 {
class MemoryManager;
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once
extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVCombatProjectileAimController@@, a CombatAimController); fields from this function
struct CombatProjectileAimControllerView {
    uint8_t unk00[0x10];
    void* owner;   // 10 (told about the new copy)
};

CombatProjectileAimControllerView* CombatProjectileAimController_ctor(void* memory, CombatProjectileAimControllerView* other);  // the copy constructor; returns the object
void CombatController_AddAimController(void* owner, CombatProjectileAimControllerView* controller);                           // registers the copy with its owner

// src: RTTI (slot 15 of CombatProjectileAimController's vtable); the function's name is not known. Makes a copy of
// the controller on the engine heap (0xD0 bytes) and registers it with its owner at +0x10 when it has one.
CombatProjectileAimControllerView* CombatProjectileAimController_Clone(CombatProjectileAimControllerView* controller)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0xd0, 0, false);
    CombatProjectileAimControllerView* copy = memory ? CombatProjectileAimController_ctor(memory, controller) : 0;
    if (copy->owner) {
        CombatController_AddAimController(copy->owner, copy);
    }
    return copy;
}
}   // namespace f4m_140ff3180

// @f4 0x140ff31f0
// CombatProjectileAimController::SaveGame   combataimcontroller.cpp:1383
namespace f4m_140ff3200 {
class BGSSaveGameBuffer {
public:
  virtual ~BGSSaveGameBuffer();
  void SaveString(const char *, unsigned);
  void SaveFormID(const TESForm *apForm, unsigned aiUnusuedMetaDataArg);
  void SaveDataEndian(const void *apData, unsigned auiSize, unsigned auiElementSize, unsigned aiUnusuedMetaDataArg);
  void SaveData(const NiPoint3 *point, unsigned size) {
    if (size != sizeof(NiPoint3)) {
      SaveDataEndian(point, size, sizeof(NiPoint3), 0);
      return;
    }
    const float x = point->x, y = point->y, z = point->z;
    unsigned end = uiBufferPosition + size;
    if (end > uiBufferSize) ExpandBuffer(end);
    NiPoint3 *destination = reinterpret_cast<NiPoint3 *>(pBuffer + uiBufferPosition);
    destination->x = x;
    destination->y = y;
    destination->z = z;
    uiBufferPosition = end;
  }
  template <class T> void SaveData(const T *apData, unsigned auiSize, unsigned aiUnusuedMetaDataArg = 0) {
    if (auiSize == sizeof(T)) {
      T value = *apData;
      unsigned end = uiBufferPosition + sizeof(T);
      if (end > uiBufferSize)
        ExpandBuffer(end);
      *reinterpret_cast<T *>(pBuffer + uiBufferPosition) = value;
      uiBufferPosition = end;
    } else {
      SaveDataEndian(apData, auiSize, sizeof(T), aiUnusuedMetaDataArg);
    }
  }

protected:
  void ExpandBuffer(unsigned auiMinSize);

public:
  char *pBuffer;
  unsigned uiBufferSize;
  unsigned uiBufferPosition;
};

class BGSProjectile : public TESForm {};
class CombatRange {
    float minimum, maximum;
public:
    void SaveGame(BGSSaveGameBuffer *) const;
};
class AITimeStamp {
    float time;
public:
    void SaveGame(BGSSaveGameBuffer *) const;
};
struct NiPoint2 { float x, y; };
class NiAVObject;
class CombatAimController {
public:
    virtual void SaveGame(BGSSaveGameBuffer *) const;
    char controllerData[0x38];
};
class CombatProjectileAimController : public CombatAimController {
public:
    virtual void SaveGame(BGSSaveGameBuffer *) const;
    BGSProjectile *pProjectile;
    float fProjectileSpeed, fProjectileRadius, fProjectileDelay;
    NiPoint3 AnticipatedLocation, AnticipatedRotation;
    NiPoint2 AnticipatedAimAngles;
    NiPoint3 AnticipatedFireLocation, TargetLocation, TargetLocationOffset, AimOffset;
    float fImpactTime, fFireTime;
    CombatRange Range;
    float fAimVariance;
    NiAVObject *spFireNode;
    AITimeStamp fBlockedTimeStamp;
    BSFixedString FireNodeName;
};
extern const char *BSFixedString_QString(const BSFixedString *);

// src: PC_PDB_2019 0x140ff3200
void CombatProjectileAimController::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const
{
    CombatAimController::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveFormID(pProjectile, 0);
    apSaveGameBuffer->SaveData(&fProjectileSpeed, sizeof(fProjectileSpeed));
    apSaveGameBuffer->SaveData(&fProjectileRadius, sizeof(fProjectileRadius));
    apSaveGameBuffer->SaveData(&fProjectileDelay, sizeof(fProjectileDelay));
    apSaveGameBuffer->SaveData(&AnticipatedLocation, sizeof(AnticipatedLocation));
    apSaveGameBuffer->SaveData(&AnticipatedRotation, sizeof(AnticipatedRotation));
    apSaveGameBuffer->SaveData(&AnticipatedAimAngles, sizeof(AnticipatedAimAngles));
    apSaveGameBuffer->SaveData(&AnticipatedFireLocation, sizeof(AnticipatedFireLocation));
    apSaveGameBuffer->SaveData(&TargetLocation, sizeof(TargetLocation));
    apSaveGameBuffer->SaveData(&TargetLocationOffset, sizeof(TargetLocationOffset));
    apSaveGameBuffer->SaveData(&AimOffset, sizeof(AimOffset));
    apSaveGameBuffer->SaveData(&fAimVariance, sizeof(fAimVariance));
    apSaveGameBuffer->SaveData(&fImpactTime, sizeof(fImpactTime));
    apSaveGameBuffer->SaveData(&fFireTime, sizeof(fFireTime));
    Range.SaveGame(apSaveGameBuffer);
    fBlockedTimeStamp.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveString(BSFixedString_QString(&FireNodeName), 0);
}
}   // namespace f4m_140ff3200

// @f4 0x140ff3530
// CombatProjectileAimController::LoadGame   combataimcontroller.cpp:1408
namespace f4m_140ff3540 {
// src: checked FO4 field-buffer reference; target RTTI identifies BGSProjectile and TESForm. Full field order and widths independently mapped.
struct Buffer{void BGSLoadGameBuffer_LoadFormID_2(unsigned*);void BGSLoadGameBuffer_LoadDataEndian(void*,unsigned,unsigned);void BGSLoadGameBuffer_LoadStringA(void*);};class TESForm{public:virtual ~TESForm();};class BGSProjectile:public TESForm{};TESForm* TESForm_GetFormByNumericID(unsigned);
struct Point{float x,y,z;};struct Range{float first,last;void CombatRange_LoadGame(Buffer*);};struct Scalar{unsigned value;unsigned field4;void AITimeStamp_LoadGame(Buffer*);};
struct Owner{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;BGSProjectile* projectile;unsigned field48,field4c,field50;Point field54,field60;float field6c,field70;Point field74,field80,field8c,field98;unsigned fielda4,fielda8;Range fieldac;unsigned fieldb4;void* fieldb8;Scalar fieldc0;void* fieldc8;void CombatAimController_LoadGame(Buffer*);void CombatProjectileAimController_LoadGame(Buffer*);};
void Owner::CombatProjectileAimController_LoadGame(Buffer* b){CombatAimController_LoadGame(b);{unsigned id=0;b->BGSLoadGameBuffer_LoadFormID_2(&id);projectile=dynamic_cast<BGSProjectile*>(TESForm_GetFormByNumericID(id));}
b->BGSLoadGameBuffer_LoadDataEndian(&field48,4,4);b->BGSLoadGameBuffer_LoadDataEndian(&field4c,4,4);b->BGSLoadGameBuffer_LoadDataEndian(&field50,4,4);b->BGSLoadGameBuffer_LoadDataEndian(&field54,12,4);b->BGSLoadGameBuffer_LoadDataEndian(&field60,12,4);b->BGSLoadGameBuffer_LoadDataEndian(&field6c,8,4);b->BGSLoadGameBuffer_LoadDataEndian(&field74,12,4);b->BGSLoadGameBuffer_LoadDataEndian(&field80,12,4);b->BGSLoadGameBuffer_LoadDataEndian(&field8c,12,4);b->BGSLoadGameBuffer_LoadDataEndian(&field98,12,4);b->BGSLoadGameBuffer_LoadDataEndian(&fieldb4,4,4);b->BGSLoadGameBuffer_LoadDataEndian(&fielda4,4,4);b->BGSLoadGameBuffer_LoadDataEndian(&fielda8,4,4);fieldac.CombatRange_LoadGame(b);fieldc0.AITimeStamp_LoadGame(b);b->BGSLoadGameBuffer_LoadStringA(&fieldc8);}
}   // namespace f4m_140ff3540

// @f4 0x140ff36f0
// CombatProjectileAimController::FinishLoadGame   combataimcontroller.cpp:1433
namespace f4m_140ff3700 {
struct vc0 {
    virtual void s0();
    virtual __int64 s1();
};

struct HandleManager {
    uint8_t pad0[0x68]; // +0x0
    uint32_t count; // +0x68
    uint8_t pad1[0x10c]; // +0x6c
    void* volatile table; // +0x178
};

extern unsigned char QEmptyString_2_destroy_empty[];
extern unsigned char DAT_142c4bb83[];
extern unsigned char BSUntypedPointerHandle_hNull[];
extern unsigned char DAT_1458d4170[];
extern unsigned char DAT_1458d4178[];
extern unsigned char FixedStrings_strProjectileNode[];
extern "C" int atexit(void (*)());
__int64 BSPointerHandleManagerInterface_GetSmartPointer(__int64, __int64);
__int64 NiPointer_op_assign(__int64, __int64);
__int64 AIProcess_GetWeaponBone(__int64, __int64, __int64, int);
void BSFixedString_ctor(__int64, __int64);
void* BSUtilities_GetObjectByName(void*, void*, bool, bool);

__int64 CombatProjectileAimController_FinishLoadGame(__int64 a0)
{
    struct { __int64 q[8]; } lframe;
    unsigned int v1007;
    __int64 v1008;
    unsigned int v1009;
    __int64 v1010;
    __int64 v1011;
    __int64 v1039;
    HandleManager* v1040;
    __int64 v1041;
    unsigned int v1042;
    __int64 v1043;
    __int64 v1044;
    int v_lh0;
    __int64 v1045;
    __int64 v1046;
    unsigned int v1047;
    __int64 v1048;
    __int64 v1049;
    __int64 v1050;
    __int64 v1051;
    __int64 v1064;
    __int64 v1065;
    __int64 v1078;
    __int64 v1079;
    unsigned int v1080;
    __int64 v1081;
    __int64 v1082;
    __int64 v1087;
    unsigned int v1096;
    __int64 v1097;
    __int64 v1098;
    __int64 v1099;
    __int64 v1104;
    __int64 v1115;
    __int64 v1116;
    unsigned char v1128;
    __int64 v1129;
    __int64 v1130;
    unsigned int v1131;
    __int64 v1136;
    __int64 v1145;
    __int64 v1146;
    __int64 v1160;
    unsigned int v1161;
    __int64 v1163;
    unsigned char t1;
    __int64 t31;
    unsigned int t33;
    v1007 = (unsigned int)((int)(*(int*)DAT_1458d4178));
    v1008 = (__int64)((__int64)(a0));
    t1 = (unsigned char)((unsigned char)(v1007) & (unsigned char)1);
    if (t1 == (unsigned char)0) {
        v1009 = (unsigned int)(v1007 | (unsigned int)1);
        v1010 = (__int64)((__int64)DAT_142c4bb83);
        v1011 = (__int64)((__int64)DAT_1458d4170);
        *(int*)DAT_1458d4178 = (int)(v1009);
        BSFixedString_ctor((__int64)(v1011), (__int64)(v1010));
        atexit((void(*)())(uintptr_t)QEmptyString_2_destroy_empty);
    }
    v1039 = (__int64)((__int64)(*(__int64*)DAT_1458d4170));
    if ((__int64)*(__int64*)((char*)(v1008) + 200) != v1039) {
        v1040 = *(HandleManager**)((char*)(v1008) + 16);
        v1041 = (unsigned int)((unsigned int)0);
        if (v1040 != (__int64)0) {
            v1042 = (unsigned int)v1040->count;
            v1043 = (__int64)v1040->table;
            v1044 = (__int64)((__int64)BSUntypedPointerHandle_hNull);
            v_lh0 = (int)(v1042);
            v1045 = (__int64)((__int64)&v_lh0);
            v1046 = (__int64)((v1043 != (__int64)0) ? v1044 : v1045);
            *(__int64*)((char*)((__int64)&lframe) + 16) = (__int64)(v1043);
            v1047 = (unsigned int)(*(int*)((char*)(v1046)));
            *(int*)((char*)((__int64)&lframe) + 24) = (int)(v1047);
            v1048 = (__int64)((__int64)&lframe + (__int64)16);
        } else {
            *(__int64*)((char*)((__int64)&lframe) + 32) = (__int64)(v1041);
            *(int*)((char*)((__int64)&lframe) + 40) = (int)((unsigned int)(v1041));
            v1048 = (__int64)((__int64)&lframe + (__int64)32);
        }
        v1049 = (__int64)(*(__int64*)((char*)(v1048)));
        v1039 = (unsigned int)(*(int*)((char*)(v1048) + 8));
        *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1041);
        *(__int64*)((char*)((__int64)&lframe) + 48) = (__int64)(v1049);
        *(int*)((char*)((__int64)&lframe) + 56) = (int)((unsigned int)(v1039));
        if ((unsigned int)(v1039) != (unsigned int)0) {
            v1050 = (__int64)((__int64)&lframe);
            v1051 = (__int64)((__int64)&lframe + (__int64)56);
            v1039 = (__int64)BSPointerHandleManagerInterface_GetSmartPointer((__int64)(v1051), (__int64)(v1050));
            v1041 = (__int64)(*(__int64*)((char*)((__int64)&lframe)));
            v1049 = (__int64)(v1041);
            *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1041);
        } else {
            *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1049);
        }
        if (v1049 != (__int64)0) {
            if ((__int64)*(__int64*)((char*)(v1049) + 768) != (__int64)0) {
                v1064 = (__int64)(*(__int64*)((char*)(v1049)));
                v1065 = (__int64)(v1049);
                v1039 = (__int64)((__int64 (*)(__int64))(*(__int64*)((char*)(v1064) + 1120)))((__int64)(v1065));
                if (v1039 != (__int64)0) {
                    v1078 = (__int64)((__int64)(*(__int64*)FixedStrings_strProjectileNode));
                    if ((__int64)*(__int64*)((char*)(v1008) + 200) == v1078) {
                        v1079 = (__int64)(*(__int64*)((char*)(v1049)));
                        v1080 = (unsigned int)(*(unsigned char*)((char*)(v1008) + 48));
                        v1081 = (__int64)(v1049);
                        v1082 = (__int64)(*(__int64*)((char*)(v1049) + 768));
                        v1087 = (__int64)((__int64 (*)(__int64))(*(__int64*)((char*)(v1079) + 1296)))((__int64)(v1081));
                        v1096 = (unsigned int)(v1080);
                        v1097 = (__int64)(v1049);
                        v1098 = (__int64)(v1087);
                        v1099 = (__int64)(v1082);
                        v1104 = (__int64)AIProcess_GetWeaponBone((__int64)(v1099), (__int64)(v1097), (__int64)(v1098), (int)((int)(v1096)));
                        if (v1104 != (__int64)0) goto L140ff387e;
                    }
                    v1115 = (__int64)(*(__int64*)((char*)(v1049)));
                    v1116 = (__int64)(v1049);
                    v1104 = (__int64)((__int64 (*)(__int64))(*(__int64*)((char*)(v1115) + 1120)))((__int64)(v1116));
                    L140ff387e:;
                    v1128 = (unsigned char)((unsigned char)1);
                    v1129 = (__int64)(v1008 + (__int64)200);
                    v1130 = (__int64)(v1104);
                    v1131 = (unsigned int)(v1128);
                    v1136 = (__int64)BSUtilities_GetObjectByName((void*)(v1130), (void*)(v1129), true, true);
                    v1145 = (__int64)(v1008 + (__int64)184);
                    v1146 = (__int64)(v1136);
                    v1039 = (__int64)NiPointer_op_assign((__int64)(v1145), (__int64)(v1146));
                }
            }
        }
        if (v1041 != (__int64)0) {
            v1160 = (__int64)(v1041 + (__int64)32);
            v1161 = (unsigned int)((int)(-1));
            t31 = (__int64)((__int64)&*(int*)((char*)(v1160) + 8));
            v1039 = (__int64)(uint32_t)_InterlockedDecrement((long*)(t31));
            t33 = (unsigned int)((unsigned int)(v1039) & 1023);
            if (t33 == (unsigned int)0) {
                v1163 = (__int64)(*(__int64*)((char*)(v1160)));
                v1039 = (__int64)((vc0*)(v1160))->s1();
            }
        }
    }
    return (__int64)(v1039);
}
}   // namespace f4m_140ff3700

// @f4 0x140ff38e0
// CombatProjectileAimController::GetObjectType   combataimcontroller.cpp:116
namespace f4m_140ff38f0 {
extern uint32_t DAT_145ad728c;
extern const char DAT_142d59440[];
extern uint32_t DAT_145ad7288;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatProjectileAimController_GetObjectType()
{
    if ((DAT_145ad728c & 1) == 0) {
        DAT_145ad728c |= 1;
        DAT_145ad7288 = CombatObjectBase_GenerateClassType(DAT_142d59440);
    }
    return DAT_145ad7288;
}
}   // namespace f4m_140ff38f0

// @f4 0x140ff4690
// CombatProjectileAimController::CalculateAimOffset   combataimcontroller.cpp:1221
namespace f4m_140ff46a0 {
struct AimPoint {
  float x, y, z;
  AimPoint() {}
  AimPoint(float xx, float yy, float zz) : x(xx), y(yy), z(zz) {}
  AimPoint &operator=(const AimPoint &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  AimPoint operator-(const AimPoint &p) const {
    return AimPoint(x - p.x, y - p.y, z - p.z);
  }
  AimPoint operator*(float w) const { return AimPoint(x * w, y * w, z * w); }
  AimPoint &operator+=(const AimPoint &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  float lengthSquared() const { return x * x + y * y + z * z; }
};
struct Actor;
extern AimPoint NiPoint3_ZERO;
extern float DAT_1437224f0, DAT_1437224d8;
struct AimSetting {
  const void *type;
  float value;
};
extern AimSetting *DAT_1437b3610[];
extern unsigned BSRandom_UnsignedInt();
extern float BSRandom_Float(float, float);
extern AimPoint CombatUtilities_GetTargetAttackOffset(Actor *, int);
extern float Actor_GetWidth(Actor *);
struct ProjectileAim {
  char controller[0x34];
  unsigned flags;
  char targetData[0x3c];
  AimPoint origin, target;
  char trackingData[0xc];
  AimPoint offset;
  char varianceState[0x10];
  float variance;
  bool hasFlag(unsigned bit) const { return ((flags >> bit) & 1) != 0; }
};
void CombatProjectileAimController_CalculateAimOffset(ProjectileAim *aim, Actor *actor, const AimPoint &location,
                   int slot) {
  if (aim->hasFlag(6))
    return;
  aim->offset = NiPoint3_ZERO;
  if (!actor || aim->variance <= 0.0f)
    return;
  float scale = DAT_1437b3610[slot]->value;
  if (slot && !aim->hasFlag(15) &&
      (aim->target - aim->origin).lengthSquared() >
          DAT_1437224f0 * DAT_1437224f0) {
    int adjacent = 3;
    if (slot == 3)
      adjacent = BSRandom_UnsignedInt() < 0x7fffffffu ? 2 : 4;
    AimPoint adjacentPoint = CombatUtilities_GetTargetAttackOffset(actor, adjacent);
    AimPoint delta = adjacentPoint - location;
    float blend = BSRandom_Float(0.0f, DAT_1437224d8 * aim->variance);
    float weight = 1.0f - blend;
    aim->offset += delta * blend;
    scale = weight * scale + blend * DAT_1437b3610[adjacent]->value;
  }
  float spread = Actor_GetWidth(actor) * (scale * aim->variance) * 0.5f;
  aim->offset +=
      AimPoint(BSRandom_Float(-spread, spread), BSRandom_Float(-spread, spread),
               BSRandom_Float(-spread, spread));
}
}   // namespace f4m_140ff46a0

// @f4 0x140ff4bb0
// CombatDisableAimController::CombatDisableAimController   combataimcontroller.cpp:1506
namespace f4m_140ff4bc0 {
// The command's vtable.  src: RTTI (??_7CombatDisableAimController@@6B@)
extern "C" void* DAT_142d59468;

// CombatAimController constructor (the aim-controller base class).
// src: reasoned name (0x140fef110, installs ??_7CombatAimController@@6B@)
extern "C" void CombatAimController_ctor(void* self, void* owner, uint32_t mode);

// Turns the controller on or off.  src: reasoned name
extern "C" void CombatDisableAimController_SetAttackingDisabled(void* self, bool active);

// The option bits a combat command is created with.  src: reasoned name
struct CommandOptions
{
    uint32_t bits;  // 0x00
};

// An aim controller that disables aiming while it is active.  src: RTTI
// (??_7CombatDisableAimController@@6B@)
struct CombatDisableAimController
{
    void* vtable;             // 0x00
    uint8_t base008[0x2c];    // 0x08  the CombatAimController part
    uint32_t flags;           // 0x34

    CombatDisableAimController(void* owner, uint32_t mode, CommandOptions options);
};

// src: RTTI (??_7CombatDisableAimController@@6B@)
CombatDisableAimController::CombatDisableAimController(void* owner, uint32_t mode,
                                                       CommandOptions options)
{
    CombatAimController_ctor(this, owner, mode);
    this->vtable = &DAT_142d59468;
    this->flags |= options.bits | 0x11;
    if ((this->flags & 0x80000000u) != 0)
        CombatDisableAimController_SetAttackingDisabled(this, true);
}
}   // namespace f4m_140ff4bc0

// @f4 0x140ff4c00
// CombatDisableAimController::~CombatDisableAimController   combataimcontroller.cpp:1516
namespace f4m_140ff4c10 {
struct CombatAimState;
struct CombatAimController
{
    const void* dispatch;
    uintptr_t referenceState;
    CombatAimState* aimState;
    uint8_t controllerState[0x1c];
    uint32_t flags;
};

extern const void* DAT_142d59468[];
extern const void* DAT_142d591a8[];
extern const void* DAT_142d59178[];

void CombatDisableAimController_SetAttackingDisabled(CombatAimController* controller, uint32_t state);
void CombatController_RemoveAimController(CombatAimState* aimState, CombatAimController* controller);
void CombatObjectBase_dtor(CombatAimController* controller);

void CombatDisableAimController_dtor(CombatAimController* controller)
{
    controller->dispatch = DAT_142d59468;
    if (controller->flags & 0x80000000u)
    {
        CombatDisableAimController_SetAttackingDisabled(controller, 0);
    }

    controller->dispatch = DAT_142d591a8;
    CombatAimState* aimState = controller->aimState;
    if (aimState)
    {
        CombatController_RemoveAimController(aimState, controller);
    }

    controller->dispatch = DAT_142d59178;
    return CombatObjectBase_dtor(controller);
}
}   // namespace f4m_140ff4c10

// @f4 0x140ff4c60
// CombatDisableAimController::Update   combataimcontroller.cpp:1524
namespace f4m_140ff4c70 {
class HandleManager;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    // Q14: the copy constructor is written out; with the implicit one the saved registers are stored through rsp
    // instead of r11 and the function comes out 2 bytes longer.
    BSPointerHandle() { m_handle.m_handle = 0; }
    BSPointerHandle(const BSPointerHandle& arHandle) : m_handle(arHandle.m_handle) {}

    Handle m_handle;
};

// src: PC_PDB_2019 (BGSEquipIndex, a 4-byte index of an equipped item)
class BGSEquipIndex
{
public:
    uint32_t iIndex;
};

// src: PC_PDB_2019 (Actor: its TESObjectREFR base is at 0)
class Actor : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 0x140e00a20
    bool IsAttacking(BGSEquipIndex aEquipIndex) const;
};

// src: PC_PDB_2019 (NiPointer<Actor>)
// Q14: this stand-in has no destructor; the reference it holds is dropped by hand where it is used.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

// src: reasoned name (the null actor handle)
extern BSPointerHandle<Actor> BSUntypedPointerHandle_hNull;

// src: PC_PDB_2019 (CombatHandlePtr<Actor>: a cached pointer and a handle; the handle is only used when no pointer
// is cached)
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr() : pObject(0) {}
    CombatHandlePtr(T* apObject, BSPointerHandle<T> ahObject)
        : pObject(apObject), hObject(apObject ? BSUntypedPointerHandle_hNull : ahObject) {}

    T* pObject;                         // 00
    BSPointerHandle<T> hObject;         // 08
};

// src: PC_PDB_2019 (CombatController)
// src: reasoned layout (the attacker's handle at 68 and its cached pointer at 178)
class CombatController
{
public:
    // src: reasoned name (the actor this controller fights for)
    CombatHandlePtr<Actor> GetAttackerPtr() const
    {
        return CombatHandlePtr<Actor>(pAttacker, hAttacker);
    }

    uint64_t unk0;                      // 0
    uint64_t unk8;                      // 8
    uint64_t unk10;                     // 10
    uint64_t unk18;                     // 18
    uint64_t unk20;                     // 20
    uint64_t unk28;                     // 28
    uint64_t unk30;                     // 30
    uint64_t unk38;                     // 38
    uint64_t unk40;                     // 40
    uint64_t unk48;                     // 48
    uint64_t unk50;                     // 50
    uint64_t unk58;                     // 58
    uint64_t unk60;                     // 60
    BSPointerHandle<Actor> hAttacker;   // 68
    uint32_t unk6c;                     // 6c
    uint64_t unk70;                     // 70
    uint64_t unk78;                     // 78
    uint64_t unk80;                     // 80
    uint64_t unk88;                     // 88
    uint64_t unk90;                     // 90
    uint64_t unk98;                     // 98
    uint64_t unka0;                     // a0
    uint64_t unka8;                     // a8
    uint64_t unkb0;                     // b0
    uint64_t unkb8;                     // b8
    uint64_t unkc0;                     // c0
    uint64_t unkc8;                     // c8
    uint64_t unkd0;                     // d0
    uint64_t unkd8;                     // d8
    uint64_t unke0;                     // e0
    uint64_t unke8;                     // e8
    uint64_t unkf0;                     // f0
    uint64_t unkf8;                     // f8
    uint64_t unk100;                    // 100
    uint64_t unk108;                    // 108
    uint64_t unk110;                    // 110
    uint64_t unk118;                    // 118
    uint64_t unk120;                    // 120
    uint64_t unk128;                    // 128
    uint64_t unk130;                    // 130
    uint64_t unk138;                    // 138
    uint64_t unk140;                    // 140
    uint64_t unk148;                    // 148
    uint64_t unk150;                    // 150
    uint64_t unk158;                    // 158
    uint64_t unk160;                    // 160
    uint64_t unk168;                    // 168
    uint64_t unk170;                    // 170
    Actor* pAttacker;                   // 178
};

// src: PC_PDB_2019 (CombatAimController)
// src: reasoned layout (its combat controller at 10)
class CombatAimController
{
public:
    virtual ~CombatAimController();

    uint64_t unk8;                      // 08
    CombatController* pCombatController;    // 10
    uint64_t unk18;                     // 18
    uint64_t unk20;                     // 20
};

// src: PC_PDB_2019 (AITimer: the time a timer was started and the time it runs out)
class AITimer
{
public:
    float fStartTime;                   // 00
    float fTargetTime;                  // 04

    // src: reasoned name (starts the timer now with no target)
    void Start(float afNow) { fStartTime = afNow; fTargetTime = 0; }
};

// src: PC_PDB_2019 (CombatDisableAimController: its CombatAimController base is at 0; 0x40 bytes)
// src: reasoned layout (two states at 28 and 2c, flags at 34, a timer at 38)
class CombatDisableAimController : public CombatAimController
{
public:
    virtual void Update();
    // src: PC_PDB_2019 0x140ff4d90
    void SetAttackingDisabled(bool abDisabled);

    uint32_t uiDisabledState;           // 28
    uint32_t uiCurrentState;            // 2c
    uint32_t unk30;                     // 30
    uint32_t uiFlags;                   // 34
    AITimer Timer;                      // 38
};

// src: reasoned name (the current game time)
extern float AITimer_fTimer;
// src: reasoned name (the equip index of the default weapon slot)
extern BGSEquipIndex BGSEquipIndex_INVALID;

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>: holds the looked-up object, or the cached pointer when there was
// no handle to look up)
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(CombatHandlePtr<T> aPtr)
    {
        if (aPtr.hObject.m_handle.m_handle) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(aPtr.hObject, spObject);
            pObject = spObject;
        } else {
            pObject = aPtr.pObject;
        }
    }

    // src: reasoned name (the object the proxy stands for)
    T* GetPointer() const { return pObject; }

    NiPointer<T> spObject;              // 00
    T* pObject;                         // 08
};

// src: PC_PDB_2019 0x140ff4c70
void CombatDisableAimController::Update()
{
    // Restart the timer now.
    Timer.Start(AITimer_fTimer);
    // Q14: the flag is tested as a shifted byte; 'uiFlags & 0x40000000' tests the dword in place.
    if ((uint8_t)(uiFlags >> 30) & 1) {
        // Look up the actor this controller's combat controller fights for.
        CombatController* pController = pCombatController;
        CombatHandlePtrProxy<Actor> spattacker(pController ? pController->GetAttackerPtr() : CombatHandlePtr<Actor>());
        // Q14: the looked-up reference is copied out and dropped by hand at the end; a proxy that drops it in its
        // own destructor keeps the pointer only in its stack slot and reads it back for the release.
        Actor* pLookedUp = spattacker.spObject;
        // Aiming stays enabled while the attacker is attacking; otherwise take the disabled state.
        uint32_t uiState = 0;
        if (!spattacker.GetPointer()->IsAttacking(BGSEquipIndex_INVALID))
            uiState = uiDisabledState;
        uiCurrentState = uiState;
        // Let the attacker attack again if attacking was disabled.
        if (uiFlags & 0x80000000)
            SetAttackingDisabled(false);
        if (pLookedUp)
            pLookedUp->DecRefCount();
    }
}
}   // namespace f4m_140ff4c70

// @f4 0x140ff4e80
// CombatDisableAimController::GetObjectType   combataimcontroller.cpp:117
namespace f4m_140ff4e90 {
// CombatDisableAimController_GetObjectType: 57 bytes.
// src: disasm analysis - singleton getter with lazy initialization
extern "C" uint32_t DAT_145ad7294;  // init flag
extern "C" uint32_t DAT_145ad7290;  // cached singleton (32-bit handle)
extern "C" uint32_t CombatObjectBase_GenerateClassType(const char* name);

uint32_t CombatDisableAimController_GetObjectType(void)
{
    uint32_t flag = DAT_145ad7294;
    
    if ((flag & 1) == 0) {
        // Slow path: initialize
        flag |= 1;
        DAT_145ad7294 = flag;

        uint32_t result = CombatObjectBase_GenerateClassType("CombatDisableAimController");
        DAT_145ad7290 = result;

        return result;
    }

    // Fast path: return cached
    return DAT_145ad7290;
}
}   // namespace f4m_140ff4e90

// @f4 0x140ff4ec0
// CombatMatchTargetAimController::CombatMatchTargetAimController   combataimcontroller.cpp:1573
namespace f4m_140ff4ed0 {
struct Object;
struct Arg2;

struct Object
{
	void** pVtable;
	char pad08[0x1c];
	unsigned int u24;
};

struct Arg2
{
	unsigned int u0;
};

extern void* DAT_142d59518[];
void CombatAimController_ctor(Object*, unsigned __int64, unsigned int);

Object* CombatMatchTargetAimController_ctor(Object* apThis, unsigned __int64 auiArg1, Arg2* apArg2, unsigned int auiArg3)
{
	CombatAimController_ctor(apThis, auiArg1, (unsigned int)auiArg3);
	apThis->pVtable = DAT_142d59518;
	apThis->u24 = apArg2->u0;
	return apThis;
}
}   // namespace f4m_140ff4ed0

// @f4 0x140ff50e0
// CombatMatchTargetAimController::GetObjectType   combataimcontroller.cpp:118
namespace f4m_140ff50f0 {
extern uint32_t DAT_145ad729c;
extern const char DAT_142d595a0[];
extern uint32_t DAT_145ad7298;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatMatchTargetAimController_GetObjectType()
{
    if ((DAT_145ad729c & 1) == 0) {
        DAT_145ad729c |= 1;
        DAT_145ad7298 = CombatObjectBase_GenerateClassType(DAT_142d595a0);
    }
    return DAT_145ad7298;
}
}   // namespace f4m_140ff50f0

// @f4 0x140ff5120
// CombatProjectileDebugData::ProjectileData::ProjectileData   combataimcontroller.cpp:1624
namespace f4m_140ff5130 {
struct Member10
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Member10 k10;
	unsigned __int64 u18;
	char pad20[0x4];
	unsigned int u24;
	unsigned int u28;
};
void BSTArrayHeapAllocator_ctor(Object* apThis);
void BSTArrayBase_ctor(void* apThis);

Object* CombatProjectileDebugData_ProjectileData_ctor(Object* apThis)
{
	BSTArrayHeapAllocator_ctor(apThis);
	BSTArrayBase_ctor(&apThis->k10);
	apThis->u18 = 0;
	apThis->u24 = 0xff7fffff;
	apThis->u28 = 0xff7fffff;
	return apThis;
}
}   // namespace f4m_140ff5130

// @f4 0x140ff5160
// CombatProjectileDebugData::ProjectileData::~ProjectileData   combataimcontroller.cpp:1629
namespace f4m_140ff5170 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class BSTArrayHeapAllocator_FUN_141b11250 : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_FUN_141b11250() throw();
};

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

struct NiPoint3Pair
{
    NiPoint3 first;
    NiPoint3 second;
};

class LocationArray_140ff5170 : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    ~LocationArray_140ff5170() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

struct HandleRefObject_140ff5170
{
    virtual void Unknown00();
    virtual void DeleteThis();          // 0x08
    volatile long refCount;             // 0x08
};

struct Projectile_140ff5170
{
    char pad000[0x20];
    HandleRefObject_140ff5170 handleRef;   // 0x20
};

struct ProjectilePointer_140ff5170
{
    ~ProjectilePointer_140ff5170() throw()
    {
        if (pObject)
        {
            HandleRefObject_140ff5170* ref = &pObject->handleRef;
            if ((AtomicDecrement(&ref->refCount) & 0x3ff) == 0)
                ref->DeleteThis();
        }
    }
    Projectile_140ff5170* pObject;
};

struct ProjectileData
{
    ~ProjectileData() throw();

    LocationArray_140ff5170 LocationArray;      // 0x00
    ProjectilePointer_140ff5170 spProjectile;   // 0x18
    uint32_t eStatus;                           // 0x20
    uint32_t UpdateTimer;                       // 0x24
};

// src: PC_PDB_2019 0x140ff5170
ProjectileData::~ProjectileData() throw()
{
}
}   // namespace f4m_140ff5170

// @f4 0x140ff5a50
// CombatProjectileDebugData::LoadGame   combataimcontroller.cpp:1800
namespace f4m_140ff5a60 {
struct Reader;
struct MemoryManager;
class Projectile { };
struct CountedReference { virtual ~CountedReference(); virtual void Delete() = 0; long count; };
static CountedReference* GetReference(Projectile* projectile)
{
    return reinterpret_cast<CountedReference*>(reinterpret_cast<char*>(projectile) + 0x20);
}
struct Point { float x, y, z; };
struct Pair { float x, y; };
struct Segment { Point start, end; };
struct Samples { BSTArrayHeapAllocator storage; BSTArrayBase base; };
struct Trace {
    Samples segments;
    Projectile* projectile;
    unsigned status;
    Pair time;
};
extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*);
extern void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool);
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator*, unsigned, unsigned);
extern bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator*, unsigned, unsigned, unsigned, unsigned, unsigned);
extern void BSTArray_SetSize(Samples*, unsigned);
extern void BGSLoadGameBuffer_LoadDataEndian(Reader*, void*, unsigned, unsigned);
extern void BGSLoadGameBuffer_LoadFormID(Reader*, unsigned*);
extern void AITimeStamp_LoadGame(float*, Reader*);
extern void AITimer_LoadGame(Pair*, Reader*);
extern unsigned BGSLoadGameBuffer_LoadVariableSizedValue(Reader*);
extern void BGSLoadGameBuffer_LoadFormID_2(Reader*, unsigned*);
extern TESForm* TESForm_GetFormByNumericID(unsigned);
struct CombatProjectileDebugData {
    void* methods;
    void* owner;
    Samples traces;
    Point points[13];
    Pair pairs[3];
    float values[4];
    unsigned reference;
    float time;
};
extern void CombatObjectT_LoadGame(CombatProjectileDebugData*, Reader*);
static inline Trace* InitializeTrace(Trace* trace)
{
    BSTArrayHeapAllocator_ctor(&trace->segments.storage);
    BSTArrayBase_ctor(&trace->segments.base);
    trace->projectile = 0;
    trace->time.x = -FLT_MAX;
    trace->time.y = -FLT_MAX;
    return trace;
}
static inline Trace* NewTrace()
{
    if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Trace* trace = static_cast<Trace*>(MemoryManager_Allocate(&DAT_1438cc980, sizeof(Trace), 0, false));
    return trace ? InitializeTrace(trace) : 0;
}
static inline void ResizeSegments(Samples& samples, unsigned count)
{
    if (count == 0) {
        if (samples.storage.data) samples.base.size = 0;
    } else if (count != samples.base.size) {
        unsigned capacity = samples.storage.capacity;
        if (count > capacity) {
            bool ok;
            if (capacity == 0)
                ok = BSTArrayHeapAllocator_Allocate(&samples.storage, count, sizeof(Segment));
            else
                ok = BSTArrayHeapAllocator_Reallocate(&samples.storage, count, samples.base.size, 0, 0, sizeof(Segment));
            if (!ok) return;
        }
    }
    samples.base.size = count;
}
static inline void AssignProjectile(Projectile*& slot, Projectile* projectile)
{
    Projectile* previous = slot;
    if (previous != projectile) {
        if (projectile) _InterlockedIncrement(&GetReference(projectile)->count);
        slot = projectile;
        if (previous) {
            CountedReference* ref = GetReference(previous);
            if (!(_InterlockedDecrement(&ref->count) & 0x3ff)) ref->Delete();
        }
    }
}
void CombatProjectileDebugData_LoadGame(CombatProjectileDebugData* data, Reader* reader)
{
    CombatObjectT_LoadGame(data, reader);
    BGSLoadGameBuffer_LoadDataEndian(reader, &data->points[0], 12, 4);
    BGSLoadGameBuffer_LoadDataEndian(reader, &data->points[1], 12, 4);
    BGSLoadGameBuffer_LoadDataEndian(reader, &data->points[2], 12, 4);
    BGSLoadGameBuffer_LoadDataEndian(reader, &data->points[3], 12, 4);
    BGSLoadGameBuffer_LoadDataEndian(reader, &data->points[4], 12, 4);
    BGSLoadGameBuffer_LoadDataEndian(reader, &data->points[5], 12, 4);
    BGSLoadGameBuffer_LoadDataEndian(reader, &data->points[6], 12, 4);
    BGSLoadGameBuffer_LoadDataEndian(reader, &data->points[7], 12, 4);
    BGSLoadGameBuffer_LoadDataEndian(reader, &data->points[8], 12, 4);
    BGSLoadGameBuffer_LoadDataEndian(reader, &data->points[9], 12, 4);
    BGSLoadGameBuffer_LoadDataEndian(reader, &data->points[10], 12, 4);
    BGSLoadGameBuffer_LoadDataEndian(reader, &data->points[11], 12, 4);
    BGSLoadGameBuffer_LoadDataEndian(reader, &data->points[12], 12, 4);
    BGSLoadGameBuffer_LoadDataEndian(reader, &data->pairs[0], 8, 4);
    BGSLoadGameBuffer_LoadDataEndian(reader, &data->pairs[1], 8, 4);
    BGSLoadGameBuffer_LoadDataEndian(reader, &data->pairs[2], 8, 4);
    BGSLoadGameBuffer_LoadDataEndian(reader, &data->values[0], 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(reader, &data->values[1], 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(reader, &data->values[2], 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(reader, &data->values[3], 4, 4);
    BGSLoadGameBuffer_LoadFormID(reader, &data->reference);
    AITimeStamp_LoadGame(&data->time, reader);
    unsigned count = BGSLoadGameBuffer_LoadVariableSizedValue(reader);
    BSTArray_SetSize(&data->traces, count);
    for (unsigned i = 0; i < count; ++i) {
        Trace*& trace = static_cast<Trace**>(data->traces.storage.data)[i];
        trace = NewTrace();
        unsigned segmentCount = BGSLoadGameBuffer_LoadVariableSizedValue(reader);
        ResizeSegments(trace->segments, segmentCount);
        for (unsigned j = 0; j < segmentCount; ++j) {
            Segment& segment = static_cast<Segment*>(trace->segments.storage.data)[j];
            BGSLoadGameBuffer_LoadDataEndian(reader, &segment.start, 12, 4);
            BGSLoadGameBuffer_LoadDataEndian(reader, &segment.end, 12, 4);
        }
        unsigned formId = 0;
        BGSLoadGameBuffer_LoadFormID_2(reader, &formId);
        Projectile* projectile = dynamic_cast<Projectile*>(TESForm_GetFormByNumericID(formId));
        AssignProjectile(trace->projectile, projectile);
        BGSLoadGameBuffer_LoadDataEndian(reader, &trace->status, 4, 4);
        trace->status = !trace->status && !trace->projectile ? 2 : trace->status;
        AITimer_LoadGame(&trace->time, reader);
    }
}
}   // namespace f4m_140ff5a60

// @f4 0x140ff5ef0
// <lambda_9d0f66d297908c1ad7864620cb6eabfe>::operator()   aiprocess.h:1380
namespace f4m_140ff5f00 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_9d0f66d2_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_140ff5f00

// @f4 0x140ff5f20
// <lambda_c801f8813686fd2f0c711412f49b222b>::operator()   aiprocess.h:1395
namespace f4m_140ff5f30 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_c801f881_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_140ff5f30

// @f4 0x140ff5f40
// GetWorldLocation   combataimcontroller.cpp:388
namespace f4m_140ff5f50 {
extern "C" void* TESObjectREFR_GetWorldLocation(void* self, void* out);

struct Out_140ff5f50 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
};

extern "C" bool GetWorldLocation_f(void* self, Out_140ff5f50* out)
{
    uint8_t buf[0x20];
    void* result = TESObjectREFR_GetWorldLocation(self, buf);
    uint8_t* src = reinterpret_cast<uint8_t*>(result);
    out->unk00 = *reinterpret_cast<uint32_t*>(src);
    out->unk04 = *reinterpret_cast<uint32_t*>(src + 4);
    uint32_t v = *reinterpret_cast<uint32_t*>(src + 8);
    uint64_t q = *reinterpret_cast<uint64_t*>(src + 0x10);
    out->unk10 = q;
    out->unk08 = v;
    return true;
}
}   // namespace f4m_140ff5f50

// @f4 0x140ff5f90
// <lambda_ae9ef7681228a57416396151d47879b7>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140ff5fa0 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_2(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_ae9ef768_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_2((char*)DAT_1438ccfd0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140ff5fa0

// @f4 0x140ff6010
// <lambda_412b460f3b48b5e867f587bc9584ae3e>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140ff6020 {
// <lambda_412b460f3b48b5e867f587bc9584ae3e>::operator()
// src: PDB 1.10.155 (CombatAimController.obj)

extern unsigned __int64 DAT_1438ccfd8;

extern void BSResource_Streamer_RescheduleEntry_3(void *streamer, void *entry, unsigned int flags);

struct ResHandle {
	unsigned int pEntry;
};

bool lambda_412b460f_op_call(ResHandle *aHandle, void **a2)
{
	void *entry = *a2;
	if (entry) {
		char *streamer = (char *)DAT_1438ccfd8 + 0x200;
		BSResource_Streamer_RescheduleEntry_3(streamer, entry, aHandle->pEntry);
	}
	return false;
}
}   // namespace f4m_140ff6020

// @f4 0x140ff6090
// <lambda_ac41a58dab2922f3ed221e7ac4f108c7>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140ff60a0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_ac41a58d_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140ff60a0

// @f4 0x140ff6120
// <lambda_a11ccb613f1b36ec7a2ea1f71cf5b004>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140ff6130 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140ff6130 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140ff6130 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140ff6130* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry140ff6130* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_a11ccb61_op_call(void* context, Entry140ff6130** item)
{
    EntryManager140ff6130* manager = DAT_1438ccfd0;
    Entry140ff6130* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140ff6130

// @f4 0x140ff6170
// <lambda_a11ccb613f1b36ec7a2ea1f71cf5b004>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140ff6180 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_a11ccb61(ManagedObject* const& object)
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
}   // namespace f4m_140ff6180

// @f4 0x140ff61f0
// <lambda_05291c0f858ccd48d7817d80995af01a>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140ff6200 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_05291c0f_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140ff6200

// @f4 0x140ff6210
// <lambda_05291c0f858ccd48d7817d80995af01a>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140ff6220 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_05291c0f(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140ff6220

// @f4 0x140ff6260
// <lambda_f2ad52471274adfee96af24a4386fc7e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140ff6270 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140ff6270 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140ff6270 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140ff6270* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140ff6270* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_f2ad5247_op_call(void* context, Entry140ff6270** item)
{
    EntryManager140ff6270* manager = DAT_1458cd0a0;
    Entry140ff6270* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140ff6270

// @f4 0x140ff62b0
// <lambda_f2ad52471274adfee96af24a4386fc7e>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140ff62c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_f2ad5247(ManagedObject* const& object)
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
}   // namespace f4m_140ff62c0

// @f4 0x140ff6330
// <lambda_9467d1e50bd210d2380dad1152696d14>::operator()   aiprocess.h:1441
namespace f4m_140ff6340 {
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
int lambda_9467d1e5_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140ff6340

// @f4 0x140ff6370
// <lambda_b6c60809e85335188900f67ef6f1095b>::operator()   aiprocess.h:1453
namespace f4m_140ff6380 {
void BSTArray_Add_2(void* apArg1);

int lambda_b6c60809_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_140ff6380

// @f4 0x140ff63b0
// <lambda_82c0bc824b567d8ebe1a83f80438871c>::operator()   aiprocess.h:1441
namespace f4m_140ff63c0 {
struct Form_140ff63c0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140ff63c0
{
    void* unk00;
};

void BSTArray_Add_2(void* collector, Form_140ff63c0** form);

struct Functor_140ff63c0
{
    const uint8_t* formType;
    Collector_140ff63c0** collector;

    uint32_t operator()(Form_140ff63c0** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_Add_2((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_82c0bc82_op_call(Functor_140ff63c0* self, Form_140ff63c0** form)
{
    return (*self)(form);
}
}   // namespace f4m_140ff63c0

// @f4 0x140ff6440
// CombatUtilities::CheckDistance<TESObjectREFR *,NiPoint3>   combatutilities.h:209
namespace f4m_140ff6450 {
extern "C" {
    float CombatUtilities_CalculateDistanceSquared(void* param1, void* param2);
}

struct TargetObject {
    float unk_field_0;
    uint32_t unk_field_4;
};

void* CombatUtilities_CheckDistance(TargetObject* self, void* param_rdx, void* param_r8) {
    void* param_rax = *(void**)param_rdx;
    float result_xmm0 = CombatUtilities_CalculateDistanceSquared(param_rax, param_r8);
    self->unk_field_4 = 0;
    self->unk_field_0 = result_xmm0;
    return self;
}
}   // namespace f4m_140ff6450

// @f4 0x140ff6470
// CombatUtilities::CheckDistance<CombatHandlePtr<Actor>,CombatTargetPtr>   combatutilities.h:209
namespace f4m_140ff6480 {
struct Pair_140ff6480
{
    float value;
    uint32_t extra;
};

struct Node_140ff6480
{
    void* pad0;
    void* data;     // 0x08
};

float CombatUtilities_CalculateDistanceSquared_2(void* a, void* b);

Pair_140ff6480* CombatUtilities_CheckDistance_2(Pair_140ff6480* out, Node_140ff6480* a, Node_140ff6480* b)
{
    float v = CombatUtilities_CalculateDistanceSquared_2(a->data, b->data);
    out->extra = 0;
    out->value = v;
    return out;
}
}   // namespace f4m_140ff6480

// @f4 0x140ff6540
// ClearArray<CombatProjectileDebugData::ProjectileData,BSTArrayHeapAllocator>   bstarrayalg.h:137
namespace f4m_140ff6550 {
// Clears an array of owned records: destroys every element, then frees the block when asked.

// The empty functor handed to the element-destroy pass.
struct DestroyFunctor_140ff6550 {
};

// An array of record pointers: heap block, then the element count.
struct RecordArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

void BSTArray_ForEach(RecordArray* array, DestroyFunctor_140ff6550* functor);

void ClearArray_f(RecordArray* array, bool freeMemory)
{
    DestroyFunctor_140ff6550 functor;
    BSTArray_ForEach(array, &functor);
    if (array->heap.data) {
        if (freeMemory) {
            array->heap.Deallocate();
        }
        array->base.size = 0;
    }
}
}   // namespace f4m_140ff6550

// @f4 0x140ff6670
// BGSSaveGameBuffer::SaveSimpleData<NiPoint2>   bgssavegamebuffer.h:147
namespace f4m_140ff6680 {
struct ByteBuffer
{
    void* allocator;
    unsigned char* data;
    uint32_t capacity;
    uint32_t size;
};

void BGSSaveGameBuffer_ExpandBuffer(ByteBuffer* buffer, uint32_t capacity);

struct SerializedValue
{
    uint64_t bits;
};

void BGSSaveGameBuffer_SaveSimpleData(ByteBuffer* buffer, SerializedValue value)
{
    const uint32_t nextSize = buffer->size + sizeof(value);
    if (nextSize > buffer->capacity)
        BGSSaveGameBuffer_ExpandBuffer(buffer, nextSize);
    memcpy(buffer->data + buffer->size, &value, sizeof(value));
    buffer->size = nextSize;
}
}   // namespace f4m_140ff6680

// @f4 0x140ff66d0
// AutoRegisterCombatObject<CombatAimController>::AutoRegisterCombatObject<CombatAimController>   combatobject.h:106
namespace f4m_140ff66e0 {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char DAT_142d59638;
extern char DAT_142d59678;
extern unsigned int DAT_145ad7270;
extern unsigned int DAT_145ad7274;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance();
void BSCRC32_GenerateCRC(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_ctor(Registrant* object)
{
    if ((DAT_145ad7274 & 1) == 0) {
        DAT_145ad7274 |= 1;
        DAT_145ad7270 = CombatObjectBase_GenerateClassType("CombatAimController");
    }
    unsigned int handle;
    unsigned int id = DAT_145ad7270;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d59638;
    Manager* manager = &BSTSingletonImplicit_QInstance()->manager;
    BSCRC32_GenerateCRC(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash(manager);
    }
    object->vtable = &DAT_142d59678;
    return object;
}
}   // namespace f4m_140ff66e0

// @f4 0x140ff67c0
// AutoRegisterCombatObject<CombatDisableAimController>::AutoRegisterCombatObject<CombatDisableAimController>   combatobject.h:106
namespace f4m_140ff67d0 {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char DAT_142d59838;
extern char DAT_142d59878;
extern unsigned int DAT_145ad7290;
extern unsigned int DAT_145ad7294;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance();
void BSCRC32_GenerateCRC(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_ctor_2(Registrant* object)
{
    if ((DAT_145ad7294 & 1) == 0) {
        DAT_145ad7294 |= 1;
        DAT_145ad7290 = CombatObjectBase_GenerateClassType("CombatDisableAimController");
    }
    unsigned int handle;
    unsigned int id = DAT_145ad7290;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d59838;
    Manager* manager = &BSTSingletonImplicit_QInstance()->manager;
    BSCRC32_GenerateCRC(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash(manager);
    }
    object->vtable = &DAT_142d59878;
    return object;
}
}   // namespace f4m_140ff67d0

// @f4 0x140ff68b0
// AutoRegisterCombatObject<CombatMatchTargetAimController>::AutoRegisterCombatObject<CombatMatchTargetAimController>   combatobject.h:106
namespace f4m_140ff68c0 {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char DAT_142d598b8;
extern char DAT_142d598f8;
extern unsigned int DAT_145ad7298;
extern unsigned int DAT_145ad729c;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance();
void BSCRC32_GenerateCRC(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_ctor_3(Registrant* object)
{
    if ((DAT_145ad729c & 1) == 0) {
        DAT_145ad729c |= 1;
        DAT_145ad7298 = CombatObjectBase_GenerateClassType("CombatMatchTargetAimController");
    }
    unsigned int handle;
    unsigned int id = DAT_145ad7298;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d598b8;
    Manager* manager = &BSTSingletonImplicit_QInstance()->manager;
    BSCRC32_GenerateCRC(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash(manager);
    }
    object->vtable = &DAT_142d598f8;
    return object;
}
}   // namespace f4m_140ff68c0

// @f4 0x140ff69a0
// AutoRegisterCombatObject<CombatMeleeAimController>::AutoRegisterCombatObject<CombatMeleeAimController>   combatobject.h:106
namespace f4m_140ff69b0 {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char DAT_142d59738;
extern char DAT_142d59778;
extern unsigned int DAT_145ad7280;
extern unsigned int DAT_145ad7284;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance();
void BSCRC32_GenerateCRC(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_ctor_4(Registrant* object)
{
    if ((DAT_145ad7284 & 1) == 0) {
        DAT_145ad7284 |= 1;
        DAT_145ad7280 = CombatObjectBase_GenerateClassType("CombatMeleeAimController");
    }
    unsigned int handle;
    unsigned int id = DAT_145ad7280;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d59738;
    Manager* manager = &BSTSingletonImplicit_QInstance()->manager;
    BSCRC32_GenerateCRC(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash(manager);
    }
    object->vtable = &DAT_142d59778;
    return object;
}
}   // namespace f4m_140ff69b0

// @f4 0x140ff6a90
// AutoRegisterCombatObject<CombatProjectileAimController>::AutoRegisterCombatObject<CombatProjectileAimController>   combatobject.h:106
namespace f4m_140ff6aa0 {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char DAT_142d597b8;
extern char DAT_142d597f8;
extern unsigned int DAT_145ad7288;
extern unsigned int DAT_145ad728c;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance();
void BSCRC32_GenerateCRC(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_ctor_5(Registrant* object)
{
    if ((DAT_145ad728c & 1) == 0) {
        DAT_145ad728c |= 1;
        DAT_145ad7288 = CombatObjectBase_GenerateClassType("CombatProjectileAimController");
    }
    unsigned int handle;
    unsigned int id = DAT_145ad7288;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d597b8;
    Manager* manager = &BSTSingletonImplicit_QInstance()->manager;
    BSCRC32_GenerateCRC(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash(manager);
    }
    object->vtable = &DAT_142d597f8;
    return object;
}
}   // namespace f4m_140ff6aa0

// @f4 0x140ff6b80
// AutoRegisterCombatObject<CombatProjectileDebugData>::AutoRegisterCombatObject<CombatProjectileDebugData>   combatobject.h:106
namespace f4m_140ff6b90 {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char DAT_142d59938;
extern char DAT_142d59978;
extern unsigned int DAT_145ad72a0;
extern unsigned int DAT_145ad72a4;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance();
void BSCRC32_GenerateCRC(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_ctor_6(Registrant* object)
{
    if ((DAT_145ad72a4 & 1) == 0) {
        DAT_145ad72a4 |= 1;
        DAT_145ad72a0 = CombatObjectBase_GenerateClassType("CombatProjectileDebugData");
    }
    unsigned int handle;
    unsigned int id = DAT_145ad72a0;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d59938;
    Manager* manager = &BSTSingletonImplicit_QInstance()->manager;
    BSCRC32_GenerateCRC(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash(manager);
    }
    object->vtable = &DAT_142d59978;
    return object;
}
}   // namespace f4m_140ff6b90

// @f4 0x140ff6c70
// AutoRegisterCombatObject<CombatTrackTargetAimController>::AutoRegisterCombatObject<CombatTrackTargetAimController>   combatobject.h:106
namespace f4m_140ff6c80 {
struct CombatFactoryRegistration
{
    const void* vtable;
};
struct FactoryEntry
{
    uint32_t key;
    CombatFactoryRegistration* creator;
    FactoryEntry* next;
};

struct FactoryTable
{
    uint32_t allocationFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    const FactoryEntry* chainEnd;
    FactoryEntry inlineEntries[512];
    FactoryEntry* entries;
};

struct FactoryManager
{
    const void* vtable;
    FactoryTable table;
};

struct FactoryKeyPolicy {};

extern const void* DAT_142d596b8;
extern const void* DAT_142d596f8;
extern uint32_t DAT_145ad7278;
extern uint32_t DAT_145ad727c;

uint32_t CombatObjectBase_GenerateClassType(const char* name);
FactoryManager* BSTSingletonImplicit_QInstance();
void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(FactoryTable* table, FactoryEntry* entries, uint32_t hash,
                   const uint32_t* key, CombatFactoryRegistration* const* creator, const FactoryKeyPolicy* policy);
void BSTScatterTableBase_Rehash(FactoryTable* table);

CombatFactoryRegistration* AutoRegisterCombatObject_ctor_7(CombatFactoryRegistration* registration)
{
    uint32_t key;
    if (!(DAT_145ad727c & 1))
    {
        DAT_145ad727c |= 1;
        key = CombatObjectBase_GenerateClassType("CombatTrackTargetAimController");
        DAT_145ad7278 = key;
    }
    else
    {
        key = DAT_145ad7278;
    }

    {
        uint32_t keyEntry = key;
        uint32_t hash;
        CombatFactoryRegistration* creator = registration;
        registration->vtable = &DAT_142d596b8;
        FactoryTable* table = &BSTSingletonImplicit_QInstance()->table;
        BSCRC32_GenerateCRC(&hash, key, 0);
        const uint32_t creatorHash = hash;
        FactoryKeyPolicy policy;
        if (!BSTScatterTableKernel_SetAt(table, table->entries, creatorHash, &keyEntry, &creator, &policy))
        {
            do
            {
                BSTScatterTableBase_Rehash(table);
            } while (!BSTScatterTableKernel_SetAt(table, table->entries, creatorHash, &keyEntry, &creator, &policy));
        }
    }
    registration->vtable = &DAT_142d596f8;
    return registration;
}
}   // namespace f4m_140ff6c80

// @f4 0x140ff6d60
// AutoRegisterCreator<CombatAimController,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::AutoRegisterCreator<CombatAimController,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512>   bstcreatefactory.h:124
namespace f4m_140ff6d70 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatAimController;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatAimController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatAimController, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatAimController, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatAimController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatAimController, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatAimController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_140ff6d70

// @f4 0x140ff6db0
// AutoRegisterCreator<CombatDisableAimController,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::AutoRegisterCreator<CombatDisableAimController,BSTCreateFactoryManager<unsigned int,CombatO   bstcreatefactory.h:124
namespace f4m_140ff6dc0 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatDisableAimController;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatDisableAimController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatDisableAimController, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatDisableAimController, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatDisableAimController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatDisableAimController, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatDisableAimController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_140ff6dc0

// @f4 0x140ff6e00
// AutoRegisterCreator<CombatMatchTargetAimController,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::AutoRegisterCreator<CombatMatchTargetAimController,BSTCreateFactoryManager<unsigned int   bstcreatefactory.h:124
namespace f4m_140ff6e10 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatMatchTargetAimController;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatMatchTargetAimController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatMatchTargetAimController, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatMatchTargetAimController, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatMatchTargetAimController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatMatchTargetAimController, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatMatchTargetAimController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_140ff6e10

// @f4 0x140ff6e50
// AutoRegisterCreator<CombatMeleeAimController,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::AutoRegisterCreator<CombatMeleeAimController,BSTCreateFactoryManager<unsigned int,CombatObjec   bstcreatefactory.h:124
namespace f4m_140ff6e60 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatMeleeAimController;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatMeleeAimController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatMeleeAimController, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatMeleeAimController, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatMeleeAimController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatMeleeAimController, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatMeleeAimController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_140ff6e60

// @f4 0x140ff6ea0
// AutoRegisterCreator<CombatProjectileAimController,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::AutoRegisterCreator<CombatProjectileAimController,BSTCreateFactoryManager<unsigned int,C   bstcreatefactory.h:124
namespace f4m_140ff6eb0 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatProjectileAimController;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatProjectileAimController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatProjectileAimController, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatProjectileAimController, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatProjectileAimController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatProjectileAimController, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatProjectileAimController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_140ff6eb0

// @f4 0x140ff6ef0
// AutoRegisterCreator<CombatProjectileDebugData,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::AutoRegisterCreator<CombatProjectileDebugData,BSTCreateFactoryManager<unsigned int,CombatObj   bstcreatefactory.h:124
namespace f4m_140ff6f00 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatProjectileDebugData;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatProjectileDebugData, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatProjectileDebugData, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatProjectileDebugData, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatProjectileDebugData, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatProjectileDebugData, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatProjectileDebugData, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_140ff6f00

// @f4 0x140ff6f40
// AutoRegisterCreator<CombatTrackTargetAimController,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::AutoRegisterCreator<CombatTrackTargetAimController,BSTCreateFactoryManager<unsigned int   bstcreatefactory.h:124
namespace f4m_140ff6f50 {
extern char DAT_142d596b8;
extern char DAT_142d596d8;

// Registers a creator object with the factory manager that owns the created class.
// src: RTTI (AutoRegisterCreator / BSTCreateFactoryManager)
class AutoRegisterCreator
{
public:
    AutoRegisterCreator* AutoRegisterCreator_ctor(unsigned long long typeId);

private:
    void* vtable;
};

struct FactoryManager
{
    void* owner;
    void* listEntry;
};

// Looks up the factory manager that adopted the creator's object.
FactoryManager* BSTSingletonImplicit_QInstance(AutoRegisterCreator* pending, unsigned long long typeId);

// Stores the pending creator in the manager's registration list.
void BSTScatterTableBase_SetAtImpl(void** entry, unsigned long long typeId, AutoRegisterCreator** pending);

// Installs the class's interface tables and files the creator's object with the manager.
AutoRegisterCreator* AutoRegisterCreator::AutoRegisterCreator_ctor(unsigned long long typeId)
{
    this->vtable = &DAT_142d596b8;
    AutoRegisterCreator* pending = this;
    FactoryManager* manager = BSTSingletonImplicit_QInstance(this, typeId);
    BSTScatterTableBase_SetAtImpl(&manager->listEntry, typeId, &pending);
    this->vtable = &DAT_142d596d8;
    return this;
}
}   // namespace f4m_140ff6f50

// @f4 0x140ff6f90
// AutoRegisterFactory<BSTDerivedCreator<CombatAimController,CombatObjectBase>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::AutoRegisterFactory<BSTDerivedCreator<CombatAimController,Comb   bstfactory.h:205
namespace f4m_140ff6fa0 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatAimController;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatAimController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
}
}   // namespace f4m_140ff6fa0

// @f4 0x140ff6fe0
// AutoRegisterFactory<BSTDerivedCreator<CombatDisableAimController,CombatObjectBase>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::AutoRegisterFactory<BSTDerivedCreator<CombatDisableAimC   bstfactory.h:205
namespace f4m_140ff6ff0 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<CombatDisableAimController, CombatObjectBase>,
// BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
extern const void* const DAT_142d59838;

void* BSTSingletonImplicit_QInstance();
void BSTScatterTableBase_SetAtImpl(void* creators, const unsigned int& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<CombatDisableAimController, CombatObjectBase>, ...> (constructor):
// registers the factory under its key with the combat object factory manager.
const void** AutoRegisterFactory_CombatDisableAimController(const void** factory, const unsigned int& key)
{
    *factory = &DAT_142d59838;
    const void* self = factory;
    BSTScatterTableBase_SetAtImpl(static_cast<char*>(BSTSingletonImplicit_QInstance()) + 8, key, &self);
    return factory;
}
}   // namespace f4m_140ff6ff0

// @f4 0x140ff7030
// AutoRegisterFactory<BSTDerivedCreator<CombatMatchTargetAimController,CombatObjectBase>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::AutoRegisterFactory<BSTDerivedCreator<CombatMatchTa   bstfactory.h:205
namespace f4m_140ff7040 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatMatchTargetAimController;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatMatchTargetAimController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
}
}   // namespace f4m_140ff7040

// @f4 0x140ff7080
// AutoRegisterFactory<BSTDerivedCreator<CombatMeleeAimController,CombatObjectBase>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::AutoRegisterFactory<BSTDerivedCreator<CombatMeleeAimContr   bstfactory.h:205
namespace f4m_140ff7090 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatMeleeAimController;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatMeleeAimController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
}
}   // namespace f4m_140ff7090

// @f4 0x140ff70d0
// AutoRegisterFactory<BSTDerivedCreator<CombatProjectileAimController,CombatObjectBase>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::AutoRegisterFactory<BSTDerivedCreator<CombatProjecti   bstfactory.h:205
namespace f4m_140ff70e0 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatProjectileAimController;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatProjectileAimController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
}
}   // namespace f4m_140ff70e0

// @f4 0x140ff7120
// AutoRegisterFactory<BSTDerivedCreator<CombatProjectileDebugData,CombatObjectBase>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::AutoRegisterFactory<BSTDerivedCreator<CombatProjectileDe   bstfactory.h:205
namespace f4m_140ff7130 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatProjectileDebugData;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatProjectileDebugData, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
}
}   // namespace f4m_140ff7130

// @f4 0x140ff7170
// AutoRegisterFactory<BSTDerivedCreator<CombatTrackTargetAimController,CombatObjectBase>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::AutoRegisterFactory<BSTDerivedCreator<CombatTrackTa   bstfactory.h:205
namespace f4m_140ff7180 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatTrackTargetAimController;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatTrackTargetAimController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
}
}   // namespace f4m_140ff7180

// @f4 0x140ff71c0
// BSTArray<CombatProjectileDebugData::ProjectileData *,BSTArrayHeapAllocator>::BSTArray<CombatProjectileDebugData::ProjectileData *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140ff71d0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140ff71d0

// @f4 0x140ff71e0
// BSTArray<BSTTuple<NiPoint3,NiPoint3>,BSTArrayHeapAllocator>::BSTArray<BSTTuple<NiPoint3,NiPoint3>,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140ff71f0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_2(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140ff71f0

// @f4 0x140ff7500
// CombatProjectileAimController::CombatProjectileAimController
namespace f4m_140ff7510 {
extern uint8_t DAT_142c4cc38[];
extern uint8_t DAT_142d591a8[];
extern uint8_t DAT_142d593b8[];
extern uint32_t NiRefObject_ms_uiObjects;
void BSFixedString_ctor_2(uint64_t, uint64_t);

uint64_t * CombatProjectileAimController_ctor(uint64_t *argument1,int64_t argument2)

{
  int64_t value1;
  
  *(uint32_t *)(argument1 + 1) = 0;
  *argument1 = (uint64_t)DAT_142c4cc38;
  _InterlockedIncrement((long *)(&NiRefObject_ms_uiObjects));
  *argument1 = (uint64_t)DAT_142d591a8;
  argument1[2] = *(uint64_t *)(argument2 + 0x10);
  *(uint32_t *)(argument1 + 3) = *(uint32_t *)(argument2 + 0x18);
  *(uint32_t *)((int64_t)argument1 + 0x1c) = *(uint32_t *)(argument2 + 0x1c);
  *(uint32_t *)(argument1 + 4) = *(uint32_t *)(argument2 + 0x20);
  *(uint32_t *)((int64_t)argument1 + 0x24) = *(uint32_t *)(argument2 + 0x24);
  *(uint32_t *)(argument1 + 5) = *(uint32_t *)(argument2 + 0x28);
  *(uint32_t *)((int64_t)argument1 + 0x2c) = *(uint32_t *)(argument2 + 0x2c);
  *(uint32_t *)(argument1 + 6) = *(uint32_t *)(argument2 + 0x30);
  *(uint32_t *)((int64_t)argument1 + 0x34) = *(uint32_t *)(argument2 + 0x34);
  argument1[7] = *(uint64_t *)(argument2 + 0x38);
  *argument1 = (uint64_t)DAT_142d593b8;
  argument1[8] = *(uint64_t *)(argument2 + 0x40);
  *(uint32_t *)(argument1 + 9) = *(uint32_t *)(argument2 + 0x48);
  *(uint32_t *)((int64_t)argument1 + 0x4c) = *(uint32_t *)(argument2 + 0x4c);
  *(uint32_t *)(argument1 + 10) = *(uint32_t *)(argument2 + 0x50);
  *(uint32_t *)((int64_t)argument1 + 0x54) = *(uint32_t *)(argument2 + 0x54);
  *(uint32_t *)(argument1 + 0xb) = *(uint32_t *)(argument2 + 0x58);
  *(uint32_t *)((int64_t)argument1 + 0x5c) = *(uint32_t *)(argument2 + 0x5c);
  *(uint32_t *)(argument1 + 0xc) = *(uint32_t *)(argument2 + 0x60);
  *(uint32_t *)((int64_t)argument1 + 100) = *(uint32_t *)(argument2 + 100);
  *(uint32_t *)(argument1 + 0xd) = *(uint32_t *)(argument2 + 0x68);
  *(uint64_t *)((int64_t)argument1 + 0x6c) = *(uint64_t *)(argument2 + 0x6c);
  *(uint32_t *)((int64_t)argument1 + 0x74) = *(uint32_t *)(argument2 + 0x74);
  *(uint32_t *)(argument1 + 0xf) = *(uint32_t *)(argument2 + 0x78);
  *(uint32_t *)((int64_t)argument1 + 0x7c) = *(uint32_t *)(argument2 + 0x7c);
  *(uint32_t *)(argument1 + 0x10) = *(uint32_t *)(argument2 + 0x80);
  *(uint32_t *)((int64_t)argument1 + 0x84) = *(uint32_t *)(argument2 + 0x84);
  *(uint32_t *)(argument1 + 0x11) = *(uint32_t *)(argument2 + 0x88);
  *(uint32_t *)((int64_t)argument1 + 0x8c) = *(uint32_t *)(argument2 + 0x8c);
  *(uint32_t *)(argument1 + 0x12) = *(uint32_t *)(argument2 + 0x90);
  *(uint32_t *)((int64_t)argument1 + 0x94) = *(uint32_t *)(argument2 + 0x94);
  *(uint32_t *)(argument1 + 0x13) = *(uint32_t *)(argument2 + 0x98);
  *(uint32_t *)((int64_t)argument1 + 0x9c) = *(uint32_t *)(argument2 + 0x9c);
  *(uint32_t *)(argument1 + 0x14) = *(uint32_t *)(argument2 + 0xa0);
  *(uint32_t *)((int64_t)argument1 + 0xa4) = *(uint32_t *)(argument2 + 0xa4);
  *(uint32_t *)(argument1 + 0x15) = *(uint32_t *)(argument2 + 0xa8);
  *(uint64_t *)((int64_t)argument1 + 0xac) = *(uint64_t *)(argument2 + 0xac);
  *(uint32_t *)((int64_t)argument1 + 0xb4) = *(uint32_t *)(argument2 + 0xb4);
  argument1[0x17] = *(uint64_t *)(argument2 + 0xb8);
  value1 = *(int64_t *)(argument2 + 0xb8);
  if (value1 != 0) {
        _InterlockedIncrement((long *)((int *)(value1 + 8)));
  }
  argument1[0x17] = value1;
  *(uint32_t *)(argument1 + 0x18) = *(uint32_t *)(argument2 + 0xc0);
  BSFixedString_ctor_2((uint64_t)(argument1 + 0x19),(uint64_t)(argument2 + 200));
  return argument1;
}
}   // namespace f4m_140ff7510

// @f4 0x140ff76c0
// CombatProjectileAimController::CombatProjectileAimController   combataimcontroller.h:213
namespace f4m_140ff76d0 {
// src: RTTI (CombatProjectileAimController : CombatAimController : CombatObject : NiRefObject). Constructor: the
// NiRefObject part counts the new object, the aim-controller parts clear their state (unset angles = -FLT_MAX), and
// the projectile controller adds its own fields and an empty name.

extern volatile long NiRefObject_ms_uiObjects;   // NiRefObject live object count

void BSFixedString_ctor_3(void* string) throw();   // BSFixedString default constructor

class BSFixedString
{
public:
    BSFixedString() { BSFixedString_ctor_3(this); }

    const char* data;
};

// src: RTTI (NiRefObject)
class NiRefObject
{
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();

    uint32_t m_uiRefCount;   // 08
};

// src: RTTI (CombatAimController)
class __declspec(novtable) CombatAimController : public NiRefObject
{
public:
    CombatAimController() : unk24(0), unk34(0) {}

    char unk10[0x24 - 0x10];
    uint32_t unk24;          // 24
    char unk28[0x34 - 0x28];
    uint32_t unk34;          // 34
    struct AngleRange
    {
        AngleRange() : minAngle(-3.402823466e+38f), maxAngle(-3.402823466e+38f) {}
        float minAngle;
        float maxAngle;
    } angles;                // 38
};

// src: RTTI (CombatProjectileAimController)
class CombatProjectileAimController : public CombatAimController
{
public:
    CombatProjectileAimController();
    virtual ~CombatProjectileAimController();

    char unk40[0xac - 0x40];
    struct Pair { Pair() : a(0), b(0) {} uint32_t a; uint32_t b; } unkac;   // ac
    uint32_t unkb4;          // b4
    struct Ptr { Ptr() : p(0) {} void* p; } unkb8;                         // b8
    struct Angle { Angle() : v(-3.402823466e+38f) {} float v; } unkc0;     // c0
    BSFixedString name;      // c8
};

CombatProjectileAimController::CombatProjectileAimController()
{
}
}   // namespace f4m_140ff76d0

// @f4 0x140ff79b0
// BSTArray<CombatProjectileDebugData::ProjectileData *,BSTArrayHeapAllocator>::~BSTArray<CombatProjectileDebugData::ProjectileData *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140ff79c0 {
struct CombatProjectileDebugData_ProjectileData;  // CombatProjectileDebugData::ProjectileData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<CombatProjectileDebugData::ProjectileData*, BSTArrayHeapAllocator>
struct CombatProjectileDebugData_ProjectileDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void CombatProjectileDebugData_ProjectileDataPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140ff79c0

// @f4 0x140ff79f0
// BSTArray<BSTTuple<NiPoint3,NiPoint3>,BSTArrayHeapAllocator>::~BSTArray<BSTTuple<NiPoint3,NiPoint3>,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140ff7a00 {
struct BSTTupleNiPoint3NiPoint3;  // BSTTuple<NiPoint3,NiPoint3>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<NiPoint3,NiPoint3>, BSTArrayHeapAllocator>
struct BSTTupleNiPoint3NiPoint3Array : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleNiPoint3NiPoint3Array::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140ff7a00

// @f4 0x140ff7ac0
// CombatMatchTargetAimController::~CombatMatchTargetAimController
namespace f4m_140ff7ad0 {
extern "C" void* DAT_142d591a8;
extern "C" void* DAT_142d59178;
extern "C" void CombatController_RemoveAimController(void* ptr, void* self);
extern "C" void CombatObjectBase_dtor(void* self);

extern "C" void CombatMatchTargetAimController_dtor(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *reinterpret_cast<void**>(p) = &DAT_142d591a8;
    void* field = *reinterpret_cast<void**>(p + 0x10);
    if (field != nullptr) {
        CombatController_RemoveAimController(field, self);
    }
    *reinterpret_cast<void**>(p) = &DAT_142d59178;
    CombatObjectBase_dtor(self);
}
}   // namespace f4m_140ff7ad0

// @f4 0x140ff7b00
// CombatMeleeAimController::~CombatMeleeAimController
namespace f4m_140ff7b10 {
extern "C" void* DAT_142d591a8;
extern "C" void* DAT_142d59178;
extern "C" void CombatController_RemoveAimController(void* ptr, void* self);
extern "C" void CombatObjectBase_dtor(void* self);

extern "C" void CombatMeleeAimController_dtor(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *reinterpret_cast<void**>(p) = &DAT_142d591a8;
    void* field = *reinterpret_cast<void**>(p + 0x10);
    if (field != nullptr) {
        CombatController_RemoveAimController(field, self);
    }
    *reinterpret_cast<void**>(p) = &DAT_142d59178;
    CombatObjectBase_dtor(self);
}
}   // namespace f4m_140ff7b10

// @f4 0x140ff7b40
// CombatProjectileAimController::~CombatProjectileAimController
namespace f4m_140ff7b50 {
uint64_t BSFixedString_dtor(uint64_t);
uint64_t CombatObjectBase_dtor(uint64_t);
uint64_t CombatController_RemoveAimController(uint64_t, uint64_t);
class DispatchInterface140ff7b50_2a {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

extern unsigned char DAT_142d591a8[];
extern unsigned char DAT_142d59178[];

uint64_t CombatProjectileAimController_dtor(uint64_t arg1)
{
    BSFixedString_dtor((arg1 + 0xc8));
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0xb8);
    if (value2 == 0) {
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d591a8);
        if (value3 == 0) {
            *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d59178);
            return CombatObjectBase_dtor(arg1);
        }
        const uint64_t callResult2 = CombatController_RemoveAimController(value3, arg1);
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d59178);
        return CombatObjectBase_dtor(arg1);
    }
    const uint32_t atomicValue3 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value2 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue3 != 0) {
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d591a8);
        if (value4 == 0) {
            *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d59178);
            return CombatObjectBase_dtor(arg1);
        }
        const uint64_t callResult2 = CombatController_RemoveAimController(value4, arg1);
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d59178);
        return CombatObjectBase_dtor(arg1);
    }
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value2);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface140ff7b50_2a*>(value2)->Invoke();
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d591a8);
    if (value6 == 0) {
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d59178);
        return CombatObjectBase_dtor(arg1);
    }
    CombatController_RemoveAimController(value6, arg1);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d59178);
    return CombatObjectBase_dtor(arg1);
}
}   // namespace f4m_140ff7b50

// @f4 0x140ff7ba0
// CombatProjectileDebugData::~CombatProjectileDebugData   combataimcontroller.h:348
namespace f4m_140ff7bb0 {
// src: RTTI (CombatProjectileDebugData). Destructor: deletes every entry of its array (+0x10) through a visitor
// (BSTArray_ForEach), frees the array, then the array member and the base part (CombatObjectBase_dtor).

void BSTArrayBase_dtor(BSTArrayBase* base) throw();                     // ~BSTArrayBase
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator) throw();       // ~BSTArrayHeapAllocator

struct DeleteEntries140ff7bb0
{
};

struct EntryArray140ff7bb0
{
    ~EntryArray140ff7bb0() throw()
    {
        clear();
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    void clear() throw()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
    }

    void BSTArray_ForEach(DeleteEntries140ff7bb0& visitor) throw();   // visits every entry

    BSTArrayHeapAllocator allocator;   // 00
    BSTArrayBase base;                 // 10
};

class CombatDebugData140ff7bb0;
void CombatObjectBase_dtor(CombatDebugData140ff7bb0* data) throw();

class __declspec(novtable) CombatDebugData140ff7bb0
{
public:
    virtual ~CombatDebugData140ff7bb0() { CombatObjectBase_dtor(this); }

    char unk08[0x10 - 0x08];
};

// src: RTTI (CombatProjectileDebugData)
class CombatProjectileDebugData : public CombatDebugData140ff7bb0
{
public:
    virtual ~CombatProjectileDebugData();

    EntryArray140ff7bb0 entries;   // 10
};

CombatProjectileDebugData::~CombatProjectileDebugData()
{
    DeleteEntries140ff7bb0 visitor;
    entries.BSTArray_ForEach(visitor);
    entries.clear();
}
}   // namespace f4m_140ff7bb0

// @f4 0x140ff7c20
// CombatTrackTargetAimController::~CombatTrackTargetAimController
namespace f4m_140ff7c30 {
extern "C" void* DAT_142d591a8;
extern "C" void* DAT_142d59178;
extern "C" void CombatController_RemoveAimController(void* ptr, void* self);
extern "C" void CombatObjectBase_dtor(void* self);

extern "C" void CombatTrackTargetAimController_dtor(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *reinterpret_cast<void**>(p) = &DAT_142d591a8;
    void* field = *reinterpret_cast<void**>(p + 0x10);
    if (field != nullptr) {
        CombatController_RemoveAimController(field, self);
    }
    *reinterpret_cast<void**>(p) = &DAT_142d59178;
    CombatObjectBase_dtor(self);
}
}   // namespace f4m_140ff7c30

// @f4 0x140ff7d00
// BSContainer::ArrayElementDeleter<CombatProjectileDebugData::ProjectileData>::operator()   bstarrayalg.h:114
namespace f4m_140ff7d10 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
    uint8_t pad14[0x4];
    Object2* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1(Object*);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*);
void* BSTArrayHeapAllocator_dtor(void*);

int BSContainer_ArrayElementDeleter_op_call(void* apArg1, Object* apArg2)
{
    if (apArg2 != 0)
    {
        if (apArg2->m18 != 0)
        {
            Object3* sub = (Object3*)&apArg2->m18->m20;
            long result = _InterlockedExchangeAdd((long*)&sub->m8, -1);
            if (((result - 1) & 0x3ff) == 0)
            {
                sub->vf1(apArg2);
            }
        }
        if (apArg2->m0 != 0)
        {
            BSTArrayHeapAllocator_Deallocate(apArg2);
            apArg2->m10 = 0;
        }
        BSTArrayBase_dtor(&apArg2->m10);
        BSTArrayHeapAllocator_dtor(apArg2);
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg2, 0);
    }
    return 1;
}
}   // namespace f4m_140ff7d10

// @f4 0x140ff7da0
// AutoRegisterCombatObject<CombatAimController>::`scalar deleting destructor'
namespace f4m_140ff7db0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatAimController;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatAimController@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatAimController, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatAimController@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatAimController, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatAimController@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatAimController@@@@)
template <>
class AutoRegisterCombatObject<CombatAimController> : public AutoRegisterCreator<CombatAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatAimController>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatAimController>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatAimController>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140ff7db0

// @f4 0x140ff7df0
// AutoRegisterCombatObject<CombatDisableAimController>::`scalar deleting destructor'
namespace f4m_140ff7e00 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatDisableAimController;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatDisableAimController@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatDisableAimController, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatDisableAimController@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatDisableAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatDisableAimController, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatDisableAimController@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatDisableAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatDisableAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatDisableAimController@@@@)
template <>
class AutoRegisterCombatObject<CombatDisableAimController> : public AutoRegisterCreator<CombatDisableAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatDisableAimController>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatDisableAimController>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatDisableAimController>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140ff7e00

// @f4 0x140ff7e40
// AutoRegisterCombatObject<CombatMatchTargetAimController>::`scalar deleting destructor'
namespace f4m_140ff7e50 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatMatchTargetAimController;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatMatchTargetAimController@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatMatchTargetAimController, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatMatchTargetAimController@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatMatchTargetAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatMatchTargetAimController, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatMatchTargetAimController@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatMatchTargetAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatMatchTargetAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatMatchTargetAimController@@@@)
template <>
class AutoRegisterCombatObject<CombatMatchTargetAimController> : public AutoRegisterCreator<CombatMatchTargetAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatMatchTargetAimController>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatMatchTargetAimController>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatMatchTargetAimController>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140ff7e50

// @f4 0x140ff7e90
// AutoRegisterCombatObject<CombatMeleeAimController>::`scalar deleting destructor'
namespace f4m_140ff7ea0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatMeleeAimController;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatMeleeAimController@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatMeleeAimController, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatMeleeAimController@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatMeleeAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatMeleeAimController, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatMeleeAimController@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatMeleeAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatMeleeAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatMeleeAimController@@@@)
template <>
class AutoRegisterCombatObject<CombatMeleeAimController> : public AutoRegisterCreator<CombatMeleeAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatMeleeAimController>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatMeleeAimController>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatMeleeAimController>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140ff7ea0

// @f4 0x140ff7ee0
// AutoRegisterCombatObject<CombatProjectileAimController>::`scalar deleting destructor'
namespace f4m_140ff7ef0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatProjectileAimController;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatProjectileAimController@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatProjectileAimController, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatProjectileAimController@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatProjectileAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatProjectileAimController, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatProjectileAimController@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatProjectileAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatProjectileAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatProjectileAimController@@@@)
template <>
class AutoRegisterCombatObject<CombatProjectileAimController> : public AutoRegisterCreator<CombatProjectileAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatProjectileAimController>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatProjectileAimController>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatProjectileAimController>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140ff7ef0

// @f4 0x140ff7f30
// AutoRegisterCombatObject<CombatProjectileDebugData>::`scalar deleting destructor'
namespace f4m_140ff7f40 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatProjectileDebugData;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatProjectileDebugData@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatProjectileDebugData, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatProjectileDebugData@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatProjectileDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatProjectileDebugData, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatProjectileDebugData@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatProjectileDebugData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatProjectileDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatProjectileDebugData@@@@)
template <>
class AutoRegisterCombatObject<CombatProjectileDebugData> : public AutoRegisterCreator<CombatProjectileDebugData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatProjectileDebugData>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatProjectileDebugData>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatProjectileDebugData>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140ff7f40

// @f4 0x140ff7f80
// AutoRegisterCombatObject<CombatTrackTargetAimController>::`scalar deleting destructor'
namespace f4m_140ff7f90 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatTrackTargetAimController;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatTrackTargetAimController@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatTrackTargetAimController, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatTrackTargetAimController@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatTrackTargetAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatTrackTargetAimController, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatTrackTargetAimController@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatTrackTargetAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatTrackTargetAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatTrackTargetAimController@@@@)
template <>
class AutoRegisterCombatObject<CombatTrackTargetAimController> : public AutoRegisterCreator<CombatTrackTargetAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatTrackTargetAimController>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatTrackTargetAimController>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatTrackTargetAimController>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140ff7f90

// @f4 0x140ff7fd0
// AutoRegisterCreator<CombatAimController,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::`scalar deleting destructor'
namespace f4m_140ff7fe0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatAimController;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatAimController@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatAimController, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatAimController@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatAimController, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatAimController@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140ff7fe0

// @f4 0x140ff8020
// AutoRegisterCreator<CombatDisableAimController,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::`scalar deleting destructor'
namespace f4m_140ff8030 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatDisableAimController;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatDisableAimController@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatDisableAimController, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatDisableAimController@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatDisableAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatDisableAimController, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatDisableAimController@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatDisableAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatDisableAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatDisableAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatDisableAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatDisableAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140ff8030

// @f4 0x140ff8070
// AutoRegisterCreator<CombatMatchTargetAimController,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::`scalar deleting destructor'
namespace f4m_140ff8080 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatMatchTargetAimController;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatMatchTargetAimController@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatMatchTargetAimController, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatMatchTargetAimController@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatMatchTargetAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatMatchTargetAimController, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatMatchTargetAimController@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatMatchTargetAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatMatchTargetAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatMatchTargetAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatMatchTargetAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatMatchTargetAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140ff8080

// @f4 0x140ff80c0
// AutoRegisterCreator<CombatMeleeAimController,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::`scalar deleting destructor'
namespace f4m_140ff80d0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatMeleeAimController;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatMeleeAimController@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatMeleeAimController, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatMeleeAimController@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatMeleeAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatMeleeAimController, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatMeleeAimController@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatMeleeAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatMeleeAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatMeleeAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatMeleeAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatMeleeAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140ff80d0

// @f4 0x140ff8110
// AutoRegisterCreator<CombatProjectileAimController,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::`scalar deleting destructor'
namespace f4m_140ff8120 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatProjectileAimController;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatProjectileAimController@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatProjectileAimController, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatProjectileAimController@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatProjectileAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatProjectileAimController, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatProjectileAimController@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatProjectileAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatProjectileAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatProjectileAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatProjectileAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatProjectileAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140ff8120

// @f4 0x140ff8160
// AutoRegisterCreator<CombatProjectileDebugData,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::`scalar deleting destructor'
namespace f4m_140ff8170 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatProjectileDebugData;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatProjectileDebugData@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatProjectileDebugData, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatProjectileDebugData@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatProjectileDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatProjectileDebugData, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatProjectileDebugData@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatProjectileDebugData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatProjectileDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatProjectileDebugData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatProjectileDebugData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatProjectileDebugData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140ff8170

// @f4 0x140ff81b0
// AutoRegisterCreator<CombatTrackTargetAimController,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::`scalar deleting destructor'
namespace f4m_140ff81c0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatTrackTargetAimController;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatTrackTargetAimController@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatTrackTargetAimController, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatTrackTargetAimController@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatTrackTargetAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatTrackTargetAimController, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatTrackTargetAimController@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatTrackTargetAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatTrackTargetAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatTrackTargetAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatTrackTargetAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatTrackTargetAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140ff81c0

// @f4 0x140ff8200
// AutoRegisterFactory<BSTDerivedCreator<CombatAimController,CombatObjectBase>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::`scalar deleting destructor'
namespace f4m_140ff8210 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatAimController;

class CombatObjectBase;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatAimController@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatAimController, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatAimController@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatAimController, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140ff8210

// @f4 0x140ff8250
// AutoRegisterFactory<BSTDerivedCreator<CombatDisableAimController,CombatObjectBase>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::`scalar deleting destructor'
namespace f4m_140ff8260 {
// AutoRegisterFactory_scalar_deleting_destructor: deleting destructor of the auto-registered creator for CombatDisableAimController
// objects. Unwinds to IBSTCreator<CombatObjectBase>, then returns the object to its pool when
// bit 0 of a_flags asks for it.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool DAT_1438cc980;
extern PoolState DAT_1438cce00;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void MemoryManager_Deallocate(InstancePool* a_pool, void* a_block, int a_unk);

class CombatObjectBase;

template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

class CombatDisableAimControllerCreator : public IBSTCreator<CombatObjectBase>
{
public:
    CombatDisableAimControllerCreator* AutoRegisterFactory_scalar_deleting_destructor(unsigned int a_flags);
};

CombatDisableAimControllerCreator* CombatDisableAimControllerCreator::AutoRegisterFactory_scalar_deleting_destructor(unsigned int a_flags)
{
    this->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (a_flags & 1) {
        if (DAT_1438cce00.state != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_140ff8260

// @f4 0x140ff82a0
// AutoRegisterFactory<BSTDerivedCreator<CombatMatchTargetAimController,CombatObjectBase>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::`scalar deleting destructor'
namespace f4m_140ff82b0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatMatchTargetAimController;

class CombatObjectBase;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatMatchTargetAimController@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatMatchTargetAimController, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatMatchTargetAimController@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatMatchTargetAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatMatchTargetAimController, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatMatchTargetAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatMatchTargetAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatMatchTargetAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140ff82b0

// @f4 0x140ff82f0
// AutoRegisterFactory<BSTDerivedCreator<CombatMeleeAimController,CombatObjectBase>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::`scalar deleting destructor'
namespace f4m_140ff8300 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatMeleeAimController;

class CombatObjectBase;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatMeleeAimController@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatMeleeAimController, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatMeleeAimController@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatMeleeAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatMeleeAimController, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatMeleeAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatMeleeAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatMeleeAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140ff8300

// @f4 0x140ff8340
// AutoRegisterFactory<BSTDerivedCreator<CombatProjectileAimController,CombatObjectBase>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::`scalar deleting destructor'
namespace f4m_140ff8350 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatProjectileAimController;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatProjectileAimController@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatProjectileAimController, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatProjectileAimController@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatProjectileAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatProjectileAimController, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatProjectileAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatProjectileAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatProjectileAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140ff8350

// @f4 0x140ff8390
// AutoRegisterFactory<BSTDerivedCreator<CombatProjectileDebugData,CombatObjectBase>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::`scalar deleting destructor'
namespace f4m_140ff83a0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatProjectileDebugData;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatProjectileDebugData@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatProjectileDebugData, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatProjectileDebugData@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatProjectileDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatProjectileDebugData, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatProjectileDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatProjectileDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatProjectileDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140ff83a0

// @f4 0x140ff83e0
// AutoRegisterFactory<BSTDerivedCreator<CombatTrackTargetAimController,CombatObjectBase>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::`scalar deleting destructor'
namespace f4m_140ff83f0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatTrackTargetAimController;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatTrackTargetAimController@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatTrackTargetAimController, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatTrackTargetAimController@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatTrackTargetAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatTrackTargetAimController, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatTrackTargetAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatTrackTargetAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatTrackTargetAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140ff83f0

// @f4 0x140ff8430
// BSTDerivedCreator<CombatAimController,CombatObjectBase>::`scalar deleting destructor'
namespace f4m_140ff8440 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatAimController;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatAimController@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatAimController, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatAimController, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatAimController, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatAimController, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140ff8440

// @f4 0x140ff8480
// BSTDerivedCreator<CombatDisableAimController,CombatObjectBase>::`scalar deleting destructor'
namespace f4m_140ff8490 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatDisableAimController;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatDisableAimController@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatDisableAimController, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatDisableAimController, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatDisableAimController, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatDisableAimController, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140ff8490

// @f4 0x140ff84d0
// BSTDerivedCreator<CombatMatchTargetAimController,CombatObjectBase>::`scalar deleting destructor'
namespace f4m_140ff84e0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatMatchTargetAimController;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatMatchTargetAimController@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatMatchTargetAimController, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatMatchTargetAimController, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatMatchTargetAimController, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatMatchTargetAimController, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140ff84e0

// @f4 0x140ff8520
// BSTDerivedCreator<CombatMeleeAimController,CombatObjectBase>::`scalar deleting destructor'
namespace f4m_140ff8530 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatMeleeAimController;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatMeleeAimController@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatMeleeAimController, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatMeleeAimController, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatMeleeAimController, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatMeleeAimController, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140ff8530

// @f4 0x140ff8570
// BSTDerivedCreator<CombatProjectileAimController,CombatObjectBase>::`scalar deleting destructor'
namespace f4m_140ff8580 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatProjectileAimController;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatProjectileAimController@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatProjectileAimController, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatProjectileAimController, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatProjectileAimController, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatProjectileAimController, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140ff8580

// @f4 0x140ff85c0
// BSTDerivedCreator<CombatProjectileDebugData,CombatObjectBase>::`scalar deleting destructor'
namespace f4m_140ff85d0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatProjectileDebugData;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatProjectileDebugData@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatProjectileDebugData, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatProjectileDebugData, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatProjectileDebugData, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatProjectileDebugData, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140ff85d0

// @f4 0x140ff8610
// BSTDerivedCreator<CombatTrackTargetAimController,CombatObjectBase>::`scalar deleting destructor'
namespace f4m_140ff8620 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatTrackTargetAimController;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatTrackTargetAimController@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatTrackTargetAimController, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatTrackTargetAimController, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatTrackTargetAimController, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatTrackTargetAimController, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140ff8620

// @f4 0x140ff8660
// CombatAimController::`scalar deleting destructor'
namespace f4m_140ff8670 {
extern "C" void* DAT_142d591a8;
extern "C" void* DAT_142d59178;
extern "C" void CombatController_RemoveAimController(void* self, void* owner);
extern "C" void CombatObjectBase_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct CombatAimController_140ff8670 {
    void* vtable;
    uint32_t unk08;
    uint32_t unk0c;
    void* unk10;
};

extern "C" CombatAimController_140ff8670* CombatAimController_scalar_deleting_destructor(CombatAimController_140ff8670* self, uint32_t flags)
{
    self->vtable = &DAT_142d591a8;
    if (self->unk10 != nullptr) {
        CombatController_RemoveAimController(self->unk10, self);
    }
    self->vtable = &DAT_142d59178;
    CombatObjectBase_dtor(self);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_140ff8670

// @f4 0x140ff86e0
// CombatAimControllerBase::`scalar deleting destructor'
namespace f4m_140ff86f0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void CombatObjectBase_dtor(void* object);

// src: RTTI (CombatAimControllerBase, vtable slot 0 is its scalar deleting destructor)
class CombatAimControllerBase
{
public:
	virtual ~CombatAimControllerBase() { CombatObjectBase_dtor(this); }

	void* CombatAimControllerBase_scalar_deleting_destructor(unsigned int flags);
};

void* CombatAimControllerBase::CombatAimControllerBase_scalar_deleting_destructor(unsigned int flags)
{
	this->CombatAimControllerBase::~CombatAimControllerBase();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140ff86f0

// @f4 0x140ff8740
// CombatDisableAimController::`scalar deleting destructor'
namespace f4m_140ff8750 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    uint8_t pad18[0x1c];
    int m34; // +0x34
};

extern int DAT_1438cce00;
extern unsigned char DAT_142d59178[];
extern unsigned char DAT_142d591a8[];
extern unsigned char DAT_142d59468[];
extern unsigned char DAT_1438cc980[];
void* CombatController_RemoveAimController(void*, Object*);
void* CombatDisableAimController_SetAttackingDisabled(Object*, int);
void* CombatObjectBase_dtor(Object*);
void* MemoryManager_Deallocate(void*, Object*, int);
void* MemoryManager_UpdateInitState(void*, void*);

Object* CombatDisableAimController_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142d59468;
    if ((apArg1->m34 & 0x80000000) != 0)
    {
        CombatDisableAimController_SetAttackingDisabled(apArg1, 0);
    }
    void* value2 = apArg1->m10;
    apArg1->m0 = DAT_142d591a8;
    if (value2 != 0)
    {
        CombatController_RemoveAimController(value2, apArg1);
    }
    apArg1->m0 = DAT_142d59178;
    CombatObjectBase_dtor(apArg1);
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
}   // namespace f4m_140ff8750

// @f4 0x140ff87e0
// CombatMatchTargetAimController::`scalar deleting destructor'
namespace f4m_140ff87f0 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

class CombatAimControllerBase;
struct CombatAimTarget;

void CombatObjectBase_dtor(CombatAimControllerBase* controller) throw();
void CombatController_RemoveAimController(CombatAimTarget* target, CombatAimControllerBase* controller) throw();

// Base of combat aim controllers; its destructor finishes in the combat-object destructor.
class CombatAimControllerBase
{
public:
    virtual ~CombatAimControllerBase() throw() { CombatObjectBase_dtor(this); }

    void* unk08;
};

// Aim controller that detaches itself from its target when destroyed.
class CombatAimController : public CombatAimControllerBase
{
public:
    ~CombatAimController() throw()
    {
        if (target)
            CombatController_RemoveAimController(target, this);
    }

    CombatAimTarget* target;  // 0x10
};

// Aim controller that matches the target's aim.
class CombatMatchTargetAimController : public CombatAimController
{
public:
    CombatMatchTargetAimController* CombatMatchTargetAimController_scalar_deleting_destructor(uint32_t flags);
};

// Deleting destructor: destroys the controller and frees it when asked to.
CombatMatchTargetAimController* CombatMatchTargetAimController::CombatMatchTargetAimController_scalar_deleting_destructor(uint32_t flags)
{
    this->CombatMatchTargetAimController::~CombatMatchTargetAimController();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_140ff87f0

// @f4 0x140ff8860
// CombatMeleeAimController::`scalar deleting destructor'
namespace f4m_140ff8870 {
extern "C" void* DAT_142d591a8;
extern "C" void* DAT_142d59178;
extern "C" void CombatController_RemoveAimController(void* self, void* owner);
extern "C" void CombatObjectBase_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct CombatAimController_140ff8670 {
    void* vtable;
    uint32_t unk08;
    uint32_t unk0c;
    void* unk10;
};

extern "C" CombatAimController_140ff8670* CombatMeleeAimController_scalar_deleting_destructor(CombatAimController_140ff8670* self, uint32_t flags)
{
    self->vtable = &DAT_142d591a8;
    if (self->unk10 != nullptr) {
        CombatController_RemoveAimController(self->unk10, self);
    }
    self->vtable = &DAT_142d59178;
    CombatObjectBase_dtor(self);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_140ff8870

// @f4 0x140ff88e0
// CombatProjectileAimController::`scalar deleting destructor'
namespace f4m_140ff88f0 {
extern const void* const DAT_142d591a8;   // CombatAimController vtable
extern const void* const DAT_142d59178;   // CombatAimControllerBase vtable
extern int DAT_1438cce00;                 // memory manager initialisation state
extern uint8_t DAT_1438cc980[];           // memory manager
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);
void BSFixedString_dtor(void* string);         // BSFixedString destructor

struct CombatProjectileAimTarget {
    virtual void DeleteThis0();
    virtual void DeleteThis();
    volatile long refCount;
};

struct CombatProjectileAimController {
    const void* vtable;
    void* unk08;
    void* registration;
    uint8_t unk18[0xb8 - 0x18];
    CombatProjectileAimTarget* target;
    uint8_t unkc0[8];
    uint8_t name[8];
};

void CombatController_RemoveAimController(void* registration, CombatProjectileAimController* controller);
void CombatObjectBase_dtor(CombatProjectileAimController* controller);

// src: RTTI (CombatProjectileAimController vtable slot 0, the scalar deleting destructor)
CombatProjectileAimController* CombatProjectileAimController_ScalarDeletingDestructor(
    CombatProjectileAimController* controller, uint32_t flags)
{
    BSFixedString_dtor(controller->name);
    CombatProjectileAimTarget* target = controller->target;
    if (target && _InterlockedDecrement(&target->refCount) == 0) {
        target->DeleteThis();
    }
    controller->vtable = &DAT_142d591a8;
    if (controller->registration) {
        CombatController_RemoveAimController(controller->registration, controller);
    }
    controller->vtable = &DAT_142d59178;
    CombatObjectBase_dtor(controller);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, controller, 0);
    }
    return controller;
}
}   // namespace f4m_140ff88f0

// @f4 0x140ff8990
// CombatProjectileDebugData::`scalar deleting destructor'
namespace f4m_140ff89a0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatProjectileDebugData;

void CombatProjectileDebugData_dtor(CombatProjectileDebugData* object);  // CombatProjectileDebugData's destructor

// src: RTTI (slot 0 of CombatProjectileDebugData's vtable, .?AVCombatProjectileDebugData@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatProjectileDebugData* object, unsigned int flags)
{
    CombatProjectileDebugData_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140ff89a0

// @f4 0x140ff89f0
// CombatTrackTargetAimController::`scalar deleting destructor'
namespace f4m_140ff8a00 {
// Deleting destructor of CombatTrackTargetAimController (vtable slot 0): it runs the destructor
// chain and then returns the object's block to the main heap.
// src: RTTI (??_7CombatTrackTargetAimController@@6B@, ??_7CombatAimController@@6B@,
// ??_7CombatAimControllerBase@@6B@); the name Destroy follows the engine's own destroying helpers.

void CombatController_RemoveAimController(void* object, void* owner);
void CombatObjectBase_dtor(void* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, unsigned int flags);

// Heap state of the main memory manager: its type is set once before first use.
extern int DAT_1438cce00;
extern int DAT_1438cc980;

// Base of the aim controllers; the destructor releases the reference it holds on the owner.
struct CombatAimControllerBase
{
    virtual ~CombatAimControllerBase() throw() { CombatObjectBase_dtor(this); }

    void* m_unk08;
};

// Shared part of every aim controller: the block at 0x10 is detached from its owner.
struct CombatAimController : CombatAimControllerBase
{
    virtual ~CombatAimController() throw()
    {
        if (m_p10)
            CombatController_RemoveAimController(m_p10, this);
    }

    void* m_p10;
};

struct CombatTrackTargetAimController : CombatAimController
{
    void* Destroy(unsigned int flags);
};

void* CombatTrackTargetAimController::Destroy(unsigned int flags)
{
    this->CombatAimController::~CombatAimController();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_140ff8a00

// @f4 0x140ff8a70
// CombatProjectileDebugData::ProjectileData::`scalar deleting destructor'
namespace f4m_140ff8a80 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
    uint8_t pad14[0x4];
    Object2* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1(int);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*);
void* BSTArrayHeapAllocator_dtor(void*);

void* CombatProjectileDebugData_ProjectileData_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->m18 != 0)
    {
        Object3* sub = (Object3*)&apArg1->m18->m20;
        long result = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result - 1) & 0x3ff) == 0)
        {
            sub->vf1(apArg2);
        }
    }
    if (apArg1->m0 != 0)
    {
        BSTArrayHeapAllocator_Deallocate(apArg1);
        apArg1->m10 = 0;
    }
    BSTArrayBase_dtor(&apArg1->m10);
    BSTArrayHeapAllocator_dtor(apArg1);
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
}   // namespace f4m_140ff8a80

// @f4 0x140ff8b10
// BSTArray<CombatProjectileDebugData::ProjectileData *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140ff8b20 {
struct CombatProjectileDebugData_ProjectileData;  // CombatProjectileDebugData::ProjectileData

// BSTArray<CombatProjectileDebugData::ProjectileData*, BSTArrayHeapAllocator>
struct CombatProjectileDebugData_ProjectileDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void CombatProjectileDebugData_ProjectileDataPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140ff8b20

// @f4 0x140ff8b40
// BSTArray<BSTTuple<NiPoint3,NiPoint3>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140ff8b50 {
struct BSTTupleNiPoint3NiPoint3;  // BSTTuple<NiPoint3,NiPoint3>

// BSTArray<BSTTuple<NiPoint3,NiPoint3>, BSTArrayHeapAllocator>
struct BSTTupleNiPoint3NiPoint3Array : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleNiPoint3NiPoint3Array::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140ff8b50

// @f4 0x140ff8b70
// CombatAimController::ClearCombatController   combataimcontroller.h:124
namespace f4m_140ff8b80 {
struct Self140ff8b80 {
    void* f0;
    void* f1;
    void* value;
};

void CombatAimController_ClearCombatController(Self140ff8b80* self)
{
    self->value = nullptr;
}
}   // namespace f4m_140ff8b80

// @f4 0x140ff8b80
// BSTArray<CombatProjectileDebugData::ProjectileData *,BSTArrayHeapAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_140ff8b90 {
// Does nothing (an empty override or callback).
void BSTArray_ConstructDefaultItems()
{
}
}   // namespace f4m_140ff8b90

// @f4 0x140ff8b90
// BSTArray<BSTTuple<NiPoint3,NiPoint3>,BSTArrayHeapAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_140ff8ba0 {
// Does nothing (an empty override or callback).
void BSTArray_ConstructDefaultItems_2()
{
}
}   // namespace f4m_140ff8ba0

// @f4 0x140ff8ba0
// BSTDerivedCreator<CombatAimController,CombatObjectBase>::Create   bstcreatefactory.h:110
namespace f4m_140ff8bb0 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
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

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Makes objects of a class derived from Base.  src: modding community (Buffout 4 PDB)
template <class T, class Base>
struct BSTDerivedCreator {
    Base* Create();
};

// How many NiRefObjects exist.  src: reasoned (.data)
extern long volatile NiRefObject_ms_uiObjects;

// An object with a reference count.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();

    uint32_t refCount;
};

// The base of the combat AI objects.  src: modding community (Buffout 4 PDB, name)
class CombatObjectBase : public NiRefObject {
public:
    virtual ~CombatObjectBase();
};

// A counted pointer to a NiRefObject.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
template <class T>
struct NiPointer {
    NiPointer() : object(0) {}

    T* object;
};

// A number that starts at zero.  src: reasoned
struct Counter {
    Counter() : value(0) {}

    uint32_t value;
};

// A time that starts at the lowest float.  src: reasoned
struct Timestamp {
    Timestamp() : value(-3.402823466e+38f) {}

    float value;
};

// A pair of floats that start at the lowest float.  src: reasoned
struct FloatRange {
    FloatRange() : low(-3.402823466e+38f), high(-3.402823466e+38f) {}

    float low;
    float high;
};

// A byte that starts at 0xFF.  src: reasoned
struct ByteIndex {
    ByteIndex() : value(-1) {}

    int8_t value;
};

// Points the weapon of a combat actor.  src: RTTI (vtable name); layout src: reasoned
class CombatAimController : public CombatObjectBase {
public:
    CombatAimController()
    {
    }
    ~CombatAimController();

    uint8_t unknown10[0x14];
    Counter flags;
    uint8_t unknown28[0xc];
    Counter target;
    FloatRange angle;
};

// Allocates and constructs a new CombatAimController.  src: modding community (Buffout 4 PDB)
template <>
CombatObjectBase* BSTDerivedCreator<CombatAimController, CombatObjectBase>::Create()
{
    void* memory = GetMemoryManager().MemoryManager_Allocate(0x40, 0, false);  // sizeof(CombatAimController)
    return memory ? new (memory) CombatAimController : 0;
}
}   // namespace f4m_140ff8bb0

// @f4 0x140ff8c20
// BSTDerivedCreator<CombatDisableAimController,CombatObjectBase>::Create   bstcreatefactory.h:110
namespace f4m_140ff8c30 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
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

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Makes objects of a class derived from Base.  src: modding community (Buffout 4 PDB)
template <class T, class Base>
struct BSTDerivedCreator {
    Base* Create();
};

// How many NiRefObjects exist.  src: reasoned (.data)
extern long volatile NiRefObject_ms_uiObjects;

// An object with a reference count.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();

    uint32_t refCount;
};

// The base of the combat AI objects.  src: modding community (Buffout 4 PDB, name)
class CombatObjectBase : public NiRefObject {
public:
    virtual ~CombatObjectBase();
};

// A counted pointer to a NiRefObject.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
template <class T>
struct NiPointer {
    NiPointer() : object(0) {}

    T* object;
};

// A number that starts at zero.  src: reasoned
struct Counter {
    Counter() : value(0) {}

    uint32_t value;
};

// A time that starts at the lowest float.  src: reasoned
struct Timestamp {
    Timestamp() : value(-3.402823466e+38f) {}

    float value;
};

// A pair of floats that start at the lowest float.  src: reasoned
struct FloatRange {
    FloatRange() : low(-3.402823466e+38f), high(-3.402823466e+38f) {}

    float low;
    float high;
};

// A byte that starts at 0xFF.  src: reasoned
struct ByteIndex {
    ByteIndex() : value(-1) {}

    int8_t value;
};

// The base of this kind of combat object.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class CombatAimController : public CombatObjectBase {
public:
    CombatAimController() {}
    virtual ~CombatAimController();

    uint8_t unknown10[0x14];
    Counter flags;
    uint8_t unknown28[0xc];
    Counter target;
    FloatRange angle;
};

// An aim controller that stops aiming.  src: RTTI (vtable name); layout src: reasoned
class CombatDisableAimController : public CombatAimController {
public:
    CombatDisableAimController()
    {
    }
    ~CombatDisableAimController();

};

// Allocates and constructs a new CombatDisableAimController.  src: modding community (Buffout 4 PDB)
template <>
CombatObjectBase* BSTDerivedCreator<CombatDisableAimController, CombatObjectBase>::Create()
{
    void* memory = GetMemoryManager().MemoryManager_Allocate(0x40, 0, false);  // sizeof(CombatDisableAimController)
    return memory ? new (memory) CombatDisableAimController : 0;
}
}   // namespace f4m_140ff8c30

// @f4 0x140ff8ca0
// BSTDerivedCreator<CombatMatchTargetAimController,CombatObjectBase>::Create   bstcreatefactory.h:110
namespace f4m_140ff8cb0 {
struct FUN_140ff8cb0_Object {
    void** vtable;
    uint32_t refCount;
    uint8_t base[0x18];
    uint32_t first;
    uint8_t reserved1[0x0c];
    uint32_t second;
    uint32_t minValue;
    uint32_t maxValue;
};

void* MemoryManager_Allocate(void* pool, size_t size, size_t alignment, int flags);
void MemoryManager_UpdateInitState(void* pool, void* flag);

extern void* DAT_142c4cc38[];
extern void* DAT_142d59518[];
extern long NiRefObject_ms_uiObjects;
extern int DAT_1438cce00;
extern char DAT_1438cc980;

struct FUN_140ff8cb0_Builder {
    static FUN_140ff8cb0_Object* Construct(void* memory)
    {
        FUN_140ff8cb0_Object* object = (FUN_140ff8cb0_Object*)memory;
        object->vtable = DAT_142c4cc38;
        object->refCount = 0;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
        object->first = 0;
        object->second = 0;
        object->minValue = 0xff7fffff;
        object->maxValue = 0xff7fffff;
        object->vtable = DAT_142d59518;
        return object;
    }
};

// Factory: allocates and constructs a target aim controller, or returns null when allocation fails.
FUN_140ff8cb0_Object* BSTDerivedCreator_Create()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x40, 0, 0);
    return memory ? FUN_140ff8cb0_Builder::Construct(memory) : 0;
}
}   // namespace f4m_140ff8cb0

// @f4 0x140ff8d20
// BSTDerivedCreator<CombatMeleeAimController,CombatObjectBase>::Create   bstcreatefactory.h:110
namespace f4m_140ff8d30 {
const float kNoDistance = -FLT_MAX;

extern "C" {
extern const unsigned char DAT_142c4cc38[];
extern const unsigned char DAT_142d59308[];
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern unsigned NiRefObject_ms_uiObjects;
}

extern "C" void MemoryManager_UpdateInitState(void* heap, unsigned int* state);
extern "C" void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int flags, bool aligned);

struct AimPosition
{
    float x;
    float y;
    float z;
};

struct CombatAimObject
{
    const void* vftable;
    unsigned int refCount;
    unsigned char pad0[4];
    void* combatController;
    AimPosition aimLocation;
    unsigned int targetHandle;
    unsigned int priority;
    unsigned int currentPriority;
    unsigned int ownerId;
    unsigned int flags;
    unsigned int updateTimer;
    float maxDistance;
    float minDistance;
    unsigned char trackLastSeen;
    unsigned char pad1[11];

    static void* operator new(size_t size);
    CombatAimObject();
};

void* CombatAimObject::operator new(size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(DAT_1438cc980, (unsigned int)size, 0, false);
}

CombatAimObject::CombatAimObject()
{
    vftable = DAT_142c4cc38;
    refCount = 0;
    _InterlockedIncrement((long*)&NiRefObject_ms_uiObjects);
    targetHandle = 0;
    flags = 0;
    updateTimer = 0xff7fffff;
    maxDistance = kNoDistance;
    vftable = DAT_142d59308;
}

// src: PDB 1.10.155: BSTDerivedCreator<CombatMeleeAimController,CombatObjectBase>::Create
CombatAimObject* BSTDerivedCreator_Create_2(void* self)
{
    (void)self;
    return new CombatAimObject();
}
}   // namespace f4m_140ff8d30

// @f4 0x140ff8da0
// BSTDerivedCreator<CombatProjectileAimController,CombatObjectBase>::Create   bstcreatefactory.h:110
namespace f4m_140ff8db0 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatProjectileAimController;

template <class TDerived, class TBase> struct BSTDerivedCreator;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatProjectileAimController_ctor_2(void* memory);  // CombatProjectileAimController's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatProjectileAimController, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatProjectileAimController on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatProjectileAimController, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0xd0, 0, false);
    if (memory) {
        return CombatProjectileAimController_ctor_2(memory);
    }
    return 0;
}
}   // namespace f4m_140ff8db0

// @f4 0x140ff8df0
// BSTDerivedCreator<CombatProjectileDebugData,CombatObjectBase>::Create   bstcreatefactory.h:110
namespace f4m_140ff8e00 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatProjectileDebugData;

template <class TDerived, class TBase> struct BSTDerivedCreator;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatProjectileDebugData_ctor(void* memory);  // CombatProjectileDebugData's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatProjectileDebugData, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatProjectileDebugData on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatProjectileDebugData, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0xf8, 0, false);
    if (memory) {
        return CombatProjectileDebugData_ctor(memory);
    }
    return 0;
}
}   // namespace f4m_140ff8e00

// @f4 0x140ff8e40
// BSTDerivedCreator<CombatTrackTargetAimController,CombatObjectBase>::Create   bstcreatefactory.h:110
namespace f4m_140ff8e50 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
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

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Makes objects of a class derived from Base.  src: modding community (Buffout 4 PDB)
template <class T, class Base>
struct BSTDerivedCreator {
    Base* Create();
};

// How many NiRefObjects exist.  src: reasoned (.data)
extern long volatile NiRefObject_ms_uiObjects;

// An object with a reference count.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();

    uint32_t refCount;
};

// The base of the combat AI objects.  src: modding community (Buffout 4 PDB, name)
class CombatObjectBase : public NiRefObject {
public:
    virtual ~CombatObjectBase();
};

// A counted pointer to a NiRefObject.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
template <class T>
struct NiPointer {
    NiPointer() : object(0) {}

    T* object;
};

// A number that starts at zero.  src: reasoned
struct Counter {
    Counter() : value(0) {}

    uint32_t value;
};

// A time that starts at the lowest float.  src: reasoned
struct Timestamp {
    Timestamp() : value(-3.402823466e+38f) {}

    float value;
};

// A pair of floats that start at the lowest float.  src: reasoned
struct FloatRange {
    FloatRange() : low(-3.402823466e+38f), high(-3.402823466e+38f) {}

    float low;
    float high;
};

// A byte that starts at 0xFF.  src: reasoned
struct ByteIndex {
    ByteIndex() : value(-1) {}

    int8_t value;
};

// The base of this kind of combat object.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class CombatAimController : public CombatObjectBase {
public:
    CombatAimController() {}
    virtual ~CombatAimController();

    uint8_t unknown10[0x14];
    Counter flags;
    uint8_t unknown28[0xc];
    Counter target;
    FloatRange angle;
};

// An aim controller that follows the target.  src: RTTI (vtable name); layout src: reasoned
class CombatTrackTargetAimController : public CombatAimController {
public:
    CombatTrackTargetAimController()
    {
    }
    ~CombatTrackTargetAimController();

    void* tracked;
};

// Allocates and constructs a new CombatTrackTargetAimController.  src: modding community (Buffout 4 PDB)
template <>
CombatObjectBase* BSTDerivedCreator<CombatTrackTargetAimController, CombatObjectBase>::Create()
{
    void* memory = GetMemoryManager().MemoryManager_Allocate(0x48, 0, false);  // sizeof(CombatTrackTargetAimController)
    return memory ? new (memory) CombatTrackTargetAimController : 0;
}
}   // namespace f4m_140ff8e50

// @f4 0x140ff8ec0
// BSTDerivedCreator<CombatAimController,CombatObjectBase>::Destroy   bstcreatefactory.h:111
namespace f4m_140ff8ed0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatAimController;

template <class TDerived, class TBase> struct BSTDerivedCreator;

// src: RTTI (.?AVCombatObjectBase@@)
class CombatObjectBase : public NiRefObject {
public:
    virtual ~CombatObjectBase() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<CombatAimController, CombatObjectBase>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<CombatAimController, CombatObjectBase>* creator, CombatObjectBase* object)
{
    delete object;
}
}   // namespace f4m_140ff8ed0

// @f4 0x140ff8ee0
// BSTDerivedCreator<CombatDisableAimController,CombatObjectBase>::Destroy   bstcreatefactory.h:111
namespace f4m_140ff8ef0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatDisableAimController;

template <class TDerived, class TBase> struct BSTDerivedCreator;

// src: RTTI (.?AVCombatObjectBase@@)
class CombatObjectBase : public NiRefObject {
public:
    virtual ~CombatObjectBase() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<CombatDisableAimController, CombatObjectBase>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<CombatDisableAimController, CombatObjectBase>* creator, CombatObjectBase* object)
{
    delete object;
}
}   // namespace f4m_140ff8ef0

// @f4 0x140ff8f00
// BSTDerivedCreator<CombatMatchTargetAimController,CombatObjectBase>::Destroy   bstcreatefactory.h:111
namespace f4m_140ff8f10 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatMatchTargetAimController;

template <class TDerived, class TBase> struct BSTDerivedCreator;

// src: RTTI (.?AVCombatObjectBase@@)
class CombatObjectBase : public NiRefObject {
public:
    virtual ~CombatObjectBase() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<CombatMatchTargetAimController, CombatObjectBase>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<CombatMatchTargetAimController, CombatObjectBase>* creator, CombatObjectBase* object)
{
    delete object;
}
}   // namespace f4m_140ff8f10

// @f4 0x140ff8f20
// BSTDerivedCreator<CombatMeleeAimController,CombatObjectBase>::Destroy   bstcreatefactory.h:111
namespace f4m_140ff8f30 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatMeleeAimController;

template <class TDerived, class TBase> struct BSTDerivedCreator;

// src: RTTI (.?AVCombatObjectBase@@)
class CombatObjectBase : public NiRefObject {
public:
    virtual ~CombatObjectBase() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<CombatMeleeAimController, CombatObjectBase>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<CombatMeleeAimController, CombatObjectBase>* creator, CombatObjectBase* object)
{
    delete object;
}
}   // namespace f4m_140ff8f30

// @f4 0x140ff8f40
// BSTDerivedCreator<CombatProjectileAimController,CombatObjectBase>::Destroy   bstcreatefactory.h:111
namespace f4m_140ff8f50 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatProjectileAimController;

template <class TDerived, class TBase> struct BSTDerivedCreator;

// src: RTTI (.?AVCombatObjectBase@@)
class CombatObjectBase : public NiRefObject {
public:
    virtual ~CombatObjectBase() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<CombatProjectileAimController, CombatObjectBase>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<CombatProjectileAimController, CombatObjectBase>* creator, CombatObjectBase* object)
{
    delete object;
}
}   // namespace f4m_140ff8f50

// @f4 0x140ff8f60
// BSTDerivedCreator<CombatProjectileDebugData,CombatObjectBase>::Destroy   bstcreatefactory.h:111
namespace f4m_140ff8f70 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatProjectileDebugData;

template <class TDerived, class TBase> struct BSTDerivedCreator;

// src: RTTI (.?AVCombatObjectBase@@)
class CombatObjectBase : public NiRefObject {
public:
    virtual ~CombatObjectBase() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<CombatProjectileDebugData, CombatObjectBase>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<CombatProjectileDebugData, CombatObjectBase>* creator, CombatObjectBase* object)
{
    delete object;
}
}   // namespace f4m_140ff8f70

// @f4 0x140ff8f80
// BSTDerivedCreator<CombatTrackTargetAimController,CombatObjectBase>::Destroy   bstcreatefactory.h:111
namespace f4m_140ff8f90 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatTrackTargetAimController;

template <class TDerived, class TBase> struct BSTDerivedCreator;

// src: RTTI (.?AVCombatObjectBase@@)
class CombatObjectBase : public NiRefObject {
public:
    virtual ~CombatObjectBase() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<CombatTrackTargetAimController, CombatObjectBase>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<CombatTrackTargetAimController, CombatObjectBase>* creator, CombatObjectBase* object)
{
    delete object;
}
}   // namespace f4m_140ff8f90

// @f4 0x140ff8fa0
// BSTArray<CombatProjectileDebugData::ProjectileData *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140ff8fb0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_140ff8fb0

// @f4 0x140ff8fb0
// BSTArray<BSTTuple<NiPoint3,NiPoint3>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140ff8fc0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_2()
{
}
}   // namespace f4m_140ff8fc0

// @f4 0x140ff8fc0
// CombatAimController::GetAttacker   combataimcontroller.h:98
namespace f4m_140ff8fd0 {
// Returns the owner's (+0x10) linked object (+0x178) paired with an ID: the shared ID BSUntypedPointerHandle_hNull when there is
// a linked object, otherwise the owner's own value (+0x68); an empty pair without an owner. Real names unknown.

struct ID140ff8fd0
{
    ID140ff8fd0(uint32_t value_) : value(value_) {}
    ID140ff8fd0(const ID140ff8fd0& other) : value(other.value) {}

    uint32_t value;
};

extern const ID140ff8fd0 BSUntypedPointerHandle_hNull;

struct Pair140ff8fd0
{
    Pair140ff8fd0() : object(0), id(0) {}
    Pair140ff8fd0(void* object_, ID140ff8fd0 fallbackID) : object(object_), id(object_ ? BSUntypedPointerHandle_hNull : fallbackID) {}
    Pair140ff8fd0(const Pair140ff8fd0& other) : object(other.object), id(other.id) {}

    void* object;   // 00
    ID140ff8fd0 id;   // 08
};

struct Owner140ff8fd0
{
    char unk000[0x68];
    ID140ff8fd0 id;          // 068
    char unk06c[0x178 - 0x6c];
    void* linked;            // 178
};

struct Holder140ff8fd0
{
    Pair140ff8fd0 GetPair() const;

    char unk00[0x10];
    Owner140ff8fd0* owner;   // 10
};

Pair140ff8fd0 Holder140ff8fd0::GetPair() const
{
    Pair140ff8fd0 result = owner ? Pair140ff8fd0(owner->linked, owner->id) : Pair140ff8fd0();
    return result;
}
}   // namespace f4m_140ff8fd0

// @f4 0x140ff9020
// CombatAimController::GetClassType   combataimcontroller.h:140
namespace f4m_140ff9030 {
extern const char DAT_142d59230[];  // "CombatAimController"
extern unsigned DAT_145ad7270;      // cached class type
extern unsigned DAT_145ad7274;      // one-time initialization guard

unsigned CombatObjectBase_GenerateClassType(const char* className);  // CombatObjectBase::GenerateClassType

// CombatAimController::GetClassType // src: PDB 1.10.155
// Computes and caches the class type on first use.
unsigned CombatAimController_GetClassType()
{
    unsigned guard = DAT_145ad7274;
    if ((guard & 1) == 0)
    {
        DAT_145ad7274 = guard | 1;
        DAT_145ad7270 = CombatObjectBase_GenerateClassType(DAT_142d59230);
        return DAT_145ad7270;
    }
    return DAT_145ad7270;
}
}   // namespace f4m_140ff9030

// @f4 0x140ff9060
// CombatDisableAimController::GetClassType   combataimcontroller.h:318
namespace f4m_140ff9070 {
extern uint32_t DAT_145ad7294;
extern const char DAT_142d594f0[];
extern uint32_t DAT_145ad7290;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatDisableAimController_GetClassType()
{
    if ((DAT_145ad7294 & 1) == 0) {
        DAT_145ad7294 |= 1;
        DAT_145ad7290 = CombatObjectBase_GenerateClassType(DAT_142d594f0);
    }
    return DAT_145ad7290;
}
}   // namespace f4m_140ff9070

// @f4 0x140ff90a0
// CombatMatchTargetAimController::GetClassType   combataimcontroller.h:337
namespace f4m_140ff90b0 {
extern uint32_t DAT_145ad729c;
extern const char DAT_142d595a0[];
extern uint32_t DAT_145ad7298;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatMatchTargetAimController_GetClassType()
{
    if ((DAT_145ad729c & 1) == 0) {
        DAT_145ad729c |= 1;
        DAT_145ad7298 = CombatObjectBase_GenerateClassType(DAT_142d595a0);
    }
    return DAT_145ad7298;
}
}   // namespace f4m_140ff90b0

// @f4 0x140ff90e0
// CombatMeleeAimController::GetClassType   combataimcontroller.h:204
namespace f4m_140ff90f0 {
extern uint32_t DAT_145ad7284;
extern const char DAT_142d59390[];
extern uint32_t DAT_145ad7280;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatMeleeAimController_GetClassType()
{
    if ((DAT_145ad7284 & 1) == 0) {
        DAT_145ad7284 |= 1;
        DAT_145ad7280 = CombatObjectBase_GenerateClassType(DAT_142d59390);
    }
    return DAT_145ad7280;
}
}   // namespace f4m_140ff90f0

// @f4 0x140ff9120
// CombatProjectileAimController::GetClassType   combataimcontroller.h:268
namespace f4m_140ff9130 {
extern uint32_t DAT_145ad728c;
extern const char DAT_142d59440[];
extern uint32_t DAT_145ad7288;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatProjectileAimController_GetClassType()
{
    if ((DAT_145ad728c & 1) == 0) {
        DAT_145ad728c |= 1;
        DAT_145ad7288 = CombatObjectBase_GenerateClassType(DAT_142d59440);
    }
    return DAT_145ad7288;
}
}   // namespace f4m_140ff9130

// @f4 0x140ff9160
// CombatProjectileDebugData::GetClassType   combataimcontroller.h:407
namespace f4m_140ff9170 {
extern uint32_t DAT_145ad72a4;
extern const char DAT_142d595f0[];
extern uint32_t DAT_145ad72a0;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatProjectileDebugData_GetClassType()
{
    if ((DAT_145ad72a4 & 1) == 0) {
        DAT_145ad72a4 |= 1;
        DAT_145ad72a0 = CombatObjectBase_GenerateClassType(DAT_142d595f0);
    }
    return DAT_145ad72a0;
}
}   // namespace f4m_140ff9170

// @f4 0x140ff91a0
// CombatTrackTargetAimController::GetClassType   combataimcontroller.h:176
namespace f4m_140ff91b0 {
extern uint32_t DAT_145ad727c;
extern const char DAT_142d592e0[];
extern uint32_t DAT_145ad7278;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatTrackTargetAimController_GetClassType()
{
    if ((DAT_145ad727c & 1) == 0) {
        DAT_145ad727c |= 1;
        DAT_145ad7278 = CombatObjectBase_GenerateClassType(DAT_142d592e0);
    }
    return DAT_145ad7278;
}
}   // namespace f4m_140ff91b0

// @f4 0x140ff91e0
// CombatProjectileDebugData::GetObjectType   combataimcontroller.h:406
namespace f4m_140ff91f0 {
extern uint32_t DAT_145ad72a4;
extern const char DAT_142d595f0[];
extern uint32_t DAT_145ad72a0;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatProjectileDebugData_GetObjectType()
{
    if ((DAT_145ad72a4 & 1) == 0) {
        DAT_145ad72a4 |= 1;
        DAT_145ad72a0 = CombatObjectBase_GenerateClassType(DAT_142d595f0);
    }
    return DAT_145ad72a0;
}
}   // namespace f4m_140ff91f0

// @f4 0x140ff9220
// CombatAimController::GetTargetLocation   combataimcontroller.h:69
namespace f4m_140ff9230 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

void* CombatAimController_GetTargetLocation(UnkObject* self) {
    return &self->unk18;
}
}   // namespace f4m_140ff9230

// @f4 0x140ff9230
// CombatProjectileAimController::GetTargetLocation   combataimcontroller.h:230
namespace f4m_140ff9240 {
// CombatProjectileAimController_GetTargetLocation: returns address of the sub-object at offset 0x80.
// src: reasoned â€” field-address return via a named trailing member.
struct Self140ff9240 {
    void* f00; void* f08; void* f10; void* f18; void* f20; void* f28; void* f30; void* f38;
    void* f40; void* f48; void* f50; void* f58; void* f60; void* f68; void* f70; void* f78;
    char value80;
};
void* CombatProjectileAimController_GetTargetLocation(Self140ff9240* self) { return &self->value80; }
}   // namespace f4m_140ff9240

// @f4 0x140ff9240
// BGSLoadGameBuffer::LoadData   bgsloadgamebuffer.h:89
namespace f4m_140ff9250 {
void BGSLoadGameBuffer_LoadDataEndian(void*, void*, void*, int);

void BGSLoadGameBuffer_LoadData(void* apArg1, void* apArg2, void* apArg3)
{
    BGSLoadGameBuffer_LoadDataEndian(apArg1, apArg2, apArg3, 4);
}
}   // namespace f4m_140ff9250

// @f4 0x140ff9250
// CombatTargetPtr::QActor   combatdefs.h:197
namespace f4m_140ff9260 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* CombatTargetPtr_QActor(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_140ff9260

// @f4 0x140ff9260
// CombatInventory::QActorExtents   combatinventory.h:133
namespace f4m_140ff9270 {
struct Self140ff9270 {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040; void* f048; void* f050; void* f058; void* f060; void* f068; void* f070; void* f078; void* f080; void* f088; void* f090; void* f098; void* f0a0; void* f0a8; void* f0b0; void* f0b8; void* f0c0; void* f0c8; void* f0d0; void* f0d8; void* f0e0; void* f0e8; void* f0f0; void* f0f8; void* f100; void* f108; void* f110; void* f118; void* f120; void* f128; void* f130; void* f138; void* f140; void* f148; void* f150; void* f158; void* f160; void* f168; void* f170; void* f178; void* f180; void* f188; void* f190; void* f198; void* f1a0; void* f1a8; void* f1b0; int f1b8;
    float value;
};

// src: reasoned - field accessor at offset 0x1bc
float CombatInventory_QActorExtents(Self140ff9270* self)
{
    return self->value;
}
}   // namespace f4m_140ff9270

// @f4 0x140ff9270
// CombatAimController::QEquipIndex   combataimcontroller.h:88
namespace f4m_140ff9280 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x30];
	unsigned char u30;
};

struct Arg1
{
	unsigned int u0;
};



Arg1* CombatAimController_QEquipIndex(Object* apThis, Arg1* apArg1)
{
	apArg1->u0 = apThis->u30;
	return apArg1;
}
}   // namespace f4m_140ff9280

// @f4 0x140ff9280
// CombatAimController::QFlags   combataimcontroller.h:50
namespace f4m_140ff9290 {
struct FlagHolder
{
    uint32_t unk00;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t unk30;
    uint32_t flags;

    bool CombatAimController_QFlags(uint32_t mask) const;
};

bool FlagHolder::CombatAimController_QFlags(uint32_t mask) const
{
    return (flags & mask) == mask;
}
}   // namespace f4m_140ff9290

// @f4 0x140ff9290
// CombatState::QTargetInvestigated   combatstate.h:103
namespace f4m_140ff92a0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint8_t unk24;
};

unsigned int CombatState_QTargetInvestigated(UnkObject* self) {
    return self->unk24;
}
}   // namespace f4m_140ff92a0

// @f4 0x140ff92a0
// CombatState::QTargetLOSLocation   combatstate.h:109
namespace f4m_140ff92b0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
};
int CombatState_QTargetLOSLocation(const UnknownRecord* record)
{
    return record->unk2c;
}
}   // namespace f4m_140ff92b0

// @f4 0x140ff92b0
// CombatState::QTargetLastSeenLocation   combatstate.h:110
namespace f4m_140ff92c0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* CombatState_QTargetLastSeenLocation(UnkObject* self) {
    return &self->unk30;
}
}   // namespace f4m_140ff92c0

// @f4 0x140ff92c0
// CombatState::QTargetLastVisibleLocation   combatstate.h:111
namespace f4m_140ff92d0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t unk38;
    uint8_t unk3C;
};

void* CombatState_QTargetLastVisibleLocation(UnkObject* self) {
    return &self->unk3C;
}
}   // namespace f4m_140ff92d0

// @f4 0x140ff92d0
// CombatState::QTargetSuspected   combatstate.h:102
namespace f4m_140ff92e0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint16_t unk20;
    uint8_t unk22;
    uint8_t unk23;
};

unsigned int CombatState_QTargetSuspected(UnkObject* self) {
    return self->unk23;
}
}   // namespace f4m_140ff92e0

// @f4 0x140ff92e0
// BGSSaveGameBuffer::SaveData   bgssavegamebuffer.h:93
namespace f4m_140ff92f0 {
class NiPoint2
{
public:
    float x;
    float y;
};

// src: PC_PDB_2019 0x140ff92f0
class BGSSaveGameBuffer
{
public:
    void SaveData(const NiPoint2* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg);

    void* vtable;                     // 0x00
    char* pBuffer;                    // 0x08
    unsigned int uiBufferSize;        // 0x10
    unsigned int uiBufferPosition;    // 0x14
};

void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer* buffer, unsigned int newSize);  // ExpandBuffer
void BGSSaveGameBuffer_SaveDataEndian(BGSSaveGameBuffer* buffer, const void* data, unsigned int size, unsigned int elementSize, unsigned int metaData);  // SaveDataEndian

// Writes the point directly when the caller passes its exact size, otherwise saves it element by element.
void BGSSaveGameBuffer::SaveData(const NiPoint2* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
{
    if (auiSize == sizeof(NiPoint2))
    {
        NiPoint2 point = *apData;
        unsigned int newPosition = uiBufferPosition + auiSize;
        if (newPosition > uiBufferSize)
            BGSSaveGameBuffer_ExpandBuffer(this, newPosition);
        *(NiPoint2*)(pBuffer + uiBufferPosition) = point;
        uiBufferPosition = newPosition;
    }
    else
    {
        BGSSaveGameBuffer_SaveDataEndian(this, apData, auiSize, 4, aiUnusuedMetaDataArg);
    }
}
}   // namespace f4m_140ff92f0

// @f4 0x140ff9370
// BSTArray<CombatProjectileDebugData::ProjectileData *,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_140ff9380 {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray_140ff9380 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool BSTArray_SetSize(PointerArray_140ff9380* array, uint32_t count)
{
    bool ok = true;
    if (count == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (count == array->base.size) {
        ok = true;
    } else if (count > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(&array->allocator, count, 8);
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(&array->allocator, count, array->base.size, 0, 0, 8);
        }
    }
    if (ok) {
        array->base.size = count;
    }
    return ok;
}
}   // namespace f4m_140ff9380

// @f4 0x140ff9400
// BSTArray<BSTTuple<NiPoint3,NiPoint3>,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_140ff9410 {
struct BSTTupleNiPoint3NiPoint3;  // BSTTuple<NiPoint3,NiPoint3>
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSTTuple<NiPoint3,NiPoint3>, BSTArrayHeapAllocator>
struct BSTTupleNiPoint3NiPoint3Array : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BSTTupleNiPoint3NiPoint3Array::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, newSize, 24  /* sizeof(BSTTuple<NiPoint3,NiPoint3>) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, 24  /* sizeof(BSTTuple<NiPoint3,NiPoint3>) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_140ff9410

// @f4 0x142ab7370
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142ab7380 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void destroy_HandleEntries();
void atexit_f(void (*function)());

struct Entry
{
    uint64_t value;
    uint8_t unknown008[0x8];
};

extern Entry DAT_1438cd038[];

void init_HandleEntries()
{
    int count = 0x1fffff;
    Entry* entry = DAT_1438cd038;
    do
    {
        --count;
        entry->value = 0;
        ++entry;
    } while (count >= 0);
    atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142ab7380

// @f4 0x142ab73a0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142ab73b0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142ab73b0

// @f4 0x142ab73b0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142ab73c0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142ab73c0

// @f4 0x142ab73c0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142ab73d0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142ab73d0

// @f4 0x142ab73d0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142ab73e0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142ab73e0

// @f4 0x142ab73e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142ab73f0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_4();

void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142ab73f0

// @f4 0x142ab73f0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142ab7400 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142ab7400

// @f4 0x142ab7410
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142ab7420 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142ab7420

// @f4 0x142ab7430
// `dynamic initializer for 'DEG_360''   bscoremath.h:58
namespace f4m_142ab7440 {
extern float DEG_1_f;
extern float DEG_360_f;

// Derives one global setting from another at startup.
void init_DEG_360()
{
    DEG_360_f = DEG_1_f * 360.0f;
}
}   // namespace f4m_142ab7440

// @f4 0x142ab7450
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ab7460 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ab7460

// @f4 0x142ab7460
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ab7470 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ab7470

// @f4 0x142ab7480
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142ab7490 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142ab7490

// @f4 0x142ab74a0
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142ab74b0 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142ab74b0

// @f4 0x142ab74c0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142ab74d0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142ab74d0

// @f4 0x142ab74e0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142ab74f0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142ab74f0

// @f4 0x142ab7500
// `anonymous namespace'::`dynamic initializer for 'registerCombatAimController''   combataimcontroller.cpp:82
namespace f4m_142ab7510 {
struct GlobalObject;
extern GlobalObject DAT_145ad7218;
void AutoRegisterCombatObject_ctor(GlobalObject* object);
void destroy_registerCombatAimController();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatAimController()
{
    AutoRegisterCombatObject_ctor(&DAT_145ad7218);
    return atexit_f(destroy_registerCombatAimController);
}
}   // namespace f4m_142ab7510

// @f4 0x142ab7520
// `anonymous namespace'::`dynamic initializer for 'registerCombatDisableAimController''   combataimcontroller.cpp:86
namespace f4m_142ab7530 {
struct GlobalObject;
extern GlobalObject DAT_145ad7238;
void AutoRegisterCombatObject_ctor_2(GlobalObject* object);
void destroy_registerCombatDisableAimController();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatDisableAimController()
{
    AutoRegisterCombatObject_ctor_2(&DAT_145ad7238);
    return atexit_f(destroy_registerCombatDisableAimController);
}
}   // namespace f4m_142ab7530

// @f4 0x142ab7540
// `anonymous namespace'::`dynamic initializer for 'registerCombatMatchTargetAimController''   combataimcontroller.cpp:87
namespace f4m_142ab7550 {
struct GlobalObject;
extern GlobalObject DAT_145ad7240;
void AutoRegisterCombatObject_ctor_3(GlobalObject* object);
void destroy_registerCombatMatchTargetAimController();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatMatchTargetAimController()
{
    AutoRegisterCombatObject_ctor_3(&DAT_145ad7240);
    return atexit_f(destroy_registerCombatMatchTargetAimController);
}
}   // namespace f4m_142ab7550

// @f4 0x142ab7560
// `anonymous namespace'::`dynamic initializer for 'registerCombatMeleeAimController''   combataimcontroller.cpp:84
namespace f4m_142ab7570 {
struct GlobalObject;
extern GlobalObject DAT_145ad7228;
void AutoRegisterCombatObject_ctor_4(GlobalObject* object);
void destroy_registerCombatMeleeAimController();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatMeleeAimController()
{
    AutoRegisterCombatObject_ctor_4(&DAT_145ad7228);
    return atexit_f(destroy_registerCombatMeleeAimController);
}
}   // namespace f4m_142ab7570

// @f4 0x142ab7580
// `anonymous namespace'::`dynamic initializer for 'registerCombatProjectileAimController''   combataimcontroller.cpp:85
namespace f4m_142ab7590 {
struct GlobalObject;
extern GlobalObject DAT_145ad7230;
void AutoRegisterCombatObject_ctor_5(GlobalObject* object);
void destroy_registerCombatProjectileAimController();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatProjectileAimController()
{
    AutoRegisterCombatObject_ctor_5(&DAT_145ad7230);
    return atexit_f(destroy_registerCombatProjectileAimController);
}
}   // namespace f4m_142ab7590

// @f4 0x142ab75a0
// `anonymous namespace'::`dynamic initializer for 'registerCombatProjectileDebugData''   combataimcontroller.cpp:88
namespace f4m_142ab75b0 {
struct GlobalObject;
extern GlobalObject DAT_145ad7248;
void AutoRegisterCombatObject_ctor_6(GlobalObject* object);
void destroy_registerCombatProjectileDebugData();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatProjectileDebugData()
{
    AutoRegisterCombatObject_ctor_6(&DAT_145ad7248);
    return atexit_f(destroy_registerCombatProjectileDebugData);
}
}   // namespace f4m_142ab75b0

// @f4 0x142ab75c0
// `anonymous namespace'::`dynamic initializer for 'registerCombatTrackTargetAimController''   combataimcontroller.cpp:83
namespace f4m_142ab75d0 {
struct GlobalObject;
extern GlobalObject DAT_145ad7220;
void AutoRegisterCombatObject_ctor_7(GlobalObject* object);
void destroy_registerCombatTrackTargetAimController();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatTrackTargetAimController()
{
    AutoRegisterCombatObject_ctor_7(&DAT_145ad7220);
    return atexit_f(destroy_registerCombatTrackTargetAimController);
}
}   // namespace f4m_142ab75d0

// @f4 0x142ab75e0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ab75f0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ad7264;
extern float DAT_145ad7268;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145ad7264 = fBS2HkScaleSC_f;
    DAT_145ad7268 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142ab75f0

// @f4 0x142ab7610
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ab7620 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ad7254;
extern float DAT_145ad7258;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145ad7254 = fHk2BSScaleSC;
	DAT_145ad7258 = fHk2BSScaleSC;
}
}   // namespace f4m_142ab7620

// @f4 0x142be9cd0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142be9ce0 {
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
void DestroyNiPtrArray_142be9ce0() {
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
}   // namespace f4m_142be9ce0

// @f4 0x142be9d30
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142be9d40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142be9d40

// @f4 0x142be9d40
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142be9d50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142be9d50

// @f4 0x142be9d50
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142be9d60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142be9d60

// @f4 0x142be9d60
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142be9d70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142be9d70

// @f4 0x142be9d70
// `anonymous namespace'::`dynamic atexit destructor for 'registerCombatAimController''
namespace f4m_142be9d80 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145ad7218;

void destroy_registerCombatAimController()
{
    DAT_145ad7218 = &DAT_142d096b8;
}
}   // namespace f4m_142be9d80

// @f4 0x142be9d80
// `anonymous namespace'::`dynamic atexit destructor for 'registerCombatDisableAimController''
namespace f4m_142be9d90 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145ad7238;

void destroy_registerCombatDisableAimController()
{
    DAT_145ad7238 = &DAT_142d096b8;
}
}   // namespace f4m_142be9d90

// @f4 0x142be9d90
// `anonymous namespace'::`dynamic atexit destructor for 'registerCombatMatchTargetAimController''
namespace f4m_142be9da0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145ad7240;

void destroy_registerCombatMatchTargetAimController()
{
    DAT_145ad7240 = &DAT_142d096b8;
}
}   // namespace f4m_142be9da0

// @f4 0x142be9da0
// `anonymous namespace'::`dynamic atexit destructor for 'registerCombatMeleeAimController''
namespace f4m_142be9db0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145ad7228;

void destroy_registerCombatMeleeAimController()
{
    DAT_145ad7228 = &DAT_142d096b8;
}
}   // namespace f4m_142be9db0

// @f4 0x142be9db0
// `anonymous namespace'::`dynamic atexit destructor for 'registerCombatProjectileAimController''
namespace f4m_142be9dc0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145ad7230;

void destroy_registerCombatProjectileAimController()
{
    DAT_145ad7230 = &DAT_142d096b8;
}
}   // namespace f4m_142be9dc0

// @f4 0x142be9dc0
// `anonymous namespace'::`dynamic atexit destructor for 'registerCombatProjectileDebugData''
namespace f4m_142be9dd0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145ad7248;

void destroy_registerCombatProjectileDebugData()
{
    DAT_145ad7248 = &DAT_142d096b8;
}
}   // namespace f4m_142be9dd0

// @f4 0x142be9dd0
// `anonymous namespace'::`dynamic atexit destructor for 'registerCombatTrackTargetAimController''
namespace f4m_142be9de0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145ad7220;

void destroy_registerCombatTrackTargetAimController()
{
    DAT_145ad7220 = &DAT_142d096b8;
}
}   // namespace f4m_142be9de0
