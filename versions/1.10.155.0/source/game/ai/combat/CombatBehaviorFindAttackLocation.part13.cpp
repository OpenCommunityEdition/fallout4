#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include "BSScrapArray.h"
#include <new>
#include <float.h>
#include <string.h>
#include <cstdint>
#include <atomic>
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <windows.h>
#include <emmintrin.h>

// @f4 0x1411079b0
// CombatBehaviorContextFindAttackLocation::CheckTargetVisible   combatbehaviorfindattacklocation.cpp:102
namespace f4m_1411079c0 {
class CombatAimController;
struct CombatAimControllerVTable {
    void* precedingMethods[10];
    bool (*HasTargetLOS)(CombatAimController*,float);
};
template<class T> class CombatFlagsT { public: T value; bool QFlag(unsigned int bit) const { return (static_cast<unsigned int>(value) >> bit)&1; } };
class CombatAimController {
public:
    virtual void UnknownVirtual0();
    virtual void UnknownVirtual1();
    virtual void UnknownVirtual2();
    virtual void UnknownVirtual3();
    virtual void UnknownVirtual4();
    virtual void UnknownVirtual5();
    virtual void UnknownVirtual6();
    virtual void UnknownVirtual7();
    virtual void UnknownVirtual8();
    virtual void UnknownVirtual9();
    virtual bool HasTargetLOS(float tolerance);
    unsigned char unknown08[44];
    CombatFlagsT<int> Flags;
};
class CombatState { public: unsigned char unknown00[39]; bool bTarget360LOS; };
class CombatController { public: unsigned char unknown00[72]; CombatState* pCombatState; unsigned char unknown50[96]; CombatAimController* pActiveAimController; };
class CombatBehaviorController { public: unsigned char unknown00[104]; CombatController* pCombatController; };
class CombatBehaviorThread { public: unsigned char unknown00[344]; CombatBehaviorController* pController; };
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
extern const float DAT_142c48d68;
class CombatBehaviorContextFindAttackLocation { public: static bool CheckTargetVisible(); };
// src: PC_PDB_2019 0x1411079c0
bool CombatBehaviorContextFindAttackLocation::CheckTargetVisible() {
    CombatController* controller=CombatBehaviorController_pCurrentThread->pController->pCombatController;
    bool visible=false;
    if(controller->pCombatState->bTarget360LOS) {
        CombatAimController* aim=controller->pActiveAimController;
        if(!aim || !aim->Flags.QFlag(5) || aim->HasTargetLOS(DAT_142c48d68)) visible=true;
    }
    return visible;
}

}   // namespace f4m_1411079c0

// @f4 0x141107fc0
// CombatBehaviorFindLateralAttackLocation::Update   combatbehaviorfindattacklocation.cpp:172
namespace f4m_141107fd0 {
// A combat behavior thread: the behavior that is running on it can end itself through these two routines.
struct CombatBehaviorThread {
    void CombatBehaviorThread_SetFailed(bool flag);
    void CombatBehaviorThread_Ascend();
};

// The behavior thread the calling thread is running.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// A path being followed; its state is the number at 0x14.
class CombatPath {
public:
    virtual void Unknown0();
    virtual void Unknown1();
    virtual void Unknown2();
    virtual void Unknown3();
    virtual void Unknown4();
    virtual void Update();

    // Whether the path has failed (state 6).
    bool HasFailed() const { return state == 6; }
    // Whether the path is in one of its four active states.
    bool IsActive() const { return state >= 1 && state <= 4; }

    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
};

bool CombatBehaviorContextFindAttackLocation_CheckTargetVisible();

// The current combat time.
extern float AITimer_fTimer;
// How long to wait between checks.
extern float DAT_143722928;

// A timer on the combat clock.
struct CombatTimer {
    bool IsElapsed() const { return AITimer_fTimer - startTime >= duration; }
    void Start(float seconds)
    {
        startTime = AITimer_fTimer;
        duration = seconds;
    }

    float startTime;
    float duration;
};

struct FollowPathBehavior {
    void CombatBehaviorFindLateralAttackLocation_Update();

    CombatPath* path;
    uint64_t unk08;
    CombatTimer checkTimer;
};

// One step of the behavior: updates the path; a path in state 6 ends the behavior with the flag set, a path outside
// states 1 to 4 ends it plainly, and while the path is active a periodic check may end it too.
void FollowPathBehavior::CombatBehaviorFindLateralAttackLocation_Update()
{
    path->Update();
    if (path->HasFailed()) {
        CombatBehaviorThread* thread = CombatBehaviorController_pCurrentThread;
        thread->CombatBehaviorThread_SetFailed(true);
        thread->CombatBehaviorThread_Ascend();
    } else if (!path->IsActive()) {
        CombatBehaviorController_pCurrentThread->CombatBehaviorThread_Ascend();
    } else {
        if (checkTimer.IsElapsed()) {
            if (CombatBehaviorContextFindAttackLocation_CheckTargetVisible()) {
                CombatBehaviorController_pCurrentThread->CombatBehaviorThread_Ascend();
            }
            checkTimer.Start(DAT_143722928);
        }
    }
}
}   // namespace f4m_141107fd0

// @f4 0x141108250
// CombatPathingGoalPolicyFindAttackLocation::Setup   combatbehaviorfindattacklocation.cpp:317
namespace f4m_141108260 {
struct ActorHandle {
  unsigned value;
  ActorHandle(unsigned id) : value(id) {}
  ActorHandle() : value(0) {}
  ActorHandle(const ActorHandle &src) : value(src.value) {}
};
extern ActorHandle BSUntypedPointerHandle_hNull;
struct HandleReferences {
  virtual ~HandleReferences();
  virtual void DeleteThis() throw();
  long count;
  void release() throw() {
    if (!(_InterlockedDecrement(&count) & 0x3ff))
      DeleteThis();
  }
};
struct Point3 {
  float x, y, z;
  Point3 operator-(const Point3 &right) const {
    Point3 p = {x - right.x, y - right.y, z - right.z};
    return p;
  }
};
struct AimQuery {
  unsigned short slot;
  unsigned char mode;
};
struct CombatActor {
  struct Methods {
    void *objectMethods[0x898 / 8];
    Point3 *(*getPoint)(CombatActor *, Point3 *, unsigned);
  } *methods;
  char form[0x18];
  HandleReferences references;
  char actorState[0xd0 - 0x30];
  Point3 position;
  bool Actor_GetStanceLocationOffset(void *, AimQuery &, Point3 &) throw();
};
extern bool BSPointerHandleManagerInterface_GetSmartPointer(const ActorHandle &, CombatActor *&) throw();
struct ActorSource {
  CombatActor *cached;
  ActorHandle selected;
  ActorSource() : cached(0), selected() {}
  ActorSource(const ActorSource &src)
      : cached(src.cached), selected(src.selected) {}
  ActorSource(CombatActor *actor, ActorHandle handle)
      : cached(actor), selected(actor ? BSUntypedPointerHandle_hNull : handle) {}
};
struct ResolvedActor {
  struct HeldActor {
    CombatActor *ptr;
    HeldActor() : ptr(0) {}
    ~HeldActor() throw() {
      CombatActor *previous = ptr;
      if (previous) {
        previous->references.release();
      }
    }
  } retained;
  CombatActor *actor;
  explicit ResolvedActor(const ActorSource &src) throw() { resolve(src); }
  CombatActor *resolve(const ActorSource &source) {
    if (source.selected.value) {
      BSPointerHandleManagerInterface_GetSmartPointer(source.selected, retained.ptr);
      actor = retained.ptr;
    } else {
      actor = source.cached;
    }
    return actor;
  }
};

struct ActorSlot {
  CombatActor *actor;
  void assign(CombatActor *const &value) throw() {
    CombatActor *old = actor;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->references.count);
      actor = value;
      if (old)
        old->references.release();
    }
  }
};
struct CombatController {
  char controllerData[0x68];
  ActorHandle owner;
  char runtimeData[0x178 - 0x6c];
  CombatActor *cachedOwner;
};
struct TargetSelection {
  ActorSource primary, fallback;
};
struct CombatTarget {
  char targetData[0x10];
  CombatController *controller;
  TargetSelection CombatAimController_GetTarget() throw();
  ActorSource owner() const {
    return controller ? ActorSource(controller->cachedOwner, controller->owner)
                      : ActorSource();
  }
};
struct CombatRuntime {
  char settings[0x170];
  void *request;
  char runtimeData[0x1c8 - 0x178];
  unsigned status;
};
struct AimState {
  CombatRuntime *runtime;
  char requestData[0x20];
  CombatTarget *target;
  char selection[0x10];
  ActorSlot owner, opponent;
  Point3 offset;
  void CombatPathingGoalPolicyLocation_SetupGoal(void *) throw();
};
void CombatPathingGoalPolicyFindAttackLocation_Setup(AimState *state, CombatRuntime *runtime) {
  state->runtime = runtime;
  state->CombatPathingGoalPolicyLocation_SetupGoal(runtime->request);
  {
    ResolvedActor resolved(state->target->owner());
    state->owner.assign(resolved.actor);
  }
  {
    ResolvedActor resolved(state->target->CombatAimController_GetTarget().primary);
    state->opponent.assign(resolved.actor);
  }
  if (!state->owner.actor) {
    runtime->status = 2;
  } else {
    AimQuery query = {0, 0};
    if (!state->owner.actor->Actor_GetStanceLocationOffset(0, query, state->offset)) {
      CombatActor *actor = state->owner.actor;
      Point3 point;
      state->offset =
          *actor->methods->getPoint(actor, &point, true) - actor->position;
    }
  }
}
}   // namespace f4m_141108260

// @f4 0x1411085b0
// CombatPathingGoalPolicyFindAttackLocation::CalculateKey   combatbehaviorfindattacklocation.cpp:333
namespace f4m_1411085c0 {
extern "C" void CombatUtilities_GetAimAnglesFromVector(float* out, float* a, float* b);
extern "C" float RAD_TO_DEG;
extern "C" float DAT_142c48d60;
extern "C" float DAT_1437228b0;

struct Cls_1411085c0 {
    uint8_t unk00[0x28];
    uint8_t* unk28;
};

extern "C" int CombatPathingGoalPolicyFindAttackLocation_CalculateKey(Cls_1411085c0* self, float* vec)
{
    uint8_t* rax = self->unk28;
    float z = vec[2];
    float y = vec[1];
    float out0 = 0.0f;
    float out1 = 0.0f;
    z -= *reinterpret_cast<float*>(rax + 0x20);
    y -= *reinterpret_cast<float*>(rax + 0x1c);
    float x = vec[0];
    x -= *reinterpret_cast<float*>(rax + 0x18);
    float in[3];
    in[0] = x;
    in[1] = y;
    in[2] = z;
    CombatUtilities_GetAimAnglesFromVector(in, &out0, &out1);
    float scale = DAT_142c48d60 / DAT_1437228b0;
    float q = RAD_TO_DEG;
    float a = q * out0 * scale;
    float b = q * out1 * scale;
    int ic = static_cast<int>(b);
    int ia = static_cast<int>(a);
    return (ia << 0x10) + ic;
}
}   // namespace f4m_1411085c0

// @f4 0x141109480
// CombatBehaviorFindAllyAttackLocation::Update   combatbehaviorfindattacklocation.cpp:541
namespace f4m_141109490 {
struct CombatController;

struct CombatAction
{
    virtual void Start();
    virtual void Stop();
    virtual void Pause();
    virtual void Resume();
    virtual void Reset();
    virtual void Update();

    uint32_t actionFlags;
    uint32_t actionId;
    uint32_t priority;
    uint32_t state;
    uint32_t ReadState() const volatile { return state; }
};

struct CombatUpdate
{
    CombatAction* action;
    float lastUpdateTime;
    float updateInterval;
};

extern __declspec(thread) CombatController* CombatBehaviorController_pCurrentThread;
extern float AITimer_fTimer;
extern float DAT_143722928;

void CombatBehaviorThread_SetFailed(CombatController* controller, bool enabled);
void CombatBehaviorThread_Ascend(CombatController* controller);
bool CombatBehaviorContextFindAttackLocation_CheckTargetVisible();

void CombatBehaviorFindAllyAttackLocation_Update(CombatUpdate* update)
{
    update->action->Update();
    if (update->action->state == 6)
    {
        CombatController* controller = CombatBehaviorController_pCurrentThread;
        CombatBehaviorThread_SetFailed(controller, true);
        return CombatBehaviorThread_Ascend(controller);
    }

    if (update->action->ReadState() - 1 > 3)
    {
        return CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
    }

    if (AITimer_fTimer - update->lastUpdateTime >= update->updateInterval)
    {
        if (CombatBehaviorContextFindAttackLocation_CheckTargetVisible())
        {
            CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
        }
        const float interval = DAT_143722928;
        update->lastUpdateTime = AITimer_fTimer;
        update->updateInterval = interval;
    }
}
}   // namespace f4m_141109490

// @f4 0x1411099c0
// CombatBehaviorFindHoldPositionAttackLocation::Update   combatbehaviorfindattacklocation.cpp:638
namespace f4m_1411099d0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct CombatController;

struct CombatAction
{
    virtual void Start();
    virtual void Stop();
    virtual void Pause();
    virtual void Resume();
    virtual void Reset();
    virtual void Update();

    uint32_t actionFlags;
    uint32_t actionId;
    uint32_t priority;
    uint32_t state;
    uint32_t ReadState() const volatile { return state; }
};

struct CombatUpdate
{
    CombatAction* action;
    float lastUpdateTime;
    float updateInterval;
};

extern __declspec(thread) CombatController* CombatBehaviorController_pCurrentThread;
extern float AITimer_fTimer;
extern float DAT_143722928;

void CombatBehaviorThread_SetFailed(CombatController* controller, bool enabled);
void CombatBehaviorThread_Ascend(CombatController* controller);
bool CombatBehaviorContextFindAttackLocation_CheckTargetVisible();

// CombatBehaviorFindHoldPositionAttackLocation::Update in the 2019 PC symbols; placeholder name kept (this parameter type CombatUpdate* is not a stand-in)
void CombatBehaviorFindHoldPositionAttackLocation_Update(CombatUpdate* update)
{
    update->action->Update();
    if (update->action->state == 6)
    {
        CombatController* controller = CombatBehaviorController_pCurrentThread;
        CombatBehaviorThread_SetFailed(controller, true);
        return CombatBehaviorThread_Ascend(controller);
    }

    if (update->action->ReadState() - 1 > 3)
    {
        return CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
    }

    if (AITimer_fTimer - update->lastUpdateTime >= update->updateInterval)
    {
        if (CombatBehaviorContextFindAttackLocation_CheckTargetVisible())
        {
            CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
        }
        const float interval = DAT_143722928;
        update->lastUpdateTime = AITimer_fTimer;
        update->updateInterval = interval;
    }
}
}   // namespace f4m_1411099d0

// @f4 0x14110a240
// <lambda_21fe10872dd6ac673ec757875dd4715c>::operator()   combatsharedpath.inl:260
namespace f4m_14110a250 {
struct Object_14110a250 {
    virtual void unk00();
    virtual void unk08();

    void Release()
    {
        if ((_InterlockedDecrement(&packedRefCount) & 0x3ff) == 0)
            unk08();
    }

    long packedRefCount;
};

struct Reference_14110a250 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    Object_14110a250 handleRef;
};

struct PathSource_14110a250 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    const void* points;
    uint64_t unk98;
    uint32_t pointCount;
};

struct Params_14110a250 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38;
    PathSource_14110a250* source;
    uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    float radius;
};

struct Filter_14110a250 {
    Params_14110a250* params;
};

struct __declspec(align(16)) ReferenceHolder_14110a250 {
    Reference_14110a250* pointer;
};

void BSPointerHandleManagerInterface_GetSmartPointer_2(const uint32_t* handle, Reference_14110a250** reference);
float CombatUtilities_CalculateDistanceSquared(Reference_14110a250* reference, const void* points);

static inline const void* PointsOrNull_14110a250(const PathSource_14110a250* source)
{
    return source->pointCount == 0 ? 0 : source->points;
}

static inline bool IsBeyondRadius_14110a250(const Filter_14110a250* self, Reference_14110a250* reference)
{
    float distance = CombatUtilities_CalculateDistanceSquared(reference, PointsOrNull_14110a250(self->params->source));
    float radius = self->params->radius;
    return distance > radius * radius;
}

// src: PC_PDB_2019 0x14110a250
int lambda_21fe1087_op_call(Filter_14110a250* self, const uint32_t* ahPartner, uint8_t* arbRemove)
{
    uint32_t isOutside = 0;
    uint32_t target = *ahPartner;
    ReferenceHolder_14110a250 sppartner;
    sppartner.pointer = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_2(&target, &sppartner.pointer);

    Reference_14110a250* reference = sppartner.pointer;
    if (!reference || IsBeyondRadius_14110a250(self, reference))
        isOutside = 1;
    *arbRemove = (uint8_t)isOutside;

    if (reference)
        reference->handleRef.Release();
    return 1;
}
}   // namespace f4m_14110a250

// @f4 0x14110a310
// <lambda_dabc7b9d621a46c9a32f6cf0c6b4a256>::operator()   combatsharedpath.inl:260
namespace f4m_14110a320 {
// Distance check against a looked-up reference; the result is written through the out pointer.
struct CountedPart {
    virtual void Slot0();
    virtual void Destroy();
    uint32_t refCount;
};

struct Reference {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    CountedPart part;
};

struct PointTable {
    void* unk00;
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
    void* unk88;
    void* data;
    void* unk98;
    uint32_t count;
};

struct CheckOwner {
    void* unk00;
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
    PointTable* table;
    void* unk0x80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
    void* unkC0;
    float radius;
};

struct DistanceCheck {
    CheckOwner* owner;
    int lambda_dabc7b9d_op_call(uint32_t* id, uint8_t* result);
};

struct RefHolder {
    Reference* p;
    void* extra;
    RefHolder() : p(0) {}
};

void BSPointerHandleManagerInterface_GetSmartPointer_2(uint32_t* id, RefHolder* out);
float CombatUtilities_CalculateDistanceSquared(Reference* ref, void* point);

int DistanceCheck::lambda_dabc7b9d_op_call(uint32_t* id, uint8_t* result)
{
    uint32_t outside = 0;
    uint32_t handle = *id;
    RefHolder held;
    BSPointerHandleManagerInterface_GetSmartPointer_2(&handle, &held);
    Reference* ref = held.p;
    if (ref) {
        PointTable* table = owner->table;
        void* point = table->count == 0 ? 0 : table->data;
        float dist = CombatUtilities_CalculateDistanceSquared(ref, point);
        float radius = owner->radius;
        if (dist > radius * radius) {
            outside = 1;
        }
    } else {
        outside = 1;
    }
    *result = outside;
    if (ref) {
        CountedPart* part = &ref->part;
        uint32_t remaining = _InterlockedExchangeAdd((long*)&part->refCount, -1) - 1;
        if ((remaining & 0x3ff) == 0) {
            part->Destroy();
        }
    }
    return 1;
}
}   // namespace f4m_14110a320

// @f4 0x14110a910
// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_21fe10872dd6ac673ec757875dd4715c> >   bstarray.h:614
namespace f4m_14110a920 {
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long references;
  void release() {
    if ((_InterlockedDecrement(&references) & 0x3ff) == 0)
      DeleteThis();
  }
};

struct Actor {
  char form[0x20];
  BSHandleRefObject handleRef;
};

extern bool BSPointerHandleManagerInterface_GetSmartPointer_2(unsigned &handle, Actor *&reference);

struct HandleList;
struct HandleIterator {
  unsigned *entry;
  HandleIterator(HandleList &list, unsigned index);
  HandleIterator(const HandleIterator &other) : entry(other.entry) {}
  ~HandleIterator() {}
  HandleIterator &operator=(const HandleIterator &rhs) {
    if (this != &rhs)
      entry = rhs.entry;
    return *this;
  }
  bool operator!=(const HandleIterator &other) const {
    return entry != other.entry;
  }
};

struct HandleList {
  BSTArrayHeapAllocator storage;
  unsigned *entries() const { return static_cast<unsigned *>(storage.data); }
  BSTArrayBase count;
};

inline HandleIterator::HandleIterator(HandleList &list, unsigned index) {
  entry = !list.count.size ? 0 : list.entries() + index;
}

enum VisitAction { Stop, Continue };

struct LocationPoint {
  float x, y, z;
};
struct SearchRegion {
  char bounds[0x90];
  BSTArrayHeapAllocator points;
  BSTArrayBase pointCount;
  LocationPoint *begin() const {
    return !pointCount.size ? 0 : static_cast<LocationPoint *>(points.data);
  }
};
template <unsigned RequestSize> struct ProximityQuery {
  char request[RequestSize];
  SearchRegion *region;
  char settings[0x48];
  float radius;
};
extern float CombatUtilities_CalculateDistanceSquared(Actor *, LocationPoint *);
// A lookup retains the actor until the visitor releases the reference.
struct ResolvedActor {
  Actor *retained;
  Actor *actor;
  explicit ResolvedActor(unsigned handle) : retained(0) {
    BSPointerHandleManagerInterface_GetSmartPointer_2(handle, retained);
    actor = retained;
  }
  Actor *get() const { return actor; }
};
template <unsigned RequestSize> struct ProximityVisitor {
  ProximityQuery<RequestSize> *query;
  bool outside(Actor *actor) const {
    float distanceSquared = CombatUtilities_CalculateDistanceSquared(actor, query->region->begin());
    return distanceSquared > query->radius * query->radius;
  }
  VisitAction operator()(unsigned entry, bool &remove) const {
    ResolvedActor owner(entry);
    Actor *actor = owner.get();
    remove = !actor || outside(actor);
    if (actor)
      actor->handleRef.release();
    return Continue;
  }
};
// src: actor handle lookup, squared-distance test and array removal.
void BSTArray_ConditionalRemove(HandleList &list, const ProximityVisitor<0x40> &visit,
                   bool unordered) {
  VisitAction action = Continue;
  HandleIterator it(list, 0u);
  while (it != HandleIterator(list, list.count.size) && action == Continue) {
    bool remove;
    action = visit(*it.entry, remove);
    if (remove) {
      if (unordered) {
        unsigned index = static_cast<unsigned>(it.entry - list.entries());
        unsigned remaining = list.count.size - index - 1;
        unsigned moved = remaining < 1u ? remaining : 1u;
        unsigned source = list.count.size - moved;
        list.count.MoveItems(list.entries(), index, source, moved,
                             sizeof(unsigned));
        --list.count.size;
        it = HandleIterator(list, index);
      } else {
        unsigned index = static_cast<unsigned>(it.entry - list.entries());
        if (list.count.size == 1) {
          if (list.entries())
            list.count.size = 0;
        } else {
          unsigned remaining = list.count.size - index - 1;
          list.count.MoveItems(list.entries(), index, index + 1, remaining,
                               sizeof(unsigned));
          --list.count.size;
        }
        it = HandleIterator(list, index);
      }
    } else {
      ++it.entry;
    }
  }
}
}   // namespace f4m_14110a920

// @f4 0x14110ab20
// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_dabc7b9d621a46c9a32f6cf0c6b4a256> >   bstarray.h:614
namespace f4m_14110ab30 {
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long references;
  void release() {
    if ((_InterlockedDecrement(&references) & 0x3ff) == 0)
      DeleteThis();
  }
};

struct Actor {
  char form[0x20];
  BSHandleRefObject handleRef;
};

extern bool BSPointerHandleManagerInterface_GetSmartPointer_2(const unsigned &handle, Actor *&reference);

struct HandleList;
struct HandleIterator {
  unsigned *entry;
  HandleIterator(HandleList &list, unsigned index);
  HandleIterator(const HandleIterator &other) : entry(other.entry) {}
  ~HandleIterator() {}
  HandleIterator &operator=(const HandleIterator &rhs) {
    if (this != &rhs)
      entry = rhs.entry;
    return *this;
  }
  bool operator!=(const HandleIterator &other) const {
    return entry != other.entry;
  }
};

struct HandleList {
  BSTArrayHeapAllocator storage;
  unsigned *entries() const { return static_cast<unsigned *>(storage.data); }
  BSTArrayBase count;
};

inline HandleIterator::HandleIterator(HandleList &list, unsigned index) {
  entry = !list.count.size ? 0 : list.entries() + index;
}

enum VisitAction { Stop, Continue };

struct LocationPoint {
  float x, y, z;
};
struct SearchRegion {
  char bounds[0x90];
  BSTArrayHeapAllocator points;
  BSTArrayBase pointCount;
  LocationPoint *begin() const {
    return !pointCount.size ? 0 : static_cast<LocationPoint *>(points.data);
  }
};
struct ProximityQuery {
  char request[0x78];
  SearchRegion *region;
  char settings[0x48];
  float radius;
};
extern float CombatUtilities_CalculateDistanceSquared(Actor *, LocationPoint *);
// A lookup retains the actor until the visitor releases the reference.
struct ResolvedActor {
  Actor *retained;
  Actor *actor;
  explicit ResolvedActor(unsigned handle) : retained(0) {
    BSPointerHandleManagerInterface_GetSmartPointer_2(handle, retained);
    actor = retained;
  }
  Actor *get() const { return actor; }
};
struct ProximityVisitor {
  ProximityQuery *query;
  bool outside(Actor *actor) const {
    float distance = CombatUtilities_CalculateDistanceSquared(actor, query->region->begin());
    return distance > query->radius * query->radius;
  }
  VisitAction operator()(unsigned entry, bool &remove) const {
    ResolvedActor owner(entry);
    Actor *actor = owner.get();
    remove = !actor || outside(actor);
    if (actor)
      actor->handleRef.release();
    return Continue;
  }
};
// src: actor handle lookup, squared-distance test and array removal.
void BSTArray_ConditionalRemove_2(HandleList &list, const ProximityVisitor &visit,
                   bool unordered) {
  VisitAction action = Continue;
  HandleIterator it(list, 0u);
  while (it != HandleIterator(list, list.count.size) && action == Continue) {
    bool remove;
    action = visit(*it.entry, remove);
    if (remove) {
      if (unordered) {
        unsigned index = static_cast<unsigned>(it.entry - list.entries());
        unsigned remaining = list.count.size - index - 1;
        unsigned moved = remaining < 1u ? remaining : 1u;
        unsigned source = list.count.size - moved;
        list.count.MoveItems(list.entries(), index, source, moved,
                             sizeof(unsigned));
        --list.count.size;
        it = HandleIterator(list, index);
      } else {
        unsigned index = static_cast<unsigned>(it.entry - list.entries());
        if (list.count.size == 1) {
          if (list.entries())
            list.count.size = 0;
        } else {
          unsigned remaining = list.count.size - index - 1;
          list.count.MoveItems(list.entries(), index, index + 1, remaining,
                               sizeof(unsigned));
          --list.count.size;
        }
        it = HandleIterator(list, index);
      }
    } else {
      ++it.entry;
    }
  }
}
}   // namespace f4m_14110ab30

// @f4 0x14110dc60
// CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextFindAttackLocation,CombatBehaviorContextBase> >::CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehavior   combatblackboard.inl:580
namespace f4m_14110dc70 {
struct _DescItem_14110dc70 {
    void** vtbl;
    uint64_t f08;
    uint32_t offset;
    void InitField(void* target) {
        typedef void (__fastcall *Fn)(void*, void*);
        ((Fn)vtbl[3])(this, target);
    }
};

struct _DescList_14110dc70 {
    _DescItem_14110dc70** items;
    uint64_t unk08;
    uint32_t count;
    uint32_t unk14;
    uint32_t allocSize;
};

extern "C" _DescList_14110dc70* BSTSingletonImplicit_QInstance();

struct _Obj_14110dc70 {
    uint8_t unk00[0x4];
    uint8_t dataBlock[1];

    // Clears the dynamic field storage block and initializes each registered field.
    // src: reasoned name
    _Obj_14110dc70* InitFields_14110dc70();
};

_Obj_14110dc70* _Obj_14110dc70::InitFields_14110dc70() {
    _DescList_14110dc70* desc = BSTSingletonImplicit_QInstance();
    if (desc->count) {
        memset(dataBlock, 0, desc->allocSize);
        for (uint32_t i = 0; i < desc->count; ++i) {
            _DescItem_14110dc70* item = desc->items[i];
            item->InitField((uint8_t*)this + item->offset);
        }
    }
    return this;
}
}   // namespace f4m_14110dc70

// @f4 0x14110e1a0
// BSScrapArray<BSTTuple<BGSWorldLocation,float> >::~BSScrapArray<BSTTuple<BGSWorldLocation,float> >
namespace f4m_14110e1b0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_14110e1b0

// @f4 0x141114670
// CombatNavmeshSearchT<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::IsGoalNode   combatpathbuilder.inl:465
namespace f4m_141114680 {
struct SoundManager;
struct SoundRequestData;

struct SoundRequest
{
    const SoundRequestData* Data() const
    {
        return reinterpret_cast<const SoundRequestData*>(reinterpret_cast<const uint8_t*>(this) + 8);
    }
};

struct ScheduledSound
{
    float startTime;
    float delay;

    uint8_t& Revision()
    {
        return *(reinterpret_cast<uint8_t*>(this) + 0x2e);
    }
};

struct SoundSchedule
{
    float duration;
    ScheduledSound* timeBuckets[20];
    ScheduledSound* last;
    ScheduledSound* current;
};

struct SoundTransition
{
    SoundManager* source;
};

struct SoundManager
{
    SoundSchedule& Schedule()
    {
        return *reinterpret_cast<SoundSchedule*>(reinterpret_cast<uint8_t*>(this) + 0x68);
    }

    const SoundRequest*& DeferredRequest()
    {
        return *reinterpret_cast<const SoundRequest**>(reinterpret_cast<uint8_t*>(this) + 0x1c0);
    }

    SoundTransition& Transition()
    {
        return *reinterpret_cast<SoundTransition*>(reinterpret_cast<uint8_t*>(this) + 0x1d0);
    }
};

uint32_t CombatPathingGoalPolicyFindAttackLocation_IsGoal(SoundTransition* transition, const SoundRequestData* request);
void CombatNavmeshSearch_AddWaypoint(SoundManager* manager, const SoundRequest* request);
void AStarSearch_BuildPathStart(SoundManager* manager);
void AStarQueue_AddNode(SoundSchedule* schedule, ScheduledSound* sound);

inline void ApplyTransitionDelay(SoundSchedule& schedule, ScheduledSound* current, float delay)
{
    if (delay > 0.0f)
    {
        delay = delay * 2.0f + 1024.0f;
        if (delay >= FLT_MAX)
            return;
    }
    else
    {
        delay = 0.0f;
    }

    current->delay = delay;
    ++current->Revision();
    AStarQueue_AddNode(&schedule, current);
}

bool CombatNavmeshSearchT_IsGoalNode(SoundManager* manager, const SoundRequest* request)
{
    const uint32_t status = CombatPathingGoalPolicyFindAttackLocation_IsGoal(&manager->Transition(), request->Data());
    if (status == 5)
    {
        CombatNavmeshSearch_AddWaypoint(manager, request);
        AStarSearch_BuildPathStart(manager);
    }
    else if (status == 2)
    {
        manager->DeferredRequest() = request;
    }
    else if (status == 3)
    {
        ScheduledSound* current = manager->Schedule().current;
        float delay = manager->Transition().source->Schedule().current->delay;
        ApplyTransitionDelay(manager->Schedule(), current, delay);
    }
    return status == 1;
}
}   // namespace f4m_141114680

// @f4 0x1411152a0
// CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextFindAttackLocation,CombatBehaviorContextBase> >::LoadGame   combatblackboard.inl:644
namespace f4m_1411152b0 {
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
}   // namespace f4m_1411152b0

// @f4 0x1411153c0
// CombatSharedPath::Parameters   combatsharedpath.h:26
namespace f4m_1411153d0 {
struct Flags_1411153d0 {
    uint64_t value;
    void Set(uint64_t mask) { value |= mask; }
};

extern "C" uint64_t* CombatSharedPath_Parameters(uint64_t* self, Flags_1411153d0 a, float b)
{
    uint64_t r8 = static_cast<uint64_t>(static_cast<uint32_t>(static_cast<int64_t>(b)));
    a.Set(0x8000ULL);
    uint64_t rdx = a.value & 0xffffffffffffULL;
    r8 = (r8 << 0x30) | rdx;
    *self = r8;
    return self;
}
}   // namespace f4m_1411153d0

// @f4 0x1411160d0
// CombatNavmeshSearchT<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::Search   combatpathbuilder.inl:305
namespace f4m_1411160e0 {
extern uint8_t CombatMathUtilities_ShapeT_uiShapeType;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& r)
    {
        x = r.x;
        y = r.y;
        z = r.z;
        return *this;
    }
};

struct BSFastNavmeshTriHandle {
    void* pNavmesh;
    uint16_t usTriangle;
    bool operator==(const BSFastNavmeshTriHandle& rhs) const {
        return pNavmesh == rhs.pNavmesh && usTriangle == rhs.usTriangle;
    }
};
struct BSFastNavmeshTriLocation {
    void* pNavmesh;        // +0x00
    uint16_t usTriangle;   // +0x08
    uint16_t unk0a;
    uint32_t unk0c;
    BSFastNavmeshTriHandle GetHandle() const {
        BSFastNavmeshTriHandle h;
        h.pNavmesh = pNavmesh;
        h.usTriangle = usTriangle;
        return h;
    }
    NiPoint3 Location;     // +0x10
    uint32_t unk1c;
};

struct BSFastNavmeshEdgeHandle {
    uint64_t unk00;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;       // +0x20
    uint16_t usUserData;   // +0x24
    uint8_t ucGoalIndex;   // +0x26
    int8_t Flags;          // +0x27
};

template <class Node, class Edge>
class AStarNode {
public:
    uint8_t unk00[8];
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(data)[i]; }
    T& Back() { return static_cast<T*>(data)[size - 1]; }
    const T& Back() const { return static_cast<const T*>(data)[size - 1]; }
    void Clear()
    {
        if (data) {
            size = 0;
        }
    }
};

struct ShapeBase {
    uint16_t unk00;
    uint8_t unk02;
    uint8_t unk03;
    __forceinline ShapeBase() : unk00(0), unk02(CombatMathUtilities_ShapeT_uiShapeType), unk03(0) {}
};
struct SphereQuery : public ShapeBase {
    NiPoint3 center;
    float radius;
    __forceinline SphereQuery(const NiPoint3& c, float r) : center(c), radius(r) {}
};

struct SphereLambda {
    const SphereQuery* pSphere;
};

extern int32_t BSTArray_ForEach(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach(Shapes, fn) == 1;
    }
};

class CombatNavmeshSearch;

class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();           // +0x00
    virtual void vfn08();                      // +0x08
    virtual void vfn10();                      // +0x10
    virtual void vfn18();                      // +0x18
    virtual void vfn20();                      // +0x20
    virtual void vfn28();                      // +0x28
    virtual void vfn30();                      // +0x30
    virtual void vfn38();                      // +0x38
    virtual void vfn40();                      // +0x40
    virtual bool CheckSearchStarted(CombatNavmeshSearch* search);   // +0x48
    virtual bool CheckSearchCompleted(CombatNavmeshSearch* search); // +0x50

    uint8_t unk08[0xb2];
    uint8_t ucSearchFlags;                      // +0xba
    uint8_t unkbb[5];
    float fActorRadius;                         // +0xc0
    uint8_t unkc4[0x94];
    CombatPathingSearchArea* spSearchArea;      // +0x158

    bool CheckLocationBlocked(const NiPoint3& loc, float radius) const;
    __forceinline bool CheckSearchArea(const NiPoint3& loc) const
    {
        if (spSearchArea) {
            SphereQuery q(loc, fActorRadius);
            SphereLambda fn;
            fn.pSphere = &q;
            if (BSTArray_ForEach(spSearchArea->Shapes, fn) != 1) {
                return false;
            }
        }
        return true;
    }
};

class CombatPathBuilder {
public:
    virtual ~CombatPathBuilder();
    virtual void vfn08();
    virtual void vfn10();
    virtual float GetActorRadius();             // +0x18
};

template <class Node, class Edge, uint32_t MaxConnected>
class AStarSearch {
public:
    virtual ~AStarSearch();

    uint8_t unk08[0x110];
    AStarNode<Node, Edge>* pLastSearchedNode;   // +0x118
    uint8_t unk120[0x48];

    template <class Allocator>
    bool Search(BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray, bool flag);

    template <class Allocator>
    void GetPathToNode(const AStarNode<Node, Edge>* node, BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray);

    __forceinline bool IsSearching() const { return pLastSearchedNode != 0; }
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    enum STATE {
        STATE_SEARCHING = 0,
        STATE_SUCCESS = 1,
        STATE_FAILED = 2,
    };

    CombatPathBuilder* pBuilder;                                         // +0x168
    CombatPathingRequest* spRequest;                                     // +0x170
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> NodeArray;  // +0x178
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> LinkArray;  // +0x190
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> WaypointArray; // +0x1a8
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pAlternateGoalNode; // +0x1c0
    STATE eState;                                                        // +0x1c8
    uint32_t unk1cc;

    virtual STATE Search() = 0;

protected:
    void SetupSearch();
};

class CombatPathingGoalPolicyFindAttackLocation {
public:
    uint8_t unk00[0x5c];
    NiPoint3 GoalLocation;
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCovered {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCharge {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyDistract {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyFlank {
public:
    uint8_t unk00[0x20];
};

template <class BasePolicy>
class CombatPathingSearchPolicyTunnel {
public:
    uint8_t unk00[0x20];
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual STATE Search();
};

// src: PC_PDB_2019 0x1411160e0
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::Search()
{
    if (eState != STATE_FAILED) {
        STATE state = STATE_FAILED;
        SetupSearch();
        bool bStarted = IsSearching();
        if (!bStarted) {
            bStarted = spRequest->CheckSearchStarted(this);
        }
        if (bStarted) {
            if (AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::Search(
                    NodeArray, LinkArray, (spRequest->ucSearchFlags & 1) != 0)) {
                state = STATE_SUCCESS;
            } else {
                state = (pLastSearchedNode == 0) ? STATE_FAILED : STATE_SEARCHING;
                if (state == STATE_FAILED && pAlternateGoalNode) {
                    GetPathToNode(pAlternateGoalNode, NodeArray, LinkArray);
                    state = STATE_SUCCESS;
                }
            }
            if (state == STATE_SUCCESS && NodeArray.size != 0) {
                uint32_t nodeCount = NodeArray.size;
                if (nodeCount == 2) {
                    if (NodeArray[0].GetHandle() == NodeArray.Back().GetHandle()) {
                        LinkArray.Clear();
                    }
                }
                NiPoint3 goalLocation = this->GoalLocation;
                if (NodeArray.size == 1) {
                    NodeArray.Add(NodeArray[0]);
                }
                CombatPathingRequest* req = spRequest;
                float radius = pBuilder->GetActorRadius();
                if (req->CheckSearchArea(goalLocation) &&
                    !req->CheckLocationBlocked(goalLocation, radius)) {
                    NodeArray[NodeArray.size - 1].Location = goalLocation;
                } else {
                    state = STATE_FAILED;
                }
            }
        }
        eState = state;
    }

    if (eState != STATE_SEARCHING && !spRequest->CheckSearchCompleted(this)) {
        eState = STATE_FAILED;
    }
    return eState;
}
}   // namespace f4m_1411160e0

// @f4 0x141116380
// CombatNavmeshSearchT<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>::Search   combatpathbuilder.inl:305
namespace f4m_141116390 {
extern uint8_t CombatMathUtilities_ShapeT_uiShapeType;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& r)
    {
        x = r.x;
        y = r.y;
        z = r.z;
        return *this;
    }
};

struct BSFastNavmeshTriHandle {
    void* pNavmesh;
    uint16_t usTriangle;
    bool operator==(const BSFastNavmeshTriHandle& rhs) const {
        return pNavmesh == rhs.pNavmesh && usTriangle == rhs.usTriangle;
    }
};
struct BSFastNavmeshTriLocation {
    void* pNavmesh;        // +0x00
    uint16_t usTriangle;   // +0x08
    uint16_t unk0a;
    uint32_t unk0c;
    BSFastNavmeshTriHandle GetHandle() const {
        BSFastNavmeshTriHandle h;
        h.pNavmesh = pNavmesh;
        h.usTriangle = usTriangle;
        return h;
    }
    NiPoint3 Location;     // +0x10
    uint32_t unk1c;
};

struct BSFastNavmeshEdgeHandle {
    uint64_t unk00;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;       // +0x20
    uint16_t usUserData;   // +0x24
    uint8_t ucGoalIndex;   // +0x26
    int8_t Flags;          // +0x27
};

template <class Node, class Edge>
class AStarNode {
public:
    uint8_t unk00[8];
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(data)[i]; }
    T& Back() { return static_cast<T*>(data)[size - 1]; }
    const T& Back() const { return static_cast<const T*>(data)[size - 1]; }
    void Clear()
    {
        if (data) {
            size = 0;
        }
    }
};

struct ShapeBase {
    uint16_t unk00;
    uint8_t unk02;
    uint8_t unk03;
    __forceinline ShapeBase() : unk00(0), unk02(CombatMathUtilities_ShapeT_uiShapeType), unk03(0) {}
};
struct SphereQuery : public ShapeBase {
    NiPoint3 center;
    float radius;
    __forceinline SphereQuery(const NiPoint3& c, float r) : center(c), radius(r) {}
};

struct SphereLambda {
    const SphereQuery* pSphere;
};

extern int32_t BSTArray_ForEach(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach(Shapes, fn) == 1;
    }
};

class CombatNavmeshSearch;

class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();           // +0x00
    virtual void vfn08();                      // +0x08
    virtual void vfn10();                      // +0x10
    virtual void vfn18();                      // +0x18
    virtual void vfn20();                      // +0x20
    virtual void vfn28();                      // +0x28
    virtual void vfn30();                      // +0x30
    virtual void vfn38();                      // +0x38
    virtual void vfn40();                      // +0x40
    virtual bool CheckSearchStarted(CombatNavmeshSearch* search);   // +0x48
    virtual bool CheckSearchCompleted(CombatNavmeshSearch* search); // +0x50

    uint8_t unk08[0xb2];
    uint8_t ucSearchFlags;                      // +0xba
    uint8_t unkbb[5];
    float fActorRadius;                         // +0xc0
    uint8_t unkc4[0x94];
    CombatPathingSearchArea* spSearchArea;      // +0x158

    bool CheckLocationBlocked(const NiPoint3& loc, float radius) const;
    __forceinline bool CheckSearchArea(const NiPoint3& loc) const
    {
        if (spSearchArea) {
            SphereQuery q(loc, fActorRadius);
            SphereLambda fn;
            fn.pSphere = &q;
            if (BSTArray_ForEach(spSearchArea->Shapes, fn) != 1) {
                return false;
            }
        }
        return true;
    }
};

class CombatPathBuilder {
public:
    virtual ~CombatPathBuilder();
    virtual void vfn08();
    virtual void vfn10();
    virtual float GetActorRadius();             // +0x18
};

template <class Node, class Edge, uint32_t MaxConnected>
class AStarSearch {
public:
    virtual ~AStarSearch();

    uint8_t unk08[0x110];
    AStarNode<Node, Edge>* pLastSearchedNode;   // +0x118
    uint8_t unk120[0x48];

    template <class Allocator>
    bool Search(BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray, bool flag);

    template <class Allocator>
    void GetPathToNode(const AStarNode<Node, Edge>* node, BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray);

    __forceinline bool IsSearching() const { return pLastSearchedNode != 0; }
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    enum STATE {
        STATE_SEARCHING = 0,
        STATE_SUCCESS = 1,
        STATE_FAILED = 2,
    };

    CombatPathBuilder* pBuilder;                                         // +0x168
    CombatPathingRequest* spRequest;                                     // +0x170
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> NodeArray;  // +0x178
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> LinkArray;  // +0x190
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> WaypointArray; // +0x1a8
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pAlternateGoalNode; // +0x1c0
    STATE eState;                                                        // +0x1c8
    uint32_t unk1cc;

    virtual STATE Search() = 0;

protected:
    void SetupSearch();
};

class CombatPathingGoalPolicyFindAttackLocation {
public:
    uint8_t unk00[0x5c];
    NiPoint3 GoalLocation;
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCovered {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCharge {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyDistract {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyFlank {
public:
    uint8_t unk00[0x20];
};

template <class BasePolicy>
class CombatPathingSearchPolicyTunnel {
public:
    uint8_t unk00[0x20];
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual STATE Search();
};

// src: PC_PDB_2019 0x141116390
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >::Search()
{
    if (eState != STATE_FAILED) {
        STATE state = STATE_FAILED;
        SetupSearch();
        bool bStarted = IsSearching();
        if (!bStarted) {
            bStarted = spRequest->CheckSearchStarted(this);
        }
        if (bStarted) {
            if (AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::Search(
                    NodeArray, LinkArray, (spRequest->ucSearchFlags & 1) != 0)) {
                state = STATE_SUCCESS;
            } else {
                state = (pLastSearchedNode == 0) ? STATE_FAILED : STATE_SEARCHING;
                if (state == STATE_FAILED && pAlternateGoalNode) {
                    GetPathToNode(pAlternateGoalNode, NodeArray, LinkArray);
                    state = STATE_SUCCESS;
                }
            }
            if (state == STATE_SUCCESS && NodeArray.size != 0) {
                uint32_t nodeCount = NodeArray.size;
                if (nodeCount == 2) {
                    if (NodeArray[0].GetHandle() == NodeArray.Back().GetHandle()) {
                        LinkArray.Clear();
                    }
                }
                NiPoint3 goalLocation = this->GoalLocation;
                if (NodeArray.size == 1) {
                    NodeArray.Add(NodeArray[0]);
                }
                CombatPathingRequest* req = spRequest;
                float radius = pBuilder->GetActorRadius();
                if (req->CheckSearchArea(goalLocation) &&
                    !req->CheckLocationBlocked(goalLocation, radius)) {
                    NodeArray[NodeArray.size - 1].Location = goalLocation;
                } else {
                    state = STATE_FAILED;
                }
            }
        }
        eState = state;
    }

    if (eState != STATE_SEARCHING && !spRequest->CheckSearchCompleted(this)) {
        eState = STATE_FAILED;
    }
    return eState;
}
}   // namespace f4m_141116390
