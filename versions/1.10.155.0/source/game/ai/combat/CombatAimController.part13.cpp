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
