#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "Actor.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <new>
#include "NiRefObject.h"
#include <algorithm>
#include <type_traits>
#include "NiPoint3A.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <float.h>
#include "NiPoint3.h"
#include "BSPathingLocation.h"
#include "Setting.h"
#include <math.h>
#include <emmintrin.h>
#include "BSScrapArray.h"
#include <stdint.h>
#include <cstdint>
#include <string.h>
#include <atomic>
#include <stddef.h>
#include "BSFixedString.h"
#include <stdlib.h>
#include <cstring>

// @f4 0x140845fb0
// CombatProblematicTargets::Add   combatbehaviorchargingmovement.cpp:304
namespace f4m_140845fc0 {
// One entry of the table: a key and a scalar value.  src: reasoned name
struct TableElement {
    int32_t m_iKey;             // 0x00
    float m_fValue;             // 0x04
};

// A counted table of keyed values.  src: reasoned name
struct KeyedTable {
    TableElement* m_pData;      // 0x00
    uint8_t m_Pad08[8];         // 0x08
    uint32_t m_uiCount;         // 0x10
};

// A held search result; -1 means "no entry".  src: reasoned name
struct SearchResult {
    uint32_t m_uiIndex;         // 0x00
};

// The value added to an entry.  src: reasoned name
extern "C" float AITimer_fTimer;

// Finds the entry for a key, appending one when missing.  src: reasoned name
extern "C" int32_t BSTArray_Add(KeyedTable* self, const int32_t* key);

// Accumulates delta into the value of the entry for key.  src: reasoned name
void CombatProblematicTargets_Add(KeyedTable* self, const int32_t* key, float delta)
{
    uint32_t count = self->m_uiCount;
    SearchResult found;
    found.m_uiIndex = (uint32_t)-1;

    uint32_t i = 0;
    while (i < count && found.m_uiIndex == (uint32_t)-1) {
        if (self->m_pData[i].m_iKey == *key)
            found.m_uiIndex = i;
        ++i;
    }

    uint32_t index = found.m_uiIndex;
    if (index == (uint32_t)-1) {
        int32_t lookupKey = *key;
        index = (uint32_t)BSTArray_Add(self, &lookupKey);
    }

    float value = AITimer_fTimer;
    value += delta;
    self->m_pData[index].m_fValue = value;
}
}   // namespace f4m_140845fc0

// @f4 0x140846040
// CombatProblematicTargets::QContains   combatbehaviorchargingmovement.cpp:316
namespace f4m_140846050 {
// A timer keyed by id: the time it runs out.
struct IdTimer
{
    uint32_t id;  // 00
    float expireTime;  // 04
};

extern float AITimer_fTimer;

struct IdTimerArray : BSTArrayHeapAllocator, BSTArrayBase
{
    IdTimer* items() const { return static_cast<IdTimer*>(data); }
    // Index of the timer for id, or 0xffffffff.
    uint32_t Find(const uint32_t& id) const
    {
        uint32_t index = 0xffffffff;
        for (uint32_t i = 0; i < size && index == 0xffffffff; ++i)
        {
            if (items()[i].id == id)
                index = i;
        }
        return index;
    }

    bool CombatProblematicTargets_QContains(const uint32_t& id) const;
};

// Returns whether the timer for id exists and has not yet run out.
bool IdTimerArray::CombatProblematicTargets_QContains(const uint32_t& id) const
{
    bool result = false;
    uint32_t index = Find(id);
    if (index != 0xffffffff)
        result = items()[index].expireTime - AITimer_fTimer > 0.0f;
    return result;
}
}   // namespace f4m_140846050

// @f4 0x1408462a0
// CombatProblematicTargets::LoadGame   combatbehaviorchargingmovement.cpp:348
namespace f4m_1408462b0 {
extern void BGSLoadGameBuffer_LoadFormID(uint64_t, uint64_t);
extern void BSTArray_SetSize(uint64_t, uint32_t);
extern uint32_t BGSLoadGameBuffer_LoadVariableSizedValue(uint64_t);
extern void AITimeStamp_LoadGame(uint64_t, uint64_t);

void CombatProblematicTargets_LoadGame(int64_t *argument1,uint64_t argument2)
{
  int64_t value1;
  uint32_t value2;
  uint64_t value3;
  int64_t value4;

  value2 = BGSLoadGameBuffer_LoadVariableSizedValue((uint64_t)(argument2));
  BSTArray_SetSize((uint64_t)(argument1), (uint32_t)(value2));
  if (value2 != 0) {
    value4 = 0;
    value3 = (uint64_t)value2;
    do {
      value1 = *argument1;
      BGSLoadGameBuffer_LoadFormID((uint64_t)(argument2), (uint64_t)(value1 + value4));
      AITimeStamp_LoadGame((uint64_t)(value1 + value4 + 4), (uint64_t)(argument2));
      value4 = value4 + 8;
      value3 = value3 - 1;
    } while (value3 != 0);
  }
  return;
}
}   // namespace f4m_1408462b0

// @f4 0x140846740
// CombatBehaviorContextChargingMovement::Enter   combatbehaviorchargingmovement.cpp:407
namespace f4m_140846750 {
extern "C" void CombatBehaviorContextCloseMovement_Enter(void* self);
extern "C" float BSRandom_Float(float a, float b);
extern "C" float DAT_14371ff40;
extern "C" float DAT_14371ff28;
extern "C" float AITimer_fTimer;

extern "C" void CombatBehaviorContextChargingMovement_Enter(void* self)
{
    CombatBehaviorContextCloseMovement_Enter(self);
    float t = BSRandom_Float(DAT_14371ff28, DAT_14371ff40);
    float r = BSRandom_Float(0.0f, t);
    *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(self) + 0x30) = AITimer_fTimer + r;
}
}   // namespace f4m_140846750

// @f4 0x140846ab0
// CombatBehaviorContextChargingMovement::ProcessEvent   combatbehaviorchargingmovement.cpp:468
namespace f4m_140846ac0 {
// src: PC_PDB_2019 0x140846ac0
// CombatBehaviorContextChargingMovement::ProcessEvent(const CombatActorHitEvent&): when the charging actor is hit by
// someone who can kill it, and no preferred target is pending, make the attacker its preferred target.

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

    // src: PC_PDB_2019 (Actor::CanKillMe)
    bool CanKillMe(Actor* apKiller) const;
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
bool BSPointerHandleManagerInterface_GetSmartPointer_2(const ActorHandle& ahHandle, ActorPtr& aspSmartPointerOut) throw();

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
            BSPointerHandleManagerInterface_GetSmartPointer_2(arReference.hActor, spActor);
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
class CombatController
{
public:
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

class CombatActorHitEvent
{
public:
    Actor* pAttacker;   // 00
    Actor* pTarget;     // 08
};

class TargetSource;

// src: PC_PDB_2019 (the default game heap allocation)
void* AllocateDefaultAlignedBytes(unsigned __int64 auiSize);

class CombatTargetSelectorPreferred
{
public:
    CombatTargetSelectorPreferred(void* apCombatController, TargetSource* apTarget, unsigned int auiPriority);

    // Reasoned: slot 5, starts using the selector once it is installed
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void Activate();

    // src: Gamebryo (NiPointer user operator new is the game heap)
    void* operator new(size_t stSize) { return AllocateDefaultAlignedBytes(stSize); }
    void operator delete(void* apMemory);

    char unk08[0x20 - 0x08];
    unsigned int bActive : 1;     // 20
    unsigned int bFinished : 1;   // 20
    char unk24[0x38 - 0x24];

    bool QInProgress() const { return !bFinished; }
};

// src: PC_PDB_2019 (NiPointer<CombatTargetSelectorPreferred>)
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* apObject);
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class CombatBehaviorContextChargingMovement
{
public:
    void ProcessEvent(const CombatActorHitEvent& arEvent) throw();

    char unk00[0x28];
    NiPointer<CombatTargetSelectorPreferred> spPriorityTarget;   // 28
};

void CombatBehaviorContextChargingMovement::ProcessEvent(const CombatActorHitEvent& arEvent) throw()
{
    ActorReferenceLock spattacker(CombatBehaviorController_pCurrentThread->pTreeData->pCombatController->GetAttacker());
    if (arEvent.pAttacker && arEvent.pTarget && arEvent.pTarget == spattacker.pActor)
    {
        if ((!spPriorityTarget || !spPriorityTarget->QInProgress()) && arEvent.pAttacker->CanKillMe(spattacker.pActor))
        {
            spPriorityTarget = new CombatTargetSelectorPreferred(CombatBehaviorController_pCurrentThread->pTreeData->pCombatController,
                                                                 reinterpret_cast<TargetSource*>(arEvent.pAttacker), 3);
            spPriorityTarget->Activate();
        }
    }
}
}   // namespace f4m_140846ac0

// @f4 0x140846c00
// CombatBehaviorContextChargingMovement::ProcessEvent   combatbehaviorchargingmovement.cpp:490
namespace f4m_140846c10 {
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
};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];

class TESForm {
public:
  virtual ~TESForm() throw();
  char formData[0x18];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;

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
  explicit ActorRef(const ActorSource &source) throw() {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};

struct CombatController {
  char state[0x68];
  unsigned hAttacker, hTarget;
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
  ActorSource Attacker() throw() {
    return ActorSource(spCachedAttacker, ActorHandle(hAttacker));
  }
  ActorSource Target() throw() {
    return ActorSource(spCachedTarget, ActorHandle(hTarget));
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

class CombatMeleeAttackEvent {
public:
  Actor *pAttacker;
  Actor *pTarget;
};

class CombatBehaviorContextChargingMovement {
public:
  char closeMovementData[0x50];
  float fTimeNearTargetWithoutHitting;

  void ProcessEvent(const CombatMeleeAttackEvent &arEvent);
};

// src: PC_PDB_2019 0x140846c10
void CombatBehaviorContextChargingMovement::ProcessEvent(
    const CombatMeleeAttackEvent &arEvent) {
  if (arEvent.pAttacker && arEvent.pTarget) {
    ActorRef spattacker(
        CombatBehaviorController_pCurrentThread->pController->pCombatController->Attacker());
    Actor *attacker = spattacker.actor;
    ActorRef sptarget(CombatBehaviorController_pCurrentThread->pController->pCombatController->Target());
    Actor *target = sptarget.actor;
    if (arEvent.pTarget == target && arEvent.pAttacker == attacker)
      fTimeNearTargetWithoutHitting = 0.0f;
  }
}
}   // namespace f4m_140846c10

// @f4 0x140846f20
// CombatBehaviorContextChargingMovement::CalcAllowSprintChance   combatbehaviorchargingmovement.cpp:838
namespace f4m_140846f30 {
struct ReferenceCounter
{
    virtual ~ReferenceCounter();
    virtual void DeleteThis();
    long count;

    void Release()
    {
        if ((_InterlockedDecrement(&count) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct CombatActor
{
    void* formVtable;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint32_t formState;
    ReferenceCounter handle;
};

struct CombatTarget
{
    uint8_t targetState[0x68];
    uint32_t actorHandle;
    uint8_t threatState[0x178 - 0x6c];
    CombatActor* actor;
};

struct CombatGroup
{
    uint8_t groupState[0x68];
    CombatTarget* target;
};

struct CombatContext
{
    uint8_t contextState[0x158];
    CombatGroup* group;
};

extern __declspec(thread) CombatContext* CombatBehaviorController_pCurrentThread;
extern const uint32_t BSUntypedPointerHandle_hNull;
extern const float DAT_142c48d60;

bool BSPointerHandleManagerInterface_GetSmartPointer_2(const uint32_t* handle, CombatActor** actor) throw();
float CombatAIFormulas_CalcFlipThrowProbability(CombatActor* actor) throw();
float CombatAIFormulas_CalcSprintChargeProbability(CombatActor* actor) throw();

struct TargetLookup
{
    CombatActor* acquired;
    CombatActor* actor;
    CombatActor* direct;
    uint32_t handle;

    TargetLookup(CombatActor* current, const uint32_t& selected)
    {
        direct = current;
        const uint32_t value = selected;
        acquired = 0;
        handle = value;
        if (value)
        {
            BSPointerHandleManagerInterface_GetSmartPointer_2(&handle, &acquired);
            current = acquired;
        }
        actor = current;
    }

    void Release(CombatActor* owned) const
    {
        if (owned)
            owned->handle.Release();
    }
};

struct CombatEvaluator
{
    float CombatBehaviorContextChargingMovement_CalcAllowSprintChance();
};

float CombatEvaluator::CombatBehaviorContextChargingMovement_CalcAllowSprintChance()
{
    CombatTarget* target = CombatBehaviorController_pCurrentThread->group->target;
    uint32_t targetHandle = target->actorHandle;
    CombatActor* actor = target->actor;
    float ratio = 0.0f;
    TargetLookup lookup(actor, actor ? BSUntypedPointerHandle_hNull : targetHandle);
    CombatActor* owned = lookup.acquired;
    CombatActor* selected = lookup.actor;
    if (selected)
    {
        const float remainder = DAT_142c48d60 - CombatAIFormulas_CalcFlipThrowProbability(selected);
        ratio = CombatAIFormulas_CalcSprintChargeProbability(selected) / remainder;
    }
    lookup.Release(owned);
    return ratio;
}
}   // namespace f4m_140846f30

// @f4 0x140847150
// CombatBehaviorContextChargingMovement::CalcFlipDynamicObjectChance   combatbehaviorchargingmovement.cpp:623
namespace f4m_140847160 {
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

// src: PC_PDB_2019 (Actor: its BSHandleRefObject at 0x20)
class Actor
{
public:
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

float CombatAIFormulas_CalcFlipThrowProbability(Actor* apActor) throw();   // the actor's chance to flip a dynamic object

// src: PC_PDB_2019 (CombatBehaviorContextChargingMovement, 112 bytes: bKeepTryingToFlipThrow at 0x54)
class CombatBehaviorContextChargingMovement
{
public:
    bool CheckShouldFlipThrow(bool abForce) throw();
    float CalcFlipDynamicObjectChance();

    char cContextData[0x54];
    bool bKeepTryingToFlipThrow;   // 0x54
};

// The chance that the attacker flips a dynamic object near its target (certain while it keeps trying to).
// src: PC_PDB_2019 0x140847160
float CombatBehaviorContextChargingMovement::CalcFlipDynamicObjectChance()
{
    float fChance = 0.0f;
    if (!bKeepTryingToFlipThrow)
    {
        CombatTargetPtr spattacker(CombatBehaviorController_pCurrentThread->pContext->pController->GetAttacker());
        if (spattacker.pActor && CheckShouldFlipThrow(false))
            fChance = CombatAIFormulas_CalcFlipThrowProbability(spattacker.pActor);
        return fChance;
    }
    return 1.0f;
}
}   // namespace f4m_140847160

// @f4 0x140847dd0
// CombatBehaviorContextChargingMovement::CheckDisengage   combatbehaviorchargingmovement.cpp:524
namespace f4m_140847de0 {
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

// src: PC_PDB_2019 (Actor: its BSHandleRefObject at 0x20)
class Actor
{
public:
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

extern float AITimer_fTimer;   // the current combat AI time

float CombatAIFormulas_CalcDisengageProbability(Actor* apActor) throw();   // the actor's chance to disengage from a charge

namespace BSRandom
{
    float Float0To1() throw();
}

// src: PC_PDB_2019 (AITimeStamp: a moment on the combat AI clock)
struct AITimeStamp
{
    float fTime;
};

// src: PC_PDB_2019 (CombatBehaviorContextChargingMovement, 112 bytes: AllowDisengage at 0x44)
class CombatBehaviorContextChargingMovement
{
public:
    bool CheckDisengage() const;

    char cContextData[0x44];
    AITimeStamp AllowDisengage;   // 0x44
};

// Whether the attacker breaks off its charge: once disengaging is allowed, with its disengage chance.
// src: PC_PDB_2019 0x140847de0
bool CombatBehaviorContextChargingMovement::CheckDisengage() const
{
    bool bDisengage = false;
    CombatTargetPtr spattacker(CombatBehaviorController_pCurrentThread->pContext->pController->GetAttacker());
    if (!(AllowDisengage.fTime - AITimer_fTimer > 0.0f) && spattacker.pActor)
        bDisengage = CombatAIFormulas_CalcDisengageProbability(spattacker.pActor) >= BSRandom::Float0To1();
    return bDisengage;
}
}   // namespace f4m_140847de0

// @f4 0x140848150
// CombatBehaviorContextChargingMovement::QCanSideswipe   combatbehaviorchargingmovement.cpp:886
namespace f4m_140848160 {
// src: PC_PDB_2019 0x140848160
// CombatBehaviorContextChargingMovement::QCanSideswipe: the thread's current combat attacker may sideswipe when its
// combat style allows it and it is not mobility-crippled.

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

    // src: PC_PDB_2019 (Actor::GetMobilityCrippled)
    unsigned char GetMobilityCrippled() const throw();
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
bool BSPointerHandleManagerInterface_GetSmartPointer_2(const ActorHandle& ahHandle, ActorPtr& aspSmartPointerOut) throw();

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
            BSPointerHandleManagerInterface_GetSmartPointer_2(arReference.hActor, spActor);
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

// Reasoned: the combat style settings the controller uses.
struct CombatStyleData
{
    char unk00[0x22];
    bool bAllowSideswipe;   // 22
};

// Reasoned: the combat controller of the actor whose behavior tree runs on this thread.
struct CombatController
{
    CachedActorReference GetAttacker() const { return CachedActorReference(pAttacker, hAttacker); }

    char unk000[0x48];
    CombatStyleData* pStyleData;  // 048
    char unk050[0x68 - 0x50];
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

class CombatBehaviorContextChargingMovement
{
public:
    bool QCanSideswipe() const throw();
};

bool CombatBehaviorContextChargingMovement::QCanSideswipe() const throw()
{
    bool bCanSideswipe = false;
    ActorReferenceLock spattacker(CombatBehaviorController_pCurrentThread->pTreeData->pCombatController->GetAttacker());
    if (spattacker.pActor)
        bCanSideswipe = CombatBehaviorController_pCurrentThread->pTreeData->pCombatController->pStyleData->bAllowSideswipe && !spattacker.pActor->GetMobilityCrippled();
    return bCanSideswipe;
}
}   // namespace f4m_140848160

// @f4 0x140848310
// CombatBehaviorContextChargingMovement::CheckMoveTarget   combatbehaviorchargingmovement.cpp:918
namespace f4m_140848320 {
struct HandleCount {
    virtual void Unk00();
    virtual void DeleteThis();
    uint32_t count;
};

struct Reference {
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Slot3D();
    virtual void Slot3E();
    virtual void Slot3F();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot4A();
    virtual void Slot4B();
    virtual void Slot4C();
    virtual void Slot4D();
    virtual void Slot4E();
    virtual void Slot4F();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot5A();
    virtual void Slot5B();
    virtual void Slot5C();
    virtual void Slot5D();
    virtual void Slot5E();
    virtual void Slot5F();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void Slot64();
    virtual void Slot65();
    virtual void Slot66();
    virtual void Slot67();
    virtual void Slot68();
    virtual void Slot69();
    virtual void Slot6A();
    virtual void Slot6B();
    virtual void Slot6C();
    virtual void Slot6D();
    virtual void Slot6E();
    virtual void Slot6F();
    virtual void Slot70();
    virtual void Slot71();
    virtual void Slot72();
    virtual void Slot73();
    virtual void Slot74();
    virtual void Slot75();
    virtual void Slot76();
    virtual void Slot77();
    virtual void Slot78();
    virtual void Slot79();
    virtual void Slot7A();
    virtual void Slot7B();
    virtual void Slot7C();
    virtual void Slot7D();
    virtual void Slot7E();
    virtual void Slot7F();
    virtual void Slot80();
    virtual void Slot81();
    virtual void Slot82();
    virtual void Slot83();
    virtual void Slot84();
    virtual void Slot85();
    virtual void Slot86();
    virtual void Slot87();
    virtual void Slot88();
    virtual void Slot89();
    virtual void Slot8A();
    virtual void Slot8B();
    virtual void Slot8C();
    virtual void Slot8D();
    virtual void Slot8E();
    virtual void Slot8F();
    virtual void Slot90();
    virtual void Slot91();
    virtual void Slot92();
    virtual void Slot93();
    virtual void Slot94();
    virtual void Slot95();
    virtual void Slot96();
    virtual void Slot97();
    virtual void Slot98();
    virtual void Slot99();
    virtual void Slot9A();
    virtual void Slot9B();
    virtual void Slot9C();
    virtual void Slot9D();
    virtual void Slot9E();
    virtual void Slot9F();
    virtual void SlotA0();
    virtual void SlotA1();
    virtual void SlotA2();
    virtual void SlotA3();
    virtual void SlotA4();
    virtual void SlotA5();
    virtual void SlotA6();
    virtual void SlotA7();
    virtual void SlotA8();
    virtual void SlotA9();
    virtual void SlotAA();
    virtual void SlotAB();
    virtual void SlotAC();
    virtual void SlotAD();
    virtual void SlotAE();
    virtual void SlotAF();
    virtual void SlotB0();
    virtual void SlotB1();
    virtual void SlotB2();
    virtual void SlotB3();
    virtual void SlotB4();
    virtual void SlotB5();
    virtual void SlotB6();
    virtual void SlotB7();
    virtual void SlotB8();
    virtual void SlotB9();
    virtual void SlotBA();
    virtual void SlotBB();
    virtual void SlotBC();
    virtual void SlotBD();
    virtual void SlotBE();
    virtual void SlotBF();
    virtual bool Check(int mode);
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    HandleCount handleCount;
};

struct Owner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t handle;
};

struct ReferenceSlot {
    Reference* ref;
    void* unk08;
};

void BSPointerHandleManagerInterface_GetSmartPointer_3(const uint32_t* handle, ReferenceSlot* out);

bool CombatBehaviorContextChargingMovement_CheckMoveTarget(Owner* self)
{
    uint32_t handle = self->handle;
    ReferenceSlot slot;
    slot.ref = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_3(&handle, &slot);
    Reference* held = slot.ref;
    bool result;
    if (held && !held->Check(0))
        result = true;
    else
        result = false;
    if (held) {
        HandleCount* h = &held->handleCount;
        if (((_InterlockedExchangeAdd((long*)&h->count, -1) - 1) & 0x3ff) == 0)
            h->DeleteThis();
    }
    return result;
}
}   // namespace f4m_140848320

// @f4 0x140848560
// CombatBehaviorContextChargingMovement::LoadGame   combatbehaviorchargingmovement.cpp:969
namespace f4m_140848570 {
// src: PC_PDB_2019 0x140848570 (declaration types; members are read and written at byte offsets)

bool BGSLoadGameBuffer_LoadFormID(uint8_t*, uint8_t*);
bool BGSLoadGameBuffer_LoadFormID_2(uint8_t*, uint8_t*);
uint8_t* CombatObjectT_Load(uint8_t*);
void CombatProblematicTargets_LoadGame(uint8_t*, uint8_t*);
void BGSLoadGameBuffer_LoadDataEndian(uint8_t*, uint8_t*, uint32_t, uint32_t);
void AITimeStamp_LoadGame(uint8_t*, uint8_t*);
void CombatBehaviorContextCloseMovement_LoadGame(uint8_t*, uint8_t*);

void CombatBehaviorContextChargingMovement_LoadGame(uint8_t* self, uint8_t* a1)
{
    uint8_t* v0;
    uint8_t* v1;
    uint8_t* r0;
    uint64_t t1;
    int32_t r2;
    uint8_t* r3;
    uint64_t t4;
    int32_t r5;
    uint64_t t6;
    uint64_t r7;
    CombatBehaviorContextCloseMovement_LoadGame(self, a1);
    r0 = CombatObjectT_Load(a1);
    t1 = *(uint64_t*)(self + 0x18);
    if ((t1 != (uint64_t)r0)) {
        if (((uint64_t)r0 != (uint64_t)0)) {
            _InterlockedIncrement((long*)(r0 + 0x8));
            v0 = r0;
        } else {
            v0 = 0;
        }
        *(uint64_t*)(self + 0x18) = (uint64_t)v0;
        if ((t1 != (uint64_t)0)) {
            r2 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t1 + 0x8));
            if ((r2 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t1) + 0x8))();
            }
        }
    }
    r3 = CombatObjectT_Load(a1);
    t4 = *(uint64_t*)(self + 0x28);
    if ((t4 != (uint64_t)r3)) {
        if (((uint64_t)r3 != (uint64_t)0)) {
            _InterlockedIncrement((long*)(r3 + 0x8));
            v1 = r3;
        } else {
            v1 = 0;
        }
        *(uint64_t*)(self + 0x28) = (uint64_t)v1;
        if ((t4 != (uint64_t)0)) {
            r5 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t4 + 0x8));
            if ((r5 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t4) + 0x8))();
            }
        }
    }
    AITimeStamp_LoadGame((self + 0x30), a1);
    AITimeStamp_LoadGame((self + 0x34), a1);
    AITimeStamp_LoadGame((self + 0x38), a1);
    AITimeStamp_LoadGame((self + 0x3c), a1);
    AITimeStamp_LoadGame((self + 0x40), a1);
    t6 = *(uint64_t*)(a1);
    r7 = ((uint64_t (*)(uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t6 + 0x8))(a1);
    if (((uint8_t)r7 >= (uint8_t)0x6)) {
        AITimeStamp_LoadGame((self + 0x44), a1);
    }
    BGSLoadGameBuffer_LoadFormID(a1, (self + 0x48));
    BGSLoadGameBuffer_LoadDataEndian(a1, (self + 0x50), 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(a1, (self + 0x4c), 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(a1, (self + 0x54), 1, 1);
    BGSLoadGameBuffer_LoadFormID_2(a1, (self + 0x20));
    CombatProblematicTargets_LoadGame((self + 0x58), a1);
}
}   // namespace f4m_140848570

// @f4 0x140849150
// CombatBehaviorSideswipe::ProcessEvent   combatbehaviorchargingmovement.cpp:1752
namespace f4m_140849160 {
struct Actor;
struct CombatPath;

// A pointer handle: the 32-bit bits live at offset zero.  // src: reasoned
struct ActorHandle
{
    unsigned iBits;
};

// The combat handle plus its cached smart pointer and the original target.
// src: reasoned
struct CombatHandlePtr
{
    Actor* spObject;
    Actor* pObject;
    Actor* savedAttacker;
    unsigned handleBits;
};

extern unsigned char BSUntypedPointerHandle_hNull[];  // hNull handle bits  // src: PDB 1.10.155

void BSPointerHandleManagerInterface_GetSmartPointer_2(ActorHandle* handle, CombatHandlePtr* result);  // GetSmartPointer
char ShouldStopForContactEvent_f(Actor* attacker);  // ShouldStopForContactEvent
void CombatBehaviorAccessors_Fail();                 // Fail
void CombatPath_Stop(CombatPath* path); // CombatPath::Stop

// The refcounted subobject embedded in Actor; slot 1 is DeleteThis.
// src: PDB 1.10.155
struct RefCountedObject
{
    virtual void destroying() {}
    virtual void DeleteThis() {}
    volatile long m_uiRefCount;
};

struct Actor
{
    char pad0[0x20];
    RefCountedObject handleRefObject;  // src: PDB 1.10.155
};

struct CombatBehaviorSideswipe
{
    char pad0[8];
    CombatPath* spPath;  // src: PDB 1.10.155
};

// src: PDB 1.10.155
struct ContactEvent
{
    char pad0[0x68];
    unsigned contactBits;
    char pad6C[0x178 - 0x6C];
    Actor* attacker;
};

struct ContactHolder
{
    char pad0[0x68];
    ContactEvent* event;
};

struct CombatState
{
    char pad0[0x148];
    unsigned stateFlag;
    char pad14C[0x158 - 0x14C];
    ContactHolder* holder;
};

// Per-thread combat state slot.  // src: PDB 1.10.155
extern __declspec(thread) CombatState* CombatBehaviorController_pCurrentThread;

// CombatBehaviorSideswipe::ProcessEvent  // src: PDB 1.10.155
void CombatBehaviorSideswipe_ProcessEvent(CombatBehaviorSideswipe* self, const void* /*event*/)
{
    ContactEvent* contact = CombatBehaviorController_pCurrentThread->holder->event;
    unsigned rawBits = contact->contactBits;

    ActorHandle bitsHandle;
    bitsHandle.iBits = rawBits;
    Actor* attacker = contact->attacker;

    ActorHandle* selected = (ActorHandle*)BSUntypedPointerHandle_hNull;
    if (attacker == nullptr)
        selected = &bitsHandle;
    unsigned iBits = selected->iBits;

    CombatHandlePtr attackerPtr;
    attackerPtr.savedAttacker = attacker;
    attackerPtr.spObject = nullptr;
    ActorHandle* handle = (ActorHandle*)&attackerPtr.handleBits;
    handle->iBits = iBits;

    Actor* heldActor = nullptr;
    Actor* current = attacker;

    if (iBits != 0)
    {
        BSPointerHandleManagerInterface_GetSmartPointer_2(handle, &attackerPtr);
        heldActor = attackerPtr.spObject;
        current = heldActor;
        attackerPtr.pObject = heldActor;
    }
    else
    {
        attackerPtr.pObject = current;
    }

    if (current != nullptr && self->spPath != nullptr && ShouldStopForContactEvent_f(current) != 0)
    {
        CombatPath_Stop(self->spPath);
        if (CombatBehaviorController_pCurrentThread->stateFlag != 1)
            CombatBehaviorAccessors_Fail();
    }

    if (heldActor != nullptr)
    {
        RefCountedObject* ref = &heldActor->handleRefObject;
        if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0)
            ref->DeleteThis();
    }
}
}   // namespace f4m_140849160

// @f4 0x140849770
// CombatBehaviorWithdraw::Update   combatbehaviorchargingmovement.cpp:2019
namespace f4m_140849780 {
// src: modding community reference-counted object layout
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

protected:
    volatile long refCount;
};

// src: modding community packed handle reference count
class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    template <class T, class S>
    unsigned int DecRefCountThen(T*& reloaded, S& source)
    {
        const unsigned int count = static_cast<unsigned int>(_InterlockedDecrement(&refCount));
        if ((count & 0x3ff) == 0) {
            DeleteThis();
            reloaded = source.GetAcquiredPointer();
        } else {
            reloaded = source.GetAcquiredPointer();
        }
        return count;
    }
};

// src: modding community reference hierarchy
class TESObjectREFR : public TESForm, public BSHandleRefObject {};

// src: PC_PDB_2019 0x140d89f00
class Actor : public TESObjectREFR {
public:
    bool IsMovementAnimationDriven() const;
};

// src: modding community intrusive pointer layout
template <class T>
class NiPointer {
public:
    NiPointer() : ptr(0) {}
    void Release()
    {
        if (ptr)
            ptr->DecRefCount();
    }

    T* get() const { return ptr; }
    T* operator->() const { return ptr; }

private:
    T* ptr;
};

// src: PC_PDB_2019 0x140023870
template <unsigned IndexBits, unsigned AgeShift>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : value(other.value) {}
    bool HasValue() const { return value != 0; }

private:
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    bool HasValue() const { return handle.HasValue(); }

private:
    Handle handle;
};

class HandleManager;

template <class T, class Manager = HandleManager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& result);
};

extern const BSPointerHandle<Actor> BSUntypedPointerHandle_hNull;

__declspec(noalias) bool BSPointerHandleManagerInterface_GetSmartPointer_2(const BSPointerHandle<Actor>& handle, NiPointer<Actor>& result);

// src: PC_PDB_2019 0x140ff8fd0
template <class T>
class CombatHandlePtrProxy {
public:
    CombatHandlePtrProxy(T* ptr, const BSPointerHandle<T>& handle) : ptr(ptr), handle(handle) {}

    T* ptr;
    BSPointerHandle<T> handle;
};

// src: PC_PDB_2019 0x1410332f0
template <class T>
class CombatHandlePtr {
public:
    CombatHandlePtr() {}
    CombatHandlePtr(const CombatHandlePtrProxy<T>& source)
    {
        T* resolved = source.ptr;
        if (source.handle.HasValue()) {
            BSPointerHandleManagerInterface<T>::GetSmartPointer(source.handle, smartPtr);
            resolved = smartPtr.get();
        }
        ptr = resolved;
    }
    T* Resolve(const CombatHandlePtrProxy<T>& source, T*& acquired)
    {
        acquired = 0;
        if (source.handle.HasValue()) {
            BSPointerHandleManagerInterface_GetSmartPointer_2(source.handle, smartPtr);
            acquired = smartPtr.get();
            ptr = acquired;
        } else {
            ptr = source.ptr;
        }
        return ptr;
    }

    T* GetAcquiredPointer() const { return smartPtr.get(); }

    operator T*() const { return ptr; }
    T* operator->() const { return ptr; }

private:
    NiPointer<T> smartPtr;
    T* ptr;
};

// src: reasoned names for the controller's actor handles and borrowed references
class CombatController {
    std::aligned_storage<0x68, 8>::type controllerData;
    BSPointerHandle<Actor> attackerHandle;
    BSPointerHandle<Actor> targetHandle;
    std::aligned_storage<0x108, 8>::type combatState;
    Actor* attackerOverride;
    Actor* targetOverride;

public:
    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        BSPointerHandle<Actor> handle = attackerHandle;
        Actor* attacker = attackerOverride;
        return CombatHandlePtrProxy<Actor>(attacker, attacker ? BSUntypedPointerHandle_hNull : handle);
    }

    CombatHandlePtrProxy<Actor> GetTarget() const
    {
        BSPointerHandle<Actor> handle = targetHandle;
        Actor* target = targetOverride;
        return CombatHandlePtrProxy<Actor>(target, target ? BSUntypedPointerHandle_hNull : handle);
    }
};

// src: reasoned names for the controller used by the active behavior thread
class CombatBehaviorController {
    std::aligned_storage<0x68, 8>::type controllerData;

public:
    CombatController* combatController;
};

// src: PC_PDB_2019 0x1410c7be0
class CombatBehaviorThread {
    std::aligned_storage<0x158, 8>::type threadState;

public:
    CombatBehaviorController* behaviorController;

    void SetFailed(bool failed);
    void Ascend();
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// src: PC_PDB_2019 0x140848320
class CombatBehaviorContextChargingMovement {
public:
    bool CheckMoveTarget() const;
};

class CombatBehaviorAction {};

template <class Context, class Action>
class CombatBehaviorContextChild : public Action {
public:
    Context* GetContext() const;
};

template <class Context>
class CombatBehaviorContextAction : public CombatBehaviorContextChild<Context, CombatBehaviorAction> {};

class CombatNonSupportContactEvent;

template <class Action, class Event>
class CombatBehaviorEventSink {};

// src: PC_PDB_2019 0x1411d8f80
class CombatPath {
public:
    enum SPEED { kDefaultSpeed };
    enum STATE {
        kFirstActiveState = 1,
        kLastActiveState = 4,
        kFailed = 6
    };

    virtual ~CombatPath();
    virtual void DeleteThis();
    virtual bool GetPathDestination(class BSPathingLocation& destination) const;
    virtual bool GetPathDistance(float& distance) const;
    virtual bool CalculatePathLocation(float distance, class NiPoint3& location) const;
    virtual void Update();

    STATE GetState() const { return state; }
    void DecRefCount();

private:
    long refCount;
    unsigned int pathFlags;
    unsigned int requestID;
    STATE state;
};

class CombatAimController;
class CombatDisableActionController;

// src: PC_PDB_2019 0x140849780
class CombatBehaviorWithdraw
    : public CombatBehaviorContextAction<CombatBehaviorContextChargingMovement>,
      public CombatBehaviorEventSink<CombatBehaviorWithdraw, const CombatNonSupportContactEvent> {
public:
    void Update();
    void Initialize();

private:
    CombatPath::SPEED eSpeed;
    CombatPath::SPEED eGoalSpeed;
    NiPointer<CombatPath> spPath;
    NiPointer<CombatAimController> spAimController;
    NiPointer<CombatDisableActionController> spDisableActionController;
    bool bRelentMode;
};

// src: PC_PDB_2019 0x14123c6e0
class CombatAIFormulas {
public:
    static float CalcRelentDistance(Actor* attacker, Actor* target);
};

float CombatAIFormulas_CalcChargeDistance(Actor* attacker, Actor* target);

// src: PC_PDB_2019 0x1410b6a90
class CombatUtilities {
public:
    static float CalculateDistanceSquared(const TESObjectREFR* attacker, const TESObjectREFR* target);
};

// src: PC_PDB_2019 0x140849780
void CombatBehaviorWithdraw::Update()
{
    CombatHandlePtr<Actor> spattacker(CombatBehaviorController_pCurrentThread->behaviorController->combatController->GetAttacker());
    Actor* const attacker = spattacker;
    Actor* attackerRef = spattacker.GetAcquiredPointer();
    if (!spPath.get()) {
        if ((reinterpret_cast<uintptr_t>(attacker) & 1) != 0) {
            if (!attacker->IsMovementAnimationDriven())
                Initialize();
        } else {
            if (!attacker->IsMovementAnimationDriven())
                Initialize();
        }
    }

    if (spPath.get()) {
        spPath->Update();
        if (spPath->GetState() == CombatPath::kFailed) {
            CombatBehaviorThread* thread = CombatBehaviorController_pCurrentThread;
            thread->SetFailed(true);
            thread->Ascend();
        } else {
            const CombatPath* __restrict pPath = spPath.get();
            if (static_cast<unsigned int>(pPath->GetState()) - CombatPath::kFirstActiveState <=
                    CombatPath::kLastActiveState - CombatPath::kFirstActiveState &&
                GetContext()->CheckMoveTarget()) {
            CombatHandlePtr<Actor> sptarget;
            Actor* targetRef;
            Actor* const target = sptarget.Resolve(
                CombatBehaviorController_pCurrentThread->behaviorController->combatController->GetTarget(), targetRef);
            float distance = CombatAIFormulas_CalcChargeDistance(attacker, target);
            if (bRelentMode) {
                const float relentDistance = CombatAIFormulas::CalcRelentDistance(attacker, target);
                if (!(distance > relentDistance))
                    distance = relentDistance;
            }

            if (CombatUtilities::CalculateDistanceSquared(attacker, target) >= distance * distance)
                CombatBehaviorController_pCurrentThread->Ascend();
            if (targetRef)
                targetRef->DecRefCountThen(attackerRef, spattacker);
            } else {
                CombatBehaviorController_pCurrentThread->Ascend();
            }
        }
    }
    if (attackerRef) {
        if ((reinterpret_cast<uintptr_t>(attackerRef) & 1) != 0)
            attackerRef->DecRefCount();
        else
            attackerRef->DecRefCount();
    }
}
}   // namespace f4m_140849780

// @f4 0x14084a4f0
// CombatBehaviorChargePast::BuildPath   combatbehaviorchargingmovement.cpp:2150
namespace f4m_14084a500 {
// The shared Actor header lacks GetLocationOnActor. Only the bases
// needed for the handle reference count are described here.
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR
{
public:
    const NiPoint3& GetLocationOnActor() const;
};
class HandleManager;
class CombatController;

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
private:
    T* m_pObject;
};

// The handle copy constructor preserves the order of the cached actor and handle reads.
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    BSUntypedPointerHandle() : uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& ahHandle) : uiHandle(ahHandle.uiHandle) {}

    unsigned int uiHandle;  // guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    unsigned int uiBits;          // +00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +08
};

extern HandleEntry BSPointerHandleManager_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        unsigned int uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            unsigned int uiIndex = uiHandle & Handle::INDEX_MASK;
            unsigned int uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_HandleEntries[uiIndex];
            arspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (arspObject->m_uiRefCount >> 11) != uiIndex)
                arspObject = 0;
        }
        else
        {
            arspObject = 0;
        }
        return arspObject != 0;
    }
};

extern const BSPointerHandle<Actor> BSUntypedPointerHandle_hNull;  // a null actor handle

// A cached pointer, or the handle to look it up by when there is no cached pointer.
// The class names are from the symbols; the member names are guesses.
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(T* apPointer, BSPointerHandle<T> ahHandle) : pPointer(apPointer), hHandle(apPointer ? BSUntypedPointerHandle_hNull : ahHandle) {}

    T* pPointer;                 // +00
    BSPointerHandle<T> hHandle;  // +08
};

// Holds the object of a CombatHandlePtrProxy alive while it is used (member names are guesses).
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hHandle.uiHandle)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hHandle, spPointer);
            pPointer = spPointer;
        }
        else
        {
            pPointer = arProxy.pPointer;
        }
    }

    NiPointer<T> spPointer;  // +00
    T* pPointer;             // +08
};

// Partial layouts for the fields used by this movement action.

class AITimer
{
public:
    float fStartTime;  // +00
    float fDuration;   // +04
};

class CombatState
{
public:
    uint64_t uiUnknown00;  // meaning unknown
    uint64_t uiUnknown08;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
    uint64_t uiUnknown18;  // meaning unknown
    uint16_t uiUnknown20;  // meaning unknown
    bool bUnknown22;       // meaning unknown
};

class CombatInventory
{
public:
    unsigned char unknown00[0x1B4];

    float fOptimalMinRange;                                       // +1B4
};

class CombatController
{
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker);
    }
    CombatHandlePtrProxy<Actor> GetTarget() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedTarget, hTarget);
    }

    unsigned char unknown00[0x48];
    CombatState* pCombatState;
    CombatInventory* pCombatInventory;
    unsigned char unknown58[0x10];

    BSPointerHandle<Actor> hAttacker;
    BSPointerHandle<Actor> hTarget;
    unsigned char unknown70[0x108];

    NiPointer<Actor> spCachedAttacker;
    NiPointer<Actor> spCachedTarget;
};

class CombatBehaviorController
{
public:
    unsigned char unknown00[0x68];
    CombatController* pCombatController;
};

template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT() {}
    CombatFlagsT(T aFlags) : Flags(aFlags) {}

    T Flags;  // src: PC_PDB_2019 (CombatFlagsT<__int64>)
};

class CombatBehaviorThread
{
public:
    unsigned char unknown00[0x158];
    CombatBehaviorController* pController;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

float Actor_GetWidth(Actor* apActor);  // Actor::GetActorWidthOrRefDiameter (not bound in the map)

class CombatPathingRequest
{
public:
    uint64_t uiUnknown00[0x12];  // placeholder
    float fSpeed;                // +90
};

class CombatObject : public NiRefObject
{
};

class CombatPath : public CombatObject
{
public:
    enum SPEED : int
    {
        SPEED_5 = 5
    };

    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual void Start();
    virtual void UnknownVirtual40();
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual50();
    virtual void UnknownVirtual58();
    virtual void UnknownVirtual60();
    virtual void UnknownVirtual68();
    virtual void UnknownVirtual70();
    virtual void UnknownVirtual78();
    virtual void UnknownVirtual80();
    virtual CombatPathingRequest* GetPathingRequest() const;

    static float GetNormalizedSpeed(SPEED aeSpeed);
};

class CombatPathUtilities
{
public:
    static CombatPath* CreatePath(Actor* apActor, const NiPoint3& arDestination, float afRadius, CombatFlagsT<__int64> aFlags);
};

// Only the zero-initialized options word is observed here.
struct CommandOptions
{
    struct Flags { unsigned int value; } data;
    CommandOptions() { data.value = 0; }
};

class CombatAimControllerBase : public NiRefObject
{
public:
};

class CombatAimController : public CombatAimControllerBase
{
public:
    enum PRIORITY : int;

    CombatController* pCombatController;               // +10
    NiPoint3 AimLocation;                              // +18
    BSPointerHandle<TESObjectREFR> hTarget;            // +24
    PRIORITY ePriority;                                // +28
    PRIORITY eCurrentPriority;                         // +2C
    unsigned int uiOwnerID;                            // +30
    CombatFlagsT<int> Flags;                           // +34
    AITimer UpdateTimer;                               // +38
};

class CombatDisableAimController : public CombatAimController
{
public:
    CombatDisableAimController(void* apCombatController, unsigned int auiOwnerID, CommandOptions aOptions) throw();
};

extern const float DAT_143720018;
extern const float DAT_143720030;

class CombatBehaviorChargePast
{
public:
    bool BuildPath();
    NiPoint3A CalculateDestination() throw();

    unsigned char ucBases[0x10];                    // the two base classes
    __declspec(align(16)) NiPoint3A SavedTargetPos;                       // +0x10
    NiPointer<CombatPath> spPath;                   // +0x20
    NiPointer<CombatAimController> spAimController;  // +0x28
    bool bSide;                                     // +0x30
    bool bFront;                                    // +0x31
    bool Sprint;                                    // +0x32
};

template <class T>
__forceinline void ReleaseHandleRef(NiPointer<T>& arsp)
{
    T* p = arsp;
    if (p)
        p->DecRefCount();
}

// src: PC_PDB_2019 0x14084a500
bool CombatBehaviorChargePast::BuildPath()
{
    CombatHandlePtr<Actor> spattacker(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetAttacker());
    CombatHandlePtr<Actor> sptarget(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetTarget());
    bool bResult = spattacker.pPointer && sptarget.pPointer && CombatBehaviorController_pCurrentThread->pController->pCombatController->pCombatState->bUnknown22;
    if (bResult)
    {
        const NiPoint3& attackerLocation = spattacker.pPointer->GetLocationOnActor();
        float fX = attackerLocation.x;
        float fY = attackerLocation.y;
        float fZ = attackerLocation.z;
        const NiPoint3& targetLocation = sptarget.pPointer->GetLocationOnActor();
        fY -= targetLocation.y;
        fX -= targetLocation.x;
        fZ -= targetLocation.z;
        CombatInventory* pInventory = CombatBehaviorController_pCurrentThread->pController->pCombatController->pCombatInventory;
        // Separate thresholds keep sprinting stable as the distance changes.
        if (Sprint)
        {
            float fDistanceSquared = fX * fX + fY * fY + fZ * fZ;
            float fRange = DAT_143720018 * pInventory->fOptimalMinRange;
            fRange *= fRange;
            if (!((float)(!(fDistanceSquared >= fRange) ? -1 : fDistanceSquared > fRange) >= 0.0f))
                Sprint = false;
        }
        else
        {
            float fDistanceSquared = fX * fX + fY * fY + fZ * fZ;
            float fRange = DAT_143720030 * pInventory->fOptimalMinRange;
            fRange *= fRange;
            if ((float)(!(fDistanceSquared >= fRange) ? -1 : fDistanceSquared > fRange) > 0.0f)
                Sprint = true;
        }

        float fRadius = Actor_GetWidth(spattacker.pPointer);
        __declspec(align(16)) NiPoint3A destination = CalculateDestination();
        spPath = CombatPathUtilities::CreatePath(spattacker.pPointer, destination, fRadius, Sprint ? 7 : 5);
        spPath->GetPathingRequest()->fSpeed = CombatPath::GetNormalizedSpeed(CombatPath::SPEED_5);
        spPath->Start();
        SavedTargetPos.NiPoint3::operator=(sptarget.pPointer->GetLocationOnActor());
        if (!spAimController)
        {
            void* storage = MemoryManager::Instance().Allocate(sizeof(CombatDisableAimController), 0, false);
            CombatDisableAimController* aim = 0;
            if (storage)
            {
                CombatController* controller = CombatBehaviorController_pCurrentThread->pController->pCombatController;
                aim = new (storage) CombatDisableAimController(controller, 6, CommandOptions());
            }
            spAimController = aim;
        }
    }
    ReleaseHandleRef(sptarget.spPointer);
    ReleaseHandleRef(spattacker.spPointer);
    return bResult;
}
}   // namespace f4m_14084a500

// @f4 0x14084ac00
// CombatBehaviorChargePast::ProcessEvent   combatbehaviorchargingmovement.cpp:2271
namespace f4m_14084ac10 {
struct Actor;
struct CombatPath;

// A pointer handle: the 32-bit bits live at offset zero.  // src: reasoned
struct ActorHandle
{
    unsigned iBits;
};

// The combat handle plus its cached smart pointer and the resolved target.
// src: reasoned
struct CombatHandlePtr
{
    Actor* spObject;
    Actor* pObject;
    Actor* savedAttacker;
    unsigned handleBits;
};

extern unsigned char BSUntypedPointerHandle_hNull[];  // hNull handle bits  // src: PDB 1.10.155

void BSPointerHandleManagerInterface_GetSmartPointer_2(ActorHandle* handle, CombatHandlePtr* result);  // GetSmartPointer
char ShouldStopForContactEvent_f(Actor* attacker);  // ShouldStopForContactEvent
void CombatBehaviorAccessors_Fail();                 // Fail
void CombatPath_Stop(CombatPath* path); // CombatPath::Stop

// The refcounted subobject embedded in Actor; slot 1 is DeleteThis.
// src: PDB 1.10.155
struct RefCountedObject
{
    virtual void destroying() {}
    virtual void DeleteThis() {}
    volatile long m_uiRefCount;
};

struct Actor
{
    char pad0[0x20];
    RefCountedObject handleRefObject;  // src: PDB 1.10.155
};

struct CombatBehaviorChargePast
{
    char pad0[0x20];
    CombatPath* spPath;  // src: PDB 1.10.155
};

// src: PDB 1.10.155
struct ContactEvent
{
    char pad0[0x68];
    unsigned contactBits;
    char pad6C[0x178 - 0x6C];
    Actor* attacker;
};

struct ContactHolder
{
    char pad0[0x68];
    ContactEvent* event;
};

struct CombatState
{
    char pad0[0x148];
    unsigned stateFlag;
    char pad14C[0x158 - 0x14C];
    ContactHolder* holder;
};

// Per-thread combat state slot.  // src: PDB 1.10.155
extern __declspec(thread) CombatState* CombatBehaviorController_pCurrentThread;

// CombatBehaviorChargePast::ProcessEvent  // src: PDB 1.10.155
void CombatBehaviorChargePast_ProcessEvent(CombatBehaviorChargePast* self, const void* /*event*/)
{
    ContactEvent* contact = CombatBehaviorController_pCurrentThread->holder->event;
    unsigned rawBits = contact->contactBits;

    ActorHandle bitsHandle;
    bitsHandle.iBits = rawBits;
    Actor* attacker = contact->attacker;

    ActorHandle* selected = (ActorHandle*)BSUntypedPointerHandle_hNull;
    if (attacker == nullptr)
        selected = &bitsHandle;
    unsigned iBits = selected->iBits;

    CombatHandlePtr attackerPtr;
    attackerPtr.savedAttacker = attacker;
    attackerPtr.spObject = nullptr;
    ActorHandle* handle = (ActorHandle*)&attackerPtr.handleBits;
    handle->iBits = iBits;

    Actor* heldActor = nullptr;
    Actor* current = attacker;

    if (iBits != 0)
    {
        BSPointerHandleManagerInterface_GetSmartPointer_2(handle, &attackerPtr);
        heldActor = attackerPtr.spObject;
        current = heldActor;
        attackerPtr.pObject = heldActor;
    }
    else
    {
        attackerPtr.pObject = current;
    }

    if (current != nullptr && self->spPath != nullptr && ShouldStopForContactEvent_f(current) != 0)
    {
        CombatPath_Stop(self->spPath);
        if (CombatBehaviorController_pCurrentThread->stateFlag != 1)
            CombatBehaviorAccessors_Fail();
    }

    if (heldActor != nullptr)
    {
        RefCountedObject* ref = &heldActor->handleRefObject;
        if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0)
            ref->DeleteThis();
    }
}
}   // namespace f4m_14084ac10

// @f4 0x14084ad00
// CombatBehaviorChargePast::SaveGame   combatbehaviorchargingmovement.cpp:2286
namespace f4m_14084ad10 {
struct CombatBehaviorChargePast;
struct BGSSaveFormBuffer;

struct CombatBehaviorChargePast
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0xf];
    void* m20; // +0x20
    void* m28; // +0x28
    unsigned char m30; // +0x30
    unsigned char m31; // +0x31
    unsigned char m32; // +0x32
};

struct BGSSaveFormBuffer
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    unsigned int m10; // +0x10
    int m14; // +0x14
};

void* BGSSaveGameBuffer_SaveData(void*, void*, int, int);
void* BGSSaveGameBuffer_ExpandBuffer(void*, int);
void* CombatObjectT_Save(void*, void*);

void CombatBehaviorChargePast_SaveGame(CombatBehaviorChargePast* apThis, BGSSaveFormBuffer* apSaveGameBuffer)
{
    CombatObjectT_Save(apSaveGameBuffer, apThis->m20);
    CombatObjectT_Save(apSaveGameBuffer, apThis->m28);
    int value6 = apSaveGameBuffer->m14 + 1;
    int value7 = apThis->m30;
    if (((unsigned int)(apSaveGameBuffer->m14 + 1)) > apSaveGameBuffer->m10)
    {
        int value3 = apSaveGameBuffer->m14 + 1;
        int value4 = apThis->m30;
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, apSaveGameBuffer->m14 + 1);
        value6 = value3;
        value7 = value4;
    }
    void* value8 = apSaveGameBuffer->m8;
    ((unsigned char*)apSaveGameBuffer->m8)[(unsigned int)apSaveGameBuffer->m14] = value7;
    apSaveGameBuffer->m14 = value6;
    int value12 = apThis->m31;
    if (((unsigned int)(value6 + 1)) > apSaveGameBuffer->m10)
    {
        int value10 = apThis->m31;
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, value6 + 1);
        value12 = value10;
    }
    ((unsigned char*)apSaveGameBuffer->m8)[(unsigned int)apSaveGameBuffer->m14] = value12;
    apSaveGameBuffer->m14 = value6 + 1;
    BGSSaveGameBuffer_SaveData(apSaveGameBuffer, &apThis->m10, 0 + 0x10, 0);
    int value17 = apThis->m32;
    int value18 = apSaveGameBuffer->m14 + 1;
    if (((unsigned int)(apSaveGameBuffer->m14 + 1)) > apSaveGameBuffer->m10)
    {
        int value14 = apThis->m32;
        int value15 = apSaveGameBuffer->m14 + 1;
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, apSaveGameBuffer->m14 + 1);
        value17 = value14;
        value18 = value15;
    }
    ((unsigned char*)apSaveGameBuffer->m8)[(unsigned int)apSaveGameBuffer->m14] = value17;
    apSaveGameBuffer->m14 = value18;
}
}   // namespace f4m_14084ad10

// @f4 0x14084add0
// CombatBehaviorChargePast::LoadGame   combatbehaviorchargingmovement.cpp:2301
namespace f4m_14084ade0 {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


struct Stream_14084ade0;

struct Shared_14084ade0 {
    virtual void Dummy0();
    virtual void Destroy();     // slot 1
    volatile long refCount;     // 0x08
};

Shared_14084ade0* CombatObjectT_Load(Stream_14084ade0* stream);
void BGSLoadGameBuffer_LoadDataEndian(Stream_14084ade0* stream, void* dst, uint32_t size, uint32_t flag);
void BGSLoadGameBuffer_LoadData(Stream_14084ade0* stream, void* dst, uint32_t size);

struct Ref_14084ade0 {
    Shared_14084ade0* p;

    void Assign(Shared_14084ade0* n) {
        Shared_14084ade0* old = p;
        if (old == n)
            return;
        if (n)
            _InterlockedIncrement(&n->refCount);
        p = n;
        if (old && AtomicDecrement(&old->refCount) == 0)
            old->Destroy();
    }
};

struct Loader_14084ade0 {
    char pad00[0x10];
    char data[0x10];            // 0x10
    Ref_14084ade0 a;            // 0x20
    Ref_14084ade0 b;            // 0x28
    uint8_t f0;                 // 0x30
    uint8_t f1;                 // 0x31
    uint8_t f2;                 // 0x32

    void CombatBehaviorChargePast_LoadGame(Stream_14084ade0* s);
};

void Loader_14084ade0::CombatBehaviorChargePast_LoadGame(Stream_14084ade0* s) {
    a.Assign(CombatObjectT_Load(s));
    b.Assign(CombatObjectT_Load(s));
    BGSLoadGameBuffer_LoadDataEndian(s, &f0, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(s, &f1, 1, 1);
    BGSLoadGameBuffer_LoadData(s, data, 0x10);
    BGSLoadGameBuffer_LoadDataEndian(s, &f2, 1, 1);
}
}   // namespace f4m_14084ade0

// @f4 0x14084b280
// CombatBehaviorSprintAway::Update   combatbehaviorchargingmovement.cpp:2370
namespace f4m_14084b290 {
class CombatBehaviorContextChargingMovement
{
public:
    bool CheckMoveTarget() const;
};

// One entry of the thread's context stack (names are guesses).
struct CombatBehaviorContextEntry
{
    void* pNode;          // +00 meaning unknown
    uint32_t uiOffset;    // +08 offset of the context in the stack buffer
};

// The thread's context stack: one buffer that holds the contexts, and the entries that locate them.
// Names are guesses; the entry array keeps a small local buffer (flag in the top bit of its capacity).
class CombatBehaviorContextStack
{
public:
    char* pBuffer;                       // +00
    uint64_t uiUnknown08;                // meaning unknown
    uint32_t uiEntryCapacity;            // +10 top bit set: entries are in the local buffer
    uint32_t uiUnknown14;                // meaning unknown
    union
    {
        CombatBehaviorContextEntry* pHeapEntries;      // +18
        CombatBehaviorContextEntry kLocalEntries[1];   // +18
    };

    const CombatBehaviorContextEntry* GetEntries() const
    {
        return (uiEntryCapacity & 0x80000000) ? kLocalEntries : pHeapEntries;
    }

    template <class T>
    T* GetAt(uint32_t auiIndex) const
    {
        return (T*)(pBuffer + GetEntries()[auiIndex].uiOffset);
    }
};

// The current context: the stack that holds it and its entry index (names are guesses).
struct CombatBehaviorContextRef
{
    CombatBehaviorContextStack* pStack;  // +00
    uint32_t uiIndex;                    // +08

    template <class T>
    T* Get() const
    {
        return pStack->GetAt<T>(uiIndex);
    }
};

class CombatBehaviorThread
{
public:
    uint64_t uiUnknown0;  // meaning unknown
    uint64_t uiUnknown8;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
    uint64_t uiUnknown18;  // meaning unknown
    uint64_t uiUnknown20;  // meaning unknown
    uint64_t uiUnknown28;  // meaning unknown
    uint64_t uiUnknown30;  // meaning unknown
    uint64_t uiUnknown38;  // meaning unknown
    uint64_t uiUnknown40;  // meaning unknown
    uint64_t uiUnknown48;  // meaning unknown
    uint64_t uiUnknown50;  // meaning unknown
    uint64_t uiUnknown58;  // meaning unknown
    uint64_t uiUnknown60;  // meaning unknown
    uint64_t uiUnknown68;  // meaning unknown
    uint64_t uiUnknown70;  // meaning unknown
    uint64_t uiUnknown78;  // meaning unknown
    uint64_t uiUnknown80;  // meaning unknown
    uint64_t uiUnknown88;  // meaning unknown
    uint64_t uiUnknown90;  // meaning unknown
    uint64_t uiUnknown98;  // meaning unknown
    uint64_t uiUnknownA0;  // meaning unknown
    uint64_t uiUnknownA8;  // meaning unknown
    uint64_t uiUnknownB0;  // meaning unknown
    uint64_t uiUnknownB8;  // meaning unknown
    uint64_t uiUnknownC0;  // meaning unknown
    uint64_t uiUnknownC8;  // meaning unknown
    uint64_t uiUnknownD0;  // meaning unknown
    uint64_t uiUnknownD8;  // meaning unknown
    uint64_t uiUnknownE0;  // meaning unknown
    uint64_t uiUnknownE8;  // meaning unknown
    uint64_t uiUnknownF0;  // meaning unknown
    uint64_t uiUnknownF8;  // meaning unknown
    uint64_t uiUnknown100;  // meaning unknown
    uint64_t uiUnknown108;  // meaning unknown
    uint64_t uiUnknown110;  // meaning unknown
    uint64_t uiUnknown118;  // meaning unknown
    uint64_t uiUnknown120;  // meaning unknown
    CombatBehaviorContextRef kContext;              // +128

    void SetFailed(bool abFailed);
    void Ascend();

    template <class T>
    T* GetCurrentContext() const
    {
        CombatBehaviorContextRef kRef = kContext;
        return kRef.Get<T>();
    }
};

// The behavior thread that is updating on this thread (name is a guess).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// The path the sprint follows (names are guesses; only what Update needs).
class CombatPath : public NiRefObject
{
public:
    virtual void UnknownVirtual10();  // unused here
    virtual void UnknownVirtual18();  // unused here
    virtual void UnknownVirtual20();  // unused here
    virtual void Update();

    unsigned int uiUnknown0C;  // meaning unknown
    enum STATE : unsigned;
    STATE eState;              // +14

    // True for states 1 to 4. The name and the meaning of these states are guesses.
    bool QInProgress() const { return eState >= 1 && eState <= 4; }
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
    T* operator->() const { return m_pObject; }
};

class CombatAimController;

class CombatBehaviorAction
{
};

template <class Context, class Action>
class CombatBehaviorContextChild
{
public:
    Context* GetContext() const
    {
        return CombatBehaviorController_pCurrentThread->GetCurrentContext<Context>();
    }
};

template <class Context>
class CombatBehaviorContextAction : public CombatBehaviorContextChild<Context, CombatBehaviorAction>
{
};

class CombatNonSupportContactEvent;

template <class Sink, class Event>
class CombatBehaviorEventSink
{
};

class CombatBehaviorSprintAway
    : public CombatBehaviorContextAction<CombatBehaviorContextChargingMovement>,
      public CombatBehaviorEventSink<CombatBehaviorSprintAway, const CombatNonSupportContactEvent>
{
public:
    NiPointer<CombatPath> spPath;                  // +08
    NiPointer<CombatAimController> spAimController;  // +10

    void Update();
};

// src: PC_PDB_2019 0x14084b290
void CombatBehaviorSprintAway::Update()
{
    spPath->Update();
    if (spPath->eState == 6)  // failed (QBuildingFailed tests the same state)
    {
        CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
        pThread->SetFailed(true);
        pThread->Ascend();
        return;
    }
    if (spPath->QInProgress() && GetContext()->CheckMoveTarget())
        return;
    CombatBehaviorController_pCurrentThread->Ascend();
}
}   // namespace f4m_14084b290

// @f4 0x14084b350
// CombatBehaviorSprintAway::ProcessEvent   combatbehaviorchargingmovement.cpp:2382
namespace f4m_14084b360 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

struct Actor;
struct CombatPath;

// A pointer handle: the 32-bit bits live at offset zero.  // src: reasoned
struct ActorHandle
{
    unsigned iBits;
};

// The combat handle plus its cached smart pointer and the original target.
// src: reasoned
struct CombatHandlePtr
{
    Actor* spObject;
    Actor* pObject;
    Actor* savedAttacker;
    unsigned handleBits;
};

extern unsigned char BSUntypedPointerHandle_hNull[];  // hNull handle bits  // src: PDB 1.10.155

void BSPointerHandleManagerInterface_GetSmartPointer_2(ActorHandle* handle, CombatHandlePtr* result);  // GetSmartPointer
char ShouldStopForContactEvent_f(Actor* attacker);  // ShouldStopForContactEvent
void CombatBehaviorAccessors_Fail();                 // Fail
void CombatPath_Stop(CombatPath* path); // CombatPath::Stop

// The refcounted subobject embedded in Actor; slot 1 is DeleteThis.
// src: PDB 1.10.155
struct RefCountedObject
{
    virtual void destroying() {}
    virtual void DeleteThis() {}
    volatile long m_uiRefCount;
};

struct Actor
{
    char pad0[0x20];
    RefCountedObject handleRefObject;  // src: PDB 1.10.155
};

struct CombatBehaviorSideswipe
{
    char pad0[8];
    CombatPath* spPath;  // src: PDB 1.10.155
};

// src: PDB 1.10.155
struct ContactEvent
{
    char pad0[0x68];
    unsigned contactBits;
    char pad6C[0x178 - 0x6C];
    Actor* attacker;
};

struct ContactHolder
{
    char pad0[0x68];
    ContactEvent* event;
};

struct CombatState
{
    char pad0[0x148];
    unsigned stateFlag;
    char pad14C[0x158 - 0x14C];
    ContactHolder* holder;
};

// Per-thread combat state slot.  // src: PDB 1.10.155
extern __declspec(thread) CombatState* CombatBehaviorController_pCurrentThread;

// CombatBehaviorSideswipe::ProcessEvent  // src: PDB 1.10.155
// CombatBehaviorSprintAway::ProcessEvent in the 2019 PC symbols; placeholder name kept (this parameter type CombatBehaviorSideswipe* is not a stand-in)
void CombatBehaviorSprintAway_ProcessEvent(CombatBehaviorSideswipe* self, const void* /*event*/)
{
    ContactEvent* contact = CombatBehaviorController_pCurrentThread->holder->event;
    unsigned rawBits = contact->contactBits;

    ActorHandle bitsHandle;
    bitsHandle.iBits = rawBits;
    Actor* attacker = contact->attacker;

    ActorHandle* selected = (ActorHandle*)BSUntypedPointerHandle_hNull;
    if (attacker == nullptr)
        selected = &bitsHandle;
    unsigned iBits = selected->iBits;

    CombatHandlePtr attackerPtr;
    attackerPtr.savedAttacker = attacker;
    attackerPtr.spObject = nullptr;
    ActorHandle* handle = (ActorHandle*)&attackerPtr.handleBits;
    handle->iBits = iBits;

    Actor* heldActor = nullptr;
    Actor* current = attacker;

    if (iBits != 0)
    {
        BSPointerHandleManagerInterface_GetSmartPointer_2(handle, &attackerPtr);
        heldActor = attackerPtr.spObject;
        current = heldActor;
        attackerPtr.pObject = heldActor;
    }
    else
    {
        attackerPtr.pObject = current;
    }

    if (current != nullptr && self->spPath != nullptr && ShouldStopForContactEvent_f(current) != 0)
    {
        CombatPath_Stop(self->spPath);
        if (CombatBehaviorController_pCurrentThread->stateFlag != 1)
            CombatBehaviorAccessors_Fail();
    }

    if (heldActor != nullptr)
    {
        RefCountedObject* ref = &heldActor->handleRefObject;
        if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0)
            ref->DeleteThis();
    }
}
}   // namespace f4m_14084b360

// @f4 0x14084b580
// CombatBehaviorAnimate::Enter   combatbehaviorchargingmovement.cpp:2454
namespace f4m_14084b590 {
class BSHandleRefObject : public NiRefObject {
public:
  void Release() throw() {
    if (!(_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) &
          0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {
public:
  char referenceData[0xd0 - 0x30];
  NiPoint3 Location;
  void StopMoving(float) throw();
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(reinterpret_cast<long *>(&value->m_uiRefCount));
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
  static BSPointerHandle<T, BSUntypedPointerHandle<21, 5>>
  CreateHandle(T *) throw();
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->m_uiRefCount) >> 11) != index) {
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
  char controllerState[0x68];
  ActorHandle hAttacker, hTarget;
  char updateState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
};
class CombatBehaviorController {
public:
  char behaviorState[0x68];
  CombatController *pCombatController;
};
inline ActorHandle GetHandle(Actor *target) {
  if (target && !(target->m_uiRefCount & 0x3ff))
    return BSUntypedPointerHandle_hNull;
  return ActorManager::CreateHandle(target);
}
class CombatBehaviorContextChargingMovement {
public:
  char movementState[0x20];
  ActorHandle hMoveTarget;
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
  CombatBehaviorContextChargingMovement *Context() throw() {
    return reinterpret_cast<CombatBehaviorContextChargingMovement *>(
        context->data + context->Entries()[index].offset);
  }
  void Ascend() throw();
  void SetFailed(bool) throw();
  void Fail() throw() {
    SetFailed(true);
    Ascend();
  }
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;

class CombatObject : public NiRefObject {
public:
  void Release() { DecRefCount(); }
  virtual void Save();
  virtual void Load();
  virtual void PostLoad();
};
class CombatPath : public CombatObject {
public:
  virtual void Update();
  virtual void Stop();
  virtual void Begin();
};
class CombatDisableActionController : public CombatObject {
public:
  ActorHandle hActor;
  CombatDisableActionController(Actor *) throw();
  static void *operator new(size_t n) throw() {
    return MemoryManager::Instance().Allocate(n, 0, false);
  }
};
template <class T> class CombatFlagsT {
public:
  T bits;
  CombatFlagsT(const T &value) : bits(value) {}
};
class CombatPathUtilities {
public:
  static CombatPath *CreateRotatePath(Actor *, const NiPoint3 &,
                                      CombatFlagsT<__int64>) throw();
};
struct AITimer {
  float fStartTime, fTargetTime;
};
class CombatBehaviorAnimate {
  NiPointer<CombatPath> spPath;
  NiPointer<CombatDisableActionController> spDisableActionController;
  AITimer fAnimTimer;
  unsigned eAnimation, ActionData;
  bool bTurnTowardTarget;

public:
  void Enter() throw();
};
// src: PC_PDB_2019 0x14084b590
void CombatBehaviorAnimate::Enter() throw() {
  CombatController *controller = CombatBehaviorController_pCurrentThread->pController->pCombatController;
  ActorRef spattacker(
      ActorSource(controller->spCachedAttacker, controller->hAttacker));
  controller = CombatBehaviorController_pCurrentThread->pController->pCombatController;
  ActorRef sptarget(
      ActorSource(controller->spCachedTarget, controller->hTarget));
  if (spattacker.actor && sptarget.actor) {
    spDisableActionController.Set(
        new CombatDisableActionController(spattacker.actor));
    if (bTurnTowardTarget) {
      spPath.Set(CombatPathUtilities::CreateRotatePath(
          spattacker.actor, sptarget.actor->Location, 5));
      spPath.ptr->Begin();
    } else
      spattacker.actor->StopMoving(1.0f);
    CombatBehaviorContextChargingMovement *ctx = CombatBehaviorController_pCurrentThread->Context();
    ctx->hMoveTarget = GetHandle(sptarget.actor);
  } else
    CombatBehaviorController_pCurrentThread->Fail();
}
}   // namespace f4m_14084b590

// @f4 0x14084df10
// CombatBehaviorFlipDynamicObject::FailAndWaitBeforeRetry   combatbehaviorchargingmovement.cpp:2763
namespace f4m_14084df20 {
namespace BSRandom
{
    float Float(float afMin, float afMax);
}

extern float DAT_14371fef8;
extern float DAT_14371ff28;
extern float DAT_14371ff40;
extern float AITimer_fTimer;

struct CombatBehaviorContextEntry
{
    void* pType;
    uint32_t uiOffset;
};

struct CombatBehaviorContextStack
{
    char* pBase;
    void* pPad08;
    uint32_t uiFlags;
    union {
        CombatBehaviorContextEntry* pHeap;
        CombatBehaviorContextEntry Local[1];
    };
    CombatBehaviorContextEntry* GetData() { return (uiFlags & 0x80000000) ? Local : pHeap; }
};

class CombatBehaviorThread
{
public:
    void SetFailed(bool abFailed);
    void Ascend();
    void* GetContext() const { return pStack->pBase + pStack->GetData()[uiIndex].uiOffset; }

    char cPad[0x128];
    CombatBehaviorContextStack* pStack;
    uint32_t uiIndex;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatBehaviorContextChargingMovement
{
public:
    char cPad[0x30];
    float fRetryTime;
    char cPad34[0x20];
    bool bFlag;
};

class CombatBehaviorFlipDynamicObject
{
public:
    void FailAndWaitBeforeRetry(bool abQuick);
    static CombatBehaviorContextChargingMovement* GetContext()
    {
        return (CombatBehaviorContextChargingMovement*)CombatBehaviorController_pCurrentThread->GetContext();
    }

    void* pVtbl;
    void* spPath;
    void* spAimController;
    float fFlipTimer[2];
    float AllowRecheckPath;
    uint32_t hRefToFlip;
    uint32_t ePhase;
};

// src: PC_PDB_2019 0x14084df20
void CombatBehaviorFlipDynamicObject::FailAndWaitBeforeRetry(bool abQuick)
{
    ePhase = 0;
    float fDelay = abQuick ? DAT_14371fef8 : BSRandom::Float(DAT_14371ff28, DAT_14371ff40);
    GetContext()->fRetryTime = AITimer_fTimer + fDelay;
    GetContext()->bFlag = false;
    CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
    pThread->SetFailed(true);
    pThread->Ascend();
}
}   // namespace f4m_14084df20

// @f4 0x1408516a0
// CombatChargingSearchData::CombatChargingSearchData   combatbehaviorchargingmovement.cpp:1066
namespace f4m_1408516b0 {
// src: PC_PDB_2019 0x1408516b0

extern volatile long NiRefObject_ms_uiObjects;  // NiRefObject live-object count

class NiPoint3
{
public:
    NiPoint3(const NiPoint3& arPoint) : x(arPoint.x), y(arPoint.y), z(arPoint.z) {}

    float x;
    float y;
    float z;
};

extern const NiPoint3 NiPoint3_ZERO;  // the shared origin point

class NiRefObject
{
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long m_uiRefCount;  // 0x08
};

class CombatObject : public NiRefObject
{
public:
};

class CombatChargingSearchData : public CombatObject
{
public:
    CombatChargingSearchData(float afChargeDistance, float afRange, bool abConsiderDirectPath, bool abIsSideChosen, bool abSidePreference);
    virtual ~CombatChargingSearchData();

    NiPoint3 StartLocation;       // 0x10
    NiPoint3 GoalLocation;        // 0x1c
    NiPoint3 StartDirection;      // 0x28
    NiPoint3 ChosenLocation;      // 0x34
    float fStartAngle;            // 0x40
    float fGoalAngle;             // 0x44
    float fCurrentAngle;          // 0x48
    float fStartDistance;         // 0x4c
    float fChargeDistance;        // 0x50
    float fRange;                 // 0x54
    unsigned int uiDirection;     // 0x58
    bool bConsiderDirectPath;     // 0x5c
    bool bIsSideChosen;           // 0x5d
    bool bSidePreference;         // 0x5e
};

CombatChargingSearchData::CombatChargingSearchData(float afChargeDistance, float afRange, bool abConsiderDirectPath, bool abIsSideChosen, bool abSidePreference) :
    StartLocation(NiPoint3_ZERO),
    GoalLocation(NiPoint3_ZERO),
    StartDirection(NiPoint3_ZERO),
    ChosenLocation(NiPoint3_ZERO),
    fStartAngle(0.0f),
    fGoalAngle(0.0f),
    fCurrentAngle(0.0f),
    fStartDistance(0.0f),
    fChargeDistance(afChargeDistance),
    fRange(afRange),
    uiDirection(0),
    bConsiderDirectPath(abConsiderDirectPath),
    bIsSideChosen(abIsSideChosen),
    bSidePreference(abSidePreference)
{
}
}   // namespace f4m_1408516b0

// @f4 0x140851d10
// CombatPathingGoalPolicyCharge::Setup   combatbehaviorchargingmovement.cpp:1189
namespace f4m_140851d20 {
extern "C" void CombatPathingGoalPolicyFindTargetLocation_Setup(void* self);
extern "C" float CombatPath_GetNormalizedSpeed(int value);

extern "C" void CombatPathingGoalPolicyCharge_Setup(void* self)
{
    CombatPathingGoalPolicyFindTargetLocation_Setup(self);
    uint8_t* obj = *reinterpret_cast<uint8_t**>(self);
    uint8_t* sub = *reinterpret_cast<uint8_t**>(obj + 0x170);
    sub[0x83] &= 0xF3;
    uint8_t* target = *reinterpret_cast<uint8_t**>(*reinterpret_cast<uint8_t**>(self) + 0x170);
    float result = CombatPath_GetNormalizedSpeed(5);
    *reinterpret_cast<float*>(target + 0x90) = result;
}
}   // namespace f4m_140851d20

// @f4 0x140851e00
// CombatPathingSearchPolicyCharge::GetNodeKey   combatbehaviorchargingmovement.cpp:1253
namespace f4m_140851e10 {
struct Flags
{
    uint8_t unknown000[0x48];
    uint32_t unknown048;
};

struct Holder
{
    uint8_t unknown000[0x118];
    Flags* unknown118;
};

struct Settings
{
    uint8_t unknown000[0x58];
    uint32_t unknown058;
};

struct Object
{
    Holder* unknown000;
    uint8_t unknown008[0x18];
    Settings* unknown020;
};

struct Params
{
    uint8_t unknown000[0x10];
    float unknown010;
    float unknown014;
};

uint32_t CombatPathingSearchPolicyCharge_GetNodeKey(Object* object, const Params* params)
{
    uint32_t flags;
    Holder* holder = object->unknown000;
    Flags* flagsPtr = holder->unknown118;
    if (flagsPtr != nullptr)
    {
        flags = flagsPtr->unknown048 & 0xf;
    }
    else
    {
        flags = object->unknown020->unknown058;
    }
    int32_t lowValue = static_cast<int32_t>(params->unknown014);
    int32_t highValue = static_cast<int32_t>(params->unknown010);
    return (static_cast<uint32_t>((lowValue & 0x3fff) << 4)
          | static_cast<uint32_t>((highValue << 18) & 0xfffc0000))
          | flags;
}
}   // namespace f4m_140851e10

// @f4 0x140852f90
// CombatPathingSearchPolicyCharge::CalculateCost   combatbehaviorchargingmovement.cpp:1533
namespace f4m_140852fa0 {
// src: PC_PDB_2019 0x140852fa0 (Game/AI/Combat/CombatBehaviorChargingMovement.cpp)
// CombatPathingSearchPolicyCharge::CalculateCost: the standard cost, scaled up by the searcher's charge level and by
// how often the destination cell was already used (NodeMap, keyed by level and the quantized position).

extern const float DAT_142c48d60;   // 1.0f
extern const float DAT_14371f9a0;   // cost scale per charge level
extern const float DAT_14371f9b8;   // cost scale per node use
extern const float DAT_14371f9d0;   // node cell size

// src: PC_PDB_2019 (BSCRC32)
namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (BSFastNavmeshTriLocation)
class BSFastNavmeshTriLocation
{
public:
    void* pNavmesh;             // 00 (BSFastNavmeshTriHandle)
    unsigned int uiTriangle;    // 08
    unsigned int uiEdgeFlags;   // 0c (reasoned)
    NiPoint3 Location;          // 10
};

// src: PC_PDB_2019 (CombatNavmeshSearchNode)
class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation
{
public:
    float fDistance;             // 20
    unsigned short usUserData;   // 24
    unsigned char ucGoalIndex;   // 26
    char Flags;                  // 27
};

struct BSFastNavmeshEdgeHandle;

// src: PC_PDB_2019 (BSTTuple<T1, T2>)
template <class T1, class T2>
class BSTTuple
{
public:
    BSTTuple& operator=(const BSTTuple& arRHS)
    {
        if (&arRHS != this)
        {
            first = arRHS.first;
            second = arRHS.second;
        }
        return *this;
    }

    T1 first;
    T2 second;
};

// src: PC_PDB_2019 (BSTHashMap<K, V, BSTDefaultScatterTable>)
template <class K, class V>
class BSTHashMap
{
public:
    struct Entry
    {
        K key;          // 00
        V value;        // 04
        Entry* pNext;   // 08
    };

    bool GetAt(const K& akKey, V& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, akKey, 0);
        Entry* pFound = 0;
        if (pEntries)
        {
            Entry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key == akKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        bool bFound = pFound != 0;
        if (bFound)
            arValue = pFound->value;
        return bFound;
    }

    unsigned int uiPad00;      // 00
    unsigned int uiSize;       // 04
    unsigned int uiFree;       // 08
    unsigned int uiCapacity;   // 0c
    Entry* pEndOfLoop;         // 10
    Entry* pSentinel;          // 18
    void* pAllocator;          // 20
    Entry* pEntries;           // 28
};

// src: PC_PDB_2019 (CombatPathingSearchPolicyStandard)
class CombatPathingSearchPolicyStandard
{
public:
    float CalculateCost(const CombatNavmeshSearchNode& arStartLocation, const CombatNavmeshSearchNode& arEndLocation,
        const BSFastNavmeshEdgeHandle& arConnection, float afDistance) const;

    // Reasoned: the searching actor's charge level, low 4 bits at +0x48 of the object at +0x118 of the search owner.
    unsigned int GetChargeLevel() const
    {
        return *(const unsigned int*)(*(const char* const*)(pOwner + 0x118) + 0x48) & 0xF;
    }

    const char* pOwner;   // 00
    void* pGoal;          // 08
    void* pPath;          // 10
};

class CombatTargetLocationSearch;
class CombatChargingSearchData;

// src: PC_PDB_2019 (CombatPathingSearchPolicyCharge)
class CombatPathingSearchPolicyCharge : public CombatPathingSearchPolicyStandard
{
public:
    float CalculateCost(const CombatNavmeshSearchNode& arStartLocation, const CombatNavmeshSearchNode& arEndLocation,
        const BSFastNavmeshEdgeHandle& arConnection, float afDistance);

    CombatTargetLocationSearch* spTargetLocationSearch;                 // 18
    CombatChargingSearchData* spSearchData;                             // 20
    BSTHashMap<unsigned int, BSTTuple<unsigned char, bool> > NodeMap;   // 28
};

// src: PC_PDB_2019 0x140852fa0
float CombatPathingSearchPolicyCharge::CalculateCost(const CombatNavmeshSearchNode& arStartLocation,
    const CombatNavmeshSearchNode& arEndLocation, const BSFastNavmeshEdgeHandle& arConnection, float afDistance)
{
    float fCost = CombatPathingSearchPolicyStandard::CalculateCost(arStartLocation, arEndLocation, arConnection,
        afDistance);

    unsigned int uiLevel = GetChargeLevel();
    if (uiLevel / 2)
        fCost *= (float)((uiLevel / 2 + 1) / 2) * DAT_14371f9a0;

    float fScale = DAT_142c48d60 / DAT_14371f9d0;
    int iX = (int)(fScale * arEndLocation.Location.x);
    int iY = (int)(fScale * arEndLocation.Location.y);
    unsigned int uiKey = ((iX & 0x3FFF) << 18) | ((iY & 0x3FFF) << 4) | (uiLevel & 0xF);

    BSTTuple<unsigned char, bool> kNode;
    if (NodeMap.GetAt(uiKey, kNode) && kNode.first)
        fCost *= (float)((kNode.first + 1) / 2) * DAT_14371f9b8;
    return fCost;
}
}   // namespace f4m_140852fa0

// @f4 0x1408530e0
// CombatPathingSearchPolicyCharge::Setup   combatbehaviorchargingmovement.cpp:1554
namespace f4m_1408530f0 {
extern SettingT<GameSettingCollection> iCombatChargingDirectionOffsetCount;
extern const float DEG_360_f;
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

extern void CombatPathingSearchPolicyStandard_Setup(void* self, void* search);
extern void BSPathingLocation_GetFastNavMeshTriLocation(void* location, void* out);
extern void* CombatNavmeshSearch_GetGoalPolicy(void* search);
extern void CombatChargingSearchData_Setup(void* self, void* start, void* goal);
extern float NiPoint3_GetZAngleFromVector(void* vec);


struct BSFastNavmeshTriLocation
{
    char unk00[0x10];
    NiPoint3 Location;
};

struct CombatPathBuilder
{
    char unk00[0x18];
    BSPathingLocation StartLocation;
};

struct CombatPathingRequest
{
    char unk00[0x3b];
    uint8_t uiClientData;
    char unk01[4];
    float Tangent;
    char unk02[0x100];
    uint32_t Flags;

    bool IsCharging() const { return ((Flags >> 1) & 1) != 0; }
};

struct CombatNavmeshSearch
{
    virtual void unk0() = 0;
    virtual void unk1() = 0;
    virtual void unk2() = 0;
    virtual void AddStartNode(BSFastNavmeshTriLocation* node, float weight) = 0;
    char unk00[0x160];
    CombatPathBuilder* pBuilder;
    CombatPathingRequest* pRequest;
};

struct CombatPathingGoalPolicyCharge
{
    char unk00[0x18];
    NiPoint3 GoalLocation;
};

struct CombatChargingSearchData
{
    char unk00[0x34];
    NiPoint3 ChosenLocation;
    float fStartAngle;
    char unk01[4];
    float fCurrentAngle;
    char unk02[0xc];
    uint32_t uiDirection;
};

struct CombatPathingSearchPolicyStandard
{
    CombatNavmeshSearch* pSearch;
};

struct CombatPathingSearchPolicyCharge : CombatPathingSearchPolicyStandard
{
    char unk00[0x18];
    CombatChargingSearchData* spSearchData;

    void Setup(CombatNavmeshSearch* apSearch);
};

inline float NormalizeAngle(float afAngle)
{
    float fValue = fmodf(afAngle, DEG_360_f);
    return fValue >= 0.0f ? fValue : fValue + DEG_360_f;
}

inline float MaxAngle(float a, float b)
{
    return a > b ? a : b;
}

// CombatPathingSearchPolicyCharge::Setup  // src: PC_PDB_2019 0x1408530f0
void CombatPathingSearchPolicyCharge::Setup(CombatNavmeshSearch* apSearch)
{
    CombatPathingSearchPolicyStandard_Setup(this, apSearch);

    BSFastNavmeshTriLocation startNode;
    BSPathingLocation_GetFastNavMeshTriLocation(&this->pSearch->pBuilder->StartLocation, &startNode);

    CombatPathingGoalPolicyCharge* goal =
        (CombatPathingGoalPolicyCharge*)CombatNavmeshSearch_GetGoalPolicy(this->pSearch);
    NiPoint3* goalLocation = &goal->GoalLocation;

    if (!this->pSearch->pRequest->IsCharging())
    {
        CombatChargingSearchData_Setup(this->spSearchData, &startNode.Location, goalLocation);

        CombatPathingRequest* pPtr = this->pSearch->pRequest;
        pPtr->uiClientData &= 0xfc;
        pPtr->Tangent = 3.402823466e38f;
        uint32_t i = 0;
        if (iCombatChargingDirectionOffsetCount.uValue.u + 1 != 0)
        {
            uint32_t j = i + 1;
            do
            {
                this->spSearchData->uiDirection = 2 * i;
                this->pSearch->AddStartNode(&startNode, 0.0f);
                this->spSearchData->uiDirection = j;
                this->pSearch->AddStartNode(&startNode, 0.0f);
                ++i;
                j += 2;
            } while (i < iCombatChargingDirectionOffsetCount.uValue.u + 1);
        }
    }
    else
    {
        uint32_t dir = this->spSearchData->uiDirection & 1;
        uint32_t i = 0;
        if (iCombatChargingDirectionOffsetCount.uValue.u + 1 != 0)
        {
            uint32_t d = dir;
            do
            {
                this->spSearchData->uiDirection = d;
                this->pSearch->AddStartNode(&startNode, 0.0f);
                ++i;
                d += 2;
            } while (i < iCombatChargingDirectionOffsetCount.uValue.u + 1);
        }

        NiPoint3 vec;
        vec.x = startNode.Location.x - goalLocation->x;
        vec.y = startNode.Location.y - goalLocation->y;
        vec.z = startNode.Location.z - goalLocation->z;
        float delta;
        if (dir != 0)
        {
            float startAngle = this->spSearchData->fStartAngle;
            delta = startAngle - NiPoint3_GetZAngleFromVector(&vec);
        }
        else
        {
            float startAngle = this->spSearchData->fStartAngle;
            float angle = NiPoint3_GetZAngleFromVector(&vec);
            delta = angle - startAngle;
        }
        CombatChargingSearchData* pData = this->spSearchData;
        float fCurrent = pData->fCurrentAngle;
        pData->fCurrentAngle = MaxAngle(NormalizeAngle(delta), fCurrent);
    }

    CombatChargingSearchData* pSearchData = this->spSearchData;
    pSearchData->ChosenLocation.x = NiPoint3_ZERO;
    pSearchData->ChosenLocation.y = DAT_145c08da4;
    pSearchData->ChosenLocation.z = DAT_145c08da8;
}
}   // namespace f4m_1408530f0

// @f4 0x140853400
// CombatPathingSearchPolicyCharge::operator=   combatbehaviorchargingmovement.cpp:1600
namespace f4m_140853410 {
// src: PC_PDB_2019 0x140853410 (declaration types; members are read and written at byte offsets)

void BSTHashMapBase_CopyTo(uint8_t*, uint8_t*);

void CombatPathingSearchPolicyCharge_op_assign(uint8_t* self, uint8_t* a1)
{
    uint64_t v0;
    uint64_t v1;
    uint64_t t0;
    uint64_t t1;
    int32_t r2;
    uint64_t t3;
    uint64_t t4;
    int32_t r5;
    *(uint64_t*)(self) = *(uint64_t*)(a1);
    *(uint64_t*)(self + 0x8) = *(uint64_t*)(a1 + 0x8);
    *(uint64_t*)(self + 0x10) = *(uint64_t*)(a1 + 0x10);
    t0 = *(uint64_t*)(self + 0x18);
    t1 = *(uint64_t*)(a1 + 0x18);
    if ((t0 != t1)) {
        if ((t1 != (uint64_t)0)) {
            _InterlockedIncrement((long*)((uint8_t*)(uint8_t*)t1 + 0x8));
            v0 = t1;
        } else {
            v0 = (uint64_t)0;
        }
        *(uint64_t*)(self + 0x18) = v0;
        if ((t0 != (uint64_t)0)) {
            r2 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t0 + 0x8));
            if ((r2 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t0) + 0x8))();
            }
        }
    }
    t3 = *(uint64_t*)(self + 0x20);
    t4 = *(uint64_t*)(a1 + 0x20);
    if ((t3 != t4)) {
        if ((t4 != (uint64_t)0)) {
            _InterlockedIncrement((long*)((uint8_t*)(uint8_t*)t4 + 0x8));
            v1 = t4;
        } else {
            v1 = (uint64_t)0;
        }
        *(uint64_t*)(self + 0x20) = v1;
        if ((t3 != (uint64_t)0)) {
            r5 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t3 + 0x8));
            if ((r5 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t3) + 0x8))();
            }
        }
    }
    BSTHashMapBase_CopyTo((a1 + 0x28), (self + 0x28));
}
}   // namespace f4m_140853410

// @f4 0x140853500
// `anonymous namespace'::ShouldStopForContactEvent   combatbehaviorchargingmovement.cpp:1277
namespace f4m_140853510 {
// Movement speed metrics queried from an actor's movement interface.
struct MovementSpeedData
{
    uint8_t cReservedHeader[0x1C];  // 0x00
    float fCurrentSpeed;            // 0x1C
    uint8_t cReservedGap[0x04];     // 0x20
    float fMaxSpeed;                // 0x24
};

// Base movement interface queried from MovementControllerNPC.
class IMovementInterface
{
public:
    virtual ~IMovementInterface();
    virtual const MovementSpeedData* GetSpeedData() const = 0;  // +0x08
};

// NPC movement controller holding an intrusive reference count and movement interfaces.
class MovementControllerNPC
{
public:
    virtual ~MovementControllerNPC() = 0;
    virtual void OnControllerAttach() = 0;
    virtual void OnControllerDetach() = 0;
    virtual IMovementInterface* QueryMovementInterface(const void* apInterfaceID) = 0;  // +0x18

    void IncRef() { _InterlockedIncrement(&iRefCount); }
    long DecRef() { return _InterlockedDecrement(&iRefCount); }

    volatile long iRefCount;        // 0x08
};

// Intrusive smart-pointer handle returned by Actor::QMovementControllerNPC.
template <class T>
struct BSTSmartPointerIntrusiveRefCount;

template <class T, template <class> class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pObject;
};

class Actor
{
public:
    const BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount>& QMovementControllerNPC() const;

    uint8_t cActorBaseData[0x130];  // 0x000
    uint32_t uiActorStateFlags;     // 0x130 (bits 14-16: knock state)
};

class CombatUtilities
{
public:
    static bool IsTargetIncapacitated(Actor* apTarget);
};

// Singleton holding the player actor pointer at +0x90.
struct PlayerCharacterHolder
{
    uint8_t cHolderData[0x90];      // 0x00
    Actor* pPlayer;                 // 0x90
};

extern PlayerCharacterHolder* DAT_1458e2a30;
extern const void* IMovementQueryStaticAvoider_TypeString;
extern float DAT_14371fe50;
extern float DAT_14371fe68;

// src: PC_PDB_2019 0x140853510
// Returns true when an actor should stop for a contact event: standing or recovering from knock,
// not incapacitated, not the player, and moving above the minimum speed but below the run threshold.
bool ShouldStopForContactEvent(Actor& arActor)
{
    bool bStop = false;
    const uint32_t uiKnockState = (arActor.uiActorStateFlags >> 14) & 7;
    if ((uiKnockState == 0 || uiKnockState == 5)
        && !CombatUtilities::IsTargetIncapacitated(&arActor)
        && &arActor != DAT_1458e2a30->pPlayer)
    {
        const BSTSmartPointer<MovementControllerNPC>& rControllerRef = arActor.QMovementControllerNPC();
        MovementControllerNPC* pController = rControllerRef.pObject;
        if (rControllerRef.pObject)
            rControllerRef.pObject->IncRef();
        if (pController)
        {
            IMovementInterface* pMovement = pController->QueryMovementInterface(&IMovementQueryStaticAvoider_TypeString);
            if (pMovement)
            {
                const MovementSpeedData* pSpeedData = pMovement->GetSpeedData();
                float fSpeed = pSpeedData->fCurrentSpeed;
                float fSpeedFactor = DAT_14371fe68;
                bStop = (fSpeed >= DAT_14371fe50) && !(fSpeedFactor * fSpeed >= pSpeedData->fMaxSpeed);
            }
            if (pController->DecRef() == 0)
                delete pController;
        }
    }
    return bStop;
}
}   // namespace f4m_140853510

// @f4 0x140853960
// <lambda_b74d170b71b2291ae9c514fa326c994e>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140853970 {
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

extern RegistryHost* DAT_1438ccfd8;  // the host singleton

void BSResource_Streamer_RescheduleEntry_2(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_b74d170b_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140853970

// @f4 0x140853a70
// <lambda_11096d47ce7dd0ada614d33f23e3fa03>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140853a80 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_11096d47_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140853a80

// @f4 0x140853a90
// <lambda_11096d47ce7dd0ada614d33f23e3fa03>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140853aa0 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_11096d47(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140853aa0

// @f4 0x140853be0
// <lambda_7ce62c09991d1b132044f2d528b5ff89>::operator()   combatsharedpath.inl:260
namespace f4m_140853bf0 {
struct Object_140853bf0 {
    virtual void unk00();
    virtual void unk08();

    void Release()
    {
        if ((_InterlockedDecrement(&packedRefCount) & 0x3ff) == 0)
            unk08();
    }

    long packedRefCount;
};

struct Reference_140853bf0 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    Object_140853bf0 handleRef;
};

struct PathSource_140853bf0 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    const void* points;
    uint64_t unk98;
    uint32_t pointCount;
};

struct Params_140853bf0 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38;
    PathSource_140853bf0* source;
    uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    float radius;
};

struct Filter_140853bf0 {
    Params_140853bf0* params;
};

struct __declspec(align(16)) ReferenceHolder_140853bf0 {
    Reference_140853bf0* pointer;
};

void BSPointerHandleManagerInterface_GetSmartPointer_3(const uint32_t* handle, Reference_140853bf0** reference);
float CombatUtilities_CalculateDistanceSquared(Reference_140853bf0* reference, const void* points);

static inline const void* PointsOrNull_140853bf0(const PathSource_140853bf0* source)
{
    return source->pointCount == 0 ? 0 : source->points;
}

static inline bool IsBeyondRadius_140853bf0(const Filter_140853bf0* self, Reference_140853bf0* reference)
{
    float distance = CombatUtilities_CalculateDistanceSquared(reference, PointsOrNull_140853bf0(self->params->source));
    float radius = self->params->radius;
    return distance > radius * radius;
}

// src: PC_PDB_2019 0x140853bf0
int lambda_7ce62c09_op_call(Filter_140853bf0* self, const uint32_t* ahPartner, uint8_t* arbRemove)
{
    uint32_t isOutside = 0;
    uint32_t target = *ahPartner;
    ReferenceHolder_140853bf0 sppartner;
    sppartner.pointer = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_3(&target, &sppartner.pointer);

    Reference_140853bf0* reference = sppartner.pointer;
    if (!reference || IsBeyondRadius_140853bf0(self, reference))
        isOutside = 1;
    *arbRemove = (uint8_t)isOutside;

    if (reference)
        reference->handleRef.Release();
    return 1;
}
}   // namespace f4m_140853bf0

// @f4 0x140853cb0
// <lambda_700a7aa91abcf8e7cb8ba05564220b78>::operator()   combatsharedpath.inl:260
namespace f4m_140853cc0 {
struct Reference_140853bf0;

struct Object_140853cc0 {
    virtual void unk00();
    virtual void unk08();

    void Release()
    {
        if ((_InterlockedDecrement(&packedRefCount) & 0x3ff) == 0)
            unk08();
    }

    long packedRefCount;
};

struct Reference_140853cc0 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    Object_140853cc0 handleRef;
};

struct PathSource_140853cc0 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    const void* points;
    uint64_t unk98;
    uint32_t pointCount;
};

struct Params_140853cc0 {
    uint64_t field00; uint64_t field08; uint64_t field10; uint64_t field18; uint64_t field20; uint64_t field28; uint64_t field30; uint64_t field38; uint64_t field40; uint64_t field48; uint64_t field50; uint64_t field58; uint64_t field60; uint64_t field68; uint64_t field70;
    PathSource_140853cc0* source;
    uint64_t field80; uint64_t field88; uint64_t field90; uint64_t field98; uint64_t fieldA0; uint64_t fieldA8; uint64_t fieldB0; uint64_t fieldB8; uint64_t fieldC0;
    float radius;
};

struct Filter_140853cc0 {
    Params_140853cc0* params;
};

struct __declspec(align(16)) ReferenceHolder_140853cc0 {
    Reference_140853cc0* pointer;
};
void BSPointerHandleManagerInterface_GetSmartPointer_3(const uint32_t*,Reference_140853bf0**);
float CombatUtilities_CalculateDistanceSquared(Reference_140853bf0*,const void*);

static inline const void* PointsOrNull_140853cc0(const PathSource_140853cc0* source)
{
    return source->pointCount == 0 ? 0 : source->points;
}

static inline bool IsBeyondRadius_140853cc0(const Filter_140853cc0* self, Reference_140853cc0* reference)
{
    float distance = CombatUtilities_CalculateDistanceSquared((Reference_140853bf0*)reference, PointsOrNull_140853cc0(self->params->source));
    float radius = self->params->radius;
    return distance > radius * radius;
}

// src: PC_PDB_2019 0x140853cc0
int lambda_700a7aa9_op_call(Filter_140853cc0* self, const uint32_t* ahPartner, uint8_t* arbRemove)
{
    uint32_t isOutside = 0;
    uint32_t target = *ahPartner;
    ReferenceHolder_140853cc0 sppartner;
    sppartner.pointer = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_3(&target, (Reference_140853bf0**)&sppartner.pointer);

    Reference_140853cc0* reference = sppartner.pointer;
    if (!reference || IsBeyondRadius_140853cc0(self, reference))
        isOutside = 1;
    *arbRemove = (uint8_t)isOutside;

    if (reference)
        reference->handleRef.Release();
    return 1;
}
}   // namespace f4m_140853cc0

// @f4 0x140854680
// BSTArray<CombatProblematicTargets::Target,BSTArrayHeapAllocator>::Add<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > >   bstarray.inl:629
namespace f4m_140854690 {
// src: PC_PDB_2019 0x140854690

class TESObjectREFR;

// A handle's packed index/age bits.  src: PC_PDB_2019 (name)
template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : uiHandle(arOther.uiHandle) {}
    uint32_t uiHandle;
};

// A typed handle to a game object.  src: PC_PDB_2019 (BSPointerHandle<T, Handle> : Handle)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}
};

extern float DAT_14371ffd0;   // the problematic-target timeout (5.0)

// The combat group's list of targets it cannot reach.  src: PC_PDB_2019 (CombatProblematicTargets)
class CombatProblematicTargets {
public:
    // One problematic target and the time it stays flagged (8 bytes).  src: PC_PDB_2019 (CombatProblematicTargets::Target)
    class Target {
    public:
        Target(BSPointerHandle<TESObjectREFR> ahTarget) : hTarget(ahTarget), fTimer(DAT_14371ffd0) {}
        BSPointerHandle<TESObjectREFR> hTarget;
        float fTimer;
    };
};

// The engine's dynamic array.  src: PC_PDB_2019 (layout)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* QData() { return static_cast<T*>(this->data); }

    template <class P0>
    unsigned int Add(P0 aP0);

private:
    template <class P0>
    void ConstructItems(unsigned int uiStart, unsigned int uiCount, P0 aP0) {
        T* pItem = QData() + uiStart;
        for (unsigned int i = 0; i < uiCount; ++i, ++pItem) {
            new (pItem) T(aP0);
        }
    }
};

// Appends a target built in place from aP0; returns its index, or -1.  src: PC_PDB_2019 0x140854690
template <>
template <>
unsigned int BSTArray<CombatProblematicTargets::Target, BSTArrayHeapAllocator>::Add<BSPointerHandle<TESObjectREFR> >(BSPointerHandle<TESObjectREFR> aP0)
{
    unsigned int uiCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    unsigned int uiIndex = AddUninitialized(functor, uiCapacity, sizeof(CombatProblematicTargets::Target));
    if (uiIndex != (unsigned int)-1) {
        ConstructItems<BSPointerHandle<TESObjectREFR> >(uiIndex, 1, aP0);
    }
    return uiIndex;
}
}   // namespace f4m_140854690

// @f4 0x140855320
// CombatBehaviorStack::Allocate<CombatBehaviorDynamicSelector<ConditionalChildSelector> >   combatbehaviorstack.inl:74
namespace f4m_140855330 {
class CombatBehaviorThread;

class CombatBehaviorNode
{
public:
    char node;
};

class ConditionalChildSelector
{
public:
    char sel;
};

extern float AITimer_fTimer;    // current AI timer time

class AITimer
{
public:
    AITimer() throw() : fLastUpdate(-3.402823466e+38f), fInterval(-3.402823466e+38f) {}
    float fLastUpdate;      // 0x00
    float fInterval;        // 0x04
};

template <class Selector>
class CombatBehaviorDynamicSelector : public CombatBehaviorNode, public Selector
{
public:
    CombatBehaviorDynamicSelector() throw()
        : pChildThread(0), uiCurrentChild(0xffffffff), fInterval(1.0f)
    {
        float fNow = AITimer_fTimer;
        UpdateTimer.fInterval = 1.0f;
        UpdateTimer.fLastUpdate = fNow;
    }

    CombatBehaviorThread* pChildThread;     // 0x08
    unsigned int uiCurrentChild;            // 0x10
    float fInterval;                        // 0x14
    AITimer UpdateTimer;                    // 0x18
};

class CombatBehaviorStack
{
public:
    class ObjectPtr
    {
    public:
        ObjectPtr(const CombatBehaviorStack* s, uint32_t p) throw() : pStack(s), uiPosition(p) {}
        const CombatBehaviorStack* pStack;
        uint32_t uiPosition;
    };

    void CheckBuffer(uint32_t size);
    template <class T> ObjectPtr Allocate();

    unsigned char* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;
};

// src: PC_PDB_2019 0x140855330
template <class T>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate()
{
    uint32_t newSize = uiSize + sizeof(T);
    CheckBuffer(newSize);
    uint32_t position = uiSize;
    ObjectPtr result(this, position);
    uiSize = newSize;
    new (pBuffer + position) T();
    return result;
}

template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorDynamicSelector<ConditionalChildSelector> >();
}   // namespace f4m_140855330

// @f4 0x1408553a0
// CombatBehaviorStack::Allocate<CombatBehaviorDynamicSelector<ConditionalChildSelector>,float>   combatbehaviorstack.inl:86
namespace f4m_1408553b0 {
extern float AITimer_fTimer;

struct TimedValue {
    TimedValue() : time(-FLT_MAX), value(-FLT_MAX) {}
    void Set(float newTime, float newValue) {
        value = newValue;
        time = newTime;
    }

    float time;
    float value;
};

struct TimedEntry {
    TimedEntry(float initialValue) : unk08(0), id(0xffffffff), initial(initialValue) {
        last.Set(AITimer_fTimer, initialValue);
    }

    uint64_t unk00;
    uint64_t unk08;
    uint32_t id;
    float initial;
    TimedValue last;
};

struct EntryPool;

struct PoolHandle {
    EntryPool* pool;
    uint32_t offset;
};

struct EntryPool {
    PoolHandle CombatBehaviorStack_Allocate_2(const float& value);

    uint8_t* data;
    uint32_t capacity;
    uint32_t used;
};

void CombatBehaviorStack_CheckBuffer(EntryPool* pool, uint32_t size);

// Allocates a timed entry in the pool and returns its handle.
PoolHandle EntryPool::CombatBehaviorStack_Allocate_2(const float& value) {
    uint32_t newUsed = used + sizeof(TimedEntry);
    CombatBehaviorStack_CheckBuffer(this, newUsed);
    PoolHandle handle;
    uint32_t offset = used;
    handle.pool = this;
    handle.offset = offset;
    used = newUsed;
    new (data + offset) TimedEntry(value);
    return handle;
}
}   // namespace f4m_1408553b0

// @f4 0x140855720
// CombatBehaviorStack::Allocate<CombatBehaviorChargePast,bool>   combatbehaviorstack.inl:86
namespace f4m_140855730 {
struct NodeName;
void CombatBehaviorEventSink_ctor_2(NodeName* name);
struct NodeName {
    __forceinline NodeName() { CombatBehaviorEventSink_ctor_2(this); }
    uint8_t unk00;
};

struct ByteBuffer;

struct NodePair {
    __forceinline NodePair() : first(0), second(0) {}
    uint64_t first;
    uint64_t second;
};

struct BufferHandle {
    ByteBuffer* buffer;
    uint32_t offset;
};

struct TreeNode {
    __forceinline TreeNode(uint8_t kind) {
        this->kind = kind;
        valid = true;
    }

    uint8_t unk00;
    NodeName name;
    uint8_t unk02[0x1e];
    NodePair pair;
    uint8_t unk30;
    uint8_t kind;
    bool valid;
    uint8_t unk33;
    uint32_t unk34;
    uint64_t unk38;
};

inline void* operator new(size_t, void* where) { return where; }

struct ByteBuffer {
    void CombatBehaviorStack_CheckBuffer(uint32_t size);
    BufferHandle CombatBehaviorStack_Allocate_6(const uint8_t& kind);

    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

// Appends a node and returns its handle.
BufferHandle ByteBuffer::CombatBehaviorStack_Allocate_6(const uint8_t& kind) {
    uint32_t newSize = size + sizeof(TreeNode);
    CombatBehaviorStack_CheckBuffer(newSize);
    BufferHandle handle;
    handle.buffer = this;
    uint32_t offset = size;
    handle.offset = offset;
    size = newSize;
    void* where = data + offset;
    if (where) {
        new (where) TreeNode(kind);
    }
    return handle;
}
}   // namespace f4m_140855730

// @f4 0x1408562f0
// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_700a7aa91abcf8e7cb8ba05564220b78> >   bstarray.h:614
namespace f4m_140856300 {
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

extern bool BSPointerHandleManagerInterface_GetSmartPointer_3(unsigned &handle, Actor *&reference);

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
    BSPointerHandleManagerInterface_GetSmartPointer_3(handle, retained);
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
void BSTArray_ConditionalRemove(HandleList &list, const ProximityVisitor<0x78> &visit,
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
}   // namespace f4m_140856300

// @f4 0x140856500
// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_7ce62c09991d1b132044f2d528b5ff89> >   bstarray.h:614
namespace f4m_140856510 {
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

extern bool BSPointerHandleManagerInterface_GetSmartPointer_3(const unsigned &handle, Actor *&reference);

template <unsigned A, unsigned B> struct BSUntypedPointerHandle {
  unsigned handle;
};
template <class T, class H> struct BSPointerHandle : H {};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
template <class T, class Allocator> class BSTArray;
typedef BSTArray<ActorHandle, BSTArrayHeapAllocator> HandleList;

struct HandleIterator {
  ActorHandle *entry;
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

template <>
class BSTArray<ActorHandle, BSTArrayHeapAllocator>
    : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  ActorHandle *entries() const { return static_cast<ActorHandle *>(data); }
  template <class F>
  void ConditionalRemove(const F &aFunctor, bool abRemoveFast);
};

inline HandleIterator::HandleIterator(HandleList &list, unsigned index) {
  entry = !list.size ? 0 : list.entries() + index;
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
  char request[0x40];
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
    BSPointerHandleManagerInterface_GetSmartPointer_3(handle, retained);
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
  VisitAction operator()(const ActorHandle &entry, bool &remove) const {
    ResolvedActor owner(entry.handle);
    Actor *actor = owner.get();
    remove = !actor || outside(actor);
    if (actor)
      actor->handleRef.release();
    return Continue;
  }
};
// src: PC_PDB_2019 0x140856510
template <>
void HandleList::ConditionalRemove<ProximityVisitor>(
    const ProximityVisitor &visit, bool unordered) {
  HandleList &list = *this;
  VisitAction action = Continue;
  HandleIterator it(list, 0u);
  while (it != HandleIterator(list, list.size) && action == Continue) {
    bool remove;
    action = visit(*it.entry, remove);
    if (remove) {
      if (unordered) {
        unsigned index = static_cast<unsigned>(it.entry - list.entries());
        unsigned remaining = list.size - index - 1;
        unsigned moved = remaining < 1u ? remaining : 1u;
        unsigned source = list.size - moved;
        list.MoveItems(list.entries(), index, source, moved,
                             sizeof(ActorHandle));
        --list.size;
        it = HandleIterator(list, index);
      } else {
        unsigned index = static_cast<unsigned>(it.entry - list.entries());
        if (list.size == 1) {
          if (list.entries())
            list.size = 0;
        } else {
          unsigned remaining = list.size - index - 1;
          list.MoveItems(list.entries(), index, index + 1, remaining,
                               sizeof(ActorHandle));
          --list.size;
        }
        it = HandleIterator(list, index);
      }
    } else {
      ++it.entry;
    }
  }
}
}   // namespace f4m_140856510

// @f4 0x140856cc0
// BSTArray<CombatProblematicTargets::Target,BSTArrayHeapAllocator>::ConstructItems<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > >   bstarray.inl:1352
namespace f4m_140856cd0 {
class TESObjectREFR;
template<unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned handle;
};

template<class T, class Handle>
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

extern float DAT_14371ffd0;

class CombatProblematicTargets {
public:
    class Target {
        ObjectRefHandle target;
        float time;
    public:
        Target(const ObjectRefHandle& handle) : target(handle), time(DAT_14371ffd0) {}
    };
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<> template<>
// src: PC_PDB_2019 0x140856cd0
void BSTArray<CombatProblematicTargets::Target, BSTArrayHeapAllocator>::ConstructItems<ObjectRefHandle>(
    unsigned aiStartIndex, unsigned aiCount, ObjectRefHandle aP0)
{
    CombatProblematicTargets::Target* next = static_cast<CombatProblematicTargets::Target*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) CombatProblematicTargets::Target(aP0);
}
}   // namespace f4m_140856cd0

// @f4 0x140857020
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BSTTuple<unsigned char,bool>,BSTDefaultScatterTable<unsigned int,BSTTuple<unsigned char,bool> > > >::CopyTo<BSTHashMapTraits<unsigned int,BSTTuple<unsigned   bsthashmap.inl:35
namespace f4m_140857030 {
// The 16-byte element walked by the clear loop.
struct Entry {
    uint32_t field00;
    uint32_t field04;
    void*    field08;
};

// The array that the loop clears: size at +4, two range fields after it and
// the element block at +0x20.
struct Inner {
    uint32_t unk00;
    uint32_t count;      // +0x04
    uint32_t count10;    // +0x08
    uint32_t count14;    // +0x0c
    uint8_t  unk18[0x10];
    Entry*   data;       // +0x20
};

struct Container {
    uint8_t vtablePad[8];
    Inner   inner;       // +0x08
};

extern void BSTScatterTableKernel_NoOpFunctor(void* object, void* field);
extern void BSTScatterTableBase_ForEachImpl(Inner* inner, Container** source);

void BSTHashMapBase_CopyTo(Container* self, Container* source)
{
    if (self == source)
        return;

    Entry* entry = source->inner.data;
    if (entry != 0) {
        uint32_t count = source->inner.count;
        while (count != 0) {
            --count;
            if (entry->field08 != 0) {
                BSTScatterTableKernel_NoOpFunctor(entry, &entry->field04);
                entry->field08 = 0;
            }
            ++entry;
        }
    } else {
        source->inner.count = 0;
    }

    uint32_t count = source->inner.count;
    source->inner.count10 = count;
    source->inner.count14 = count;
    Container* temp = source;
    BSTScatterTableBase_ForEachImpl(&self->inner, &temp);
}
}   // namespace f4m_140857030

// @f4 0x1408572c0
// CombatPathUtilities::CreateCombatPath<CombatPathRequestGeneric<CombatPathingGoalPolicyCharge,CombatPathingSearchPolicyCharge>,CombatPathDestinationActor>   combatpathutilities.inl:69
namespace f4m_1408572d0 {
// Factory: picks one of four object kinds from a type test and two flag bits,
// allocates it on the default heap, constructs it and runs its setup virtual.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Made_FUN_1408572d0;

struct Flags_FUN_1408572d0
{
	uint64_t bits;
};

struct MadeVtbl_FUN_1408572d0
{
	void* slots[21];
	void (*Setup)(Made_FUN_1408572d0* self, Flags_FUN_1408572d0 flags); // 0xA8
};

struct Made_FUN_1408572d0
{
	MadeVtbl_FUN_1408572d0* vtbl;
};

struct Counted_FUN_1408572d0
{
	uint8_t pad00[0x30];
	uint32_t count; // 0x30
};

struct Holder_FUN_1408572d0
{
	uint8_t pad00[0x40];
	Counted_FUN_1408572d0* counted; // 0x40
};

struct Source_FUN_1408572d0
{
	uint8_t pad00[0x328];
	Holder_FUN_1408572d0* holder; // 0x328
};

bool CombatPathUtilities_CheckUseCoveredPath(Source_FUN_1408572d0* source, Flags_FUN_1408572d0 flags);
bool CombatPathUtilities_CheckUseSharedPath(Source_FUN_1408572d0* source, Flags_FUN_1408572d0 flags);
bool TESObjectREFR_IsCellAttached(Source_FUN_1408572d0* source);
Made_FUN_1408572d0* CombatPathT_ctor(void* memory, Source_FUN_1408572d0* source, void* target, void* extra, Flags_FUN_1408572d0 flags);
Made_FUN_1408572d0* CombatPathT_ctor_2(void* memory, Source_FUN_1408572d0* source, void* target, void* extra, Flags_FUN_1408572d0 flags);
Made_FUN_1408572d0* CombatPathT_ctor_3(void* memory, Source_FUN_1408572d0* source, void* target, void* extra, Flags_FUN_1408572d0 flags);
Made_FUN_1408572d0* CombatPathT_ctor_4(void* memory, Source_FUN_1408572d0* source, void* target, void* extra, Flags_FUN_1408572d0 flags);

static void* HeapAllocate(unsigned int size)
{
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

Made_FUN_1408572d0* CombatPathUtilities_CreateCombatPath(Source_FUN_1408572d0* source, void* target, void* extra, Flags_FUN_1408572d0 flags)
{
	Made_FUN_1408572d0* made;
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
}   // namespace f4m_1408572d0

// @f4 0x1408574a0
// CombatPathUtilities::CreateCombatPath<CombatPathRequestGeneric<CombatPathingGoalPolicyWithdraw,CombatPathingSearchPolicyWithdraw>,CombatPathDestinationLocation>   combatpathutilities.inl:69
namespace f4m_1408574b0 {
// Factory: picks one of four object kinds from a type test and two flag bits,
// allocates it on the default heap, constructs it and runs its setup virtual.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Made_FUN_1408574b0;

struct Flags_FUN_1408574b0
{
	uint64_t bits;
};

struct MadeVtbl_FUN_1408574b0
{
	void* slots[21];
	void (*Setup)(Made_FUN_1408574b0* self, Flags_FUN_1408574b0 flags); // 0xA8
};

struct Made_FUN_1408574b0
{
	MadeVtbl_FUN_1408574b0* vtbl;
};

struct Counted_FUN_1408574b0
{
	uint8_t pad00[0x30];
	uint32_t count; // 0x30
};

struct Holder_FUN_1408574b0
{
	uint8_t pad00[0x40];
	Counted_FUN_1408574b0* counted; // 0x40
};

struct Source_FUN_1408574b0
{
	uint8_t pad00[0x328];
	Holder_FUN_1408574b0* holder; // 0x328
};

bool CombatPathUtilities_CheckUseCoveredPath(Source_FUN_1408574b0* source, Flags_FUN_1408574b0 flags);
bool CombatPathUtilities_CheckUseSharedPath(Source_FUN_1408574b0* source, Flags_FUN_1408574b0 flags);
bool TESObjectREFR_IsCellAttached(Source_FUN_1408574b0* source);
Made_FUN_1408574b0* CombatPathT_ctor_5(void* memory, Source_FUN_1408574b0* source, void* target, void* extra, Flags_FUN_1408574b0 flags);
Made_FUN_1408574b0* CombatPathT_ctor_6(void* memory, Source_FUN_1408574b0* source, void* target, void* extra, Flags_FUN_1408574b0 flags);
Made_FUN_1408574b0* CombatPathT_ctor_7(void* memory, Source_FUN_1408574b0* source, void* target, void* extra, Flags_FUN_1408574b0 flags);
Made_FUN_1408574b0* CombatPathT_ctor_8(void* memory, Source_FUN_1408574b0* source, void* target, void* extra, Flags_FUN_1408574b0 flags);

static void* HeapAllocate(unsigned int size)
{
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

Made_FUN_1408574b0* CombatPathUtilities_CreateCombatPath_2(Source_FUN_1408574b0* source, void* target, void* extra, Flags_FUN_1408574b0 flags)
{
	Made_FUN_1408574b0* made;
	if (CombatPathUtilities_CheckUseCoveredPath(source, flags))
	{
		if (CombatPathUtilities_CheckUseSharedPath(source, flags))
		{
			void* memory = HeapAllocate(0x140);
			made = memory ? CombatPathT_ctor_5(memory, source, target, extra, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0xE8);
			made = memory ? CombatPathT_ctor_6(memory, source, target, extra, flags) : 0;
		}
	}
	else
	{
		if (CombatPathUtilities_CheckUseSharedPath(source, flags))
		{
			void* memory = HeapAllocate(0x108);
			made = memory ? CombatPathT_ctor_7(memory, source, target, extra, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0xB0);
			made = memory ? CombatPathT_ctor_8(memory, source, target, extra, flags) : 0;
		}
	}
	made->vtbl->Setup(made, flags);
	return made;
}
}   // namespace f4m_1408574b0

// @f4 0x140857b40
// CombatPathUtilities::CreateGenericPath<CombatPathingGoalPolicyCharge,CombatPathingSearchPolicyCharge,CombatPathDestinationActor>   combatpathutilities.inl:19
namespace f4m_140857b50 {
extern "C" long _InterlockedIncrement(volatile long* addend);
extern "C" long _InterlockedDecrement(volatile long* addend);

struct Vec3 {
    float x;
    float y;
    float z;
};

struct NavMesh;

struct Goal {
    NavMesh* pNavMesh;
    unsigned short usTriangle;
    int unk0A;
    Vec3 Location;
};

struct RefCounted {
    void** vtable;
    long refCount;
};

struct GoalPolicy {
    void* pSearch;
    Goal Goal;
    RefCounted* spTargetLocationSearch;
    RefCounted* spSearchData;
};

struct GoalData {
    void* pSearch;
    Goal Goal;
    RefCounted* spTargetLocationSearch;
    RefCounted* spSearchData;
};

struct NodeMap {
    int unk00, unk04, unk08, unk0C;
    int unk10, unk14, unk18, unk1C;
    int unk20, unk24, unk28, unk2C;
};

struct SearchData {
    int unk00, unk04, unk08, unk0C, unk10, unk14;
    RefCounted* spTargetLocationSearch;
    RefCounted* spSearchData;
    int unk28, unk2C;
    NodeMap nodeMap;
};

struct Request {
    RefCounted* spRequest;
    GoalData GoalData;
    SearchData SearchData;
};

void CombatPathingSearchPolicyCharge_ctor(SearchData* searchData, const void* searchPolicy);
void* CombatPathUtilities_CreateCombatPath(void* actor, Request* request, void* destination, __int64 params);
void BSTScatterTableBase_dtor(NodeMap* nodeMap);

// src: PDB 1.10.155 -- CombatPathUtilities::CreateGenericPath<CombatPathingGoalPolicyCharge,CombatPathingSearchPolicyCharge,CombatPathDestinationActor>
void* CombatPathUtilities_CreateGenericPath(void* apActor, const GoalPolicy* arGoalPolicy,
                    const void* arSearchPolicy, void* arDestination, __int64 aParameters)
{
    Request request;
    request.GoalData.pSearch = arGoalPolicy->pSearch;
    request.GoalData.Goal.pNavMesh = arGoalPolicy->Goal.pNavMesh;
    request.GoalData.Goal.usTriangle = arGoalPolicy->Goal.usTriangle;
    request.GoalData.Goal.Location.x = arGoalPolicy->Goal.Location.x;
    request.GoalData.Goal.Location.y = arGoalPolicy->Goal.Location.y;
    request.GoalData.Goal.Location.z = arGoalPolicy->Goal.Location.z;

    RefCounted* targetSearch = arGoalPolicy->spTargetLocationSearch;
    request.spRequest = nullptr;
    request.GoalData.spTargetLocationSearch = targetSearch;
    if (targetSearch) _InterlockedIncrement(&targetSearch->refCount);
    request.GoalData.spTargetLocationSearch = targetSearch;

    RefCounted* searchData = arGoalPolicy->spSearchData;
    request.GoalData.spSearchData = searchData;
    if (searchData) _InterlockedIncrement(&searchData->refCount);
    request.GoalData.spSearchData = searchData;

    CombatPathingSearchPolicyCharge_ctor(&request.SearchData, arSearchPolicy);
    void* result = CombatPathUtilities_CreateCombatPath(apActor, &request, arDestination, aParameters);
    BSTScatterTableBase_dtor(&request.SearchData.nodeMap);

    RefCounted* p;
    p = request.SearchData.spSearchData;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
        ((void(*)(RefCounted*))p->vtable[1])(p);
    p = request.SearchData.spTargetLocationSearch;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
        ((void(*)(RefCounted*))p->vtable[1])(p);
    p = request.GoalData.spSearchData;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
        ((void(*)(RefCounted*))p->vtable[1])(p);
    p = request.GoalData.spTargetLocationSearch;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
        ((void(*)(RefCounted*))p->vtable[1])(p);
    p = request.spRequest;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
        ((void(*)(RefCounted*, int))p->vtable[0])(p, 1);
    return result;
}
}   // namespace f4m_140857b50

// @f4 0x140857c90
// CombatPathUtilities::CreateGenericPath<CombatPathingGoalPolicyWithdraw,CombatPathingSearchPolicyWithdraw,CombatPathDestinationLocation>   combatpathutilities.inl:19
namespace f4m_140857ca0 {
struct StackArg { void* ptr; };

struct RefObject {
    virtual void release(int mode) = 0;
    long refCount;
};

struct RefPtr {
    RefObject* ptr;
    ~RefPtr() {
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0) {
            ptr->release(1);
        }
    }
};

struct SourceData {
    void* handle;
    float a0, a1, a2, a3, a4, a5, a6;
};

struct ExtraData {
    void* slots[4];
};

struct RequestData {
    RefPtr ref;
    void* handle;
    float a0, a1, a2, a3, a4, a5, a6;
    void* slots[4];
};

extern "C" void* CombatPathUtilities_CreateCombatPath_2(void* owner, RequestData* request, void* arg4, StackArg arg5);

void* CombatPathUtilities_CreateGenericPath_2(void* owner, const SourceData* src, const ExtraData* extra, void* arg4, StackArg arg5) {
    RequestData req;
    req.ref.ptr = nullptr;
    req.handle = src->handle;
    req.a0 = src->a0;
    req.a1 = src->a1;
    req.a2 = src->a2;
    req.a3 = src->a3;
    req.a4 = src->a4;
    req.a5 = src->a5;
    req.a6 = src->a6;
    req.slots[0] = extra->slots[0];
    req.slots[1] = extra->slots[1];
    req.slots[2] = extra->slots[2];
    req.slots[3] = extra->slots[3];

    void* result = CombatPathUtilities_CreateCombatPath_2(owner, &req, arg4, arg5);
    return result;
}
}   // namespace f4m_140857ca0

// @f4 0x140858ee0
// Find<CombatProblematicTargets::Target,<lambda_28c965f98a869691c50f335992135dd2>,BSTArrayHeapAllocator,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > >   bstarrayalg.h:197
namespace f4m_140858ef0 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindDwordKeyAt0Stride8FromIndex_140858ef0(const BSTArrayHeapAllocator* entries, const uint32_t* key, uint32_t start) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = start; i < base->size && result == UINT32_MAX; ++i) {
        const uint32_t* data = static_cast<const uint32_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 2 + 0] == *key) {
            result = i;
        }
    }
    return result;
}
}   // namespace f4m_140858ef0

// @f4 0x140858f30
// Find<CombatProblematicTargets::Target,<lambda_f63dd479a701caa146122bb581eb2a6a>,BSTArrayHeapAllocator,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > >   bstarrayalg.h:197
namespace f4m_140858f40 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindDwordKeyAt0Stride8FromIndex_140858f40(const BSTArrayHeapAllocator* entries, const uint32_t* key, uint32_t start) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = start; i < base->size && result == UINT32_MAX; ++i) {
        const uint32_t* data = static_cast<const uint32_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 2 + 0] == *key) {
            result = i;
        }
    }
    return result;
}
}   // namespace f4m_140858f40

// @f4 0x1408590c0
// LoadedReferenceMap::ForEach<<lambda_38c8ef606d2f3268bc0c6a6be8487a4d> >   bgsloadedreferencecollection.h:58
namespace f4m_1408590d0 {
void BSReadWriteLock_LockForRead(void*);
void BSTScatterTableBase_ForEachImpl_2(void*, void*);
void BSReadWriteLock_UnlockRead(void*);

void LoadedReferenceMap_ForEach(void* apArg1, void* apArg2)
{
    BSReadWriteLock_LockForRead(apArg1);
    BSTScatterTableBase_ForEachImpl_2((uint8_t*)apArg1 + 0x10, apArg2);
    if (apArg1 != 0)
    {
        BSReadWriteLock_UnlockRead(apArg1);
    }
}
}   // namespace f4m_1408590d0

// @f4 0x1408593c0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTSc   bstscattertable.h:1505
namespace f4m_1408593d0 {
// BSTScatterTableBase_ForEachImpl_2: hands every entry of a scatter table (a 32-bit key and a reference handle) to the visitor
// (lambda_38c8ef60_op_call), stopping early when it answers anything but 1 (go on). The handle goes by value, so the call gets
// a copy. The table, its iterator and the handle are private stand-ins in own words (BSTScatterTable in CommonLibF4
// BSTHashMap.h, the handle after CommonLibF4 BSPointerHandle.h) until include/ has them.

// A reference handle, copied through its copy constructor.
class ReferenceHandle
{
public:
    ReferenceHandle(const ReferenceHandle& other) : _handle(other._handle) {}

    uint32_t _handle;
};

// True while an iterator is inside the entry array on an unused entry.
template <class Entry>
inline bool IsEmptySlot(const Entry* entry, const Entry* end)
{
    return entry < end && entry->next == 0;
}

class EntryVisitor
{
public:
    uint32_t lambda_38c8ef60_op_call(uint32_t key, ReferenceHandle value) const;
};

class ScatterTable
{
public:
    struct Entry
    {
        uint32_t key;
        ReferenceHandle value;
        Entry* next;
    };

    struct Iterator
    {
        Iterator& operator++()
        {
            do
                ++entry;
            while (entry < last && !entry->next);
            return *this;
        }

        Entry* entry;
        Entry* last;
    };

    Iterator begin() const
    {
        Iterator it = { 0, 0 };
        if (entries)
        {
            it.entry = entries;
            it.last = entries + capacity;
            while (IsEmptySlot(it.entry, it.last))
                ++it.entry;
        }
        return it;
    }

    Iterator end() const
    {
        Iterator it = { 0, 0 };
        if (entries)
        {
            it.entry = entries + capacity;
            it.last = entries + capacity;
        }
        return it;
    }

    void BSTScatterTableBase_ForEachImpl_2(const EntryVisitor& visitor) const;

    uint8_t unknown000[0x4];
    uint32_t capacity;
    uint8_t unknown008[0x18];
    Entry* entries;
};

void ScatterTable::BSTScatterTableBase_ForEachImpl_2(const EntryVisitor& visitor) const
{
    Iterator it = begin();
    Iterator last = end();
    uint32_t result = 1;
    for (; it.entry != last.entry && result == 1; ++it)
        result = visitor.lambda_38c8ef60_op_call(it.entry->key, it.entry->value);
}
}   // namespace f4m_1408593d0

// @f4 0x14085a250
// BSTBTreePolicy<unsigned __int64,AStarNode<CombatNavmeshSearchNode,BSFastNavmeshEdgeHandle> *,AStarSearch<CombatNavmeshSearchNode,BSFastNavmeshEdgeHandle,3>::MapEntry,BSTObjectArenaHeapAlloc,2048,0>::I   bstbtree.h:531
namespace f4m_14085a260 {
typedef unsigned __int64 Key;
typedef unsigned __int64 Value;
struct TreeEntry {
  Key key;
  Value value;
  TreeEntry() {}
  TreeEntry(const TreeEntry &rhs) : key(rhs.key), value(rhs.value) {}
};
struct TreePage {
  TreeEntry records[84];
  TreePage *children[85];
  unsigned count;
};
struct Tree;
struct Promotion {
  TreeEntry entry;
  TreePage *right;
  Promotion() : right(0) {}
};
struct InsertResult {
  TreeEntry *record;
  unsigned added;
};
extern void BSTBTreePolicy_EntryAccum_AdoptNodeEntry(Promotion *, TreePage *, unsigned);
extern void BSTBTreePolicy_MoveToNode(TreePage *, unsigned, TreePage *, unsigned, unsigned);
extern TreePage *BSTBTreePolicy_NewNode(Tree *);
inline void putEntry(TreePage *page, unsigned index, const Promotion &p) {
  new (page->records + index) TreeEntry(p.entry);
  page->children[index + 1] = p.right;
}
extern void BSTBTreePolicy_ShiftRight(TreePage *, unsigned, unsigned);
// src: the key length, paired records, child array, and median split.
bool BSTBTreePolicy_InsertEntry(Tree *tree, TreePage *page, unsigned &split,
                   Promotion &promoted, const Key &key, const Value &value,
                   InsertResult &result, bool unique) {
  unsigned index = 0;
  unsigned count = page->count;
  unsigned first = 0, last = count;
  if (count) {
    do {
      unsigned mid = (first + last) / 2;
      if (key <= page->records[mid].key)
        last = mid;
      else
        first = mid + 1;
    } while (first < last);
    if (last < count && page->records[last].key == key) {
      result.added = 0;
      if (!unique) {
        page->records[last].value = value;
        return true;
      }
      return false;
    }
  }
  Promotion next;
  if (page->children[last]) {
    bool success = BSTBTreePolicy_InsertEntry(tree, page->children[last], split, next, key,
                                 value, result, unique);
    if (!split)
      return success;
  } else {
    next.entry.key = key;
    next.entry.value = value;
    split = 1;
  }
  if (count < 84) {
    BSTBTreePolicy_ShiftRight(page, last, count);
    putEntry(page, last, next);
    page->count = count + 1;
    split = 0;
  } else {
    TreePage *right = BSTBTreePolicy_NewNode(tree);
    if (last < 42) {
      BSTBTreePolicy_EntryAccum_AdoptNodeEntry(&promoted, page, 41);
      BSTBTreePolicy_ShiftRight(page, last, 41);
      putEntry(page, last, next);
      memcpy_s(right->records, 42 * sizeof(TreeEntry), page->records + 42,
               42 * sizeof(TreeEntry));
      memcpy_s(right->children + 1, 42 * sizeof(TreePage *),
               page->children + 43, 42 * sizeof(TreePage *));
    } else {
      unsigned distance = last - 42;
      if (distance) {
        BSTBTreePolicy_EntryAccum_AdoptNodeEntry(&promoted, page, 42);
        BSTBTreePolicy_MoveToNode(right, 0, page, 43, distance - 1);
        putEntry(right, distance - 1, next);
        index = distance;
      } else
        promoted = next;
      if (index < 42)
        BSTBTreePolicy_MoveToNode(right, index, page, 42 + index, 42 - index);
    }
    page->count = 42;
    right->count = 42;
    right->children[0] = promoted.right;
    promoted.right = right;
  }
  return true;
}
}   // namespace f4m_14085a260

// @f4 0x14085aa90
// CombatObjectT<CombatObject,CombatObjectSaveLoadManager,BGSSaveGameBuffer,BGSLoadGameBuffer>::Load<CombatTargetLocation>   combatobject.h:47
namespace f4m_14085aaa0 {
// src: modding community (an NiRefObject seen through its first two virtual slots: destructor, then DeleteThis;
// reference count at +8). Named apart from the NiRefObject stand-ins already in these units.
class CountedRefObject {
public:
    virtual ~CountedRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct CountedRefHolder {
    CountedRefObject* object;
};

CountedRefObject* CombatObjectT_Load(void* owner);  // the owner's object

// src: reasoned name (one instance of a getter-into-NiPointer template). Stores the owner's object into the
// counted reference, taking a reference to it and dropping the old one.
void CombatObjectT_Load_7(void* owner, CountedRefHolder* result)
{
    CountedRefObject* object = CombatObjectT_Load(owner);
    CountedRefObject* old = result->object;
    if (old != object) {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
        result->object = object;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
}
}   // namespace f4m_14085aaa0

// @f4 0x14085bd40
// AutoRegisterCombatObject<CombatChargingSearchData>::AutoRegisterCombatObject<CombatChargingSearchData>   combatobject.h:106
namespace f4m_14085bd50 {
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

extern char DAT_142d096f8;
extern char DAT_142d09738;
extern unsigned int DAT_145a59534;
extern unsigned int DAT_145a59538;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_2();
void BSCRC32_GenerateCRC(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_3(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_3(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_ctor_9(Registrant* object)
{
    if ((DAT_145a59538 & 1) == 0) {
        DAT_145a59538 |= 1;
        DAT_145a59534 = CombatObjectBase_GenerateClassType("CombatChargingSearch");
    }
    unsigned int handle;
    unsigned int id = DAT_145a59534;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d096f8;
    Manager* manager = &BSTSingletonImplicit_QInstance_2()->manager;
    BSCRC32_GenerateCRC(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_3(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_3(manager);
    }
    object->vtable = &DAT_142d09738;
    return object;
}
}   // namespace f4m_14085bd50

// @f4 0x14085cc40
// BSTArray<CombatProblematicTargets::Target,BSTArrayHeapAllocator>::BSTArray<CombatProblematicTargets::Target,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_14085cc50 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_5(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_14085cc50

// @f4 0x14085d4f0
// CombatBehaviorEventSink<CombatBehaviorContextChargingMovement,CombatActorHitEvent const >::CombatBehaviorEventSink<CombatBehaviorContextChargingMovement,CombatActorHitEvent const >   combatbehaviorflowcontrol.inl:336
namespace f4m_14085d500 {
// src: PC_PDB_2019 0x14085d500 (CombatBehaviorEventSink<CombatBehaviorContextChargingMovement,CombatActorHitEvent const>
// constructor, Game/AI/Combat/CombatBehaviorChargingMovement.cpp)

class CombatDelegateBase;

class CombatEventSource
{
protected:
    void Register(unsigned int auiEventID, const CombatDelegateBase& arDelegate);

    template <class Behavior, class Event>
    friend class CombatBehaviorEventSink;
};

struct CombatGroup
{
    char pad00[0x68];
    CombatEventSource* pEventSource;  // 68
};

class CombatBehaviorThread
{
public:
    char pad000[0x158];
    CombatGroup* pCombatGroup;  // 158
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;  // the running combat behavior thread

class CombatPtr
{
public:
    CombatPtr* CombatPtr_ctor(CombatBehaviorThread* thread, void* object);

    void* pThread;
    void* pObject;
};

class CombatDelegateBase
{
public:
    CombatPtr Ptr;  // 00
};

template <class Event>
class CombatDelegate : public CombatDelegateBase
{
public:
    void (*pFunction)(const CombatPtr&, Event&);  // 10
};

extern unsigned int CombatEventT_uiEventID_2;  // CombatActorHitEvent's combat event ID

class CombatActorHitEvent;

template <class Behavior, class Event>
class CombatBehaviorEventSink
{
public:
    CombatBehaviorEventSink();

    static void EvalBehaviorFunction(const CombatPtr& arPtr, const Event& arEvent);
};

// The context's own state comes first (16 bytes, fields not read here, names unknown); the event sink base sits after it.
class CombatBehaviorContextChargingMovementState
{
public:
    void* pUnknown00;       // 00
    uint64_t uiUnknown08;   // 08
};

class CombatBehaviorContextChargingMovement
    : public CombatBehaviorContextChargingMovementState,
      public CombatBehaviorEventSink<CombatBehaviorContextChargingMovement, const CombatActorHitEvent>
{
};

template <class Behavior, class Event>
CombatBehaviorEventSink<Behavior, Event>::CombatBehaviorEventSink()
{
    CombatBehaviorThread* thread = CombatBehaviorController_pCurrentThread;
    CombatDelegate<Event> delegate;
    delegate.Ptr.CombatPtr_ctor(thread, static_cast<Behavior*>(this));
    delegate.pFunction = &EvalBehaviorFunction;
    thread->pCombatGroup->pEventSource->Register(CombatEventT_uiEventID_2, delegate);
}

template CombatBehaviorEventSink<CombatBehaviorContextChargingMovement, const CombatActorHitEvent>::CombatBehaviorEventSink();
}   // namespace f4m_14085d500

// @f4 0x14085d570
// CombatBehaviorEventSink<CombatBehaviorContextChargingMovement,CombatMeleeAttackEvent const >::CombatBehaviorEventSink<CombatBehaviorContextChargingMovement,CombatMeleeAttackEvent const >   combatbehaviorflowcontrol.inl:336
namespace f4m_14085d580 {
// The thread-local block pointer lives at TLS offset 0x8f0.  src: reasoned name from the
// TLS-relative access and the registry walk in the callees.
extern "C" __declspec(thread) struct ThreadState* CombatBehaviorController_pCurrentThread;

extern "C" uint32_t CombatEventT_uiEventID_3;

struct ThreadStateRegistry {
    char pad[0x68];
    void* handler;                       // 0x68
};

struct ThreadState {
    int32_t baseCount;                   // 0x00
    char pad[0x158 - 4];
    ThreadStateRegistry* registry;       // 0x158
};

struct CallbackContext {
    ThreadState* state;                  // 0x00
    int32_t delta;                       // 0x08
    void* callback;                      // 0x10
};

extern "C" CallbackContext* CombatPtr_ctor(CallbackContext* out, ThreadState* state, intptr_t value);
extern "C" void CombatBehaviorEventSink_EvalBehaviorFunction_2();
extern "C" void CombatEventSource_Register(void* target, uint32_t id, CallbackContext* context);

// CombatBehaviorEventSink_ctor_5: registers a callback context for the supplied argument.
void* CombatBehaviorEventSink_ctor_5(char* arg)
{
    ThreadState* state = CombatBehaviorController_pCurrentThread;
    CallbackContext context;
    char* adjusted = arg ? (arg - 0x11) : nullptr;
    CombatPtr_ctor(&context, state, (intptr_t)adjusted);
    context.callback = (void*)&CombatBehaviorEventSink_EvalBehaviorFunction_2;
    CombatEventSource_Register(state->registry->handler, CombatEventT_uiEventID_3, &context);
    return arg;
}
}   // namespace f4m_14085d580

// @f4 0x14085ea10
// CombatNavmeshSearchT<CombatPathingGoalPolicyCharge,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyCharge> >::CombatNavmeshSearchT<CombatPathingGoalPolicyCharge,CombatPathingSearchPolicyTunne   combatpathbuilder.inl:203
namespace f4m_14085ea20 {
class CombatPathBuilder;
class CombatPathingRequest;
class CombatNavmeshSearch;

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};

class CombatPathingRequest {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual bool v8(CombatNavmeshSearch* apSearch);

    void SetSpeed(float afSpeed) {
        speed = afSpeed;
    }

    uint64_t unk08[15];
    uint16_t unk80;
    uint8_t unk82;
    uint8_t flags;
    uint32_t unk84;
    uint64_t unk88;
    float speed;
};

class CombatPath {
public:
    enum SPEED {
        SPEED_CHARGE = 5
    };
    static float GetNormalizedSpeed(SPEED aeSpeed);
};

class CombatTunnelPathController {
public:
    static float CalculateTunnelCost(const CombatPathingRequest& arRequest);
};

class CombatNavmeshSearch {
public:
    CombatNavmeshSearch(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest);
    virtual void v0();

    uint64_t unk08[45];
    CombatPathingRequest* request;
    uint64_t unk178[10];
    int32_t state;
    uint32_t unk1CC;
};

extern char DAT_14374dd40;

class CombatPathingGoalPolicyFindTargetLocation {
public:
    void Setup(CombatNavmeshSearch* apSearch);
};

class CombatPathingGoalPolicyCharge : public CombatPathingGoalPolicyFindTargetLocation {
public:
    CombatPathingGoalPolicyCharge() : search(0), unk28(0), unk30(0) {}

    void Setup(CombatNavmeshSearch* apSearch) {
        CombatPathingGoalPolicyFindTargetLocation::Setup(apSearch);
        search->request->flags &= 0xf3;
        CombatPathingRequest* pRequest = search->request;
        pRequest->SetSpeed(CombatPath::GetNormalizedSpeed(CombatPath::SPEED_CHARGE));
    }

    CombatNavmeshSearch* search;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
    void* unk30;
};

class CombatPathingSearchPolicyCharge {
public:
    CombatPathingSearchPolicyCharge() : search(0), unk08(0), flags(0x10000), flagByte(0), unk18(0), unk20(0) {}

    void Setup(CombatNavmeshSearch* apSearch);

    CombatNavmeshSearch* search;
    void* unk08;
    int32_t flags;
    uint8_t flagByte;
    void* unk18;
    void* unk20;
};

struct TunnelScatterTable {
    TunnelScatterTable() : size(0), freeCount(0), freeOffset(0), sentinel(&DAT_14374dd40), entries(0) {}

    uint32_t pad00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t freeOffset;
    char* sentinel;
    uint64_t allocator;
    void* entries;
};

template <class BasePolicy>
class CombatPathingSearchPolicyTunnel : public BasePolicy {
public:
    CombatPathingSearchPolicyTunnel() : tunnelCost(0.0f), hasTunnel(false) {}

    void Setup(CombatNavmeshSearch* apSearch) {
        BasePolicy::Setup(apSearch);
        const CombatPathingRequest* pRequest = this->search->request;
        tunnelCost = CombatTunnelPathController::CalculateTunnelCost(*pRequest);
        hasTunnel = false;
    }

    uint64_t unk28;
    TunnelScatterTable tunnelTable;
    float tunnelCost;
    bool hasTunnel;
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    CombatNavmeshSearchT(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest);
    virtual void v0();
};

// src: PC_PDB_2019 0x14085ea20
template <>
CombatNavmeshSearchT<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyCharge> >::CombatNavmeshSearchT(
    CombatPathBuilder* apBuilder,
    const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest)
    : CombatNavmeshSearch(apBuilder, arspRequest) {
    if (!request->v8(this)) {
        state = 2;
    }
    CombatPathingGoalPolicyCharge::Setup(this);
    CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyCharge>::Setup(this);
}
}   // namespace f4m_14085ea20

// @f4 0x14085ebf0
// CombatNavmeshSearchT<CombatPathingGoalPolicyWithdraw,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyWithdraw> >::CombatNavmeshSearchT<CombatPathingGoalPolicyWithdraw,CombatPathingSearchPolic   combatpathbuilder.inl:203
namespace f4m_14085ec00 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    void* m0;
    uint8_t pad8[0x160];
    Object4* m168;
    Object3* m170;
    uint8_t pad178[0x50];
    int m1c8;
    uint8_t pad1cc[0x4];
    Object* m1d0;
    int m1d8;
    int m1dc;
    int m1e0;
    int m1e4;
    int m1e8;
    int m1ec;
    uint8_t pad1f0[0x8];
    unsigned char m1f8;
};

struct Object2
{
    Object6* m0;
    void* m8;
    int m10;
    unsigned char m14;
    uint8_t pad15[0x3];
    int m18;
    uint8_t pad1c[0x4];
    float m20;
    unsigned char m24;
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual unsigned char vf8(void*);
    uint8_t pad8[0x8];
    int m10;
    int m14;
    int m18;
    uint8_t pad1c[0x3c];
    int m58;
    int m5c;
    int m60;
};

struct Object4
{
    uint8_t pad0[0x10];
    Object5* m10;
};

struct Object5
{
    char pad0[0xad];
    unsigned char mad;
};

struct Object6
{
    uint8_t pad0[0x170];
    void* m170;
};

extern "C" unsigned char DAT_142d0c428[];
extern "C" float CombatTunnelPathController_CalculateTunnelCost(void*);
extern "C" void CombatNavmeshSearch_ctor(void*);
extern "C" void CombatPathingSearchPolicyStandard_Setup(Object2*, Object*);

void* CombatNavmeshSearchT_ctor(Object* apBuilder)
{
    CombatNavmeshSearch_ctor(apBuilder);
    Object2* tunnel = (Object2*)&apBuilder->m1f8;
    (&apBuilder->m1d0)[0] = 0;
    (&tunnel->m0)[0] = 0;
    (&tunnel->m8)[0] = 0;
    (&tunnel->m14)[0] = 0;
    (&tunnel->m18)[0] = 0;
    (&tunnel->m20)[0] = 0.0f;
    (&tunnel->m24)[0] = 0;
    tunnel->m10 = 0x10000;
    Object3* request = apBuilder->m170;
    apBuilder->m0 = DAT_142d0c428;
    if (!request->vf8((apBuilder)))
    {
        apBuilder->m1c8 = 2;
    }
    apBuilder->m1d0 = apBuilder;
    Object3* request2 = apBuilder->m1d0->m170;
    Object* self2 = apBuilder;
    apBuilder->m1d8 = request2->m10;
    apBuilder->m1dc = request2->m14;
    apBuilder->m1e0 = request2->m18;
    apBuilder->m1e4 = request2->m58;
    apBuilder->m1e8 = request2->m5c;
    apBuilder->m1ec = request2->m60;
    apBuilder->m168->m10->mad = 1;
    CombatPathingSearchPolicyStandard_Setup(tunnel, self2);
    auto t1 = tunnel->m0->m170;
    float tunnelCost = CombatTunnelPathController_CalculateTunnelCost(t1);
    Object* result;
    result = apBuilder;
    (&tunnel->m24)[0] = 0;
    (&tunnel->m20)[0] = tunnelCost;
    return result;
}
}   // namespace f4m_14085ec00

// @f4 0x14085ef00
// CombatPathRequestGeneric<CombatPathingGoalPolicyCharge,CombatPathingSearchPolicyCharge>::CombatPathRequestGeneric<CombatPathingGoalPolicyCharge,CombatPathingSearchPolicyCharge>
namespace f4m_14085ef10 {
uint64_t CombatPathingSearchPolicyCharge_ctor(uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};

uint64_t CombatPathRequestGeneric_ctor(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint64_t*>(arg1) = value61;
    const uint64_t value151 = *reinterpret_cast<const uint64_t*>(arg2);
    if (!(value151 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value151)->value);
    }
    const uint64_t value271 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value271;
    const uint64_t value351 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = value351;
    const uint16_t value431 = *reinterpret_cast<const uint16_t*>(arg2 + 0x18);
    *reinterpret_cast<uint16_t*>(arg1 + 0x18) = static_cast<uint16_t>(static_cast<uint32_t>(value431));
    const uint32_t value511 = *reinterpret_cast<const uint32_t*>(arg2 + 0x20);
    *reinterpret_cast<uint32_t*>(arg1 + 0x20) = value511;
    const uint32_t value571 = *reinterpret_cast<const uint32_t*>(arg2 + 0x24);
    *reinterpret_cast<uint32_t*>(arg1 + 0x24) = value571;
    const uint32_t value631 = *reinterpret_cast<const uint32_t*>(arg2 + 0x28);
    *reinterpret_cast<uint32_t*>(arg1 + 0x28) = value631;
    const uint64_t value691 = *reinterpret_cast<const uint64_t*>(arg2 + 0x30);
    *reinterpret_cast<uint64_t*>(arg1 + 0x30) = value691;
    const uint64_t value771 = *reinterpret_cast<const uint64_t*>(arg2 + 0x30);
    if (!(value771 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value771)->value);
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0x30) = value771;
    const uint64_t value941 = *reinterpret_cast<const uint64_t*>(arg2 + 0x38);
    *reinterpret_cast<uint64_t*>(arg1 + 0x38) = value941;
    const uint64_t value1021 = *reinterpret_cast<const uint64_t*>(arg2 + 0x38);
    if (!(value1021 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value1021)->value);
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0x38) = value1021;
    CombatPathingSearchPolicyCharge_ctor((arg1 + 0x40), (arg2 + 0x40));
    return arg1;
}
}   // namespace f4m_14085ef10

// @f4 0x14085ef90
// CombatPathRequestGeneric<CombatPathingGoalPolicyCharge,CombatPathingSearchPolicyCharge>::CombatPathRequestGeneric<CombatPathingGoalPolicyCharge,CombatPathingSearchPolicyCharge>   combatpath.h:476
namespace f4m_14085efa0 {
struct RefCounted {
    virtual void Destroy(int flags);
    long refs;
};

struct Record {
    uint64_t reserved;
    uint64_t first;
    uint64_t second;
    uint16_t small;
    char pad0[6];
    uint32_t a;
    uint32_t b;
    uint32_t c;
    char pad1[4];
    RefCounted* ownerA;
    RefCounted* ownerB;
    char tail[8];
};

struct RecordSource {
    uint64_t first;
    uint64_t second;
    uint16_t small;
    char pad0[6];
    uint32_t a;
    uint32_t b;
    uint32_t c;
    char pad1[4];
    RefCounted* ownerA;
    RefCounted* ownerB;
};

void CombatPathingSearchPolicyCharge_ctor(void* tail, void* extra);

Record* CombatPathRequestGeneric_ctor_2(Record* dst, const RecordSource* src, void* extra)
{
    dst->reserved = 0;
    dst->first = src->first;
    dst->second = src->second;
    dst->small = src->small;
    dst->a = src->a;
    dst->b = src->b;
    dst->c = src->c;
    dst->ownerA = src->ownerA;
    RefCounted* a = src->ownerA;
    if (a) {
        _InterlockedIncrement(&a->refs);
    }
    dst->ownerA = a;
    dst->ownerB = src->ownerB;
    RefCounted* b = src->ownerB;
    if (b) {
        _InterlockedIncrement(&b->refs);
    }
    dst->ownerB = b;
    CombatPathingSearchPolicyCharge_ctor(dst->tail, extra);
    return dst;
}
}   // namespace f4m_14085efa0

// @f4 0x14085f160
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyCharge,CombatPathingSearchPolicyCharge>,CombatPathDestinationActor>::CombatPathT<CombatSharedPathT<Comb   combatpath.h:256
namespace f4m_14085f170 {
extern "C" {
    extern void* DAT_142d08f80[];
    extern void* DAT_142d08f98[];
    extern void* DAT_142d0a558[];
    extern void* DAT_142d0a650[];
    void __fastcall CombatSharedPathT_ctor(void* p, void* a1, void* a4);
    void __fastcall CombatPathRequestGeneric_ctor(void* p, void* a2);
}

struct _14085f170_Pair {
    uint32_t x;
    uint32_t y;
};

struct _14085f170_SrcSub {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint32_t pad0c;
    uint64_t d;
    uint32_t e;
};

struct _14085f170_SrcBase {
    void* vtbl;
    _14085f170_SrcSub inner;
    uint32_t f;
    _14085f170_Pair g;
    uint32_t pad34;
    uint32_t h;
};

struct _14085f170_Ifc {
    void* vtbl;
    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint32_t pad14;
    uint64_t d;
    uint32_t e;
    uint32_t pad24;
    uint32_t f;
    _14085f170_Pair g;
    uint32_t pad34;
    uint32_t h;
};

struct _14085f170_Tail {
    uint8_t data[0x10];
    _14085f170_Tail(void* a2) { CombatPathRequestGeneric_ctor(this, a2); }
};

struct _14085f170_Base {
    void* vtbl;
    uint8_t baseData[0xc8];
    _14085f170_Ifc ifc;
    _14085f170_Base(void* a1, void* a4) { CombatSharedPathT_ctor(this, a1, a4); }
};

struct _14085f170_Obj : public _14085f170_Base {
    _14085f170_Tail tail;

    // Initializes base state, member tail, interface fields, and derived vtables.
    // src: reasoned name
    _14085f170_Obj(void* a1, void* a2, const _14085f170_SrcBase* a3, void* a4);
};

_14085f170_Obj::_14085f170_Obj(void* a1, void* a2, const _14085f170_SrcBase* a3, void* a4)
    : _14085f170_Base(a1, a4)
    , tail(a2)
{
    const _14085f170_SrcSub* src = a3 ? &a3->inner : 0;
    ifc.a = src->a;
    ifc.b = src->b;
    ifc.c = src->c;
    ifc.d = src->d;
    ifc.e = src->e;
    ifc.vtbl = DAT_142d08f80;
    ifc.f = a3->f;
    ifc.g = a3->g;
    ifc.vtbl = DAT_142d08f98;
    ifc.h = a3->h;
    vtbl = DAT_142d0a558;
    ifc.vtbl = DAT_142d0a650;
}
}   // namespace f4m_14085f170

// @f4 0x14085f340
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyWithdraw,CombatPathingSearchPolicyWithdraw>,CombatPathDestinationLocation>::CombatPathT<CombatSharedPat   combatpath.h:256
namespace f4m_14085f350 {
void CombatPath_ctor(void* path, void* a, void* b) throw();
void CombatCoveredPath_ctor(void* path, void* a, void* b) throw();
void CombatSharedPathT_ctor(void* path, void* a, void* b) throw();
void CombatSharedPathT_ctor_3(void* path, void* a, void* b) throw();
void CombatPathRequestFlight_ctor(void* request) throw();
void CombatPathingGoalPolicySearch_ctor(void* data, const void* other) throw();
void CombatPathingGoalPolicyFindAttackLocation_ctor(void* data, const void* other) throw();
void CombatPathRequestGeneric_ctor_3(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_4(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_5(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_6(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_7(void* request, const void* other) throw();
void CombatPathingGoalPolicyFollow_ctor(void* data, const void* other) throw();
void BSTArray_ctor_6(void* data, const void* other) throw();
void BSTArray_ctor_7(void* destination, const void* other) throw();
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
    static void Construct(CombatSharedPathT<CombatPath>* path, void* a, void* b) { CombatSharedPathT_ctor_3(path, a, b); }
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

// src: RTTI (CombatPathingGoalPolicyFlankDistant)
class CombatPathingGoalPolicyFlankDistant {
public:
    void* owner;
    float x;
    float y;
    float z;
    float minDistance;
    float maxDistance;
    float angle;
    float weight;
    CombatPathingGoalPolicyFlankDistant(const CombatPathingGoalPolicyFlankDistant& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), minDistance(other.minDistance),
          maxDistance(other.maxDistance), angle(other.angle), weight(other.weight) {}
};

// src: RTTI (CombatPathingGoalPolicyWithdraw)
class CombatPathingGoalPolicyWithdraw {
public:
    void* owner;
    float x;
    float y;
    float z;
    float minDistance;
    float maxDistance;
    float angle;
    float weight;
    CombatPathingGoalPolicyWithdraw(const CombatPathingGoalPolicyWithdraw& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), minDistance(other.minDistance),
          maxDistance(other.maxDistance), angle(other.angle), weight(other.weight) {}
};

// src: RTTI (CombatPathingSearchPolicyWithdraw)
class CombatPathingSearchPolicyWithdraw {
public:
    void* a;
    void* b;
    void* c;
    void* d;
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
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_3(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, ...>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[12];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_4(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_5(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_6(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_7(this, &other); }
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
    CombatPathGoalList(const CombatPathGoalList& other) { BSTArray_ctor_6(this, &other); }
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
    CombatPathDestinationLocations(const CombatPathDestinationLocations& other) { BSTArray_ctor_7(this, &other); }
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
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw>, CombatPathDestinationLocation>::CombatPathT(void*, const CombatPathRequestGeneric<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw>*, const CombatPathDestinationLocation*, void*);
}   // namespace f4m_14085f350

// @f4 0x14085f4e0
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyCharge,CombatPathingSearchPolicyCharge>,CombatPathDestinationActor>::CombatPathT<CombatSharedPathT<CombatPath>   combatpath.h:256
namespace f4m_14085f4f0 {
extern "C" {
    extern void* DAT_142d08f80[];
    extern void* DAT_142d08f98[];
    extern void* DAT_142d0a348[];
    extern void* DAT_142d0a440[];
    void __fastcall CombatSharedPathT_ctor_3(void* p, void* a1, void* a4);
    void __fastcall CombatPathRequestGeneric_ctor(void* p, void* a2);
}

struct _14085f4f0_Pair {
    uint32_t x;
    uint32_t y;
};

struct _14085f4f0_SrcSub {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint32_t pad0c;
    uint64_t d;
    uint32_t e;
};

struct _14085f4f0_SrcBase {
    void* vtbl;
    _14085f4f0_SrcSub inner;
    uint32_t f;
    _14085f4f0_Pair g;
    uint32_t pad34;
    uint32_t h;
};

struct _14085f4f0_Ifc {
    void* vtbl;
    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint32_t pad14;
    uint64_t d;
    uint32_t e;
    uint32_t pad24;
    uint32_t f;
    _14085f4f0_Pair g;
    uint32_t pad34;
    uint32_t h;
};

struct _14085f4f0_Tail {
    uint8_t data[0x10];
    _14085f4f0_Tail(void* a2) { CombatPathRequestGeneric_ctor(this, a2); }
};

struct _14085f4f0_Base {
    void* vtbl;
    uint8_t baseData[0x90];
    _14085f4f0_Ifc ifc;
    _14085f4f0_Base(void* a1, void* a4) { CombatSharedPathT_ctor_3(this, a1, a4); }
};

struct _14085f4f0_Obj : public _14085f4f0_Base {
    _14085f4f0_Tail tail;

    // Initializes base state, member tail, interface fields, and derived vtables.
    // src: reasoned name
    _14085f4f0_Obj(void* a1, void* a2, const _14085f4f0_SrcBase* a3, void* a4);
};

_14085f4f0_Obj::_14085f4f0_Obj(void* a1, void* a2, const _14085f4f0_SrcBase* a3, void* a4)
    : _14085f4f0_Base(a1, a4)
    , tail(a2)
{
    const _14085f4f0_SrcSub* src = a3 ? &a3->inner : 0;
    ifc.a = src->a;
    ifc.b = src->b;
    ifc.c = src->c;
    ifc.d = src->d;
    ifc.e = src->e;
    ifc.vtbl = DAT_142d08f80;
    ifc.f = a3->f;
    ifc.g = a3->g;
    ifc.vtbl = DAT_142d08f98;
    ifc.h = a3->h;
    vtbl = DAT_142d0a348;
    ifc.vtbl = DAT_142d0a440;
}
}   // namespace f4m_14085f4f0

// @f4 0x14085f6c0
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyWithdraw,CombatPathingSearchPolicyWithdraw>,CombatPathDestinationLocation>::CombatPathT<CombatSharedPathT<Comb   combatpath.h:256
namespace f4m_14085f6d0 {
void CombatPath_ctor(void* path, void* a, void* b) throw();
void CombatCoveredPath_ctor(void* path, void* a, void* b) throw();
void CombatSharedPathT_ctor(void* path, void* a, void* b) throw();
void CombatSharedPathT_ctor_3(void* path, void* a, void* b) throw();
void CombatPathRequestFlight_ctor(void* request) throw();
void CombatPathingGoalPolicySearch_ctor(void* data, const void* other) throw();
void CombatPathingGoalPolicyFindAttackLocation_ctor(void* data, const void* other) throw();
void CombatPathRequestGeneric_ctor_3(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_4(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_5(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_6(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_7(void* request, const void* other) throw();
void CombatPathingGoalPolicyFollow_ctor(void* data, const void* other) throw();
void BSTArray_ctor_6(void* data, const void* other) throw();
void BSTArray_ctor_7(void* destination, const void* other) throw();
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
    static void Construct(CombatSharedPathT<CombatPath>* path, void* a, void* b) { CombatSharedPathT_ctor_3(path, a, b); }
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

// src: RTTI (CombatPathingGoalPolicyFlankDistant)
class CombatPathingGoalPolicyFlankDistant {
public:
    void* owner;
    float x;
    float y;
    float z;
    float minDistance;
    float maxDistance;
    float angle;
    float weight;
    CombatPathingGoalPolicyFlankDistant(const CombatPathingGoalPolicyFlankDistant& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), minDistance(other.minDistance),
          maxDistance(other.maxDistance), angle(other.angle), weight(other.weight) {}
};

// src: RTTI (CombatPathingGoalPolicyWithdraw)
class CombatPathingGoalPolicyWithdraw {
public:
    void* owner;
    float x;
    float y;
    float z;
    float minDistance;
    float maxDistance;
    float angle;
    float weight;
    CombatPathingGoalPolicyWithdraw(const CombatPathingGoalPolicyWithdraw& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), minDistance(other.minDistance),
          maxDistance(other.maxDistance), angle(other.angle), weight(other.weight) {}
};

// src: RTTI (CombatPathingSearchPolicyWithdraw)
class CombatPathingSearchPolicyWithdraw {
public:
    void* a;
    void* b;
    void* c;
    void* d;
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
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_3(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, ...>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[12];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_4(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_5(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_6(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_7(this, &other); }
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
    CombatPathGoalList(const CombatPathGoalList& other) { BSTArray_ctor_6(this, &other); }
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
    CombatPathDestinationLocations(const CombatPathDestinationLocations& other) { BSTArray_ctor_7(this, &other); }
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
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw>, CombatPathDestinationLocation>::CombatPathT(void*, const CombatPathRequestGeneric<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw>*, const CombatPathDestinationLocation*, void*);
}   // namespace f4m_14085f6d0

// @f4 0x14085f860
// CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyCharge,CombatPathingSearchPolicyCharge>,CombatPathDestinationActor>::CombatPathT<CombatCoveredPath,CombatPathRequestGeneri   combatpath.h:256
namespace f4m_14085f870 {
void CombatPath_ctor(void* path, void* a, void* b) throw();
void CombatCoveredPath_ctor(void* path, void* a, void* b) throw();
void CombatSharedPathT_ctor(void* path, void* a, void* b) throw();
void CombatSharedPathT_ctor_3(void* path, void* a, void* b) throw();
void CombatPathRequestFlight_ctor(void* request) throw();
void CombatPathingGoalPolicySearch_ctor(void* data, const void* other) throw();
void CombatPathingGoalPolicyFindAttackLocation_ctor(void* data, const void* other) throw();
void CombatPathRequestGeneric_ctor_3(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_4(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_5(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_6(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_7(void* request, const void* other) throw();
void CombatPathingGoalPolicyFollow_ctor(void* data, const void* other) throw();
void BSTArray_ctor_6(void* data, const void* other) throw();
void BSTArray_ctor_7(void* destination, const void* other) throw();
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
    static void Construct(CombatSharedPathT<CombatPath>* path, void* a, void* b) { CombatSharedPathT_ctor_3(path, a, b); }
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
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_3(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, ...>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[12];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_4(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_5(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_6(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_7(this, &other); }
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
    CombatPathGoalList(const CombatPathGoalList& other) { BSTArray_ctor_6(this, &other); }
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
    CombatPathDestinationLocations(const CombatPathDestinationLocations& other) { BSTArray_ctor_7(this, &other); }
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
template CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>, CombatPathDestinationActor>::CombatPathT(void*, const CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>*, const CombatPathDestinationActor*, void*);
}   // namespace f4m_14085f870

// @f4 0x14085fa30
// CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyWithdraw,CombatPathingSearchPolicyWithdraw>,CombatPathDestinationLocation>::CombatPathT<CombatCoveredPath,CombatPathReques   combatpath.h:256
namespace f4m_14085fa40 {
void CombatPath_ctor(void* path, void* a, void* b) throw();
void CombatCoveredPath_ctor(void* path, void* a, void* b) throw();
void CombatSharedPathT_ctor(void* path, void* a, void* b) throw();
void CombatSharedPathT_ctor_3(void* path, void* a, void* b) throw();
void CombatPathRequestFlight_ctor(void* request) throw();
void CombatPathingGoalPolicySearch_ctor(void* data, const void* other) throw();
void CombatPathingGoalPolicyFindAttackLocation_ctor(void* data, const void* other) throw();
void CombatPathRequestGeneric_ctor_3(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_4(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_5(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_6(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_7(void* request, const void* other) throw();
void CombatPathingGoalPolicyFollow_ctor(void* data, const void* other) throw();
void BSTArray_ctor_6(void* data, const void* other) throw();
void BSTArray_ctor_7(void* destination, const void* other) throw();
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
    static void Construct(CombatSharedPathT<CombatPath>* path, void* a, void* b) { CombatSharedPathT_ctor_3(path, a, b); }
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

// src: RTTI (CombatPathingGoalPolicyFlankDistant)
class CombatPathingGoalPolicyFlankDistant {
public:
    void* owner;
    float x;
    float y;
    float z;
    float minDistance;
    float maxDistance;
    float angle;
    float weight;
    CombatPathingGoalPolicyFlankDistant(const CombatPathingGoalPolicyFlankDistant& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), minDistance(other.minDistance),
          maxDistance(other.maxDistance), angle(other.angle), weight(other.weight) {}
};

// src: RTTI (CombatPathingGoalPolicyWithdraw)
class CombatPathingGoalPolicyWithdraw {
public:
    void* owner;
    float x;
    float y;
    float z;
    float minDistance;
    float maxDistance;
    float angle;
    float weight;
    CombatPathingGoalPolicyWithdraw(const CombatPathingGoalPolicyWithdraw& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), minDistance(other.minDistance),
          maxDistance(other.maxDistance), angle(other.angle), weight(other.weight) {}
};

// src: RTTI (CombatPathingSearchPolicyWithdraw)
class CombatPathingSearchPolicyWithdraw {
public:
    void* a;
    void* b;
    void* c;
    void* d;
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
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_3(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, ...>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[12];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_4(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_5(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_6(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_7(this, &other); }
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
    CombatPathGoalList(const CombatPathGoalList& other) { BSTArray_ctor_6(this, &other); }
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
    CombatPathDestinationLocations(const CombatPathDestinationLocations& other) { BSTArray_ctor_7(this, &other); }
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
template CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw>, CombatPathDestinationLocation>::CombatPathT(void*, const CombatPathRequestGeneric<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw>*, const CombatPathDestinationLocation*, void*);
}   // namespace f4m_14085fa40

// @f4 0x14085fbd0
// CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyCharge,CombatPathingSearchPolicyCharge>,CombatPathDestinationActor>::CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathin   combatpath.h:256
namespace f4m_14085fbe0 {
// src: RTTI (all class names below)
class CombatPathingGoalPolicyCharge;
class CombatPathingSearchPolicyCharge;

class CombatPath;
void* CombatPath_ctor(CombatPath* path, void* owner, void* pathingData) throw();

class __declspec(novtable) CombatPath
{
public:
    CombatPath(void* owner, void* pathingData) { CombatPath_ctor(this, owner, pathingData); }
    virtual ~CombatPath();

    char data[0x38];
};

template <class GoalPolicy, class SearchPolicy> class CombatPathRequestGeneric;
void* CombatPathRequestGeneric_ctor(void* request, void* goal) throw();

template <class GoalPolicy, class SearchPolicy>
class CombatPathRequestGeneric
{
public:
    CombatPathRequestGeneric(void* goal) { CombatPathRequestGeneric_ctor(this, goal); }

    char data[0x30];
};

class NiPoint3
{
public:
    NiPoint3(const NiPoint3& src) : x(src.x), y(src.y), z(src.z) {}

    float x, y, z;
};

struct CombatPathDestination
{
    NiPoint3 location;   // 08
    void*    pCell;      // 18
    float    fRadius;    // 20
};

class CombatPathDestinationRef : public CombatPathDestination
{
public:
    virtual ~CombatPathDestinationRef();

    uint32_t refHandle;  // 28
    struct Offset
    {
        uint32_t x, y;
    } offset;            // 2C
};

class CombatPathDestinationActor : public CombatPathDestinationRef
{
public:
    virtual ~CombatPathDestinationActor();

    uint32_t actorHandle;  // 38
};

template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    CombatPathT(void* owner, void* goal, const Destination* destination, void* pathingData);
    virtual ~CombatPathT();
};

template <class Path, class Request, class Destination>
CombatPathT<Path, Request, Destination>::CombatPathT(void* owner, void* goal, const Destination* destination, void* pathingData)
    : Path(owner, pathingData), Request(goal), Destination(*destination)
{
}

template CombatPathT<CombatPath,
                     CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>,
                     CombatPathDestinationActor>::CombatPathT(void*, void*, const CombatPathDestinationActor*, void*);
}   // namespace f4m_14085fbe0

// @f4 0x14085fda0
// CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyWithdraw,CombatPathingSearchPolicyWithdraw>,CombatPathDestinationLocation>::CombatPathT<CombatPath,CombatPathRequestGeneric<Comba   combatpath.h:256
namespace f4m_14085fdb0 {
void CombatPath_ctor(void* path, void* a, void* b) throw();
void CombatCoveredPath_ctor(void* path, void* a, void* b) throw();
void CombatSharedPathT_ctor(void* path, void* a, void* b) throw();
void CombatSharedPathT_ctor_3(void* path, void* a, void* b) throw();
void CombatPathRequestFlight_ctor(void* request) throw();
void CombatPathingGoalPolicySearch_ctor(void* data, const void* other) throw();
void CombatPathingGoalPolicyFindAttackLocation_ctor(void* data, const void* other) throw();
void CombatPathRequestGeneric_ctor_3(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_4(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_5(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_6(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_7(void* request, const void* other) throw();
void CombatPathingGoalPolicyFollow_ctor(void* data, const void* other) throw();
void BSTArray_ctor_6(void* data, const void* other) throw();
void BSTArray_ctor_7(void* destination, const void* other) throw();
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
    static void Construct(CombatSharedPathT<CombatPath>* path, void* a, void* b) { CombatSharedPathT_ctor_3(path, a, b); }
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

// src: RTTI (CombatPathingGoalPolicyFlankDistant)
class CombatPathingGoalPolicyFlankDistant {
public:
    void* owner;
    float x;
    float y;
    float z;
    float minDistance;
    float maxDistance;
    float angle;
    float weight;
    CombatPathingGoalPolicyFlankDistant(const CombatPathingGoalPolicyFlankDistant& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), minDistance(other.minDistance),
          maxDistance(other.maxDistance), angle(other.angle), weight(other.weight) {}
};

// src: RTTI (CombatPathingGoalPolicyWithdraw)
class CombatPathingGoalPolicyWithdraw {
public:
    void* owner;
    float x;
    float y;
    float z;
    float minDistance;
    float maxDistance;
    float angle;
    float weight;
    CombatPathingGoalPolicyWithdraw(const CombatPathingGoalPolicyWithdraw& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), minDistance(other.minDistance),
          maxDistance(other.maxDistance), angle(other.angle), weight(other.weight) {}
};

// src: RTTI (CombatPathingSearchPolicyWithdraw)
class CombatPathingSearchPolicyWithdraw {
public:
    void* a;
    void* b;
    void* c;
    void* d;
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
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_3(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, ...>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[12];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_4(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_5(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_6(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_7(this, &other); }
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
    CombatPathGoalList(const CombatPathGoalList& other) { BSTArray_ctor_6(this, &other); }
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
    CombatPathDestinationLocations(const CombatPathDestinationLocations& other) { BSTArray_ctor_7(this, &other); }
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
template CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw>, CombatPathDestinationLocation>::CombatPathT(void*, const CombatPathRequestGeneric<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw>*, const CombatPathDestinationLocation*, void*);
}   // namespace f4m_14085fdb0

// @f4 0x140860210
// CombatSharedPathT<CombatCoveredPath>::CombatSharedPathT<CombatCoveredPath>   combatsharedpath.inl:61
namespace f4m_140860220 {
class BSTArrayHeapAllocator_FUN_141b10fd0 : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_FUN_141b10fd0() throw();
};

struct BSTArrayBase_FUN_141b10d00 : public BSTArrayBase
{
    BSTArrayBase_FUN_141b10d00() throw();
};

template <class T>
class BSTArray_140860220 : public BSTArrayHeapAllocator_FUN_141b10fd0, public BSTArrayBase_FUN_141b10d00
{
public:
    BSTArray_140860220() throw() {}
};

struct Wrap_140860220
{
    int64_t v;
};

struct Zeros_140860220
{
    Zeros_140860220() : f78(0), f80z(0), f88z(0), f90z(0), f98z(0) {}
    void* f78;
    void* f80z;
    void* f88z;
    void* f90z;
    void* f98z;
};

struct Range_140860220
{
    Range_140860220() : lo(0xff7fffff), hi(0xff7fffff) {}
    uint32_t lo;
    uint32_t hi;
};

struct Pair_140860220
{
    Pair_140860220() : p(0) {}
    union {
        void* p;
        struct { int a; int b; };
    };
};

class CombatCoveredPath
{
};

class CombatPathBase_FUN_1408ab4a0
{
public:
    CombatPathBase_FUN_1408ab4a0(void* a) throw();
    virtual void v0();
    char pad08[0x78 - 8];
};

template <class Path>
class CombatSharedPathT : public CombatPathBase_FUN_1408ab4a0
{
public:
    CombatSharedPathT(void* a, Wrap_140860220 c);
    virtual void v0();

    Zeros_140860220 z78;
    BSTArray_140860220<void*> array;  // 0xa0
    Pair_140860220 fb8;
    Range_140860220 rc0;
};

template <>
CombatSharedPathT<CombatCoveredPath>::CombatSharedPathT(void* a, Wrap_140860220 c)
    : CombatPathBase_FUN_1408ab4a0(a), z78(), fb8()
{
    fb8.b = (int)(c.v >> 32);
}
}   // namespace f4m_140860220

// @f4 0x140860340
// CombatSharedPathT<CombatPath>::CombatSharedPathT<CombatPath>   combatsharedpath.inl:61
namespace f4m_140860350 {
class BSTArrayHeapAllocator_FUN_141b10fd0 : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_FUN_141b10fd0() throw();
};

struct BSTArrayBase_FUN_141b10d00 : public BSTArrayBase
{
    BSTArrayBase_FUN_141b10d00() throw();
};

template <class T>
class BSTArray_140860350 : public BSTArrayHeapAllocator_FUN_141b10fd0, public BSTArrayBase_FUN_141b10d00
{
public:
    BSTArray_140860350() throw() {}
};

struct Wrap_140860350
{
    int64_t v;
};

struct Zeros_140860350
{
    Zeros_140860350() : f40(0), f48(0), f50(0), f58(0), f60(0) {}
    void* f40;
    void* f48;
    void* f50;
    void* f58;
    void* f60;
};

struct Range_140860350
{
    Range_140860350() : lo(0xff7fffff), hi(0xff7fffff) {}
    uint32_t lo;
    uint32_t hi;
};

struct Pair_140860350
{
    Pair_140860350() : p(0) {}
    union {
        void* p;
        struct { int a; int b; };
    };
};

class CombatPath
{
};

class CombatPathBase_FUN_1411d8e50
{
public:
    CombatPathBase_FUN_1411d8e50(void* a) throw();
    virtual void v0();
    char pad08[0x40 - 8];
};

template <class Path>
class CombatSharedPathT : public CombatPathBase_FUN_1411d8e50
{
public:
    CombatSharedPathT(void* a, Wrap_140860350 c);
    virtual void v0();

    Zeros_140860350 z40;
    BSTArray_140860350<void*> array;  // 0x68
    Pair_140860350 f80;
    Range_140860350 r88;
};

template <>
CombatSharedPathT<CombatPath>::CombatSharedPathT(void* a, Wrap_140860350 c)
    : CombatPathBase_FUN_1411d8e50(a), z40(), f80()
{
    f80.b = (int)(c.v >> 32);
}
}   // namespace f4m_140860350

// @f4 0x140860680
// AcquirePartnerLock::AcquirePartnerLock   combatsharedpath.inl:37
namespace f4m_140860690 {
// Actor; only the process data pointer at 0x328 is read here.
struct ActorData
{
    uint8_t unknown000[0x328];
    void* process;  // 0x328
};

// Reference handle (BSPointerHandle).
struct RefHandle
{
    uint32_t value;
};

void BSPointerHandleManagerInterface_GetSmartPointer_3(RefHandle* handle, ActorData** reference);

// A resolved handle: the looked-up reference and the actor it names.
struct ActorSlot
{
    ActorData* reference;
    ActorData* actor;  // 0x08

    void Resolve(const RefHandle& source)
    {
        RefHandle handle = source;
        reference = 0;
        BSPointerHandleManagerInterface_GetSmartPointer_3(&handle, &reference);
        actor = reference;
    }
};

struct ActorPair
{
    uint64_t unknown00;
    uint64_t unknown08;
    ActorSlot source;  // 0x10
    ActorSlot target;  // 0x20

    ActorPair* AcquirePartnerLock_ctor(const RefHandle& sourceHandle, const RefHandle& targetHandle, bool start);
};

void AcquirePartnerLock_Lock(ActorPair* pair);
void AcquirePartnerLock_Clear(ActorPair* pair);

// Constructor: resolves both handles; starts when asked and both actors are processed, otherwise resets.
ActorPair* ActorPair::AcquirePartnerLock_ctor(const RefHandle& sourceHandle, const RefHandle& targetHandle, bool start)
{
    unknown00 = 0;
    unknown08 = 0;
    source.Resolve(sourceHandle);
    target.Resolve(targetHandle);
    if (source.actor && target.actor && source.actor->process && target.actor->process)
    {
        if (start)
            AcquirePartnerLock_Lock(this);
    }
    else
    {
        AcquirePartnerLock_Clear(this);
    }
    return this;
}
}   // namespace f4m_140860690

// @f4 0x140860830
// CombatBehaviorChargePast::CombatBehaviorChargePast   combatbehaviorchargingmovement.h:244
namespace f4m_140860840 {
// src: RTTI CombatBehaviorChargePast; reasoned initialisation.
struct ActionPart { uint8_t unk00; };
void CombatBehaviorEventSink_ctor_2(ActionPart* part);

struct QueuedAction {
    uint8_t unk00;
    ActionPart part;
    uint8_t unk02[0x1e];
    volatile uint64_t first;   // 0x20
    volatile uint64_t second;  // 0x28
    uint8_t unk30;             // 0x30
    volatile uint8_t flag;     // 0x31
    volatile uint8_t set;      // 0x32
};

QueuedAction* CombatBehaviorChargePast_ctor(QueuedAction* self, bool front)
{
    CombatBehaviorEventSink_ctor_2(&self->part);
    uint64_t z = 0;
    self->first = z;
    self->second = z;
    self->flag = (uint8_t)front;
    self->set = 1;
    return self;
}
}   // namespace f4m_140860840

// @f4 0x140861270
// CombatProblematicTargets::CombatProblematicTargets
namespace f4m_140861280 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* CombatProblematicTargets_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140861280

// @f4 0x1408616d0
// BSScrapArray<BSTTuple<float,BSTTuple<unsigned int,bool> > >::~BSScrapArray<BSTTuple<float,BSTTuple<unsigned int,bool> > >
namespace f4m_1408616e0 {
struct BSTTupleFloatBSTTupleUintBool;  // BSTTuple<float,BSTTuple<uint,bool>>
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BSTTuple<float,BSTTuple<uint,bool>>, BSScrapArrayAllocator>
struct BSTTupleFloatBSTTupleUintBoolArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSTTupleFloatBSTTupleUintBoolArrayScrap::BSScrapArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_1408616e0

// @f4 0x140861940
// BSTArray<CombatProblematicTargets::Target,BSTArrayHeapAllocator>::~BSTArray<CombatProblematicTargets::Target,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140861950 {
struct CombatProblematicTargets_Target;  // CombatProblematicTargets::Target
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<CombatProblematicTargets::Target, BSTArrayHeapAllocator>
struct CombatProblematicTargets_TargetArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_8();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void CombatProblematicTargets_TargetArray::BSTArray_dtor_8()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140861950

// @f4 0x140862050
// CombatBehaviorEventSink<CombatBehaviorContextChargingMovement,CombatActorHitEvent const >::~CombatBehaviorEventSink<CombatBehaviorContextChargingMovement,CombatActorHitEvent const >   combatbehaviorflowcontrol.inl:349
namespace f4m_140862060 {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* CombatBehaviorController_pCurrentThread;  // this thread's current state object

class EventHandler;

// src: reasoned name. What the state object leads to: the event handler at +0x68.
struct ThreadStateOwner {
    char unk00[0x68];
    EventHandler* handler;  // 68
};

// src: reasoned name. The part of the state object holding the owner.
struct ThreadStateView158 {
    char unk000[0x158];
    ThreadStateOwner* owner;  // 158
};

// src: reasoned name. The part of the object before the one the caller holds (0x10 bytes).
struct EventObjectFront10 {
    char unk[0x10];
};

// src: reasoned name. The part of the object the caller holds.
struct EventObjectBack {
    char unk;
};

// src: reasoned name. The object the event is about, reached from the part the caller holds.
struct EventObject10 : public EventObjectFront10, public EventObjectBack {
};

// src: reasoned name. A handle to the object, built for the event.
struct EventObjectHandle {
    void* value;  // 00
    void* unk08;  // 08
};

EventObjectHandle* CombatPtr_ctor(EventObjectHandle* handle, ThreadState* state, void* object);  // makes the handle
void CombatEventSource_Unregister(EventHandler* handler, uint32_t event, EventObjectHandle* handle);  // sends the event

extern uint32_t CombatEventT_uiEventID_2;  // the event's id

// src: reasoned name (one instance of a template). Makes a handle to the whole object with the running thread's state
// and sends the event to that state's event handler.
void CombatBehaviorEventSink_dtor_2(EventObjectBack* part)
{
    ThreadState* state = CombatBehaviorController_pCurrentThread;
    EventObject10* object = static_cast<EventObject10*>(part);
    EventHandler* handler = reinterpret_cast<ThreadStateView158*>(state)->owner->handler;
    EventObjectHandle handle;
    CombatEventSource_Unregister(handler, CombatEventT_uiEventID_2, CombatPtr_ctor(&handle, state, object));
}
}   // namespace f4m_140862060

// @f4 0x1408620b0
// CombatBehaviorEventSink<CombatBehaviorContextChargingMovement,CombatMeleeAttackEvent const >::~CombatBehaviorEventSink<CombatBehaviorContextChargingMovement,CombatMeleeAttackEvent const >   combatbehaviorflowcontrol.inl:349
namespace f4m_1408620c0 {
struct WorkQueue;

struct WorkGroup {
    uint8_t groupState[0x68];
    WorkQueue* queue;
};

struct WorkContext {
    uint32_t firstIndex;
    uint8_t schedulerState[0x154];
    WorkGroup* group;
};

struct WorkRange {
    WorkContext* context;
    uint32_t index;
};

extern __declspec(thread) WorkContext* CombatBehaviorController_pCurrentThread;
extern uint32_t CombatEventT_uiEventID_3;
extern WorkRange* CombatPtr_ctor(WorkRange* range, WorkContext* context, uintptr_t index);
extern void CombatEventSource_Unregister(WorkQueue* queue, uint32_t category, const WorkRange* range);

void CombatBehaviorEventSink_dtor_3(uintptr_t handle) {
    WorkContext* context = CombatBehaviorController_pCurrentThread;
    const uintptr_t index = handle ? handle - 0x11 : 0;
    WorkQueue* queue = context->group->queue;
    WorkRange range;
    const WorkRange* packed = CombatPtr_ctor(&range, context, index);
    CombatEventSource_Unregister(queue, CombatEventT_uiEventID_3, packed);
}
}   // namespace f4m_1408620c0

// @f4 0x140862e60
// CombatSharedPathT<CombatPath>::~CombatSharedPathT<CombatPath>   combatsharedpath.inl:68
namespace f4m_140862e70 {
// src: PC_PDB_2019 0x140862e70
// CombatSharedPathT<CombatPath>::~CombatSharedPathT<CombatPath>

template<class T>
class __declspec(align(16)) NiPointer {
public:
    T* m_pObject;
    ~NiPointer() throw() {}
};

struct Handle { unsigned int bits; };

struct Vtbl {
    virtual void s0();
    virtual void s1();
};

extern "C" unsigned char DAT_142d0a248[];
extern "C" int DAT_145a5c828;
extern "C" int DAT_1438cce00;
extern "C" unsigned char DAT_1438cc980[];

extern "C" bool BSPointerHandleManagerInterface_GetSmartPointer_3(const Handle*, void*);
void BSTArrayHeapAllocator_Deallocate(void*);
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_dtor(void*);
extern "C" void BSPathingSolution_dtor(void*);
extern "C" void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);
extern "C" void CombatPath_dtor(void*);

void CombatSharedPathT_CombatPath_dtor(void* a0)
{
    void* v1022;
    {
        *(void**)a0 = (void*)DAT_142d0a248;
        Handle h;
        h.bits = *(int*)((char*)a0 + 0x10);
        NiPointer<void> spactor;
        spactor.m_pObject = 0;
        BSPointerHandleManagerInterface_GetSmartPointer_3(&h, &spactor);
        v1022 = spactor.m_pObject;
        if (v1022 != 0) {
            void* v1023 = *(void**)((char*)v1022 + 0x328);
            if (v1023 != 0) {
                int v1024 = DAT_145a5c828;
                void* v1025 = *(void**)((char*)v1023 + 0x58);
                *(int*)((char*)v1025 + 0x48) &= ~v1024;
            }
        }
    }
    void* v1027 = *(void**)((char*)a0 + 0x60);
    if (v1027 != 0) {
        int v1028 = *(int*)((char*)v1027 + 0x10);
        int v1030 = (*(int*)((char*)a0 + 0x14) == 6);
        *(int*)((char*)v1027 + 0x10) = (v1028 & 0x1fffffff) | ((v1030 + 2) << 29);
    }
    if (v1022 != 0) {
        void* v1036 = (char*)v1022 + 0x20;
        long v1039 = _InterlockedDecrement((long*)((char*)v1036 + 8));
        if ((v1039 & 0x3ff) == 0) {
            ((Vtbl*)v1036)->s1();
        }
    }
    if (*(void**)((char*)a0 + 0x68) != 0) {
        BSTArrayHeapAllocator_Deallocate((char*)a0 + 0x68);
        *(int*)((char*)a0 + 0x78) = 0;
    }
    BSTArrayBase_dtor((char*)a0 + 0x78);
    BSTArrayHeapAllocator_dtor((char*)a0 + 0x68);
    NiRefObject* v1096 = *(NiRefObject**)((char*)a0 + 0x60);
    if (v1096 != 0)
        v1096->DecRefCount();
    NiRefObject* v1111 = *(NiRefObject**)((char*)a0 + 0x58);
    if (v1111 != 0)
        v1111->DecRefCount();
    NiRefObject* v1126 = *(NiRefObject**)((char*)a0 + 0x50);
    if (v1126 != 0)
        v1126->DecRefCount();
    NiRefObject* v1141 = *(NiRefObject**)((char*)a0 + 0x48);
    if (v1141 != 0)
        v1141->DecRefCount();
    void* v1156 = *(void**)((char*)a0 + 0x40);
    if (v1156 != 0) {
        if (_InterlockedDecrement((long*)v1156) == 0) {
            BSPathingSolution_dtor(v1156);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(DAT_1438cc980, v1156, 0);
        }
    }
    CombatPath_dtor(a0);
}
}   // namespace f4m_140862e70

// @f4 0x1408631d0
// AcquirePartnerLock::~AcquirePartnerLock
namespace f4m_1408631e0 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

inline void UnlockSpinLock(BSSpinLock* lock) {
    uint32_t count = lock->lockCount;
    uint32_t newCount = count - 1;
    if (newCount == 0) {
        lock->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock->lockCount, newCount, count);
    } else {
        _InterlockedDecrement((long*)&lock->lockCount);
    }
}

// Holds a spin lock for a scope.  src: modding community (BSAutoLock)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock* lock) : lock(lock) {
        if (lock) {
            BSSpinLock_Lock(lock, 0);
        }
    }
    ~BSAutoLock() {
        if (lock) {
            UnlockSpinLock(lock);
        }
    }

    BSSpinLock* lock;
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    __forceinline void DecRefHandle() {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    volatile long refCount;
};

struct TESObjectREFR {
    uint8_t unk00[0x1a];
    uint8_t formType;
    uint8_t unk1b[5];
    BSHandleRefObject handleRef;
};

struct LockedRefs {
    void AcquirePartnerLock_dtor();

    BSSpinLock* outer;
    BSSpinLock* inner;
    TESObjectREFR* first;
    uint64_t unk18;
    TESObjectREFR* second;
};

// Drops both references and releases the held locks.
void LockedRefs::AcquirePartnerLock_dtor() {
    if (second) {
        second->handleRef.DecRefHandle();
    }
    if (first) {
        first->handleRef.DecRefHandle();
    }
    if (outer && inner) {
        UnlockSpinLock(inner);
        BSSpinLock_Lock(outer, 0);
        outer = 0;
        inner = 0;
    }
}
}   // namespace f4m_1408631e0

// @f4 0x140863b20
// CombatPathingSolution::~CombatPathingSolution
namespace f4m_140863b30 {
struct OwnedObject;
struct Request_14086af10;

// Allocator instance used for the block and the lock word that guards it.
extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;

// Intrusive reference count of the block released below.
struct RefCountedBlock
{
    volatile long refCount;
};
void BSPathingSolution_dtor(Request_14086af10*);
void MemoryManager_UpdateInitState(uint64_t*,int*);
void MemoryManager_Deallocate(uint64_t*,OwnedObject*,int);

// Drops the count of the held block; the last owner runs its finaliser and
// hands the block to the default allocator.
void CombatPathingSolution_dtor(RefCountedBlock** slot)
{
    RefCountedBlock* object = *slot;
    if (object == nullptr)
        return;

    if (_InterlockedDecrement(&object->refCount) != 0)
        return;

    BSPathingSolution_dtor((Request_14086af10*)object);

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState((uint64_t*)&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate((uint64_t*)&DAT_1438cc980, (OwnedObject*)object, false);
}
}   // namespace f4m_140863b30

// @f4 0x140863b80
// CombatProblematicTargets::~CombatProblematicTargets
namespace f4m_140863b90 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void CombatProblematicTargets_dtor(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_140863b90

// @f4 0x140863f60
// NiPointer<CombatPath>::operator=   nismartpointer.h:143
namespace f4m_140863f70 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_op_assign_7(OwnedRef** destination, OwnedRef* const* source) {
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
}   // namespace f4m_140863f70

// @f4 0x140869880
// AStarSearch<CombatNavmeshSearchNode,BSFastNavmeshEdgeHandle,3>::AddNode   astarsearch.h:338
namespace f4m_140869890 {
struct BSNavmeshTriangleHandle {
    void *pNavmesh;
    unsigned short usTriangle;
};

class CombatNavmeshSearchNode {
public:
    BSNavmeshTriangleHandle triangle;
    NiPoint3 position;
    unsigned positionState;
    float distance;
    unsigned short edge;
    unsigned char depth, flags;
};

struct BSFastNavmeshEdgeHandle {
    BSNavmeshTriangleHandle triangle;
    unsigned edge;
};

template <class Location, class Edge>
class AStarNode {
public:
    float fCost;
    float fHeuristic;
    Location NodeData;
    Edge EdgeData;
    unsigned __int64 uiKey;
    AStarNode *pParent;
    AStarNode **ppPrev;
    AStarNode *pNext;

    void Unlink() {
        if (ppPrev)
            *ppPrev = pNext;
        if (pNext)
            pNext->ppPrev = ppPrev;
        ppPrev = 0;
        pNext = 0;
    }
};

struct BSTObjectArenaHeapAlloc {
};

template <class T, class Alloc, unsigned int N>
class BSTObjectArena {
public:
    template <class U> T *Allocate(const U &arU);

    char arenaData[0x38];
};

template <class Location, class Edge, int N>
class AStarNodeHeap : public BSTObjectArena<AStarNode<Location, Edge>, BSTObjectArenaHeapAlloc, N> {
};

template <class Key, class Value, class Entry, class Alloc, int NodeSize, int Flags>
class BSTBTreePolicy {
public:
    struct Node {
        Entry Entries[84];
        Node *pChildren[85];
        unsigned int uiCount;
    };

    bool GetAtImpl(const Key &akKey, Value &arValue) const {
        Node *pNode = pRoot;
        while (pNode) {
            unsigned int uiCount = pNode->uiCount;
            unsigned int uiLow = 0;
            unsigned int uiHigh = uiCount;
            while (uiLow < uiHigh) {
                unsigned int uiMid = (uiLow + uiHigh) >> 1;
                if (akKey <= pNode->Entries[uiMid].key)
                    uiHigh = uiMid;
                else
                    uiLow = uiMid + 1;
            }
            if (uiHigh < uiCount && pNode->Entries[uiHigh].key == akKey) {
                arValue = pNode->Entries[uiHigh].value;
                return true;
            }
            pNode = pNode->pChildren[uiHigh];
        }
        return false;
    }
    bool SetAtImpl(const Key &akKey, const Value &arValue);

    void *pAllocator;
    Node *pRoot;
    unsigned int uiSize;
};

template <class Key, class Value, class Entry, class Alloc, int NodeSize, int Flags>
class BSTBTree {
public:
    bool Find(const Key &akKey, Value &arValue) const { return Policy.GetAtImpl(akKey, arValue); }

    void *pArena;
    BSTBTreePolicy<Key, Value, Entry, Alloc, NodeSize, Flags> Policy;
};

template <class Location, class Edge>
class AStarQueue {
public:
    void AddNode(AStarNode<Location, Edge> *apNode);

    char queueData[0xa8];
};

class AStarSearchBase {
public:
    void *pSearchBase;
};

template <class Location, class Edge, int N>
class AStarSearch : public AStarSearchBase {
public:
    struct MapEntry {
        unsigned __int64 key;
        AStarNode<Location, Edge> *value;
    };

    virtual ~AStarSearch();
    AStarNode<Location, Edge> *AddNode(unsigned __int64 aiKey, const Location &aNodeData, float afCost, float afHeuristic);

    enum NodeResult { Added, Improved, Rejected };

    AStarNodeHeap<Location, Edge, 512> NodeHeap;
    BSTBTree<unsigned __int64, AStarNode<Location, Edge> *, MapEntry, BSTObjectArenaHeapAlloc, 2048, 0> AStarNodeMap;
    AStarQueue<Location, Edge> SearchQueue;
};

template <>
// src: PC_PDB_2019 0x140869890
AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> *
AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::AddNode(unsigned __int64 aiKey, const CombatNavmeshSearchNode &aNodeData, float afCost, float afHeuristic)
{
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> *pastarNode = 0;
    auto &queue = SearchQueue;
    auto &policy = AStarNodeMap.Policy;
    unsigned __int64 key = aiKey;
    NodeResult result;
    if (AStarNodeMap.Find(key, pastarNode)) {
        if (afCost >= pastarNode->fCost) {
            result = Rejected;
        } else {
            pastarNode->Unlink();
            pastarNode->fCost = afCost;
            result = Improved;
        }
    } else {
        pastarNode = NodeHeap.Allocate(aNodeData);
        pastarNode->uiKey = key;
        pastarNode->fCost = afCost;
        policy.SetAtImpl(key, pastarNode);
        result = Added;
    }
    switch (result) {
    case Added:
        pastarNode->fHeuristic = afHeuristic;
        queue.AddNode(pastarNode);
        break;
    case Improved:
        break;
    default:
        pastarNode = 0;
    }
    return pastarNode;
}
}   // namespace f4m_140869890

// @f4 0x14086a6f0
// BSTArray<CombatProblematicTargets::Target,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14086a700 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_5(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_14086a700

// @f4 0x14086a730
// CombatState::AddUnreachableTarget   combatstate.h:172
namespace f4m_14086a740 {
void CombatState_ModifyUnreachableTargetDistance(unsigned __int64, unsigned int, unsigned __int64, float, unsigned char);

void CombatState_AddUnreachableTarget(unsigned __int64 auiArg0, unsigned __int64 auiArg1, float afArg2)
{
	CombatState_ModifyUnreachableTargetDistance(auiArg0, 0, auiArg1, afArg2, 1);
}
}   // namespace f4m_14086a740

// @f4 0x14086a750
// CombatState::AddUnreachableTarget   combatstate.h:173
namespace f4m_14086a760 {
void CombatState_ModifyUnreachableTargetDistance(void* first, void* second, void* third, void* fourth, uint8_t fifth);

void CombatState_AddUnreachableTarget_2(void* first, void* second, void* third, void* fourth)
{
    CombatState_ModifyUnreachableTargetDistance(first, second, third, fourth, 1);
}
}   // namespace f4m_14086a760

// @f4 0x14086a9a0
// CombatSharedPathT<CombatCoveredPath>::BeginPath   combatsharedpath.inl:161
namespace f4m_14086a9b0 {
class BSHandleRefObject : public NiRefObject {
public:
  void Release() throw() {
    long count = _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if (!(count & 0x3ff))
      DeleteThis();
  }
};
class CombatBlackboard {
public:
  char sharedData[0x48];
  unsigned flags;
};
class CombatController {
public:
  char controllerState[0x58];
  CombatBlackboard *pCombatBlackboard;
};
class Actor : public TESForm, public BSHandleRefObject {
public:
  char actorData[0x328 - 0x30];
  CombatController *pCombatController;
};
struct ActorHandle {
  unsigned value;
  ActorHandle(unsigned v) : value(v) {}
  ActorHandle(const ActorHandle &h) : value(h.value) {}
  operator unsigned() const { return value; }
};
extern const ActorHandle BSUntypedPointerHandle_hNull;
extern bool BSPointerHandleManagerInterface_GetSmartPointer_3(unsigned &, Actor *&) throw();
struct ActorRef {
  Actor *held;
  Actor *actor;
  inline void clear() throw() {
    actor = 0;
    if (held) {
      Actor *old = held;
      held = 0;
      old->Release();
    }
  }
  inline ActorRef(ActorHandle h) : held(0) {
    BSPointerHandleManagerInterface_GetSmartPointer_3(h.value, held);
    actor = held;
  }
};
struct AcquirePartnerLock {
  BSSpinLock *actorLock, *partnerLock;
  ActorRef spActor, spPartner;
  bool Lock() throw();
  inline AcquirePartnerLock(ActorHandle attacker, ActorHandle partner) throw()
      : actorLock(0), partnerLock(0), spActor(attacker), spPartner(partner) {}
  void Restore() throw() {
    partnerLock->Unlock();
    actorLock->Lock();
    actorLock = 0;
    partnerLock = 0;
  }
  void Release() throw();
};

extern void AcquirePartnerLock_dtor(AcquirePartnerLock *) throw();
inline void AcquirePartnerLock::Release() throw() { AcquirePartnerLock_dtor(this); }

class CombatPath : public NiRefObject {
public:
  ActorHandle hActor;
  enum STATE { RUNNING = 2, FAILED = 6, STOPPING = 7, STOPPED = 8 };
  STATE eState;
  char requestData[0x40 - 0x18];

protected:
  void SetState(STATE) throw();
};
class CombatCoveredPath : public CombatPath {
protected:
  char coveredPathState[0x78 - 0x40];
  void Repath() throw();
};
class CombatMovementRequest {
public:
  char header[16];
  int flags;
};
extern bool CombatSharedPath_SendMovementRequest(Actor &, CombatMovementRequest *) throw();
extern unsigned DAT_145a5c828;
template <class Base> class CombatSharedPathT : public Base {
public:
  void *spPath;
  CombatPath *spMeetPartnerPath, *spPartnerPath, *spPartnerFollowPath;
  CombatMovementRequest *spMovementRequest;
  struct PartnerList : BSTArrayHeapAllocator, BSTArrayBase {
  } PartnerArray;
  typename Base::STATE eInternalState;
  int InternalFlags;
  bool testFlag(unsigned n) const { return (unsigned(InternalFlags) >> n) & 1; }
  const ActorHandle &partner() const {
    return PartnerArray.size ? static_cast<ActorHandle *>(PartnerArray.data)[0]
                             : BSUntypedPointerHandle_hNull;
  }

protected:
  bool StartQueuedPath() throw();
  void ClearCurrentPartner() throw();
  void BeginPath();
};
template <>
// src: PC_PDB_2019 0x14086a9b0
void CombatSharedPathT<CombatCoveredPath>::BeginPath() {
  if (!spMovementRequest && eInternalState != RUNNING && testFlag(2)) {
    SetState(FAILED);
    eInternalState = FAILED;
    return;
  }
  if (eState == STOPPING) {
    SetState(STOPPED);
    eInternalState = STOPPED;
    return;
  }
  if (spMovementRequest && eInternalState != RUNNING) {
    SetState(RUNNING);
    eInternalState = STOPPED;
    AcquirePartnerLock partnerLock(hActor, partner());
    bool valid = partnerLock.spActor.actor && partnerLock.spPartner.actor &&
                 partnerLock.spActor.actor->pCombatController &&
                 partnerLock.spPartner.actor->pCombatController;
    if (valid) {
      partnerLock.Lock();
      Actor *actor = partnerLock.spActor.actor;
      if (actor && partnerLock.spPartner.actor &&
          CombatSharedPath_SendMovementRequest(*partnerLock.spPartner.actor, spMovementRequest)) {
        if (partnerLock.actorLock && partnerLock.partnerLock) {
          partnerLock.Restore();
          actor = partnerLock.spActor.actor;
        }
        actor->pCombatController->pCombatBlackboard->flags |= DAT_145a5c828;
        CombatPath *old = spPartnerFollowPath;
        if (old) {
          spPartnerFollowPath = 0;
          old->DecRefCount();
        }
        if (((spMovementRequest->flags >> 29) & 7) == 4 && !StartQueuedPath())
          ClearCurrentPartner();
      } else
        ClearCurrentPartner();
    } else {
      partnerLock.spPartner.clear();
      partnerLock.spActor.clear();
      ClearCurrentPartner();
    }
    partnerLock.Release();
  } else if (!StartQueuedPath() && eState != FAILED)
    Repath();
}
}   // namespace f4m_14086a9b0

// @f4 0x14086aee0
// BSRandom::Bool   bsrandom.h:55
namespace f4m_14086aef0 {
// src: reasoned name. An object whose 32-bit position is valid below 0x7fffffff.
class PositionedValue {
public:
    uint32_t BSRandom_UnsignedInt();  // the position
    bool BSRandom_Bool();
};

// Whether the position is valid.
bool PositionedValue::BSRandom_Bool()
{
    return BSRandom_UnsignedInt() < 0x7fffffff;
}
}   // namespace f4m_14086aef0

// @f4 0x14086bae0
// AStarSearch<CombatNavmeshSearchNode,BSFastNavmeshEdgeHandle,3>::BuildPathStart   astarsearch.h:502
namespace f4m_14086baf0 {
// addr: 0x1407881e0
// src: public PC_PDB_2019 0x1407881e0
// AStarSearch<BSFastNavmeshTriLocation,void *,3>::BuildPathStart

struct AStarNode_1407881e0 {
    char pad00[0x58];
    void* prev;
    AStarNode_1407881e0* next;
};

struct AStarSearch_1407881e0 {
    char pad00[0x70];
    AStarNode_1407881e0* buckets[20];
    AStarNode_1407881e0* current;
    AStarNode_1407881e0* start;
};

void AStarSearch_BuildPathStart(AStarSearch_1407881e0* self) {
    if (self->start) return;
    AStarNode_1407881e0* e = 0;
    AStarNode_1407881e0** p = self->buckets;
    for (unsigned int i = 0; i < 20; ++i, ++p) {
        if (*p) {
            e = *p;
            if ((*p)->next) {
                (*p)->next->prev = p;
                *p = (*p)->next;
            } else {
                *p = 0;
            }
            e->prev = 0;
            e->next = 0;
            break;
        }
    }
    self->start = e;
    self->current = e;
}
}   // namespace f4m_14086baf0

// @f4 0x14086c250
// CombatPathUtilities::CheckLocationNearPath   combatpathutilities.h:86
namespace f4m_14086c260 {
// A two-float result written back by the check.
struct Vec2 {
    float x;
    float y;
};

// A second result the callee writes alongside it.
struct Out2 {
    unsigned char pad00[0x10];
};

// A scoped helper the call constructs and destroys around the check.
struct Temp {
    unsigned char pad00[0x30];  // +0x00
};

void BSPathingLocation_ctor(Temp* temp);
void BSPathingLocation_dtor(Temp* temp);
bool CombatPathUtilities_CheckLocationNearPath(void* a1, Temp* temp, float pos, Out2* out2);

// Builds the scoped helper, runs the position check through it, and reports whether the
// check succeeded, tearing the helper down either way.
bool CombatPathUtilities_CheckLocationNearPath_2(void* a1, void* a2, float pos) {
    Temp temp;
    BSPathingLocation_ctor(&temp);
    Out2 out2;
    bool result = CombatPathUtilities_CheckLocationNearPath(a1, &temp, pos, &out2);
    BSPathingLocation_dtor(&temp);
    return result;
}
}   // namespace f4m_14086c260

// @f4 0x14086c2a0
// CombatPathUtilities::CheckLocationNearPath   combatpathutilities.h:87
namespace f4m_14086c2b0 {
struct Query {
    char data[0x30];
    void BSPathingLocation_ctor(void* src) throw();
    void BSPathingLocation_dtor() throw();
};
bool CombatPathUtilities_CheckLocationNearPath(void*, Query*, float, void*) throw();
bool CombatPathUtilities_CheckLocationNearPath_3(void* obj, void* src, float radius, void* out) {
    Query q;
    q.BSPathingLocation_ctor(src);
    bool r = CombatPathUtilities_CheckLocationNearPath(obj, &q, radius, out);
    q.BSPathingLocation_dtor();
    return r;
}
}   // namespace f4m_14086c2b0

// @f4 0x14086c580
// BSTArray<CombatProblematicTargets::Target,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_14086c590 {
struct CombatProblematicTargets_Target;  // CombatProblematicTargets::Target

// BSTArray<CombatProblematicTargets::Target, BSTArrayHeapAllocator>
struct CombatProblematicTargets_TargetArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void CombatProblematicTargets_TargetArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14086c590

// @f4 0x14086c5d0
// BSTHashMapBase<BSTHashMapTraits<unsigned __int64,AStarNode<CombatNavmeshSearchNode,BSFastNavmeshEdgeHandle> *,BSTBTreePolicy<unsigned __int64,AStarNode<CombatNavmeshSearchNode,BSFastNavmeshEdgeHandle>   bsthashmap.h:283
namespace f4m_14086c5e0 {
struct PoolBlock
{
    uint8_t unknown000[0x540];
    PoolBlock* next;
};

struct PoolRoot
{
    uint8_t unknown000[0x8];
};

struct BlockPool
{
    uint32_t count;
    uint8_t unknown004[0x4];
    PoolRoot root;
    PoolBlock* blocks;
};

struct Outer
{
    uint8_t unknown000[0x8];
    BlockPool pool;
};

void BSTBTreePolicy_ClearNode(BlockPool* pool, PoolRoot* root, uint32_t* scratch, bool release);
void BSTObjectArenaHeapAlloc_Deallocate(BlockPool* pool, PoolBlock* block);

void BSTHashMapBase_Clear(Outer* object, bool release)
{
    BlockPool* pool = &object->pool;
    uint32_t scratch;
    BSTBTreePolicy_ClearNode(pool, &pool->root, &scratch, release);
    if (release)
    {
        PoolBlock* block = pool->blocks;
        if (block)
        {
            do
            {
                PoolBlock* freed = block;
                block = block->next;
                BSTObjectArenaHeapAlloc_Deallocate(pool, freed);
            } while (block);
        }
    }
    pool->count = 0;
}
}   // namespace f4m_14086c5e0

// @f4 0x14086c760
// AcquirePartnerLock::Clear   combatsharedpath.inl:40
namespace f4m_14086c770 {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    __forceinline void IncRefHandle() {
        _InterlockedIncrement(&refCount);
    }
    __forceinline void DecRefHandle() {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    volatile long refCount;
};

struct TESObjectREFR {
    uint8_t unk00[0x20];
    BSHandleRefObject handleRef;
};

struct RefPointer {
    __forceinline void Reset() {
        TESObjectREFR* old = object;
        if (old) {
            object = 0;
            old->handleRef.DecRefHandle();
        }
    }
    __forceinline RefPointer& operator=(TESObjectREFR* other) {
        TESObjectREFR* old = object;
        if (old != other) {
            if (other) {
                other->handleRef.IncRefHandle();
            }
            object = other;
            if (old) {
                old->handleRef.DecRefHandle();
            }
        }
        return *this;
    }

    TESObjectREFR* object;
};

struct TargetTracker {
    void AcquirePartnerLock_Clear();

    uint8_t unk00[0x10];
    RefPointer current;
    TESObjectREFR* previous;
    RefPointer pending;
    TESObjectREFR* next;
};

// Clears the pending target and makes next current.
void TargetTracker::AcquirePartnerLock_Clear() {
    next = 0;
    pending.Reset();
    previous = next;
    current = next;
}
}   // namespace f4m_14086c770

// @f4 0x14086c810
// CombatSharedPathT<CombatCoveredPath>::ClearCurrentPartner   combatsharedpath.inl:435
namespace f4m_14086c820 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x80];
    Object2* m80; // +0x80
    Object3* m88; // +0x88
    Object4* m90; // +0x90
    Object5* m98; // +0x98
    void* ma0; // +0xa0
    uint8_t pada8[0x8];
    int mb0; // +0xb0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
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

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


void BSTArrayBase_MoveItems(void*, void*, int, int, int, int);

void CombatSharedPathT_ClearCurrentPartner(Object* apArg1)
{
    if (apArg1->m80 != 0)
    {
        Object2* value = apArg1->m80;
        apArg1->m80 = 0;
        long count0 = _InterlockedDecrement((long*)&value->m8);
        if (count0 == 0)
        {
            value->vf1();
        }
    }
    if (apArg1->m88 != 0)
    {
        Object3* value2 = apArg1->m88;
        apArg1->m88 = 0;
        if (_InterlockedDecrement((long*)&value2->m8) == 0)
        {
            value2->vf1();
        }
    }
    if (apArg1->m90 != 0)
    {
        Object4* value3 = apArg1->m90;
        apArg1->m90 = 0;
        if (_InterlockedDecrement((long*)&value3->m8) == 0)
        {
            value3->vf1();
        }
    }
    if (apArg1->m98 != 0)
    {
        Object5* value4 = apArg1->m98;
        apArg1->m98 = 0;
        if (_InterlockedDecrement((long*)&value4->m8) == 0)
        {
            value4->vf1();
        }
    }
    if (apArg1->mb0 == 1)
    {
        if (apArg1->ma0 == 0)
        {
            return;
        }
        apArg1->mb0 = 0;
        return;
    }
    BSTArrayBase_MoveItems(&apArg1->mb0, apArg1->ma0, 0, 1, apArg1->mb0 - 1, 4);
    --apArg1->mb0;
}
}   // namespace f4m_14086c820

// @f4 0x14086c910
// CombatSharedPathT<CombatPath>::ClearCurrentPartner   combatsharedpath.inl:435
namespace f4m_14086c920 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x48];
    Object2* m48; // +0x48
    Object3* m50; // +0x50
    Object4* m58; // +0x58
    Object5* m60; // +0x60
    void* m68; // +0x68
    uint8_t pad70[0x8];
    int m78; // +0x78
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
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

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


void BSTArrayBase_MoveItems(void*, void*, int, int, int, int);

void CombatSharedPathT_ClearCurrentPartner_2(Object* apArg1)
{
    if (apArg1->m48 != 0)
    {
        Object2* value = apArg1->m48;
        apArg1->m48 = 0;
        long count0 = _InterlockedDecrement((long*)&value->m8);
        if (count0 == 0)
        {
            value->vf1();
        }
    }
    if (apArg1->m50 != 0)
    {
        Object3* value2 = apArg1->m50;
        apArg1->m50 = 0;
        if (_InterlockedDecrement((long*)&value2->m8) == 0)
        {
            value2->vf1();
        }
    }
    if (apArg1->m58 != 0)
    {
        Object4* value3 = apArg1->m58;
        apArg1->m58 = 0;
        if (_InterlockedDecrement((long*)&value3->m8) == 0)
        {
            value3->vf1();
        }
    }
    if (apArg1->m60 != 0)
    {
        Object5* value4 = apArg1->m60;
        apArg1->m60 = 0;
        if (_InterlockedDecrement((long*)&value4->m8) == 0)
        {
            value4->vf1();
        }
    }
    if (apArg1->m78 == 1)
    {
        if (apArg1->m68 == 0)
        {
            return;
        }
        apArg1->m78 = 0;
        return;
    }
    BSTArrayBase_MoveItems(&apArg1->m78, apArg1->m68, 0, 1, apArg1->m78 - 1, 4);
    --apArg1->m78;
}
}   // namespace f4m_14086c920

// @f4 0x14086cad0
// AStarSearch<CombatNavmeshSearchNode,BSFastNavmeshEdgeHandle,3>::ClearSearchNodes   astarsearch.h:208
namespace f4m_14086cae0 {
// src: PC_PDB_2019 (class keys and template arguments); only what this function needs
class CombatNavmeshSearchNode;
struct BSFastNavmeshEdgeHandle;
// The heap behind an object arena: hands back blocks.
struct BSTObjectArenaHeapAlloc
{
    void Deallocate(void* apBlock) const;
};

template <class T, class E>
class AStarNode;

// The open list of an A* search.  src: PC_PDB_2019 (name, 0xa8 bytes)
template <class T, class E>
class AStarQueue {
public:
    void Clear() { memset(apBuckets, 0, sizeof(apBuckets)); }

    void* pUnknown00;                     // 0x00
    AStarNode<T, E>* apBuckets[20];       // 0x08
};

// The policy of a B-tree with K keys per node.  src: PC_PDB_2019 (name and template arguments)
template <class K, class V, class E, class A, unsigned int SIZE, unsigned int FLAGS>
class BSTBTreePolicy : public A {
public:
    struct Node {
        E aEntries[84];                   // 0x000
        Node* apChildren[85];             // 0x540 (children[0] links free nodes)
        unsigned int uiNumKeys;           // 0x7e8
    };
    struct NoOpFunctor {
        void operator()(E&) const {}
    };

    // Empties the tree; its nodes stay on the free list for the next search.
    __forceinline void Clear()
    {
        NoOpFunctor kFunctor;
        ClearNode(&pRoot, kFunctor, false);
        uiCount = 0;
        pRoot = 0;
    }

private:
    // Empties the subtree under *appNode: frees its nodes (abDeallocate) or keeps them on the free list, and nulls
    // the link.
    template <class F>
    void ClearNode(Node** appNode, F& arFunctor, bool abDeallocate)
    {
        Node* pNode = *appNode;
        if (pNode)
        {
            unsigned int uiKeys = pNode->uiNumKeys;
            if (uiKeys)
            {
                Node** ppChild = pNode->apChildren;
                E* pEntry = pNode->aEntries;
                unsigned int uiLeft = uiKeys;
                do
                {
                    ClearNode(ppChild, arFunctor, abDeallocate);
                    arFunctor(*pEntry);
                    ++ppChild;
                    ++pEntry;
                } while (--uiLeft);
                ClearNode(ppChild, arFunctor, abDeallocate);
            }
            if (abDeallocate)
            {
                this->Deallocate(pNode);
                uiFreeEntries -= 84;
            }
            else
            {
                pNode->apChildren[0] = pFreeNodes;
                pNode->uiNumKeys = 0;
                pFreeNodes = pNode;
            }
            *appNode = 0;
        }
    }

    unsigned int uiCount;                 // 0x00
    unsigned int uiFreeEntries;           // 0x04 (name reasoned: drops by a node's entry count when a node is freed)
    Node* pRoot;                          // 0x08
    Node* pFreeNodes;                     // 0x10
};

// The arena the tree's nodes come from (0x08 bytes here; reasoned).
class BSTBTreeArena {
public:
    void* pArena;                         // 0x00
};

template <class K, class V, class E, class A, unsigned int SIZE, unsigned int FLAGS>
class BSTBTree : public BSTBTreeArena, public BSTBTreePolicy<K, V, E, A, SIZE, FLAGS> {
};

class AStarSearchBase {
public:
    void* pUnknown00;
};

// src: PC_PDB_2019 (layout)
template <class T, class E, unsigned int N>
class AStarSearch : public AStarSearchBase {
public:
    struct MapEntry {
        unsigned __int64 uiKey;
        AStarNode<T, E>* pNode;
    };

    virtual ~AStarSearch();
    void ClearSearchNodes();

    char acNodeHeap[0x48 - 0x10];                                                                    // 0x10 NodeHeap
    BSTBTree<unsigned __int64, AStarNode<T, E>*, MapEntry, BSTObjectArenaHeapAlloc, 2048, 0> AStarNodeMap;   // 0x48
    AStarQueue<T, E> SearchQueue;                                                                    // 0x68
};

// Forgets every node of the last search.  src: PC_PDB_2019 0x14086cae0
template <class T, class E, unsigned int N>
void AStarSearch<T, E, N>::ClearSearchNodes()
{
    SearchQueue.Clear();
    AStarNodeMap.Clear();
}

template void AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::ClearSearchNodes();
}   // namespace f4m_14086cae0

// @f4 0x14086cdf0
// BSPathingSolution::ComputeApproxLocationForDistance   bspathingsolution.h:175
namespace f4m_14086ce00 {
// src: reasoned name. An empty tag; its address is handed on.
struct EmptyTag {
};

void BSPathingSolution_ComputeApproxLocationForDistance(void* target, float from, float to, EmptyTag* tag, void* extra);  // the general form

// src: reasoned name (one instance of a template; with an empty tag). Runs the general form from
// zero to the value.
void BSPathingSolution_ComputeApproxLocationForDistance_2(void* target, float value, void* extra)
{
    EmptyTag tag;
    BSPathingSolution_ComputeApproxLocationForDistance(target, 0.0f, value, &tag, extra);
}
}   // namespace f4m_14086ce00

// @f4 0x14086ce10
// BSTArray<CombatProblematicTargets::Target,BSTArrayHeapAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_14086ce20 {
class TESObjectREFR;
template<unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned handle;
};

template<class T, class Handle>
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

extern ObjectRefHandle BSUntypedPointerHandle_hNull;
extern float DAT_14371ffd0;

class CombatProblematicTargets {
public:
    class Target {
        ObjectRefHandle target;
        float time;
    public:
        Target(ObjectRefHandle handle = BSUntypedPointerHandle_hNull) : target(handle), time(DAT_14371ffd0) {}
    };
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x14086ce20
void BSTArray<CombatProblematicTargets::Target, BSTArrayHeapAllocator>::ConstructDefaultItems(
    unsigned aiStartIndex, unsigned aiCount)
{
    CombatProblematicTargets::Target* next = static_cast<CombatProblematicTargets::Target*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) CombatProblematicTargets::Target;
}
}   // namespace f4m_14086ce20

// @f4 0x14086cfb0
// CombatPathingRequestGeneric<CombatPathingGoalPolicyWithdraw,CombatPathingSearchPolicyWithdraw>::CopyTo   combatpathingrequestgeneric.inl:14
namespace f4m_14086cfc0 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x168];
	unsigned __int64 u168;
	unsigned int u170;
	unsigned int u174;
	unsigned int u178;
	unsigned int u17c;
	unsigned int u180;
	unsigned int u184;
	unsigned int u188;
	char pad18c[0x4];
	unsigned __int64 u190;
	unsigned __int64 u198;
	unsigned __int64 u1a0;
	unsigned int u1a8;
};

struct Arg1
{
	char pad00[0x168];
	unsigned __int64 u168;
	unsigned int u170;
	unsigned int u174;
	unsigned int u178;
	unsigned int u17c;
	unsigned int u180;
	unsigned int u184;
	unsigned int u188;
	char pad18c[0x4];
	unsigned __int64 u190;
	unsigned __int64 u198;
	unsigned __int64 u1a0;
	unsigned int u1a8;
};

void CombatPathingRequest_CopyTo();

void CombatPathingRequestGeneric_CopyTo_2(Object* apThis, Arg1* apArg1)
{
	CombatPathingRequest_CopyTo();
	apArg1->u168 = apThis->u168;
	apArg1->u170 = apThis->u170;
	apArg1->u174 = apThis->u174;
	apArg1->u178 = apThis->u178;
	apArg1->u17c = apThis->u17c;
	apArg1->u180 = apThis->u180;
	apArg1->u184 = apThis->u184;
	apArg1->u188 = apThis->u188;
	apArg1->u190 = apThis->u190;
	apArg1->u198 = apThis->u198;
	apArg1->u1a0 = apThis->u1a0;
	unsigned int v0 = apThis->u1a8;
	apArg1->u1a8 = v0;
}
}   // namespace f4m_14086cfc0

// @f4 0x14086ebc0
// BSTArray<CombatProblematicTargets::Target,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_14086ebd0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_8()
{
}
}   // namespace f4m_14086ebd0

// @f4 0x14086eff0
// CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>,float>::Enter   combatbehaviortreenode.inl:107
namespace f4m_14086f000 {
// src: PDB 1.10.155
struct AITimer
{
	float fStartTime;
	float fTargetTime;
};

// src: PDB 1.10.155
struct CombatBehaviorStack
{
	unsigned __int8* pBuffer;
	unsigned int uiBufferSize;
	unsigned int uiSize;
};

// src: PDB 1.10.155 (only the members this function touches; StackFrameArray and the tail are padding here)
struct CombatBehaviorThread
{
	CombatBehaviorStack Stack;
	unsigned __int8 gap0010[0x110]; // BSTSmallArray<BSTTuple<CombatBehaviorTreeNode const*, unsigned int>, 16> StackFrameArray
	unsigned int uiStackPosition;
};

// src: PDB 1.10.155
struct ConditionalChildSelector
{
};

// src: PDB 1.10.155 (CombatBehaviorDynamicSelector<Selector>: CombatBehaviorNode, Selector; both bases empty)
template <class Selector>
struct CombatBehaviorDynamicSelector
{
	unsigned __int8 gap0;
	CombatBehaviorThread* pChildThread;
	unsigned int uiCurrentChild;
	float fInterval;
	AITimer UpdateTimer;
};

// src: PDB 1.10.155
struct CombatBehaviorTreeNode
{
	void* pvfTable; // CombatBehaviorTreeNode_vtbl*
	unsigned __int8 padName[8]; // BSFixedString Name
	CombatBehaviorTreeNode* pParent;
	CombatBehaviorTreeNode** pChildArray;
	unsigned int uiChildCount;
};

// src: PDB 1.10.155 (CombatBehaviorTreeNodeObjectBase<NodeT> is an empty base between the two)
template <class NodeT, class DataT>
struct CombatBehaviorTreeNodeObject1 : CombatBehaviorTreeNode
{
	DataT Data1;
};

// AITimer::fTimer (src: PDB 1.10.155)
extern float AITimer_fTimer;

// CombatBehaviorStack::CheckBuffer (src: PDB 1.10.155)
void CombatBehaviorStack_CheckBuffer(CombatBehaviorStack* pStack, unsigned int uiSize);

// CombatBehaviorDynamicSelector<ConditionalChildSelector>::Enter (src: PDB 1.10.155)
void CombatBehaviorDynamicSelector_Enter(CombatBehaviorDynamicSelector<ConditionalChildSelector>* pSelector);

// CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float>::Enter
// (src: PDB 1.10.155; RTTI virtual slot 2 of the node object class)
void CombatBehaviorTreeNodeObject1_Enter(
	CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float>* pThis,
	CombatBehaviorThread* apThread)
{
	unsigned int uiNewSize =
		apThread->Stack.uiSize + sizeof(CombatBehaviorDynamicSelector<ConditionalChildSelector>);
	CombatBehaviorStack_CheckBuffer(&apThread->Stack, uiNewSize);

	unsigned int uiOldSize = apThread->Stack.uiSize;
	apThread->Stack.uiSize = uiNewSize;

	CombatBehaviorDynamicSelector<ConditionalChildSelector>* pSelector =
		(CombatBehaviorDynamicSelector<ConditionalChildSelector>*)(apThread->Stack.pBuffer + uiOldSize);
	if (pSelector != nullptr)
	{
		float fTimer;
		float Data1 = pThis->Data1;
		pSelector->pChildThread = nullptr;
		pSelector->uiCurrentChild = -1;
		pSelector->fInterval = Data1;
		AITimer* pUpdateTimer = &pSelector->UpdateTimer;
		pUpdateTimer->fStartTime = -FLT_MAX;
		pUpdateTimer->fTargetTime = -FLT_MAX;
		fTimer = AITimer_fTimer;
		pUpdateTimer->fTargetTime = Data1;
		pUpdateTimer->fStartTime = fTimer;
	}

	CombatBehaviorDynamicSelector_Enter((CombatBehaviorDynamicSelector<ConditionalChildSelector>*)(
		apThread->Stack.pBuffer + apThread->uiStackPosition));
}
}   // namespace f4m_14086f000

// @f4 0x14086faa0
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextChargingMovement>::EnterContext   combatbehaviortreenode.inl:332
namespace f4m_14086fab0 {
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

// src: RTTI (class key)
class Actor;

// The combat state of an actor.  src: RTTI
class CombatState {
public:
    // CombatState::GetUnreachableTargetDistance(Actor*)  // src: modding community (Buffout 4 PDB)
    float CombatState_GetUnreachableTargetDistance(Actor* target);

    uint8_t pad000[0x6D];
    bool fleeing;  // src: reasoned (set when a flee context starts)
};

// The items an actor uses in combat.  src: RTTI
class CombatInventory {
public:
    // CombatInventory::ForceEquipmentUpdate(void)  // src: modding community (Buffout 4 PDB)
    void CombatInventory_ForceEquipmentUpdate();
};

// Runs an actor's combat.  src: RTTI
class CombatController {
public:
    // CombatController::ForceUpdateCombatArea(void)  // src: modding community (Buffout 4 PDB)
    void CombatController_ForceUpdateCombatArea();

    uint8_t pad000[0x48];
    CombatState* state;
    CombatInventory* inventory;
};

// What a behavior thread belongs to.  src: reasoned (the combat controller at +0x68)
struct CombatBehaviorOwner {
    uint8_t pad000[0x68];
    CombatController* controller;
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
    uint8_t pad14c[0xC];
    CombatBehaviorOwner* owner;  // src: reasoned (leads to the combat controller)
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// The game time.  src: reasoned (a .data float read as "now" by several contexts)
extern float AITimer_fTimer;
// The values of two game settings (30 and 60).  src: reasoned (.data, a setting's value at +8)
extern float DAT_14371ff28;
extern float DAT_14371ff40;

// src: modding community (Buffout 4 PDB)
namespace BSRandom {
// BSRandom::Float(float,float)  // src: modding community (Buffout 4 PDB)
float BSRandom_Float(float low, float high);
}

// The context CombatBehaviorContextChargingMovement behaviors run in.  src: RTTI
class CombatBehaviorContextChargingMovement {
public:
    // CombatBehaviorContextCloseMovement::Enter(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorContextCloseMovement_Enter();

    // Starts like close movement, then picks a random time to charge.  src: reasoned
    void Enter()
    {
        CombatBehaviorContextCloseMovement_Enter();
        float delay = BSRandom::BSRandom_Float(0.0f, BSRandom::BSRandom_Float(DAT_14371ff28, DAT_14371ff40));
        chargeTime = AITimer_fTimer + delay;
    }

    // CombatBehaviorContextChargingMovement::Update(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorContextChargingMovement_Update();
    void Update() { CombatBehaviorContextChargingMovement_Update(); }

    uint8_t pad000[0x30];
    float chargeTime;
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
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextChargingMovement>::EnterContext(CombatBehaviorThread* thread, CombatBehaviorStack::ObjectPtr object)
{
    thread->stack.Push(thread->context);
    CombatBehaviorStack::ObjectPtr newContext = { &thread->stack, thread->lastObjectOffset - 1 };
    thread->context = newContext;
    void* node = thread->activeNode;
    CombatBehaviorContextChargingMovement* context = object.Get<CombatBehaviorContextChargingMovement>();
    context->Enter();
    if (node == thread->activeNode) {
        context->Update();
        if (thread->state != 1) {
            thread->CombatBehaviorThread_Descend(0);
        }
    }
}
}   // namespace f4m_14086fab0

// @f4 0x14086fbf0
// CombatBehaviorEventSink<CombatBehaviorContextChargingMovement,CombatActorHitEvent const >::EvalBehaviorFunction   combatbehaviorflowcontrol.inl:329
namespace f4m_14086fc00 {
// src: reasoned name. A guard taken on the object's first word for the duration of a call (constructed by
// 0x1409b3c40, released by 0x1409b3c70).
struct ObjectCallGuard {
    void* unk00;
};

void AutoSetCurrentCombatBehaviorThread_ctor(ObjectCallGuard* guard, void* target);  // takes the guard
void AutoSetCurrentCombatBehaviorThread_dtor(ObjectCallGuard* guard);                // releases the guard
void* CombatPtr_GetObjectA(void* owner);                          // the object to call
void CombatBehaviorContextChargingMovement_ProcessEvent(void* object, void* argument);                // the call made under the guard

// src: reasoned name. An owner whose first word is guarded during the call.
struct GuardedCallOwner {
    void* target;  // 00
};

// src: reasoned name (one instance of a guarded-call template). Takes the guard on the owner's target, makes the
// call on the owner's object with the argument, then releases the guard.
void CombatBehaviorEventSink_EvalBehaviorFunction_7(GuardedCallOwner* owner, void* argument)
{
    ObjectCallGuard guard;
    AutoSetCurrentCombatBehaviorThread_ctor(&guard, owner->target);
    CombatBehaviorContextChargingMovement_ProcessEvent(CombatPtr_GetObjectA(owner), argument);
    AutoSetCurrentCombatBehaviorThread_dtor(&guard);
}
}   // namespace f4m_14086fc00

// @f4 0x14086fc40
// CombatBehaviorEventSink<CombatBehaviorContextChargingMovement,CombatMeleeAttackEvent const >::EvalBehaviorFunction   combatbehaviorflowcontrol.inl:329
namespace f4m_14086fc50 {
// src: reasoned name. A guard taken on the object's first word for the duration of a call (constructed by
// 0x1409b3c40, released by 0x1409b3c70).
struct ObjectCallGuard {
    void* unk00;
};

void AutoSetCurrentCombatBehaviorThread_ctor(ObjectCallGuard* guard, void* target);  // takes the guard
void AutoSetCurrentCombatBehaviorThread_dtor(ObjectCallGuard* guard);                // releases the guard
void* CombatPtr_GetObjectA(void* owner);                          // the object to call
void CombatBehaviorContextChargingMovement_ProcessEvent_2(void* object, void* argument);                // the call made under the guard

// src: reasoned name. An owner whose first word is guarded during the call.
struct GuardedCallOwner {
    void* target;  // 00
};

// src: reasoned name (one instance of a guarded-call template). Takes the guard on the owner's target, makes the
// call on the owner's object with the argument, then releases the guard.
void CombatBehaviorEventSink_EvalBehaviorFunction_2(GuardedCallOwner* owner, void* argument)
{
    ObjectCallGuard guard;
    AutoSetCurrentCombatBehaviorThread_ctor(&guard, owner->target);
    CombatBehaviorContextChargingMovement_ProcessEvent_2(CombatPtr_GetObjectA(owner), argument);
    AutoSetCurrentCombatBehaviorThread_dtor(&guard);
}
}   // namespace f4m_14086fc50

// @f4 0x140872170
// CombatChargingSearchData::GetClassType   combatbehaviorchargingmovement.cpp:1027
namespace f4m_140872180 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.

extern uint32_t DAT_145a59534;
extern uint32_t DAT_145a59538;

uint32_t CombatObjectBase_GenerateClassType(const char* name);

uint32_t CombatChargingSearchData_GetClassType()
{
    if ((DAT_145a59538 & 1) == 0)
    {
        DAT_145a59538 |= 1;
        DAT_145a59534 = CombatObjectBase_GenerateClassType("CombatChargingSearch");
    }
    return DAT_145a59534;
}
}   // namespace f4m_140872180

// @f4 0x1408721f0
// CombatFollowTargetPathController::GetClassType   combatpathutilities.h:181
namespace f4m_140872200 {
extern int32_t DAT_145a59530;
extern int32_t DAT_145a5952c;

int32_t CombatObjectBase_GenerateClassType(const char* name);

int32_t CombatFollowTargetPathController_GetClassType()
{
    int32_t flag = DAT_145a59530;
    if ((flag & 1) == 0) {
        flag |= 1;
        const char* name = "CombatFollowTargetPathController";
        DAT_145a59530 = flag;
        int32_t result = CombatObjectBase_GenerateClassType(name);
        DAT_145a5952c = result;
        return result;
    }
    return DAT_145a5952c;
}
}   // namespace f4m_140872200

// @f4 0x140872580
// CombatBehaviorContextChild<CombatBehaviorContextChargingMovement,CombatBehaviorAction>::GetContext   combatbehaviorcontext.inl:16
namespace f4m_140872590 {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* CombatBehaviorController_pCurrentThread;  // this thread's current state object

// src: reasoned name. One entry of a script frame: the data offset at +8.
struct ScriptFrameEntry {
    uint32_t unk00;   // 00
    uint32_t unk04;   // 04
    uint32_t offset;  // 08
    uint32_t unk0C;   // 0C
};

// src: reasoned name. A script frame: its data block, then a small array of entries (inline when the top bit of
// the capacity word is set).
struct ScriptFrame {
    char* data;                  // 00
    char unk08[8];               // 08
    uint32_t capacityAndFlag;    // 10
    uint32_t pad14;              // 14
    union {
        ScriptFrameEntry* heapEntries;    // 18
        ScriptFrameEntry inlineEntries[1];  // 18
    };
};

// src: reasoned name. The part of the state object that tracks the current frame and entry.
struct ThreadStateFrame {
    char unk000[0x128];
    ScriptFrame* frame;   // 128
    uint64_t index;       // 130
};

// src: reasoned name (one instance of a template). The address of the current entry's data in the current frame.
char* CombatBehaviorContextChild_GetContext()
{
    ThreadStateFrame* state = reinterpret_cast<ThreadStateFrame*>(CombatBehaviorController_pCurrentThread);
    ScriptFrame* frame = state->frame;
    uint64_t index = state->index;
    ScriptFrameEntry* entries = (frame->capacityAndFlag & 0x80000000) ? frame->inlineEntries : frame->heapEntries;
    return frame->data + entries[static_cast<uint32_t>(index)].offset;
}
}   // namespace f4m_140872590

// @f4 0x140872610
// BSTArray<CombatNavmeshSearchNode,BSTArrayHeapAllocator>::GetFirst   bstarray.inl:519
namespace f4m_140872620 {
// src: reasoned name. An object with a void* field at +0x0.
struct FieldHolder_ptr_0 {
    void* field;  // 0
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* BSTArray_GetFirst_2(const FieldHolder_ptr_0* holder)
{
    return holder->field;
}
}   // namespace f4m_140872620

// @f4 0x1408728e0
// BSTArray<CombatProblematicTargets::Target,BSTArrayHeapAllocator>::GetIndex   bstarray.inl:865
namespace f4m_1408728f0 {
int64_t BSTArray_GetIndex_2(uintptr_t rcx, uintptr_t rdx)
{
    int64_t a = *reinterpret_cast<int64_t*>(rdx);
    int64_t b = *reinterpret_cast<int64_t*>(rcx);
    return (a - b) >> 3;
}
}   // namespace f4m_1408728f0

// @f4 0x1408728f0
// BSTArray<CombatNavmeshSearchNode,BSTArrayHeapAllocator>::GetLast   bstarray.inl:546
namespace f4m_140872900 {
// src: reasoned name. A 0x28-byte item.
struct Item28 {
    char bytes[0x28];
};

// src: reasoned name. An array of 0x28-byte items (block at +0, count at +0x10).
struct Item28Array {
    Item28* data;       // 00
    uint32_t capacity;  // 08
    uint32_t pad0C;     // 0C
    uint32_t size;      // 10
};

// src: reasoned name (BSTArray<T>::back, one instance of the template). Returns the last item.
Item28* BSTArray_GetLast(Item28Array* array)
{
    return &array->data[array->size - 1];
}
}   // namespace f4m_140872900

// @f4 0x140872920
// ActorState::GetMeleeAttackState   actorstate.h:56
namespace f4m_140872930 {
// src: reasoned name. The fields this function touches.
struct Record_140872930 {
    char unk0[0x8];
    uint32_t bits;  // 8
};

// src: reasoned name. Returns the 3-bit field at bits 25-27.
uint32_t ActorState_GetMeleeAttackState(const Record_140872930* record)
{
    return (record->bits >> 25) & 7;
}
}   // namespace f4m_140872930

// @f4 0x140874cf0
// CombatChargingSearchData::GetObjectType   combatbehaviorchargingmovement.cpp:1026
namespace f4m_140874d00 {
extern int32_t DAT_145a59538;
extern int32_t DAT_145a59534;

int32_t CombatObjectBase_GenerateClassType(const char* name);

int32_t CombatChargingSearchData_GetObjectType()
{
    int32_t flag = DAT_145a59538;
    if ((flag & 1) == 0) {
        flag |= 1;
        const char* name = "CombatChargingSearch";
        DAT_145a59538 = flag;
        int32_t result = CombatObjectBase_GenerateClassType(name);
        DAT_145a59534 = result;
        return result;
    }
    return DAT_145a59534;
}
}   // namespace f4m_140874d00

// @f4 0x140875150
// CombatSharedPathT<CombatCoveredPath>::GetPathDestination   combatsharedpath.inl:538
namespace f4m_140875160 {
class BSNavmeshInfo;
class BSPathingCell;
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* get() const { return pObject; }
    T* operator->() const { return pObject; }
    T& operator*() const { return *pObject; }
    operator T*() const { return pObject; }

    T* pObject;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t GetSize() const { return BSTArrayBase::size; }
    bool empty() const { return BSTArrayBase::size == 0; }
    T& operator[](uint32_t index) { return static_cast<T*>(Allocator::data)[index]; }
    const T& operator[](uint32_t index) const { return static_cast<const T*>(Allocator::data)[index]; }
};

class BSPathingLocation {
public:
    BSPathingLocation& operator=(const BSPathingLocation& arOther);

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pNavMeshes;
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

class BSPathingNode : public BSPathingLocation {
public:
    char pad30[0x18];
};

class BSPathingSolution {
public:
    uint32_t GetNodeCount() const { return Nodes.GetSize(); }
    BSPathingNode* GetLastNode() {
        if (Nodes.GetSize() == 0) {
            return 0;
        }
        return &Nodes[Nodes.GetSize() - 1];
    }

    char pad00[0x90];
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> Nodes;
};

class CombatCoveredPath {
public:
    virtual bool GetPathDestination(BSPathingLocation& arDestination) const;

    char pad08[0x70];
};

template <class Base>
class CombatSharedPathT : public Base {
public:
    virtual bool GetPathDestination(BSPathingLocation& arDestination) const;

    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spPath;
};

// src: PC_PDB_2019 0x140875160
template <>
bool CombatSharedPathT<CombatCoveredPath>::GetPathDestination(BSPathingLocation& arDestination) const {
    bool bResult = true;
    if (spPath && spPath->GetNodeCount() != 0) {
        arDestination = *spPath->GetLastNode();
    } else {
        bResult = CombatCoveredPath::GetPathDestination(arDestination);
    }
    return bResult;
}
}   // namespace f4m_140875160

// @f4 0x1408751b0
// CombatSharedPathT<CombatPath>::GetPathDestination   combatsharedpath.inl:538
namespace f4m_1408751c0 {
// src: PC_PDB_2019 0x1408751c0

class BSPathingLocation {
public:
    BSPathingLocation& operator=(const BSPathingLocation& other);
    unsigned char reserved[48];
};

struct PathNode {
    BSPathingLocation location;
    unsigned char reserved[24];
};

class BSPathingSolution {
public:
    unsigned char reserved[0x90];
    PathNode* pBuffer;
    unsigned int reserved2[2];
    union {
        unsigned int iSize;
        volatile unsigned int viSize;
    };
};

class CombatPath {
public:
    virtual bool GetPathDestination(BSPathingLocation& arDestination) const;
    unsigned char reserved[0x38];
};

// A smart path handle: the pointer is the first member and converts to bool.
struct SolutionHandle {
    BSPathingSolution* pPtr;
    operator bool() const { return pPtr != nullptr; }
    BSPathingSolution* operator->() const { return pPtr; }
};

template <class T> class CombatSharedPathT;

template <> class CombatSharedPathT<CombatPath> : public CombatPath {
public:
    SolutionHandle spPath;  // +0x40
    virtual bool GetPathDestination(BSPathingLocation& arDestination) const;
};

bool CombatSharedPathT<CombatPath>::GetPathDestination(BSPathingLocation& arDestination) const
{
    SolutionHandle path = spPath;
    if (!path || path->iSize == 0)
        return this->CombatPath::GetPathDestination(arDestination);

    unsigned int count = path->viSize;
    if (count == 0)
        arDestination = *(BSPathingLocation*)nullptr;
    else
        arDestination = path->pBuffer[count - 1].location;
    return true;
}
}   // namespace f4m_1408751c0

// @f4 0x140875210
// CombatSharedPathT<CombatCoveredPath>::GetPathDistance   combatsharedpath.inl:552
namespace f4m_140875220 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x78];
    Object2* m78; // +0x78
    uint8_t pad80[0x48];
    int mc8; // +0xc8
};

struct Object2
{
    uint8_t pad0[0xa0];
    int ma0; // +0xa0
};

struct Object3
{
    int m0; // +0x0
};

bool CombatCoveredPath_GetPathDistance(Object*, Object3*, void*);

bool CombatSharedPathT_GetPathDistance(Object* arfPathDistance, Object3* apArg1)
{
    bool ret_p2;
    if (arfPathDistance->m78 != 0 && arfPathDistance->m78->ma0 != 0)
    {
        ret_p2 = true;
        apArg1->m0 = arfPathDistance->mc8; goto exit_p2;
    }
    auto t1 = arfPathDistance->m78;
    ret_p2 = CombatCoveredPath_GetPathDistance(arfPathDistance, apArg1, t1);
    exit_p2:
    return ret_p2;
}
}   // namespace f4m_140875220

// @f4 0x140875240
// CombatSharedPathT<CombatPath>::GetPathDistance   combatsharedpath.inl:552
namespace f4m_140875250 {
struct PathData {
    uint32_t GetCount() const { return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(this) + 0xa0); }
};

struct CombatSharedPath {
    PathData* GetShared() const { return *reinterpret_cast<PathData* const*>(reinterpret_cast<const uint8_t*>(this) + 0x40); }
    uint32_t GetCachedValue() const { return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(this) + 0x90); }

    bool CombatPath_GetPathDistance(uint32_t& value);
    bool CombatSharedPathT_GetPathDistance_2(uint32_t& value);
};

// Returns the cached value while the shared path has entries, otherwise asks the base path.
bool CombatSharedPath::CombatSharedPathT_GetPathDistance_2(uint32_t& value)
{
    bool result = true;
    PathData* shared = GetShared();
    if (shared && shared->GetCount() != 0) {
        value = GetCachedValue();
    } else {
        result = CombatPath_GetPathDistance(value);
    }
    return result;
}
}   // namespace f4m_140875250

// @f4 0x140875270
// CombatPath::GetPathDistance   combatpath.h:140
namespace f4m_140875280 {
// src: reasoned name. An object that may give a float (vtable slot 10).
class FloatGiver {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual bool GetValue(float* value);  // 50
};

// src: reasoned name. The object's value, or -1 when it gives none.
float CombatPath_GetPathDistance_2(FloatGiver* giver)
{
    float value = 0.0f;
    if (giver->GetValue(&value)) {
        return value;
    }
    return -1.0f;
}
}   // namespace f4m_140875280

// @f4 0x140875690
// GetPtr   bstsmartpointer.h:74
namespace f4m_1408756a0 {
// src: reasoned name. An object with a void* field at +0x0.
struct FieldHolder_ptr_0 {
    void* field;  // 0
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* GetPtr_f(const FieldHolder_ptr_0* holder)
{
    return holder->field;
}
}   // namespace f4m_1408756a0

// @f4 0x140876b10
// CombatPathingGoalPolicyCharge::IsGoal   combatbehaviorchargingmovement.cpp:1154
namespace f4m_140876b20 {
// src: PC_PDB_2019 0x140876b20
// Game/AI/Combat/CombatBehaviorChargingMovement.cpp
// Charge policy goal test: ask the LOS map, or the base policy, whether the
// search node is the goal, then record the goal's charge state.

class CombatPathingGoalPolicy
{
public:
    enum RESULT
    {
        RESULT_NONE = 0,
        RESULT_DONE = 1
    };
};

class BSFastNavmeshTriLocation
{
public:
    unsigned long long unk00;    // +0x00
    unsigned long long unk08;    // +0x08
    unsigned long long unk10;    // +0x10
    unsigned long long unk18;    // +0x18
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation
{
public:
    float fDistance;             // +0x20
    unsigned short usUserData;   // +0x24
    unsigned char ucGoalIndex;   // +0x26
    unsigned char ucFlags;       // +0x27
};

// Object reached through the policy's first pointer member.
class CombatPathingGoal
{
public:
    unsigned long long unk00;    // +0x00
    unsigned long long unk08;    // +0x08
    unsigned long long unk10;    // +0x10
    unsigned long long unk18;    // +0x18
    unsigned long long unk20;    // +0x20
    unsigned long long unk28;    // +0x28
    unsigned long long unk30;    // +0x30
    unsigned long long unk38;    // +0x38
    unsigned long long unk40;    // +0x40
    unsigned int uiFlags;        // +0x48
};

class CombatPathingSearch
{
public:
    unsigned long long unk00;    // +0x00
    unsigned long long unk08;    // +0x08
    unsigned long long unk10;    // +0x10
    unsigned long long unk18;    // +0x18
    unsigned long long unk20;    // +0x20
    unsigned long long unk28;    // +0x28
    unsigned long long unk30;    // +0x30
    unsigned long long unk38;    // +0x38
    unsigned long long unk40;    // +0x40
    unsigned long long unk48;    // +0x48
    unsigned long long unk50;    // +0x50
    unsigned long long unk58;    // +0x58
    unsigned long long unk60;    // +0x60
    unsigned long long unk68;    // +0x68
    unsigned long long unk70;    // +0x70
    unsigned long long unk78;    // +0x78
    unsigned long long unk80;    // +0x80
    unsigned long long unk88;    // +0x88
    unsigned long long unk90;    // +0x90
    unsigned long long unk98;    // +0x98
    unsigned long long unkA0;    // +0xA0
    unsigned long long unkA8;    // +0xA8
    unsigned long long unkB0;    // +0xB0
    unsigned long long unkB8;    // +0xB8
    unsigned long long unkC0;    // +0xC0
    unsigned long long unkC8;    // +0xC8
    unsigned long long unkD0;    // +0xD0
    unsigned long long unkD8;    // +0xD8
    unsigned long long unkE0;    // +0xE0
    unsigned long long unkE8;    // +0xE8
    unsigned long long unkF0;    // +0xF0
    unsigned long long unkF8;    // +0xF8
    unsigned long long unk100;   // +0x100
    unsigned long long unk108;   // +0x108
    unsigned long long unk110;   // +0x110
    CombatPathingGoal* spGoal;   // +0x118
};

// The policy's pointer at +0x28; its +0x68 is compared with 3.
class CombatPathingLOSMap
{
public:
    unsigned long long unk00;    // +0x00
    unsigned long long unk08;    // +0x08
    unsigned long long unk10;    // +0x10
    unsigned long long unk18;    // +0x18
    unsigned long long unk20;    // +0x20
    unsigned long long unk28;    // +0x28
    unsigned long long unk30;    // +0x30
    unsigned long long unk38;    // +0x38
    unsigned long long unk40;    // +0x40
    unsigned long long unk48;    // +0x48
    unsigned long long unk50;    // +0x50
    unsigned long long unk58;    // +0x58
    unsigned long long unk60;    // +0x60
    unsigned int uiState;        // +0x68
};

class CombatChargingSearchData
{
public:
    unsigned long long unk00;    // +0x00
    unsigned long long unk08;    // +0x08
    unsigned long long unk10;    // +0x10
    unsigned long long unk18;    // +0x18
    unsigned long long unk20;    // +0x20
    unsigned long long unk28;    // +0x28
    unsigned long long unk30;    // +0x30
    unsigned long long unk38;    // +0x38
    unsigned long long unk40;    // +0x40
    unsigned long long unk48;    // +0x48
    unsigned long long unk50;    // +0x50
    unsigned int uiChargeState;  // +0x58
};

class CombatPathingGoalPolicyFindTargetLocation : public CombatPathingGoalPolicy
{
public:
    bool IsGoal(CombatNavmeshSearchNode const& arNode);

    CombatPathingSearch* spSearch;        // +0x00
    unsigned long long unk08;             // +0x08
    unsigned long long unk10;             // +0x10
    unsigned long long unk18;             // +0x18
    unsigned long long unk20;             // +0x20
    CombatPathingLOSMap* spLOSMap;        // +0x28
};

class CombatPathingGoalPolicyCharge : public CombatPathingGoalPolicyFindTargetLocation
{
public:
    RESULT IsGoal(CombatNavmeshSearchNode const& arNode);

    CombatChargingSearchData* spSearchData;  // +0x30
};

CombatPathingGoalPolicy::RESULT CombatPathingGoalPolicyCharge::IsGoal(
    CombatNavmeshSearchNode const& arNode)
{
    RESULT eResult = RESULT_NONE;
    if (spLOSMap)
    {
        if (spLOSMap->uiState == 3)
        {
            eResult = RESULT_DONE;
        }
    }
    else
    {
        eResult = CombatPathingGoalPolicyFindTargetLocation::IsGoal(arNode)
                      ? RESULT_DONE
                      : RESULT_NONE;
    }

    if (eResult == RESULT_DONE)
    {
        spSearchData->uiChargeState = spSearch->spGoal->uiFlags & 0xF;
    }
    return eResult;
}
}   // namespace f4m_140876b20

// @f4 0x140876c00
// CombatNavmeshSearchT<CombatPathingGoalPolicyCharge,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyCharge> >::IsGoalNode   combatpathbuilder.inl:465
namespace f4m_140876c10 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// Stand-in types: only the members this function touches.
struct BSFastNavmeshEdgeHandle;

class CombatNavmeshSearchNode
{
public:
    char pad0[0x40];
    unsigned int uiFlags;   // 40
};

template <class NODE, class EDGE>
class AStarNode
{
public:
    float fCost;
    float fHeuristic;
    NODE NodeData;
};

template <class NODE, class EDGE>
class AStarQueue
{
public:
    void AddNode(AStarNode<NODE, EDGE>* apNode);
};

template <class NODE, class EDGE, int N>
class AStarSearch
{
public:
    virtual ~AStarSearch();
    void BuildPathStart();

    char pad8[0x60];
    AStarQueue<NODE, EDGE> OpenQueue;            // 68
    char pad69[0xaf];
    AStarNode<NODE, EDGE>* pCurrentNode;         // 118
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>
{
protected:
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddWaypoint(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode);

public:
    char pad120[0xa0];
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pGoalNode;   // 1C0
    char pad1c8[0x8];
};

class CombatPathingGoalPolicy
{
public:
    enum RESULT
    {
        RESULT_NONE,
        RESULT_GOAL,
        RESULT_PARTIAL_GOAL,
        RESULT_UPDATE_HEURISTIC,
        RESULT_CONTINUE,
        RESULT_WAYPOINT
    };
};

class CombatPathingGoalPolicyFindTargetLocation
{
public:
    bool IsGoal(const CombatNavmeshSearchNode& arNode);

    CombatNavmeshSearch* pSearch;   // 00
    char pad8[0x20];
};

class CombatFlankTarget
{
public:
    char pad0[0x68];
    int iState;   // 68
};

class CombatFlankData
{
public:
    char pad0[0x58];
    unsigned int uiFlankSide;   // 58
};

class CombatPathingGoalPolicyFlank : public CombatPathingGoalPolicyFindTargetLocation
{
public:
    CombatPathingGoalPolicy::RESULT IsGoal(const CombatNavmeshSearchNode& arNode)
    {
        CombatPathingGoalPolicy::RESULT eResult = CombatPathingGoalPolicy::RESULT_NONE;
        if (pFlankTarget)
        {
            if (pFlankTarget->iState == 3)
                eResult = CombatPathingGoalPolicy::RESULT_GOAL;
        }
        else
        {
            eResult = CombatPathingGoalPolicyFindTargetLocation::IsGoal(arNode) ? CombatPathingGoalPolicy::RESULT_GOAL : CombatPathingGoalPolicy::RESULT_NONE;
        }
        if (eResult == CombatPathingGoalPolicy::RESULT_GOAL)
            pFlankData->uiFlankSide = pSearch->pCurrentNode->NodeData.uiFlags & 0xf;
        return eResult;
    }

    CombatFlankTarget* pFlankTarget;   // 28
    CombatFlankData* pFlankData;       // 30
};

class CombatPathingSearchPolicyFlank
{
};

template <class GOAL, class SEARCH>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GOAL, public SEARCH
{
protected:
    virtual bool IsGoalNode_140876c10(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode);
};

// src: PC_PDB_2019 (CombatNavmeshSearchT<GOAL,SEARCH>::IsGoalNode_140876c10, virtual slot 2; twin of 0x1411b3ee0)
template <>
bool CombatNavmeshSearchT<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>::IsGoalNode_140876c10(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode)
{
    CombatPathingGoalPolicy::RESULT eResult = IsGoal(apNode->NodeData);
    if (eResult == CombatPathingGoalPolicy::RESULT_WAYPOINT)
    {
        AddWaypoint(apNode);
        BuildPathStart();
    }
    else if (eResult == CombatPathingGoalPolicy::RESULT_PARTIAL_GOAL)
    {
        pGoalNode = apNode;
    }
    return eResult == CombatPathingGoalPolicy::RESULT_GOAL;
}
}   // namespace f4m_140876c10

// @f4 0x140876cc0
// CombatNavmeshSearchT<CombatPathingGoalPolicyCharge,CombatPathingSearchPolicyCharge>::IsGoalNode   combatpathbuilder.inl:465
namespace f4m_140876cd0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// Stand-in types: only the members this function touches.
struct BSFastNavmeshEdgeHandle;

class CombatNavmeshSearchNode
{
public:
    char pad0[0x40];
    unsigned int uiFlags;   // 40
};

template <class NODE, class EDGE>
class AStarNode
{
public:
    float fCost;
    float fHeuristic;
    NODE NodeData;
};

template <class NODE, class EDGE>
class AStarQueue
{
public:
    void AddNode(AStarNode<NODE, EDGE>* apNode);
};

template <class NODE, class EDGE, int N>
class AStarSearch
{
public:
    virtual ~AStarSearch();
    void BuildPathStart();

    char pad8[0x60];
    AStarQueue<NODE, EDGE> OpenQueue;            // 68
    char pad69[0xaf];
    AStarNode<NODE, EDGE>* pCurrentNode;         // 118
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>
{
protected:
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddWaypoint(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode);

public:
    char pad120[0xa0];
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pGoalNode;   // 1C0
    char pad1c8[0x8];
};

class CombatPathingGoalPolicy
{
public:
    enum RESULT
    {
        RESULT_NONE,
        RESULT_GOAL,
        RESULT_PARTIAL_GOAL,
        RESULT_UPDATE_HEURISTIC,
        RESULT_CONTINUE,
        RESULT_WAYPOINT
    };
};

class CombatPathingGoalPolicyFindTargetLocation
{
public:
    bool IsGoal(const CombatNavmeshSearchNode& arNode);

    CombatNavmeshSearch* pSearch;   // 00
    char pad8[0x20];
};

class CombatFlankTarget
{
public:
    char pad0[0x68];
    int iState;   // 68
};

class CombatFlankData
{
public:
    char pad0[0x58];
    unsigned int uiFlankSide;   // 58
};

class CombatPathingGoalPolicyFlank : public CombatPathingGoalPolicyFindTargetLocation
{
public:
    CombatPathingGoalPolicy::RESULT IsGoal(const CombatNavmeshSearchNode& arNode)
    {
        CombatPathingGoalPolicy::RESULT eResult = CombatPathingGoalPolicy::RESULT_NONE;
        if (pFlankTarget)
        {
            if (pFlankTarget->iState == 3)
                eResult = CombatPathingGoalPolicy::RESULT_GOAL;
        }
        else
        {
            eResult = CombatPathingGoalPolicyFindTargetLocation::IsGoal(arNode) ? CombatPathingGoalPolicy::RESULT_GOAL : CombatPathingGoalPolicy::RESULT_NONE;
        }
        if (eResult == CombatPathingGoalPolicy::RESULT_GOAL)
            pFlankData->uiFlankSide = pSearch->pCurrentNode->NodeData.uiFlags & 0xf;
        return eResult;
    }

    CombatFlankTarget* pFlankTarget;   // 28
    CombatFlankData* pFlankData;       // 30
};

class CombatPathingSearchPolicyFlank
{
};

template <class GOAL, class SEARCH>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GOAL, public SEARCH
{
protected:
    virtual bool IsGoalNode_140876cd0(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode);
};

// src: PC_PDB_2019 (CombatNavmeshSearchT<GOAL,SEARCH>::IsGoalNode_140876cd0, virtual slot 2; twin of 0x1411b3ee0)
template <>
bool CombatNavmeshSearchT<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>::IsGoalNode_140876cd0(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode)
{
    CombatPathingGoalPolicy::RESULT eResult = IsGoal(apNode->NodeData);
    if (eResult == CombatPathingGoalPolicy::RESULT_WAYPOINT)
    {
        AddWaypoint(apNode);
        BuildPathStart();
    }
    else if (eResult == CombatPathingGoalPolicy::RESULT_PARTIAL_GOAL)
    {
        pGoalNode = apNode;
    }
    return eResult == CombatPathingGoalPolicy::RESULT_GOAL;
}
}   // namespace f4m_140876cd0

// @f4 0x140876e90
// CombatState::IsTargetUnreachable   combatstate.h:164
namespace f4m_140876ea0 {
float CombatState_GetUnreachableTargetDistance(void* object);  // a measure of the object

// src: reasoned name (one instance of a test template). Whether the measure is above zero.
bool CombatState_IsTargetUnreachable(void* object)
{
    return CombatState_GetUnreachableTargetDistance(object) > 0.0f;
}
}   // namespace f4m_140876ea0

// @f4 0x140878be0
// AcquirePartnerLock::Lock   combatsharedpath.inl:39
namespace f4m_140878bf0 {
// src: PC_PDB_2019 0x140878bf0

extern "C" __declspec(dllimport) uint32_t __stdcall GetCurrentThreadId();

namespace {
struct ActorInner {
    uint8_t u0[0x30];
    BSSpinLock lock;
};

struct ActorStub {
    uint8_t u0[0x328];
    ActorInner* inner;
};

struct CombatHandleActor {
    uint64_t u0;
    ActorStub* actor;
};
}  // namespace

class AcquirePartnerLock {
public:
    BSSpinLock* pActorLock;
    BSSpinLock* pPartnerLock;
    CombatHandleActor spActor;
    CombatHandleActor spPartner;

    bool Lock();
};

bool AcquirePartnerLock::Lock() {
    ActorInner* partnerInner = spPartner.actor->inner;
    BSSpinLock* actorLock = &spActor.actor->inner->lock;
    if (actorLock->owningThread == GetCurrentThreadId()) {
        BSSpinLock* partnerLock = &partnerInner->lock;
        pActorLock = actorLock;
        pPartnerLock = partnerLock;
        actorLock->Unlock();
        pPartnerLock->Lock();
    }
    return true;
}
}   // namespace f4m_140878bf0

// @f4 0x140878d10
// BSTArray<CombatProblematicTargets::Target,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140878d20 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void BSTArray_MoveItems_2(PointerArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(void*));
}
}   // namespace f4m_140878d20

// @f4 0x140878ee0
// CombatMovementRequest::QActive   combatbehaviormovementrequest.h:86
namespace f4m_140878ef0 {
struct Record_140878ef0
{
    unsigned __int64 field00, field08;
    int flags;
};

// src: reasoned - checks whether the upper three-bit field equals one.
bool IsUpperFlagFieldOne(const Record_140878ef0* record)
{
    unsigned char field = static_cast<unsigned char>(record->flags >> 29);
    field &= 7;
    return field == 1;
}
}   // namespace f4m_140878ef0

// @f4 0x140878f00
// AcquirePartnerLock::QActor   combatsharedpath.inl:43
namespace f4m_140878f10 {
// src: reasoned name. An object with a void* field at +0x18.
struct FieldHolder_ptr_18 {
    char unk00[0x18];
    void* field;  // 18
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* AcquirePartnerLock_QActor(const FieldHolder_ptr_18* holder)
{
    return holder->field;
}
}   // namespace f4m_140878f10

// @f4 0x140878f30
// FixedStrings::QAttackStopEvent   globalfunc.h:688
namespace f4m_140878f40 {
struct StaticObject;

extern StaticObject FixedStrings_strAttackStopEvent;  // a static object

// src: reasoned name (one instance of a singleton getter). Returns the static object.
StaticObject* FixedStrings_QAttackStopEvent()
{
    return &FixedStrings_strAttackStopEvent;
}
}   // namespace f4m_140878f40

// @f4 0x140878fc0
// CombatPathingGoalPolicy::QBuilder   combatpathingpolicy.h:49
namespace f4m_140878fd0 {
void* CombatPathingGoalPolicy_QBuilder(char** apThis)
{
	return *reinterpret_cast<void**>(*apThis + 0x168);
}
}   // namespace f4m_140878fd0

// @f4 0x140878fe0
// CombatPath::QBuilding   combatpath.h:97
namespace f4m_140878ff0 {
// src: unknown; tests whether the kind value at +0x14 equals 1.
struct KindRecord_140878ff0
{
    uint8_t header[0x14];
    int32_t kind;       // +0x14
};

bool CombatPath_QBuilding(const KindRecord_140878ff0* record)
{
    return record->kind == 1;
}
}   // namespace f4m_140878ff0

// @f4 0x140878ff0
// CombatPath::QBuilt   combatpath.h:102
namespace f4m_140879000 {
// src: unknown; tests whether the kind value at +0x14 equals 8.
struct KindRecord_140879000
{
    uint8_t header[0x14];
    int32_t kind;       // +0x14
};

bool CombatPath_QBuilt(const KindRecord_140879000* record)
{
    return record->kind == 8;
}
}   // namespace f4m_140879000

// @f4 0x140879080
// CombatMovementRequest::QCompleted   combatbehaviormovementrequest.h:88
namespace f4m_140879090 {
bool CombatMovementRequest_QCompleted(uint64_t arg1)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    return (static_cast<uint8_t>((static_cast<int32_t>(value1) >> 0x1d)) & 7) == 2;
}
}   // namespace f4m_140879090

// @f4 0x14087a2f0
// RandomBool   bsrandom.h:111
namespace f4m_14087a300 {
// src: reasoned name. An object whose 32-bit position is valid below 0x7fffffff.
class PositionedValue {
public:
    uint32_t BSRandom_UnsignedInt();  // the position
    bool RandomBool_f();
};

// Whether the position is valid.
bool PositionedValue::RandomBool_f()
{
    return BSRandom_UnsignedInt() < 0x7fffffff;
}
}   // namespace f4m_14087a300

// @f4 0x14087aa90
// BSTArray<CombatProblematicTargets::Target,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_14087aaa0 {
void BSTArray_Remove_2(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace f4m_14087aaa0

// @f4 0x14087ac00
// BSTArray<CombatProblematicTargets::Target,BSTArrayHeapAllocator>::RemoveAt   bstarray.inl:1076
namespace f4m_14087ac10 {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator BSTArray_RemoveAt(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    void Clear()
    {
        if (allocator.data) {
            base.size = 0;
        }
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1) {
            Clear();
        } else {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(void*));
            --base.size;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::BSTArray_RemoveAt(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    RemoveAt(index);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_14087ac10

// @f4 0x14087aca0
// BSTArray<CombatProblematicTargets::Target,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1121
namespace f4m_14087acb0 {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator BSTArray_RemoveFast(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::BSTArray_RemoveFast(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    uint32_t count = base.size - index - 1;
    uint32_t moved = 1;
    if (count < moved) {
        moved = count;
    }
    base.MoveItems(allocator.data, index, base.size - moved, moved, sizeof(void*));
    if (--base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_14087acb0

// @f4 0x14087ad30
// BSTArray<CombatProblematicTargets::Target,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_14087ad40 {
void BSTArray_RemoveFast_2(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_14087ad40

// @f4 0x14087afc0
// CombatSharedPathT<CombatCoveredPath>::RetryPath   combatsharedpath.inl:198
namespace f4m_14087afd0 {
extern float AITimer_fTimer;

// Stand-in (Q5 flagged until include/ has the class).
class Cls14087afd0 {
public:
    char pad1[0x14];        // Q4 debt (0x00-0x13)
    int f14;                // +0x14
    char pad2[0x10];        // Q4 debt (0x18-0x27)
    float f28;              // +0x28
    float f2c;              // +0x2c
    char pad3[0x88];        // Q4 debt (0x30-0xb7)
    int fB8;                // +0xb8 state

    void CombatSharedPathT_RetryPath();
};

extern bool CombatPath_CanRetryPath(Cls14087afd0*);
extern bool CombatPath_StartRetryWaitTimer(Cls14087afd0*);
extern void CombatPath_SetState(Cls14087afd0*, int);
extern void CombatCoveredPath_Repath(Cls14087afd0*);

void Cls14087afd0::CombatSharedPathT_RetryPath()
{
    if (fB8 == 9 || CombatPath_CanRetryPath(this)) {
        if (fB8 == 7) {
            int six = 6;
            bool b = CombatPath_StartRetryWaitTimer(this);
            int s = b ? 9 : six;
            int arg = six;
            if (s != six) {
                arg = f14;
            }
            CombatPath_SetState(this, arg);
            fB8 = s;
        } else {
            float d = AITimer_fTimer - f28;
            if (d >= f2c) {
                CombatCoveredPath_Repath(this);
            }
        }
    } else {
        int six = 6;
        CombatPath_SetState(this, six);
        fB8 = six;
    }
}
}   // namespace f4m_14087afd0

// @f4 0x14087b080
// CombatSharedPathT<CombatPath>::RetryPath   combatsharedpath.inl:198
namespace f4m_14087b090 {
struct Object;

struct Object
{
	char pad00[0x14];
	unsigned int u14;
	char pad18[0x10];
	float f28;
	float f2c;
	char pad30[0x50];
	unsigned int u80;
};

extern float AITimer_fTimer;
unsigned char CombatPath_CanRetryPath();
void CombatPath_SetState(Object*, unsigned int);
unsigned char CombatPath_StartRetryWaitTimer(Object*);
void CombatPath_Repath(Object*);

void CombatSharedPathT_RetryPath_2(Object* apThis)
{
	if (apThis->u80 != 9)
	{
	unsigned char r0 = CombatPath_CanRetryPath();
	if (!(unsigned char)r0)
	{
	CombatPath_SetState(apThis, 6);
	apThis->u80 = 6;
	return;
	}
	}
	if (apThis->u80 == 7)
	{
	unsigned char r2 = CombatPath_StartRetryWaitTimer(apThis);
	unsigned int v0 = (unsigned char)r2 ? 9 : 6;
	unsigned int v1;
	v1 = 6;
	if ((v0) != 6)
	{
	v1 = apThis->u14;
	}
	CombatPath_SetState(apThis, v1);
	apThis->u80 = v0;
	return;
	}
	float v2 = AITimer_fTimer - apThis->f28;
	if ((v2) >= apThis->f2c)
	{
	CombatPath_Repath(apThis);
	}
}
}   // namespace f4m_14087b090

// @f4 0x14087bfa0
// CombatSharedPathT<CombatCoveredPath>::SaveGame   combatsharedpath.inl:589
namespace f4m_14087bfb0 {
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

// stand-in: BSHandleRefObject (the refcount of a reference)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();          // 08

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long m_refCount;           // 08
};

// src: RTTI (TESObjectREFR)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: RTTI (Actor)
class Actor : public TESObjectREFR
{
};

// src: symbol map (BSPointerHandle<Actor>)
struct ActorHandle
{
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
bool BSPointerHandleManagerInterface_GetSmartPointer_3(ActorHandle& handle, Actor*& actor);

// src: reasoned name (counted actor pointer returned by a handle lookup)
struct ActorPointer
{
    Actor* m_pointer;
};

// src: reasoned name (resolves an actor handle to a counted pointer)
inline ActorPointer LookupActor(const ActorHandle& h)
{
    ActorHandle handle = h;
    ActorPointer actor;
    actor.m_pointer = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_3(handle, actor.m_pointer);
    return actor;
}

// src: symbol map (BSPointerHandle<TESObjectREFR>)
struct ObjectRefHandle
{
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
bool BSPointerHandleManagerInterface_GetSmartPointer(ObjectRefHandle& handle, TESObjectREFR*& ref);

// src: reasoned name (counted reference pointer returned by a handle lookup)
struct RefPointer
{
    TESObjectREFR* m_pointer;
};

// src: reasoned name (resolves a reference handle to a counted pointer)
inline RefPointer LookupRef(const ObjectRefHandle& h)
{
    ObjectRefHandle handle = h;
    RefPointer ref;
    ref.m_pointer = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(handle, ref.m_pointer);
    return ref;
}

// src: PC_PDB_2019 (NiPoint3)
struct NiPoint3
{
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other) { x = other.x; y = other.y; z = other.z; return *this; }

    float x, y, z;
};

// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveVariableSizedValue(uint32_t value);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(value);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            ExpandBuffer(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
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

// src: PC_PDB_2019 (CombatSharedObject)
class CombatSharedObject : public CombatObject
{
};

class CombatObjectSaveLoadManager;
class CombatObjectSharedSaveLoadManager;
class BGSLoadGameBuffer;

// src: symbol map (CombatObjectT<T, Manager, BGSSaveGameBuffer, BGSLoadGameBuffer>)
template <class T, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public T
{
public:
    static void Save(SaveBuffer* apSaveGameBuffer, T* apObject);
    static void SavePointer(SaveBuffer* apSaveGameBuffer, T* apObject);
};

typedef CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> CombatObjectSaved;
typedef CombatObjectT<CombatSharedObject, CombatObjectSharedSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> CombatSharedObjectSaved;

// src: symbol map (NiPointer<T>)
template <class T>
struct NiPointer
{
    T* m_pObject;
};

class BSTSmartPointerIntrusiveRefCount;

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* m_pointer;
};

// src: symbol map (BSTArray<T, BSTArrayHeapAllocator>)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) const { return static_cast<T*>(data)[index]; }
};

class BSPathingSolution;

// src: PC_PDB_2019 (BSPathingStreamWrite)
class BSPathingStreamWrite
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    // src: reasoned name (slot 13, writes a pathing solution)
    virtual void WritePathingSolution(const BSTSmartPointer<BSPathingSolution>& arPath);
};

// src: PC_PDB_2019 (PathingStreamSaveGame)
class PathingStreamSaveGame : public BSPathingStreamWrite
{
public:
    PathingStreamSaveGame(BGSSaveGameBuffer* apSaveGameBuffer);
    // src: symbol map (PathingStreamSaveGame::~PathingStreamSaveGame); out of line, called explicitly
    void PathingStreamSaveGame_dtor();

    BGSSaveGameBuffer* pBuffer;
};

// src: PC_PDB_2019 (AITimer)
class AITimer
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    float fStartTime;
    float fTargetTime;
};

// src: symbol map (CombatFlagsT<int>)
template <class T>
class CombatFlagsT
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    T iFlags;
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath : public CombatObjectSaved
{
public:
    enum STATE
    {
    };

    uint8_t pad10[0x70 - 0x10];
};

// src: PC_PDB_2019 (CombatCoveredPath)
class CombatCoveredPath : public CombatPath
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    uint8_t pad70[0x78 - 0x70];
};

class CombatMovementRequest : public CombatSharedObjectSaved
{
};

// src: PC_PDB_2019 (CombatSharedPathT<T>)
template <class T>
class CombatSharedPathT : public T
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    // src: reasoned name (saves the form ID of the actor behind a handle)
    static void SaveActor(BGSSaveGameBuffer* buffer, const ActorHandle& handle)
    {
        ActorPointer actor = LookupActor(handle);
        buffer->SaveFormID(actor.m_pointer, 0);
        if (actor.m_pointer)
            actor.m_pointer->DecRefHandle();
    }

    BSTSmartPointer<BSPathingSolution> spPath;              // 78
    NiPointer<CombatPath> spMeetPartnerPath;                // 80
    NiPointer<CombatPath> spPartnerPath;                    // 88
    NiPointer<CombatPath> spPartnerFollowPath;              // 90
    NiPointer<CombatMovementRequest> spMovementRequest;     // 98
    BSTArray<ActorHandle> PartnerArray;                     // a0
    CombatPath::STATE eInternalState;                       // b8
    CombatFlagsT<int> InternalFlags;                        // bc
    AITimer UpdateTimer;                                    // c0
    float fPathLength;                                      // c8
    float fFollowPathLength;                                // cc
};

// src: PC_PDB_2019 0x14087bfb0
template <>
void CombatSharedPathT<CombatCoveredPath>::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    CombatCoveredPath::SaveGame(apSaveGameBuffer);
    PathingStreamSaveGame stream(apSaveGameBuffer);
    BSPathingStreamWrite& writer = stream;
    writer.WritePathingSolution(spPath);
    CombatObjectSaved::Save(apSaveGameBuffer, spMeetPartnerPath.m_pObject);
    CombatObjectSaved::Save(apSaveGameBuffer, spPartnerPath.m_pObject);
    CombatObjectSaved::Save(apSaveGameBuffer, spPartnerFollowPath.m_pObject);
    CombatSharedObjectSaved::SavePointer(apSaveGameBuffer, spMovementRequest.m_pObject);
    const BSTArray<ActorHandle>* partners = &PartnerArray;
    const uint32_t count = partners ? PartnerArray.size : 0;
    apSaveGameBuffer->SaveVariableSizedValue(count);
    for (uint32_t i = 0; i < count; ++i)
        SaveActor(apSaveGameBuffer, (*partners)[i]);
    apSaveGameBuffer->SaveDataEndian(&eInternalState, 4, 4, 0);
    InternalFlags.SaveGame(apSaveGameBuffer);
    UpdateTimer.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->Write(fPathLength);
    apSaveGameBuffer->Write(fFollowPathLength);
    stream.PathingStreamSaveGame_dtor();
}
}   // namespace f4m_14087bfb0

// @f4 0x14087c1a0
// CombatSharedPathT<CombatPath>::SaveGame   combatsharedpath.inl:589
namespace f4m_14087c1b0 {
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

// stand-in: BSHandleRefObject (the refcount of a reference)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();          // 08

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long m_refCount;           // 08
};

// src: RTTI (TESObjectREFR)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: RTTI (Actor)
class Actor : public TESObjectREFR
{
};

// src: symbol map (BSPointerHandle<Actor>)
struct ActorHandle
{
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
bool BSPointerHandleManagerInterface_GetSmartPointer_3(ActorHandle& handle, Actor*& actor);

// src: reasoned name (counted actor pointer returned by a handle lookup)
struct ActorPointer
{
    Actor* m_pointer;
};

// src: reasoned name (resolves an actor handle to a counted pointer)
inline ActorPointer LookupActor(const ActorHandle& h)
{
    ActorHandle handle = h;
    ActorPointer actor;
    actor.m_pointer = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_3(handle, actor.m_pointer);
    return actor;
}

// src: symbol map (BSPointerHandle<TESObjectREFR>)
struct ObjectRefHandle
{
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
bool BSPointerHandleManagerInterface_GetSmartPointer(ObjectRefHandle& handle, TESObjectREFR*& ref);

// src: reasoned name (counted reference pointer returned by a handle lookup)
struct RefPointer
{
    TESObjectREFR* m_pointer;
};

// src: reasoned name (resolves a reference handle to a counted pointer)
inline RefPointer LookupRef(const ObjectRefHandle& h)
{
    ObjectRefHandle handle = h;
    RefPointer ref;
    ref.m_pointer = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(handle, ref.m_pointer);
    return ref;
}

// src: PC_PDB_2019 (NiPoint3)
struct NiPoint3
{
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other) { x = other.x; y = other.y; z = other.z; return *this; }

    float x, y, z;
};

// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveVariableSizedValue(uint32_t value);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(value);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            ExpandBuffer(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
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

// src: PC_PDB_2019 (CombatSharedObject)
class CombatSharedObject : public CombatObject
{
};

class CombatObjectSaveLoadManager;
class CombatObjectSharedSaveLoadManager;
class BGSLoadGameBuffer;

// src: symbol map (CombatObjectT<T, Manager, BGSSaveGameBuffer, BGSLoadGameBuffer>)
template <class T, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public T
{
public:
    static void Save(SaveBuffer* apSaveGameBuffer, T* apObject);
    static void SavePointer(SaveBuffer* apSaveGameBuffer, T* apObject);
};

typedef CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> CombatObjectSaved;
typedef CombatObjectT<CombatSharedObject, CombatObjectSharedSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> CombatSharedObjectSaved;

// src: symbol map (NiPointer<T>)
template <class T>
struct NiPointer
{
    T* m_pObject;
};

class BSTSmartPointerIntrusiveRefCount;

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* m_pointer;
};

// src: symbol map (BSTArray<T, BSTArrayHeapAllocator>)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) const { return static_cast<T*>(data)[index]; }
};

class BSPathingSolution;

// src: PC_PDB_2019 (BSPathingStreamWrite)
class BSPathingStreamWrite
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    // src: reasoned name (slot 13, writes a pathing solution)
    virtual void WritePathingSolution(const BSTSmartPointer<BSPathingSolution>& arPath);
};

// src: PC_PDB_2019 (PathingStreamSaveGame)
class PathingStreamSaveGame : public BSPathingStreamWrite
{
public:
    PathingStreamSaveGame(BGSSaveGameBuffer* apSaveGameBuffer);
    // src: symbol map (PathingStreamSaveGame::~PathingStreamSaveGame); out of line, called explicitly
    void PathingStreamSaveGame_dtor();

    BGSSaveGameBuffer* pBuffer;
};

// src: PC_PDB_2019 (AITimer)
class AITimer
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    float fStartTime;
    float fTargetTime;
};

// src: symbol map (CombatFlagsT<int>)
template <class T>
class CombatFlagsT
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    T iFlags;
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath : public CombatObjectSaved
{
public:
    enum STATE
    {
    };

    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    uint8_t pad10[0x40 - 0x10];
};

class CombatMovementRequest : public CombatSharedObjectSaved
{
};

// src: PC_PDB_2019 (CombatSharedPathT<T>)
template <class T>
class CombatSharedPathT : public T
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    // src: reasoned name (saves the form ID of the actor behind a handle)
    static void SaveActor(BGSSaveGameBuffer* buffer, const ActorHandle& handle)
    {
        ActorPointer actor = LookupActor(handle);
        buffer->SaveFormID(actor.m_pointer, 0);
        if (actor.m_pointer)
            actor.m_pointer->DecRefHandle();
    }

    BSTSmartPointer<BSPathingSolution> spPath;              // 40
    NiPointer<CombatPath> spMeetPartnerPath;                // 48
    NiPointer<CombatPath> spPartnerPath;                    // 50
    NiPointer<CombatPath> spPartnerFollowPath;              // 58
    NiPointer<CombatMovementRequest> spMovementRequest;     // 60
    BSTArray<ActorHandle> PartnerArray;                     // 68
    CombatPath::STATE eInternalState;                       // 80
    CombatFlagsT<int> InternalFlags;                        // 84
    AITimer UpdateTimer;                                    // 88
    float fPathLength;                                      // 90
    float fFollowPathLength;                                // 94
};

// src: PC_PDB_2019 0x14087c1b0
template <>
void CombatSharedPathT<CombatPath>::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    CombatPath::SaveGame(apSaveGameBuffer);
    PathingStreamSaveGame stream(apSaveGameBuffer);
    BSPathingStreamWrite& writer = stream;
    writer.WritePathingSolution(spPath);
    CombatObjectSaved::Save(apSaveGameBuffer, spMeetPartnerPath.m_pObject);
    CombatObjectSaved::Save(apSaveGameBuffer, spPartnerPath.m_pObject);
    CombatObjectSaved::Save(apSaveGameBuffer, spPartnerFollowPath.m_pObject);
    CombatSharedObjectSaved::SavePointer(apSaveGameBuffer, spMovementRequest.m_pObject);
    const BSTArray<ActorHandle>* partners = &PartnerArray;
    const uint32_t count = partners ? PartnerArray.size : 0;
    apSaveGameBuffer->SaveVariableSizedValue(count);
    for (uint32_t i = 0; i < count; ++i)
        SaveActor(apSaveGameBuffer, (*partners)[i]);
    apSaveGameBuffer->SaveDataEndian(&eInternalState, 4, 4, 0);
    InternalFlags.SaveGame(apSaveGameBuffer);
    UpdateTimer.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->Write(fPathLength);
    apSaveGameBuffer->Write(fFollowPathLength);
    stream.PathingStreamSaveGame_dtor();
}
}   // namespace f4m_14087c1b0

// @f4 0x14087c9a0
// CombatNavmeshSearchT<CombatPathingGoalPolicyWithdraw,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyWithdraw> >::Search   combatpathbuilder.inl:305
namespace f4m_14087c9b0 {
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

extern int32_t BSTArray_ForEach_3(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach_3(Shapes, fn) == 1;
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
            if (BSTArray_ForEach_3(spSearchArea->Shapes, fn) != 1) {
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

class CombatPathingGoalPolicyWithdraw {
public:
    uint8_t unk00[8];
    bool GetGoalLocation(NiPoint3&) { return false; }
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

class CombatPathingSearchPolicyWithdraw {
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

// src: PC_PDB_2019 0x14087c9b0
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyWithdraw> >::Search()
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
                NiPoint3 goalLocation;
                if (this->GetGoalLocation(goalLocation)) {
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
        }
        eState = state;
    }

    if (eState != STATE_SEARCHING && !spRequest->CheckSearchCompleted(this)) {
        eState = STATE_FAILED;
    }
    return eState;
}
}   // namespace f4m_14087c9b0

// @f4 0x14087cb10
// CombatNavmeshSearchT<CombatPathingGoalPolicyWithdraw,CombatPathingSearchPolicyWithdraw>::Search   combatpathbuilder.inl:305
namespace f4m_14087cb20 {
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

extern int32_t BSTArray_ForEach_3(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach_3(Shapes, fn) == 1;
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
            if (BSTArray_ForEach_3(spSearchArea->Shapes, fn) != 1) {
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

class CombatPathingGoalPolicyWithdraw {
public:
    uint8_t unk00[8];
    bool GetGoalLocation(NiPoint3&) { return false; }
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

class CombatPathingSearchPolicyWithdraw {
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

// src: PC_PDB_2019 0x14087cb20
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw >::Search()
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
                NiPoint3 goalLocation;
                if (this->GetGoalLocation(goalLocation)) {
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
        }
        eState = state;
    }

    if (eState != STATE_SEARCHING && !spRequest->CheckSearchCompleted(this)) {
        eState = STATE_FAILED;
    }
    return eState;
}
}   // namespace f4m_14087cb20

// @f4 0x14087d630
// BSTBTreePolicy<unsigned __int64,AStarNode<CombatNavmeshSearchNode,BSFastNavmeshEdgeHandle> *,AStarSearch<CombatNavmeshSearchNode,BSFastNavmeshEdgeHandle,3>::MapEntry,BSTObjectArenaHeapAlloc,2048,0>::S   bstbtree.h:259
namespace f4m_14087d640 {
struct TreeKey_14087d640 {
    uint64_t low;
    uint64_t high;
};

struct TreeNode_14087d640 {
    TreeKey_14087d640 keys[84];
    TreeNode_14087d640* children[85];
    uint32_t keyCount;
};

struct TreeSplit_14087d640 {
    TreeKey_14087d640 key;
    TreeNode_14087d640* right;
    TreeSplit_14087d640() : right(0) {}
};

struct TreePosition_14087d640 {
    uint8_t* slot;
    uint32_t added;
    TreePosition_14087d640(uint8_t* where) : slot(where), added(1) {}
};

struct Tree_14087d640;
void* BSTObjectArenaHeapAlloc_Allocate(Tree_14087d640* tree, uint32_t blockSize);
bool BSTBTreePolicy_InsertEntry(Tree_14087d640* tree, TreeNode_14087d640* node, uint32_t& splitNeeded,
                   TreeSplit_14087d640& split, const TreeKey_14087d640& key, const uint64_t& value,
                   TreePosition_14087d640& position, bool replace);

struct Tree_14087d640 {
    uint32_t count;
    uint32_t capacity;
    TreeNode_14087d640* root;
    TreeNode_14087d640* freeList;

    TreeNode_14087d640* AllocNode() {
        TreeNode_14087d640* node = freeList;
        if (node) {
            freeList = node->children[0];
        } else {
            node = (TreeNode_14087d640*)BSTObjectArenaHeapAlloc_Allocate(this, 0x800);
            capacity += 0x54;
        }
        return node;
    }
};

bool BSTBTreePolicy_SetAtImpl(Tree_14087d640* tree, const TreeKey_14087d640& key, const uint64_t& value) {
    if (tree->root == 0) {
        TreeNode_14087d640* first = tree->AllocNode();
        first->keyCount = 0;
        tree->root = first;
        first->children[0] = 0;
    }
    TreeNode_14087d640* oldRoot = tree->root;
    TreeSplit_14087d640 split;
    uint32_t splitNeeded = 0;
    uint8_t found;
    TreePosition_14087d640 position(&found);
    bool inserted = BSTBTreePolicy_InsertEntry(tree, oldRoot, splitNeeded, split, key, value, position, false);
    if (splitNeeded) {
        TreeNode_14087d640* newRoot = tree->AllocNode();
        newRoot->keyCount = 1;
        newRoot->children[0] = oldRoot;
        newRoot->keys[0] = split.key;
        newRoot->children[1] = split.right;
        tree->root = newRoot;
    }
    tree->count += position.added;
    return inserted;
}
}   // namespace f4m_14087d640

// @f4 0x14087dbf0
// BSTArray<CombatProblematicTargets::Target,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_14087dc00 {
struct CombatProblematicTargets_Target;  // CombatProblematicTargets::Target
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<CombatProblematicTargets::Target, BSTArrayHeapAllocator>
struct CombatProblematicTargets_TargetArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
    // BSTArray::ConstructItems  // src: modding community (Buffout 4 PDB)
    void BSTArray_ConstructDefaultItems(uint32_t start, uint32_t count);
};

// Sets the item count, growing the block when needed and constructing the new items (the items need no
// destructor); false when the block could not grow.
bool CombatProblematicTargets_TargetArray::SetSize(uint32_t newSize)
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
            result = BSTArrayHeapAllocator_Allocate(this, newSize, 8  /* sizeof(CombatProblematicTargets::Target) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, 8  /* sizeof(CombatProblematicTargets::Target) */);
        }
        if (result) {
            BSTArray_ConstructDefaultItems(size, newSize - size);
        }
    } else if (newSize >= size) {
        BSTArray_ConstructDefaultItems(size, newSize - size);
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_14087dc00

// @f4 0x14087e0b0
// CombatPathingRequestGeneric<CombatPathingGoalPolicyWithdraw,CombatPathingSearchPolicyWithdraw>::SetupSearch   combatpathingrequestgeneric.inl:30
namespace f4m_14087e0c0 {
struct Vec3_14087e0c0 {
    uint32_t x, y, z;
};

struct Quad_14087e0c0 {
    uint32_t e, f, g, h;
};

class CombatPathingGoalPolicyWithdraw {
public:
    uint64_t a;
    Vec3_14087e0c0 pos;
    Quad_14087e0c0 quad;
    uint32_t pad;
};

class CombatPathingSearchPolicyWithdraw {
public:
    uint64_t a, b, c;
    uint32_t d;
};

class CombatNavmeshSearch {
public:
    template <class T> T* GetGoalPolicy();
    template <class T> T* GetSearchPolicy();
};

class CombatPathingRequest {
public:
    bool CombatPathingRequest_SetupSearch(CombatNavmeshSearch* apSearch);
    char pad[0x168];
};

class CombatPathingRequestGeneric_14087e0c0 : public CombatPathingRequest {
public:
    bool CombatPathingRequestGeneric_SetupSearch(CombatNavmeshSearch* apSearch);

    CombatPathingGoalPolicyWithdraw GoalData;       // 0x168
    CombatPathingSearchPolicyWithdraw SearchData;   // 0x190
};

bool CombatPathingRequestGeneric_14087e0c0::CombatPathingRequestGeneric_SetupSearch(CombatNavmeshSearch* apSearch)
{
    bool result = CombatPathingRequest_SetupSearch(apSearch);
    if (result)
    {
        CombatPathingGoalPolicyWithdraw* goal = apSearch->GetGoalPolicy<CombatPathingGoalPolicyWithdraw>();
        if (goal)
        {
            goal->a = GoalData.a;
            goal->pos = GoalData.pos;
            goal->quad = GoalData.quad;
        }
        CombatPathingSearchPolicyWithdraw* search = apSearch->GetSearchPolicy<CombatPathingSearchPolicyWithdraw>();
        if (search)
        {
            search->a = SearchData.a;
            search->b = SearchData.b;
            search->c = SearchData.c;
            search->d = SearchData.d;
        }
    }
    return result;
}
}   // namespace f4m_14087e0c0

// @f4 0x14087eee0
// CombatBehaviorDynamicSelector<ConditionalChildSelector>::Update   combatbehaviorflowcontrol.inl:217
namespace f4m_14087eef0 {
#pragma warning(disable:4800)

// src: PC_PDB_2019 0x14087eef0
// CombatBehaviorDynamicSelector<ConditionalChildSelector>::Update

class CombatBehaviorTreeNode;
class CombatBehaviorThread;

class CombatBehavior {
protected:
    void StartChildThread(CombatBehaviorThread* thread, unsigned int childIndex, bool force) const;
};

class CombatBehaviorNode : public CombatBehavior {
};

class ConditionalChildSelector {
public:
    unsigned int SelectChild(const CombatBehaviorTreeNode* node, unsigned int index) const;
};

class CombatBehaviorThread {
public:
    void Ascend();
    void Abort();
    void SetFailed(bool failed);

    char reserved0[0x138];
    CombatBehaviorTreeNode* pActiveChild;
    char reserved1[8];
    unsigned int uiStatus;
    char reserved2[4];
    unsigned int uiFlags;
};

struct AITimer {
    float fTime;
    float fInterval;

    void Set(float time, float interval) { fTime = time; fInterval = interval; }
};

extern float AITimer_fTimer;
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

template <class Selector>
class CombatBehaviorDynamicSelector : public CombatBehaviorNode, public Selector {
public:
    CombatBehaviorThread* pChildThread;
    unsigned int uiCurrentChild;
    float fInterval;
    AITimer UpdateTimer;

    void Update();
};

// src: PC_PDB_2019 0x14087eef0
void CombatBehaviorDynamicSelector<ConditionalChildSelector>::Update()
{
    CombatBehaviorThread* current = CombatBehaviorController_pCurrentThread;
    if (pChildThread->pActiveChild == 0) {
        unsigned int status = pChildThread->uiStatus;
        if (status == 2) {
            if (uiCurrentChild != (unsigned int)-1) {
                StartChildThread(pChildThread, uiCurrentChild, true);
                UpdateTimer.Set(AITimer_fTimer, fInterval);
            } else {
                current->SetFailed(true);
                current->Ascend();
            }
            return;
        }
        if (status == 1) {
            current->SetFailed(static_cast<bool>(status));
        }
        CombatBehaviorController_pCurrentThread->Ascend();
        return;
    }

    if (AITimer_fTimer - UpdateTimer.fTime >= UpdateTimer.fInterval) {
        if (pChildThread->uiStatus == 2) {
            return;
        }
        unsigned int selected = ConditionalChildSelector::SelectChild(current->pActiveChild, (unsigned int)-1);
        if (selected != uiCurrentChild) {
            uiCurrentChild = selected;
            pChildThread->Abort();
            CombatBehaviorController_pCurrentThread->uiFlags |= 1u;
        } else {
            UpdateTimer.Set(AITimer_fTimer, fInterval);
        }
    }
}
}   // namespace f4m_14087eef0

// @f4 0x14087f370
// CombatSharedPathT<CombatCoveredPath>::Update   combatsharedpath.inl:94
namespace f4m_14087f380 {
uint64_t CombatCoveredPath_Update(uint64_t);
uint64_t CombatPath_SetLastState(uint64_t, uint32_t);
uint64_t CombatSharedPathT_UpdateQueuedPath(uint64_t);
uint64_t CombatPath_SetState(uint64_t, uint32_t);
uint64_t CombatSharedPathT_UpdatePartnerSearch(uint64_t);
uint64_t CombatSharedPathT_UpdatePartner(uint64_t);
uint64_t CombatSharedPathT_UpdatePath(uint64_t);

void CombatSharedPathT_Update(uint64_t arg1)
{
    const uint32_t value91 = *reinterpret_cast<const uint32_t*>(arg1 + 0x14);
    if (!(static_cast<uint32_t>(static_cast<uint64_t>(value91) - 0x4) <= 2)) {
        CombatPath_SetLastState(arg1, value91);
        const uint32_t value301 = *reinterpret_cast<const uint32_t*>(arg1 + 0xb8);
        if (!(value301 != 2)) {
            CombatSharedPathT_UpdatePath(arg1);
        } else {
            if (!(((value301 + 0xfffffff9u) & 0xfffffffdu) == 0)) {
                const uint64_t value641 = *reinterpret_cast<const uint64_t*>(arg1 + 0x98);
                if (!(value641 == 0)) {
                    CombatSharedPathT_UpdatePartner(arg1);
                } else {
                    const uint64_t value841 = *reinterpret_cast<const uint64_t*>(arg1 + 0x78);
                    if (!(value841 == 0)) {
                        CombatSharedPathT_UpdatePartnerSearch(arg1);
                    } else {
                        CombatPath_SetState(arg1, 6);
                        *reinterpret_cast<uint32_t*>(arg1 + 0xb8) = 6;
                    }
                }
            } else {
                CombatSharedPathT_UpdateQueuedPath(arg1);
            }
        }
    } else {
        if (!(value91 != 4)) {
            CombatCoveredPath_Update(arg1);
        }
    }
}
}   // namespace f4m_14087f380

// @f4 0x14087f420
// CombatSharedPathT<CombatPath>::Update   combatsharedpath.inl:94
namespace f4m_14087f430 {
struct PathSegment;

struct SharedCombatPath
{
    void* virtualFunctions;
    uint64_t unknown08;
    uint32_t unknown10;
    uint32_t state;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t unknown38;
    PathSegment* firstSegment;
    uint64_t unknown48;
    uint64_t unknown50;
    uint64_t unknown58;
    PathSegment* nextSegment;
    uint64_t unknown68;
    uint64_t unknown70;
    uint64_t unknown78;
    uint32_t phase;
};

void CombatPath_SetLastState(SharedCombatPath* path, uint32_t state);
void CombatPath_SetState(SharedCombatPath* path, uint32_t state);
void CombatSharedPathT_UpdatePath_2(SharedCombatPath* path);
void CombatSharedPathT_UpdateQueuedPath_2(SharedCombatPath* path);
void CombatSharedPathT_UpdatePartner_2(SharedCombatPath* path);
void CombatSharedPathT_UpdatePartnerSearch_2(SharedCombatPath* path);
void CombatPath_Update(SharedCombatPath* path);

void CombatSharedPathT_Update_2(SharedCombatPath* path)
{
    uint32_t state = path->state;
    // Advance the path only outside states 4 through 6.
    if (state - 4 > 2)
    {
        CombatPath_SetLastState(path, state);
        if (path->phase == 2)
        {
            return CombatSharedPathT_UpdatePath_2(path);
        }
        if (path->phase == 7 || path->phase == 9)
        {
            return CombatSharedPathT_UpdateQueuedPath_2(path);
        }
        if (path->nextSegment)
        {
            return CombatSharedPathT_UpdatePartner_2(path);
        }
        if (path->firstSegment)
        {
            return CombatSharedPathT_UpdatePartnerSearch_2(path);
        }
        CombatPath_SetState(path, 6);
        path->phase = 6;
    }
    else if (state == 4)
    {
        return CombatPath_Update(path);
    }
}
}   // namespace f4m_14087f430

// @f4 0x140881f00
// CombatBehaviorChildSelector<ConditionalChildSelector>::Validate   combatbehaviorflowcontrol.inl:65
namespace f4m_140881f10 {
bool CombatBehaviorNode_Validate(void* apThis);
bool ConditionalChildSelector_Validate(void* apThis);

bool CombatBehaviorChildSelector_Validate(void* apThis)
{
	bool bA = CombatBehaviorNode_Validate(apThis);
	if (!ConditionalChildSelector_Validate(apThis))
		bA = false;
	return bA;
}
}   // namespace f4m_140881f10

// @f4 0x140882270
// BSTArray<CombatProblematicTargets::Target,BSTArrayHeapAllocator>::begin   bstarray.inl:286
namespace f4m_140882280 {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner_140882280 {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* BSTArray_begin_4(Owner_140882280* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace f4m_140882280

// @f4 0x140882340
// BSTArray<CombatProblematicTargets::Target,BSTArrayHeapAllocator>::end   bstarray.inl:308
namespace f4m_140882350 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_end_4(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace f4m_140882350

// @f4 0x142a70f40
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a70f50 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a70f50

// @f4 0x142a70f50
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142a70f60 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a70f60

// @f4 0x142a70f60
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a70f70 {
void destroy_MaxKeyValue_5();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142a70f70

// @f4 0x142a71250
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a71260 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a71260

// @f4 0x142a712f0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a71300 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a594d4;
extern float DAT_145a594d8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a594d4 = fBS2HkScaleSC_f;
	DAT_145a594d8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a71300

// @f4 0x142a71320
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a71330 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a594c4;
extern float DAT_145a594c8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a594c4 = fHk2BSScaleSC;
	DAT_145a594c8 = fHk2BSScaleSC;
}
}   // namespace f4m_142a71330

// @f4 0x142bc4d80
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bc4d90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bc4d90

// @f4 0x142bc4d90
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bc4da0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bc4da0

// @f4 0x142bc4da0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bc4db0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bc4db0
