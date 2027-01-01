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
