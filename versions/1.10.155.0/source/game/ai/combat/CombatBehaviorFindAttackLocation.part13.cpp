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
