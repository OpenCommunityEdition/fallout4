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

// @f4 0x141107510
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141107520 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141107520

// @f4 0x141107560
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141107570 {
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
}   // namespace f4m_141107570

// @f4 0x1411075f0
// <lambda_ef860cb8f81404b76d07152a424111e9>::operator()   combatpathingrequest.h:70
namespace f4m_141107600 {
struct Node_141107600
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_141107600* a_node, Node_141107600* a_other);

extern MatchFunc** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct NodeRef_141107600
{
    Node_141107600* node;
};

uint32_t lambda_ef860cb8_op_call(NodeRef_141107600* a_this, Node_141107600* a_node)
{
    if ((a_node->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_141107600

// @f4 0x141107660
// <lambda_03c43929d188259af55dcdd4874c2ea2>::operator()   combatpathingrequest.h:71
namespace f4m_141107670 {
struct Condition
{
    uint16_t id;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*ConditionEvaluator)(const Condition* condition, const Condition* subject);
extern ConditionEvaluator** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct ConditionContext
{
    const Condition* subject;

    uint32_t lambda_03c43929_op_call(const Condition* condition) const;
};

uint32_t ConditionContext::lambda_03c43929_op_call(const Condition* condition) const
{
    if (!(condition->flags & 0x80))
    {
        const Condition* input = subject;
        const bool value = CombatMathUtilities_pCheckIntersectionFunctionArray[condition->type][input->type](condition, input);
        const uint8_t expected = condition->flags & 1;
        if (static_cast<uint8_t>(value) == expected)
            return 0;
    }
    return 1;
}
}   // namespace f4m_141107670

// @f4 0x1411076d0
// <lambda_4cd50639fe2301a6d7d8390cc2904e8b>::operator()   combatpathingrequest.h:72
namespace f4m_1411076e0 {
struct Node_1411076e0 {
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*PredFn_1411076e0)(Node_1411076e0*, Node_1411076e0*);
extern PredFn_1411076e0** CombatMathUtilities_pCheckIntersectionFunctionArray;

// src: reasoned name (evaluate node predicate via 2D dispatch table)
int lambda_4cd50639_op_call(Node_1411076e0** a, Node_1411076e0* b) {
    if ((b->flags & 0x80) != 0) {
        Node_1411076e0* n = *a;
        if (CombatMathUtilities_pCheckIntersectionFunctionArray[b->type][n->type](b, n) != ((b->flags & 1) != 0)) {
            return false;
        }
    }
    return true;
}
}   // namespace f4m_1411076e0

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

// @f4 0x1411080b0
// CombatBehaviorFindLateralAttackLocation::SaveGame   combatbehaviorfindattacklocation.cpp:193
namespace f4m_1411080c0 {
void AITimer_SaveGame(void*, void*);
void CombatObjectT_Save(void*, void*);

void CombatBehaviorFindLateralAttackLocation_SaveGame(void* apArg1, void* apArg2)
{
    CombatObjectT_Save(apArg2, *reinterpret_cast<void**>(apArg1));
    CombatObjectT_Save(apArg2, *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(apArg1) + 8));
    AITimer_SaveGame(reinterpret_cast<uint8_t*>(apArg1) + 0x10, apArg2);
}
}   // namespace f4m_1411080c0

// @f4 0x141108100
// CombatBehaviorFindLateralAttackLocation::LoadGame   combatbehaviorfindattacklocation.cpp:205
namespace f4m_141108110 {
// A reference-counted engine object: vtable first, reference count second.
struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement((long*)&refCount); }
    long DecRefCount() { return _InterlockedDecrement((long*)&refCount); }

    long refCount;
};

template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* object) {
        T* old = m_pObject;
        if (old != object) {
            if (object)
                object->IncRefCount();
            m_pObject = object;
            if (old) {
                long count = old->DecRefCount();
                if (count == 0)
                    old->DeleteThis();
            }
        }
        return *this;
    }

    T* m_pObject;
};

struct Target {
    NiPointer<NiRefObject> m_first;
    NiPointer<NiRefObject> m_second;
    uint64_t m_third;
};

extern NiRefObject* CombatObjectT_Load(void* object);
extern void AITimer_LoadGame(void* dest, void* object);

// src: none; placeholder name.
void CombatBehaviorFindLateralAttackLocation_LoadGame(Target* self, void* object)
{
    self->m_first = CombatObjectT_Load(object);
    self->m_second = CombatObjectT_Load(object);
    AITimer_LoadGame(&self->m_third, object);
}
}   // namespace f4m_141108110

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

// @f4 0x141108480
// CombatPathingGoalPolicyFindAttackLocation::SaveGame   combatbehaviorfindattacklocation.cpp:353
namespace f4m_141108490 {
struct Object;

struct Member30_Object
{
	char data[0x8];
};

struct Member38_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x28];
	unsigned __int64 u28;
	Member30_Object k30;
	Member38_Object k38;
};

void CombatObjectT_Save(unsigned __int64, unsigned __int64);
void CombatRange_SaveGame(void*, unsigned __int64);

void CombatPathingGoalPolicyFindAttackLocation_SaveGame(Object* apThis, unsigned __int64 auiArg1)
{
	CombatObjectT_Save(auiArg1, apThis->u28);
	CombatRange_SaveGame(&apThis->k30, auiArg1);
	CombatRange_SaveGame(&apThis->k38, auiArg1);
}
}   // namespace f4m_141108490

// @f4 0x1411084d0
// CombatPathingGoalPolicyFindAttackLocation::LoadGame   combatbehaviorfindattacklocation.cpp:365
namespace f4m_1411084e0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	void IncRefCount() { _InterlockedIncrement(&m_refCount); }

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	NiPointer& operator=(T* a_object)
	{
		T* old = m_object;
		if (old != a_object) {
			if (a_object) {
				a_object->IncRefCount();
			}
			m_object = a_object;
			if (old) {
				old->DecRefCount();
			}
		}
		return *this;
	}

	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

struct LoadSource;

NiRefObject* CombatObjectT_Load(LoadSource* a_source);

struct LoadedValue
{
	void* m_data;  // 00
};

void CombatRange_LoadGame(LoadedValue* a_value, LoadSource* a_source);

// Loads the object pointer at +0x28 from the source, then the values at +0x30 and +0x38.
struct PointerThenTwoValues
{
	void*                  unk00;     // 00
	void*                  unk08;     // 08
	void*                  unk10;     // 10
	void*                  unk18;     // 18
	void*                  unk20;     // 20
	NiPointer<NiRefObject> m_object;  // 28
	LoadedValue            m_first;   // 30
	LoadedValue            m_second;  // 38

	void CombatPathingGoalPolicyFindAttackLocation_LoadGame(LoadSource* a_source);
};

void PointerThenTwoValues::CombatPathingGoalPolicyFindAttackLocation_LoadGame(LoadSource* a_source)
{
	m_object = CombatObjectT_Load(a_source);
	CombatRange_LoadGame(&m_first, a_source);
	CombatRange_LoadGame(&m_second, a_source);
}
}   // namespace f4m_1411084e0

// @f4 0x141108540
// CombatPathingGoalPolicyFindAttackLocation::operator=   combatbehaviorfindattacklocation.cpp:342
namespace f4m_141108550 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	void IncRefCount() { _InterlockedIncrement(&m_refCount); }

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	NiPointer& operator=(T* a_object)
	{
		T* old = m_object;
		if (old != a_object) {
			if (a_object) {
				a_object->IncRefCount();
			}
			m_object = a_object;
			if (old) {
				old->DecRefCount();
			}
		}
		return *this;
	}

	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

struct CopiedValue
{
	void* m_data;  // 00
};

// Copies the first field, the object pointer at +0x28 (NiPointer assignment) and the values at +0x30 and +0x38 from
// another instance; the fields between +8 and +0x20 are left as they are.
struct PointerAndTwoValues
{
	void*                  m_head;    // 00
	void*                  unk08;     // 08
	void*                  unk10;     // 10
	void*                  unk18;     // 18
	void*                  unk20;     // 20
	NiPointer<NiRefObject> m_object;  // 28
	CopiedValue            m_first;   // 30
	CopiedValue            m_second;  // 38

	void CombatPathingGoalPolicyFindAttackLocation_op_assign(const PointerAndTwoValues& a_other);
};

void PointerAndTwoValues::CombatPathingGoalPolicyFindAttackLocation_op_assign(const PointerAndTwoValues& a_other)
{
	m_head = a_other.m_head;
	NiRefObject* old = m_object.m_object;
	NiRefObject* object = a_other.m_object.m_object;
	if (old != object) {
		if (object) {
			object->IncRefCount();
		}
		m_object.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
	m_first = a_other.m_first;
	m_second = a_other.m_second;
}
}   // namespace f4m_141108550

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

// @f4 0x141108e80
// CombatBehaviorFindAttackLocation::SaveGame   combatbehaviorfindattacklocation.cpp:433
namespace f4m_141108e90 {
void AITimer_SaveGame(void*, void*);
void CombatObjectT_Save(void*, void*);

void CombatBehaviorFindAttackLocation_SaveGame(void* apArg1, void* apArg2)
{
    CombatObjectT_Save(apArg2, *reinterpret_cast<void**>(apArg1));
    CombatObjectT_Save(apArg2, *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(apArg1) + 8));
    AITimer_SaveGame(reinterpret_cast<uint8_t*>(apArg1) + 0x10, apArg2);
}
}   // namespace f4m_141108e90

// @f4 0x141108ed0
// CombatBehaviorFindAttackLocation::LoadGame   combatbehaviorfindattacklocation.cpp:444
namespace f4m_141108ee0 {
// A reference-counted engine object: vtable first, reference count second.
struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement((long*)&refCount); }
    long DecRefCount() { return _InterlockedDecrement((long*)&refCount); }

    long refCount;
};

template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* object) {
        T* old = m_pObject;
        if (old != object) {
            if (object)
                object->IncRefCount();
            m_pObject = object;
            if (old) {
                long count = old->DecRefCount();
                if (count == 0)
                    old->DeleteThis();
            }
        }
        return *this;
    }

    T* m_pObject;
};

struct Target {
    NiPointer<NiRefObject> m_first;
    NiPointer<NiRefObject> m_second;
    uint64_t m_third;
};

extern NiRefObject* CombatObjectT_Load(void* object);
extern void AITimer_LoadGame(void* dest, void* object);

// src: none; placeholder name.
void CombatBehaviorFindAttackLocation_LoadGame(Target* self, void* object)
{
    self->m_first = CombatObjectT_Load(object);
    self->m_second = CombatObjectT_Load(object);
    AITimer_LoadGame(&self->m_third, object);
}
}   // namespace f4m_141108ee0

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

// @f4 0x141109570
// CombatBehaviorFindAllyAttackLocation::SaveGame   combatbehaviorfindattacklocation.cpp:562
namespace f4m_141109580 {
void AITimer_SaveGame(void*, void*);
void CombatObjectT_Save(void*, void*);

void CombatBehaviorFindAllyAttackLocation_SaveGame(void* apArg1, void* apArg2)
{
    CombatObjectT_Save(apArg2, *reinterpret_cast<void**>(apArg1));
    AITimer_SaveGame(reinterpret_cast<uint8_t*>(apArg1) + 8, apArg2);
}
}   // namespace f4m_141109580

// @f4 0x1411095b0
// CombatBehaviorFindAllyAttackLocation::LoadGame   combatbehaviorfindattacklocation.cpp:572
namespace f4m_1411095c0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	void IncRefCount() { _InterlockedIncrement(&m_refCount); }

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	NiPointer& operator=(T* a_object)
	{
		T* old = m_object;
		if (old != a_object) {
			if (a_object) {
				a_object->IncRefCount();
			}
			m_object = a_object;
			if (old) {
				old->DecRefCount();
			}
		}
		return *this;
	}

	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

struct LoadSource;

NiRefObject* CombatObjectT_Load(LoadSource* a_source);

struct LoadedRecord;

void AITimer_LoadGame(LoadedRecord* a_record, LoadSource* a_source);

struct LoadedRecord
{
	void* m_data;  // 00
};

// Loads the object pointer at +0 from the source, then the record at +8.
struct PointerThenRecord
{
	NiPointer<NiRefObject> m_object;  // 00
	LoadedRecord           m_record;  // 08

	void CombatBehaviorFindAllyAttackLocation_LoadGame(LoadSource* a_source);
};

void PointerThenRecord::CombatBehaviorFindAllyAttackLocation_LoadGame(LoadSource* a_source)
{
	m_object = CombatObjectT_Load(a_source);
	AITimer_LoadGame(&m_record, a_source);
}
}   // namespace f4m_1411095c0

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

// @f4 0x141109ab0
// CombatBehaviorFindHoldPositionAttackLocation::SaveGame   combatbehaviorfindattacklocation.cpp:659
namespace f4m_141109ac0 {
void AITimer_SaveGame(void*, void*);
void CombatObjectT_Save(void*, void*);

void CombatBehaviorFindHoldPositionAttackLocation_SaveGame(void* apArg1, void* apArg2)
{
    CombatObjectT_Save(apArg2, *reinterpret_cast<void**>(apArg1));
    AITimer_SaveGame(reinterpret_cast<uint8_t*>(apArg1) + 8, apArg2);
}
}   // namespace f4m_141109ac0

// @f4 0x141109af0
// CombatBehaviorFindHoldPositionAttackLocation::LoadGame   combatbehaviorfindattacklocation.cpp:669
namespace f4m_141109b00 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	void IncRefCount() { _InterlockedIncrement(&m_refCount); }

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	NiPointer& operator=(T* a_object)
	{
		T* old = m_object;
		if (old != a_object) {
			if (a_object) {
				a_object->IncRefCount();
			}
			m_object = a_object;
			if (old) {
				old->DecRefCount();
			}
		}
		return *this;
	}

	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

struct LoadSource;

NiRefObject* CombatObjectT_Load(LoadSource* a_source);

struct LoadedRecord;

void AITimer_LoadGame(LoadedRecord* a_record, LoadSource* a_source);

struct LoadedRecord
{
	void* m_data;  // 00
};

// Loads the object pointer at +0 from the source, then the record at +8.
struct PointerThenRecordB
{
	NiPointer<NiRefObject> m_object;  // 00
	LoadedRecord           m_record;  // 08

	void CombatBehaviorFindHoldPositionAttackLocation_LoadGame(LoadSource* a_source);
};

void PointerThenRecordB::CombatBehaviorFindHoldPositionAttackLocation_LoadGame(LoadSource* a_source)
{
	m_object = CombatObjectT_Load(a_source);
	AITimer_LoadGame(&m_record, a_source);
}
}   // namespace f4m_141109b00

// @f4 0x141109b50
// CombatBehaviorTreeFindAttackLocation::Initialize   combatbehaviorfindattacklocation.cpp:60
namespace f4m_141109b60 {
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


struct TimestampKey;
extern TimestampKey FindAttackLocationFailedTimeStampKey_f;
float AITimer_QTimer();
struct TimestampNode : TreeNode { TimestampKey* key; float (*clock)(); };
extern const char DAT_142d6b5e8;
extern const char DAT_142d6b528;
extern const char DAT_142d6b468;
extern const char DAT_142d6b3a8;
extern const char DAT_142d6b2e8;
extern const char DAT_142d0acd8;
extern const char DAT_142d6b228;

void CombatBehaviorTreeFindAttackLocation_Initialize(BehaviorTree* tree)
{
    TimestampNode* timestamp;
    if (TimestampNode* storage = AllocateNode<TimestampNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &DAT_142d6b5e8;
        storage->key = &FindAttackLocationFailedTimeStampKey_f;
        storage->clock = AITimer_QTimer;
        timestamp = storage;
    } else {
        timestamp = 0;
    }
    TreeNode* ally;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &DAT_142d6b528;
        ally = storage;
    } else {
        ally = 0;
    }
    TreeNode* hold;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &DAT_142d6b468;
        hold = storage;
    } else {
        hold = 0;
    }
    TreeNode* move;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &DAT_142d6b3a8;
        move = storage;
    } else {
        move = 0;
    }
    TreeNode* lateral;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &DAT_142d6b2e8;
        lateral = storage;
    } else {
        lateral = 0;
    }
    TreeNode* selector;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &DAT_142d0acd8;
        selector = storage;
    } else {
        selector = 0;
    }
    TreeNode* context;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &DAT_142d6b228;
        context = storage;
    } else {
        context = 0;
    }
    TreeBranch timestampBranch;
    TreeBranch* timestampResult = CombatBehaviorTree_AddNode(&timestampBranch, "Set Failed Timestamp", timestamp);
    TreeBranch allyBranch;
    TreeBranch* allyResult = CombatBehaviorTree_AddNode(&allyBranch, "Find Ally Attack Location", ally);
    TreeBranch holdBranch;
    TreeBranch* holdResult = CombatBehaviorTree_AddNode(&holdBranch, "Find Hold Position Location", hold);
    TreeBranch moveBranch;
    TreeBranch* moveResult = CombatBehaviorTree_AddNode(&moveBranch, "Find Attack Location", move);
    TreeBranch lateralBranch;
    TreeBranch* lateralResult = CombatBehaviorTree_AddNode(&lateralBranch, "Find Lateral Attack Location", lateral);
    TreeBranch* children1 = CombatBehaviorTree_TreeBuilder_op_convert(lateralResult, moveResult);
    TreeBranch* children2 = CombatBehaviorTree_TreeBuilder_op_convert(children1, holdResult);
    TreeBranch* children3 = CombatBehaviorTree_TreeBuilder_op_convert(children2, allyResult);
    TreeBranch* children4 = CombatBehaviorTree_TreeBuilder_op_convert(children3, timestampResult);
    TreeBranch selectorBranch;
    TreeBranch* selectorResult = CombatBehaviorTree_AddNode(&selectorBranch, "Find Attack Location Selector", selector);
    TreeBranch* subtree5 = CombatBehaviorTree_TreeBuilder_op_at(selectorResult, children4);
    TreeBranch contextBranch;
    TreeBranch* contextResult = CombatBehaviorTree_AddNode(&contextBranch, "Find Attack Location Context", context);
    TreeBranch* subtree6 = CombatBehaviorTree_TreeBuilder_op_at(contextResult, subtree5);
    TreeNode* root = CombatBehaviorTree_TreeBuilder_GetNode(subtree6);
    CombatBehaviorTree_CreateTree(tree, root);
    contextBranch.Release();
    selectorBranch.Release();
    lateralBranch.Release();
    moveBranch.Release();
    holdBranch.Release();
    allyBranch.Release();
    timestampBranch.Release();
}
}   // namespace f4m_141109b60

// @f4 0x14110a000
// <lambda_afae9c7193a31f58741b8e24ac585371>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14110a010 {
struct Resource;
struct ResourceQueue {};
struct ResourceManager
{
    uint8_t managerState[0x200];
    ResourceQueue queue;
};

extern ResourceManager* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(ResourceQueue* queue, Resource* resource, uint32_t priority);

struct RaisePriority
{
    uint32_t priority;
    bool lambda_afae9c71_op_call(Resource* const& resource) const;
};

bool RaisePriority::lambda_afae9c71_op_call(Resource* const& resource) const
{
    Resource* requested = resource;
    if (requested)
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd8->queue,
                      requested, priority);
    return false;
}
}   // namespace f4m_14110a010

// @f4 0x14110a080
// <lambda_bc25a36498b22a9de76ca1cf3729f405>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14110a090 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_bc25a364_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14110a090

// @f4 0x14110a110
// <lambda_4cc297a0278eeb1f7d11092fad88718a>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14110a120 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_4cc297a0_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14110a120

// @f4 0x14110a130
// <lambda_4cc297a0278eeb1f7d11092fad88718a>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14110a140 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_4cc297a0(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14110a140

// @f4 0x14110a180
// <lambda_6a8857ba8c9e0142980ea7cc417e240c>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14110a190 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_6a8857ba_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14110a190

// @f4 0x14110a1d0
// <lambda_6a8857ba8c9e0142980ea7cc417e240c>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14110a1e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_6a8857ba(ManagedObject* const& object)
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
}   // namespace f4m_14110a1e0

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

// @f4 0x14110a470
// CombatBehaviorSetBlackboardData::CombatBehaviorSetBlackboardData<AITimeStamp,CombatBehaviorExpression<CombatBehaviorFunc<float (__cdecl*)(void)> > >   combatbehaviormisc.h:134
namespace f4m_14110a480 {
struct ValueTable
{
    void CombatBlackboard_Set(const uint32_t& key, const float& value);
};

struct ProcessLists
{
    uint8_t unk00[0x58];
    ValueTable* unk58;
};

struct ProcessManager
{
    uint8_t unk00[0x68];
    ProcessLists* unk68;
};

struct ThreadData
{
    uint8_t unk000[0x158];
    ProcessManager* unk158;
};

extern __declspec(thread) ThreadData* CombatBehaviorController_pCurrentThread;

class CallResult
{
public:
    CallResult() {}
};

typedef float (*ValueGetter)();

CallResult CombatBehaviorSetBlackboardData_ctor(const uint32_t& key, const ValueGetter& getter)
{
    ValueTable* table = CombatBehaviorController_pCurrentThread->unk158->unk68->unk58;
    table->CombatBlackboard_Set(key, getter());
    return CallResult();
}
}   // namespace f4m_14110a480

// @f4 0x14110a4e0
// CombatBehaviorExpression<CombatBehaviorFunc<float (__cdecl*)(void)> >::operator<AITimeStamp> AITimeStamp   combatbehaviorexpression.h:63
namespace f4m_14110a4f0 {
// src: reasoned layout from this function: an object whose first field is a function taking it
struct FloatCallback {
    float (*compute)(FloatCallback* self);   // 00
};

// src: the function's name is not known. Stores the callback's result through the second argument and returns it.
float* CombatBehaviorExpression_op_lessAITimeStamp(FloatCallback* callback, float* result)
{
    *result = callback->compute(callback);
    return result;
}
}   // namespace f4m_14110a4f0

// @f4 0x14110a500
// CombatBehaviorFunc<float (__cdecl*)(void)>::operator<AITimeStamp> AITimeStamp   combatbehaviorexpression.h:86
namespace f4m_14110a510 {
// src: reasoned layout from this function: an object whose first field is a function taking it
struct FloatCallback {
    float (*compute)(FloatCallback* self);   // 00
};

// src: the function's name is not known. Stores the callback's result through the second argument and returns it.
float* CombatBehaviorFunc_op_lessAITimeStamp(FloatCallback* callback, float* result)
{
    *result = callback->compute(callback);
    return result;
}
}   // namespace f4m_14110a510

// @f4 0x14110a520
// BSTArray<BSTTuple<BGSWorldLocation,float>,BSScrapArrayAllocator>::Add<BGSWorldLocation,float>   bstarray.inl:641
namespace f4m_14110a530 {
// A point in space.  src: Gamebryo naming
class NiPoint3 {
public:
    NiPoint3(const NiPoint3& other) throw() : x(other.x), y(other.y), z(other.z) {}

    float x;
    float y;
    float z;
};

// Where something is and what it relates to.
struct Placement {
    NiPoint3 position;
    void* reference;
};

// A placement with a size.
struct SizedPlacement {
    SizedPlacement(const Placement& placement, float size) throw()
        : position(placement.position), reference(placement.reference), size(size)
    {
    }

    NiPoint3 position;
    void* reference;
    float size;
};

struct SizedPlacementArray : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t BSTArray_Add(const Placement& placement, float size);
};

// Appends the placement with the given size and returns its index, or 0xFFFFFFFF when the array cannot grow.
uint32_t SizedPlacementArray::BSTArray_Add(const Placement& placement, float size)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = AddUninitialized(functor, capacity, sizeof(SizedPlacement));
    if (index != 0xFFFFFFFF) {
        SizedPlacement item(placement, size);
        new (&static_cast<SizedPlacement*>(data)[index]) SizedPlacement(item);
    }
    return index;
}
}   // namespace f4m_14110a530

// @f4 0x14110a680
// CombatBehaviorStack::Allocate<CombatBehaviorFindAttackLocation>   combatbehaviorstack.inl:74
namespace f4m_14110a690 {
// CombatBehaviorStack_Allocate: appends a new 24-byte record to a byte buffer: makes room for it (CombatBehaviorStack_CheckBuffer), builds it in place
// (two null pointers and two floats at the lowest finite value) and returns a handle of the buffer and the record's
// offset. The buffer, the record and the handle are private stand-ins in own words; the record's fields are named by
// their offsets.

struct Record
{
    Record() : unknown00(0), unknown08(0), unknown10(-FLT_MAX), unknown14(-FLT_MAX) {}

    void* unknown00;
    void* unknown08;
    float unknown10;
    float unknown14;
};

struct ByteBuffer;

struct RecordHandle
{
    ByteBuffer* buffer;
    uint32_t offset;
};

struct ByteBuffer
{
    RecordHandle CombatBehaviorStack_Allocate();
    void CombatBehaviorStack_CheckBuffer(uint32_t size);   // makes room for the given size

    uint8_t* data;
    uint32_t unknown008;
    uint32_t size;
};

RecordHandle ByteBuffer::CombatBehaviorStack_Allocate()
{
    uint32_t newSize = size + sizeof(Record);
    CombatBehaviorStack_CheckBuffer(newSize);
    RecordHandle handle = { this, size };
    size = newSize;
    new (data + handle.offset) Record;
    return handle;
}
}   // namespace f4m_14110a690

// @f4 0x14110a740
// CombatBehaviorStack::Allocate<CombatBehaviorFindLateralAttackLocation>   combatbehaviorstack.inl:74
namespace f4m_14110a750 {
// CombatBehaviorStack_Allocate_2: appends a new 24-byte record to a byte buffer: makes room for it (CombatBehaviorStack_CheckBuffer), builds it in place
// (two null pointers and two floats at the lowest finite value) and returns a handle of the buffer and the record's
// offset. The buffer, the record and the handle are private stand-ins in own words; the record's fields are named by
// their offsets.

struct Record
{
    Record() : unknown00(0), unknown08(0), unknown10(-FLT_MAX), unknown14(-FLT_MAX) {}

    void* unknown00;
    void* unknown08;
    float unknown10;
    float unknown14;
};

struct ByteBuffer;

struct RecordHandle
{
    ByteBuffer* buffer;
    uint32_t offset;
};

struct ByteBuffer
{
    RecordHandle CombatBehaviorStack_Allocate_2();
    void CombatBehaviorStack_CheckBuffer(uint32_t size);   // makes room for the given size

    uint8_t* data;
    uint32_t unknown008;
    uint32_t size;
};

RecordHandle ByteBuffer::CombatBehaviorStack_Allocate_2()
{
    uint32_t newSize = size + sizeof(Record);
    CombatBehaviorStack_CheckBuffer(newSize);
    RecordHandle handle = { this, size };
    size = newSize;
    new (data + handle.offset) Record;
    return handle;
}
}   // namespace f4m_14110a750

// @f4 0x14110a7a0
// CombatBehaviorStack::Allocate<CombatBehaviorSetBlackboardData>   combatbehaviorstack.inl:74
namespace f4m_14110a7b0 {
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
Cursor* CombatBehaviorStack_Allocate_3(Buffer* buffer, Cursor* out)
{
    uint32_t newSize = buffer->size + 4;
    CombatBehaviorStack_CheckBuffer(buffer, newSize);
    uint32_t offset = buffer->size;
    out->buffer = buffer;
    out->offset = offset;
    buffer->size = newSize;
    return out;
}
}   // namespace f4m_14110a7b0

// @f4 0x14110a7f0
// CombatBehaviorStack::Allocate<CombatBehaviorSetBlackboardData,CombatBlackboardKey<AITimeStamp> *,CombatBehaviorExpression<CombatBehaviorFunc<float (__cdecl*)(void)> > >   combatbehaviorstack.inl:99
namespace f4m_14110a800 {
// Appends a 4-byte record to the byte buffer: makes room (CombatBehaviorStack_CheckBuffer), returns a reference (buffer, offset) to
// the new record and constructs it in place from `source` and `context` (CombatBehaviorSetBlackboardData_ctor, skipped for a null address
// like a placement new). Real names unknown.

struct Source14110a800;
struct Context14110a800;

struct Record14110a800
{
    void CombatBehaviorSetBlackboardData_ctor(Source14110a800* source, Context14110a800* context);   // constructor

    char data[4];
};

struct ByteBuffer14110a800;

struct RecordRef14110a800
{
    ByteBuffer14110a800* buffer;   // 00
    uint32_t offset;               // 08
};

struct ByteBuffer14110a800
{
    RecordRef14110a800 Append(Source14110a800* const& source, Context14110a800* context);
    void CombatBehaviorStack_CheckBuffer(uint32_t size);   // reserves `size` bytes

    char* data;         // 00
    uint32_t unk08;     // 08
    uint32_t size;      // 0c
};

RecordRef14110a800 ByteBuffer14110a800::Append(Source14110a800* const& source, Context14110a800* context)
{
    uint32_t newSize = size + sizeof(Record14110a800);
    CombatBehaviorStack_CheckBuffer(newSize);
    RecordRef14110a800 ref;
    ref.buffer = this;
    ref.offset = size;
    size = newSize;
    Record14110a800* record = (Record14110a800*)(data + ref.offset);
    if (record)
        record->CombatBehaviorSetBlackboardData_ctor(source, context);
    return ref;
}
}   // namespace f4m_14110a800

// @f4 0x14110a880
// CombatUtilities::CheckDistance<CombatHandlePtrProxy<Actor>,NiPoint3>   combatutilities.h:209
namespace f4m_14110a890 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object4
{
    float m0; // +0x0
    int m4; // +0x4
};

struct StackObj20
{
    Object2* m0; // +0x0
    void* m8; // +0x8
};


void* BSPointerHandleManagerInterface_GetSmartPointer(void*, void*, void*);
float CombatUtilities_CalculateDistanceSquared(void*, void*);

void* CombatUtilities_CheckDistance(Object4* apArg1, Object* apArg2, void* apArg3)
{
    StackObj20 tmp;
    void* value6;
    void* result;
    Object3* sub;
    long result2;
    void* result3;
    float result4;
    tmp.m0 = 0;
    void* value5;
    if (apArg2->m8 != 0)
    {
        result = BSPointerHandleManagerInterface_GetSmartPointer(&apArg2->m8, &tmp, apArg3);
        tmp.m8 = tmp.m0;
        if (tmp.m0 == 0)
        {
            value6 = tmp.m0;
            goto L_61;
        }
        sub = (Object3*)&tmp.m0->m20;
        result2 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result2 - 1) & 0x3ff) == 0)
        {
            result3 = sub->vf1();
        }
        value5 = tmp.m8;
    }
    else
    {
        value5 = apArg2->m0;
    }
    value6 = value5;
    L_61: ;
    result4 = CombatUtilities_CalculateDistanceSquared(value6, apArg3);
    apArg1->m4 = 0;
    apArg1->m0 = result4;
    return apArg1;
}
}   // namespace f4m_14110a890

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

// @f4 0x14110ad30
// BSTArray<BSTTuple<BGSWorldLocation,float>,BSScrapArrayAllocator>::ConstructItems<BGSWorldLocation,float>   bstarray.inl:1366
namespace f4m_14110ad40 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& pt) : x(pt.x), y(pt.y), z(pt.z) {}
};

class TESForm;
class BGSWorldLocation {
public:
    NiPoint3 Point;
    TESForm* pSpace;
};

class ScrapHeap;
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned uiAllocSize;
};

template<class A, class B>
struct BSTTuple {
    A first;
    B second;
    BSTTuple(const A& a, const B& b) : first(a), second(b) {}
};
typedef BSTTuple<BGSWorldLocation, float> LocationTuple;

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P, class Q> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0, Q aP1);
};

template<> template<>
// src: PC_PDB_2019 0x14110ad40
void BSTArray<LocationTuple, BSScrapArrayAllocator>::ConstructItems<BGSWorldLocation, float>(
    unsigned aiStartIndex, unsigned aiCount, BGSWorldLocation aP0, float aP1)
{
    LocationTuple* next = static_cast<LocationTuple*>(pBuffer) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) LocationTuple(aP0, aP1);
}
}   // namespace f4m_14110ad40

// @f4 0x14110b070
// CombatPathUtilities::CreateCombatPath<CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>   combatpathutilities.inl:69
namespace f4m_14110b080 {
// Factory: picks one of four object kinds from a type test and two flag bits,
// allocates it on the default heap, constructs it and runs its setup virtual.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Made_FUN_14110b080;

struct Flags_FUN_14110b080
{
	uint64_t bits;
};

struct MadeVtbl_FUN_14110b080
{
	void* slots[21];
	void (*Setup)(Made_FUN_14110b080* self, Flags_FUN_14110b080 flags); // 0xA8
};

struct Made_FUN_14110b080
{
	MadeVtbl_FUN_14110b080* vtbl;
};

struct Counted_FUN_14110b080
{
	uint8_t pad00[0x30];
	uint32_t count; // 0x30
};

struct Holder_FUN_14110b080
{
	uint8_t pad00[0x40];
	Counted_FUN_14110b080* counted; // 0x40
};

struct Source_FUN_14110b080
{
	uint8_t pad00[0x328];
	Holder_FUN_14110b080* holder; // 0x328
};

bool CombatPathUtilities_CheckUseCoveredPath(Source_FUN_14110b080* source, Flags_FUN_14110b080 flags);
bool CombatPathUtilities_CheckUseSharedPath(Source_FUN_14110b080* source, Flags_FUN_14110b080 flags);
bool TESObjectREFR_IsCellAttached(Source_FUN_14110b080* source);
Made_FUN_14110b080* CombatPathT_ctor(void* memory, Source_FUN_14110b080* source, void* target, void* extra, Flags_FUN_14110b080 flags);
Made_FUN_14110b080* CombatPathT_ctor_2(void* memory, Source_FUN_14110b080* source, void* target, void* extra, Flags_FUN_14110b080 flags);
Made_FUN_14110b080* CombatPathT_ctor_3(void* memory, Source_FUN_14110b080* source, void* target, void* extra, Flags_FUN_14110b080 flags);
Made_FUN_14110b080* CombatPathT_ctor_4(void* memory, Source_FUN_14110b080* source, void* target, void* extra, Flags_FUN_14110b080 flags);

static void* HeapAllocate(unsigned int size)
{
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

Made_FUN_14110b080* CombatPathUtilities_CreateCombatPath(Source_FUN_14110b080* source, void* target, void* extra, Flags_FUN_14110b080 flags)
{
	Made_FUN_14110b080* made;
	if (CombatPathUtilities_CheckUseCoveredPath(source, flags))
	{
		if (CombatPathUtilities_CheckUseSharedPath(source, flags))
		{
			void* memory = HeapAllocate(0x1A8);
			made = memory ? CombatPathT_ctor(memory, source, target, extra, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0x150);
			made = memory ? CombatPathT_ctor_2(memory, source, target, extra, flags) : 0;
		}
	}
	else
	{
		if (CombatPathUtilities_CheckUseSharedPath(source, flags))
		{
			void* memory = HeapAllocate(0x170);
			made = memory ? CombatPathT_ctor_3(memory, source, target, extra, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0x118);
			made = memory ? CombatPathT_ctor_4(memory, source, target, extra, flags) : 0;
		}
	}
	made->vtbl->Setup(made, flags);
	return made;
}
}   // namespace f4m_14110b080

// @f4 0x14110b250
// CombatBehaviorTree::CreateContext<CombatBehaviorContextFindAttackLocation>   combatbehaviortree.inl:186
namespace f4m_14110b260 {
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

// src: RTTI
class CombatBehaviorContextFindAttackLocation;

// src: RTTI
template <class Context>
class CombatBehaviorTreeCreateContextNode : public CombatBehaviorTreeNode {
public:
    virtual ~CombatBehaviorTreeCreateContextNode();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node that creates the combat context)
template <class Context>
CombatBehaviorTreeNode* CombatBehaviorTreeCreateContextNode<Context>::Create()
{
    return new CombatBehaviorTreeCreateContextNode<Context>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeCreateContextNode<CombatBehaviorContextFindAttackLocation>::Create();
}   // namespace f4m_14110b260

// @f4 0x14110b2c0
// CombatPathUtilities::CreateGenericPath<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard,CombatPathDestinationLocation>   combatpathutilities.inl:19
namespace f4m_14110b2d0 {
// A reference-counted object (count at +8).  src: reasoned name
struct RefCounted {
    virtual void DeleteThis(uint32_t flags);
    volatile long refCount;
};

// A counted pointer that starts empty.  src: reasoned name
struct RefPtr {
    RefCounted* object;
    RefPtr() : object(0) {}
    ~RefPtr()
    {
        RefCounted* o = object;
        if (o && _InterlockedDecrement(&o->refCount) == 0)
            o->DeleteThis(1);
    }
};

// Three words passed by value.  src: reasoned name
struct Triple {
    void* a;
    void* b;
    void* c;
};

struct Request_14110b2d0;
void CombatPathingGoalPolicyFindAttackLocation_ctor(Request_14110b2d0* request) throw();
void CombatPathingGoalPolicyFindAttackLocation_dtor(Request_14110b2d0* request) throw();

// A request object built around the caller's triple.  src: reasoned name
struct Request_14110b2d0 {
    char unknown00[0x98];
    Triple triple;

    Request_14110b2d0(const Triple& t) { CombatPathingGoalPolicyFindAttackLocation_ctor(this); triple.a = t.a; triple.b = t.b; triple.c = t.c; }
    ~Request_14110b2d0() { CombatPathingGoalPolicyFindAttackLocation_dtor(this); }
};

// The result pointer and the request it is filled from.  src: reasoned name
struct PendingCall_14110b2d0 {
    RefPtr result;
    Request_14110b2d0 request;
    PendingCall_14110b2d0(const Triple& t) : request(t) {}
};

// src: reasoned name
struct Owner_14110b2d0;
void* CombatPathUtilities_CreateCombatPath(Owner_14110b2d0* owner, RefPtr* out, void* arg, void* extra) throw();

// src: reasoned name
struct Owner_14110b2d0 {
    void* CombatPathUtilities_CreateGenericPath(void* unused, const Triple* triple, void* arg, void* extra);
};

// Runs the request with a fresh result pointer.
void* Owner_14110b2d0::CombatPathUtilities_CreateGenericPath(void* unused, const Triple* triple, void* arg, void* extra)
{
    PendingCall_14110b2d0 call(*triple);
    return CombatPathUtilities_CreateCombatPath(this, &call.result, arg, extra);
}
}   // namespace f4m_14110b2d0

// @f4 0x14110b370
// CombatBehaviorTree::CreateObject<CombatBehaviorFindAllyAttackLocation>   combatbehaviortree.inl:100
namespace f4m_14110b380 {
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

class CombatBehaviorFindAllyAttackLocation;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorFindAllyAttackLocation>::Create();
}   // namespace f4m_14110b380

// @f4 0x14110b3e0
// CombatBehaviorTree::CreateObject<CombatBehaviorFindAttackLocation>   combatbehaviortree.inl:100
namespace f4m_14110b3f0 {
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

class CombatBehaviorFindAttackLocation;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorFindAttackLocation>::Create();
}   // namespace f4m_14110b3f0

// @f4 0x14110b450
// CombatBehaviorTree::CreateObject<CombatBehaviorFindHoldPositionAttackLocation>   combatbehaviortree.inl:100
namespace f4m_14110b460 {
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

class CombatBehaviorFindHoldPositionAttackLocation;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorFindHoldPositionAttackLocation>::Create();
}   // namespace f4m_14110b460

// @f4 0x14110b4c0
// CombatBehaviorTree::CreateObject<CombatBehaviorFindLateralAttackLocation>   combatbehaviortree.inl:100
namespace f4m_14110b4d0 {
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

class CombatBehaviorFindLateralAttackLocation;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorFindLateralAttackLocation>::Create();
}   // namespace f4m_14110b4d0

// @f4 0x14110b530
// CombatBehaviorTree::CreateObject<CombatBehaviorSetBlackboardData,CombatBlackboardKey<AITimeStamp> *,CombatBehaviorExpression<CombatBehaviorFunc<float (__cdecl*)(void)> > >   combatbehaviortree.inl:119
namespace f4m_14110b540 {
struct ConstructedObject;

extern const void* const DAT_142d6b5e8[];

extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct Object_14110b540
{
    const void* const* vtable; 
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;               
    void* unk30;               
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void* MemoryManager_Allocate(uint64_t*,size_t,uint32_t,bool);
void CombatBehaviorTreeNode_ctor(ConstructedObject*);

Object_14110b540* CombatBehaviorTree_CreateObject(void** keyA, void** keyB)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    Object_14110b540* node = (Object_14110b540*)MemoryManager_Allocate(&DAT_1438cc980, 0x38, 0, 0);
    if (node)
    {
        CombatBehaviorTreeNode_ctor((ConstructedObject*)node);
        node->vtable = DAT_142d6b5e8;
        node->unk28 = *keyA;
        node->unk30 = *keyB;

        return node;
    }

    return 0;
}
}   // namespace f4m_14110b540

// @f4 0x14110b5d0
// CombatBehaviorStack::Deallocate<CombatBehaviorContextFindAttackLocation>   combatbehaviorstack.inl:138
namespace f4m_14110b5e0 {
extern "C" void* BSTSingletonImplicit_QInstance();

// The singleton's registered static members. // src: PDB 1.10.155
struct BlackboardMemberArray
{
    void** members;
    char pad[8];
    uint32_t count;
    char pad2[4];
    uint32_t memberSize;
};

// A registered static blackboard member. // src: PDB 1.10.155
struct StaticBlackboardMember
{
    void** vtable;
    char pad[8];
    uint32_t offset;
};

// CombatBehaviorStack  // src: PDB 1.10.155
struct CombatBehaviorStack
{
    unsigned char* buffer;
    uint32_t bufferSize;
    uint32_t size;
};

// CombatBehaviorStack::Deallocate<CombatBehaviorContextFindAttackLocation>  // src: PDB 1.10.155
void CombatBehaviorStack_Deallocate(CombatBehaviorStack* stack)
{
    uint32_t step = (((BlackboardMemberArray*)BSTSingletonImplicit_QInstance())->memberSize + 3) & 0xFFFFFFFC;
    step += 4;
    unsigned char* base = &stack->buffer[stack->size - step];

    BlackboardMemberArray* members = (BlackboardMemberArray*)BSTSingletonImplicit_QInstance();
    uint32_t count = members->count;
    if (count != 0)
    {
        for (uint32_t i = 0; i < members->count; ++i)
        {
            StaticBlackboardMember* member = (StaticBlackboardMember*)members->members[i];
            ((void(__fastcall**)(void*, unsigned char*))member->vtable)[4](member, &base[member->offset]);
        }
    }

    stack->size -= (step + 3) & 0xFFFFFFFC;
}
}   // namespace f4m_14110b5e0

// @f4 0x14110b660
// CombatBehaviorStack::Deallocate<CombatBehaviorFindAllyAttackLocation>   combatbehaviorstack.inl:138
namespace f4m_14110b670 {
// src: modding community (NiRefObject: the reference count at +8; DeleteThis is vtable slot 1)
class PopStackObject {
public:
    virtual ~PopStackObject();
    virtual void DeleteThis();

    volatile long refCount;  // 08
};

// src: reasoned layout from this function: a 16-byte stack element, a reference-counted pointer first
struct PopStackElement16 {
    PopStackObject* object;  // 00
    uint8_t unk08[8];

    ~PopStackElement16() throw()
    {
        PopStackObject* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0) {
            released->DeleteThis();
        }
    }
};

// src: reasoned layout from this function: a byte stack (data, capacity, used size)
struct PopStack16 {
    uint8_t* data;       // 00
    uint32_t capacity;   // 08
    uint32_t size;       // 0C
};

// src: the function's name is not known. Pops the stack's last 16-byte element: releases its pointer and shrinks the
// size.
void CombatBehaviorStack_Deallocate_2(PopStack16* stack)
{
    reinterpret_cast<PopStackElement16*>(stack->data + static_cast<uint32_t>(stack->size - static_cast<uint32_t>(sizeof(PopStackElement16))))->~PopStackElement16();
    stack->size -= sizeof(PopStackElement16);
}
}   // namespace f4m_14110b670

// @f4 0x14110b690
// CombatBehaviorStack::Deallocate<CombatBehaviorFindAttackLocation>   combatbehaviorstack.inl:138
namespace f4m_14110b6a0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x4];
    int mc; // +0xc
};

struct Object2
{
    Object4* m0; // +0x0
    Object3* m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};



void CombatBehaviorStack_Deallocate_3(Object* apArg1)
{
    Object2* sub = (Object2*)((uint8_t*)apArg1->m0 + ((unsigned __int64)(unsigned int)(apArg1->mc - 0x18)));
    if (sub->m8 != 0)
    {
        Object3* value2 = sub->m8;
        long count0 = _InterlockedDecrement((long*)&sub->m8->m8);
        if (count0 == 0)
        {
            value2->vf1();
        }
    }
    if (sub->m0 != 0)
    {
        Object4* value3 = sub->m0;
        if (_InterlockedDecrement((long*)&sub->m0->m8) == 0)
        {
            value3->vf1();
        }
    }
    apArg1->mc += -0x18;
}
}   // namespace f4m_14110b6a0

// @f4 0x14110b6f0
// CombatBehaviorStack::Deallocate<CombatBehaviorFindHoldPositionAttackLocation>   combatbehaviorstack.inl:138
namespace f4m_14110b700 {
// src: modding community (NiRefObject: the reference count at +8; DeleteThis is vtable slot 1)
class PopStackObject {
public:
    virtual ~PopStackObject();
    virtual void DeleteThis();

    volatile long refCount;  // 08
};

// src: reasoned layout from this function: a 16-byte stack element, a reference-counted pointer first
struct PopStackElement16 {
    PopStackObject* object;  // 00
    uint8_t unk08[8];

    ~PopStackElement16() throw()
    {
        PopStackObject* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0) {
            released->DeleteThis();
        }
    }
};

// src: reasoned layout from this function: a byte stack (data, capacity, used size)
struct PopStack16 {
    uint8_t* data;       // 00
    uint32_t capacity;   // 08
    uint32_t size;       // 0C
};

// src: the function's name is not known. Pops the stack's last 16-byte element: releases its pointer and shrinks the
// size.
void CombatBehaviorStack_Deallocate_4(PopStack16* stack)
{
    reinterpret_cast<PopStackElement16*>(stack->data + static_cast<uint32_t>(stack->size - static_cast<uint32_t>(sizeof(PopStackElement16))))->~PopStackElement16();
    stack->size -= sizeof(PopStackElement16);
}
}   // namespace f4m_14110b700

// @f4 0x14110b720
// CombatBehaviorStack::Deallocate<CombatBehaviorFindLateralAttackLocation>   combatbehaviorstack.inl:138
namespace f4m_14110b730 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x4];
    int mc; // +0xc
};

struct Object2
{
    Object4* m0; // +0x0
    Object3* m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};



void CombatBehaviorStack_Deallocate_5(Object* apArg1)
{
    Object2* sub = (Object2*)((uint8_t*)apArg1->m0 + ((unsigned __int64)(unsigned int)(apArg1->mc - 0x18)));
    if (sub->m8 != 0)
    {
        Object3* value2 = sub->m8;
        long count0 = _InterlockedDecrement((long*)&sub->m8->m8);
        if (count0 == 0)
        {
            value2->vf1();
        }
    }
    if (sub->m0 != 0)
    {
        Object4* value3 = sub->m0;
        if (_InterlockedDecrement((long*)&sub->m0->m8) == 0)
        {
            value3->vf1();
        }
    }
    apArg1->mc += -0x18;
}
}   // namespace f4m_14110b730

// @f4 0x14110b790
// Find<BSFastNavmeshEdgeHandle,<lambda_7c22b5eaafc07a5e2860e1de0c0342bc>,BSTArrayHeapAllocator,unsigned short>   bstarrayalg.h:197
namespace f4m_14110b7a0 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindWordKeyAt8Stride18FromIndex_14110b7a0(const BSTArrayHeapAllocator* entries, const uint16_t* key, uint32_t start) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = start; i < base->size && result == UINT32_MAX; ++i) {
        const uint16_t* data = static_cast<const uint16_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 12 + 4] == *key) {
            result = i;
        }
    }
    return result;
}
}   // namespace f4m_14110b7a0

// @f4 0x14110b7e0
// Find<BSFastNavmeshEdgeHandle,<lambda_99c3a04713b553718df02ce5238d97ea>,BSTArrayHeapAllocator,unsigned short>   bstarrayalg.h:197
namespace f4m_14110b7f0 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindWordKeyAt8Stride18FromIndex_14110b7f0(const BSTArrayHeapAllocator* entries, const uint16_t* key, uint32_t start) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = start; i < base->size && result == UINT32_MAX; ++i) {
        const uint16_t* data = static_cast<const uint16_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 12 + 4] == *key) {
            result = i;
        }
    }
    return result;
}
}   // namespace f4m_14110b7f0

// @f4 0x14110b840
// BSTArray<CombatMathUtilities::GenericShape,BSTSmallArrayHeapAllocator<320> >::ForEach<<lambda_03c43929d188259af55dcdd4874c2ea2> >   bstarray.h:712
namespace f4m_14110b850 {
namespace BSContainer {
// What a for-each functor tells the loop.  src: modding community (Buffout 4 PDB)
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

namespace CombatMathUtilities {

// A shape the combat code tests against: a type and flags, then the shape data.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned (0xA0 bytes, type at +2, flags at +3)
struct GenericShape {
    uint8_t pad00[2];
    uint8_t type;
    uint8_t inverted : 1;  // src: reasoned (the test passes when the result differs from this bit)
    uint8_t flagBits : 6;
    uint8_t disabled : 1;  // src: reasoned (skipped shapes have the top bit set)
    uint8_t pad04[0x9C];
};

// Tests one shape against another (one function for each pair of shape types).  src: reasoned
typedef bool (*ShapeTestFunction)(const GenericShape& a, const GenericShape& b);

}

// The shape test functions, indexed by the two shape types.  src: reasoned (a table of tables)
extern CombatMathUtilities::ShapeTestFunction** CombatMathUtilities_pCheckIntersectionFunctionArray;

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? static_cast<void*>(localData) : heapData; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

template <class T, class Allocator>
class BSTArray;

// _lambda_03c43929d188259af55dcdd4874c2ea2_: stops at the first tested shape whose test result equals its inverted bit (its type has no name in C++).
struct ShapeTest03c43929d188259af55dcdd4874c2ea2 {
    const CombatMathUtilities::GenericShape& other;

    BSContainer::ForEachResult operator()(const CombatMathUtilities::GenericShape& shape) const
    {
        if (shape.disabled) {
            return BSContainer::kContinue;
        }
        bool hit = CombatMathUtilities_pCheckIntersectionFunctionArray[shape.type][other.type](shape, other);
        if (hit != shape.inverted) {
            return BSContainer::kContinue;
        }
        return BSContainer::kStop;
    }
};

// BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>
template <>
class BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> > : public BSTSmallArrayHeapAllocator<320> {
public:
    typedef CombatMathUtilities::GenericShape* iterator;

    iterator begin() { return size == 0 ? 0 : static_cast<iterator>(GetData()); }
    iterator end() { return size == 0 ? 0 : static_cast<iterator>(GetData()) + size; }

    // BSTArray<GenericShape, BSTSmallArrayHeapAllocator<320>>::ForEach<_lambda_03c43929d188259af55dcdd4874c2ea2_>
    // src: modding community (Buffout 4 PDB)
    template <class Functor>
    BSContainer::ForEachResult BSTArray_ForEach(Functor& functor);

    uint32_t size;
};

// Calls functor on each shape until it asks to stop.
template <>
BSContainer::ForEachResult BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> >::BSTArray_ForEach<ShapeTest03c43929d188259af55dcdd4874c2ea2>(ShapeTest03c43929d188259af55dcdd4874c2ea2& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    iterator it = begin();
    iterator last = end();
    for (; it != last; ++it) {
        result = functor(*it);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_14110b850

// @f4 0x14110b910
// BSTArray<CombatMathUtilities::GenericShape,BSTSmallArrayHeapAllocator<320> >::ForEach<<lambda_4cd50639fe2301a6d7d8390cc2904e8b> >   bstarray.h:712
namespace f4m_14110b920 {
namespace BSContainer {
// What a for-each functor tells the loop.  src: modding community (Buffout 4 PDB)
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

namespace CombatMathUtilities {

// A shape the combat code tests against: a type and flags, then the shape data.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned (0xA0 bytes, type at +2, flags at +3)
struct GenericShape {
    uint8_t pad00[2];
    uint8_t type;
    uint8_t inverted : 1;  // src: reasoned (the test passes when the result differs from this bit)
    uint8_t flagBits : 6;
    uint8_t disabled : 1;  // src: reasoned (skipped shapes have the top bit set)
    uint8_t pad04[0x9C];
};

// Tests one shape against another (one function for each pair of shape types).  src: reasoned
typedef bool (*ShapeTestFunction)(const GenericShape& a, const GenericShape& b);

}

// The shape test functions, indexed by the two shape types.  src: reasoned (a table of tables)
extern CombatMathUtilities::ShapeTestFunction** CombatMathUtilities_pCheckIntersectionFunctionArray;

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? static_cast<void*>(localData) : heapData; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

template <class T, class Allocator>
class BSTArray;

// _lambda_4cd50639fe2301a6d7d8390cc2904e8b_: stops at the first flagged shape whose test result differs from its inverted bit (its type has no name in C++).
struct ShapeTest4cd50639fe2301a6d7d8390cc2904e8b {
    const CombatMathUtilities::GenericShape& other;

    BSContainer::ForEachResult operator()(const CombatMathUtilities::GenericShape& shape) const
    {
        if (!shape.disabled) {
            return BSContainer::kContinue;
        }
        bool hit = CombatMathUtilities_pCheckIntersectionFunctionArray[shape.type][other.type](shape, other);
        if (hit == shape.inverted) {
            return BSContainer::kContinue;
        }
        return BSContainer::kStop;
    }
};

// BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>
template <>
class BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> > : public BSTSmallArrayHeapAllocator<320> {
public:
    typedef CombatMathUtilities::GenericShape* iterator;

    iterator begin() { return size == 0 ? 0 : static_cast<iterator>(GetData()); }
    iterator end() { return size == 0 ? 0 : static_cast<iterator>(GetData()) + size; }

    // BSTArray<GenericShape, BSTSmallArrayHeapAllocator<320>>::ForEach<_lambda_4cd50639fe2301a6d7d8390cc2904e8b_>
    // src: modding community (Buffout 4 PDB)
    template <class Functor>
    BSContainer::ForEachResult BSTArray_ForEach_2(Functor& functor);

    uint32_t size;
};

// Calls functor on each shape until it asks to stop.
template <>
BSContainer::ForEachResult BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> >::BSTArray_ForEach_2<ShapeTest4cd50639fe2301a6d7d8390cc2904e8b>(ShapeTest4cd50639fe2301a6d7d8390cc2904e8b& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    iterator it = begin();
    iterator last = end();
    for (; it != last; ++it) {
        result = functor(*it);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_14110b920

// @f4 0x14110b9e0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,CombatNavmeshSearchNode,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:1505
namespace f4m_14110b9f0 {
extern "C" {
    void BSCRC32_GenerateCRC(void* outHash, uint32_t key, int seed);
    bool BSTScatterTableKernel_SetAt(void* tbl, void* entries, uint32_t hash, const uint32_t* keyPtr, const void* valPtr, void* outCreated);
    void BSTScatterTableBase_Rehash(void* tbl);
}

struct Val_14110b9f0 {
    uint8_t data[40];
};

struct Entry_14110b9f0 {
    uint32_t key;
    uint8_t pad_kv[4];
    Val_14110b9f0 val;
    Entry_14110b9f0* next;
};

struct Table_14110b9f0 {
    uint32_t pad00;
    uint32_t capacity;
    uint64_t pad08[3];
    Entry_14110b9f0* entries;

    void InsertOrGrow(const uint32_t& k, const Val_14110b9f0& v)
    {
        uint32_t h;
        bool created;
        BSCRC32_GenerateCRC(&h, k, 0);
        uint32_t hh = h;
        if (!BSTScatterTableKernel_SetAt(this, entries, hh, &k, &v, &created)) {
            do {
                BSTScatterTableBase_Rehash(this);
            } while (!BSTScatterTableKernel_SetAt(this, entries, hh, &k, &v, &created));
        }
    }
};

struct Outer_14110b9f0 {
    uint64_t pad0;
    Table_14110b9f0 tbl;
};

struct DstWrap_14110b9f0 {
    Outer_14110b9f0* inner;
};

struct SrcTable_14110b9f0 {
    uint32_t pad00;
    uint32_t capacity;
    uint64_t pad08[3];
    Entry_14110b9f0* entries;

    // Copies all occupied scatter-table entries into a destination wrapper table.
    // src: PC_PDB_2019 0x14110b9f0
    void ForEachImpl_14110b9f0(DstWrap_14110b9f0* dst);
};

void SrcTable_14110b9f0::ForEachImpl_14110b9f0(DstWrap_14110b9f0* dst)
{
    Entry_14110b9f0* cur = NULL;
    Entry_14110b9f0* end = NULL;
    if (entries) {
        cur = entries;
        end = entries + capacity;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    Entry_14110b9f0* end2 = entries ? entries + capacity : NULL;
    while (cur != end2) {
        dst->inner->tbl.InsertOrGrow(cur->key, cur->val);
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
}
}   // namespace f4m_14110b9f0

// @f4 0x14110bb70
// CombatPathBuilderUtilities::GetBuilderType<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard> const >   combatpathbuilder.inl:82
namespace f4m_14110bb80 {
extern void BSCRC32_GenerateCRC_2(uint32_t* hash, const char* string, int unk1, int unk2);
// "CombatPathBuilderStandard"
extern const char DAT_142d090b8[];
extern uint32_t DAT_145a59518;
extern uint32_t DAT_145a59514;
extern uint32_t DAT_145a59520;
extern uint32_t DAT_145a5951c;

// Path object flags at +0x144.  src: reasoned layout (bit tests)
struct CombatPath14110bb80 {
    uint8_t unk000[0x144];
    union {
        uint32_t flags;
        uint8_t lowFlags;
    };

    inline bool IsBuilt() const { return ((flags >> 1) & 1) != 0; }
    inline bool IsOpen() const { return (lowFlags & 1) != 0; }
};

__forceinline uint32_t GetStandardBuilderTypeId14110bb80()
{
    if (!(DAT_145a59518 & 1)) {
        DAT_145a59518 |= 1;
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, DAT_142d090b8, 0, 0);
        DAT_145a59514 = hash;
    }
    return DAT_145a59514;
}

__forceinline uint32_t GetOpenBuilderTypeId14110bb80()
{
    if (!(DAT_145a59520 & 1)) {
        DAT_145a59520 |= 1;
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, "CombatPathBuilderOpen", 0, 0);
        DAT_145a5951c = hash;
    }
    return DAT_145a5951c;
}

// src: reasoned name (name hash of the path builder type the path uses: standard when both flag bits are set, else open)
uint32_t CombatPath_GetPathBuilderTypeId_14110bb80(CombatPath14110bb80* path)
{
    bool built = path->IsBuilt();
    if (built && path->IsOpen())
        return GetStandardBuilderTypeId14110bb80();
    if (built && !path->IsOpen())
        return GetOpenBuilderTypeId14110bb80();
    return GetOpenBuilderTypeId14110bb80();
}
}   // namespace f4m_14110bb80

// @f4 0x14110bc20
// CombatPathBuilderUtilities::GetBuilderType<CombatPathingGoalPolicyFindAttackLocation>   combatpathbuilder.inl:78
namespace f4m_14110bc30 {
extern unsigned int DAT_145a59520;
extern unsigned int DAT_145a5951c;
void BSCRC32_GenerateCRC_2(unsigned int* crc, const char* text, int mode, unsigned int seed);

// src: string (CRC32 of "CombatPathBuilderOpen", cached in a function-local static)
unsigned int GetTypeCRC_CombatPathBuilderOpen_14110bc30()
{
    if (!(DAT_145a59520 & 1))
    {
        DAT_145a59520 |= 1;
        unsigned int crc;
        BSCRC32_GenerateCRC_2(&crc, "CombatPathBuilderOpen", 0, 0);
        DAT_145a5951c = crc;
    }
    return DAT_145a5951c;
}
}   // namespace f4m_14110bc30

// @f4 0x14110bc70
// CombatNavmeshSearch::GetGoalPolicy<CombatPathingGoalPolicyFindAttackLocation>   combatpathbuilder.h:325
namespace f4m_14110bc80 {
// Hashes a string into a 32-bit id (mode 0: case-sensitive).
void BSCRC32_GenerateCRC_2(uint32_t* hash, const char* text, int mode, uint32_t seed);

extern uint32_t DAT_145ad91a4;  // guard bit of the cached type id
extern uint32_t DAT_145ad91a0;  // cached type id

class TypeIdSink
{
public:
    virtual ~TypeIdSink();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void ReceiveTypeId(uint32_t id);
};

// Hands the type id of CombatPathingGoalPolicyFindAttackLocation (its name hashed once, then cached) to the sink.
void CombatNavmeshSearch_GetGoalPolicy(TypeIdSink* sink)
{
    uint32_t hash;
    if (!(DAT_145ad91a4 & 1))
    {
        DAT_145ad91a4 |= 1;
        hash = 0;
        BSCRC32_GenerateCRC_2(&hash, "CombatPathingGoalPolicyFindAttackLocation", 0, 0);
        DAT_145ad91a0 = hash;
    }
    sink->ReceiveTypeId(DAT_145ad91a0);
}
}   // namespace f4m_14110bc80

// @f4 0x14110bd90
// CombatBehaviorStack::GetObjectSize<CombatBehaviorContextFindAttackLocation>   combatbehaviorstack.h:97
namespace f4m_14110bda0 {
struct UnkStruct_141115550 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct_141115550* BSTSingletonImplicit_QInstance();

uint32_t CombatBehaviorStack_GetObjectSize()
{
    UnkStruct_141115550* ptr = BSTSingletonImplicit_QInstance();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    val += 4;
    return val;
}
}   // namespace f4m_14110bda0

// @f4 0x14110bdb0
// CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorContextFindAttackLocation>   combatbehaviorstack.h:50
namespace f4m_14110bdc0 {
struct UnkStruct_141115550 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct_141115550* BSTSingletonImplicit_QInstance();

uint32_t CombatBehaviorStackUtilities_GetObjectSize()
{
    UnkStruct_141115550* ptr = BSTSingletonImplicit_QInstance();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    val += 4;
    return val;
}
}   // namespace f4m_14110bdc0

// @f4 0x14110be70
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,CombatNavmeshSearchNode,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:962
namespace f4m_14110be80 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void BSTScatterTableBase_KillTable(uint8_t* self, void (*fn)(void*, void*), bool freeTable) {
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (table != nullptr) {
        uint32_t i = *reinterpret_cast<const uint32_t*>(self + 4);
        while (i != 0) {
            --i;
            if (*reinterpret_cast<void* const*>(table + 48) != nullptr) {
                fn(table, table + 8);
                *reinterpret_cast<void**>(table + 48) = nullptr;
            }
            table += 56;
        }
        if (freeTable) {
            HeapFree(*reinterpret_cast<void**>(self + 0x20));
            *reinterpret_cast<uint32_t*>(self + 4) = 0;
            *reinterpret_cast<void**>(self + 0x20) = nullptr;
        }
    } else {
        *reinterpret_cast<uint32_t*>(self + 4) = 0;
    }
    uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
    *reinterpret_cast<uint32_t*>(self + 8) = cap;
    *reinterpret_cast<uint32_t*>(self + 0xc) = cap;
}
}   // namespace f4m_14110be80

// @f4 0x14110bf30
// CombatBlackboard::Set<AITimeStamp,CombatBehaviorExpression<CombatBehaviorFunc<float (__cdecl*)(void)> > >   combatblackboard.h:101
namespace f4m_14110bf40 {
void CombatBlackboard_Set(void* a, void* b, float* value);

void FUN_0x14110bf40(void* a, void* b, float (**fn)(void*, void*))
{
    float value = (*fn)(a, b);
    CombatBlackboard_Set(a, b, &value);
}
}   // namespace f4m_14110bf40

// @f4 0x14110c150
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,CombatNavmeshSearchNode,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:1058
namespace f4m_14110c160 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash(object);
}
}   // namespace f4m_14110c160

// @f4 0x14110c1e0
// AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLoc   combatobject.h:106
namespace f4m_14110c1f0 {
extern char DAT_142d6abe8;
extern char DAT_142d6ac28;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t CombatPathT_GetClassType();
FactoryRegistry* BSTSingletonImplicit_QInstance_2();
void BSCRC32_GenerateCRC(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_2(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_2(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType();
    owner = object;
    key = id;
    object->vtable = &DAT_142d6abe8;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_2()->manager;
    BSCRC32_GenerateCRC(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_2(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_2(manager);
    }
    object->vtable = &DAT_142d6ac28;
    return object;
}
}   // namespace f4m_14110c1f0

// @f4 0x14110c2a0
// AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>    combatobject.h:106
namespace f4m_14110c2b0 {
extern char DAT_142d6ab68;
extern char DAT_142d6aba8;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t CombatPathT_GetClassType_2();
FactoryRegistry* BSTSingletonImplicit_QInstance_2();
void BSCRC32_GenerateCRC(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_2(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_2(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_2(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_2();
    owner = object;
    key = id;
    object->vtable = &DAT_142d6ab68;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_2()->manager;
    BSCRC32_GenerateCRC(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_2(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_2(manager);
    }
    object->vtable = &DAT_142d6aba8;
    return object;
}
}   // namespace f4m_14110c2b0

// @f4 0x14110c360
// AutoRegisterCombatObject<CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation> >::AutoRegis   combatobject.h:106
namespace f4m_14110c370 {
extern char DAT_142d6aae8;
extern char DAT_142d6ab28;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t CombatPathT_GetClassType_3();
FactoryRegistry* BSTSingletonImplicit_QInstance_2();
void BSCRC32_GenerateCRC(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_2(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_2(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_3(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_3();
    owner = object;
    key = id;
    object->vtable = &DAT_142d6aae8;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_2()->manager;
    BSCRC32_GenerateCRC(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_2(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_2(manager);
    }
    object->vtable = &DAT_142d6ab28;
    return object;
}
}   // namespace f4m_14110c370

// @f4 0x14110c420
// AutoRegisterCombatObject<CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation> >::AutoRegisterComb   combatobject.h:106
namespace f4m_14110c430 {
extern char DAT_142d6aa68;
extern char DAT_142d6aaa8;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t CombatPathT_GetClassType_4();
FactoryRegistry* BSTSingletonImplicit_QInstance_2();
void BSCRC32_GenerateCRC(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_2(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_2(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_4(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_4();
    owner = object;
    key = id;
    object->vtable = &DAT_142d6aa68;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_2()->manager;
    BSCRC32_GenerateCRC(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_2(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_2(manager);
    }
    object->vtable = &DAT_142d6aaa8;
    return object;
}
}   // namespace f4m_14110c430

// @f4 0x14110c4e0
// AutoRegisterCombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard,CombatPathDestinationLocation>::AutoRegisterCombatPathingRequestGeneric<CombatPathin   combatpathingrequestgeneric.h:98
namespace f4m_14110c4f0 {
// Constructor of AutoRegisterCombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,
// CombatPathingSearchPolicyStandard, CombatPathDestinationLocation>. // src: PDB 1.10.155
// Constructs the base subobjects with the request class type, then installs the adapter's
// vftables for the base interfaces. // src: PDB 1.10.155

extern unsigned int CombatPathingRequestGeneric_GetClassType(); // CombatPathingRequestGeneric<FindAttackLocation, Standard>::GetClassType // src: PDB 1.10.155
extern void AutoRegisterSmartPtrDerivedPathingType_ctor(void* apSmartPtrBase, unsigned int auiClassType);
extern void AutoRegisterPathBuilderFactory_ctor(void* apFactoryBase, unsigned int auiClassType);
extern void AutoRegisterCombatPathingRequestGenericPath_ctor(void* apRequestPath);

extern const void* DAT_142d6acc8[]; // vftable{for AutoRegisterSmartPtrDerivedPathingType}
extern const void* DAT_142d6ace8[]; // vftable{for AutoRegisterPathBuilderFactory}
extern const void* DAT_142d6ad00[]; // vftable for AutoRegisterCombatObject<CombatPathT<CombatPath, ...>>
extern const void* DAT_142d6ad20[]; // vftable for AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, ...>>
extern const void* DAT_142d6ad40[]; // vftable for AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, ...>>
extern const void* DAT_142d6ad60[]; // vftable for AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, ...>>

// Layout of the registration object: one vftable slot per base interface, // src: PDB 1.10.155
// then the path subobject holding one creator vftable per combat path type.
struct AutoRegisterCombatPathingRequest {
    void* pvftableSmartPtr;          // +0x00  IBSTCreator<BSPathingRequest>
    void* pvftableFactory;           // +0x08  IPathBuilderFactoryBase
    void* pvftablePath;              // +0x10  creator for CombatPathT<CombatPath, ...>
    void* pvftableCoveredPath;       // +0x18  creator for CombatPathT<CombatCoveredPath, ...>
    void* pvftableSharedPath;        // +0x20  creator for CombatPathT<CombatSharedPathT<CombatPath>, ...>
    void* pvftableSharedCoveredPath; // +0x28  creator for CombatPathT<CombatSharedPathT<CombatCoveredPath>, ...>
};

AutoRegisterCombatPathingRequest* AutoRegisterCombatPathingRequestGeneric_ctor(AutoRegisterCombatPathingRequest* apThis) {
    unsigned int uiClassType = CombatPathingRequestGeneric_GetClassType();
    AutoRegisterSmartPtrDerivedPathingType_ctor(apThis, uiClassType);
    AutoRegisterPathBuilderFactory_ctor(&apThis->pvftableFactory, CombatPathingRequestGeneric_GetClassType());
    AutoRegisterCombatPathingRequestGenericPath_ctor(&apThis->pvftablePath);

    apThis->pvftableSmartPtr = (void*)DAT_142d6acc8;
    apThis->pvftableFactory = (void*)DAT_142d6ace8;
    apThis->pvftablePath = (void*)DAT_142d6ad00;
    apThis->pvftableCoveredPath = (void*)DAT_142d6ad20;
    apThis->pvftableSharedPath = (void*)DAT_142d6ad40;
    apThis->pvftableSharedCoveredPath = (void*)DAT_142d6ad60;
    return apThis;
}
}   // namespace f4m_14110c4f0

// @f4 0x14110c570
// AutoRegisterCombatPathingRequestGenericPath<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard,CombatPathDestinationLocation>::AutoRegisterCombatPathingRequestGenericPath<Comb
namespace f4m_14110c580 {
extern void AutoRegisterCombatObject_ctor_4(void* p);
extern void AutoRegisterCombatObject_ctor_3(void* p);
extern void AutoRegisterCombatObject_ctor_2(void* p);
extern void AutoRegisterCombatObject_ctor(void* p);
extern const void* const DAT_142d6ac48[];
extern const void* const DAT_142d6ac68[];
extern const void* const DAT_142d6ac88[];
extern const void* const DAT_142d6aca8[];

struct AutoRegisterFindAttackLocationGenericPath {
    const void* const* vtable0;
    const void* const* vtable1;
    const void* const* vtable2;
    const void* const* vtable3;
};

// src: RTTI (vtable of AutoRegisterCombatPathingRequestGenericPath<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard, CombatPathDestinationLocation>; constructor)
AutoRegisterFindAttackLocationGenericPath* AutoRegisterFindAttackLocationGenericPath_Construct(AutoRegisterFindAttackLocationGenericPath* obj)
{
    AutoRegisterCombatObject_ctor_4(obj);
    AutoRegisterCombatObject_ctor_3(&obj->vtable1);
    AutoRegisterCombatObject_ctor_2(&obj->vtable2);
    AutoRegisterCombatObject_ctor(&obj->vtable3);
    obj->vtable0 = DAT_142d6ac48;
    obj->vtable1 = DAT_142d6ac68;
    obj->vtable2 = DAT_142d6ac88;
    obj->vtable3 = DAT_142d6aca8;
    return obj;
}
}   // namespace f4m_14110c580

// @f4 0x14110c5f0
// AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation   bstcreatefactory.h:124
namespace f4m_14110c600 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationLocation;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyFindAttackLocation;
class CombatPathingSearchPolicyStandard;
template <class T0>
class CombatSharedPathT;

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
    bool BSTScatterTableBase_SetAtImpl_2(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_2();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_2()->creators.BSTScatterTableBase_SetAtImpl_2(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_14110c600

// @f4 0x14110c640
// AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>,BSTCr   bstcreatefactory.h:124
namespace f4m_14110c650 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationLocation;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyFindAttackLocation;
class CombatPathingSearchPolicyStandard;
template <class T0>
class CombatSharedPathT;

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
    bool BSTScatterTableBase_SetAtImpl_2(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_2();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_2()->creators.BSTScatterTableBase_SetAtImpl_2(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_14110c650

// @f4 0x14110c690
// AutoRegisterCreator<CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>,BSTCreateFactoryM   bstcreatefactory.h:124
namespace f4m_14110c6a0 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationLocation;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyFindAttackLocation;
class CombatPathingSearchPolicyStandard;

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
    bool BSTScatterTableBase_SetAtImpl_2(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_2();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_2()->creators.BSTScatterTableBase_SetAtImpl_2(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_14110c6a0

// @f4 0x14110c6e0
// AutoRegisterCreator<CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>,BSTCreateFactoryManager<   bstcreatefactory.h:124
namespace f4m_14110c6f0 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationLocation;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyFindAttackLocation;
class CombatPathingSearchPolicyStandard;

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
    bool BSTScatterTableBase_SetAtImpl_2(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_2();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_2()->creators.BSTScatterTableBase_SetAtImpl_2(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_14110c6f0

// @f4 0x14110c730
// AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::AutoRegisterCr   bstcreatefactory.h:124
namespace f4m_14110c740 {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class CombatPathingGoalPolicyFindAttackLocation;
template <class T0, class T1>
class CombatPathingRequestGeneric;
class CombatPathingSearchPolicyStandard;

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
    bool BSTScatterTableBase_SetAtImpl_3(uint32_t& key, IBSTCreator<BSPathingRequest>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_3();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, BSPathingRequest > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<BSPathingRequest>* creator = this;
        BSTSingletonImplicit_QInstance_3()->creators.BSTScatterTableBase_SetAtImpl_3(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >(key)
{
}
}   // namespace f4m_14110c740

// @f4 0x14110c780
// AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathD   bstfactory.h:205
namespace f4m_14110c790 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationLocation;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyFindAttackLocation;
class CombatPathingSearchPolicyStandard;
template <class T0>
class CombatSharedPathT;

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
    bool BSTScatterTableBase_SetAtImpl_2(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_2();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_2()->creators.BSTScatterTableBase_SetAtImpl_2(key, creator);
}
}   // namespace f4m_14110c790

// @f4 0x14110c7d0
// AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinat   bstfactory.h:205
namespace f4m_14110c7e0 {
// vftable (src: RTTI): the AutoRegisterFactory.
extern const void* const DAT_142d6ab68[];

struct Key14110c7e0 {
    const void* data;
};

struct FactoryManager14110c7e0 {
    void* vftable;       // 00
    char factories[1];   // 08 (map key -> creator)
};
// The factory manager singleton.
FactoryManager14110c7e0* BSTSingletonImplicit_QInstance_2();
// Register a creator under a key.
void BSTScatterTableBase_SetAtImpl_2(void* factories, const Key14110c7e0& key, void* const& creator);

// Stand-in for the AutoRegisterFactory.
struct AutoRegisterFactory14110c7e0 {
    const void* const* vftable;

    AutoRegisterFactory14110c7e0* AutoRegisterFactory_ctor(const Key14110c7e0& key);
};

// src: RTTI - AutoRegisterFactory constructor: register this factory under `key`.
AutoRegisterFactory14110c7e0* AutoRegisterFactory14110c7e0::AutoRegisterFactory_ctor(const Key14110c7e0& key)
{
    vftable = DAT_142d6ab68;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_2(BSTSingletonImplicit_QInstance_2()->factories, key, self);
    return this;
}
}   // namespace f4m_14110c7e0

// @f4 0x14110c820
// AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>   bstfactory.h:205
namespace f4m_14110c830 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationLocation;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyFindAttackLocation;
class CombatPathingSearchPolicyStandard;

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
    bool BSTScatterTableBase_SetAtImpl_2(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_2();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_2()->creators.BSTScatterTableBase_SetAtImpl_2(key, creator);
}
}   // namespace f4m_14110c830

// @f4 0x14110c870
// AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>,Combat   bstfactory.h:205
namespace f4m_14110c880 {
struct CombatPathCreator
{
    const void* dispatch;
};

struct FactoryMap;
struct FactoryManager
{
    const void* dispatch;

    FactoryMap* GetFactories()
    {
        return reinterpret_cast<FactoryMap*>(this + 1);
    }
};

extern const void* const DAT_142d6aa68[];
FactoryManager* BSTSingletonImplicit_QInstance_2();
void BSTScatterTableBase_SetAtImpl_2(FactoryMap* factories, const uint32_t& key, CombatPathCreator* const& creator);

CombatPathCreator* AutoRegisterFactory_ctor_2(CombatPathCreator* creator, const uint32_t& key)
{
    creator->dispatch = DAT_142d6aa68;
    CombatPathCreator* registered = creator;
    BSTScatterTableBase_SetAtImpl_2(BSTSingletonImplicit_QInstance_2()->GetFactories(), key, registered);
    return creator;
}
}   // namespace f4m_14110c880

// @f4 0x14110c8c0
// AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,BSPathingRequest>,BSTSmartPointerPathingFactoryManager<BS   bstfactory.h:205
namespace f4m_14110c8d0 {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class CombatPathingGoalPolicyFindAttackLocation;
template <class T0, class T1>
class CombatPathingRequestGeneric;
class CombatPathingSearchPolicyStandard;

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
    bool BSTScatterTableBase_SetAtImpl_3(uint32_t& key, IBSTCreator<BSPathingRequest>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_3();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingRequest>* creator = this;
    BSTSingletonImplicit_QInstance_3()->creators.BSTScatterTableBase_SetAtImpl_3(key, creator);
}
}   // namespace f4m_14110c8d0

// @f4 0x14110c910
// AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathingRequestBuilder>::AutoRegisterPathBuilderFactory<Com   bspathfind.h:553
namespace f4m_14110c920 {
class CombatPathingGoalPolicyFindAttackLocation;
class CombatPathingSearchPolicyStandard;
template <class T0, class T1>
class CombatPathingRequestGeneric;
class CombatPathingRequestBuilder;

char* BSTSingletonImplicit_QInstance_4();
void BSCRC32_GenerateCRC(unsigned int* hash, unsigned int key, unsigned int seed);
bool BSTScatterTableKernel_SetAt_3(char* registry, void* entries, unsigned int hash, unsigned int* key, void** factory, bool* inserted);
void BSTScatterTableBase_Rehash_3(char* registry);

// src: RTTI (AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathingRequestBuilder>)
template <class Request, class Builder>
class AutoRegisterPathBuilderFactory
{
public:
    AutoRegisterPathBuilderFactory(unsigned int typeId);
    virtual ~AutoRegisterPathBuilderFactory();
    virtual void* CreateBuilder();
};

// Registers the factory under its type id, growing the registry until the
// insert succeeds.
template <class Request, class Builder>
AutoRegisterPathBuilderFactory<Request, Builder>::AutoRegisterPathBuilderFactory(unsigned int typeId)
{
    const unsigned int key = typeId;
    void* factory = this;
    char* registry = BSTSingletonImplicit_QInstance_4() + 8;
    unsigned int hashOut;
    BSCRC32_GenerateCRC(&hashOut, key, 0);
    const unsigned int hash = hashOut;
    bool inserted;
    while (!BSTScatterTableKernel_SetAt_3(registry, *(void**)(registry + 0x618), hash, &typeId, &factory, &inserted))
    {
        BSTScatterTableBase_Rehash_3(registry);
    }
}

template AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathingRequestBuilder>::AutoRegisterPathBuilderFactory(unsigned int);
}   // namespace f4m_14110c920

// @f4 0x14110c9d0
// AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,BSPathingRequest,64>::AutoRegisterSmartPtrDerivedPathing   bstpathingfactory.h:127
namespace f4m_14110c9e0 {
extern const uint8_t DAT_142d6a9d0;
extern const uint8_t DAT_142d6aa10;

struct Factory {
    const void* vtable;
};

struct FactoryManager {
    uint8_t field_0[0x618];
    void* registry;
};

struct FactoryInstance {
    uint64_t field_0;
    FactoryManager manager;
};

FactoryInstance* BSTSingletonImplicit_QInstance_3();
void BSCRC32_GenerateCRC(uint32_t* result, uint32_t id, int flags);
bool BSTScatterTableKernel_SetAt_4(FactoryManager* manager, void* registry, uint32_t hash, uint32_t* key,
                   Factory** owner, bool* inserted);
void BSTScatterTableBase_Rehash_4(FactoryManager* manager);

// Registers the factory with the factory manager, retrying until the registration is accepted.
Factory* AutoRegisterSmartPtrDerivedPathingType_ctor(Factory* factory, uint32_t id)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = id;
    factory->vtable = &DAT_142d6a9d0;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_3()->manager;
    BSCRC32_GenerateCRC(&hash, key, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_4(manager, manager->registry, bucket, &id, &owner, &inserted)) {
        BSTScatterTableBase_Rehash_4(manager);
    }
    factory->vtable = &DAT_142d6aa10;
    return factory;
}
}   // namespace f4m_14110c9e0

// @f4 0x14110ca90
// BSScrapArray<BSTTuple<BGSWorldLocation,float> >::BSScrapArray<BSTTuple<BGSWorldLocation,float> >   bsscraparray.inl:23
namespace f4m_14110caa0 {
struct InitializedOwner14110caa0 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void BSTArrayBase_ctor(void* child);

InitializedOwner14110caa0* BSScrapArray_ctor(InitializedOwner14110caa0* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace f4m_14110caa0

// @f4 0x14110cac0
// BSTArray<BSTTuple<BGSWorldLocation,float>,BSScrapArrayAllocator>::BSTArray<BSTTuple<BGSWorldLocation,float>,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_14110cad0 {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* BSTArrayBase_ctor(BSTArrayBase* base);

PointerListB* BSTArray_ctor(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_14110cad0

// @f4 0x14110caf0
// BSTDefaultScatterTable<unsigned int,CombatNavmeshSearchNode>::BSTDefaultScatterTable<unsigned int,CombatNavmeshSearchNode>   bstscattertable.h:1679
namespace f4m_14110cb00 {
void BSTScatterTableBase_ctor(void* apThis);

void* BSTDefaultScatterTable_ctor(void* apThis)
{
	BSTScatterTableBase_ctor(apThis);
	return apThis;
}
}   // namespace f4m_14110cb00

// @f4 0x14110cb80
// BSTHashMap<unsigned int,CombatNavmeshSearchNode,BSTDefaultScatterTable>::BSTHashMap<unsigned int,CombatNavmeshSearchNode,BSTDefaultScatterTable>   bsthashmap.h:457
namespace f4m_14110cb90 {
struct Object {
    uint8_t unknown000[8];
    uint8_t unknown008;
};

struct SourceDetail {
    uint8_t unknown000[4];
    int32_t unknown004;
    int32_t unknown008;
};

struct Source {
    uint8_t unknown000[8];
    SourceDetail unknown008;
};

struct Context {
    Object* object;
};

void BSTScatterTableBase_ctor(void* detail, int32_t amount);
void BSTScatterTableBase_ForEachImpl(void* detail, Context* context);

Object* BSTHashMap_ctor(Object* object, Source* source)
{
    SourceDetail* detail = &source->unknown008;
    BSTScatterTableBase_ctor(&object->unknown008, detail->unknown004 - detail->unknown008);
    Context context;
    context.object = object;
    BSTScatterTableBase_ForEachImpl(detail, &context);
    return object;
}
}   // namespace f4m_14110cb90

// @f4 0x14110cbe0
// BSTHashMapBase<BSTHashMapTraits<unsigned int,CombatNavmeshSearchNode,BSTDefaultScatterTable<unsigned int,CombatNavmeshSearchNode> > >::BSTHashMapBase<BSTHashMapTraits<unsigned int,CombatNavmeshSearchN   bsthashmap.inl:16
namespace f4m_14110cbf0 {
struct Object {
    uint8_t unknown000[8];
    uint8_t unknown008;
};

struct SourceDetail {
    uint8_t unknown000[4];
    int32_t unknown004;
    int32_t unknown008;
};

struct Source {
    uint8_t unknown000[8];
    SourceDetail unknown008;
};

struct Context {
    Object* object;
};

void BSTScatterTableBase_ctor(void* detail, int32_t amount);
void BSTScatterTableBase_ForEachImpl(void* detail, Context* context);

Object* BSTHashMapBase_ctor(Object* object, Source* source)
{
    SourceDetail* detail = &source->unknown008;
    BSTScatterTableBase_ctor(&object->unknown008, detail->unknown004 - detail->unknown008);
    Context context;
    context.object = object;
    BSTScatterTableBase_ForEachImpl(detail, &context);
    return object;
}
}   // namespace f4m_14110cbf0

// @f4 0x14110cc40
// BSTScatterTable<unsigned int,CombatNavmeshSearchNode,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator,8>::BSTScatterTable<unsigned int,CombatNavmeshSearchN   bstscattertable.h:1593
namespace f4m_14110cc50 {
void BSTScatterTableBase_ctor(void* apThis);

void* BSTScatterTable_ctor(void* apThis)
{
	BSTScatterTableBase_ctor(apThis);
	return apThis;
}
}   // namespace f4m_14110cc50

// @f4 0x14110cc80
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,CombatNavmeshSearchNode,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:1012
namespace f4m_14110cc90 {
class BGSObjectInstance
{
public:
    void* pForm;
    void* pInstanceData;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;
    Value value;
    uint32_t uiPad14;
    BSTScatterTableEntry* pNext;
};

extern uint32_t DAT_1437d2868;
extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(char* apBuffer, uint32_t* apInitFence);
extern void* MemoryManager_Allocate(void* apManager, size_t auiSize, uint32_t auiAlignment, bool abAligned);

inline void* AllocateMemory(size_t auiSize)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_Allocate(DAT_1438cc980, auiSize, 0, false);
}

template <class Entry>
struct BSTScatterTableHeapAllocator
{
    uint8_t ucPad;

    Entry* Allocate(uint32_t auiSize)
    {
        return static_cast<Entry*>(AllocateMemory(static_cast<size_t>(auiSize) * sizeof(Entry)));
    }
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, uint32_t MinSize>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value mapped_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef Allocator allocator_type;
};

template <class Traits>
class BSTScatterTableKernel
{
public:
    typedef typename Traits::entry_type entry_type;

    static uint32_t NextPowerOfTwo(uint32_t auiSize)
    {
        if (auiSize)
        {
            uint32_t uiPower = 1;
            uint32_t uiShift = 31;
            while (uiPower < auiSize && uiShift--)
            {
                uiPower <<= 1;
            }
            return uiPower;
        }
        return 0;
    }

    BSTScatterTableKernel(uint32_t auiSize)
    {
        uint32_t uiCap = NextPowerOfTwo(auiSize);
        uiSize = uiCap;
        uiFreeCount = uiCap;
        uiFreeOffset = uiCap;
        pSentinel = reinterpret_cast<entry_type*>(&DAT_1437d2868);
    }

    uint32_t uiPad00;
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiFreeOffset;
    entry_type* pSentinel;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    typedef typename Traits::entry_type entry_type;

protected:
    BSTScatterTableBase(uint32_t auiSize);

    entry_type* pTable;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* p;
};

struct CombatNavmeshSearchNode
{
    uint8_t data[0x28];
};

typedef BSTScatterTableTraits<
    unsigned int,
    CombatNavmeshSearchNode,
    BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned int>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatNavmeshSearchNode, BSTScatterTableDefaultKVStorage> >,
    8>
    CombatNavmeshTableTraits;

// src: PC_PDB_2019 0x14110cc90
template <>
BSTScatterTableBase<CombatNavmeshTableTraits>::BSTScatterTableBase(unsigned int auiSize)
    : BSTScatterTableKernel<CombatNavmeshTableTraits>(auiSize),
      pTable(auiSize ? Allocate(uiSize) : 0)
{
    if (auiSize && pTable)
    {
        uint32_t uiCount = uiSize;
        entry_type* pEntry = pTable;
        while (uiCount--)
        {
            pEntry->pNext = 0;
            ++pEntry;
        }
    }
}
}   // namespace f4m_14110cc90

// @f4 0x14110cf10
// CombatBehaviorContext<CombatBehaviorContextFindAttackLocation>::CombatBehaviorContext<CombatBehaviorContextFindAttackLocation>
namespace f4m_14110cf20 {
void CombatStaticBlackboard_ctor(void* apThis);

void* CombatBehaviorContext_ctor(void* apThis)
{
	CombatStaticBlackboard_ctor(apThis);
	return apThis;
}
}   // namespace f4m_14110cf20

// @f4 0x14110cf30
// CombatBehaviorStaticBlackboard<CombatBehaviorContextFindAttackLocation,CombatBehaviorContextBase>::CombatBehaviorStaticBlackboard<CombatBehaviorContextFindAttackLocation,CombatBehaviorContextBase>
namespace f4m_14110cf40 {
void CombatStaticBlackboard_ctor(void* apThis);

void* CombatBehaviorStaticBlackboard_ctor(void* apThis)
{
	CombatStaticBlackboard_ctor(apThis);
	return apThis;
}
}   // namespace f4m_14110cf40

// @f4 0x14110cf50
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextFindAttackLocation>::CombatBehaviorTreeCreateContextNode<CombatBehaviorContextFindAttackLocation>
namespace f4m_14110cf60 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void CombatBehaviorTreeNode_ctor(ConstructedObject* object);

extern const char DAT_142d6b228;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* CombatBehaviorTreeCreateContextNode_ctor(ConstructedObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &DAT_142d6b228;
    return object;
}
}   // namespace f4m_14110cf60

// @f4 0x14110cf80
// CombatBehaviorTreeNodeObject2<CombatBehaviorSetBlackboardData,CombatBlackboardKey<AITimeStamp> *,CombatBehaviorExpression<CombatBehaviorFunc<float (__cdecl*)(void)> > >::CombatBehaviorTreeNodeObject2<   combatbehaviortreenode.h:122
namespace f4m_14110cf90 {
extern "C" void CombatBehaviorTreeNode_ctor(void* self);
extern "C" void* DAT_142d6b5e8;

struct FUN_14110cf90_Struct
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

extern "C" FUN_14110cf90_Struct* CombatBehaviorTreeNodeObject2_ctor(FUN_14110cf90_Struct* self, uint64_t* a2, uint64_t* a3)
{
    CombatBehaviorTreeNode_ctor(self);
    self->vtable = &DAT_142d6b5e8;
    self->unk28 = *a2;
    self->unk30 = *a3;
    return self;
}
}   // namespace f4m_14110cf90

// @f4 0x14110cfd0
// CombatBehaviorTreeNodeObject<CombatBehaviorFindAllyAttackLocation>::CombatBehaviorTreeNodeObject<CombatBehaviorFindAllyAttackLocation>
namespace f4m_14110cfe0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d6b528[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObject_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObject_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = DAT_142d6b528;
    return this;
}
}   // namespace f4m_14110cfe0

// @f4 0x14110d000
// CombatBehaviorTreeNodeObject<CombatBehaviorFindAttackLocation>::CombatBehaviorTreeNodeObject<CombatBehaviorFindAttackLocation>
namespace f4m_14110d010 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d6b3a8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObject_ctor_2();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObject_ctor_2()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = DAT_142d6b3a8;
    return this;
}
}   // namespace f4m_14110d010

// @f4 0x14110d030
// CombatBehaviorTreeNodeObject<CombatBehaviorFindHoldPositionAttackLocation>::CombatBehaviorTreeNodeObject<CombatBehaviorFindHoldPositionAttackLocation>
namespace f4m_14110d040 {
struct DispatchObject14110d040 { const void* dispatch; };
extern const char DAT_142d6b468[];
void CombatBehaviorTreeNode_ctor(DispatchObject14110d040* self);

DispatchObject14110d040* CombatBehaviorTreeNodeObject_ctor_3(DispatchObject14110d040* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = DAT_142d6b468;
    return self;
}
}   // namespace f4m_14110d040

// @f4 0x14110d060
// CombatBehaviorTreeNodeObject<CombatBehaviorFindLateralAttackLocation>::CombatBehaviorTreeNodeObject<CombatBehaviorFindLateralAttackLocation>
namespace f4m_14110d070 {
struct DispatchObject14110d070 { const void* dispatch; };
extern const char DAT_142d6b2e8[];
void CombatBehaviorTreeNode_ctor(DispatchObject14110d070* self);

DispatchObject14110d070* CombatBehaviorTreeNodeObject_ctor_4(DispatchObject14110d070* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = DAT_142d6b2e8;
    return self;
}
}   // namespace f4m_14110d070

// @f4 0x14110d090
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindAllyAttackLocation>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindAllyAttackLocation>
namespace f4m_14110d0a0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d6b4c8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = DAT_142d6b4c8;
    return this;
}
}   // namespace f4m_14110d0a0

// @f4 0x14110d0c0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindAttackLocation>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindAttackLocation>
namespace f4m_14110d0d0 {
struct DispatchObject14110d0d0 { const void* dispatch; };
extern const char DAT_142d6b348[];
void CombatBehaviorTreeNode_ctor(DispatchObject14110d0d0* self);

DispatchObject14110d0d0* CombatBehaviorTreeNodeObjectBase_ctor_2(DispatchObject14110d0d0* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = DAT_142d6b348;
    return self;
}
}   // namespace f4m_14110d0d0

// @f4 0x14110d0f0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindHoldPositionAttackLocation>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindHoldPositionAttackLocation>
namespace f4m_14110d100 {
struct DispatchObject14110d100 { const void* dispatch; };
extern const char DAT_142d6b408[];
void CombatBehaviorTreeNode_ctor(DispatchObject14110d100* self);

DispatchObject14110d100* CombatBehaviorTreeNodeObjectBase_ctor_3(DispatchObject14110d100* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = DAT_142d6b408;
    return self;
}
}   // namespace f4m_14110d100

// @f4 0x14110d120
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindLateralAttackLocation>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindLateralAttackLocation>
namespace f4m_14110d130 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d6b288[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_ctor_4();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_ctor_4()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = DAT_142d6b288;
    return this;
}
}   // namespace f4m_14110d130

// @f4 0x14110d150
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorSetBlackboardData>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorSetBlackboardData>
namespace f4m_14110d160 {
struct DispatchObject14110d160 { const void* dispatch; };
extern const char DAT_142d6b588[];
void CombatBehaviorTreeNode_ctor(DispatchObject14110d160* self);

DispatchObject14110d160* CombatBehaviorTreeNodeObjectBase_ctor_5(DispatchObject14110d160* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = DAT_142d6b588;
    return self;
}
}   // namespace f4m_14110d160

// @f4 0x14110d3c0
// CombatNavmeshSearchTunnel<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>::CombatNavmeshSearchTunnel<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicySta   combattunnelpath.inl:96
namespace f4m_14110d3d0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d6b748[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatNavmeshSearchTunnel_ctor();
};
// Base class constructor.
void CombatNavmeshSearchT_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatNavmeshSearchTunnel_ctor()
{
    CombatNavmeshSearchT_ctor(this);
    vftable = DAT_142d6b748;
    return this;
}
}   // namespace f4m_14110d3d0

// @f4 0x14110d3f0
// CombatPathBuilderT<CombatPathBuilderOpen,CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>::CombatPathBuilderT<CombatPathBuilderOpen,CombatPathingGoalPolicyFindAttackLocatio   combatpathbuilder.h:175
namespace f4m_14110d400 {
struct DispatchObject14110d400 { const void* dispatch; };
extern const char DAT_142d6b648[];
void CombatPathBuilderOpen_ctor(DispatchObject14110d400* self);

DispatchObject14110d400* CombatPathBuilderT_ctor(DispatchObject14110d400* self)
{
    CombatPathBuilderOpen_ctor(self);
    self->dispatch = DAT_142d6b648;
    return self;
}
}   // namespace f4m_14110d400

// @f4 0x14110d450
// CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>::CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStand
namespace f4m_14110d460 {
struct SharedRef_140_14110d460 {
    void* ptr;
    uint32_t refCount;
};

struct ManagedBlock_110d460_14110d460 {
    void* unk00;
    void* unk08;
    uint8_t unk10[0x90 - 0x10];
    void* unk90;
    uint8_t unk98[0xa0 - 0x98];
    uint64_t field_a0;
    uint64_t field_a8;
    uint64_t field_b0;
};

void CombatPathingGoalPolicyFindAttackLocation_ctor(void* dst, void* src);

ManagedBlock_110d460_14110d460* CombatPathRequestGeneric_ctor(ManagedBlock_110d460_14110d460* dst, ManagedBlock_110d460_14110d460* src)
{
    dst->unk00 = src->unk00;
    if (src->unk00 != 0)
        _InterlockedIncrement((long*)((char*)src->unk00 + 8));
    CombatPathingGoalPolicyFindAttackLocation_ctor(&dst->unk08, &src->unk08);
    dst->field_a0 = src->field_a0;
    dst->field_a8 = src->field_a8;
    dst->field_b0 = src->field_b0;
    return dst;
}
}   // namespace f4m_14110d460

// @f4 0x14110d4c0
// CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>::CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStand   combatpath.h:476
namespace f4m_14110d4d0 {
struct Triple_14110d4d0
{
    uint64_t a;
    uint64_t b;
    uint64_t c;
};

struct Inner_14110d4d0;

struct Object_14110d4d0
{
    void* head;                 // 0x00
    char inner[0x98];           // 0x08
    uint64_t a;                 // 0xa0
    uint64_t b;                 // 0xa8
    uint64_t c;                 // 0xb0
};

void CombatPathingGoalPolicyFindAttackLocation_ctor(void* inner, void* arg) throw();

Object_14110d4d0* CombatPathRequestGeneric_ctor_2(Object_14110d4d0* self, void* arg, const Triple_14110d4d0* src)
{
    self->head = 0;
    CombatPathingGoalPolicyFindAttackLocation_ctor(self->inner, arg);
    self->a = src->a;
    self->b = src->b;
    self->c = src->c;
    return self;
}
}   // namespace f4m_14110d4d0

// @f4 0x14110d510
// CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>::CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStand   combatpath.h:475
namespace f4m_14110d520 {
struct Point3
{
    float x;
    float y;
    float z;

    void CopyFrom(const Point3& source)
    {
        x = source.x;
        y = source.y;
        z = source.z;
    }
};

struct QueryCompletion
{
    void* filter;
    void* callback;
    void* callbackContext;
    uint32_t flags;
    bool enabled;

    void Reset()
    {
        callback = 0;
        callbackContext = 0;
        flags = 0x10000;
        enabled = false;
    }
};

struct QueryContext
{
    void* owner;
    void* target;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    void* source;
    void* firstResult;
    void* lastResult;
    void* activeResult;
    void* resultStorage;
    Point3 origin;
    Point3 destination;
    uint32_t field70;
    uint32_t field74;
    uint32_t field78;
    Point3 offset;
    const void* defaults;
    uint64_t field90;
    QueryCompletion completion;
};

extern const char DAT_1437d2868[];
extern Point3 NiPoint3_ZERO;

QueryContext* CombatPathRequestGeneric_ctor_3(QueryContext* query)
{
    query->firstResult = 0;
    query->lastResult = 0;
    query->owner = 0;
    query->target = 0;
    query->source = 0;
    query->activeResult = 0;
    query->resultStorage = 0;

    query->origin.CopyFrom(NiPoint3_ZERO);
    query->destination.CopyFrom(NiPoint3_ZERO);

    query->defaults = DAT_1437d2868;
    query->offset.x = 0.0f;
    query->offset.y = 0.0f;
    query->offset.z = 0.0f;
    query->completion.filter = 0;
    query->completion.Reset();
    return query;
}
}   // namespace f4m_14110d520

// @f4 0x14110d5c0
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::CombatPathT<Comba   combatpath.h:256
namespace f4m_14110d5d0 {
void CombatPath_ctor(void* path, void* a, void* b) throw();
void CombatCoveredPath_ctor(void* path, void* a, void* b) throw();
void CombatSharedPathT_ctor(void* path, void* a, void* b) throw();
void CombatSharedPathT_ctor_2(void* path, void* a, void* b) throw();
void CombatPathRequestFlight_ctor(void* request) throw();
void CombatPathingGoalPolicySearch_ctor(void* data, const void* other) throw();
void CombatPathingGoalPolicyFindAttackLocation_ctor(void* data, const void* other) throw();
void CombatPathRequestGeneric_ctor_4(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_5(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_6(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_7(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_8(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_9(void* request, const void* other) throw();
void CombatPathingGoalPolicyFollow_ctor(void* data, const void* other) throw();
void BSTArray_ctor_2(void* data, const void* other) throw();
void BSTArray_ctor_3(void* destination, const void* other) throw();
void CombatPathDestinationRefs_ctor(void* destination, const void* other) throw();
void CombatPathDestinationFollowActor_ctor(void* destination, const void* other) throw();

// Position part of a combat path destination, copied member by member.  src: reasoned (layout from the copy)
struct CombatPathDestinationPoint {
    CombatPathDestinationPoint(const CombatPathDestinationPoint& other)
        : x(other.x), y(other.y), z(other.z), data(other.data), flags(other.flags) {}
    float x;
    float y;
    float z;
    void* data;
    uint32_t flags;
};

// src: RTTI (CombatPathDestination)
class CombatPathDestination : public CombatPathDestinationPoint {
public:
    virtual ~CombatPathDestination();
};

// Offset of a reference destination.  src: reasoned
struct CombatPathRefOffset {
    float x;
    float y;
};

// src: RTTI (CombatPathDestinationRef)
class CombatPathDestinationRef : public CombatPathDestination {
public:
    virtual ~CombatPathDestinationRef();
    uint32_t refHandle;
    CombatPathRefOffset offset;
};

// src: RTTI (CombatPathDestinationActor)
class CombatPathDestinationActor : public CombatPathDestinationRef {
public:
    virtual ~CombatPathDestinationActor();
    uint32_t actorHandle;
};

// src: RTTI (CombatPathDestinationLocation): the point only, no vtable
class CombatPathDestinationLocation : public CombatPathDestinationPoint {
};

// src: RTTI (CombatPath)
class __declspec(novtable) CombatPath {
public:
    virtual ~CombatPath();
    CombatPath(void* a, void* b) { CombatPath_ctor(this, a, b); }
    char data[0x38];
};

// src: RTTI (CombatCoveredPath)
class __declspec(novtable) CombatCoveredPath {
public:
    virtual ~CombatCoveredPath();
    CombatCoveredPath(void* a, void* b) { CombatCoveredPath_ctor(this, a, b); }
    char data[0x70];
};

// src: RTTI (CombatSharedPathT<Path>: a path plus shared data; the real constructor per Path)
template <class Path>
class __declspec(novtable) CombatSharedPathT {
public:
    virtual ~CombatSharedPathT();
    CombatSharedPathT(void* a, void* b) { Construct(this, a, b); }
    static void Construct(CombatSharedPathT<CombatPath>* path, void* a, void* b) { CombatSharedPathT_ctor_2(path, a, b); }
    static void Construct(CombatSharedPathT<CombatCoveredPath>* path, void* a, void* b) { CombatSharedPathT_ctor(path, a, b); }
    char data[sizeof(Path) + 0x50];
};

// src: RTTI (CombatPathRequestStandard)
class CombatPathRequestStandard {
public:
    void* request;
    CombatPathRequestStandard() : request(0) {}
};

// src: RTTI (CombatPathRequestRotatePath)
class CombatPathRequestRotatePath {
public:
    void* request;
    CombatPathRequestRotatePath() : request(0) {}
};

// src: RTTI (CombatPathRequestStraightPath)
class CombatPathRequestStraightPath {
public:
    void* request;
    CombatPathRequestStraightPath() : request(0) {}
};

// src: RTTI (CombatPathRequestFlight)
class CombatPathRequestFlight {
public:
    void* request;
    CombatPathRequestFlight() { CombatPathRequestFlight_ctor(this); }
};

// A reference-counted object held by a combat path request.  src: reasoned
class CombatPathRefCounted {
public:
    virtual ~CombatPathRefCounted();
    volatile long refCount;
};

// Smart pointer of a request: the copy takes a reference through the source pointer.  src: reasoned
struct CombatPathSmartPointer {
    CombatPathSmartPointer(const CombatPathSmartPointer& other) : object(other.object)
    {
        if (other.object) _InterlockedIncrement(&other.object->refCount);
    }
    CombatPathRefCounted* object;
};

// Smart pointer of a goal policy: the copy stores the pointer again after taking the reference.  src: reasoned
struct CombatPathPolicyPointer {
    CombatPathPolicyPointer(const CombatPathPolicyPointer& other) : object(other.object)
    {
        CombatPathRefCounted* target = other.object;
        if (target) _InterlockedIncrement(&target->refCount);
        object = target;
    }
    CombatPathRefCounted* object;
};

// Search goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathSearchGoalData {
    CombatPathSearchGoalData(const CombatPathSearchGoalData& other) { CombatPathingGoalPolicySearch_ctor(this, &other); }
    char data[0x50];
};

// src: RTTI (CombatPathingGoalPolicyAvoidThreat)
class CombatPathingGoalPolicyAvoidThreat {
public:
    void* owner;
    void* threat;
};

// src: RTTI (CombatPathingGoalPolicyFindCover)
class CombatPathingGoalPolicyFindCover {
public:
    void* owner;
    CombatPathPolicyPointer cover;
};

// src: RTTI (CombatPathingGoalPolicyFindFlankCover)
class CombatPathingGoalPolicyFindFlankCover {
public:
    void* owner;
    CombatPathPolicyPointer cover;
    uint32_t flags;
};

// src: RTTI (CombatPathingGoalPolicyFindValidLocation)
class CombatPathingGoalPolicyFindValidLocation {
public:
    void* owner;
    float x;
    float y;
    float z;
    bool found;
    CombatPathingGoalPolicyFindValidLocation(const CombatPathingGoalPolicyFindValidLocation& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), found(other.found) {}
};

// src: RTTI (CombatPathingGoalPolicyFlee)
class CombatPathingGoalPolicyFlee {
public:
    void* owner;
    float x;
    float y;
    float z;
    float distance;
    CombatPathingGoalPolicyFlee(const CombatPathingGoalPolicyFlee& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), distance(other.distance) {}
};

// src: RTTI (CombatPathingGoalPolicyRetreat)
class CombatPathingGoalPolicyRetreat {
public:
    void* owner;
    float x;
    float y;
    float z;
    float distance;
    CombatPathingGoalPolicyRetreat(const CombatPathingGoalPolicyRetreat& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), distance(other.distance) {}
};

// src: RTTI (CombatPathingGoalPolicySearch)
class CombatPathingGoalPolicySearch {
public:
    CombatPathSearchGoalData search;
};

// Attack-location goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathAttackGoalData {
    CombatPathAttackGoalData(const CombatPathAttackGoalData& other) { CombatPathingGoalPolicyFindAttackLocation_ctor(this, &other); }
    void* data[19];
};

// src: RTTI (CombatPathingGoalPolicyFindAttackLocation)
class CombatPathingGoalPolicyFindAttackLocation {
public:
    CombatPathAttackGoalData attack;
};

// Follow goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathFollowGoalData {
    CombatPathFollowGoalData(const CombatPathFollowGoalData& other) { CombatPathingGoalPolicyFollow_ctor(this, &other); }
    void* data[13];
};

// src: RTTI (CombatPathingGoalPolicyFollow)
class CombatPathingGoalPolicyFollow {
public:
    CombatPathFollowGoalData follow;
};

// src: RTTI (goal policies whose request copy is not inlined)
class CombatPathingGoalPolicyReturnToCombatArea;
class CombatPathingGoalPolicyInvestigateLocation;
class CombatPathingGoalPolicyCharge;
class CombatPathingSearchPolicyCharge;
class CombatPathingGoalPolicyDistract;
class CombatPathingSearchPolicyDistract;
class CombatPathingGoalPolicyFindTargetLocation;
class CombatPathingGoalPolicyFlank;
class CombatPathingSearchPolicyFlank;

// src: RTTI (CombatPathingSearchPolicyStandard)
class CombatPathingSearchPolicyStandard {
public:
    void* a;
    void* b;
    void* c;
};

// src: RTTI (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric {
public:
    CombatPathSmartPointer request;
    Goal goal;
    Search search;
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, ...>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard> {
public:
    void* data[12];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_4(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, ...>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[12];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_5(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_6(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_7(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_8(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_9(this, &other); }
};

// src: RTTI (CombatPathDestinationNone)
class CombatPathDestinationNone {
};

// Reference-counted object with the count first (no vtable).  src: reasoned
struct CombatPathIntrusiveObject {
    volatile long refCount;
};

// Pointer to it; the copy takes a reference through the source pointer.  src: reasoned
struct CombatPathIntrusivePointer {
    CombatPathIntrusivePointer(const CombatPathIntrusivePointer& other) : object(other.object)
    {
        if (other.object) _InterlockedIncrement(&other.object->refCount);
    }
    CombatPathIntrusiveObject* object;
};

// src: RTTI (CombatPathRequestLanding)
class CombatPathRequestLanding {
public:
    CombatPathSmartPointer request;
    float x;
    float y;
    float z;
    float heading;
};

// src: RTTI (CombatPathRequestOrbit)
class CombatPathRequestOrbit {
public:
    CombatPathSmartPointer request;
    float radius;
};

// Goal list of a weighted multi-goal request, copied by its own copy constructor.  src: reasoned
struct CombatPathGoalList {
    CombatPathGoalList(const CombatPathGoalList& other) { BSTArray_ctor_2(this, &other); }
    void* data[3];
};

// src: RTTI (CombatPathRequestWeightedMultiGoal)
class CombatPathRequestWeightedMultiGoal {
public:
    CombatPathSmartPointer request;
    CombatPathGoalList goals;
};

// src: RTTI (CombatPathRequestCovered)
class CombatPathRequestCovered {
public:
    CombatPathSmartPointer request;
    CombatPathPolicyPointer cover;
    CombatPathIntrusivePointer data;
    float x;
    float y;
    float z;
    float radius;
};

// src: RTTI (CombatPathDestinationLocations): copied by its copy constructor
class CombatPathDestinationLocations {
public:
    void* data[3];
    CombatPathDestinationLocations(const CombatPathDestinationLocations& other) { BSTArray_ctor_3(this, &other); }
};

// src: RTTI (CombatPathDestinationRefs): copied by its copy constructor (which sets the vtable itself)
class __declspec(novtable) CombatPathDestinationRefs {
public:
    virtual ~CombatPathDestinationRefs();
    void* data[9];
    CombatPathDestinationRefs(const CombatPathDestinationRefs& other) { CombatPathDestinationRefs_ctor(this, &other); }
};

// src: RTTI (CombatPathDestinationFollowActor): copied by its copy constructor (which sets the vtable itself)
class __declspec(novtable) CombatPathDestinationFollowActor {
public:
    virtual ~CombatPathDestinationFollowActor();
    void* data[8];
    CombatPathDestinationFollowActor(const CombatPathDestinationFollowActor& other) { CombatPathDestinationFollowActor_ctor(this, &other); }
};

// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination {
public:
    virtual ~CombatPathT();
    CombatPathT(void* a, const Destination* destination, void* b) : Path(a, b), Request(), Destination(*destination) {}
    CombatPathT(void* a, const Request* request, const Destination* destination, void* b)
        : Path(a, b), Request(*request), Destination(*destination) {}
};

// src: RTTI (constructor of the CombatPathT whose vtables it stores)
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::CombatPathT(void*, const CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>*, const CombatPathDestinationLocation*, void*);
}   // namespace f4m_14110d5d0

// @f4 0x14110d680
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::CombatPathT<Comba   combatpath.h:252
namespace f4m_14110d690 {
// vftable of CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>.  src: RTTI
extern const void* const DAT_142d6b128[];

struct Point14110d690 {
    float x, y, z;
};
extern Point14110d690 NiPoint3_ZERO;  // NiPoint3::ZERO
extern float CombatPath_DEFAULT_RADIUS;           // default search radius

// CombatPathDestinationLocation: the location, a reference, and the acceptance radius.
struct Destination14110d690 {
    void Init()
    {
        location.x = NiPoint3_ZERO.x;
        location.y = NiPoint3_ZERO.y;
        location.z = NiPoint3_ZERO.z;
        reference = NULL;
        radius = CombatPath_DEFAULT_RADIUS;
    }

    Point14110d690 location;  // 00
    char pad0c[4];
    void* reference;          // 10
    float radius;             // 18
};

struct CombatPath14110d690 {
    const void* const* vftable;    // 000
    char pad008[0xc8];
    char request[0xb8];            // 0d0
    Destination14110d690 target;   // 188

    CombatPath14110d690* CombatPathT_ctor_5();
};
// CombatSharedPathT<CombatCoveredPath> constructor.
void CombatSharedPathT_ctor_3(CombatPath14110d690* path);
// CombatPathRequestGeneric<...FindAttackLocation...> constructor.
void CombatPathRequestGeneric_ctor_3(void* request);

// src: RTTI - CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<...FindAttackLocation...>, CombatPathDestinationLocation> constructor.
CombatPath14110d690* CombatPath14110d690::CombatPathT_ctor_5()
{
    CombatSharedPathT_ctor_3(this);
    CombatPathRequestGeneric_ctor_3(request);
    target.Init();
    vftable = DAT_142d6b128;
    return this;
}
}   // namespace f4m_14110d690

// @f4 0x14110d700
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::CombatPathT<CombatShared   combatpath.h:256
namespace f4m_14110d710 {
void CombatPath_ctor(void* path, void* a, void* b) throw();
void CombatCoveredPath_ctor(void* path, void* a, void* b) throw();
void CombatSharedPathT_ctor(void* path, void* a, void* b) throw();
void CombatSharedPathT_ctor_2(void* path, void* a, void* b) throw();
void CombatPathRequestFlight_ctor(void* request) throw();
void CombatPathingGoalPolicySearch_ctor(void* data, const void* other) throw();
void CombatPathingGoalPolicyFindAttackLocation_ctor(void* data, const void* other) throw();
void CombatPathRequestGeneric_ctor_4(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_5(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_6(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_7(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_8(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_9(void* request, const void* other) throw();
void CombatPathingGoalPolicyFollow_ctor(void* data, const void* other) throw();
void BSTArray_ctor_2(void* data, const void* other) throw();
void BSTArray_ctor_3(void* destination, const void* other) throw();
void CombatPathDestinationRefs_ctor(void* destination, const void* other) throw();
void CombatPathDestinationFollowActor_ctor(void* destination, const void* other) throw();

// Position part of a combat path destination, copied member by member.  src: reasoned (layout from the copy)
struct CombatPathDestinationPoint {
    CombatPathDestinationPoint(const CombatPathDestinationPoint& other)
        : x(other.x), y(other.y), z(other.z), data(other.data), flags(other.flags) {}
    float x;
    float y;
    float z;
    void* data;
    uint32_t flags;
};

// src: RTTI (CombatPathDestination)
class CombatPathDestination : public CombatPathDestinationPoint {
public:
    virtual ~CombatPathDestination();
};

// Offset of a reference destination.  src: reasoned
struct CombatPathRefOffset {
    float x;
    float y;
};

// src: RTTI (CombatPathDestinationRef)
class CombatPathDestinationRef : public CombatPathDestination {
public:
    virtual ~CombatPathDestinationRef();
    uint32_t refHandle;
    CombatPathRefOffset offset;
};

// src: RTTI (CombatPathDestinationActor)
class CombatPathDestinationActor : public CombatPathDestinationRef {
public:
    virtual ~CombatPathDestinationActor();
    uint32_t actorHandle;
};

// src: RTTI (CombatPathDestinationLocation): the point only, no vtable
class CombatPathDestinationLocation : public CombatPathDestinationPoint {
};

// src: RTTI (CombatPath)
class __declspec(novtable) CombatPath {
public:
    virtual ~CombatPath();
    CombatPath(void* a, void* b) { CombatPath_ctor(this, a, b); }
    char data[0x38];
};

// src: RTTI (CombatCoveredPath)
class __declspec(novtable) CombatCoveredPath {
public:
    virtual ~CombatCoveredPath();
    CombatCoveredPath(void* a, void* b) { CombatCoveredPath_ctor(this, a, b); }
    char data[0x70];
};

// src: RTTI (CombatSharedPathT<Path>: a path plus shared data; the real constructor per Path)
template <class Path>
class __declspec(novtable) CombatSharedPathT {
public:
    virtual ~CombatSharedPathT();
    CombatSharedPathT(void* a, void* b) { Construct(this, a, b); }
    static void Construct(CombatSharedPathT<CombatPath>* path, void* a, void* b) { CombatSharedPathT_ctor_2(path, a, b); }
    static void Construct(CombatSharedPathT<CombatCoveredPath>* path, void* a, void* b) { CombatSharedPathT_ctor(path, a, b); }
    char data[sizeof(Path) + 0x50];
};

// src: RTTI (CombatPathRequestStandard)
class CombatPathRequestStandard {
public:
    void* request;
    CombatPathRequestStandard() : request(0) {}
};

// src: RTTI (CombatPathRequestRotatePath)
class CombatPathRequestRotatePath {
public:
    void* request;
    CombatPathRequestRotatePath() : request(0) {}
};

// src: RTTI (CombatPathRequestStraightPath)
class CombatPathRequestStraightPath {
public:
    void* request;
    CombatPathRequestStraightPath() : request(0) {}
};

// src: RTTI (CombatPathRequestFlight)
class CombatPathRequestFlight {
public:
    void* request;
    CombatPathRequestFlight() { CombatPathRequestFlight_ctor(this); }
};

// A reference-counted object held by a combat path request.  src: reasoned
class CombatPathRefCounted {
public:
    virtual ~CombatPathRefCounted();
    volatile long refCount;
};

// Smart pointer of a request: the copy takes a reference through the source pointer.  src: reasoned
struct CombatPathSmartPointer {
    CombatPathSmartPointer(const CombatPathSmartPointer& other) : object(other.object)
    {
        if (other.object) _InterlockedIncrement(&other.object->refCount);
    }
    CombatPathRefCounted* object;
};

// Smart pointer of a goal policy: the copy stores the pointer again after taking the reference.  src: reasoned
struct CombatPathPolicyPointer {
    CombatPathPolicyPointer(const CombatPathPolicyPointer& other) : object(other.object)
    {
        CombatPathRefCounted* target = other.object;
        if (target) _InterlockedIncrement(&target->refCount);
        object = target;
    }
    CombatPathRefCounted* object;
};

// Search goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathSearchGoalData {
    CombatPathSearchGoalData(const CombatPathSearchGoalData& other) { CombatPathingGoalPolicySearch_ctor(this, &other); }
    char data[0x50];
};

// src: RTTI (CombatPathingGoalPolicyAvoidThreat)
class CombatPathingGoalPolicyAvoidThreat {
public:
    void* owner;
    void* threat;
};

// src: RTTI (CombatPathingGoalPolicyFindCover)
class CombatPathingGoalPolicyFindCover {
public:
    void* owner;
    CombatPathPolicyPointer cover;
};

// src: RTTI (CombatPathingGoalPolicyFindFlankCover)
class CombatPathingGoalPolicyFindFlankCover {
public:
    void* owner;
    CombatPathPolicyPointer cover;
    uint32_t flags;
};

// src: RTTI (CombatPathingGoalPolicyFindValidLocation)
class CombatPathingGoalPolicyFindValidLocation {
public:
    void* owner;
    float x;
    float y;
    float z;
    bool found;
    CombatPathingGoalPolicyFindValidLocation(const CombatPathingGoalPolicyFindValidLocation& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), found(other.found) {}
};

// src: RTTI (CombatPathingGoalPolicyFlee)
class CombatPathingGoalPolicyFlee {
public:
    void* owner;
    float x;
    float y;
    float z;
    float distance;
    CombatPathingGoalPolicyFlee(const CombatPathingGoalPolicyFlee& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), distance(other.distance) {}
};

// src: RTTI (CombatPathingGoalPolicyRetreat)
class CombatPathingGoalPolicyRetreat {
public:
    void* owner;
    float x;
    float y;
    float z;
    float distance;
    CombatPathingGoalPolicyRetreat(const CombatPathingGoalPolicyRetreat& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), distance(other.distance) {}
};

// src: RTTI (CombatPathingGoalPolicySearch)
class CombatPathingGoalPolicySearch {
public:
    CombatPathSearchGoalData search;
};

// Attack-location goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathAttackGoalData {
    CombatPathAttackGoalData(const CombatPathAttackGoalData& other) { CombatPathingGoalPolicyFindAttackLocation_ctor(this, &other); }
    void* data[19];
};

// src: RTTI (CombatPathingGoalPolicyFindAttackLocation)
class CombatPathingGoalPolicyFindAttackLocation {
public:
    CombatPathAttackGoalData attack;
};

// Follow goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathFollowGoalData {
    CombatPathFollowGoalData(const CombatPathFollowGoalData& other) { CombatPathingGoalPolicyFollow_ctor(this, &other); }
    void* data[13];
};

// src: RTTI (CombatPathingGoalPolicyFollow)
class CombatPathingGoalPolicyFollow {
public:
    CombatPathFollowGoalData follow;
};

// src: RTTI (goal policies whose request copy is not inlined)
class CombatPathingGoalPolicyReturnToCombatArea;
class CombatPathingGoalPolicyInvestigateLocation;
class CombatPathingGoalPolicyCharge;
class CombatPathingSearchPolicyCharge;
class CombatPathingGoalPolicyDistract;
class CombatPathingSearchPolicyDistract;
class CombatPathingGoalPolicyFindTargetLocation;
class CombatPathingGoalPolicyFlank;
class CombatPathingSearchPolicyFlank;

// src: RTTI (CombatPathingSearchPolicyStandard)
class CombatPathingSearchPolicyStandard {
public:
    void* a;
    void* b;
    void* c;
};

// src: RTTI (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric {
public:
    CombatPathSmartPointer request;
    Goal goal;
    Search search;
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, ...>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard> {
public:
    void* data[12];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_4(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, ...>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[12];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_5(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_6(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_7(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_8(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_9(this, &other); }
};

// src: RTTI (CombatPathDestinationNone)
class CombatPathDestinationNone {
};

// Reference-counted object with the count first (no vtable).  src: reasoned
struct CombatPathIntrusiveObject {
    volatile long refCount;
};

// Pointer to it; the copy takes a reference through the source pointer.  src: reasoned
struct CombatPathIntrusivePointer {
    CombatPathIntrusivePointer(const CombatPathIntrusivePointer& other) : object(other.object)
    {
        if (other.object) _InterlockedIncrement(&other.object->refCount);
    }
    CombatPathIntrusiveObject* object;
};

// src: RTTI (CombatPathRequestLanding)
class CombatPathRequestLanding {
public:
    CombatPathSmartPointer request;
    float x;
    float y;
    float z;
    float heading;
};

// src: RTTI (CombatPathRequestOrbit)
class CombatPathRequestOrbit {
public:
    CombatPathSmartPointer request;
    float radius;
};

// Goal list of a weighted multi-goal request, copied by its own copy constructor.  src: reasoned
struct CombatPathGoalList {
    CombatPathGoalList(const CombatPathGoalList& other) { BSTArray_ctor_2(this, &other); }
    void* data[3];
};

// src: RTTI (CombatPathRequestWeightedMultiGoal)
class CombatPathRequestWeightedMultiGoal {
public:
    CombatPathSmartPointer request;
    CombatPathGoalList goals;
};

// src: RTTI (CombatPathRequestCovered)
class CombatPathRequestCovered {
public:
    CombatPathSmartPointer request;
    CombatPathPolicyPointer cover;
    CombatPathIntrusivePointer data;
    float x;
    float y;
    float z;
    float radius;
};

// src: RTTI (CombatPathDestinationLocations): copied by its copy constructor
class CombatPathDestinationLocations {
public:
    void* data[3];
    CombatPathDestinationLocations(const CombatPathDestinationLocations& other) { BSTArray_ctor_3(this, &other); }
};

// src: RTTI (CombatPathDestinationRefs): copied by its copy constructor (which sets the vtable itself)
class __declspec(novtable) CombatPathDestinationRefs {
public:
    virtual ~CombatPathDestinationRefs();
    void* data[9];
    CombatPathDestinationRefs(const CombatPathDestinationRefs& other) { CombatPathDestinationRefs_ctor(this, &other); }
};

// src: RTTI (CombatPathDestinationFollowActor): copied by its copy constructor (which sets the vtable itself)
class __declspec(novtable) CombatPathDestinationFollowActor {
public:
    virtual ~CombatPathDestinationFollowActor();
    void* data[8];
    CombatPathDestinationFollowActor(const CombatPathDestinationFollowActor& other) { CombatPathDestinationFollowActor_ctor(this, &other); }
};

// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination {
public:
    virtual ~CombatPathT();
    CombatPathT(void* a, const Destination* destination, void* b) : Path(a, b), Request(), Destination(*destination) {}
    CombatPathT(void* a, const Request* request, const Destination* destination, void* b)
        : Path(a, b), Request(*request), Destination(*destination) {}
};

// src: RTTI (constructor of the CombatPathT whose vtables it stores)
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::CombatPathT(void*, const CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>*, const CombatPathDestinationLocation*, void*);
}   // namespace f4m_14110d710

// @f4 0x14110d7c0
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::CombatPathT<CombatShared   combatpath.h:252
namespace f4m_14110d7d0 {
// vftable of CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,
// CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>.  src: RTTI
extern const void* const DAT_142d6b028[];

struct Point14110d7d0 {
    float x, y, z;
};
extern Point14110d7d0 NiPoint3_ZERO;  // NiPoint3::ZERO
extern float CombatPath_DEFAULT_RADIUS;           // default search radius

// CombatPathDestinationLocation: the location, a reference, and the acceptance radius.
struct Destination14110d7d0 {
    void Init()
    {
        location.x = NiPoint3_ZERO.x;
        location.y = NiPoint3_ZERO.y;
        location.z = NiPoint3_ZERO.z;
        reference = NULL;
        radius = CombatPath_DEFAULT_RADIUS;
    }

    Point14110d7d0 location;  // 00
    char pad0c[4];
    void* reference;          // 10
    float radius;             // 18
};

struct CombatPath14110d7d0 {
    const void* const* vftable;    // 000
    char pad008[0x90];
    char request[0xb8];            // 098
    Destination14110d7d0 target;   // 150

    CombatPath14110d7d0* CombatPathT_ctor_6();
};
// CombatSharedPathT constructor.
void CombatSharedPathT_ctor_4(CombatPath14110d7d0* path);
// CombatPathRequestGeneric<...> constructor.
void CombatPathRequestGeneric_ctor_3(void* request);

// src: RTTI - CombatPathT<CombatSharedPathT<CombatPath>, ...FindAttackLocation..., CombatPathDestinationLocation> constructor.
CombatPath14110d7d0* CombatPath14110d7d0::CombatPathT_ctor_6()
{
    CombatSharedPathT_ctor_4(this);
    CombatPathRequestGeneric_ctor_3(request);
    target.Init();
    vftable = DAT_142d6b028;
    return this;
}
}   // namespace f4m_14110d7d0

// @f4 0x14110d840
// CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::CombatPathT<CombatCoveredPath,Combat   combatpath.h:256
namespace f4m_14110d850 {
void CombatPath_ctor(void* path, void* a, void* b) throw();
void CombatCoveredPath_ctor(void* path, void* a, void* b) throw();
void CombatSharedPathT_ctor(void* path, void* a, void* b) throw();
void CombatSharedPathT_ctor_2(void* path, void* a, void* b) throw();
void CombatPathRequestFlight_ctor(void* request) throw();
void CombatPathingGoalPolicySearch_ctor(void* data, const void* other) throw();
void CombatPathingGoalPolicyFindAttackLocation_ctor(void* data, const void* other) throw();
void CombatPathRequestGeneric_ctor_4(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_5(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_6(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_7(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_8(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_9(void* request, const void* other) throw();
void CombatPathingGoalPolicyFollow_ctor(void* data, const void* other) throw();
void BSTArray_ctor_2(void* data, const void* other) throw();
void BSTArray_ctor_3(void* destination, const void* other) throw();
void CombatPathDestinationRefs_ctor(void* destination, const void* other) throw();
void CombatPathDestinationFollowActor_ctor(void* destination, const void* other) throw();

// Position part of a combat path destination, copied member by member.  src: reasoned (layout from the copy)
struct CombatPathDestinationPoint {
    CombatPathDestinationPoint(const CombatPathDestinationPoint& other)
        : x(other.x), y(other.y), z(other.z), data(other.data), flags(other.flags) {}
    float x;
    float y;
    float z;
    void* data;
    uint32_t flags;
};

// src: RTTI (CombatPathDestination)
class CombatPathDestination : public CombatPathDestinationPoint {
public:
    virtual ~CombatPathDestination();
};

// Offset of a reference destination.  src: reasoned
struct CombatPathRefOffset {
    float x;
    float y;
};

// src: RTTI (CombatPathDestinationRef)
class CombatPathDestinationRef : public CombatPathDestination {
public:
    virtual ~CombatPathDestinationRef();
    uint32_t refHandle;
    CombatPathRefOffset offset;
};

// src: RTTI (CombatPathDestinationActor)
class CombatPathDestinationActor : public CombatPathDestinationRef {
public:
    virtual ~CombatPathDestinationActor();
    uint32_t actorHandle;
};

// src: RTTI (CombatPathDestinationLocation): the point only, no vtable
class CombatPathDestinationLocation : public CombatPathDestinationPoint {
};

// src: RTTI (CombatPath)
class __declspec(novtable) CombatPath {
public:
    virtual ~CombatPath();
    CombatPath(void* a, void* b) { CombatPath_ctor(this, a, b); }
    char data[0x38];
};

// src: RTTI (CombatCoveredPath)
class __declspec(novtable) CombatCoveredPath {
public:
    virtual ~CombatCoveredPath();
    CombatCoveredPath(void* a, void* b) { CombatCoveredPath_ctor(this, a, b); }
    char data[0x70];
};

// src: RTTI (CombatSharedPathT<Path>: a path plus shared data; the real constructor per Path)
template <class Path>
class __declspec(novtable) CombatSharedPathT {
public:
    virtual ~CombatSharedPathT();
    CombatSharedPathT(void* a, void* b) { Construct(this, a, b); }
    static void Construct(CombatSharedPathT<CombatPath>* path, void* a, void* b) { CombatSharedPathT_ctor_2(path, a, b); }
    static void Construct(CombatSharedPathT<CombatCoveredPath>* path, void* a, void* b) { CombatSharedPathT_ctor(path, a, b); }
    char data[sizeof(Path) + 0x50];
};

// src: RTTI (CombatPathRequestStandard)
class CombatPathRequestStandard {
public:
    void* request;
    CombatPathRequestStandard() : request(0) {}
};

// src: RTTI (CombatPathRequestRotatePath)
class CombatPathRequestRotatePath {
public:
    void* request;
    CombatPathRequestRotatePath() : request(0) {}
};

// src: RTTI (CombatPathRequestStraightPath)
class CombatPathRequestStraightPath {
public:
    void* request;
    CombatPathRequestStraightPath() : request(0) {}
};

// src: RTTI (CombatPathRequestFlight)
class CombatPathRequestFlight {
public:
    void* request;
    CombatPathRequestFlight() { CombatPathRequestFlight_ctor(this); }
};

// A reference-counted object held by a combat path request.  src: reasoned
class CombatPathRefCounted {
public:
    virtual ~CombatPathRefCounted();
    volatile long refCount;
};

// Smart pointer of a request: the copy takes a reference through the source pointer.  src: reasoned
struct CombatPathSmartPointer {
    CombatPathSmartPointer(const CombatPathSmartPointer& other) : object(other.object)
    {
        if (other.object) _InterlockedIncrement(&other.object->refCount);
    }
    CombatPathRefCounted* object;
};

// Smart pointer of a goal policy: the copy stores the pointer again after taking the reference.  src: reasoned
struct CombatPathPolicyPointer {
    CombatPathPolicyPointer(const CombatPathPolicyPointer& other) : object(other.object)
    {
        CombatPathRefCounted* target = other.object;
        if (target) _InterlockedIncrement(&target->refCount);
        object = target;
    }
    CombatPathRefCounted* object;
};

// Search goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathSearchGoalData {
    CombatPathSearchGoalData(const CombatPathSearchGoalData& other) { CombatPathingGoalPolicySearch_ctor(this, &other); }
    char data[0x50];
};

// src: RTTI (CombatPathingGoalPolicyAvoidThreat)
class CombatPathingGoalPolicyAvoidThreat {
public:
    void* owner;
    void* threat;
};

// src: RTTI (CombatPathingGoalPolicyFindCover)
class CombatPathingGoalPolicyFindCover {
public:
    void* owner;
    CombatPathPolicyPointer cover;
};

// src: RTTI (CombatPathingGoalPolicyFindFlankCover)
class CombatPathingGoalPolicyFindFlankCover {
public:
    void* owner;
    CombatPathPolicyPointer cover;
    uint32_t flags;
};

// src: RTTI (CombatPathingGoalPolicyFindValidLocation)
class CombatPathingGoalPolicyFindValidLocation {
public:
    void* owner;
    float x;
    float y;
    float z;
    bool found;
    CombatPathingGoalPolicyFindValidLocation(const CombatPathingGoalPolicyFindValidLocation& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), found(other.found) {}
};

// src: RTTI (CombatPathingGoalPolicyFlee)
class CombatPathingGoalPolicyFlee {
public:
    void* owner;
    float x;
    float y;
    float z;
    float distance;
    CombatPathingGoalPolicyFlee(const CombatPathingGoalPolicyFlee& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), distance(other.distance) {}
};

// src: RTTI (CombatPathingGoalPolicyRetreat)
class CombatPathingGoalPolicyRetreat {
public:
    void* owner;
    float x;
    float y;
    float z;
    float distance;
    CombatPathingGoalPolicyRetreat(const CombatPathingGoalPolicyRetreat& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), distance(other.distance) {}
};

// src: RTTI (CombatPathingGoalPolicySearch)
class CombatPathingGoalPolicySearch {
public:
    CombatPathSearchGoalData search;
};

// Attack-location goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathAttackGoalData {
    CombatPathAttackGoalData(const CombatPathAttackGoalData& other) { CombatPathingGoalPolicyFindAttackLocation_ctor(this, &other); }
    void* data[19];
};

// src: RTTI (CombatPathingGoalPolicyFindAttackLocation)
class CombatPathingGoalPolicyFindAttackLocation {
public:
    CombatPathAttackGoalData attack;
};

// Follow goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathFollowGoalData {
    CombatPathFollowGoalData(const CombatPathFollowGoalData& other) { CombatPathingGoalPolicyFollow_ctor(this, &other); }
    void* data[13];
};

// src: RTTI (CombatPathingGoalPolicyFollow)
class CombatPathingGoalPolicyFollow {
public:
    CombatPathFollowGoalData follow;
};

// src: RTTI (goal policies whose request copy is not inlined)
class CombatPathingGoalPolicyReturnToCombatArea;
class CombatPathingGoalPolicyInvestigateLocation;
class CombatPathingGoalPolicyCharge;
class CombatPathingSearchPolicyCharge;
class CombatPathingGoalPolicyDistract;
class CombatPathingSearchPolicyDistract;
class CombatPathingGoalPolicyFindTargetLocation;
class CombatPathingGoalPolicyFlank;
class CombatPathingSearchPolicyFlank;

// src: RTTI (CombatPathingSearchPolicyStandard)
class CombatPathingSearchPolicyStandard {
public:
    void* a;
    void* b;
    void* c;
};

// src: RTTI (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric {
public:
    CombatPathSmartPointer request;
    Goal goal;
    Search search;
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, ...>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard> {
public:
    void* data[12];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_4(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, ...>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[12];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_5(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_6(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_7(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_8(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_9(this, &other); }
};

// src: RTTI (CombatPathDestinationNone)
class CombatPathDestinationNone {
};

// Reference-counted object with the count first (no vtable).  src: reasoned
struct CombatPathIntrusiveObject {
    volatile long refCount;
};

// Pointer to it; the copy takes a reference through the source pointer.  src: reasoned
struct CombatPathIntrusivePointer {
    CombatPathIntrusivePointer(const CombatPathIntrusivePointer& other) : object(other.object)
    {
        if (other.object) _InterlockedIncrement(&other.object->refCount);
    }
    CombatPathIntrusiveObject* object;
};

// src: RTTI (CombatPathRequestLanding)
class CombatPathRequestLanding {
public:
    CombatPathSmartPointer request;
    float x;
    float y;
    float z;
    float heading;
};

// src: RTTI (CombatPathRequestOrbit)
class CombatPathRequestOrbit {
public:
    CombatPathSmartPointer request;
    float radius;
};

// Goal list of a weighted multi-goal request, copied by its own copy constructor.  src: reasoned
struct CombatPathGoalList {
    CombatPathGoalList(const CombatPathGoalList& other) { BSTArray_ctor_2(this, &other); }
    void* data[3];
};

// src: RTTI (CombatPathRequestWeightedMultiGoal)
class CombatPathRequestWeightedMultiGoal {
public:
    CombatPathSmartPointer request;
    CombatPathGoalList goals;
};

// src: RTTI (CombatPathRequestCovered)
class CombatPathRequestCovered {
public:
    CombatPathSmartPointer request;
    CombatPathPolicyPointer cover;
    CombatPathIntrusivePointer data;
    float x;
    float y;
    float z;
    float radius;
};

// src: RTTI (CombatPathDestinationLocations): copied by its copy constructor
class CombatPathDestinationLocations {
public:
    void* data[3];
    CombatPathDestinationLocations(const CombatPathDestinationLocations& other) { BSTArray_ctor_3(this, &other); }
};

// src: RTTI (CombatPathDestinationRefs): copied by its copy constructor (which sets the vtable itself)
class __declspec(novtable) CombatPathDestinationRefs {
public:
    virtual ~CombatPathDestinationRefs();
    void* data[9];
    CombatPathDestinationRefs(const CombatPathDestinationRefs& other) { CombatPathDestinationRefs_ctor(this, &other); }
};

// src: RTTI (CombatPathDestinationFollowActor): copied by its copy constructor (which sets the vtable itself)
class __declspec(novtable) CombatPathDestinationFollowActor {
public:
    virtual ~CombatPathDestinationFollowActor();
    void* data[8];
    CombatPathDestinationFollowActor(const CombatPathDestinationFollowActor& other) { CombatPathDestinationFollowActor_ctor(this, &other); }
};

// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination {
public:
    virtual ~CombatPathT();
    CombatPathT(void* a, const Destination* destination, void* b) : Path(a, b), Request(), Destination(*destination) {}
    CombatPathT(void* a, const Request* request, const Destination* destination, void* b)
        : Path(a, b), Request(*request), Destination(*destination) {}
};

// src: RTTI (constructor of the CombatPathT whose vtables it stores)
template CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::CombatPathT(void*, const CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>*, const CombatPathDestinationLocation*, void*);
}   // namespace f4m_14110d850

// @f4 0x14110d900
// CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::CombatPathT<CombatCoveredPath,Combat   combatpath.h:252
namespace f4m_14110d910 {
extern "C" void CombatCoveredPath_ctor_2(void* self);
extern "C" void CombatPathRequestGeneric_ctor_3(void* self);

extern "C" void* DAT_142d6af28;
extern "C" float NiPoint3_ZERO;
extern "C" float DAT_145c08da4;
extern "C" float DAT_145c08da8;
extern "C" float CombatPath_DEFAULT_RADIUS;

struct CombatPathT_14110d910 {
    void* vtable;
    uint64_t unk08[14];
    uint64_t unk78;
    uint64_t unk80[22];
    float unk130;
    float unk134;
    float unk138;
    uint32_t unk13c;
    uint64_t unk140;
    float unk148;
};

extern "C" CombatPathT_14110d910* CombatPathT_ctor_7(CombatPathT_14110d910* self)
{
    CombatCoveredPath_ctor_2(self);
    CombatPathRequestGeneric_ctor_3(&self->unk78);
    void* vtable = &DAT_142d6af28;
    float f130 = NiPoint3_ZERO;
    self->unk130 = f130;
    float f134 = DAT_145c08da4;
    self->unk134 = f134;
    float f138 = DAT_145c08da8;
    self->unk138 = f138;
    self->unk140 = 0;
    float f148 = CombatPath_DEFAULT_RADIUS;
    (&self->unk148)[0] = f148;
    self->vtable = vtable;
    return self;
}
}   // namespace f4m_14110d910

// @f4 0x14110d980
// CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::CombatPathT<CombatPath,CombatPathRequestGen   combatpath.h:256
namespace f4m_14110d990 {
void CombatPath_ctor(void* path, void* a, void* b) throw();
void CombatCoveredPath_ctor(void* path, void* a, void* b) throw();
void CombatSharedPathT_ctor(void* path, void* a, void* b) throw();
void CombatSharedPathT_ctor_2(void* path, void* a, void* b) throw();
void CombatPathRequestFlight_ctor(void* request) throw();
void CombatPathingGoalPolicySearch_ctor(void* data, const void* other) throw();
void CombatPathingGoalPolicyFindAttackLocation_ctor(void* data, const void* other) throw();
void CombatPathRequestGeneric_ctor_4(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_5(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_6(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_7(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_8(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_9(void* request, const void* other) throw();
void CombatPathingGoalPolicyFollow_ctor(void* data, const void* other) throw();
void BSTArray_ctor_2(void* data, const void* other) throw();
void BSTArray_ctor_3(void* destination, const void* other) throw();
void CombatPathDestinationRefs_ctor(void* destination, const void* other) throw();
void CombatPathDestinationFollowActor_ctor(void* destination, const void* other) throw();

// Position part of a combat path destination, copied member by member.  src: reasoned (layout from the copy)
struct CombatPathDestinationPoint {
    CombatPathDestinationPoint(const CombatPathDestinationPoint& other)
        : x(other.x), y(other.y), z(other.z), data(other.data), flags(other.flags) {}
    float x;
    float y;
    float z;
    void* data;
    uint32_t flags;
};

// src: RTTI (CombatPathDestination)
class CombatPathDestination : public CombatPathDestinationPoint {
public:
    virtual ~CombatPathDestination();
};

// Offset of a reference destination.  src: reasoned
struct CombatPathRefOffset {
    float x;
    float y;
};

// src: RTTI (CombatPathDestinationRef)
class CombatPathDestinationRef : public CombatPathDestination {
public:
    virtual ~CombatPathDestinationRef();
    uint32_t refHandle;
    CombatPathRefOffset offset;
};

// src: RTTI (CombatPathDestinationActor)
class CombatPathDestinationActor : public CombatPathDestinationRef {
public:
    virtual ~CombatPathDestinationActor();
    uint32_t actorHandle;
};

// src: RTTI (CombatPathDestinationLocation): the point only, no vtable
class CombatPathDestinationLocation : public CombatPathDestinationPoint {
};

// src: RTTI (CombatPath)
class __declspec(novtable) CombatPath {
public:
    virtual ~CombatPath();
    CombatPath(void* a, void* b) { CombatPath_ctor(this, a, b); }
    char data[0x38];
};

// src: RTTI (CombatCoveredPath)
class __declspec(novtable) CombatCoveredPath {
public:
    virtual ~CombatCoveredPath();
    CombatCoveredPath(void* a, void* b) { CombatCoveredPath_ctor(this, a, b); }
    char data[0x70];
};

// src: RTTI (CombatSharedPathT<Path>: a path plus shared data; the real constructor per Path)
template <class Path>
class __declspec(novtable) CombatSharedPathT {
public:
    virtual ~CombatSharedPathT();
    CombatSharedPathT(void* a, void* b) { Construct(this, a, b); }
    static void Construct(CombatSharedPathT<CombatPath>* path, void* a, void* b) { CombatSharedPathT_ctor_2(path, a, b); }
    static void Construct(CombatSharedPathT<CombatCoveredPath>* path, void* a, void* b) { CombatSharedPathT_ctor(path, a, b); }
    char data[sizeof(Path) + 0x50];
};

// src: RTTI (CombatPathRequestStandard)
class CombatPathRequestStandard {
public:
    void* request;
    CombatPathRequestStandard() : request(0) {}
};

// src: RTTI (CombatPathRequestRotatePath)
class CombatPathRequestRotatePath {
public:
    void* request;
    CombatPathRequestRotatePath() : request(0) {}
};

// src: RTTI (CombatPathRequestStraightPath)
class CombatPathRequestStraightPath {
public:
    void* request;
    CombatPathRequestStraightPath() : request(0) {}
};

// src: RTTI (CombatPathRequestFlight)
class CombatPathRequestFlight {
public:
    void* request;
    CombatPathRequestFlight() { CombatPathRequestFlight_ctor(this); }
};

// A reference-counted object held by a combat path request.  src: reasoned
class CombatPathRefCounted {
public:
    virtual ~CombatPathRefCounted();
    volatile long refCount;
};

// Smart pointer of a request: the copy takes a reference through the source pointer.  src: reasoned
struct CombatPathSmartPointer {
    CombatPathSmartPointer(const CombatPathSmartPointer& other) : object(other.object)
    {
        if (other.object) _InterlockedIncrement(&other.object->refCount);
    }
    CombatPathRefCounted* object;
};

// Smart pointer of a goal policy: the copy stores the pointer again after taking the reference.  src: reasoned
struct CombatPathPolicyPointer {
    CombatPathPolicyPointer(const CombatPathPolicyPointer& other) : object(other.object)
    {
        CombatPathRefCounted* target = other.object;
        if (target) _InterlockedIncrement(&target->refCount);
        object = target;
    }
    CombatPathRefCounted* object;
};

// Search goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathSearchGoalData {
    CombatPathSearchGoalData(const CombatPathSearchGoalData& other) { CombatPathingGoalPolicySearch_ctor(this, &other); }
    char data[0x50];
};

// src: RTTI (CombatPathingGoalPolicyAvoidThreat)
class CombatPathingGoalPolicyAvoidThreat {
public:
    void* owner;
    void* threat;
};

// src: RTTI (CombatPathingGoalPolicyFindCover)
class CombatPathingGoalPolicyFindCover {
public:
    void* owner;
    CombatPathPolicyPointer cover;
};

// src: RTTI (CombatPathingGoalPolicyFindFlankCover)
class CombatPathingGoalPolicyFindFlankCover {
public:
    void* owner;
    CombatPathPolicyPointer cover;
    uint32_t flags;
};

// src: RTTI (CombatPathingGoalPolicyFindValidLocation)
class CombatPathingGoalPolicyFindValidLocation {
public:
    void* owner;
    float x;
    float y;
    float z;
    bool found;
    CombatPathingGoalPolicyFindValidLocation(const CombatPathingGoalPolicyFindValidLocation& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), found(other.found) {}
};

// src: RTTI (CombatPathingGoalPolicyFlee)
class CombatPathingGoalPolicyFlee {
public:
    void* owner;
    float x;
    float y;
    float z;
    float distance;
    CombatPathingGoalPolicyFlee(const CombatPathingGoalPolicyFlee& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), distance(other.distance) {}
};

// src: RTTI (CombatPathingGoalPolicyRetreat)
class CombatPathingGoalPolicyRetreat {
public:
    void* owner;
    float x;
    float y;
    float z;
    float distance;
    CombatPathingGoalPolicyRetreat(const CombatPathingGoalPolicyRetreat& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), distance(other.distance) {}
};

// src: RTTI (CombatPathingGoalPolicySearch)
class CombatPathingGoalPolicySearch {
public:
    CombatPathSearchGoalData search;
};

// Attack-location goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathAttackGoalData {
    CombatPathAttackGoalData(const CombatPathAttackGoalData& other) { CombatPathingGoalPolicyFindAttackLocation_ctor(this, &other); }
    void* data[19];
};

// src: RTTI (CombatPathingGoalPolicyFindAttackLocation)
class CombatPathingGoalPolicyFindAttackLocation {
public:
    CombatPathAttackGoalData attack;
};

// Follow goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathFollowGoalData {
    CombatPathFollowGoalData(const CombatPathFollowGoalData& other) { CombatPathingGoalPolicyFollow_ctor(this, &other); }
    void* data[13];
};

// src: RTTI (CombatPathingGoalPolicyFollow)
class CombatPathingGoalPolicyFollow {
public:
    CombatPathFollowGoalData follow;
};

// src: RTTI (goal policies whose request copy is not inlined)
class CombatPathingGoalPolicyReturnToCombatArea;
class CombatPathingGoalPolicyInvestigateLocation;
class CombatPathingGoalPolicyCharge;
class CombatPathingSearchPolicyCharge;
class CombatPathingGoalPolicyDistract;
class CombatPathingSearchPolicyDistract;
class CombatPathingGoalPolicyFindTargetLocation;
class CombatPathingGoalPolicyFlank;
class CombatPathingSearchPolicyFlank;

// src: RTTI (CombatPathingSearchPolicyStandard)
class CombatPathingSearchPolicyStandard {
public:
    void* a;
    void* b;
    void* c;
};

// src: RTTI (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric {
public:
    CombatPathSmartPointer request;
    Goal goal;
    Search search;
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, ...>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard> {
public:
    void* data[12];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_4(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, ...>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[12];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_5(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_6(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_7(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_8(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_9(this, &other); }
};

// src: RTTI (CombatPathDestinationNone)
class CombatPathDestinationNone {
};

// Reference-counted object with the count first (no vtable).  src: reasoned
struct CombatPathIntrusiveObject {
    volatile long refCount;
};

// Pointer to it; the copy takes a reference through the source pointer.  src: reasoned
struct CombatPathIntrusivePointer {
    CombatPathIntrusivePointer(const CombatPathIntrusivePointer& other) : object(other.object)
    {
        if (other.object) _InterlockedIncrement(&other.object->refCount);
    }
    CombatPathIntrusiveObject* object;
};

// src: RTTI (CombatPathRequestLanding)
class CombatPathRequestLanding {
public:
    CombatPathSmartPointer request;
    float x;
    float y;
    float z;
    float heading;
};

// src: RTTI (CombatPathRequestOrbit)
class CombatPathRequestOrbit {
public:
    CombatPathSmartPointer request;
    float radius;
};

// Goal list of a weighted multi-goal request, copied by its own copy constructor.  src: reasoned
struct CombatPathGoalList {
    CombatPathGoalList(const CombatPathGoalList& other) { BSTArray_ctor_2(this, &other); }
    void* data[3];
};

// src: RTTI (CombatPathRequestWeightedMultiGoal)
class CombatPathRequestWeightedMultiGoal {
public:
    CombatPathSmartPointer request;
    CombatPathGoalList goals;
};

// src: RTTI (CombatPathRequestCovered)
class CombatPathRequestCovered {
public:
    CombatPathSmartPointer request;
    CombatPathPolicyPointer cover;
    CombatPathIntrusivePointer data;
    float x;
    float y;
    float z;
    float radius;
};

// src: RTTI (CombatPathDestinationLocations): copied by its copy constructor
class CombatPathDestinationLocations {
public:
    void* data[3];
    CombatPathDestinationLocations(const CombatPathDestinationLocations& other) { BSTArray_ctor_3(this, &other); }
};

// src: RTTI (CombatPathDestinationRefs): copied by its copy constructor (which sets the vtable itself)
class __declspec(novtable) CombatPathDestinationRefs {
public:
    virtual ~CombatPathDestinationRefs();
    void* data[9];
    CombatPathDestinationRefs(const CombatPathDestinationRefs& other) { CombatPathDestinationRefs_ctor(this, &other); }
};

// src: RTTI (CombatPathDestinationFollowActor): copied by its copy constructor (which sets the vtable itself)
class __declspec(novtable) CombatPathDestinationFollowActor {
public:
    virtual ~CombatPathDestinationFollowActor();
    void* data[8];
    CombatPathDestinationFollowActor(const CombatPathDestinationFollowActor& other) { CombatPathDestinationFollowActor_ctor(this, &other); }
};

// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination {
public:
    virtual ~CombatPathT();
    CombatPathT(void* a, const Destination* destination, void* b) : Path(a, b), Request(), Destination(*destination) {}
    CombatPathT(void* a, const Request* request, const Destination* destination, void* b)
        : Path(a, b), Request(*request), Destination(*destination) {}
};

// src: RTTI (constructor of the CombatPathT whose vtables it stores)
template CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::CombatPathT(void*, const CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>*, const CombatPathDestinationLocation*, void*);
}   // namespace f4m_14110d990

// @f4 0x14110db00
// CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>::CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolic   combatpathingrequestgeneric.h:59
namespace f4m_14110db10 {
struct Object;
struct Arg2;

struct Member168_Object
{
	char data[0x98];
};

struct Object
{
	void** pVtable;
	char pad08[0x160];
	Member168_Object k168;
	unsigned __int64 u200;
	unsigned __int64 u208;
	unsigned __int64 u210;
};

struct Arg2
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
};

extern void* DAT_142d6ad88[];
void CombatPathingRequest_ctor();
void CombatPathingGoalPolicyFindAttackLocation_ctor(void*, unsigned __int64);

Object* CombatPathingRequestGeneric_ctor(Object* apThis, unsigned __int64 auiArg1, Arg2* apArg2)
{
	CombatPathingRequest_ctor();
	apThis->pVtable = DAT_142d6ad88;
	CombatPathingGoalPolicyFindAttackLocation_ctor(&apThis->k168, auiArg1);
	apThis->u200 = apArg2->u0;
	apThis->u208 = apArg2->u8;
	apThis->u210 = apArg2->u10;
	return apThis;
}
}   // namespace f4m_14110db10

// @f4 0x14110db70
// CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>::CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolic   combatpathingrequestgeneric.h:58
namespace f4m_14110db80 {
extern unsigned char DAT_142d6ad88[];
extern unsigned char DAT_1437d2868[];
extern unsigned char NiPoint3_ZERO[];
extern unsigned char DAT_145c08da4[];
extern unsigned char DAT_145c08da8[];
void CombatPathingRequest_ctor(void*);

void* CombatPathingRequestGeneric_ctor_2(__int64 a0)
{
    __int64 v1002;
    __int64 v1016;
    __int64 v1017;
    __int64 v1018;
    float v1019;
    float v1020;
    float v1021;
    float v1022;
    float v1023;
    float v1024;
    v1002 = (__int64)((__int64)(a0));
    CombatPathingRequest_ctor((void*)v1002);
    v1016 = (unsigned int)((unsigned int)0);
    v1017 = (__int64)((__int64)DAT_142d6ad88);
    *(__int64*)((char*)(v1002)) = (__int64)(v1017);
    (&*(__int64*)((char*)(v1002) + 408))[0] = (__int64)(v1016);
    *(__int64*)((char*)(v1002) + 416) = (__int64)(v1016);
    *(__int64*)((char*)(v1002) + 360) = (__int64)(v1016);
    *(__int64*)((char*)(v1002) + 400) = (__int64)(v1016);
    *(__int64*)((char*)(v1002) + 424) = (__int64)(v1016);
    *(__int64*)((char*)(v1002) + 432) = (__int64)(v1016);
    v1018 = (__int64)((__int64)DAT_1437d2868);
    v1019 = (float)((float)(*(float*)NiPoint3_ZERO));
    *(float*)((char*)(v1002) + 440) = (float)(v1019);
    v1020 = (float)((float)(*(float*)DAT_145c08da4));
    *(float*)((char*)(v1002) + 444) = (float)(v1020);
    v1021 = (float)((float)(*(float*)DAT_145c08da8));
    *(float*)((char*)(v1002) + 448) = (float)(v1021);
    v1022 = (float)((float)(*(float*)NiPoint3_ZERO));
    *(float*)((char*)(v1002) + 452) = (float)(v1022);
    v1023 = (float)((float)(*(float*)DAT_145c08da4));
    *(float*)((char*)(v1002) + 456) = (float)(v1023);
    v1024 = (float)((float)(*(float*)DAT_145c08da8));
    *(float*)((char*)(v1002) + 460) = (float)(v1024);
    (&*(__int64*)((char*)(v1002) + 488))[0] = (__int64)(v1018);
    *(__int64*)((char*)(v1002) + 476) = (__int64)(v1016);
    *(int*)((char*)(v1002) + 484) = (int)((unsigned int)(v1016));
    (&*(__int64*)((char*)(v1002) + 504))[0] = (__int64)(v1016);
    *(__int64*)((char*)(v1002) + 512) = (__int64)(v1016);
    *(__int64*)((char*)(v1002) + 520) = (__int64)(v1016);
    *(int*)((char*)(v1002) + 528) = (int)((int)65536);
    *(unsigned char*)((char*)(v1002) + 532) = (unsigned char)((unsigned char)(v1016));
    return (void*)v1002;
}
}   // namespace f4m_14110db80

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

// @f4 0x14110dce0
// CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextFindAttackLocation,CombatBehaviorContextBase> >::CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackbo
namespace f4m_14110dcf0 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// CombatStaticBlackboardMemberArray_ctor: construct the array allocator and base, then return it.
void* CombatStaticBlackboardMemberArray_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_14110dcf0

// @f4 0x14110dd30
// CombatBehaviorContextFindAttackLocation::CombatBehaviorContextFindAttackLocation
namespace f4m_14110dd40 {
void CombatStaticBlackboard_ctor(void* apThis);

void* CombatBehaviorContextFindAttackLocation_ctor(void* apThis)
{
	CombatStaticBlackboard_ctor(apThis);
	return apThis;
}
}   // namespace f4m_14110dd40

// @f4 0x14110dde0
// CombatBehaviorTreeFindAttackLocation::CombatBehaviorTreeFindAttackLocation   combatbehaviorfindattacklocation.cpp:54
namespace f4m_14110ddf0 {
// The behavior tree object constructed here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeFindAttackLocation {
    const void* const* vtable;
};

// vtable of CombatBehaviorTreeFindAttackLocation (src: RTTI)
extern const void* const DAT_142d6a8b8[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);

// src: RTTI + STRING "FindAttackLocation": constructor of CombatBehaviorTreeFindAttackLocation
CombatBehaviorTreeFindAttackLocation* ConstructCombatBehaviorTreeFindAttackLocation(CombatBehaviorTreeFindAttackLocation* tree)
{
    CombatBehaviorTree_ctor(tree, "FindAttackLocation");
    tree->vtable = DAT_142d6a8b8;
    return tree;
}
}   // namespace f4m_14110ddf0

// @f4 0x14110de10
// CombatPathingGoalPolicyFindAttackLocation::CombatPathingGoalPolicyFindAttackLocation
namespace f4m_14110de20 {
extern "C" void BSTScatterTableBase_ctor(void* self, uint32_t count);
extern "C" void BSTScatterTableBase_ForEachImpl(void* self, void** out);

struct RefCounted_14110de20 {
    uint8_t unk00[8];
    volatile long refCount;
};

struct RefCounted2_14110de20 {
    uint8_t unk00[0x28];
    volatile long refCount;
};

struct Cls_14110de20 {
    uint8_t unk00[0x10];
    uint16_t unk10;
    uint8_t unk12[6];
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint8_t unk24[4];
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    uint32_t unk50;
    uint32_t unk54;
    uint32_t unk58;
    uint32_t unk5c;
    uint32_t unk60;
    uint32_t unk64;
    uint8_t unk68[8];
    uint8_t unk70[0x10];
};

extern "C" Cls_14110de20* CombatPathingGoalPolicyFindAttackLocation_ctor(Cls_14110de20* self, Cls_14110de20* src)
{
    *reinterpret_cast<uint64_t*>(self->unk00) = *reinterpret_cast<uint64_t*>(src->unk00);
    *reinterpret_cast<uint64_t*>(self->unk00 + 8) = *reinterpret_cast<uint64_t*>(src->unk00 + 8);
    self->unk10 = src->unk10;
    self->unk18 = src->unk18;
    self->unk1c = src->unk1c;
    self->unk20 = src->unk20;
    self->unk28 = src->unk28;
    void* p28 = src->unk28;
    if (p28 != nullptr) {
        _InterlockedIncrement(&reinterpret_cast<RefCounted_14110de20*>(p28)->refCount);
    }
    self->unk28 = p28;
    self->unk30 = src->unk30;
    self->unk38 = src->unk38;
    self->unk40 = src->unk40;
    void* p40 = src->unk40;
    if (p40 != nullptr) {
        _InterlockedIncrement(&reinterpret_cast<RefCounted2_14110de20*>(p40)->refCount);
    }
    self->unk40 = p40;
    self->unk48 = src->unk48;
    void* p48 = src->unk48;
    if (p48 != nullptr) {
        _InterlockedIncrement(&reinterpret_cast<RefCounted2_14110de20*>(p48)->refCount);
    }
    self->unk48 = p48;
    self->unk50 = src->unk50;
    self->unk54 = src->unk54;
    self->unk58 = src->unk58;
    self->unk5c = src->unk5c;
    self->unk60 = src->unk60;
    self->unk64 = src->unk64;
    uint8_t* rdi = src->unk70;
    uint8_t* rbx = self->unk68;
    uint32_t count = *reinterpret_cast<uint32_t*>(rdi + 4) - *reinterpret_cast<uint32_t*>(rdi + 8);
    BSTScatterTableBase_ctor(rbx + 8, count);
    void* out = rbx;
    BSTScatterTableBase_ForEachImpl(rdi, &out);
    return self;
}
}   // namespace f4m_14110de20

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

// @f4 0x14110e1d0
// BSTArray<BSTTuple<BGSWorldLocation,float>,BSScrapArrayAllocator>::~BSTArray<BSTTuple<BGSWorldLocation,float>,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_14110e1e0 {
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

    void BSTArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_14110e1e0

// @f4 0x14110e290
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,CombatNavmeshSearchNode,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:1024
namespace f4m_14110e2a0 {
extern "C" {
void BSTScatterTableKernel_NoOpFunctor(void* entry, void* val);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
extern uint32_t DAT_1438cce00;
extern uint32_t DAT_1438cc980;
}

void BSTScatterTableBase_dtor(uint8_t* self)
{
    uint8_t* entries = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (entries) {
        uint32_t count = *reinterpret_cast<uint32_t*>(self + 4);
        while (count) {
            --count;
            if (*reinterpret_cast<void**>(entries + 48)) {
                BSTScatterTableKernel_NoOpFunctor(entries, entries + 8);
                *reinterpret_cast<void**>(entries + 48) = nullptr;
            }
            entries += 56;
        }
        void* buf = *reinterpret_cast<void**>(self + 0x20);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, buf, 0);
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    } else {
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    }
}
}   // namespace f4m_14110e2a0

// @f4 0x14110e3b0
// CombatBehaviorContext<CombatBehaviorContextFindAttackLocation>::~CombatBehaviorContext<CombatBehaviorContextFindAttackLocation>
namespace f4m_14110e3c0 {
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
}   // namespace f4m_14110e3c0

// @f4 0x14110e410
// CombatBehaviorStaticBlackboard<CombatBehaviorContextFindAttackLocation,CombatBehaviorContextBase>::~CombatBehaviorStaticBlackboard<CombatBehaviorContextFindAttackLocation,CombatBehaviorContextBase>
namespace f4m_14110e420 {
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
}   // namespace f4m_14110e420

// @f4 0x14110e520
// CombatNavmeshSearchT<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::~CombatNavmeshSearchT<CombatPathingGoalPolicyFindAttackLocation,Com
namespace f4m_14110e530 {
extern uint64_t DAT_145ac6198;

void CombatPathingGoalPolicyFindAttackLocation_dtor(void*);
void CombatNavmeshSearch_dtor(void*);

void CombatNavmeshSearchT_dtor(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x1d0;
    CombatPathingGoalPolicyFindAttackLocation_dtor(adjustedPtr);
    CombatNavmeshSearch_dtor(apArg1);
}
}   // namespace f4m_14110e530

// @f4 0x14110e550
// CombatNavmeshSearchT<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>::~CombatNavmeshSearchT<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>
namespace f4m_14110e560 {
extern uint64_t DAT_145ac6198;

void CombatPathingGoalPolicyFindAttackLocation_dtor(void*);
void CombatNavmeshSearch_dtor(void*);

void CombatNavmeshSearchT_dtor_2(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x1d0;
    CombatPathingGoalPolicyFindAttackLocation_dtor(adjustedPtr);
    CombatNavmeshSearch_dtor(apArg1);
}
}   // namespace f4m_14110e560

// @f4 0x14110e580
// CombatNavmeshSearchTunnel<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>::~CombatNavmeshSearchTunnel<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicySt
namespace f4m_14110e590 {
extern uint64_t DAT_145ac6198;

void CombatPathingGoalPolicyFindAttackLocation_dtor(void*);
void CombatNavmeshSearch_dtor(void*);

void CombatNavmeshSearchTunnel_dtor(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x1d0;
    CombatPathingGoalPolicyFindAttackLocation_dtor(adjustedPtr);
    CombatNavmeshSearch_dtor(apArg1);
}
}   // namespace f4m_14110e590

// @f4 0x14110e5b0
// CombatPathBuilderT<CombatPathBuilderOpen,CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>::~CombatPathBuilderT<CombatPathBuilderOpen,CombatPathingGoalPolicyFindAttackLocati
namespace f4m_14110e5c0 {
void CombatRayCastPath_dtor(void*);
void CombatPathBuilder_dtor(void*);

void CombatPathBuilderT_dtor(void* apArg1)
{
    CombatRayCastPath_dtor(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x80));
    CombatPathBuilder_dtor(apArg1);
}
}   // namespace f4m_14110e5c0

// @f4 0x14110e5f0
// CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>::~CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStan
namespace f4m_14110e600 {
extern "C" void CombatPathingGoalPolicyFindAttackLocation_dtor(void* self);

struct RefCounted_14110e600 {
    void** vtable;
    volatile long refCount;
};

extern "C" void CombatPathRequestGeneric_dtor(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    CombatPathingGoalPolicyFindAttackLocation_dtor(p + 8);
    RefCounted_14110e600* obj = *reinterpret_cast<RefCounted_14110e600**>(p);
    if (obj != nullptr) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            void** vtable = obj->vtable;
            typedef void (*DeletingDtor)(RefCounted_14110e600*, int);
            DeletingDtor fn = reinterpret_cast<DeletingDtor>(vtable[0]);
            fn(obj, 1);
        }
    }
}
}   // namespace f4m_14110e600

// @f4 0x14110e630
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::~CombatPathT<Comb   combatpath.h:257
namespace f4m_14110e640 {
uint64_t CombatPathingGoalPolicyFindAttackLocation_dtor(uint64_t);
uint64_t CombatSharedPathT_dtor(uint64_t);
class DispatchInterface14110e640_48 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
uint64_t CombatPath_Fail();

extern unsigned char DAT_142d6b128[];

uint64_t CombatPathT_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d6b128);
    const uint32_t value191 = *reinterpret_cast<const uint32_t*>(arg1 + 0x14);
    if (!((value191 - 1) > 3)) {
        CombatPath_Fail();
    }
    CombatPathingGoalPolicyFindAttackLocation_dtor(arg1 + 0xd8);
    const uint64_t value461 = *reinterpret_cast<const uint64_t*>(arg1 + 0xd0);
    if (!(value461 == 0)) {
        const uint32_t atomicValue581 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value461 + 0x8)->fetch_sub(1) - 1);
        if (!(atomicValue581 != 0)) {
            const uint64_t value641 = *reinterpret_cast<const uint64_t*>(value461);
            reinterpret_cast<DispatchInterface14110e640_48*>(value461)->Invoke(1);
        }
    }
    return CombatSharedPathT_dtor(arg1);
}
}   // namespace f4m_14110e640

// @f4 0x14110e690
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::~CombatPathT<CombatShare   combatpath.h:257
namespace f4m_14110e6a0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object that deletes itself through its first virtual (the deleting destructor, flag 1 = free
// the memory) when the count at +8 reaches zero.
class DeletedRefObject
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

// The request's goal policy (class named from the request type in the vtable's RTTI name); its teardown is CombatPathingGoalPolicyFindAttackLocation_dtor.
struct CombatPathingGoalPolicyFindAttackLocation
{
	uint64_t unk00;  // 00

	void CombatPathingGoalPolicyFindAttackLocation_dtor();
};

// The class's vtable. src: RTTI (??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@6B@
// at DAT_142d6b028, the vtable this teardown installs).
extern const void* DAT_142d6b028;

// A combat path (shared path, FindAttackLocation request, Location destination): the shared-path base part (torn down by CombatSharedPathT_dtor_2)
// up to +0x98, then the request: its reference-counted pointer and its goal policy.
struct CombatPathFindAttackLocation0e6a0
{
	const void*  m_vtable;  // 00
	uint64_t     unk08;     // 08
	unsigned int unk10;     // 10
	unsigned int m_state;   // 14
	uint64_t unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;  // 18-57
	uint64_t unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90;  // 58-97
	NiPointer<DeletedRefObject> m_request;  // 98
	CombatPathingGoalPolicyFindAttackLocation m_goalPolicy;  // A0  (the request's goal policy; its teardown CombatPathingGoalPolicyFindAttackLocation_dtor)

	void CombatPathT_dtor_2();
	void CombatPath_Fail();
	void CombatSharedPathT_dtor_2();
};

// The destructor written out: installs the class's vtable, finishes the path when its state is 1 to 4, tears down the
// goal policy at +0xa0, releases the pointer at +0x98, then the base part's teardown.
void CombatPathFindAttackLocation0e6a0::CombatPathT_dtor_2()
{
	m_vtable = &DAT_142d6b028;
	if (m_state - 1 <= 3) {
		CombatPath_Fail();
	}
	m_goalPolicy.CombatPathingGoalPolicyFindAttackLocation_dtor();
	m_request.Release();
	CombatSharedPathT_dtor_2();
}
}   // namespace f4m_14110e6a0

// @f4 0x14110e6f0
// CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::~CombatPathT<CombatCoveredPath,Comba   combatpath.h:257
namespace f4m_14110e700 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object that deletes itself through its first virtual (the deleting destructor, flag 1 = free
// the memory) when the count at +8 reaches zero.
class DeletedRefObject
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

// The base part's class: only its virtual destructor is used here.
class CombatCoveredPath
{
public:
	virtual ~CombatCoveredPath();
};

// The request's goal policy (class named from the request type in the vtable's RTTI name); its teardown is CombatPathingGoalPolicyFindAttackLocation_dtor.
struct CombatPathingGoalPolicyFindAttackLocation
{
	uint64_t unk00;  // 00

	void CombatPathingGoalPolicyFindAttackLocation_dtor();
};

// The class's vtable. src: RTTI (??_7?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@6B@
// at DAT_142d6af28, the vtable this teardown installs).
extern const void* DAT_142d6af28;

// A combat path (covered path, FindAttackLocation request, Location destination): the CombatCoveredPath base part (destroyed by ~CombatCoveredPath)
// up to +0x78, then the request: its reference-counted pointer and its goal policy.
struct CombatPathFindAttackLocation0e700
{
	const void*  m_vtable;  // 00
	uint64_t     unk08;     // 08
	unsigned int unk10;     // 10
	unsigned int m_state;   // 14
	uint64_t unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;  // 18-57
	uint64_t unk58, unk60, unk68, unk70;  // 58-77
	NiPointer<DeletedRefObject> m_request;  // 78
	CombatPathingGoalPolicyFindAttackLocation m_goalPolicy;  // 80  (the request's goal policy; its teardown CombatPathingGoalPolicyFindAttackLocation_dtor)

	void CombatPathT_dtor_3();
	void CombatPath_Fail();
};

// The destructor written out: installs the class's vtable, finishes the path when its state is 1 to 4, tears down the
// goal policy at +0x80, releases the pointer at +0x78, then the base part's teardown.
void CombatPathFindAttackLocation0e700::CombatPathT_dtor_3()
{
	m_vtable = &DAT_142d6af28;
	if (m_state - 1 <= 3) {
		CombatPath_Fail();
	}
	m_goalPolicy.CombatPathingGoalPolicyFindAttackLocation_dtor();
	m_request.Release();
	reinterpret_cast<CombatCoveredPath*>(this)->CombatCoveredPath::~CombatCoveredPath();
}
}   // namespace f4m_14110e700

// @f4 0x14110e750
// CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::~CombatPathT<CombatPath,CombatPathRequestGe   combatpath.h:257
namespace f4m_14110e760 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object that deletes itself through its first virtual (the deleting destructor, flag 1 = free
// the memory) when the count at +8 reaches zero.
class DeletedRefObject
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

// The request's goal policy (class named from the request type in the vtable's RTTI name); its teardown is CombatPathingGoalPolicyFindAttackLocation_dtor.
struct CombatPathingGoalPolicyFindAttackLocation
{
	uint64_t unk00;  // 00

	void CombatPathingGoalPolicyFindAttackLocation_dtor();
};

// The class's vtable. src: RTTI (??_7?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@6B@
// at DAT_142d6ae28, the vtable this teardown installs).
extern const void* DAT_142d6ae28;

// A combat path (plain path, FindAttackLocation request, Location destination): the path base part (torn down by CombatPath_dtor)
// up to +0x40, then the request: its reference-counted pointer and its goal policy.
struct CombatPathFindAttackLocation0e760
{
	const void*  m_vtable;  // 00
	uint64_t     unk08;     // 08
	unsigned int unk10;     // 10
	unsigned int m_state;   // 14
	uint64_t unk18, unk20, unk28, unk30, unk38;  // 18-3F
	NiPointer<DeletedRefObject> m_request;  // 40
	CombatPathingGoalPolicyFindAttackLocation m_goalPolicy;  // 48  (the request's goal policy; its teardown CombatPathingGoalPolicyFindAttackLocation_dtor)

	void CombatPathT_dtor_4();
	void CombatPath_Fail();
	void CombatPath_dtor();
};

// The destructor written out: installs the class's vtable, finishes the path when its state is 1 to 4, tears down the
// goal policy at +0x48, releases the pointer at +0x40, then the base part's teardown.
void CombatPathFindAttackLocation0e760::CombatPathT_dtor_4()
{
	m_vtable = &DAT_142d6ae28;
	if (m_state - 1 <= 3) {
		CombatPath_Fail();
	}
	m_goalPolicy.CombatPathingGoalPolicyFindAttackLocation_dtor();
	m_request.Release();
	CombatPath_dtor();
}
}   // namespace f4m_14110e760

// @f4 0x14110e7b0
// CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>::~CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPoli
namespace f4m_14110e7c0 {
// CombatPathingRequestGeneric_dtor: runs CombatPathingGoalPolicyFindAttackLocation_dtor on its part at +0x168, then CombatPathingRequest_dtor on itself.
// src: reasoned (name unknown)
struct Inner_14110e7c0 {
    uint64_t unk00;  // 00

    void CombatPathingGoalPolicyFindAttackLocation_dtor();
};

struct Object_14110e7c0 {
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
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    Inner_14110e7c0 part;  // 168

    void CombatPathingRequest_dtor();
    void CombatPathingRequestGeneric_dtor();
};

void Object_14110e7c0::CombatPathingRequestGeneric_dtor()
{
    part.CombatPathingGoalPolicyFindAttackLocation_dtor();
    CombatPathingRequest_dtor();
}
}   // namespace f4m_14110e7c0

// @f4 0x14110e7e0
// CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextFindAttackLocation,CombatBehaviorContextBase> >::~CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehavio   combatblackboard.inl:601
namespace f4m_14110e7f0 {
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
}   // namespace f4m_14110e7f0

// @f4 0x14110e840
// CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextFindAttackLocation,CombatBehaviorContextBase> >::~CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackb
namespace f4m_14110e850 {
// The same machine code as BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>::~BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>(void) (0x140010ad0); the declarations below are named after that copy's types.

struct BGSProcedureBase_ParameterArray_Parameter;  // BGSProcedureBase::ParameterArray::Parameter
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSProcedureBase::ParameterArray::Parameter, BSTArrayHeapAllocator>
struct BGSProcedureBase_ParameterArray_ParameterArray : BSTArrayHeapAllocator, BSTArrayBase {
    void CombatStaticBlackboardMemberArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSProcedureBase_ParameterArray_ParameterArray::CombatStaticBlackboardMemberArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_14110e850

// @f4 0x14110e880
// CombatBehaviorContextFindAttackLocation::~CombatBehaviorContextFindAttackLocation
namespace f4m_14110e890 {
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

void CombatBehaviorContextFindAttackLocation_dtor(void* object) {
    PointerArray* children = BSTSingletonImplicit_QInstance(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace f4m_14110e890

// @f4 0x14110e900
// CombatBehaviorFindAttackLocation::~CombatBehaviorFindAttackLocation
namespace f4m_14110e910 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// Two reference-counted pointers; CombatBehaviorFindAttackLocation_dtor releases both, the second first.
struct PointerPair
{
	NiPointer<NiRefObject> m_first;   // 00
	NiPointer<NiRefObject> m_second;  // 08

	void CombatBehaviorFindAttackLocation_dtor();
};

void PointerPair::CombatBehaviorFindAttackLocation_dtor()
{
	m_second.Release();
	m_first.Release();
}
}   // namespace f4m_14110e910

// @f4 0x14110e970
// CombatBehaviorFindLateralAttackLocation::~CombatBehaviorFindLateralAttackLocation
namespace f4m_14110e980 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// Two reference-counted pointers; CombatBehaviorFindLateralAttackLocation_dtor releases both, the second first.
struct RefPointerPair
{
	NiPointer<NiRefObject> m_first;   // 00
	NiPointer<NiRefObject> m_second;  // 08

	void CombatBehaviorFindLateralAttackLocation_dtor();
};

void RefPointerPair::CombatBehaviorFindLateralAttackLocation_dtor()
{
	m_second.Release();
	m_first.Release();
}
}   // namespace f4m_14110e980

// @f4 0x14110e9d0
// CombatPathingGoalPolicyFindAttackLocation::~CombatPathingGoalPolicyFindAttackLocation
namespace f4m_14110e9e0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	void IncRefCount() { _InterlockedIncrement(&m_refCount); }

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	NiPointer& operator=(T* a_object)
	{
		T* old = m_object;
		if (old != a_object) {
			if (a_object) {
				a_object->IncRefCount();
			}
			m_object = a_object;
			if (old) {
				old->DecRefCount();
			}
		}
		return *this;
	}

	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A handle-counted object: the low ten bits of the count at +8 are the references.
struct HandleCountedObject
{
	virtual ~HandleCountedObject();
	virtual void DeleteThis();

	void DecRefCount()
	{
		if ((_InterlockedDecrement(&m_refCount) & 0x3FF) == 0) {
			DeleteThis();
		}
	}

	volatile long m_refCount;  // 08
};

// The object such a pointer holds; its handle-counted base sits at +0x20.
struct HandleOwnerBase
{
	virtual ~HandleOwnerBase();

	void* m_unk08;  // 08
	void* m_unk10;  // 10
	void* m_unk18;  // 18
};

struct HandleOwner : HandleOwnerBase, HandleCountedObject
{
};

// A counted pointer to such an object.
struct HandlePointer
{
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	HandleOwner* m_object;
};

struct TailMember;

void BSTScatterTableBase_dtor(TailMember* a_member);

struct TailMember
{
	void* m_unk00;  // 00
};

// Teardown: the member at +0x70, then the two handle pointers and the object pointer, last to first.
struct HandleSet
{
	void*                  m_unk00;   // 00
	void*                  m_unk08;   // 08
	void*                  m_unk10;   // 10
	void*                  m_unk18;   // 18
	void*                  m_unk20;   // 20
	NiPointer<NiRefObject> m_object;  // 28
	void*                  m_unk30;   // 30
	void*                  m_unk38;   // 38
	HandlePointer          m_first;   // 40
	HandlePointer          m_second;  // 48
	void*                  m_unk50;   // 50
	void*                  m_unk58;   // 58
	void*                  m_unk60;   // 60
	void*                  m_unk68;   // 68
	TailMember             m_tail;    // 70

	void CombatPathingGoalPolicyFindAttackLocation_dtor();
};

void HandleSet::CombatPathingGoalPolicyFindAttackLocation_dtor()
{
	BSTScatterTableBase_dtor(&m_tail);
	m_second.Release();
	m_first.Release();
	m_object.Release();
}
}   // namespace f4m_14110e9e0

// @f4 0x14110ea60
// NiPointer<CombatAimController>::operator=   nismartpointer.h:143
namespace f4m_14110ea70 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_op_assign(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace f4m_14110ea70

// @f4 0x14110eae0
// BSTHashMapBase<BSTHashMapTraits<unsigned int,CombatNavmeshSearchNode,BSTDefaultScatterTable<unsigned int,CombatNavmeshSearchNode> > >::CopyKV<BSTHashMapTraits<unsigned int,CombatNavmeshSearchNode,BSTD   bsthashmap.h:435
namespace f4m_14110eaf0 {
void BSTScatterTableBase_SetAtImpl_4(void*);

int BSTHashMapBase_CopyKV_op_call(void* apArg1)
{
    void* v1 = *(void**)apArg1;
    v1 = (void*)((uintptr_t)v1 + 8);
    BSTScatterTableBase_SetAtImpl_4(v1);
    return 1;
}
}   // namespace f4m_14110eaf0

// @f4 0x14110eb60
// AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLoc
namespace f4m_14110eb70 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationLocation;

class CombatPathingGoalPolicyFindAttackLocation;

class CombatPathingSearchPolicyStandard;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>> : public AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14110eb70

// @f4 0x14110ebb0
// AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>
namespace f4m_14110ebc0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationLocation;

class CombatPathingGoalPolicyFindAttackLocation;

class CombatPathingSearchPolicyStandard;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>> : public AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14110ebc0

// @f4 0x14110ec00
// AutoRegisterCombatObject<CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation> >::`scalar d
namespace f4m_14110ec10 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationLocation;

class CombatPathingGoalPolicyFindAttackLocation;

class CombatPathingSearchPolicyStandard;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>> : public AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14110ec10

// @f4 0x14110ec50
// AutoRegisterCombatObject<CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation> >::`scalar deleting
namespace f4m_14110ec60 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationLocation;

class CombatPathingGoalPolicyFindAttackLocation;

class CombatPathingSearchPolicyStandard;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>> : public AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14110ec60

// @f4 0x14110eca0
// AutoRegisterCombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard,CombatPathDestinationLocation>::`scalar deleting destructor'
namespace f4m_14110ecb0 {
extern const void* const DAT_142d096b8[];
extern const void* const DAT_142c69d00[];
extern const void* const DAT_142c69d18[];
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI AutoRegisterCombatPathingRequestGenericOfCombatPathingGoalPolicyFindAttackLocation; REASONED destroys the object and conditionally releases its storage.
void* DeleteAutoRegisterCombatPathingRequestGenericOfCombatPathingGoalPolicyFindAttackLocation(void* object, uint32_t flags) {
    auto vtables = static_cast<const void* const**>(object);
    vtables[5] = DAT_142d096b8;
    vtables[4] = DAT_142d096b8;
    vtables[3] = DAT_142d096b8;
    vtables[2] = DAT_142d096b8;
    vtables[1] = DAT_142c69d00;
    vtables[0] = DAT_142c69d18;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14110ecb0

// @f4 0x14110ed20
// AutoRegisterCombatPathingRequestGenericPath<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard,CombatPathDestinationLocation>::`scalar deleting destructor'
namespace f4m_14110ed30 {
extern const void* const DAT_142d096b8[];
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI AutoRegisterCombatPathingRequestGenericPathOfCombatPathingGoalPolicyFindAttackLocation; REASONED destroys the object and conditionally releases its storage.
void* DeleteAutoRegisterCombatPathingRequestGenericPathOfCombatPathingGoalPolicyFindAttackLocation(void* object, uint32_t flags) {
    auto vtables = static_cast<const void* const**>(object);
    vtables[3] = DAT_142d096b8;
    vtables[2] = DAT_142d096b8;
    vtables[1] = DAT_142d096b8;
    vtables[0] = DAT_142d096b8;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14110ed30

// @f4 0x14110ed80
// AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation
namespace f4m_14110ed90 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationLocation;

class CombatPathingGoalPolicyFindAttackLocation;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14110ed90

// @f4 0x14110edd0
// AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>,BSTCr
namespace f4m_14110ede0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationLocation;

class CombatPathingGoalPolicyFindAttackLocation;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14110ede0

// @f4 0x14110ee20
// AutoRegisterCreator<CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>,BSTCreateFactoryM
namespace f4m_14110ee30 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationLocation;

class CombatPathingGoalPolicyFindAttackLocation;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14110ee30

// @f4 0x14110ee70
// AutoRegisterCreator<CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>,BSTCreateFactoryManager<
namespace f4m_14110ee80 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationLocation;

class CombatPathingGoalPolicyFindAttackLocation;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14110ee80

// @f4 0x14110eec0
// AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::`scalar deleti
namespace f4m_14110eed0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSPathingRequest;

class CombatPathingGoalPolicyFindAttackLocation;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, int T1> class BSTSmartPointerPathingFactoryManager;

template <class T0, class T1> class CombatPathingRequestGeneric;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VBSPathingRequest@@@@)
template <>
struct IBSTCreator<BSPathingRequest> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VBSPathingRequest@@@@)
template <>
struct BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest> : public IBSTCreator<BSPathingRequest> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VBSPathingRequest@@@@V?$BSTSmartPointerPathingFactoryManager@VBSPathingRequest@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>> : public BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@V?$BSTSmartPointerPathingFactoryManager@VBSPathingRequest@@$0EA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14110eed0

// @f4 0x14110ef10
// AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathD
namespace f4m_14110ef20 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationLocation;

class CombatPathingGoalPolicyFindAttackLocation;

class CombatPathingSearchPolicyStandard;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14110ef20

// @f4 0x14110ef60
// AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinat
namespace f4m_14110ef70 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationLocation;

class CombatPathingGoalPolicyFindAttackLocation;

class CombatPathingSearchPolicyStandard;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14110ef70

// @f4 0x14110efb0
// AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>
namespace f4m_14110efc0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationLocation;

class CombatPathingGoalPolicyFindAttackLocation;

class CombatPathingSearchPolicyStandard;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14110efc0

// @f4 0x14110f000
// AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>,Combat
namespace f4m_14110f010 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationLocation;

class CombatPathingGoalPolicyFindAttackLocation;

class CombatPathingSearchPolicyStandard;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14110f010

// @f4 0x14110f050
// AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,BSPathingRequest>,BSTSmartPointerPathingFactoryManager<BS
namespace f4m_14110f060 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSPathingRequest;

class CombatPathingGoalPolicyFindAttackLocation;

class CombatPathingSearchPolicyStandard;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, int T1> class BSTSmartPointerPathingFactoryManager;

template <class T0, class T1> class CombatPathingRequestGeneric;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VBSPathingRequest@@@@)
template <>
struct IBSTCreator<BSPathingRequest> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VBSPathingRequest@@@@)
template <>
struct BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest> : public IBSTCreator<BSPathingRequest> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VBSPathingRequest@@@@V?$BSTSmartPointerPathingFactoryManager@VBSPathingRequest@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>> : public BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14110f060

// @f4 0x14110f0a0
// AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathingRequestBuilder>::`scalar deleting destructor'
namespace f4m_14110f0b0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatPathingGoalPolicyFindAttackLocation;

class CombatPathingSearchPolicyStandard;

template <class T0, class T1> class AutoRegisterPathBuilderFactory;

template <class T0, class T1> class CombatPathingRequestGeneric;

// src: RTTI (.?AVIPathBuilderFactoryBase@@)
class IPathBuilderFactoryBase {
public:
    virtual ~IPathBuilderFactoryBase() {}
};

// src: RTTI (.?AVCombatPathingRequestBuilder@@)
class CombatPathingRequestBuilder : public IPathBuilderFactoryBase {
public:
    virtual ~CombatPathingRequestBuilder() {}
};

// src: RTTI (.?AV?$AutoRegisterPathBuilderFactory@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathingRequestBuilder@@@@)
template <>
class AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathingRequestBuilder> : public CombatPathingRequestBuilder {
public:
    virtual ~AutoRegisterPathBuilderFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathingRequestBuilder>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathingRequestBuilder>* object, unsigned int flags)
{
    object->AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathingRequestBuilder>::~AutoRegisterPathBuilderFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14110f0b0

// @f4 0x14110f0f0
// AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,BSPathingRequest,64>::`scalar deleting destructor'
namespace f4m_14110f100 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSPathingRequest;

class CombatPathingGoalPolicyFindAttackLocation;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class T0, class T1, int T2> struct AutoRegisterSmartPtrDerivedPathingType;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, int T1> class BSTSmartPointerPathingFactoryManager;

template <class T0, class T1> class CombatPathingRequestGeneric;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VBSPathingRequest@@@@)
template <>
struct IBSTCreator<BSPathingRequest> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VBSPathingRequest@@@@)
template <>
struct BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest> : public IBSTCreator<BSPathingRequest> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VBSPathingRequest@@@@V?$BSTSmartPointerPathingFactoryManager@VBSPathingRequest@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>> : public BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@V?$BSTSmartPointerPathingFactoryManager@VBSPathingRequest@@$0EA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AU?$AutoRegisterSmartPtrDerivedPathingType@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VBSPathingRequest@@$0EA@@@)
template <>
struct AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest, 64> : public AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>> {
public:
    virtual ~AutoRegisterSmartPtrDerivedPathingType() {}
};

// src: RTTI (slot 0 of AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest, 64>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest, 64>* object, unsigned int flags)
{
    object->AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest, 64>::~AutoRegisterSmartPtrDerivedPathingType();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14110f100

// @f4 0x14110f140
// BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>,
namespace f4m_14110f150 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationLocation;

class CombatPathingGoalPolicyFindAttackLocation;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14110f150

// @f4 0x14110f190
// BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>,CombatO
namespace f4m_14110f1a0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationLocation;

class CombatPathingGoalPolicyFindAttackLocation;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14110f1a0

// @f4 0x14110f1e0
// BSTDerivedCreator<CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>,CombatObjectBase>::
namespace f4m_14110f1f0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationLocation;

class CombatPathingGoalPolicyFindAttackLocation;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14110f1f0

// @f4 0x14110f230
// BSTDerivedCreator<CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>,CombatObjectBase>::`scalar
namespace f4m_14110f240 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationLocation;

class CombatPathingGoalPolicyFindAttackLocation;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14110f240

// @f4 0x14110f280
// BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,BSPathingRequest>::`scalar deleting destructor'
namespace f4m_14110f290 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSPathingRequest;

class CombatPathingGoalPolicyFindAttackLocation;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathingRequestGeneric;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VBSPathingRequest@@@@)
template <>
struct IBSTCreator<BSPathingRequest> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VBSPathingRequest@@@@)
template <>
struct BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest> : public IBSTCreator<BSPathingRequest> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14110f290

// @f4 0x14110f2d0
// BSTScatterTableEntry<unsigned int,CombatNavmeshSearchNode,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_14110f2e0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_destructor(void** self, uint32_t flags) {
    self[6] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14110f2e0

// @f4 0x14110f320
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextFindAttackLocation>::`scalar deleting destructor'
namespace f4m_14110f330 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorContextFindAttackLocation;

template <class T> class CombatBehaviorTreeCreateContextNode;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeCreateContextNode<CombatBehaviorContextFindAttackLocation>* object);  // CombatBehaviorTreeCreateContextNode<CombatBehaviorContextFindAttackLocation>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeCreateContextNode<CombatBehaviorContextFindAttackLocation>'s vtable, .?AV?$CombatBehaviorTreeCreateContextNode@VCombatBehaviorContextFindAttackLocation@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeCreateContextNode<CombatBehaviorContextFindAttackLocation>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14110f330

// @f4 0x14110f380
// CombatBehaviorTreeNodeObject2<CombatBehaviorSetBlackboardData,CombatBlackboardKey<AITimeStamp> *,CombatBehaviorExpression<CombatBehaviorFunc<float (__cdecl*)(void)> > >::`scalar deleting destructor'
namespace f4m_14110f390 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class AITimeStamp;

class CombatBehaviorSetBlackboardData;

template <class T> class CombatBehaviorExpression;

template <class T> class CombatBehaviorFunc;

template <class T0, class T1, class T2> class CombatBehaviorTreeNodeObject2;

template <class T> class CombatBlackboardKey;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject2<CombatBehaviorSetBlackboardData, CombatBlackboardKey<AITimeStamp>*, CombatBehaviorExpression<CombatBehaviorFunc<float (*)()>>>* object);  // CombatBehaviorTreeNodeObject2<CombatBehaviorSetBlackboardData, CombatBlackboardKey<AITimeStamp>*, CombatBehaviorExpression<CombatBehaviorFunc<float (*)()>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject2<CombatBehaviorSetBlackboardData, CombatBlackboardKey<AITimeStamp>*, CombatBehaviorExpression<CombatBehaviorFunc<float (*)()>>>'s vtable, .?AV?$CombatBehaviorTreeNodeObject2@VCombatBehaviorSetBlackboardData@@PEAV?$CombatBlackboardKey@VAITimeStamp@@@@V?$CombatBehaviorExpression@V?$CombatBehaviorFunc@P6AMXZ@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject2<CombatBehaviorSetBlackboardData, CombatBlackboardKey<AITimeStamp>*, CombatBehaviorExpression<CombatBehaviorFunc<float (*)()>>>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14110f390

// @f4 0x14110f3e0
// CombatBehaviorTreeNodeObject<CombatBehaviorFindAllyAttackLocation>::`scalar deleting destructor'
namespace f4m_14110f3f0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorFindAllyAttackLocation;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorFindAllyAttackLocation>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorFindAllyAttackLocation>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorFindAllyAttackLocation>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorFindAllyAttackLocation@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorFindAllyAttackLocation>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14110f3f0

// @f4 0x14110f440
// CombatBehaviorTreeNodeObject<CombatBehaviorFindAttackLocation>::`scalar deleting destructor'
namespace f4m_14110f450 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorFindAttackLocation;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorFindAttackLocation>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorFindAttackLocation>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorFindAttackLocation>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorFindAttackLocation@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorFindAttackLocation>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14110f450

// @f4 0x14110f4a0
// CombatBehaviorTreeNodeObject<CombatBehaviorFindHoldPositionAttackLocation>::`scalar deleting destructor'
namespace f4m_14110f4b0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorFindHoldPositionAttackLocation;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorFindHoldPositionAttackLocation>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorFindHoldPositionAttackLocation>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorFindHoldPositionAttackLocation>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorFindHoldPositionAttackLocation@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorFindHoldPositionAttackLocation>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14110f4b0

// @f4 0x14110f500
// CombatBehaviorTreeNodeObject<CombatBehaviorFindLateralAttackLocation>::`scalar deleting destructor'
namespace f4m_14110f510 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorFindLateralAttackLocation;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorFindLateralAttackLocation>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorFindLateralAttackLocation>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorFindLateralAttackLocation>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorFindLateralAttackLocation@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorFindLateralAttackLocation>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14110f510

// @f4 0x14110f560
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindAllyAttackLocation>::`scalar deleting destructor'
namespace f4m_14110f570 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorFindAllyAttackLocation;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindAllyAttackLocation>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindAllyAttackLocation>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindAllyAttackLocation>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorFindAllyAttackLocation@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindAllyAttackLocation>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14110f570

// @f4 0x14110f5c0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindAttackLocation>::`scalar deleting destructor'
namespace f4m_14110f5d0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorFindAttackLocation;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindAttackLocation>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindAttackLocation>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindAttackLocation>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorFindAttackLocation@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindAttackLocation>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14110f5d0

// @f4 0x14110f620
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindHoldPositionAttackLocation>::`scalar deleting destructor'
namespace f4m_14110f630 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorFindHoldPositionAttackLocation;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindHoldPositionAttackLocation>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindHoldPositionAttackLocation>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindHoldPositionAttackLocation>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorFindHoldPositionAttackLocation@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindHoldPositionAttackLocation>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14110f630

// @f4 0x14110f680
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindLateralAttackLocation>::`scalar deleting destructor'
namespace f4m_14110f690 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorFindLateralAttackLocation;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindLateralAttackLocation>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindLateralAttackLocation>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindLateralAttackLocation>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorFindLateralAttackLocation@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindLateralAttackLocation>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14110f690

// @f4 0x14110f6e0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorSetBlackboardData>::`scalar deleting destructor'
namespace f4m_14110f6f0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorSetBlackboardData;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorSetBlackboardData>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorSetBlackboardData>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorSetBlackboardData>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorSetBlackboardData@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorSetBlackboardData>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14110f6f0

// @f4 0x14110f740
// CombatNavmeshSearchT<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::`scalar deleting destructor'
namespace f4m_14110f750 {
// Deleting destructor: destroys the member at +0x1D0, runs the base destructor and, when bit 0 of the flags is set,
// frees the object to the game heap; returns the object.

struct MemoryManager
{
	void MemoryManager_UpdateInitState(int32_t* a_state);
	void MemoryManager_Deallocate(void* a_memory, bool a_aligned);
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

struct Member1D0
{
	void CombatPathingGoalPolicyFindAttackLocation_dtor();
};

struct Object14110f750
{
	Object14110f750* CombatNavmeshSearchT_scalar_deleting_destructor(uint32_t a_flags);
	void CombatNavmeshSearch_dtor();

	uint64_t unk000;  // 000
	uint64_t unk008;  // 008
	uint64_t unk010;  // 010
	uint64_t unk018;  // 018
	uint64_t unk020;  // 020
	uint64_t unk028;  // 028
	uint64_t unk030;  // 030
	uint64_t unk038;  // 038
	uint64_t unk040;  // 040
	uint64_t unk048;  // 048
	uint64_t unk050;  // 050
	uint64_t unk058;  // 058
	uint64_t unk060;  // 060
	uint64_t unk068;  // 068
	uint64_t unk070;  // 070
	uint64_t unk078;  // 078
	uint64_t unk080;  // 080
	uint64_t unk088;  // 088
	uint64_t unk090;  // 090
	uint64_t unk098;  // 098
	uint64_t unk0A0;  // 0A0
	uint64_t unk0A8;  // 0A8
	uint64_t unk0B0;  // 0B0
	uint64_t unk0B8;  // 0B8
	uint64_t unk0C0;  // 0C0
	uint64_t unk0C8;  // 0C8
	uint64_t unk0D0;  // 0D0
	uint64_t unk0D8;  // 0D8
	uint64_t unk0E0;  // 0E0
	uint64_t unk0E8;  // 0E8
	uint64_t unk0F0;  // 0F0
	uint64_t unk0F8;  // 0F8
	uint64_t unk100;  // 100
	uint64_t unk108;  // 108
	uint64_t unk110;  // 110
	uint64_t unk118;  // 118
	uint64_t unk120;  // 120
	uint64_t unk128;  // 128
	uint64_t unk130;  // 130
	uint64_t unk138;  // 138
	uint64_t unk140;  // 140
	uint64_t unk148;  // 148
	uint64_t unk150;  // 150
	uint64_t unk158;  // 158
	uint64_t unk160;  // 160
	uint64_t unk168;  // 168
	uint64_t unk170;  // 170
	uint64_t unk178;  // 178
	uint64_t unk180;  // 180
	uint64_t unk188;  // 188
	uint64_t unk190;  // 190
	uint64_t unk198;  // 198
	uint64_t unk1A0;  // 1A0
	uint64_t unk1A8;  // 1A8
	uint64_t unk1B0;  // 1B0
	uint64_t unk1B8;  // 1B8
	uint64_t unk1C0;  // 1C0
	uint64_t unk1C8;  // 1C8
	Member1D0 unk1D0;  // 1D0
};

Object14110f750* Object14110f750::CombatNavmeshSearchT_scalar_deleting_destructor(uint32_t a_flags)
{
	unk1D0.CombatPathingGoalPolicyFindAttackLocation_dtor();
	CombatNavmeshSearch_dtor();
	if (a_flags & 1) {
		if (DAT_1438cce00 != 2)
			DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);
		DAT_1438cc980.MemoryManager_Deallocate(this, false);
	}
	return this;
}
}   // namespace f4m_14110f750

// @f4 0x14110f7b0
// CombatNavmeshSearchT<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>::`scalar deleting destructor'
namespace f4m_14110f7c0 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline MemoryManager* GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return &DAT_1438cc980;
}

struct Object14110f7c0 {
    uint8_t unk000[0x1d0];
    uint8_t member[0x8];
};

void CombatPathingGoalPolicyFindAttackLocation_dtor(void* member);
void CombatNavmeshSearch_dtor(Object14110f7c0* object);

// Deleting destructor: destroys the member and the base part, then frees the object when asked to.
Object14110f7c0* CombatNavmeshSearchT_scalar_deleting_destructor_2(Object14110f7c0* object, uint32_t flags)
{
    CombatPathingGoalPolicyFindAttackLocation_dtor(object->member);
    CombatNavmeshSearch_dtor(object);
    if (flags & 1)
        MemoryManager_Deallocate(GetMemoryManager(), object, false);
    return object;
}
}   // namespace f4m_14110f7c0

// @f4 0x14110f820
// CombatNavmeshSearchTunnel<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>::`scalar deleting destructor'
namespace f4m_14110f830 {
void CombatPathingGoalPolicyFindAttackLocation_dtor(void* subobject);
void CombatNavmeshSearch_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI CombatNavmeshSearchTunnelOfCombatPathingGoalPolicyFindAttackLocation; REASONED; destroys the object and conditionally releases its storage.
void* DeleteCombatNavmeshSearchTunnelOfCombatPathingGoalPolicyFindAttackLocation(void* object, uint32_t flags) {
    CombatPathingGoalPolicyFindAttackLocation_dtor(static_cast<unsigned char*>(object) + 0x1d0);
    CombatNavmeshSearch_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14110f830

// @f4 0x14110f890
// CombatPathBuilderT<CombatPathBuilderOpen,CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>::`scalar deleting destructor'
namespace f4m_14110f8a0 {
struct HeapManager;
extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(HeapManager* heap, int* state);
void MemoryManager_Deallocate(HeapManager* heap, void* block, bool aligned);

struct Member80;
void CombatRayCastPath_dtor(Member80* member);

struct Object
{
    void CombatPathBuilder_dtor();
    Object* CombatPathBuilderT_scalar_deleting_destructor(uint32_t flags);
};

// Scalar deleting destructor: destroys the member at +0x80, runs the base destructor, and frees the
// block when bit 0 of the flags is set.
Object* Object::CombatPathBuilderT_scalar_deleting_destructor(uint32_t flags)
{
    CombatRayCastPath_dtor(reinterpret_cast<Member80*>(reinterpret_cast<uint8_t*>(this) + 0x80));
    CombatPathBuilder_dtor();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14110f8a0

// @f4 0x14110f900
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::`scalar deleting
namespace f4m_14110f910 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>.  src: RTTI
struct CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyFindAttackLocation_SearchPolicyStandard_DestinationLocation {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0xb8];
    CombatPathRefObject* sharedData;
    char request[8];
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@6B@
extern const void* const DAT_142d6b128[];
void CombatPath_Fail(CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyFindAttackLocation_SearchPolicyStandard_DestinationLocation* path);
void CombatPathingGoalPolicyFindAttackLocation_dtor(void* request);
void CombatSharedPathT_dtor(CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyFindAttackLocation_SearchPolicyStandard_DestinationLocation* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyFindAttackLocation_SearchPolicyStandard_DestinationLocation* CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyFindAttackLocation_SearchPolicyStandard_DestinationLocation_ScalarDeletingDestructor(CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyFindAttackLocation_SearchPolicyStandard_DestinationLocation* path, uint32_t flags)
{
    path->vtable = DAT_142d6b128;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathingGoalPolicyFindAttackLocation_dtor(path->request);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatSharedPathT_dtor(path);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, path, 0);
    }
    return path;
}
}   // namespace f4m_14110f910

// @f4 0x14110f9a0
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::`scalar deleting destruc
namespace f4m_14110f9b0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>.  src: RTTI
struct CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicyFindAttackLocation_SearchPolicyStandard_DestinationLocation {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x80];
    CombatPathRefObject* sharedData;
    char request[8];
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@6B@
extern const void* const DAT_142d6b028[];
void CombatPath_Fail(CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicyFindAttackLocation_SearchPolicyStandard_DestinationLocation* path);
void CombatPathingGoalPolicyFindAttackLocation_dtor(void* request);
void CombatSharedPathT_dtor_2(CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicyFindAttackLocation_SearchPolicyStandard_DestinationLocation* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicyFindAttackLocation_SearchPolicyStandard_DestinationLocation* CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicyFindAttackLocation_SearchPolicyStandard_DestinationLocation_ScalarDeletingDestructor(CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicyFindAttackLocation_SearchPolicyStandard_DestinationLocation* path, uint32_t flags)
{
    path->vtable = DAT_142d6b028;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathingGoalPolicyFindAttackLocation_dtor(path->request);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatSharedPathT_dtor_2(path);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, path, 0);
    }
    return path;
}
}   // namespace f4m_14110f9b0

// @f4 0x14110fa40
// CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::`scalar deleting destructor'
namespace f4m_14110fa50 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>.  src: RTTI
struct CombatPathT_CoveredPath_RequestGeneric_GoalPolicyFindAttackLocation_SearchPolicyStandard_DestinationLocation {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x60];
    CombatPathRefObject* sharedData;
    char request[8];
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@6B@
extern const void* const DAT_142d6af28[];
void CombatPath_Fail(CombatPathT_CoveredPath_RequestGeneric_GoalPolicyFindAttackLocation_SearchPolicyStandard_DestinationLocation* path);
void CombatPathingGoalPolicyFindAttackLocation_dtor(void* request);
void CombatCoveredPath_dtor(CombatPathT_CoveredPath_RequestGeneric_GoalPolicyFindAttackLocation_SearchPolicyStandard_DestinationLocation* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_CoveredPath_RequestGeneric_GoalPolicyFindAttackLocation_SearchPolicyStandard_DestinationLocation* CombatPathT_CoveredPath_RequestGeneric_GoalPolicyFindAttackLocation_SearchPolicyStandard_DestinationLocation_ScalarDeletingDestructor(CombatPathT_CoveredPath_RequestGeneric_GoalPolicyFindAttackLocation_SearchPolicyStandard_DestinationLocation* path, uint32_t flags)
{
    path->vtable = DAT_142d6af28;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathingGoalPolicyFindAttackLocation_dtor(path->request);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatCoveredPath_dtor(path);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, path, 0);
    }
    return path;
}
}   // namespace f4m_14110fa50

// @f4 0x14110fae0
// CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::`scalar deleting destructor'
namespace f4m_14110faf0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>.  src: RTTI
struct CombatPathT_Path_RequestGeneric_GoalPolicyFindAttackLocation_SearchPolicyStandard_DestinationLocation {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x28];
    CombatPathRefObject* sharedData;
    char request[8];
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindAttackLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@6B@
extern const void* const DAT_142d6ae28[];
void CombatPath_Fail(CombatPathT_Path_RequestGeneric_GoalPolicyFindAttackLocation_SearchPolicyStandard_DestinationLocation* path);
void CombatPathingGoalPolicyFindAttackLocation_dtor(void* request);
void CombatPath_dtor(CombatPathT_Path_RequestGeneric_GoalPolicyFindAttackLocation_SearchPolicyStandard_DestinationLocation* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_Path_RequestGeneric_GoalPolicyFindAttackLocation_SearchPolicyStandard_DestinationLocation* CombatPathT_Path_RequestGeneric_GoalPolicyFindAttackLocation_SearchPolicyStandard_DestinationLocation_ScalarDeletingDestructor(CombatPathT_Path_RequestGeneric_GoalPolicyFindAttackLocation_SearchPolicyStandard_DestinationLocation* path, uint32_t flags)
{
    path->vtable = DAT_142d6ae28;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathingGoalPolicyFindAttackLocation_dtor(path->request);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatPath_dtor(path);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, path, 0);
    }
    return path;
}
}   // namespace f4m_14110faf0

// @f4 0x14110fb80
// CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>::`scalar deleting destructor'
namespace f4m_14110fb90 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Member168
{
	char data[0x8];
};

struct Object
{
	char pad00[0x168];
	Member168 k168;
};
void CombatPathingGoalPolicyFindAttackLocation_dtor(void* apThis);
void CombatPathingRequest_dtor(Object* apThis);

Object* CombatPathingRequestGeneric_scalar_deleting_destructor(Object* apThis, unsigned int auiFlags)
{
	CombatPathingGoalPolicyFindAttackLocation_dtor(&apThis->k168);
	CombatPathingRequest_dtor(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_14110fb90

// @f4 0x14110fbf0
// CombatBehaviorContextFindAttackLocation::`scalar deleting destructor'
namespace f4m_14110fc00 {
// src: PC_PDB_2019 0x14110fc00
// Game/AI/Combat/CombatBehaviorFindAttackLocation.cpp: CombatBehaviorContextFindAttackLocation::`scalar deleting destructor'

class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* pvMem, bool bAligned);

protected:
    static void UpdateInitState(char* pcInstance, unsigned int* puiState);
};

// The global memory manager and its initialization state.
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    return DAT_1438cc980;
}

// One member of a combat behavior's static blackboard: knows how to manage the member stored at uiOffset.
class CombatStaticBlackboardMemberBase
{
public:
    virtual ~CombatStaticBlackboardMemberBase();
    virtual void Construct(void* pMember) const = 0;
    virtual void Copy(void* pMember, const void* pSource) const = 0;
    virtual void Save(const void* pMember) const = 0;
    virtual void Destruct(void* pMember) const = 0;

    void* pName;
    unsigned int uiOffset;
};

// A BSTArray<CombatStaticBlackboardMemberBase*>.
struct CombatStaticBlackboardMemberArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
    CombatStaticBlackboardMemberBase* GetAt(unsigned int uiIndex) const { return static_cast<CombatStaticBlackboardMemberBase**>(data)[uiIndex]; }
};

// BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<
//     CombatBehaviorContextFindAttackLocation, CombatBehaviorContextBase>>>::QInstance
CombatStaticBlackboardMemberArray* BSTSingletonImplicit_QInstance();

template <class T>
class CombatBehaviorContext
{
public:
    ~CombatBehaviorContext()
    {
        CombatStaticBlackboardMemberArray* pArray = BSTSingletonImplicit_QInstance();
        if (pArray->size)
        {
            for (unsigned int i = 0; i < pArray->size; ++i)
            {
                CombatStaticBlackboardMemberBase* pMember = pArray->GetAt(i);
                pMember->Destruct(reinterpret_cast<char*>(this) + pMember->uiOffset);
            }
        }
    }
};

class CombatBehaviorContextFindAttackLocation : public CombatBehaviorContext<CombatBehaviorContextFindAttackLocation>
{
};

void* CombatBehaviorContextFindAttackLocation_scalar_deleting_destructor(CombatBehaviorContextFindAttackLocation* pContext, unsigned int uiFlags)
{
    pContext->~CombatBehaviorContextFindAttackLocation();
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(pContext, false);
    return pContext;
}
}   // namespace f4m_14110fc00

// @f4 0x14110fc90
// CombatBehaviorFindAllyAttackLocation::`scalar deleting destructor'
namespace f4m_14110fca0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* CombatBehaviorFindAllyAttackLocation_scalar_deleting_destructor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14110fca0

// @f4 0x14110fd00
// CombatBehaviorFindAttackLocation::`scalar deleting destructor'
namespace f4m_14110fd10 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object3* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1(int);
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorFindAttackLocation_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->m8 != 0)
    {
        Object2* value = apArg1->m8;
        long count0 = _InterlockedDecrement((long*)&apArg1->m8->m8);
        if (count0 == 0)
        {
            value->vf1(apArg2);
        }
    }
    if (apArg1->m0 != 0)
    {
        Object3* value2 = apArg1->m0;
        if (_InterlockedDecrement((long*)&apArg1->m0->m8) == 0)
        {
            value2->vf1();
        }
    }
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
}   // namespace f4m_14110fd10

// @f4 0x14110fd90
// CombatBehaviorFindHoldPositionAttackLocation::`scalar deleting destructor'
namespace f4m_14110fda0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* CombatBehaviorFindHoldPositionAttackLocation_scalar_deleting_destructor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14110fda0

// @f4 0x14110fe00
// CombatBehaviorFindLateralAttackLocation::`scalar deleting destructor'
namespace f4m_14110fe10 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object3* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1(int);
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorFindLateralAttackLocation_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->m8 != 0)
    {
        Object2* value = apArg1->m8;
        long count0 = _InterlockedDecrement((long*)&apArg1->m8->m8);
        if (count0 == 0)
        {
            value->vf1(apArg2);
        }
    }
    if (apArg1->m0 != 0)
    {
        Object3* value2 = apArg1->m0;
        if (_InterlockedDecrement((long*)&apArg1->m0->m8) == 0)
        {
            value2->vf1();
        }
    }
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
}   // namespace f4m_14110fe10

// @f4 0x14110fe90
// CombatBehaviorContext<CombatBehaviorContextFindAttackLocation>::Abort   combatbehaviorcontext.inl:23
namespace f4m_14110fea0 {
struct ThreadState {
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
    uint32_t state;   // 0x148
    uint32_t unk14c;  // 0x14c
    uint32_t flags;   // 0x150
    uint32_t unk154; uint32_t unk158; uint32_t unk15c;  // 0x154..0x15f
    ThreadState* dependent;  // 0x160
};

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
}   // namespace f4m_14110fea0

// @f4 0x14110ff00
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextFindAttackLocation>::Abort   combatbehaviortreenode.inl:287
namespace f4m_14110ff10 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread14110ff10 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorContext_Abort(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode14110ff10 {
    void CombatBehaviorTreeCreateContextNode_Abort(BehaviorThread14110ff10* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode14110ff10::CombatBehaviorTreeCreateContextNode_Abort(BehaviorThread14110ff10* thread)
{
    CombatBehaviorContext_Abort(thread->stack + thread->frameOffset);
}
}   // namespace f4m_14110ff10

// @f4 0x14110ff10
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindAllyAttackLocation>::Abort   combatbehaviortreenode.inl:48
namespace f4m_14110ff20 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorFindAllyAttackLocation;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindAllyAttackLocation>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindAllyAttackLocation>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_14110ff20

// @f4 0x14110ff40
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindAttackLocation>::Abort   combatbehaviortreenode.inl:48
namespace f4m_14110ff50 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorFindAttackLocation;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindAttackLocation>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindAttackLocation>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_14110ff50

// @f4 0x14110ff70
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindHoldPositionAttackLocation>::Abort   combatbehaviortreenode.inl:48
namespace f4m_14110ff80 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorFindHoldPositionAttackLocation;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindHoldPositionAttackLocation>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindHoldPositionAttackLocation>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_14110ff80

// @f4 0x14110ffa0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindLateralAttackLocation>::Abort   combatbehaviortreenode.inl:48
namespace f4m_14110ffb0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorFindLateralAttackLocation;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindLateralAttackLocation>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindLateralAttackLocation>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_14110ffb0

// @f4 0x14110ffd0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorSetBlackboardData>::Abort   combatbehaviortreenode.inl:48
namespace f4m_14110ffe0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorSetBlackboardData;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorSetBlackboardData>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorSetBlackboardData>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_14110ffe0

// @f4 0x141110000
// BSTSmartPointerIntrusiveRefCount<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard> >::Acquire   bstsmartpointer.h:416
namespace f4m_141110010 {
extern "C" long _InterlockedIncrement(long volatile*);
struct Obj {
    char m_pad_0x0[0x8];
    long m_refs;
};

Obj* BSTSmartPointerIntrusiveRefCount_Acquire(Obj* self) { if (self) _InterlockedIncrement(&self->m_refs); return self; }
}   // namespace f4m_141110010

// @f4 0x141110ba0
// CombatNavmeshSearchT<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::AddStartNodes   combatpathbuilder.inl:229
namespace f4m_141110bb0 {
struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element* begin() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data);
    }
    Element* end() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data) + base.size;
    }
};

struct Container {
    uint64_t field_00;
    ElementArray elements;
};

struct Handler {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void process(Element* element, float value);
};

// Calls a virtual function on the handler for every element of the container.
void CombatNavmeshSearchT_AddStartNodes(Handler* handler, Container* container)
{
    for (Element& element : container->elements)
        handler->process(&element, 0.0f);
}
}   // namespace f4m_141110bb0

// @f4 0x141110c00
// CombatNavmeshSearchT<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>::AddStartNodes   combatpathbuilder.inl:229
namespace f4m_141110c10 {
struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element* begin() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data);
    }
    Element* end() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data) + base.size;
    }
};

struct Container {
    uint64_t field_00;
    ElementArray elements;
};

struct Handler {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void process(Element* element, float value);
};

// Calls a virtual function on the handler for every element of the container.
void CombatNavmeshSearchT_AddStartNodes_2(Handler* handler, Container* container)
{
    for (Element& element : container->elements)
        handler->process(&element, 0.0f);
}
}   // namespace f4m_141110c10

// @f4 0x141110c60
// BSTArray<BSTTuple<BGSWorldLocation,float>,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141110c70 {
struct BSTTupleBGSWorldLocationFloat;  // BSTTuple<BGSWorldLocation,float>
class ScrapHeap;

// BSTArray<BSTTuple<BGSWorldLocation,float>, BSScrapArrayAllocator>
struct BSTTupleBGSWorldLocationFloatArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleBGSWorldLocationFloatArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 32  /* sizeof(BSTTuple<BGSWorldLocation,float>) */);
}
}   // namespace f4m_141110c70

// @f4 0x141110ca0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,CombatNavmeshSearchNode,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_141110cb0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 56;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_141110cb0

// @f4 0x141110fb0
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::BuildPath   combatpath.h:273
namespace f4m_141110fc0 {
// src: reasoned name

void* CombatPathRequest_Build(void*, void*);

void* CombatPathT_BuildPath(char* rcx)
{
    return CombatPathRequest_Build(rcx + 208, rcx);
}
}   // namespace f4m_141110fc0

// @f4 0x141110fc0
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::BuildPath   combatpath.h:273
namespace f4m_141110fd0 {
// src: reasoned name

void* CombatPathRequest_Build(void*, void*);

void* CombatPathT_BuildPath_2(char* rcx)
{
    return CombatPathRequest_Build(rcx + 152, rcx);
}
}   // namespace f4m_141110fd0

// @f4 0x141110fd0
// CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::BuildPath   combatpath.h:273
namespace f4m_141110fe0 {
// src: reasoned name

void* CombatPathRequest_Build(void*, void*);

void* CombatPathT_BuildPath_3(char* rcx)
{
    return CombatPathRequest_Build(rcx + 120, rcx);
}
}   // namespace f4m_141110fe0

// @f4 0x141110fe0
// CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::BuildPath   combatpath.h:273
namespace f4m_141110ff0 {
// src: reasoned name

void* CombatPathRequest_Build(void*, void*);

void* CombatPathT_BuildPath_4(char* rcx)
{
    return CombatPathRequest_Build(rcx + 64, rcx);
}
}   // namespace f4m_141110ff0

// @f4 0x141110ff0
// BSTArray<BSTTuple<BGSWorldLocation,float>,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_141111000 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear(bool enable);
};

void NiCamera::BSTArray_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_141111000

// @f4 0x141111020
// CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard> >::CloneRequest   combatpath.h:295
namespace f4m_141111030 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
void* CombatPathingRequestGeneric_ctor_2(void* mem);
}

struct _141111030_Ref {
    virtual void DeleteThis(uint32_t flags);
    virtual void v1();
    virtual void Attach(_141111030_Ref* other);
    long refCount;
};

struct _141111030_Ptr {
    _141111030_Ref* ptr;
    _141111030_Ref* Assign(_141111030_Ref* rhs) {
        _141111030_Ref* old = ptr;
        if (rhs != old) {
            if (rhs) _InterlockedIncrement(&rhs->refCount);
            ptr = rhs;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                old->DeleteThis(1);
            }
        }
        return ptr;
    }
};

// Allocates a child object of size 0x218, attaches it, and updates the pointer.
// src: reasoned name
_141111030_Ref* AttachNewChild_141111030(_141111030_Ptr* self) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = MemoryManager_Allocate(DAT_1438cc980, 0x218, 0, false);
    _141111030_Ref* obj = mem ? (_141111030_Ref*)CombatPathingRequestGeneric_ctor_2(mem) : 0;
    self->ptr->Attach(obj);
    return self->Assign(obj);
}
}   // namespace f4m_141111030

// @f4 0x1411110f0
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::CloneRequest   combatpath.h:277
namespace f4m_141111100 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void CombatPathRequest_CloneRequest(void*);

void CombatPathT_CloneRequest(Object* apArg1)
{
    CombatPathRequest_CloneRequest(&apArg1->md0);
}
}   // namespace f4m_141111100

// @f4 0x141111100
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::CloneRequest   combatpath.h:277
namespace f4m_141111110 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void CombatPathRequest_CloneRequest(void*);

void CombatPathT_CloneRequest_2(Object* apArg1)
{
    CombatPathRequest_CloneRequest(&apArg1->m98);
}
}   // namespace f4m_141111110

// @f4 0x141111110
// CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::CloneRequest   combatpath.h:277
namespace f4m_141111120 {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void CombatPathRequest_CloneRequest(void*);

void CombatPathT_CloneRequest_3(Object* apArg1)
{
    CombatPathRequest_CloneRequest(&apArg1->m78);
}
}   // namespace f4m_141111120

// @f4 0x141111120
// CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::CloneRequest   combatpath.h:277
namespace f4m_141111130 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void CombatPathRequest_CloneRequest(void*);

void CombatPathT_CloneRequest_4(Object* apArg1)
{
    CombatPathRequest_CloneRequest(&apArg1->m40);
}
}   // namespace f4m_141111130

// @f4 0x141111130
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,CombatNavmeshSearchNode,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:209
namespace f4m_141111140 {
struct SoundManager;
struct SoundSource;

struct SoundPosition
{
    float x;
    float y;
    float z;

    void CopyFrom(const SoundPosition& source)
    {
        x = source.x;
        y = source.y;
        z = source.z;
    }
};

struct SoundRequestData
{
    SoundSource* source;
    uint16_t route;
    uint32_t positionFlags;
    SoundPosition position;
    uint32_t playbackContext;
    uint32_t playbackFlags;
    uint16_t channel;
    uint8_t priority;
    uint8_t revision;

    void CopyFrom(const SoundRequestData& settings)
    {
        source = settings.source;
        route = settings.route;
        position.CopyFrom(settings.position);
        playbackFlags = settings.playbackFlags;
        channel = settings.channel;
        priority = settings.priority;
        revision = settings.revision;
    }
};

struct SoundRequest
{
    uint32_t id;
    SoundRequestData data;
    SoundManager* manager;
};

void BSTScatterTableKernel_ConstructEntry(SoundRequest* request, SoundManager* manager, const uint32_t& id,
                   const SoundRequestData& data)
{
    if (request)
    {
        request->id = id;
        request->data.CopyFrom(data);
        request->manager = manager;
    }
}
}   // namespace f4m_141111140

// @f4 0x141111190
// CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>::CopyTo   combatpathingrequestgeneric.inl:14
namespace f4m_1411111a0 {
// Reference-counted object: the count at +8, deletion through the second virtual.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	void IncRefCount() { _InterlockedIncrement(&m_refCount); }

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	NiPointer& operator=(T* a_object)
	{
		T* old = m_object;
		if (old != a_object) {
			if (a_object) {
				a_object->IncRefCount();
			}
			m_object = a_object;
			if (old) {
				old->DecRefCount();
			}
		}
		return *this;
	}

	T* m_object;
};


// The part of the record that CombatPathingRequest_CopyTo copies.
struct RecordBase
{
	void* m_unk00;  // 00
	void* m_unk08;  // 08
	void* m_unk10;  // 10
	void* m_unk18;  // 18
	void* m_unk20;  // 20
	void* m_unk28;  // 28
	void* m_unk30;  // 30
	void* m_unk38;  // 38
	void* m_unk40;  // 40
	void* m_unk48;  // 48
	void* m_unk50;  // 50
	void* m_unk58;  // 58
	void* m_unk60;  // 60
	void* m_unk68;  // 68
	void* m_unk70;  // 70
	void* m_unk78;  // 78
	void* m_unk80;  // 80
	void* m_unk88;  // 88
	void* m_unk90;  // 90
	void* m_unk98;  // 98
	void* m_unkA0;  // A0
	void* m_unkA8;  // A8
	void* m_unkB0;  // B0
	void* m_unkB8;  // B8
	void* m_unkC0;  // C0
	void* m_unkC8;  // C8
	void* m_unkD0;  // D0
	void* m_unkD8;  // D8
	void* m_unkE0;  // E0
	void* m_unkE8;  // E8
	void* m_unkF0;  // F0
	void* m_unkF8;  // F8
	void* m_unk100;  // 100
	void* m_unk108;  // 108
	void* m_unk110;  // 110
	void* m_unk118;  // 118
	void* m_unk120;  // 120
	void* m_unk128;  // 128
	void* m_unk130;  // 130
	void* m_unk138;  // 138
	void* m_unk140;  // 140
	void* m_unk148;  // 148
	void* m_unk150;  // 150
	void* m_unk158;  // 158
	void* m_unk160;  // 160

	void CombatPathingRequest_CopyTo(RecordBase* a_destination) const;
};

// Copies this record into another: the base part, then the fields this level adds (the object pointer as a
// counted assignment, written out: old pointer first).
struct CopiedRecord : RecordBase
{
	void*                  m_value168;  // 168
	void*                  m_unk170;  // 170
	void*                  m_unk178;  // 178
	void*                  m_unk180;  // 180
	void*                  m_unk188;  // 188
	NiPointer<NiRefObject> m_object;    // 190
	void*                  m_value198;  // 198
	void*                  m_value1A0;  // 1A0
	void*                  m_unk1A8;  // 1A8
	void*                  m_unk1B0;  // 1B0
	void*                  m_unk1B8;  // 1B8
	void*                  m_unk1C0;  // 1C0
	void*                  m_unk1C8;  // 1C8
	void*                  m_unk1D0;  // 1D0
	void*                  m_unk1D8;  // 1D8
	void*                  m_unk1E0;  // 1E0
	void*                  m_unk1E8;  // 1E8
	void*                  m_unk1F0;  // 1F0
	void*                  m_unk1F8;  // 1F8
	void*                  m_value200;  // 200
	void*                  m_value208;  // 208
	void*                  m_value210;  // 210

	void CombatPathingRequestGeneric_CopyTo(CopiedRecord* a_destination) const;
};

void CopiedRecord::CombatPathingRequestGeneric_CopyTo(CopiedRecord* a_destination) const
{
	RecordBase::CombatPathingRequest_CopyTo(a_destination);
	a_destination->m_value168 = m_value168;
	NiPointer<NiRefObject>& target = a_destination->m_object;
	NiRefObject* old = target.m_object;
	NiRefObject* object = m_object.m_object;
	if (old != object) {
		if (object) {
			object->IncRefCount();
		}
		target.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
	a_destination->m_value198 = m_value198;
	a_destination->m_value1A0 = m_value1A0;
	a_destination->m_value200 = m_value200;
	a_destination->m_value208 = m_value208;
	a_destination->m_value210 = m_value210;
}
}   // namespace f4m_1411111a0

// @f4 0x141111240
// BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>,   bstcreatefactory.h:110
namespace f4m_141111250 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationLocation;

class CombatPathingGoalPolicyFindAttackLocation;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_5(void* memory);  // CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x1a8, 0, false);
    if (memory) {
        return CombatPathT_ctor_5(memory);
    }
    return 0;
}
}   // namespace f4m_141111250

// @f4 0x141111290
// BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>,CombatO   bstcreatefactory.h:110
namespace f4m_1411112a0 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationLocation;

class CombatPathingGoalPolicyFindAttackLocation;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_6(void* memory);  // CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x170, 0, false);
    if (memory) {
        return CombatPathT_ctor_6(memory);
    }
    return 0;
}
}   // namespace f4m_1411112a0

// @f4 0x1411112e0
// BSTDerivedCreator<CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>,CombatObjectBase>::   bstcreatefactory.h:110
namespace f4m_1411112f0 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationLocation;

class CombatPathingGoalPolicyFindAttackLocation;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_7(void* memory);  // CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x150, 0, false);
    if (memory) {
        return CombatPathT_ctor_7(memory);
    }
    return 0;
}
}   // namespace f4m_1411112f0

// @f4 0x141111330
// BSTDerivedCreator<CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>,CombatObjectBase>::Create   bstcreatefactory.h:110
namespace f4m_141111340 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationLocation;

class CombatPathingGoalPolicyFindAttackLocation;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_8(void* memory);  // CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x118, 0, false);
    if (memory) {
        return CombatPathT_ctor_8(memory);
    }
    return 0;
}
}   // namespace f4m_141111340

// @f4 0x141111380
// BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,BSPathingRequest>::Create   bstcreatefactory.h:110
namespace f4m_141111390 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSPathingRequest;

class CombatPathingGoalPolicyFindAttackLocation;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathingRequestGeneric;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
BSPathingRequest* CombatPathingRequestGeneric_ctor_2(void* memory);  // CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest>'s vtable, shared by the factory classes built on it). Makes a new CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard> on the
// engine heap for this creator.
BSPathingRequest* Create(BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest>* creator)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x218, 0, false);
    if (memory) {
        return CombatPathingRequestGeneric_ctor_2(memory);
    }
    return 0;
}
}   // namespace f4m_141111390

// @f4 0x1411113d0
// CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>::CreateBuilder   combatpathingrequestgeneric.h:63
namespace f4m_1411113e0 {
class CombatPathBuilder;
class BSPathingSolution;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCountPolicy> class BSTSmartPointer;
typedef BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> PathingSolutionPtr;

class CombatPathingGoalPolicyFindAttackLocation;
class CombatPathingSearchPolicyStandard;

template <class GoalPolicy, class SearchPolicy> class CombatPathingRequestGeneric {
public:
    virtual CombatPathBuilder* CreateBuilder(const PathingSolutionPtr& solution);
};

typedef CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard> Request;

namespace CombatPathBuilderUtilities {
    template <class RequestType, class GoalPolicy, class SearchPolicy>
    CombatPathBuilder* CreateBuilder(RequestType* request, const PathingSolutionPtr& solution);
}

extern "C" CombatPathBuilder* CombatPathBuilderUtilities_CreateBuilder(Request* request, const PathingSolutionPtr& solution);

struct BuilderFlags {
    unsigned int bits;
    bool useStandardGoal() const { return (bits >> 1) & 1; }
    bool finishedBuilding() const { return (bits & 1) != 0; }
};

// src: PC_PDB_2019 0x1411113e0
template <>
CombatPathBuilder* CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>::CreateBuilder(
    const PathingSolutionPtr& solution)
{
    const BuilderFlags& flags = *reinterpret_cast<const BuilderFlags*>(reinterpret_cast<const char*>(this) + 0x144);
    bool standard = flags.useStandardGoal();
    if (standard && !flags.finishedBuilding())
        standard = false;
    if (standard)
        return CombatPathBuilderUtilities_CreateBuilder(this, solution);
    return CombatPathBuilderUtilities::CreateBuilder<Request, CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>(this, solution);
}
}   // namespace f4m_1411113e0

// @f4 0x1411113f0
// CombatPathBuilderT<CombatPathBuilderOpen,CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>::CreateNavmeshSearch   combatpathbuilder.inl:162
namespace f4m_141111400 {
// CombatPathBuilderT, virtual slot 6: makes the navmesh search for this
// builder. Mode 0 makes the plain search; modes 1-3 make the tunnel search.

extern int DAT_1438cce00;
extern char DAT_1438cc980;
// vtable of CombatNavmeshSearchTunnel<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>
extern char DAT_142d6b748;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Owner_FUN_141111400
{
    char pad[0x144];
    int flags;
};

struct PathBuilder_FUN_141111400
{
    void* vtbl;
    Owner_FUN_141111400* owner;
};

struct Search_FUN_141111400
{
    void* vtbl;
};

void CombatNavmeshSearchT_ctor(void* memory, PathBuilder_FUN_141111400* builder, Owner_FUN_141111400** owner);
Search_FUN_141111400* CombatNavmeshSearchT_ctor_2(void* memory, PathBuilder_FUN_141111400* builder, Owner_FUN_141111400** owner);

Search_FUN_141111400* CombatPathBuilderT_CreateNavmeshSearch(PathBuilder_FUN_141111400* self)
{
    switch ((self->owner->flags >> 30) & 3)
    {
    case 0:
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x280, 0, false);
            if (memory)
                return CombatNavmeshSearchT_ctor_2(memory, self, &self->owner);
            return 0;
        }
    case 1:
    case 2:
    case 3:
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            Search_FUN_141111400* search = (Search_FUN_141111400*)MemoryManager_Allocate(&DAT_1438cc980, 0x288, 0, false);
            if (search)
            {
                CombatNavmeshSearchT_ctor(search, self, &self->owner);
                search->vtbl = &DAT_142d6b748;
                return search;
            }
            return 0;
        }
    }
    return 0;
}
}   // namespace f4m_141111400

// @f4 0x141111c10
// CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>::CreateRequest   combatpath.h:478
namespace f4m_141111c20 {
// CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>::CreateRequest  // src: PDB 1.10.155

struct CombatPathingRequestGeneric
{
    void** __vftable;           // +0x00
    volatile long m_uiRefCount; // +0x08
};

// Goal data for the find-attack-location policy; only its address is used here. // src: PDB 1.10.155
struct CombatPathingGoalPolicyFindAttackLocation
{
    char pad_0x98[0x98];
};

struct CombatPathingSearchPolicyStandard
{
    char pad_0x20[0x20];
};

struct CombatPathRequestGenericFindAttackLocation
{
    CombatPathingRequestGeneric* pPtr;                          // +0x00 spRequest.pPtr
    CombatPathingGoalPolicyFindAttackLocation GoalData;         // +0x08
    CombatPathingSearchPolicyStandard SearchData;               // +0xa0
};

extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

extern "C" {
void MemoryManager_UpdateInitState(void* cbuffer, unsigned int* uiinitFence); // MemoryManager::UpdateInitState // src: PDB 1.10.155
void* MemoryManager_Allocate(void* cbuffer, unsigned int size, void* alignment, bool zero); // MemoryManager::Allocate // src: PDB 1.10.155
CombatPathingRequestGeneric* CombatPathingRequestGeneric_ctor(CombatPathingRequestGeneric* mem, CombatPathingGoalPolicyFindAttackLocation* goal, CombatPathingSearchPolicyStandard* search); // CombatPathingRequestGeneric ctor // src: PDB 1.10.155
}

// BSTSmartPointer assign: attach the new pointer, release the old one. // src: CommonLibF4
static void AssignSlot(CombatPathingRequestGeneric** slot, CombatPathingRequestGeneric* copy)
{
    CombatPathingRequestGeneric* oldPtr = *slot;
    if (copy != oldPtr) {
        if (copy)
            _InterlockedIncrement(&copy->m_uiRefCount);
        *slot = copy;
        if (oldPtr != nullptr) {
            if (_InterlockedDecrement(&oldPtr->m_uiRefCount) == 0)
                ((void(__fastcall*)(CombatPathingRequestGeneric*, int))oldPtr->__vftable[0])(oldPtr, 1);
        }
    }
}

CombatPathingRequestGeneric* CombatPathRequestGeneric_CreateRequest(CombatPathRequestGenericFindAttackLocation* self)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

    CombatPathingRequestGeneric* copy = (CombatPathingRequestGeneric*)MemoryManager_Allocate(DAT_1438cc980, 0x218u, nullptr, false);
    if (copy != nullptr)
        copy = CombatPathingRequestGeneric_ctor(copy, &self->GoalData, &self->SearchData);

    AssignSlot(&self->pPtr, copy);
    return self->pPtr;
}
}   // namespace f4m_141111c20

// @f4 0x141111ca0
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::CreateRequest   combatpath.h:276
namespace f4m_141111cb0 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void CombatPathRequestGeneric_CreateRequest(void*);

void CombatPathT_CreateRequest(Object* apArg1)
{
    CombatPathRequestGeneric_CreateRequest(&apArg1->md0);
}
}   // namespace f4m_141111cb0

// @f4 0x141111cb0
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::CreateRequest   combatpath.h:276
namespace f4m_141111cc0 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void CombatPathRequestGeneric_CreateRequest(void*);

void CombatPathT_CreateRequest_2(Object* apArg1)
{
    CombatPathRequestGeneric_CreateRequest(&apArg1->m98);
}
}   // namespace f4m_141111cc0

// @f4 0x141111cc0
// CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::CreateRequest   combatpath.h:276
namespace f4m_141111cd0 {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void CombatPathRequestGeneric_CreateRequest(void*);

void CombatPathT_CreateRequest_3(Object* apArg1)
{
    CombatPathRequestGeneric_CreateRequest(&apArg1->m78);
}
}   // namespace f4m_141111cd0

// @f4 0x141111cd0
// CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::CreateRequest   combatpath.h:276
namespace f4m_141111ce0 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void CombatPathRequestGeneric_CreateRequest(void*);

void CombatPathT_CreateRequest_4(Object* apArg1)
{
    CombatPathRequestGeneric_CreateRequest(&apArg1->m40);
}
}   // namespace f4m_141111ce0

// @f4 0x141111ce0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,CombatNavmeshSearchNode,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_141111cf0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141111cf0

// @f4 0x141111d30
// BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>,   bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_141111d40 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_141111d40
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141111d50
// BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>,CombatO   bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_141111d60 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_2(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_141111d60
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141111d70
// BSTDerivedCreator<CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>,CombatObjectBase>::   bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_141111d80 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_3(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_141111d80
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141111d90
// BSTDerivedCreator<CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>,CombatObjectBase>::Destroy   bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_141111da0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_4(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_141111da0
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141111db0
// BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,BSPathingRequest>::Destroy   bstcreatefactory.h:111
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
namespace f4m_141111dc0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingRequest_DESTRUCTOR_DECLARED
#define BSPathingRequest_DESTRUCTOR_DECLARED
class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
};
#endif

void BSTDerivedCreator_Destroy_5(void*, BSPathingRequest* product)
{
    delete product;
}
}   // namespace f4m_141111dc0
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x141111dd0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,CombatNavmeshSearchNode,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:211
namespace f4m_141111de0 {
struct Self141111de0 {
    void* f0;
    void* f1;
    void* f2;
    void* f3;
    void* f4;
    void* f5;
    void* value;
};

void BSTScatterTableKernel_DestructEntry(Self141111de0* self)
{
    self->value = nullptr;
}
}   // namespace f4m_141111de0

// @f4 0x141111de0
// BSTArray<BSTTuple<BGSWorldLocation,float>,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_141111df0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_141111df0

// @f4 0x141111df0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,CombatNavmeshSearchNode,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:1340
namespace f4m_141111e00 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x4];
	unsigned int u4;
	char pad08[0x18];
	unsigned __int64 u20;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};



Arg1* BSTScatterTableBase_EndImpl(Object* apThis, Arg1* apArg1)
{
	unsigned __int64 v0 = apThis->u20;
	if (v0)
	{
	unsigned __int64 v1 = ((unsigned __int64)apThis->u4 * 0x38) + v0;
	apArg1->u0 = v1;
	apArg1->u8 = v1;
	return apArg1;
	}
	apArg1->u0 = 0;
	apArg1->u8 = 0;
	return apArg1;
}
}   // namespace f4m_141111e00

// @f4 0x141111f00
// CombatBehaviorTreeNodeObject2<CombatBehaviorSetBlackboardData,CombatBlackboardKey<AITimeStamp> *,CombatBehaviorExpression<CombatBehaviorFunc<float (__cdecl*)(void)> > >::Enter   combatbehaviortreenode.inl:119
namespace f4m_141111f10 {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorSetBlackboardData_ctor(void* dst, void* src, void* end);

struct Cls_141111f10 {
    void* data;
    uint32_t unk08;
    uint32_t size;
};

struct Cls_141111f10_b {
    uint8_t unk00[0x28];
    void* ptr28;
    uint8_t unk30[0x10];
};

extern "C" void CombatBehaviorTreeNodeObject2_Enter(Cls_141111f10_b* self, Cls_141111f10* arr)
{
    uint32_t oldSize = arr->size;
    uint32_t newSize = oldSize + 4;
    CombatBehaviorStack_CheckBuffer(arr, newSize);
    uint32_t idx = arr->size;
    arr->size = newSize;
    uint8_t* dst = static_cast<uint8_t*>(arr->data) + idx;
    if (dst != nullptr) {
        CombatBehaviorSetBlackboardData_ctor(dst, self->ptr28, reinterpret_cast<uint8_t*>(self) + 0x30);
    }
}
}   // namespace f4m_141111f10

// @f4 0x141111f50
// CombatBehaviorTreeNodeObject<CombatBehaviorFindAllyAttackLocation>::Enter   combatbehaviortreenode.inl:95
namespace f4m_141111f60 {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorFindAllyAttackLocation_Enter(void* self);

struct FUN_141101fe0_Struct
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10[0x22];
    uint32_t unk120;
};

extern "C" void CombatBehaviorTreeNodeObject_Enter(FUN_141101fe0_Struct* self, FUN_141101fe0_Struct* param_rdx)
{
    uint32_t newSize = param_rdx->unk0c + 0x10;
    CombatBehaviorStack_CheckBuffer(param_rdx, newSize);
    uint32_t oldSize = param_rdx->unk0c;
    param_rdx->unk0c = newSize;
    uint8_t* slot = reinterpret_cast<uint8_t*>(param_rdx->unk00) + oldSize;
    if (slot != nullptr)
    {
        *reinterpret_cast<uint64_t*>(slot) = 0;
        *reinterpret_cast<uint32_t*>(slot + 8) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(slot + 0xc) = 0xff7fffff;
    }
    uint32_t offset = param_rdx->unk120;
    void* target = reinterpret_cast<uint8_t*>(param_rdx->unk00) + offset;
    CombatBehaviorFindAllyAttackLocation_Enter(target);
}
}   // namespace f4m_141111f60

// @f4 0x141111fb0
// CombatBehaviorTreeNodeObject<CombatBehaviorFindAttackLocation>::Enter   combatbehaviortreenode.inl:95
namespace f4m_141111fc0 {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorFindAttackLocation_Enter(void* self);

struct Container_141111fc0 {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint8_t unk18[0x108];
    uint32_t unk120;
};

extern "C" void CombatBehaviorTreeNodeObject_Enter_2(Container_141111fc0* self, Container_141111fc0* other)
{
    uint32_t newSize = other->unk0c + 0x18;
    CombatBehaviorStack_CheckBuffer(other, newSize);
    uint32_t oldSize = other->unk0c;
    other->unk0c = newSize;
    uint8_t* p = reinterpret_cast<uint8_t*>(other->unk00) + oldSize;
    if (p != nullptr) {
        *reinterpret_cast<uint32_t*>(p + 0x10) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 0x14) = 0xff7fffff;
        *reinterpret_cast<uint64_t*>(p) = 0;
        *reinterpret_cast<uint64_t*>(p + 8) = 0;
    }
    uint8_t* q = reinterpret_cast<uint8_t*>(other->unk00) + other->unk120;
    CombatBehaviorFindAttackLocation_Enter(q);
}
}   // namespace f4m_141111fc0

// @f4 0x141112010
// CombatBehaviorTreeNodeObject<CombatBehaviorFindHoldPositionAttackLocation>::Enter   combatbehaviortreenode.inl:95
namespace f4m_141112020 {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorFindHoldPositionAttackLocation_Enter(void* self);

struct FUN_141101fe0_Struct
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10[0x22];
    uint32_t unk120;
};

extern "C" void CombatBehaviorTreeNodeObject_Enter_3(FUN_141101fe0_Struct* self, FUN_141101fe0_Struct* param_rdx)
{
    uint32_t newSize = param_rdx->unk0c + 0x10;
    CombatBehaviorStack_CheckBuffer(param_rdx, newSize);
    uint32_t oldSize = param_rdx->unk0c;
    param_rdx->unk0c = newSize;
    uint8_t* slot = reinterpret_cast<uint8_t*>(param_rdx->unk00) + oldSize;
    if (slot != nullptr)
    {
        *reinterpret_cast<uint64_t*>(slot) = 0;
        *reinterpret_cast<uint32_t*>(slot + 8) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(slot + 0xc) = 0xff7fffff;
    }
    uint32_t offset = param_rdx->unk120;
    void* target = reinterpret_cast<uint8_t*>(param_rdx->unk00) + offset;
    CombatBehaviorFindHoldPositionAttackLocation_Enter(target);
}
}   // namespace f4m_141112020

// @f4 0x141112070
// CombatBehaviorTreeNodeObject<CombatBehaviorFindLateralAttackLocation>::Enter   combatbehaviortreenode.inl:95
namespace f4m_141112080 {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorFindLateralAttackLocation_Enter(void* self);

struct Container_141111fc0 {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint8_t unk18[0x108];
    uint32_t unk120;
};

extern "C" void CombatBehaviorTreeNodeObject_Enter_4(Container_141111fc0* self, Container_141111fc0* other)
{
    uint32_t newSize = other->unk0c + 0x18;
    CombatBehaviorStack_CheckBuffer(other, newSize);
    uint32_t oldSize = other->unk0c;
    other->unk0c = newSize;
    uint8_t* p = reinterpret_cast<uint8_t*>(other->unk00) + oldSize;
    if (p != nullptr) {
        *reinterpret_cast<uint32_t*>(p + 0x10) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 0x14) = 0xff7fffff;
        *reinterpret_cast<uint64_t*>(p) = 0;
        *reinterpret_cast<uint64_t*>(p + 8) = 0;
    }
    uint8_t* q = reinterpret_cast<uint8_t*>(other->unk00) + other->unk120;
    CombatBehaviorFindLateralAttackLocation_Enter(q);
}
}   // namespace f4m_141112080

// @f4 0x1411120d0
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextFindAttackLocation>::EnterContext   combatbehaviortreenode.inl:332
namespace f4m_1411120e0 {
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

// The context CombatBehaviorContextFindAttackLocation behaviors run in.  src: RTTI
class CombatBehaviorContextFindAttackLocation {
public:
    // CombatBehaviorContextFindAttackLocation::Enter(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorContextFindAttackLocation_Enter();
    void Enter() { CombatBehaviorContextFindAttackLocation_Enter(); }
    // Nothing to do here for this context.  src: reasoned
    void Update() {}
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
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextFindAttackLocation>::EnterContext(CombatBehaviorThread* thread, CombatBehaviorStack::ObjectPtr object)
{
    thread->stack.Push(thread->context);
    CombatBehaviorStack::ObjectPtr newContext = { &thread->stack, thread->lastObjectOffset - 1 };
    thread->context = newContext;
    void* node = thread->activeNode;
    CombatBehaviorContextFindAttackLocation* context = object.Get<CombatBehaviorContextFindAttackLocation>();
    context->Enter();
    if (node == thread->activeNode) {
        context->Update();
        if (thread->state != 1) {
            thread->CombatBehaviorThread_Descend(0);
        }
    }
}
}   // namespace f4m_1411120e0

// @f4 0x141112190
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextFindAttackLocation>::Exit   combatbehaviortreenode.inl:297
namespace f4m_1411121a0 {
struct CombatBehaviorThread {
    uint8_t* stackData;
    uint32_t stackCapacity;
    uint32_t stackSize;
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
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    void* currentContext;
    void* currentContextType;
};

extern void CombatBehaviorStack_Deallocate(CombatBehaviorThread* thread);

class CombatBehaviorContextFindAttackLocation;

template <typename T>
class CombatBehaviorTreeCreateContextNode {
public:
    virtual void Exit(CombatBehaviorThread* thread);
};

// src: RTTI (CombatBehaviorTreeCreateContextNode<CombatBehaviorContextFindAttackLocation>, vtable slot 3) + CommonLibSSE CombatBehaviorTreeNode::Exit
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextFindAttackLocation>::Exit(CombatBehaviorThread* thread) {
    void** saved = reinterpret_cast<void**>(thread->stackData + (thread->stackSize - static_cast<uint32_t>(sizeof(void*) * 2)));
    void* context = saved[0];
    void* contextType = saved[1];
    thread->stackSize -= static_cast<uint32_t>(sizeof(void*) * 2);
    CombatBehaviorStack_Deallocate(thread);
    thread->currentContext = context;
    thread->currentContextType = contextType;
}
}   // namespace f4m_1411121a0

// @f4 0x1411121e0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindAllyAttackLocation>::Exit   combatbehaviortreenode.inl:25
namespace f4m_1411121f0 {
// src: modding community (NiRefObject: the reference count at +8; DeleteThis is vtable slot 1)
class PopStackObject {
public:
    virtual ~PopStackObject();
    virtual void DeleteThis();

    volatile long refCount;  // 08
};

// src: reasoned layout from this function: a 16-byte stack element, a reference-counted pointer first
struct PopStackElement16 {
    PopStackObject* object;  // 00
    uint8_t unk08[8];

    ~PopStackElement16() throw()
    {
        PopStackObject* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0) {
            released->DeleteThis();
        }
    }
};

// src: reasoned layout from this function: a byte stack (data, capacity, used size)
struct PopStack16 {
    uint8_t* data;       // 00
    uint32_t capacity;   // 08
    uint32_t size;       // 0C
};

// src: the function's name is not known. Pops the stack's last 16-byte element: releases its pointer and shrinks the
// size.
void CombatBehaviorTreeNodeObjectBase_Exit(void* owner, PopStack16* stack)
{
    reinterpret_cast<PopStackElement16*>(stack->data + static_cast<uint32_t>(stack->size - static_cast<uint32_t>(sizeof(PopStackElement16))))->~PopStackElement16();
    stack->size -= sizeof(PopStackElement16);
}
}   // namespace f4m_1411121f0

// @f4 0x141112280
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindHoldPositionAttackLocation>::Exit   combatbehaviortreenode.inl:25
namespace f4m_141112290 {
// src: modding community (NiRefObject: the reference count at +8; DeleteThis is vtable slot 1)
class PopStackObject {
public:
    virtual ~PopStackObject();
    virtual void DeleteThis();

    volatile long refCount;  // 08
};

// src: reasoned layout from this function: a 16-byte stack element, a reference-counted pointer first
struct PopStackElement16 {
    PopStackObject* object;  // 00
    uint8_t unk08[8];

    ~PopStackElement16() throw()
    {
        PopStackObject* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0) {
            released->DeleteThis();
        }
    }
};

// src: reasoned layout from this function: a byte stack (data, capacity, used size)
struct PopStack16 {
    uint8_t* data;       // 00
    uint32_t capacity;   // 08
    uint32_t size;       // 0C
};

// src: the function's name is not known. Pops the stack's last 16-byte element: releases its pointer and shrinks the
// size.
void CombatBehaviorTreeNodeObjectBase_Exit_2(void* owner, PopStack16* stack)
{
    reinterpret_cast<PopStackElement16*>(stack->data + static_cast<uint32_t>(stack->size - static_cast<uint32_t>(sizeof(PopStackElement16))))->~PopStackElement16();
    stack->size -= sizeof(PopStackElement16);
}
}   // namespace f4m_141112290

// @f4 0x141112320
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorSetBlackboardData>::Exit   combatbehaviortreenode.inl:25
namespace f4m_141112330 {
class CombatBehaviorSetBlackboardData;

// Stand-in for the behavior tree node base template (RTTI); only virtual slot 3 is needed here.
template <typename T>
class CombatBehaviorTreeNodeObjectBase
{
public:
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void AdjustChildCount(void* node);
};

// Node data adjusted by AdjustChildCount; the child counter sits at +0x0C.
struct CombatBehaviorNodeData
{
    int unk00;
    int unk04;
    int unk08;
    int childCount;
};

static_assert(offsetof(CombatBehaviorNodeData, childCount) == 0x0C, "child counter offset");

// src: RTTI
// Virtual slot 3 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorSetBlackboardData>:
// shrinks the child counter of the given node data by four.
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorSetBlackboardData>::AdjustChildCount(void* node)
{
    static_cast<CombatBehaviorNodeData*>(node)->childCount -= 4;
}
}   // namespace f4m_141112330

// @f4 0x141112330
// CombatBehaviorContext<CombatBehaviorContextFindAttackLocation>::Fail   combatbehaviorcontext.inl:35
namespace f4m_141112340 {
// The block of a BSTSmallArray: up to N bytes stored inline, else on the heap.  src: RTTI (class key)
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    void* GetData() { return (capacity & 0x80000000) ? (void*)local : heap; }

    uint32_t capacity;          // 0x00: high bit set = stored inline
    union
    {
        void* heap;
        char local[N];
    };                          // 0x08
};

struct FrameEntry_141112340
{
    uint64_t key;               // 0x00
    uint32_t offset;            // 0x08
    uint32_t pad0C;
};

template <class T, uint32_t N>
class BSTSmallArray_141112340 : public BSTSmallArrayHeapAllocator<N * sizeof(T)>
{
public:
    T& back()
    {
        uint32_t index = base.size - 1;
        return ((T*)this->GetData())[index];
    }

    BSTArrayBase base;          // 0x108
};

// The thread's combat behavior-tree context: a byte stack plus its frames.
struct BehaviorContext_141112340
{
    char* data;                                             // 0x00
    char pad08[0x10 - 0x8];
    BSTSmallArray_141112340<FrameEntry_141112340, 0x10> frames;   // 0x10

    void CombatBehaviorThread_SetFailed(bool flag);
    void CombatBehaviorThread_Ascend();
    void CombatBehaviorThread_Abort();
};

extern __declspec(thread) BehaviorContext_141112340* CombatBehaviorController_pCurrentThread;

// If the behavior is the current (top) frame, finishes it (CombatBehaviorThread_SetFailed(true), CombatBehaviorThread_Ascend); otherwise CombatBehaviorThread_Abort.
void CombatBehaviorContext_Fail(void* behavior)
{
    BehaviorContext_141112340* context = CombatBehaviorController_pCurrentThread;
    if (context->data + context->frames.back().offset == behavior)
    {
        context->CombatBehaviorThread_SetFailed(true);
        context->CombatBehaviorThread_Ascend();
    }
    else
    {
        context->CombatBehaviorThread_Abort();
    }
}
}   // namespace f4m_141112340

// @f4 0x1411123a0
// CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextFindAttackLocation,CombatBehaviorContextBase> >::FindMember   combatblackboard.inl:568
namespace f4m_1411123b0 {
struct Item_1411123b0;
bool FindCombatBlackboardMember(Item_1411123b0* item, void* key);

struct List_1411123b0
{
    Item_1411123b0** data;   // 0x00
    uint32_t capacity;       // 0x08
    uint32_t pad0c;
    uint32_t size;           // 0x10
};

Item_1411123b0* CombatStaticBlackboardMemberArray_FindMember(List_1411123b0* list, void* key)
{
    uint32_t index = 0xffffffff;
    uint32_t count = list->size;
    for (uint32_t i = 0; i < count; ++i)
    {
        if (index != 0xffffffff)
            break;
        Item_1411123b0** items = list->data;
        if (FindCombatBlackboardMember(items[i], key))
            index = i;
    }
    return index != 0xffffffff ? list->data[index] : 0;
}
}   // namespace f4m_1411123b0

// @f4 0x141112430
// CombatNavmeshSearchT<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::FinishSearch   combatpathbuilder.inl:378
namespace f4m_141112440 {
struct Handler
{
    virtual bool unk00();
    virtual bool unk08();
    virtual bool unk10();
    virtual bool unk18();
    virtual bool unk20();
    virtual bool unk28();
    virtual bool unk30();
    virtual bool unk38();
    virtual bool unk40();
    virtual bool unk48();
    virtual bool Check(void* owner);
};

struct State
{
    char unk00[0x170];
    Handler* handler;
    char unk178[0x50];
    int status;
};

void CombatNavmeshSearchT_FinishSearch(State* self)
{
    if (!self->handler->Check(self))
        self->status = 2;
}
}   // namespace f4m_141112440

// @f4 0x141112460
// CombatNavmeshSearchT<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>::FinishSearch   combatpathbuilder.inl:378
namespace f4m_141112470 {
struct Virtual11
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual void F5();
	virtual void F6();
	virtual void F7();
	virtual void F8();
	virtual void F9();
	virtual bool F10(void* apArg);
};

void CombatNavmeshSearchT_FinishSearch_2(char* apThis)
{
	if (!(*reinterpret_cast<Virtual11**>(apThis + 0x170))->F10(apThis))
		*reinterpret_cast<int*>(apThis + 0x1c8) = 2;
}
}   // namespace f4m_141112470

// @f4 0x141112490
// CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>::FinishedBuilding   combatpathingrequestgeneric.inl:50
namespace f4m_1411124a0 {
void CombatPathingRequest_FinishedBuilding();

void CombatPathingRequestGeneric_FinishedBuilding(void)
{
    CombatPathingRequest_FinishedBuilding();
    return;
}
}   // namespace f4m_1411124a0

// @f4 0x1411124a0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,CombatNavmeshSearchNode,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:301
namespace f4m_1411124b0 {
struct HashEntry1124b0_1411124b0 {
    uint32_t key;                  
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    HashEntry1124b0_1411124b0* next;         
};

struct HashTable1124b0_1411124b0 {
    uint32_t unk00;                
    uint32_t bucketCount;          
    uint32_t unk08;
    uint32_t unk0c;
    HashEntry1124b0_1411124b0* end;          
};

HashEntry1124b0_1411124b0* BSTScatterTableKernel_GetAt(HashTable1124b0_1411124b0* table, HashEntry1124b0_1411124b0* buckets, uint32_t hash, uint32_t* key)
{
    HashEntry1124b0_1411124b0* found = 0;
    if (buckets != 0) {
        HashEntry1124b0_1411124b0* entry = &buckets[(table->bucketCount - 1) & hash];
        if (entry != 0 && entry->next != 0) {
            uint32_t wanted = *key;
            do {
                if (entry->key == wanted) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != table->end);
        }
    }
    return found;
}
}   // namespace f4m_1411124b0

// @f4 0x1411124f0
// CombatBehaviorStaticBlackboardBase<CombatBehaviorContextFindAttackLocation,CombatBehaviorContextBase>::GetBuffer   combatblackboard.inl:714
namespace f4m_141112500 {
// Returns the object it was given (src: reasoned name).
void* CombatBehaviorStaticBlackboardBase_GetBuffer(void* object)
{
    return object;
}
}   // namespace f4m_141112500

// @f4 0x141112500
// CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>::GetBuilderType   combatpathingrequestgeneric.h:62
namespace f4m_141112510 {
void CombatPathBuilderUtilities_GetBuilderType();

void CombatPathingRequestGeneric_GetBuilderType(void)
{
    CombatPathBuilderUtilities_GetBuilderType();
    return;
}
}   // namespace f4m_141112510

// @f4 0x141112510
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindAllyAttackLocation>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_141112520 {
extern int DAT_145ad9210;
extern unsigned char DAT_145ad9208[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type();

void* CombatBehaviorTreeNodeObjectBase_GetClassType()
{
    if ((DAT_145ad9210 & 1) == 0)
    {
        DAT_145ad9210 = DAT_145ad9210 | 1;
        BSFixedString_ctor(DAT_145ad9208, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type);
    }
    return DAT_145ad9208;
}
}   // namespace f4m_141112520

// @f4 0x141112570
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindAttackLocation>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_141112580 {
extern int DAT_145ad91f0;
extern unsigned char DAT_145ad91e8[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_2();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_2()
{
    if ((DAT_145ad91f0 & 1) == 0)
    {
        DAT_145ad91f0 = DAT_145ad91f0 | 1;
        BSFixedString_ctor(DAT_145ad91e8, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_2);
    }
    return DAT_145ad91e8;
}
}   // namespace f4m_141112580

// @f4 0x1411125d0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindHoldPositionAttackLocation>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_1411125e0 {
extern int DAT_145ad9200;
extern unsigned char DAT_145ad91f8[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_3();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_3()
{
    if ((DAT_145ad9200 & 1) == 0)
    {
        DAT_145ad9200 = DAT_145ad9200 | 1;
        BSFixedString_ctor(DAT_145ad91f8, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_3);
    }
    return DAT_145ad91f8;
}
}   // namespace f4m_1411125e0

// @f4 0x141112630
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindLateralAttackLocation>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_141112640 {
extern int DAT_145ad91e0;
extern unsigned char DAT_145ad91d8[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_4();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_4()
{
    if ((DAT_145ad91e0 & 1) == 0)
    {
        DAT_145ad91e0 = DAT_145ad91e0 | 1;
        BSFixedString_ctor(DAT_145ad91d8, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_4);
    }
    return DAT_145ad91d8;
}
}   // namespace f4m_141112640

// @f4 0x141112690
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorSetBlackboardData>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_1411126a0 {
extern int DAT_145ad9220;
extern unsigned char DAT_145ad9218[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_5();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_5()
{
    if ((DAT_145ad9220 & 1) == 0)
    {
        DAT_145ad9220 = DAT_145ad9220 | 1;
        BSFixedString_ctor(DAT_145ad9218, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_5);
    }
    return DAT_145ad9218;
}
}   // namespace f4m_1411126a0

// @f4 0x1411126f0
// CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>::GetClassType   combatpath.h:488
namespace f4m_141112700 {
void BSCRC32_GenerateCRC_2(uint32_t* crc, const char* text, uint32_t length, uint32_t flags);
uint32_t CombatObjectBase_GenerateClassType(const char* name);

extern uint32_t DAT_145ad91bc;
extern uint32_t DAT_145ad91b8;
extern uint32_t DAT_145ad91a4;
extern uint32_t DAT_145ad91a0;
extern uint32_t DAT_145a5ce5c;
extern uint32_t DAT_145a5ce58;

// CRC of a type name.
struct NameCRC
{
    uint32_t value;

    explicit NameCRC(const char* name) : value(0) { BSCRC32_GenerateCRC_2(&value, name, 0, 0); }
};

// Type ID of CombatPathingGoalPolicyFindAttackLocation, computed on first use.
inline uint32_t FindAttackLocationGoalTypeID()
{
    if (!(DAT_145ad91a4 & 1))
    {
        DAT_145ad91a4 |= 1;
        DAT_145ad91a0 = NameCRC("CombatPathingGoalPolicyFindAttackLocation").value;
    }
    return DAT_145ad91a0;
}

// Type ID of CombatPathingSearchPolicyStandard, computed on first use.
inline uint32_t StandardSearchTypeID()
{
    if (!(DAT_145a5ce5c & 1))
    {
        DAT_145a5ce5c |= 1;
        DAT_145a5ce58 = NameCRC("CombatPathingSearchPolicyStandard").value;
    }
    return DAT_145a5ce58;
}

// Type ID of the generic path request specialised for the find-attack-location goal and standard search,
// computed on first use from the IDs of its parts.
uint32_t CombatPathRequestGeneric_GetClassType()
{
    if (!(DAT_145ad91bc & 1))
    {
        DAT_145ad91bc |= 1;
        DAT_145ad91b8 = CombatObjectBase_GenerateClassType("CombatPathRequestGeneric") ^ FindAttackLocationGoalTypeID() ^ StandardSearchTypeID();
    }
    return DAT_145ad91b8;
}
}   // namespace f4m_141112700

// @f4 0x1411127d0
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::GetClassType   combatpath.h:260
namespace f4m_1411127e0 {
extern uint32_t DAT_145ad91d4;
extern uint32_t DAT_145ad91d0;
extern uint32_t DAT_145a594fc;
extern uint32_t DAT_145a594f8;

uint32_t CombatObjectBase_GenerateClassType(const char* name);
uint32_t CombatPathRequestGeneric_GetClassType();
uint32_t CombatSharedPathT_GetClassType();

// Lazily computes and caches a combined identifier.
uint32_t CombatPathT_GetClassType()
{
    if ((DAT_145ad91d4 & 1) == 0) {
        DAT_145ad91d4 |= 1;
        if ((DAT_145a594fc & 1) == 0) {
            DAT_145a594fc |= 1;
            DAT_145a594f8 = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
        }
        uint32_t base = DAT_145a594f8;
        uint32_t id = CombatPathRequestGeneric_GetClassType() ^ CombatSharedPathT_GetClassType() ^ base;
        DAT_145ad91d0 = id;
        return id;
    }
    return DAT_145ad91d0;
}
}   // namespace f4m_1411127e0

// @f4 0x141112860
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::GetClassType   combatpath.h:260
namespace f4m_141112870 {
extern uint32_t DAT_145ad91cc;
extern uint32_t DAT_145ad91c8;
extern uint32_t DAT_145a594fc;
extern uint32_t DAT_145a594f8;

uint32_t CombatObjectBase_GenerateClassType(const char* name);
uint32_t CombatPathRequestGeneric_GetClassType();
uint32_t CombatSharedPathT_GetClassType_2();

// Lazily computes and caches a combined identifier.
uint32_t CombatPathT_GetClassType_2()
{
    if ((DAT_145ad91cc & 1) == 0) {
        DAT_145ad91cc |= 1;
        if ((DAT_145a594fc & 1) == 0) {
            DAT_145a594fc |= 1;
            DAT_145a594f8 = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
        }
        uint32_t base = DAT_145a594f8;
        uint32_t id = CombatPathRequestGeneric_GetClassType() ^ CombatSharedPathT_GetClassType_2() ^ base;
        DAT_145ad91c8 = id;
        return id;
    }
    return DAT_145ad91c8;
}
}   // namespace f4m_141112870

// @f4 0x1411128f0
// CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::GetClassType   combatpath.h:260
namespace f4m_141112900 {
extern uint32_t DAT_145a594f8;
extern uint32_t DAT_145a594fc;
extern uint32_t DAT_145a59524;
extern uint32_t DAT_145a59528;
extern uint32_t DAT_145ad91c0;
extern uint32_t DAT_145ad91c4;

uint32_t CombatPathRequestGeneric_GetClassType();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_3()
{
    if ((DAT_145ad91c4 & 1) == 0) {
        DAT_145ad91c4 |= 1;
        if ((DAT_145a59528 & 1) == 0) {
            DAT_145a59528 |= 1;
            DAT_145a59524 = CombatObjectBase_GenerateClassType("CombatCoveredPath");
        }
        uint32_t value = DAT_145a59524;
        if ((DAT_145a594fc & 1) == 0) {
            DAT_145a594fc |= 1;
            DAT_145a594f8 = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
        }
        uint32_t value2 = DAT_145a594f8;
        DAT_145ad91c0 = CombatPathRequestGeneric_GetClassType() ^ value2 ^ value;
    }
    return DAT_145ad91c0;
}
}   // namespace f4m_141112900

// @f4 0x1411129a0
// CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::GetClassType   combatpath.h:260
namespace f4m_1411129b0 {
extern uint32_t DAT_145ad91b0;
extern uint32_t DAT_145ad91b4;
extern uint32_t DAT_145a594f0;
extern uint32_t DAT_145a594f4;
extern uint32_t DAT_145a594f8;
extern uint32_t DAT_145a594fc;

uint32_t CombatObjectBase_GenerateClassType(const char* name);
uint32_t CombatPathRequestGeneric_GetClassType();

inline uint32_t GetCombatPathId()
{
    if (!(DAT_145a594f4 & 1))
    {
        DAT_145a594f4 |= 1;
        return DAT_145a594f0 = CombatObjectBase_GenerateClassType("CombatPath");
    }
    return DAT_145a594f0;
}

inline uint32_t GetDestinationId()
{
    if (!(DAT_145a594fc & 1))
    {
        DAT_145a594fc |= 1;
        return DAT_145a594f8 = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
    }
    return DAT_145a594f8;
}

uint32_t CombatPathT_GetClassType_4()
{
    if (!(DAT_145ad91b4 & 1))
    {
        DAT_145ad91b4 |= 1;
        const uint32_t pathId = GetCombatPathId();
        const uint32_t destinationId = GetDestinationId();
        return DAT_145ad91b0 = CombatPathRequestGeneric_GetClassType() ^ destinationId ^ pathId;
    }
    return DAT_145ad91b0;
}
}   // namespace f4m_1411129b0

// @f4 0x141112a50
// CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>::GetClassType   combatpathingrequestgeneric.h:72
namespace f4m_141112a60 {
void BSCRC32_GenerateCRC_2(uint32_t* out, const void* src, uint32_t mode, uint32_t seed);
void BSCRC32_GenerateCRC_3(uint32_t* out, uint64_t value, uint32_t seed);

extern uint32_t DAT_145ad91ac;
extern uint32_t DAT_145ad91a8;
extern uint32_t DAT_145ad91a4;
extern uint32_t DAT_145ad91a0;
extern uint32_t DAT_145a5ce5c;
extern uint32_t DAT_145a5ce58;
extern "C" const char DAT_142d6a858[];
extern "C" const char DAT_142d0ebb0[];
extern "C" const char DAT_142d0aaf8[];

inline uint32_t StringHash(const char* text)
{
    uint32_t hash = 0;
    BSCRC32_GenerateCRC_2(&hash, text, 0, 0);
    return hash;
}

inline uint32_t KeyHash(uint64_t key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_3(&hash, key, 0);
    return hash;
}

inline uint32_t GoalPolicy()
{
    if (!(DAT_145ad91a4 & 1)) {
        DAT_145ad91a4 |= 1;
        DAT_145ad91a0 = StringHash(DAT_142d6a858);
    }
    return DAT_145ad91a0;
}

inline uint32_t SearchPolicy()
{
    if (!(DAT_145a5ce5c & 1)) {
        DAT_145a5ce5c |= 1;
        DAT_145a5ce58 = StringHash(DAT_142d0ebb0);
    }
    return DAT_145a5ce58;
}

uint32_t CombatPathingRequestGeneric_GetClassType()
{
    if (!(DAT_145ad91ac & 1)) {
        DAT_145ad91ac |= 1;
        uint64_t key = ((uint64_t)GoalPolicy() << 32) | SearchPolicy();
        DAT_145ad91a8 = StringHash(DAT_142d0aaf8) ^ KeyHash(key);
    }
    return DAT_145ad91a8;
}
}   // namespace f4m_141112a60

// @f4 0x141112b60
// CombatPathingGoalPolicyFindAttackLocation::GetClassType   combatbehaviorfindattacklocation.h:75
namespace f4m_141112b70 {
extern unsigned int DAT_145ad91a4;
extern unsigned int DAT_145ad91a0;
void BSCRC32_GenerateCRC_2(unsigned int* crc, const char* text, int mode, unsigned int seed);

// src: string (CRC32 of "CombatPathingGoalPolicyFindAttackLocation", cached in a function-local static)
unsigned int GetTypeCRC_CombatPathingGoalPolicyFindAttackLocation()
{
    if (!(DAT_145ad91a4 & 1))
    {
        DAT_145ad91a4 |= 1;
        unsigned int crc = 0;
        BSCRC32_GenerateCRC_2(&crc, "CombatPathingGoalPolicyFindAttackLocation", 0, 0);
        DAT_145ad91a0 = crc;
    }
    return DAT_145ad91a0;
}
}   // namespace f4m_141112b70

// @f4 0x141112bd0
// CombatNavmeshSearchT<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::GetGoalPolicy   combatpathbuilder.inl:554
namespace f4m_141112be0 {
extern "C" {
void BSCRC32_GenerateCRC_2(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern const uint8_t DAT_142d6a858[];
extern uint32_t DAT_145ad91a4;
extern uint32_t DAT_145ad91a0;
}

void* CombatNavmeshSearchT_GetGoalPolicy(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145ad91a4 & 1)) {
        DAT_145ad91a4 |= 1;
        uint32_t tmp = 0;
        BSCRC32_GenerateCRC_2(&tmp, DAT_142d6a858, 0, 0);
        val = tmp;
        DAT_145ad91a0 = val;
    } else {
        val = DAT_145ad91a0;
    }
    if (val == id && obj) {
        return obj + 464;
    }
    return nullptr;
}
}   // namespace f4m_141112be0

// @f4 0x141112c50
// CombatNavmeshSearchT<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>::GetGoalPolicy   combatpathbuilder.inl:554
namespace f4m_141112c60 {
// Lazily registered combat goal-policy identifier and its cached value.
extern "C" {
extern unsigned int DAT_145ad91a4;
extern unsigned int DAT_145ad91a0;
void BSCRC32_GenerateCRC_2(unsigned int* out, const char* name, unsigned int mode, unsigned int seed);
}

// Returns the goal-policy object at offset 0x1d0 when the requested policy id
// matches the FindAttackLocation goal policy, otherwise null.
void* CombatNavmeshSearchT_GetGoalPolicy_2(void* self, unsigned int policyId)
{
    unsigned int id;
    if ((DAT_145ad91a4 & 1u) == 0) {
        DAT_145ad91a4 |= 1u;
        unsigned int registered = 0;
        BSCRC32_GenerateCRC_2(&registered, "CombatPathingGoalPolicyFindAttackLocation", 0, 0);
        id = registered;
        DAT_145ad91a0 = id;
    } else {
        id = DAT_145ad91a0;
    }

    if (id == policyId && self)
        return (char*)self + 0x1d0;
    return nullptr;
}
}   // namespace f4m_141112c60

// @f4 0x141112cd0
// CombatBehaviorStaticBlackboardBase<CombatBehaviorContextFindAttackLocation,CombatBehaviorContextBase>::GetMemberSize   combatblackboard.inl:733
namespace f4m_141112ce0 {
struct Data141112ce0 {
    char pad00[0x18];
    uint32_t value;  // 18
};
// The object's data block.
Data141112ce0* BSTSingletonImplicit_QInstance(void* object);

// The 32-bit value at +0x18 of the object's data block.
uint32_t CombatBehaviorStaticBlackboardBase_GetMemberSize(void* object)
{
    return BSTSingletonImplicit_QInstance(object)->value;
}
}   // namespace f4m_141112ce0

// @f4 0x141112cf0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,CombatNavmeshSearchNode,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:236
namespace f4m_141112d00 {
class ScatterTable
{
public:
    struct Entry
    {
        uint8_t unknown000[0x30];
        void* unknown030;
    };

    Entry* BSTScatterTableKernel_GetNewEntry(Entry* entries);

    uint8_t unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
};

ScatterTable::Entry* ScatterTable::BSTScatterTableKernel_GetNewEntry(Entry* entries)
{
    Entry* entry = 0;
    if (freeCount != 0)
    {
        uint32_t mask = capacity - 1;
        do
        {
            freeIndex = (freeIndex - 1) & mask;
            Entry* candidate = &entries[freeIndex];
            if (candidate->unknown030 == 0)
                entry = candidate;
        } while (entry == 0);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_141112d00

// @f4 0x141113910
// CombatBehaviorContext<CombatBehaviorContextFindAttackLocation>::GetObjectExtraSize   combatbehaviorcontext.inl:67
namespace f4m_141113920 {
void *BSTSingletonImplicit_QInstance();

int CombatBehaviorContext_GetObjectExtraSize() {
  char *result = static_cast<char *>(BSTSingletonImplicit_QInstance());
  uint32_t value = *reinterpret_cast<const uint32_t *>(result + 0x18);
  return (value + 3) & 0xfffffffc;
}
}   // namespace f4m_141113920

// @f4 0x141113930
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::GetObjectType   combatpath.h:259
namespace f4m_141113940 {
void CombatPathT_GetClassType();

void CombatPathT_GetObjectType(void)
{
    CombatPathT_GetClassType();
    return;
}
}   // namespace f4m_141113940

// @f4 0x141113940
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::GetObjectType   combatpath.h:259
namespace f4m_141113950 {
void CombatPathT_GetClassType_2();

void CombatPathT_GetObjectType_2(void)
{
    CombatPathT_GetClassType_2();
    return;
}
}   // namespace f4m_141113950

// @f4 0x141113950
// CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::GetObjectType   combatpath.h:259
namespace f4m_141113960 {
void CombatPathT_GetClassType_3();

void CombatPathT_GetObjectType_3(void)
{
    CombatPathT_GetClassType_3();
    return;
}
}   // namespace f4m_141113960

// @f4 0x141113960
// CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::GetObjectType   combatpath.h:259
namespace f4m_141113970 {
void CombatPathT_GetClassType_4();

void CombatPathT_GetObjectType_4(void)
{
    CombatPathT_GetClassType_4();
    return;
}
}   // namespace f4m_141113970

// @f4 0x141113970
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,CombatNavmeshSearchNode,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:171
namespace f4m_141113980 {
// BSTScatterTableKernel_GetOccupied: the first entry in [a_begin, a_end) whose pointer at +0x30 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry_141113980 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    void*    value;  // 30
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty_141113980(const Entry_141113980* a_it, const Entry_141113980* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry_141113980* BSTScatterTableKernel_GetOccupied(Entry_141113980* a_begin, Entry_141113980* a_end)
{
    while (IsEmpty_141113980(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace f4m_141113980

// @f4 0x141113990
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::GetPathDestinatio   combatpath.inl:45
namespace f4m_1411139a0 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t DAT_142d08f58[];
extern uint32_t DAT_145a594fc;
extern uint32_t DAT_145a594f8;
}

void* CombatPathT_GetPathDestination(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145a594fc & 1)) {
        DAT_145a594fc |= 1;
        val = CombatObjectBase_GenerateClassType(DAT_142d08f58);
        DAT_145a594f8 = val;
    } else {
        val = DAT_145a594f8;
    }
    if (val == id && obj) {
        return obj + 392;
    }
    return nullptr;
}
}   // namespace f4m_1411139a0

// @f4 0x141113a00
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::GetPathDestination   combatpath.inl:45
namespace f4m_141113a10 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t DAT_142d08f58[];
extern uint32_t DAT_145a594fc;
extern uint32_t DAT_145a594f8;
}

void* CombatPathT_GetPathDestination_2(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145a594fc & 1)) {
        DAT_145a594fc |= 1;
        val = CombatObjectBase_GenerateClassType(DAT_142d08f58);
        DAT_145a594f8 = val;
    } else {
        val = DAT_145a594f8;
    }
    if (val == id && obj) {
        return obj + 336;
    }
    return nullptr;
}
}   // namespace f4m_141113a10

// @f4 0x141113a70
// CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::GetPathDestination   combatpath.inl:45
namespace f4m_141113a80 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t DAT_142d08f58[];
extern uint32_t DAT_145a594fc;
extern uint32_t DAT_145a594f8;
}

void* CombatPathT_GetPathDestination_3(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145a594fc & 1)) {
        DAT_145a594fc |= 1;
        val = CombatObjectBase_GenerateClassType(DAT_142d08f58);
        DAT_145a594f8 = val;
    } else {
        val = DAT_145a594f8;
    }
    if (val == id && obj) {
        return obj + 304;
    }
    return nullptr;
}
}   // namespace f4m_141113a80

// @f4 0x141113ae0
// CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::GetPathDestination   combatpath.inl:45
namespace f4m_141113af0 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t DAT_142d08f58[];
extern uint32_t DAT_145a594fc;
extern uint32_t DAT_145a594f8;
}

void* CombatPathT_GetPathDestination_4(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145a594fc & 1)) {
        DAT_145a594fc |= 1;
        val = CombatObjectBase_GenerateClassType(DAT_142d08f58);
        DAT_145a594f8 = val;
    } else {
        val = DAT_145a594f8;
    }
    if (val == id && obj) {
        return obj + 248;
    }
    return nullptr;
}
}   // namespace f4m_141113af0

// @f4 0x141113b50
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::GetPathRequest   combatpath.inl:36
namespace f4m_141113b60 {
// The sub-object handed out at 0xD0.
struct SubObject
{
    int unk00;
};

// The object being queried.
struct SomeObject
{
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
    SubObject target;  // D0
};

uint32_t CombatPathRequestGeneric_GetClassType(SomeObject* object);

// Hands out the sub-object when the object reports the wanted kind.
SubObject* CombatPathT_GetPathRequest(SomeObject* object, uint32_t kind)
{
    if (CombatPathRequestGeneric_GetClassType(object) == kind && object != 0)
        return &object->target;
    return 0;
}
}   // namespace f4m_141113b60

// @f4 0x141113b90
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::GetPathRequest   combatpath.inl:36
namespace f4m_141113ba0 {
int CombatPathRequestGeneric_GetClassType(void* a1);

void* CombatPathT_GetPathRequest_2(void* a1, int a2)
{
    int result = CombatPathRequestGeneric_GetClassType(a1);
    if (result == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0x98;
    }
    return nullptr;
}
}   // namespace f4m_141113ba0

// @f4 0x141113bd0
// CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::GetPathRequest   combatpath.inl:36
namespace f4m_141113be0 {
int CombatPathRequestGeneric_GetClassType(void* a1);

void* CombatPathT_GetPathRequest_3(void* a1, int a2)
{
    int result = CombatPathRequestGeneric_GetClassType(a1);
    if (result == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0x78;
    }
    return nullptr;
}
}   // namespace f4m_141113be0

// @f4 0x141113c10
// CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::GetPathRequest   combatpath.inl:36
namespace f4m_141113c20 {
int CombatPathRequestGeneric_GetClassType(void* a1);

void* CombatPathT_GetPathRequest_4(void* a1, int a2)
{
    int result = CombatPathRequestGeneric_GetClassType(a1);
    if (result == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0x40;
    }
    return nullptr;
}
}   // namespace f4m_141113c20

// @f4 0x141113c50
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::GetPathType   combatpath.h:262
namespace f4m_141113c60 {
void CombatSharedPathT_GetClassType();

void CombatPathT_GetPathType(void)
{
    CombatSharedPathT_GetClassType();
    return;
}
}   // namespace f4m_141113c60

// @f4 0x141113c60
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::GetPathType   combatpath.h:262
namespace f4m_141113c70 {
void CombatSharedPathT_GetClassType_2();

void CombatPathT_GetPathType_2(void)
{
    CombatSharedPathT_GetClassType_2();
    return;
}
}   // namespace f4m_141113c70

// @f4 0x141113c70
// CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::GetPathType   combatpath.h:262
namespace f4m_141113c80 {
extern uint32_t DAT_145a59528, DAT_145a59524;
extern const char DAT_142d09110[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatCoveredPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_3() {
    if (!(DAT_145a59528 & 1)) {
        DAT_145a59528 |= 1;
        return DAT_145a59524 = CombatObjectBase_GenerateClassType(DAT_142d09110);
    }
    return DAT_145a59524;
}
}   // namespace f4m_141113c80

// @f4 0x141113cb0
// CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::GetPathType   combatpath.h:262
namespace f4m_141113cc0 {
extern uint32_t DAT_145a594f4, DAT_145a594f0;
extern const char DAT_142d08f48[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_4() {
    if (!(DAT_145a594f4 & 1)) {
        DAT_145a594f4 |= 1;
        return DAT_145a594f0 = CombatObjectBase_GenerateClassType(DAT_142d08f48);
    }
    return DAT_145a594f0;
}
}   // namespace f4m_141113cc0

// @f4 0x141113d00
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::GetPathingRequest   combatpath.h:275
namespace f4m_141113d10 {
struct Object {
    uint8_t pad0[0xd0];
    void* field_d0;
};

void* CombatPathT_GetPathingRequest(Object* obj)
{
    return obj->field_d0;
}
}   // namespace f4m_141113d10

// @f4 0x141113d10
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::GetPathingRequest   combatpath.h:275
namespace f4m_141113d20 {
struct Object {
    uint8_t pad0[0x98];
    void* field;
};

void* CombatPathT_GetPathingRequest_2(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_141113d20

// @f4 0x141113d20
// CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::GetPathingRequest   combatpath.h:275
namespace f4m_141113d30 {
struct UnkObject {
    uint64_t unk00;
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
    void* unk78;
};

void* CombatPathT_GetPathingRequest_3(UnkObject* self) {
    return self->unk78;
}
}   // namespace f4m_141113d30

// @f4 0x141113d30
// CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::GetPathingRequest   combatpath.h:275
namespace f4m_141113d40 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

void* CombatPathT_GetPathingRequest_4(UnkObject* self) {
    return self->unk40;
}
}   // namespace f4m_141113d40

// @f4 0x141113d40
// CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard> >::GetRequest   combatpath.h:293
namespace f4m_141113d50 {
// Returns the pointer the given wait handle holds.
void* CombatPathRequest_GetRequest(void* const* handle)
{
    return *handle;
}
}   // namespace f4m_141113d50

// @f4 0x141113d50
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::GetRequest   combatpath.h:274
namespace f4m_141113d60 {
struct Object {
    uint8_t pad0[0xd0];
    void* field_d0;
};

void* CombatPathT_GetRequest(Object* obj)
{
    return obj->field_d0;
}
}   // namespace f4m_141113d60

// @f4 0x141113d60
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::GetRequest   combatpath.h:274
namespace f4m_141113d70 {
struct Object {
    uint8_t pad0[0x98];
    void* field;
};

void* CombatPathT_GetRequest_2(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_141113d70

// @f4 0x141113d70
// CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::GetRequest   combatpath.h:274
namespace f4m_141113d80 {
struct UnkObject {
    uint64_t unk00;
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
    void* unk78;
};

void* CombatPathT_GetRequest_3(UnkObject* self) {
    return self->unk78;
}
}   // namespace f4m_141113d80

// @f4 0x141113d80
// CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::GetRequest   combatpath.h:274
namespace f4m_141113d90 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

void* CombatPathT_GetRequest_4(UnkObject* self) {
    return self->unk40;
}
}   // namespace f4m_141113d90

// @f4 0x141113d90
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::GetRequestType   combatpath.h:263
namespace f4m_141113da0 {
void CombatPathRequestGeneric_GetClassType();

void CombatPathT_GetRequestType(void)
{
    CombatPathRequestGeneric_GetClassType();
    return;
}
}   // namespace f4m_141113da0

// @f4 0x141113da0
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::GetRequestType   combatpath.h:263
namespace f4m_141113db0 {
void CombatPathRequestGeneric_GetClassType();

void CombatPathT_GetRequestType_2(void)
{
    CombatPathRequestGeneric_GetClassType();
    return;
}
}   // namespace f4m_141113db0

// @f4 0x141113db0
// CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::GetRequestType   combatpath.h:263
namespace f4m_141113dc0 {
void CombatPathRequestGeneric_GetClassType();

void CombatPathT_GetRequestType_3(void)
{
    CombatPathRequestGeneric_GetClassType();
    return;
}
}   // namespace f4m_141113dc0

// @f4 0x141113dc0
// CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::GetRequestType   combatpath.h:263
namespace f4m_141113dd0 {
void CombatPathRequestGeneric_GetClassType();

void CombatPathT_GetRequestType_4(void)
{
    CombatPathRequestGeneric_GetClassType();
    return;
}
}   // namespace f4m_141113dd0

// @f4 0x141113dd0
// CombatNavmeshSearchT<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::GetSearchPolicy   combatpathbuilder.inl:563
namespace f4m_141113de0 {
extern "C" {
void BSCRC32_GenerateCRC_2(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern const uint8_t DAT_142d0ebb0[];
extern uint32_t DAT_145a5ce5c;
extern uint32_t DAT_145a5ce58;
}

void* CombatNavmeshSearchT_GetSearchPolicy(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145a5ce5c & 1)) {
        DAT_145a5ce5c |= 1;
        uint32_t tmp = 0;
        BSCRC32_GenerateCRC_2(&tmp, DAT_142d0ebb0, 0, 0);
        val = tmp;
        DAT_145a5ce58 = val;
    } else {
        val = DAT_145a5ce58;
    }
    if (val == id && obj) {
        return obj + 616;
    }
    return nullptr;
}
}   // namespace f4m_141113de0

// @f4 0x141113e50
// CombatNavmeshSearchT<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>::GetSearchPolicy   combatpathbuilder.inl:563
namespace f4m_141113e60 {
extern "C" {
void BSCRC32_GenerateCRC_2(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern const uint8_t DAT_142d0ebb0[];
extern uint32_t DAT_145a5ce5c;
extern uint32_t DAT_145a5ce58;
}

void* CombatNavmeshSearchT_GetSearchPolicy_2(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145a5ce5c & 1)) {
        DAT_145a5ce5c |= 1;
        uint32_t tmp = 0;
        BSCRC32_GenerateCRC_2(&tmp, DAT_142d0ebb0, 0, 0);
        val = tmp;
        DAT_145a5ce58 = val;
    } else {
        val = DAT_145a5ce58;
    }
    if (val == id && obj) {
        return obj + 616;
    }
    return nullptr;
}
}   // namespace f4m_141113e60

// @f4 0x141113ed0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindAllyAttackLocation>::GetType   combatbehaviortreenode.h:91
namespace f4m_141113ee0 {
extern int DAT_145ad9210;
extern unsigned char DAT_145ad9208[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type();

void* CombatBehaviorTreeNodeObjectBase_GetType()
{
    if ((DAT_145ad9210 & 1) == 0)
    {
        DAT_145ad9210 = DAT_145ad9210 | 1;
        BSFixedString_ctor(DAT_145ad9208, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type);
    }
    return DAT_145ad9208;
}
}   // namespace f4m_141113ee0

// @f4 0x141113f30
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindAttackLocation>::GetType   combatbehaviortreenode.h:91
namespace f4m_141113f40 {
extern int DAT_145ad91f0;
extern unsigned char DAT_145ad91e8[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_2();

void* CombatBehaviorTreeNodeObjectBase_GetType_2()
{
    if ((DAT_145ad91f0 & 1) == 0)
    {
        DAT_145ad91f0 = DAT_145ad91f0 | 1;
        BSFixedString_ctor(DAT_145ad91e8, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_2);
    }
    return DAT_145ad91e8;
}
}   // namespace f4m_141113f40

// @f4 0x141113f90
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindHoldPositionAttackLocation>::GetType   combatbehaviortreenode.h:91
namespace f4m_141113fa0 {
struct FixedString;
void BSFixedString_ctor(FixedString* name, const char* text);
void GetClassType_2_destroy_type_3();
int atexit_f(void (*cleanup)());

struct FixedString
{
    const char* text;
    explicit FixedString(const char* value)
    {
        BSFixedString_ctor(this, value);
    }
};

extern FixedString DAT_145ad91f8;
extern uint32_t DAT_145ad9200;

const FixedString* CombatBehaviorTreeNodeObjectBase_GetType_3()
{
    if (!(DAT_145ad9200 & 1))
    {
        DAT_145ad9200 |= 1;
        DAT_145ad91f8.FixedString::FixedString("CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_3);
    }
    return &DAT_145ad91f8;
}
}   // namespace f4m_141113fa0

// @f4 0x141113ff0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindLateralAttackLocation>::GetType   combatbehaviortreenode.h:91
namespace f4m_141114000 {
// The C runtime's exit-handler registration; used to destroy a static object.
extern "C" int atexit_f(void (__cdecl* function)(void));

// Builds a fixed string from a literal.  src: reasoned name
extern "C" void BSFixedString_ctor(BSFixedString* self, const char* name);

// The one-time "CombatBehaviorTreeNodeObject" name, its construction flag and
// the destructor the exit handler runs.
extern "C" BSFixedString DAT_145ad91d8;
extern "C" uint32_t DAT_145ad91e0;
extern "C" char GetClassType_2_destroy_type_6;

// Returns the shared name of a node object, building it on first use.  src: RTTI
BSFixedString* CombatBehaviorTreeNodeObjectBase_GetType_4()
{
    if ((DAT_145ad91e0 & 1) == 0) {
        DAT_145ad91e0 |= 1;
        BSFixedString_ctor(&DAT_145ad91d8, "CombatBehaviorTreeNodeObject");
        atexit_f(reinterpret_cast<void (__cdecl*)(void)>(&GetClassType_2_destroy_type_6));
    }
    return &DAT_145ad91d8;
}
}   // namespace f4m_141114000

// @f4 0x141114050
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorSetBlackboardData>::GetType   combatbehaviortreenode.h:91
namespace f4m_141114060 {
// Interned engine string (BSFixedString: one pointer into the string pool).
struct FixedString
{
    const char* data;
};

extern uint32_t DAT_145ad9220;
extern FixedString DAT_145ad9218;

void BSFixedString_ctor(FixedString* string, const char* text);
int atexit_f(void (*function)());
void GetClassType_2_destroy_type_7();

// Combat behavior tree node object (CombatBehaviorTreeNodeObjectBase<CombatBehaviorSetBlackboardData...>).
struct CombatBehaviorNodeObject
{
    void* vtable;

    const FixedString* CombatBehaviorTreeNodeObjectBase_GetType_5() const;
};

// The node type name, built on first use and released at exit.
const FixedString* CombatBehaviorNodeObject::CombatBehaviorTreeNodeObjectBase_GetType_5() const
{
    if (!(DAT_145ad9220 & 1))
    {
        DAT_145ad9220 |= 1;
        BSFixedString_ctor(&DAT_145ad9218, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_7);
    }
    return &DAT_145ad9218;
}
}   // namespace f4m_141114060

// @f4 0x1411140b0
// CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>::GetType   combatpathingrequestgeneric.h:71
namespace f4m_1411140c0 {
void CombatPathingRequestGeneric_GetClassType();

void CombatPathingRequestGeneric_GetType(void)
{
    CombatPathingRequestGeneric_GetClassType();
    return;
}
}   // namespace f4m_1411140c0

// @f4 0x1411140c0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,CombatNavmeshSearchNode,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:217
namespace f4m_1411140d0 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 0x4);
    uint64_t masked_idx = static_cast<uint64_t>(val - 1);
    
    masked_idx &= r8;
    masked_idx *= 0x38;
    
    return masked_idx + rdx;
}
}   // namespace f4m_1411140d0

// @f4 0x1411140e0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,CombatNavmeshSearchNode,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:215
namespace f4m_1411140f0 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_2(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 0x4);
    uint64_t masked_idx = static_cast<uint64_t>(val - 1);
    
    masked_idx &= r8;
    masked_idx *= 0x38;
    
    return masked_idx + rdx;
}
}   // namespace f4m_1411140f0

// @f4 0x141114100
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,CombatNavmeshSearchNode,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:213
namespace f4m_141114110 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_141114110

// @f4 0x141114110
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,CombatNavmeshSearchNode,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:701
namespace f4m_141114120 {
struct EntryNode0120_141114120
{
    void* data;
};

void BSTScatterTableKernel_InitializeTable(uint32_t* bucketCount, void* bucket)
{
    if (!bucket)
        return;

    uint32_t count = *(uint32_t*)((uint8_t*)bucketCount + 4);
    if (!count)
        return;

    EntryNode0120_141114120* entry = (EntryNode0120_141114120*)((uint8_t*)bucket + 0x30);
    while (count--) {
        entry->data = 0;
        entry = (EntryNode0120_141114120*)((uint8_t*)entry + 0x38);
    }
}
}   // namespace f4m_141114120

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

// @f4 0x141114980
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindAttackLocation>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_141114990 {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorFindAttackLocation_LoadGame(void* self, void* param);

struct Container_141114990 {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

extern "C" void CombatBehaviorTreeNodeObjectBase_LoadGame(Container_141114990* self, Container_141114990* param_rdx, void* param_r8)
{
    uint32_t newSize = param_rdx->unk0c + 0x18;
    CombatBehaviorStack_CheckBuffer(param_rdx, newSize);
    uint32_t oldSize = param_rdx->unk0c;
    param_rdx->unk0c = newSize;
    uint8_t* entry = (uint8_t*)param_rdx->unk00 + oldSize;
    if (entry != nullptr) {
        *(uint32_t*)(entry + 0x10) = 0xff7fffff;
        *(uint32_t*)(entry + 0x14) = 0xff7fffff;
        *(uint64_t*)(entry + 0) = 0;
        *(uint64_t*)(entry + 8) = 0;
    }
    uint8_t* target = (uint8_t*)param_rdx->unk00 + param_rdx->unk120;
    CombatBehaviorFindAttackLocation_LoadGame(target, param_r8);
}
}   // namespace f4m_141114990

// @f4 0x141114a90
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindLateralAttackLocation>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_141114aa0 {
// Byte stack the behavior tree builds its contexts on.
struct CombatBehaviorStack
{
    uint8_t* data;        // 0x00
    uint32_t capacity;    // 0x08
    uint32_t top;         // 0x0c
    uint8_t pad10[0x110];
    uint32_t nodeOffset;  // 0x120

    uint32_t Allocate(uint32_t size);
};

void CombatBehaviorStack_CheckBuffer(CombatBehaviorStack* stack, uint32_t size);

// Reserves size bytes on top of the stack and returns their offset.
inline uint32_t CombatBehaviorStack::Allocate(uint32_t size)
{
    uint32_t newTop = top + size;
    CombatBehaviorStack_CheckBuffer(this, newTop);
    uint32_t offset = top;
    top = newTop;
    return offset;
}

// Lateral attack location search state: two references and two scores starting at the lowest float.
struct LateralAttackLocationData
{
    void* first;
    void* second;
    float bestScore;
    float secondScore;

    LateralAttackLocationData() : first(0), second(0), bestScore(-3.402823466e+38f), secondScore(-3.402823466e+38f) {}
};

void CombatBehaviorFindLateralAttackLocation_LoadGame(void* node, void* source);

struct FindLateralAttackLocationNode
{
    void CombatBehaviorTreeNodeObjectBase_LoadGame_2(CombatBehaviorStack* stack, void* source);
};

// Pushes fresh search state onto the stack, then hands over to the node recorded on the stack.
void FindLateralAttackLocationNode::CombatBehaviorTreeNodeObjectBase_LoadGame_2(CombatBehaviorStack* stack, void* source)
{
    uint32_t offset = stack->Allocate(sizeof(LateralAttackLocationData));
    new (stack->data + offset) LateralAttackLocationData();
    CombatBehaviorFindLateralAttackLocation_LoadGame(stack->data + stack->nodeOffset, source);
}
}   // namespace f4m_141114aa0

// @f4 0x141114b00
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorSetBlackboardData>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_141114b10 {
void CombatBehaviorStack_CheckBuffer(void*, int);

void CombatBehaviorTreeNodeObjectBase_LoadGame_3(void* apArg1, void* apArg2)
{
    int offset = *(int*)((uintptr_t)apArg2 + 0xc);
    offset += 4;
    CombatBehaviorStack_CheckBuffer(apArg2, offset);
    *(int*)((uintptr_t)apArg2 + 0xc) = offset;
}
}   // namespace f4m_141114b10

// @f4 0x141114bd0
// CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>::LoadGame   combatpath.inl:207
namespace f4m_141114be0 {
// Reference-counted object: the count at +8, deletion through the second virtual.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	void IncRefCount() { _InterlockedIncrement(&m_refCount); }

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	NiPointer& operator=(T* a_object)
	{
		T* old = m_object;
		if (old != a_object) {
			if (a_object) {
				a_object->IncRefCount();
			}
			m_object = a_object;
			if (old) {
				old->DecRefCount();
			}
		}
		return *this;
	}

	T* m_object;
};

struct LoadSource;

struct SubRecord198
{
	void* m_data;  // 00
};

void CombatRange_LoadGame(SubRecord198* a_record, LoadSource* a_source);
NiRefObject* CombatObjectT_Load(LoadSource* a_source);

struct SubRecordA0
{
	void* m_data;  // 00
};

void CombatPathingSearchPolicyStandard_LoadGame(SubRecordA0* a_record, LoadSource* a_source);

class LoadedObjectWithRecords;

void CombatPathRequest_LoadGame(LoadedObjectWithRecords* a_object, LoadSource* a_source);

// Loads the first part through CombatPathRequest_LoadGame, then the object pointer at +0x30, the records at +0x38 and +0x40 and
// the record at +0xa0 from the source.
class LoadedObjectWithRecords
{
public:
	void CombatPathRequestGeneric_LoadGame(LoadSource* a_source);

	void*                  unk00;     // 00
	void*                  unk08;     // 08
	void*                  unk10;     // 10
	void*                  unk18;     // 18
	void*                  unk20;     // 20
	void*                  unk28;     // 28
	NiPointer<NiRefObject> m_object;  // 30
	SubRecord198           m_first;   // 38
	SubRecord198           m_second;  // 40
	void*                  unk48;     // 48
	void*                  unk50;     // 50
	void*                  unk58;     // 58
	void*                  unk60;     // 60
	void*                  unk68;     // 68
	void*                  unk70;     // 70
	void*                  unk78;     // 78
	void*                  unk80;     // 80
	void*                  unk88;     // 88
	void*                  unk90;     // 90
	void*                  unk98;     // 98
	SubRecordA0            m_third;   // A0
};

void LoadedObjectWithRecords::CombatPathRequestGeneric_LoadGame(LoadSource* a_source)
{
	CombatPathRequest_LoadGame(this, a_source);
	m_object = CombatObjectT_Load(a_source);
	CombatRange_LoadGame(&m_first, a_source);
	CombatRange_LoadGame(&m_second, a_source);
	CombatPathingSearchPolicyStandard_LoadGame(&m_third, a_source);
}
}   // namespace f4m_141114be0

// @f4 0x141114c50
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::LoadGame   combatpath.inl:73
namespace f4m_141114c60 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void UpdatePath(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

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
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    int mode;
    uint32_t unkBC;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t subD0_00;
    uint64_t subD0_08;
    uint64_t subD0_10;
    uint64_t subD0_18;
    uint64_t subD0_20;
    uint64_t subD0_28;
    uint64_t subD0_30;
    uint64_t subD0_38;
    uint64_t subD0_40;
    uint64_t subD0_48;
    uint64_t subD0_50;
    uint64_t subD0_58;
    uint64_t subD0_60;
    uint64_t subD0_68;
    uint64_t subD0_70;
    uint64_t subD0_78;
    uint64_t subD0_80;
    uint64_t subD0_88;
    uint64_t subD0_90;
    uint64_t subD0_98;
    uint64_t subD0_a0;
    uint64_t subD0_a8;
    uint64_t subD0_b0;
    uint64_t sub188;
};

extern "C" {
void CombatSharedPathT_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequestGeneric_LoadGame(void* sub, void* arg);
void CombatPathDestinationLocation_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, RefCounted** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* DAT_145a5c770;
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
}

void CombatPathT::UpdatePath(void* arg) {
    CombatSharedPathT_LoadGame(this, arg);
    CombatPathRequestGeneric_LoadGame(&subD0_00, arg);
    CombatPathDestinationLocation_LoadGame(&sub188, arg);
    if (mode == 8) {
        TempObj obj;
        PathingStreamLoadGame_ctor(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_SetPath(DAT_145a5c770, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, p, false);
        }
        PathingStreamLoadGame_dtor(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_QueueRequest(DAT_145a5c770, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace f4m_141114c60

// @f4 0x141114dc0
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::LoadGame   combatpath.inl:73
namespace f4m_141114dd0 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void CombatPathT_LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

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
    int mode;
    uint32_t unk84;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t sub1_00;
    uint64_t sub1_08;
    uint64_t sub1_10;
    uint64_t sub1_18;
    uint64_t sub1_20;
    uint64_t sub1_28;
    uint64_t sub1_30;
    uint64_t sub1_38;
    uint64_t sub1_40;
    uint64_t sub1_48;
    uint64_t sub1_50;
    uint64_t sub1_58;
    uint64_t sub1_60;
    uint64_t sub1_68;
    uint64_t sub1_70;
    uint64_t sub1_78;
    uint64_t sub1_80;
    uint64_t sub1_88;
    uint64_t sub1_90;
    uint64_t sub1_98;
    uint64_t sub1_a0;
    uint64_t sub1_a8;
    uint64_t sub1_b0;
    uint64_t sub2;
};

extern "C" {
void CombatSharedPathT_LoadGame_2(CombatPathT* self, void* arg);
void CombatPathRequestGeneric_LoadGame(void* sub, void* arg);
void CombatPathDestinationLocation_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, RefCounted** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* DAT_145a5c770;
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
}

void CombatPathT::CombatPathT_LoadGame(void* arg) {
    CombatSharedPathT_LoadGame_2(this, arg);
    CombatPathRequestGeneric_LoadGame(&sub1_00, arg);
    CombatPathDestinationLocation_LoadGame(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        PathingStreamLoadGame_ctor(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_SetPath(DAT_145a5c770, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, p, false);
        }
        PathingStreamLoadGame_dtor(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_QueueRequest(DAT_145a5c770, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace f4m_141114dd0

// @f4 0x141114f30
// CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::LoadGame   combatpath.inl:73
namespace f4m_141114f40 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void CombatPathT_LoadGame_2(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    int mode;
    uint32_t unk44;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t sub1;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t sub2;
};

extern "C" {
void CombatCoveredPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequestGeneric_LoadGame(void* sub, void* arg);
void CombatPathDestinationLocation_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, RefCounted** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* DAT_145a5c770;
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
}

void CombatPathT::CombatPathT_LoadGame_2(void* arg) {
    CombatCoveredPath_LoadGame(this, arg);
    CombatPathRequestGeneric_LoadGame(&sub1, arg);
    CombatPathDestinationLocation_LoadGame(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        PathingStreamLoadGame_ctor(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_SetPath(DAT_145a5c770, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, p, false);
        }
        PathingStreamLoadGame_dtor(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_QueueRequest(DAT_145a5c770, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace f4m_141114f40

// @f4 0x1411150a0
// CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::LoadGame   combatpath.inl:73
namespace f4m_1411150b0 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void CombatPathT_LoadGame_3(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

    uint64_t unk08;
    uint32_t unk10;
    int mode;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t sub1;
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
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t sub2;
};

extern "C" {
void CombatPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequestGeneric_LoadGame(void* sub, void* arg);
void CombatPathDestinationLocation_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, RefCounted** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* DAT_145a5c770;
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
}

void CombatPathT::CombatPathT_LoadGame_3(void* arg) {
    CombatPath_LoadGame(this, arg);
    CombatPathRequestGeneric_LoadGame(&sub1, arg);
    CombatPathDestinationLocation_LoadGame(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        PathingStreamLoadGame_ctor(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_SetPath(DAT_145a5c770, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, p, false);
        }
        PathingStreamLoadGame_dtor(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_QueueRequest(DAT_145a5c770, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace f4m_1411150b0

// @f4 0x141115210
// CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>::LoadGame   combatpathingrequestgeneric.inl:73
namespace f4m_141115220 {
// Reference-counted object: the count at +8, deletion through the second virtual.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	void IncRefCount() { _InterlockedIncrement(&m_refCount); }

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	NiPointer& operator=(T* a_object)
	{
		T* old = m_object;
		if (old != a_object) {
			if (a_object) {
				a_object->IncRefCount();
			}
			m_object = a_object;
			if (old) {
				old->DecRefCount();
			}
		}
		return *this;
	}

	T* m_object;
};

struct LoadSource;

struct SubRecord198
{
	void* m_data;  // 00
};

struct SubRecord200
{
	void* m_data;  // 00
};

void CombatRange_LoadGame(SubRecord198* a_record, LoadSource* a_source);
NiRefObject* CombatObjectT_Load(LoadSource* a_source);

class LoadedObjectBase
{
public:
	void CombatPathingRequest_LoadGame(LoadSource* a_source);

	void* unk000;  // 000
	void* unk008;  // 008
	void* unk010;  // 010
	void* unk018;  // 018
	void* unk020;  // 020
	void* unk028;  // 028
	void* unk030;  // 030
	void* unk038;  // 038
	void* unk040;  // 040
	void* unk048;  // 048
	void* unk050;  // 050
	void* unk058;  // 058
	void* unk060;  // 060
	void* unk068;  // 068
	void* unk070;  // 070
	void* unk078;  // 078
	void* unk080;  // 080
	void* unk088;  // 088
	void* unk090;  // 090
	void* unk098;  // 098
	void* unk0A0;  // 0A0
	void* unk0A8;  // 0A8
	void* unk0B0;  // 0B0
	void* unk0B8;  // 0B8
	void* unk0C0;  // 0C0
	void* unk0C8;  // 0C8
	void* unk0D0;  // 0D0
	void* unk0D8;  // 0D8
	void* unk0E0;  // 0E0
	void* unk0E8;  // 0E8
	void* unk0F0;  // 0F0
	void* unk0F8;  // 0F8
	void* unk100;  // 100
	void* unk108;  // 108
	void* unk110;  // 110
	void* unk118;  // 118
	void* unk120;  // 120
	void* unk128;  // 128
	void* unk130;  // 130
	void* unk138;  // 138
	unsigned int unk140;  // 140
	unsigned int unk144;  // 144
	unsigned int unk148;  // 148
	unsigned int unk14C;  // 14C
	unsigned int unk150;  // 150
	unsigned int unk154;  // 154
	NiPointer<NiRefObject> unk158;  // 158
	void* unk160;  // 160
	void* unk168;  // 168
	void* unk170;  // 170
	void* unk178;  // 178
	void* unk180;  // 180
	void* unk188;  // 188
};

void CombatPathingSearchPolicyStandard_LoadGame(SubRecord200* a_record, LoadSource* a_source);

class LoadedObject : public LoadedObjectBase
{
public:
	void CombatPathingRequestGeneric_LoadGame(LoadSource* a_source);

	NiPointer<NiRefObject>  m_object;    // 190
	SubRecord198            m_record198; // 198
	SubRecord198            m_record1A0; // 1A0
	void*                   unk1A8;    // 1A8
	void*                   unk1B0;    // 1B0
	void*                   unk1B8;    // 1B8
	void*                   unk1C0;    // 1C0
	void*                   unk1C8;    // 1C8
	void*                   unk1D0;    // 1D0
	void*                   unk1D8;    // 1D8
	void*                   unk1E0;    // 1E0
	void*                   unk1E8;    // 1E8
	void*                   unk1F0;    // 1F0
	void*                   unk1F8;    // 1F8
	SubRecord200            m_record200; // 200
};

void LoadedObject::CombatPathingRequestGeneric_LoadGame(LoadSource* a_source)
{
	LoadedObjectBase::CombatPathingRequest_LoadGame(a_source);
	m_object = CombatObjectT_Load(a_source);
	CombatRange_LoadGame(&m_record198, a_source);
	CombatRange_LoadGame(&m_record1A0, a_source);
	CombatPathingSearchPolicyStandard_LoadGame(&m_record200, a_source);
}
}   // namespace f4m_141115220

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

// @f4 0x1411153b0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,CombatNavmeshSearchNode,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:148
namespace f4m_1411153c0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_1411153c0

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

// @f4 0x141115410
// BSTHashMapBase<BSTHashMapTraits<unsigned int,CombatNavmeshSearchNode,BSTDefaultScatterTable<unsigned int,CombatNavmeshSearchNode> > >::QContainsKey   bsthashmap.h:216
namespace f4m_141115420 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_QContainsKeyImpl(void*);

void BSTHashMapBase_QContainsKey(Object* apArg1)
{
    BSTScatterTableBase_QContainsKeyImpl(&apArg1->m8);
}
}   // namespace f4m_141115420

// @f4 0x141115420
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,CombatNavmeshSearchNode,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:360
namespace f4m_141115430 {
struct Entry_141115430 { uint32_t key; char pad[0x2c]; Entry_141115430* next; };

struct Table_141115430 {
    uint8_t pad0[4];
    uint32_t capacity;
    uint8_t pad8[8];
    Entry_141115430* sentinel;

    __forceinline Entry_141115430* find(const Entry_141115430* entries, uint32_t hash, const uint32_t& key) const
    {
        Entry_141115430* result = 0;
        if (entries) {
            Entry_141115430* entry = (Entry_141115430*)&entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) { result = entry; break; }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return result;
    }
};

bool BSTScatterTableKernel_QContainsKey(Table_141115430* table, const Entry_141115430* entries, uint32_t hash, const uint32_t& key) { return table->find(entries, hash, key) ? true : false; }
}   // namespace f4m_141115430

// @f4 0x141115470
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,CombatNavmeshSearchNode,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:1138
namespace f4m_141115480 {
struct HashEntry_141115480
{
    uint32_t key;                     // 0x00
    char pad04[0x2c];
    HashEntry_141115480* next;        // 0x30: null when the slot is empty
};

struct HashTable_141115480
{
    uint32_t pad00;
    uint32_t capacity;                // 0x04: power of two
    char pad08[0x8];
    HashEntry_141115480* sentinel;    // 0x10: end of a chain
    char pad18[0x8];
    HashEntry_141115480* entries;     // 0x20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);

static inline HashEntry_141115480* Find_141115480(HashTable_141115480* table, HashEntry_141115480* entries, uint32_t hash, const uint32_t* key)
{
    HashEntry_141115480* result = 0;
    if (entries)
    {
        HashEntry_141115480* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}

// True when the table holds an entry for the key.
bool BSTScatterTableBase_QContainsKeyImpl(HashTable_141115480* table, const uint32_t* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    HashEntry_141115480* entry = Find_141115480(table, table->entries, hash, key);
    return entry ? true : false;
}
}   // namespace f4m_141115480

// @f4 0x141115540
// BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextFindAttackLocation,CombatBehaviorContextBase> > >::QInstance   bstsingleton.h:412
namespace f4m_141115550 {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);
extern "C" int atexit_f(void (*function)());
void QInstance_10_destroy_instance();

// BSTArray<T> with the heap allocator.  src: shared header layout
struct SingletonArray_141115550 {
    SingletonArray_141115550() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// one-time initialization state: 0 = not started, 1 = in progress, 2 = done; shared between threads.  src: reasoned
extern volatile long DAT_145ad9224;
extern uint32_t DAT_145ad9248;
extern SingletonArray_141115550 DAT_145ad9228;

// src: reasoned name (thread-safe accessor of a function-static BSTArray singleton)
SingletonArray_141115550* GetSingletonArray_141115550()
{
    long state = DAT_145ad9224;
    if (state != 2) {
        state = _InterlockedCompareExchange(&DAT_145ad9224, 1, 0);
        if (state == 1) {
            uint32_t spins = 0;
            do {
                Sleep(spins < 10000 ? (++spins, 0) : 1);
                state = DAT_145ad9224;
            } while (state == 1);
        }
    }
    if (!(DAT_145ad9248 & 1)) {
        DAT_145ad9248 |= 1;
        DAT_145ad9228.SingletonArray_141115550::SingletonArray_141115550();
        atexit_f(QInstance_10_destroy_instance);
    }
    if (state == 0) {
        _mm_mfence();
        DAT_145ad9224 = 2;
    }
    return &DAT_145ad9228;
}
}   // namespace f4m_141115550

// @f4 0x1411156c0
// CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard> >::Queue   combatpath.inl:112
namespace f4m_1411156d0 {
struct Ref {
    virtual void Destroy(int);
    volatile long refCount;
};
struct SmartPtr {
    Ref* ptr;
    SmartPtr(Ref* p) : ptr(p) {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
    }
    ~SmartPtr() {
        Ref* r = ptr;
        if (r && _InterlockedDecrement(&r->refCount) == 0) {
            r->Destroy(1);
        }
    }
};
extern "C" void* DAT_145a5c770;
extern "C" bool CombatPathManager_QueuePath(void*, void*, const SmartPtr& p);
bool CombatPathRequest_Queue(Ref** self, void* arg2) {
    return CombatPathManager_QueuePath(DAT_145a5c770, arg2, SmartPtr(*self));
}
}   // namespace f4m_1411156d0

// @f4 0x141115710
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::QueueRequest   combatpath.h:272
namespace f4m_141115720 {
extern "C" {
uint8_t CombatPathManager_QueuePath(void* mgr, void* self, void** out);
extern void* DAT_145a5c770;
}

uint8_t CombatPathT_QueueRequest(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 208);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = CombatPathManager_QueuePath(DAT_145a5c770, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace f4m_141115720

// @f4 0x141115770
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::QueueRequest   combatpath.h:272
namespace f4m_141115780 {
extern "C" {
uint8_t CombatPathManager_QueuePath(void* mgr, void* self, void** out);
extern void* DAT_145a5c770;
}

uint8_t CombatPathT_QueueRequest_2(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 152);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = CombatPathManager_QueuePath(DAT_145a5c770, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace f4m_141115780

// @f4 0x1411157d0
// CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::QueueRequest   combatpath.h:272
namespace f4m_1411157e0 {
extern "C" {
uint8_t CombatPathManager_QueuePath(void* mgr, void* self, void** out);
extern void* DAT_145a5c770;
}

uint8_t CombatPathT_QueueRequest_3(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 120);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = CombatPathManager_QueuePath(DAT_145a5c770, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace f4m_1411157e0

// @f4 0x141115830
// CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::QueueRequest   combatpath.h:272
namespace f4m_141115840 {
extern "C" {
uint8_t CombatPathManager_QueuePath(void* mgr, void* self, void** out);
extern void* DAT_145a5c770;
}

uint8_t CombatPathT_QueueRequest_4(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 64);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = CombatPathManager_QueuePath(DAT_145a5c770, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace f4m_141115840

// @f4 0x141115890
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,CombatNavmeshSearchNode,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:916
namespace f4m_1411158a0 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_FUN_1411158a0
{
    unsigned int key;
    unsigned int pad04;
    void* value[5];
    Entry_FUN_1411158a0* next;
};

struct Table_FUN_1411158a0
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_1411158a0* entries;
};

void BSTScatterTableKernel_SetAt_5(Table_FUN_1411158a0* table, Entry_FUN_1411158a0* entries, unsigned int hash, Entry_FUN_1411158a0* source);

void BSTScatterTableBase_Rehash(Table_FUN_1411158a0* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_1411158a0* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_1411158a0* entries = (Entry_FUN_1411158a0*)MemoryManager_Allocate(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_1411158a0), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_1411158a0* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_5(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_1411158a0

// @f4 0x141115a00
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextFindAttackLocation>::SaveGame   combatbehaviortreenode.inl:357
namespace f4m_141115a10 {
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
void CombatStaticBlackboard_SaveGame(void* element, void* arg);

// Resolves the source's element and forwards it.
void CombatBehaviorTreeCreateContextNode_SaveGame(void* unused, LookupSource* source, void* arg)
{
    CombatStaticBlackboard_SaveGame(static_cast<char*>(source->unk000) + source->unk120, arg);
}
}   // namespace f4m_141115a10

// @f4 0x141115a20
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindAllyAttackLocation>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_141115a30 {
// src: RTTI (class key)
class BGSSaveGameBuffer {
};

// A save buffer for one form.  src: RTTI
class BGSSaveFormBuffer : public BGSSaveGameBuffer {
};

// src: RTTI (class key)
class BGSLoadGameBuffer;

// class key unknown (no RTTI)
class AITimer {
public:
    // AITimer::SaveGame  // src: modding community (Buffout 4 PDB)
    void AITimer_SaveGame(BGSSaveGameBuffer* buffer);

    uint8_t data[0x8];  // src: reasoned (the gap to the next field)
};

// src: RTTI (class key)
class CombatObject;
// class key unknown (no RTTI)
class CombatObjectSaveLoadManager;

// Saves and loads combat objects by id.  src: modding community (Buffout 4 PDB)
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT;

template <>
class CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {
public:
    // CombatObjectT<CombatObject,CombatObjectSaveLoadManager,BGSSaveGameBuffer,BGSLoadGameBuffer>::Save  // src: modding community (Buffout 4 PDB)
    static void CombatObjectT_Save(BGSSaveGameBuffer* buffer, CombatObject* object);
};

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    uint8_t* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    // Stack offset of the current node's object.  src: reasoned
    uint32_t objectOffset;

    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }
};

// class key unknown (no RTTI)
class CombatBehaviorFindAllyAttackLocation {
public:
    CombatObject* combatObject00;
    AITimer aiTimer08;
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void SaveGame(CombatBehaviorThread* thread, BGSSaveFormBuffer* buffer);
};

// Saves the current CombatBehaviorFindAllyAttackLocation's state.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindAllyAttackLocation>::SaveGame(CombatBehaviorThread* thread, BGSSaveFormBuffer* buffer)
{
    CombatBehaviorFindAllyAttackLocation* object = thread->GetObject<CombatBehaviorFindAllyAttackLocation>();
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::CombatObjectT_Save(buffer, object->combatObject00);
    object->aiTimer08.AITimer_SaveGame(buffer);
}
}   // namespace f4m_141115a30

// @f4 0x141115a60
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindAttackLocation>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_141115a70 {
extern "C" void CombatObjectT_Save(void* self, void* value);
extern "C" void AITimer_SaveGame(void* self, void* value);

extern "C" void CombatBehaviorTreeNodeObjectBase_SaveGame(uint8_t* param_rcx, uint8_t* param_rdx, void* param_r8)
{
    uint64_t offset = *reinterpret_cast<uint32_t*>(param_rdx + 0x120);
    uint8_t* base = reinterpret_cast<uint8_t*>(offset + *reinterpret_cast<uint64_t*>(param_rdx));
    void* value = *reinterpret_cast<void**>(base);
    CombatObjectT_Save(param_r8, value);
    void* value2 = *reinterpret_cast<void**>(base + 8);
    CombatObjectT_Save(param_r8, value2);
    AITimer_SaveGame(base + 0x10, param_r8);
}
}   // namespace f4m_141115a70

// @f4 0x141115ab0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindHoldPositionAttackLocation>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_141115ac0 {
// src: RTTI (class key)
class BGSSaveGameBuffer {
};

// A save buffer for one form.  src: RTTI
class BGSSaveFormBuffer : public BGSSaveGameBuffer {
};

// src: RTTI (class key)
class BGSLoadGameBuffer;

// class key unknown (no RTTI)
class AITimer {
public:
    // AITimer::SaveGame  // src: modding community (Buffout 4 PDB)
    void AITimer_SaveGame(BGSSaveGameBuffer* buffer);

    uint8_t data[0x8];  // src: reasoned (the gap to the next field)
};

// src: RTTI (class key)
class CombatObject;
// class key unknown (no RTTI)
class CombatObjectSaveLoadManager;

// Saves and loads combat objects by id.  src: modding community (Buffout 4 PDB)
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT;

template <>
class CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {
public:
    // CombatObjectT<CombatObject,CombatObjectSaveLoadManager,BGSSaveGameBuffer,BGSLoadGameBuffer>::Save  // src: modding community (Buffout 4 PDB)
    static void CombatObjectT_Save(BGSSaveGameBuffer* buffer, CombatObject* object);
};

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    uint8_t* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    // Stack offset of the current node's object.  src: reasoned
    uint32_t objectOffset;

    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }
};

// class key unknown (no RTTI)
class CombatBehaviorFindHoldPositionAttackLocation {
public:
    CombatObject* combatObject00;
    AITimer aiTimer08;
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void SaveGame(CombatBehaviorThread* thread, BGSSaveFormBuffer* buffer);
};

// Saves the current CombatBehaviorFindHoldPositionAttackLocation's state.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindHoldPositionAttackLocation>::SaveGame(CombatBehaviorThread* thread, BGSSaveFormBuffer* buffer)
{
    CombatBehaviorFindHoldPositionAttackLocation* object = thread->GetObject<CombatBehaviorFindHoldPositionAttackLocation>();
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::CombatObjectT_Save(buffer, object->combatObject00);
    object->aiTimer08.AITimer_SaveGame(buffer);
}
}   // namespace f4m_141115ac0

// @f4 0x141115af0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindLateralAttackLocation>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_141115b00 {
// Serialization helpers used by combat behavior tree nodes.
void CombatObjectT_Save(void* writer, void* object);
void AITimer_SaveGame(float* value, void* writer);

// The three fields of a find-lateral-attack-location result that the tree reports.
struct LateralAttackLocationRecord {
    void* first;
    void* second;
    float lateral[2];
};

// A behavior node's data table: the base address of its records and the offset of
// the active record.
struct BehaviorNodeData {
    void* records;
    uint8_t padding[0x118];
    uint32_t activeOffset;
};

// src: RTTI (virtual slot 6 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindLateralAttackLocation>).
// Reports the two linked objects and the lateral offset of the chosen attack location.
void CombatBehaviorFindLateralAttackLocation_ReportLocation(void* self, BehaviorNodeData* data, void* writer)
{
    LateralAttackLocationRecord* record = (LateralAttackLocationRecord*)((char*)data->records + data->activeOffset);
    CombatObjectT_Save(writer, record->first);
    CombatObjectT_Save(writer, record->second);
    AITimer_SaveGame(record->lateral, writer);
}
}   // namespace f4m_141115b00

// @f4 0x141115b40
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorSetBlackboardData>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_141115b50 {
// Does nothing (an empty override or callback).
void CombatBehaviorTreeNodeObjectBase_SaveGame_2()
{
}
}   // namespace f4m_141115b50

// @f4 0x141115b50
// CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard> >::SaveGame   combatpath.inl:175
namespace f4m_141115b60 {
struct RefCounted {
    virtual void* DeleteThis(uint32_t flags);
    long refCount;
};

struct Handler;

struct HandlerVtable {
    void* slots[12];
    void (*invoke)(Handler* handler, RefCounted** reference);
};

struct Handler {
    const HandlerVtable* vtable;
    uint8_t pad[8];
};

struct Holder {
    RefCounted* reference;
};

void PathingStreamSaveGame_ctor(Handler* handler);
void PathingStreamSaveGame_dtor(Handler* handler);

// Builds a handler and invokes it with a counted reference to the holder's object.
void CombatPathRequest_SaveGame(Holder* holder)
{
    Handler handler;
    PathingStreamSaveGame_ctor(&handler);
    RefCounted* reference = holder->reference;
    if (reference)
        _InterlockedIncrement(&reference->refCount);
    handler.vtable->invoke(&handler, &reference);
    RefCounted* object = reference;
    if (object) {
        if (_InterlockedDecrement(&object->refCount) == 0)
            object->DeleteThis(1);
    }
    PathingStreamSaveGame_dtor(&handler);
}
}   // namespace f4m_141115b60

// @f4 0x141115c50
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::SaveGame   combatpath.inl:53
namespace f4m_141115c60 {
// External engine routines, named by their addresses in the executable.
extern "C" {
void CombatSharedPathT_SaveGame(void* self, void* request);
void CombatPathRequestGeneric_SaveGame(void* sharedPath, void* request);
void CombatPathDestinationLocation_SaveGame(void* coveredData, void* request);
void PathingStreamSaveGame_ctor(void* stream, void* request);
void PathingStreamSaveGame_dtor(void* stream);
bool CombatPathManager_GetPath(void* manager, void* path, void* out);
void BSPathingSolution_dtor(void* object);
void MemoryManager_UpdateInitState(void* tracker, void* node);
void MemoryManager_Deallocate(void* tracker, void* object, void* tag);
extern void* DAT_145a5c770;
extern int DAT_1438cce00;
extern void* DAT_1438cc980;
}

// A reference-counted path object. The counter lives in the object itself.
struct PathObject {
    volatile long refCount;
};

// A stream that serializes a path. The vtable is installed by PathingStreamSaveGame_ctor;
// slot 13 (offset 0x68) writes a path handle into the stream.
struct PathingStreamSaveGame {
    virtual void slot00() = 0;
    virtual void slot01() = 0;
    virtual void slot02() = 0;
    virtual void slot03() = 0;
    virtual void slot04() = 0;
    virtual void slot05() = 0;
    virtual void slot06() = 0;
    virtual void slot07() = 0;
    virtual void slot08() = 0;
    virtual void slot09() = 0;
    virtual void slot10() = 0;
    virtual void slot11() = 0;
    virtual void slot12() = 0;
    virtual void Write(void* out) = 0;

    void* request;
};

struct StreamStorage {
    void* vtable;
    void* request;
};

// Combat path object (RTTI owner of this virtual slot). Stand-in fields keep
// the layout of the members this method touches.
struct CombatPath {
    int unk000;
    int unk004;
    int unk008;
    int unk00C;
    int unk010;
    int unk014;
    int unk018;
    int unk01C;
    int unk020;
    int unk024;
    int unk028;
    int unk02C;
    int unk030;
    int unk034;
    int unk038;
    int unk03C;
    int unk040;
    int unk044;
    int unk048;
    int unk04C;
    int unk050;
    int unk054;
    int unk058;
    int unk05C;
    int unk060;
    int unk064;
    int unk068;
    int unk06C;
    int unk070;
    int unk074;
    int unk078;
    int unk07C;
    int unk080;
    int unk084;
    int unk088;
    int unk08C;
    int unk090;
    int unk094;
    int unk098;
    int unk09C;
    int unk0A0;
    int unk0A4;
    int unk0A8;
    int unk0AC;
    int unk0B0;
    int unk0B4;
    int m_state;                 // 0xb8
    int unk0BC;
    int unk0C0;
    int unk0C4;
    int unk0C8;
    int unk0CC;
    void* m_sharedPath;          // 0xd0
    int unk0D8;
    int unk0DC;
    int unk0E0;
    int unk0E4;
    int unk0E8;
    int unk0EC;
    int unk0F0;
    int unk0F4;
    int unk0F8;
    int unk0FC;
    int unk100;
    int unk104;
    int unk108;
    int unk10C;
    int unk110;
    int unk114;
    int unk118;
    int unk11C;
    int unk120;
    int unk124;
    int unk128;
    int unk12C;
    int unk130;
    int unk134;
    int unk138;
    int unk13C;
    int unk140;
    int unk144;
    int unk148;
    int unk14C;
    int unk150;
    int unk154;
    int unk158;
    int unk15C;
    int unk160;
    int unk164;
    int unk168;
    int unk16C;
    int unk170;
    int unk174;
    int unk178;
    int unk17C;
    int unk180;
    int unk184;
    void* m_coveredData;         // 0x188

    void WritePath(void* request);
};

// src: RTTI (CombatPathT owner, virtual slot 3); reasoned name.
void CombatPath::WritePath(void* request) {
    CombatSharedPathT_SaveGame(this, request);
    CombatPathRequestGeneric_SaveGame(&m_sharedPath, request);
    CombatPathDestinationLocation_SaveGame(&m_coveredData, request);

    if (m_state == 8) {
        StreamStorage storage;
        PathingStreamSaveGame_ctor(&storage, request);

        PathObject* out = 0;
        CombatPathManager_GetPath(DAT_145a5c770, this, &out);

        PathingStreamSaveGame& stream = *reinterpret_cast<PathingStreamSaveGame*>(&storage);
        stream.Write(&out);

        PathObject* p = out;
        if (p != 0 && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, p, 0);
        }
        PathingStreamSaveGame_dtor(&storage);
    }
}
}   // namespace f4m_141115c60

// @f4 0x141115d30
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::SaveGame   combatpath.inl:53
namespace f4m_141115d40 {
extern "C" {
void CombatSharedPathT_SaveGame_2(void* p, void* arg);
void CombatPathRequestGeneric_SaveGame(void* p, void* arg);
void CombatPathDestinationLocation_SaveGame(void* p, void* arg);
void PathingStreamSaveGame_ctor(void* tmp, void* arg);
void CombatPathManager_GetPath(void* mgr, void* self, void** out);
void BSPathingSolution_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
void PathingStreamSaveGame_dtor(void* tmp);
extern void* DAT_145a5c770;
extern uint32_t DAT_1438cce00;
extern uint32_t DAT_1438cc980;
}

void CombatPathT_SaveGame(uint8_t* self, void* arg)
{
    CombatSharedPathT_SaveGame_2(self, arg);
    CombatPathRequestGeneric_SaveGame(self + 152, arg);
    CombatPathDestinationLocation_SaveGame(self + 336, arg);
    if (*reinterpret_cast<uint32_t*>(self + 128) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        PathingStreamSaveGame_ctor(tmp, arg);
        void* p = nullptr;
        CombatPathManager_GetPath(DAT_145a5c770, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            BSPathingSolution_dtor(q);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, q, 0);
        }
        PathingStreamSaveGame_dtor(tmp);
    }
}
}   // namespace f4m_141115d40

// @f4 0x141115e10
// CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::SaveGame   combatpath.inl:53
namespace f4m_141115e20 {
extern "C" {
void CombatCoveredPath_SaveGame(void* p, void* arg);
void CombatPathRequestGeneric_SaveGame(void* p, void* arg);
void CombatPathDestinationLocation_SaveGame(void* p, void* arg);
void PathingStreamSaveGame_ctor(void* tmp, void* arg);
void CombatPathManager_GetPath(void* mgr, void* self, void** out);
void BSPathingSolution_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
void PathingStreamSaveGame_dtor(void* tmp);
extern void* DAT_145a5c770;
extern uint32_t DAT_1438cce00;
extern uint32_t DAT_1438cc980;
}

void CombatPathT_SaveGame_2(uint8_t* self, void* arg)
{
    CombatCoveredPath_SaveGame(self, arg);
    CombatPathRequestGeneric_SaveGame(self + 120, arg);
    CombatPathDestinationLocation_SaveGame(self + 304, arg);
    if (*reinterpret_cast<uint32_t*>(self + 64) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        PathingStreamSaveGame_ctor(tmp, arg);
        void* p = nullptr;
        CombatPathManager_GetPath(DAT_145a5c770, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            BSPathingSolution_dtor(q);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, q, 0);
        }
        PathingStreamSaveGame_dtor(tmp);
    }
}
}   // namespace f4m_141115e20

// @f4 0x141115ee0
// CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::SaveGame   combatpath.inl:53
namespace f4m_141115ef0 {
extern "C" {
void CombatPath_SaveGame(void* p, void* arg);
void CombatPathRequestGeneric_SaveGame(void* p, void* arg);
void CombatPathDestinationLocation_SaveGame(void* p, void* arg);
void PathingStreamSaveGame_ctor(void* tmp, void* arg);
void CombatPathManager_GetPath(void* mgr, void* self, void** out);
void BSPathingSolution_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
void PathingStreamSaveGame_dtor(void* tmp);
extern void* DAT_145a5c770;
extern uint32_t DAT_1438cce00;
extern uint32_t DAT_1438cc980;
}

void CombatPathT_SaveGame_3(uint8_t* self, void* arg)
{
    CombatPath_SaveGame(self, arg);
    CombatPathRequestGeneric_SaveGame(self + 64, arg);
    CombatPathDestinationLocation_SaveGame(self + 248, arg);
    if (*reinterpret_cast<uint32_t*>(self + 20) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        PathingStreamSaveGame_ctor(tmp, arg);
        void* p = nullptr;
        CombatPathManager_GetPath(DAT_145a5c770, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            BSPathingSolution_dtor(q);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, q, 0);
        }
        PathingStreamSaveGame_dtor(tmp);
    }
}
}   // namespace f4m_141115ef0

// @f4 0x141115fb0
// CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>::SaveGame   combatpathingrequestgeneric.inl:62
namespace f4m_141115fc0 {
struct Object;

struct Member198_Object
{
	char data[0x8];
};

struct Member1a0_Object
{
	char data[0x60];
};

struct Member200_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x190];
	unsigned __int64 u190;
	Member198_Object k198;
	Member1a0_Object k1a0;
	Member200_Object k200;
};

void CombatPathingRequest_SaveGame();
void CombatObjectT_Save(unsigned __int64, unsigned __int64);
void CombatRange_SaveGame(void*, unsigned __int64);
void CombatPathingSearchPolicyStandard_SaveGame(void*, unsigned __int64);

void CombatPathingRequestGeneric_SaveGame(Object* apThis, unsigned __int64 auiArg1)
{
	CombatPathingRequest_SaveGame();
	CombatObjectT_Save(auiArg1, apThis->u190);
	CombatRange_SaveGame(&apThis->k198, auiArg1);
	CombatRange_SaveGame(&apThis->k1a0, auiArg1);
	CombatPathingSearchPolicyStandard_SaveGame(&apThis->k200, auiArg1);
}
}   // namespace f4m_141115fc0

// @f4 0x141116010
// CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextFindAttackLocation,CombatBehaviorContextBase> >::SaveGame   combatblackboard.inl:623
namespace f4m_141116020 {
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
}   // namespace f4m_141116020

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

// @f4 0x1411168a0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,CombatNavmeshSearchNode,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:370
namespace f4m_1411168b0 {
struct ScatterEntry_1411168b0 {
    uint32_t key;
    uint8_t val[44];
    ScatterEntry_1411168b0* next;
};

struct ScatterTable_1411168b0;

extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_1411168b0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1411168b0* sentinel;

    __forceinline ScatterEntry_1411168b0* GetNewEntry(ScatterEntry_1411168b0* entries) {
        ScatterEntry_1411168b0* freeEntry = 0;
        if (freeCount) {
            uint32_t mask = capacity - 1;
            do {
                lastFreeIndex = (lastFreeIndex - 1) & mask;
                ScatterEntry_1411168b0* cand = &entries[lastFreeIndex];
                if (!cand->next) {
                    freeEntry = cand;
                }
            } while (!freeEntry);
            --freeCount;
        }
        return freeEntry;
    }
    bool SetAt(ScatterEntry_1411168b0* entries, uint32_t hash, ScatterEntry_1411168b0* srcEntry);
};

// src: PC_PDB_2019 0x1411168b0
bool ScatterTable_1411168b0::SetAt(ScatterEntry_1411168b0* entries, uint32_t hash, ScatterEntry_1411168b0* srcEntry) {
    bool result = false;
    if (entries) {
        ScatterEntry_1411168b0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            memcpy_s(entry, sizeof(ScatterEntry_1411168b0), srcEntry, sizeof(ScatterEntry_1411168b0));
            entry->next = sentinel;
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1411168b0* freeEntry = GetNewEntry(entries);
            uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
            ScatterEntry_1411168b0* home = &entries[existingHash & (capacity - 1)];
            if (entry == home) {
                memcpy_s(freeEntry, sizeof(ScatterEntry_1411168b0), srcEntry, sizeof(ScatterEntry_1411168b0));
                freeEntry->next = entry->next;
                entry->next = freeEntry;
            } else {
                while (home->next != entry) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(ScatterEntry_1411168b0), entry, sizeof(ScatterEntry_1411168b0));
                home->next = freeEntry;
                memcpy_s(entry, sizeof(ScatterEntry_1411168b0), srcEntry, sizeof(ScatterEntry_1411168b0));
                entry->next = sentinel;
            }
            result = true;
        }
    }
    return result;
}
}   // namespace f4m_1411168b0

// @f4 0x141116a30
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,CombatNavmeshSearchNode,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:1077
namespace f4m_141116a40 {
// A hash map whose entry table sits at +0x20.
struct HashMap_141116a40
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_141116a40* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash(HashMap_141116a40* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_4(HashMap_141116a40* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash(map);
    }
}
}   // namespace f4m_141116a40

// @f4 0x141116bc0
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::SetupDestination   combatpath.h:269
namespace f4m_141116bd0 {
// CombatPathT_SetupDestination: passes itself to CombatPathDestinationLocation_SetupRequest of its part at +0x188.
// src: reasoned (name unknown)
struct Object_141116bd0;

struct Part_141116bd0 {
    uint64_t unk00;  // 00

    void CombatPathDestinationLocation_SetupRequest(Object_141116bd0* a_owner);
};

struct Object_141116bd0 {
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
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    Part_141116bd0 part;  // 188

    void CombatPathT_SetupDestination();
};

void Object_141116bd0::CombatPathT_SetupDestination()
{
    part.CombatPathDestinationLocation_SetupRequest(this);
}
}   // namespace f4m_141116bd0

// @f4 0x141116bd0
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::SetupDestination   combatpath.h:269
namespace f4m_141116be0 {
// CombatPathT_SetupDestination_2: passes itself to CombatPathDestinationLocation_SetupRequest of its part at +0x150.
// src: reasoned (name unknown)
struct Object_141116be0;

struct Part_141116be0 {
    uint64_t unk00;  // 00

    void CombatPathDestinationLocation_SetupRequest(Object_141116be0* a_owner);
};

struct Object_141116be0 {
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
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    Part_141116be0 part;  // 150

    void CombatPathT_SetupDestination_2();
};

void Object_141116be0::CombatPathT_SetupDestination_2()
{
    part.CombatPathDestinationLocation_SetupRequest(this);
}
}   // namespace f4m_141116be0

// @f4 0x141116be0
// CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::SetupDestination   combatpath.h:269
namespace f4m_141116bf0 {
// src: reasoned name

void* CombatPathDestinationLocation_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_3(char* rcx)
{
    return CombatPathDestinationLocation_SetupRequest(rcx + 304, rcx);
}
}   // namespace f4m_141116bf0

// @f4 0x141116bf0
// CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::SetupDestination   combatpath.h:269
namespace f4m_141116c00 {
// src: reasoned name

void* CombatPathDestinationLocation_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_4(char* rcx)
{
    return CombatPathDestinationLocation_SetupRequest(rcx + 248, rcx);
}
}   // namespace f4m_141116c00

// @f4 0x141116c00
// CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard> >::SetupRequest   combatpath.h:302
namespace f4m_141116c10 {
// Does nothing (an empty override or callback).
void CombatPathRequest_SetupRequest()
{
}
}   // namespace f4m_141116c10

// @f4 0x141116c10
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::SetupRequest   combatpath.h:270
namespace f4m_141116c20 {
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest()
{
}
}   // namespace f4m_141116c20

// @f4 0x141116c20
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::SetupRequest   combatpath.h:270
namespace f4m_141116c30 {
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_2()
{
}
}   // namespace f4m_141116c30

// @f4 0x141116c30
// CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::SetupRequest   combatpath.h:270
namespace f4m_141116c40 {
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_3()
{
}
}   // namespace f4m_141116c40

// @f4 0x141116c40
// CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::SetupRequest   combatpath.h:270
namespace f4m_141116c50 {
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_4()
{
}
}   // namespace f4m_141116c50

// @f4 0x141116c50
// CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>::SetupSearch   combatpathingrequestgeneric.inl:30
namespace f4m_141116c60 {
extern "C" uint8_t CombatPathingRequest_SetupSearch(void* self, void* arg);
extern "C" void* CombatNavmeshSearch_GetGoalPolicy(void* self);
extern "C" void CombatPathingGoalPolicyFindAttackLocation_op_assign(void* self, void* arg);
extern "C" void* CombatNavmeshSearch_GetSearchPolicy(void* self);

struct Vec3_141116c60 {
    uint64_t x;
    uint64_t y;
    uint64_t z;
};

extern "C" uint8_t CombatPathingRequestGeneric_SetupSearch(uint8_t* self, void* arg)
{
    uint8_t result = CombatPathingRequest_SetupSearch(self, arg);
    if (result) {
        void* obj = CombatNavmeshSearch_GetGoalPolicy(arg);
        if (obj != nullptr) {
            CombatPathingGoalPolicyFindAttackLocation_op_assign(obj, self + 0x168);
        }
        Vec3_141116c60* out = static_cast<Vec3_141116c60*>(CombatNavmeshSearch_GetSearchPolicy(arg));
        if (out != nullptr) {
            out->x = *reinterpret_cast<uint64_t*>(self + 0x200);
            out->y = *reinterpret_cast<uint64_t*>(self + 0x208);
            out->z = *reinterpret_cast<uint64_t*>(self + 0x210);
        }
    }
    return result;
}
}   // namespace f4m_141116c60

// @f4 0x141116db0
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::StartRequest   combatpath.h:271
namespace f4m_141116dc0 {
// src: reasoned name

void* CombatPathRequest_Start(void*, void*);

void* CombatPathT_StartRequest(char* rcx)
{
    return CombatPathRequest_Start(rcx + 208, rcx);
}
}   // namespace f4m_141116dc0

// @f4 0x141116dc0
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::StartRequest   combatpath.h:271
namespace f4m_141116dd0 {
void CombatPathRequest_Start(void *adjusted, void *original);

void CombatPathT_StartRequest_2(void *object) {
  CombatPathRequest_Start(static_cast<char *>(object) + 0x98, object);
}
}   // namespace f4m_141116dd0

// @f4 0x141116dd0
// CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::StartRequest   combatpath.h:271
namespace f4m_141116de0 {
// src: reasoned name

void* CombatPathRequest_Start(void*, void*);

void* CombatPathT_StartRequest_3(char* rcx)
{
    return CombatPathRequest_Start(rcx + 120, rcx);
}
}   // namespace f4m_141116de0

// @f4 0x141116de0
// CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::StartRequest   combatpath.h:271
namespace f4m_141116df0 {
// src: reasoned name

void* CombatPathRequest_Start(void*, void*);

void* CombatPathT_StartRequest_4(char* rcx)
{
    return CombatPathRequest_Start(rcx + 64, rcx);
}
}   // namespace f4m_141116df0

// @f4 0x141116df0
// CombatNavmeshSearchT<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::StartSearch   combatpathbuilder.inl:361
namespace f4m_141116e00 {
struct Sub {
    virtual void U0(); virtual void U1(); virtual void U2(); virtual void U3();
    virtual void U4(); virtual void U5(); virtual void U6(); virtual void U7();
    virtual void U8();
    virtual bool Check(void* parent);
};
struct Obj {
    uint64_t pad0[0x118 / 8];
    void* unk118;
    uint64_t pad1[(0x170 - 0x120) / 8];
    Sub* unk170;
};
bool CombatNavmeshSearchT_StartSearch(Obj* self) {
    bool ok = (self->unk118 != 0);
    if (!ok && self->unk170->Check(self)) {
        ok = true;
    }
    return ok;
}
}   // namespace f4m_141116e00

// @f4 0x141116e40
// CombatNavmeshSearchT<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>::StartSearch   combatpathbuilder.inl:361
namespace f4m_141116e50 {
struct Sub {
    virtual void U0(); virtual void U1(); virtual void U2(); virtual void U3();
    virtual void U4(); virtual void U5(); virtual void U6(); virtual void U7();
    virtual void U8();
    virtual bool Check(void* parent);
};
struct Obj {
    uint64_t pad0[0x118 / 8];
    void* unk118;
    uint64_t pad1[(0x170 - 0x120) / 8];
    Sub* unk170;
};
bool CombatNavmeshSearchT_StartSearch_2(Obj* self) {
    bool ok = (self->unk118 != 0);
    if (!ok && self->unk170->Check(self)) {
        ok = true;
    }
    return ok;
}
}   // namespace f4m_141116e50

// @f4 0x141116ea0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindAllyAttackLocation>::Update   combatbehaviortreenode.inl:38
namespace f4m_141116eb0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread141116eb0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorFindAllyAttackLocation_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode141116eb0 {
    void CombatBehaviorTreeNodeObjectBase_Update(BehaviorThread141116eb0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode141116eb0::CombatBehaviorTreeNodeObjectBase_Update(BehaviorThread141116eb0* thread)
{
    CombatBehaviorFindAllyAttackLocation_Update(thread->stack + thread->frameOffset);
}
}   // namespace f4m_141116eb0

// @f4 0x141116eb0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindAttackLocation>::Update   combatbehaviortreenode.inl:38
namespace f4m_141116ec0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread141116ec0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorFindAttackLocation_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode141116ec0 {
    void CombatBehaviorTreeNodeObjectBase_Update_2(BehaviorThread141116ec0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode141116ec0::CombatBehaviorTreeNodeObjectBase_Update_2(BehaviorThread141116ec0* thread)
{
    CombatBehaviorFindAttackLocation_Update(thread->stack + thread->frameOffset);
}
}   // namespace f4m_141116ec0

// @f4 0x141116ec0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindHoldPositionAttackLocation>::Update   combatbehaviortreenode.inl:38
namespace f4m_141116ed0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread141116ed0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorFindHoldPositionAttackLocation_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode141116ed0 {
    void CombatBehaviorTreeNodeObjectBase_Update_3(BehaviorThread141116ed0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode141116ed0::CombatBehaviorTreeNodeObjectBase_Update_3(BehaviorThread141116ed0* thread)
{
    CombatBehaviorFindHoldPositionAttackLocation_Update(thread->stack + thread->frameOffset);
}
}   // namespace f4m_141116ed0

// @f4 0x141116ed0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindLateralAttackLocation>::Update   combatbehaviortreenode.inl:38
namespace f4m_141116ee0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread141116ee0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorFindLateralAttackLocation_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode141116ee0 {
    void CombatBehaviorTreeNodeObjectBase_Update_4(BehaviorThread141116ee0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode141116ee0::CombatBehaviorTreeNodeObjectBase_Update_4(BehaviorThread141116ee0* thread)
{
    CombatBehaviorFindLateralAttackLocation_Update(thread->stack + thread->frameOffset);
}
}   // namespace f4m_141116ee0

// @f4 0x141116ee0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorSetBlackboardData>::Update   combatbehaviortreenode.inl:38
namespace f4m_141116ef0 {
struct CombatBehaviorThread;

class CombatBehaviorTreeNodeObjectBase;

// src: reasoned name. The behavior thread this OS thread is running, a thread
// local whose slot sits at 0x8f0.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// Moves a behavior thread to the current node's parent node.
void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// Slot 5 of the node's vtable: the node is done, so the running behavior thread
// goes back to its parent node.
void CombatBehaviorTreeNodeObjectBase_Update_5(CombatBehaviorTreeNodeObjectBase* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_141116ef0

// @f4 0x141116f10
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextFindAttackLocation>::UpdateContext   combatbehaviortreenode.inl:271
namespace f4m_141116f20 {
extern __declspec(thread) void* volatile CombatBehaviorController_pCurrentThread;
void CreateContextNode_FindAttackLocation_SyncThreadSlot() { CombatBehaviorController_pCurrentThread = CombatBehaviorController_pCurrentThread; }
}   // namespace f4m_141116f20

// @f4 0x141116f40
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::UpdateDestination   combatpath.inl:21
namespace f4m_141116f50 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace f4m_141116f50

// @f4 0x141116f70
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::UpdateDestination   combatpath.inl:21
namespace f4m_141116f80 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_2(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace f4m_141116f80

// @f4 0x141116fa0
// CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::UpdateDestination   combatpath.inl:21
namespace f4m_141116fb0 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_3(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace f4m_141116fb0

// @f4 0x141116fd0
// CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::UpdateDestination   combatpath.inl:21
namespace f4m_141116fe0 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_4(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace f4m_141116fe0

// @f4 0x141117000
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextFindAttackLocation>::Validate   combatbehaviortreenode.inl:319
namespace f4m_141117010 {
// CombatBehaviorTreeCreateContextNode_Validate: true if the dword at 0x20 of arg2 equals 1.
// src: reasoned â€” cmp immediate + sete bool test on second arg (L34, Q4).
bool CombatBehaviorTreeCreateContextNode_Validate(void* self, void* other) { return *(int*)((char*)other + 0x20) == 1; }
}   // namespace f4m_141117010

// @f4 0x141117010
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindAllyAttackLocation>::Validate   combatbehaviortreenode.h:89
namespace f4m_141117020 {
class CombatBehaviorFindAllyAttackLocation;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindAllyAttackLocation>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindAllyAttackLocation>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace f4m_141117020

// @f4 0x141117020
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindAttackLocation>::Validate   combatbehaviortreenode.h:89
namespace f4m_141117030 {
class CombatBehaviorFindAttackLocation;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindAttackLocation>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_2(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindAttackLocation>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace f4m_141117030

// @f4 0x141117030
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindHoldPositionAttackLocation>::Validate   combatbehaviortreenode.h:89
namespace f4m_141117040 {
class CombatBehaviorFindHoldPositionAttackLocation;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindHoldPositionAttackLocation>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_3(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindHoldPositionAttackLocation>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace f4m_141117040

// @f4 0x141117040
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindLateralAttackLocation>::Validate   combatbehaviortreenode.h:89
namespace f4m_141117050 {
class CombatBehaviorFindLateralAttackLocation;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindLateralAttackLocation>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_4(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindLateralAttackLocation>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace f4m_141117050

// @f4 0x141117050
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorSetBlackboardData>::Validate   combatbehaviortreenode.h:89
namespace f4m_141117060 {
class CombatBehaviorSetBlackboardData;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorSetBlackboardData>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_5(CombatBehaviorTreeNodeObjectBase<CombatBehaviorSetBlackboardData>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace f4m_141117060

// @f4 0x142abd2d0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142abd2e0 {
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
}   // namespace f4m_142abd2e0

// @f4 0x142abd300
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142abd310 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142abd310

// @f4 0x142abd310
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142abd320 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142abd320

// @f4 0x142abd320
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142abd330 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142abd330

// @f4 0x142abd330
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142abd340 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142abd340

// @f4 0x142abd340
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142abd350 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142abd350

// @f4 0x142abd360
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142abd370 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142abd370

// @f4 0x142abd380
// `dynamic initializer for 'DEG_60''   bscoremath.h:50
namespace f4m_142abd390 {
extern float DEG_1_f;
extern float DEG_60_f;

// Derives one global setting from another at startup.
void init_DEG_60()
{
    DEG_60_f = DEG_1_f * 60.0f;
}
}   // namespace f4m_142abd390

// @f4 0x142abd3a0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142abd3b0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142abd3b0

// @f4 0x142abd3b0
// `dynamic initializer for 'FindAttackLocationFailedTimeStampKey''   combatbehaviorfindattacklocation.cpp:48
namespace f4m_142abd3c0 {
class AITimeStamp;

// Named key into a combat blackboard holding a value of type T.
template <class T>
class CombatBlackboardKey {
public:
    virtual ~CombatBlackboardKey();

    const char* name;
};

class CombatBlackboardKeyRegistry;

extern __declspec(thread) uint32_t etMemContextS;   // per-thread allocation context
extern uint8_t FindAttackLocationFailedTimeStampKey_f[];                     // the FindAttackLocationFailedTimeStamp key
void CombatBlackboardMemberBase_ctor(void* key, const char* name);    // initializes the key's name
CombatBlackboardKeyRegistry* BSTSingletonImplicit_QInstance_5();       // returns the key registry
void CombatBlackboardManager_AddMember(CombatBlackboardKeyRegistry* registry, void* key);
void destroy_FindAttackLocationFailedTimeStampKey();                               // destroys the key at exit
int atexit_f(void (*func)());

// src: STRING "FindAttackLocationFailedTimeStamp" (dynamic initializer of the combat blackboard key)
int InitFindAttackLocationFailedTimeStampKey()
{
    CombatBlackboardMemberBase_ctor(FindAttackLocationFailedTimeStampKey_f, "FindAttackLocationFailedTimeStamp");
    new (FindAttackLocationFailedTimeStampKey_f) CombatBlackboardKey<AITimeStamp>;
    uint32_t savedContext = etMemContextS;
    etMemContextS = 0x71;
    CombatBlackboardManager_AddMember(BSTSingletonImplicit_QInstance_5(), FindAttackLocationFailedTimeStampKey_f);
    etMemContextS = savedContext;
    return atexit_f(destroy_FindAttackLocationFailedTimeStampKey);
}
}   // namespace f4m_142abd3c0

// @f4 0x142abd430
// `dynamic initializer for 'FindAttackLocationTree''   combatbehaviorfindattacklocation.cpp:74
namespace f4m_142abd440 {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeFindAttackLocation {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeFindAttackLocation FindAttackLocationTree_f;
// vtable of CombatBehaviorTreeFindAttackLocation (src: RTTI)
extern const void* const DAT_142d6a8b8[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);
// destroys the global tree at exit
extern void destroy_FindAttackLocationTree();
int atexit_f(void (*func)());

// src: RTTI + STRING "FindAttackLocation": dynamic initializer of the global CombatBehaviorTreeFindAttackLocation
void InitCombatBehaviorTreeFindAttackLocation()
{
    CombatBehaviorTree_ctor(&FindAttackLocationTree_f, "FindAttackLocation");
    FindAttackLocationTree_f.vtable = DAT_142d6a8b8;
    atexit_f(destroy_FindAttackLocationTree);
}
}   // namespace f4m_142abd440

// @f4 0x142abd470
// `dynamic initializer for 'autoRegisterCombatPathingRequestFindAttackLocation''   combatbehaviorfindattacklocation.cpp:226
namespace f4m_142abd480 {

struct StaticSlot {
    void* vtable;
};

int CombatPathingRequestGeneric_GetClassType();
void AutoRegisterSmartPtrDerivedPathingType_ctor(StaticSlot* slot, int value);
void AutoRegisterPathBuilderFactory_ctor(StaticSlot* slot, int value);
void AutoRegisterCombatPathingRequestGenericPath_ctor(StaticSlot* slot);
int atexit_f(void (*callback)());
void destroy_autoRegisterCombatPathingRequestFindAttackLocation();

extern StaticSlot autoRegisterCombatPathingRequestFindAttackLocation_f;
extern StaticSlot DAT_145ad9158;
extern StaticSlot DAT_145ad9160;
extern StaticSlot DAT_145ad9168;
extern StaticSlot DAT_145ad9170;
extern StaticSlot DAT_145ad9178;
extern char DAT_142d6acc8;
extern char DAT_142d6ace8;
extern char DAT_142d6ad00;
extern char DAT_142d6ad20;
extern char DAT_142d6ad40;
extern char DAT_142d6ad60;

// Static initialiser: sets up six registered slots and their vtables, then registers cleanup.
void init_autoRegisterCombatPathingRequestFindAttackLocation() {
    AutoRegisterSmartPtrDerivedPathingType_ctor(&autoRegisterCombatPathingRequestFindAttackLocation_f, CombatPathingRequestGeneric_GetClassType());
    AutoRegisterPathBuilderFactory_ctor(&DAT_145ad9158, CombatPathingRequestGeneric_GetClassType());
    AutoRegisterCombatPathingRequestGenericPath_ctor(&DAT_145ad9160);
    autoRegisterCombatPathingRequestFindAttackLocation_f.vtable = &DAT_142d6acc8;
    DAT_145ad9158.vtable = &DAT_142d6ace8;
    DAT_145ad9160.vtable = &DAT_142d6ad00;
    DAT_145ad9168.vtable = &DAT_142d6ad20;
    DAT_145ad9170.vtable = &DAT_142d6ad40;
    DAT_145ad9178.vtable = &DAT_142d6ad60;
    atexit_f(destroy_autoRegisterCombatPathingRequestFindAttackLocation);
}
}   // namespace f4m_142abd480

// @f4 0x142abd510
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142abd520 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142abd520

// @f4 0x142abd530
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142abd540 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142abd540

// @f4 0x142abd550
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142abd560 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142abd560

// @f4 0x142abd570
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142abd580 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142abd580

// @f4 0x142abd590
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142abd5a0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ad9194;
extern float DAT_145ad9198;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145ad9194 = fBS2HkScaleSC_f;
	DAT_145ad9198 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142abd5a0

// @f4 0x142abd5c0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142abd5d0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ad9184;
extern float DAT_145ad9188;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145ad9184 = fHk2BSScaleSC;
	DAT_145ad9188 = fHk2BSScaleSC;
}
}   // namespace f4m_142abd5d0

// @f4 0x142bebff0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bec000 {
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
void DestroyNiPtrArray_142bec000() {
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
}   // namespace f4m_142bec000

// @f4 0x142bec050
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bec060 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bec060

// @f4 0x142bec060
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bec070 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bec070

// @f4 0x142bec070
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bec080 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bec080

// @f4 0x142bec080
// `dynamic atexit destructor for 'FindAttackLocationFailedTimeStampKey''
namespace f4m_142bec090 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FindAttackLocationFailedTimeStampKey_f;
void CombatBlackboardMemberBase_dtor(void *object);

void destroy_FindAttackLocationFailedTimeStampKey() { CombatBlackboardMemberBase_dtor(&FindAttackLocationFailedTimeStampKey_f); }
}   // namespace f4m_142bec090

// @f4 0x142bec090
// `dynamic atexit destructor for 'FindAttackLocationTree''
namespace f4m_142bec0a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FindAttackLocationTree_f;
void CombatBehaviorTree_dtor(void *object);

void destroy_FindAttackLocationTree_2() { CombatBehaviorTree_dtor(&FindAttackLocationTree_f); }
}   // namespace f4m_142bec0a0

// @f4 0x142bec0a0
// `dynamic atexit destructor for 'autoRegisterCombatPathingRequestFindAttackLocation''
namespace f4m_142bec0b0 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142c69d00[];
extern unsigned char DAT_142c69d18[];
extern unsigned char DAT_142d096b8[];
extern void* autoRegisterCombatPathingRequestFindAttackLocation_f;
extern void* DAT_145ad9158;
extern void* DAT_145ad9160;
extern void* DAT_145ad9168;
extern void* DAT_145ad9170;
extern void* DAT_145ad9178;

void* destroy_autoRegisterCombatPathingRequestFindAttackLocation()
{
    DAT_145ad9178 = DAT_142d096b8;
    DAT_145ad9170 = DAT_142d096b8;
    DAT_145ad9168 = DAT_142d096b8;
    DAT_145ad9160 = DAT_142d096b8;
    DAT_145ad9158 = DAT_142c69d00;
    autoRegisterCombatPathingRequestFindAttackLocation_f = DAT_142c69d18;
    return DAT_142c69d18;
}
}   // namespace f4m_142bec0b0

// @f4 0x142bec0e0
// `BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextFindAttackLocation,CombatBehaviorContextBase> > >::QInstance'::`10'::`dynamic atexit des
namespace f4m_142bec0f0 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray DAT_145ad9228;
void BSTArray_DestructItems_2(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void QInstance_10_destroy_instance()
{
    if (DAT_145ad9228.heap.data) {
        BSTArray_DestructItems_2(&DAT_145ad9228, 0, DAT_145ad9228.base.size);
        DAT_145ad9228.heap.Deallocate();
        DAT_145ad9228.base.size = 0;
    }
    BSTArrayBase_dtor(&DAT_145ad9228.base);
    BSTArrayHeapAllocator_dtor(&DAT_145ad9228.heap);
}
}   // namespace f4m_142bec0f0

// @f4 0x142bec140
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindAllyAttackLocation>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bec150 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad9208;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type() { BSFixedString_dtor(&DAT_145ad9208); }
}   // namespace f4m_142bec150

// @f4 0x142bec150
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindAttackLocation>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bec160 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad91e8;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_2() { BSFixedString_dtor(&DAT_145ad91e8); }
}   // namespace f4m_142bec160

// @f4 0x142bec160
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindHoldPositionAttackLocation>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bec170 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad91f8;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_3() { BSFixedString_dtor(&DAT_145ad91f8); }
}   // namespace f4m_142bec170

// @f4 0x142bec170
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindLateralAttackLocation>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bec180 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad91d8;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_4() { BSFixedString_dtor(&DAT_145ad91d8); }
}   // namespace f4m_142bec180
