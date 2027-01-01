#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <windows.h>
#include <intrin.h>
#include <emmintrin.h>
#include <stdint.h>
#include <float.h>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <new>
#include <type_traits>
#include <atomic>
#include <string.h>
#include "MemoryManager.h"
#include <cstdint>

// @f4 0x1410dfff0
// CombatBehaviorContextAvoidThreat::ProcessThreats   combatbehavioravoidthreat.cpp:152
namespace f4m_1410e0000 {
class Actor;
class TESObjectREFR;

extern unsigned BSUntypedPointerHandle_hNull;
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void IncRefCount() throw() { _InterlockedIncrement(&uiRefCount); }
  void Delete() throw() { DeleteThis(); }
  void DecRefCount() throw() {
    if (((unsigned)_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
      Delete();
  }
  long uiRefCount;
};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) throw() {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
  unsigned iBits;
};

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle() {}
  template <class U> BSPointerHandle(const BSPointerHandle<U, Handle> &aRhs) { this->iBits = aRhs.iBits; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > HandleType;
  static bool GetSmartPointer(const HandleType &aHandle, NiPointer<T> &spSmartPointerOut) throw();
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const HandleType &aHandle, NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;

class TESForm {
public:
  virtual ~TESForm();
  char formData[0x18];
};
class Actor;
extern bool Actor_IsPathing(const Actor *self) throw();

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char refData[0x128 - 0x30];
};
class Actor : public TESObjectREFR {
public:
  bool CanMove() const throw();
  bool IsPathing() const throw() { return Actor_IsPathing(this); }
};


template <class T, class Allocator = BSTArrayHeapAllocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
  T *begin() {
    T *first;
    if (!size)
      first = 0;
    else
      first = static_cast<T *>(this->data);
    return first;
  }
  T *end() {
    T *last;
    if (!size)
      last = 0;
    else
      last = static_cast<T *>(this->data) + size;
    return last;
  }
};


class CombatThreat;

// The time stamp AI code uses; default-constructed it is "never".
struct AITimeStamp {
  float fTime;
  AITimeStamp() : fTime(-FLT_MAX) {}
};

// The controller-owned state this behaviour reads (invented name: the PDB gives none here).
struct CombatAvoidThreatState {
  char statePad[0x68];
  AITimeStamp PathStartedTimeStamp;
  char statePad2[0x80 - 0x6c];
  BSTArray<NiPointer<CombatThreat> > Threats;
};

struct ActorSource {
  Actor *pDirect;
  ActorHandle hActor;
  ActorSource(Actor *apActor, const ActorHandle &ahActor) throw()
      : pDirect(apActor), hActor(apActor ? *reinterpret_cast<const ActorHandle *>(&BSUntypedPointerHandle_hNull) : ahActor) {}
};
struct ActorRef {
  NiPointer<Actor> spHeld;
  Actor *pActor;
  ActorRef(const ActorSource &arSource) throw() {
    if (arSource.hActor.iBits) {
      ActorManager::GetSmartPointer(arSource.hActor, spHeld);
      pActor = spHeld;
    } else
      pActor = arSource.pDirect;
  }
  operator Actor *() const { return pActor; }
  Actor *operator->() const { return pActor; }
};

class CombatController {
public:
  char behaviorState[0x48];
  CombatAvoidThreatState *pAvoidThreatState;
  char behaviorState2[0x68 - 0x50];
  ActorHandle hAttacker, hTarget;
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
};
struct CombatBehaviorController {
  char state[0x68];
  CombatController *pCombatController;
};
struct CombatBehaviorThread {
  char stackAndExecutionState[0x158];
  CombatBehaviorController *pController;
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;
static inline CombatController *GetCombatController() {
  return CombatBehaviorController_pCurrentThread->pController->pCombatController;
}

class CombatThreat {
public:
  virtual ~CombatThreat();
  long references;
  void DecRefCount() throw();
};

template <class T> class CombatBehaviorContext {};
class CombatBehaviorContextAvoidThreat : public CombatBehaviorContext<CombatBehaviorContextAvoidThreat> {
public:
  NiPointer<CombatThreat> spThreat;
  bool ProcessThreats();
};

// The per-threat visitor: a lambda capturing this and the path start time (out of line in the game).
struct ProcessThreatFunctor {
  CombatBehaviorContextAvoidThreat *pThis;
  AITimeStamp *pPathStartedTimeStamp;
  int lambda_627558ed_op_call(NiPointer<CombatThreat> &arThreat) const throw();
};

// src: PC_PDB_2019 0x1410e0000
bool CombatBehaviorContextAvoidThreat::ProcessThreats() {
  CombatController *pController = GetCombatController();
  ActorRef spattacker(ActorSource(pController->spCachedAttacker, ActorHandle(pController->hAttacker)));
  if (spattacker->CanMove()) {
    AITimeStamp fpathStartedTimeStamp =
        spattacker->IsPathing() ? GetCombatController()->pAvoidThreatState->PathStartedTimeStamp : AITimeStamp();
    ProcessThreatFunctor kFunctor = {this, &fpathStartedTimeStamp};
    BSTArray<NiPointer<CombatThreat> > &rThreats = GetCombatController()->pAvoidThreatState->Threats;
    for (NiPointer<CombatThreat> *pIter = rThreats.begin(), *pEnd = rThreats.end(); pIter != pEnd; ++pIter) {
      if (kFunctor.lambda_627558ed_op_call(*pIter) != 1)
        break;
    }
  }
  return spThreat != 0;
}
}   // namespace f4m_1410e0000

// @f4 0x1410e0840
// CombatBehaviorContextAvoidThreat::SaveGame   combatbehavioravoidthreat.cpp:257
namespace f4m_1410e0850 {
struct Object;
struct Type1_0;

struct Object
{
	Type1_0* p0;
};

struct Type1_0
{
	char pad00[0x10];
	unsigned int u10;
};

void CombatStaticBlackboard_SaveGame();
void BGSSaveGameBuffer_SaveFormID(unsigned __int64, unsigned int, unsigned int);

void CombatBehaviorContextAvoidThreat_SaveGame(Object* apThis, unsigned __int64 auiArg1)
{
	CombatStaticBlackboard_SaveGame();
	Type1_0* v0 = apThis->p0;
	unsigned int v1;
	if (v0)
	{
	v1 = v0->u10;
	}
	else
	{
	v1 = 0;
	}
	BGSSaveGameBuffer_SaveFormID(auiArg1, v1, 0);
}
}   // namespace f4m_1410e0850

// @f4 0x1410e0880
// CombatBehaviorContextAvoidThreat::LoadGame   combatbehavioravoidthreat.cpp:266
namespace f4m_1410e0890 {
uint64_t CombatStaticBlackboard_LoadGame();
uint64_t BGSLoadGameBuffer_LoadFormID(uint64_t, uint64_t);
uint64_t CombatThreatMap_GetThreat(uint64_t, uint32_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface1410e0890_5c {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

extern uint64_t DAT_1458d3478;

uint64_t CombatBehaviorContextAvoidThreat_LoadGame(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    CombatStaticBlackboard_LoadGame();
    outputValue1 = 0;
    BGSLoadGameBuffer_LoadFormID(arg2, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint32_t value421 = outputValue1;
    const uint64_t value461 = DAT_1458d3478;
    const uint64_t callResult531 = CombatThreatMap_GetThreat(value461, value421);
    const uint64_t value581 = *reinterpret_cast<const uint64_t*>(arg1);
    if (value581 == callResult531) {
        return callResult531;
    } else {
        if (!(callResult531 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult531)->value);
        }
        *reinterpret_cast<uint64_t*>(arg1) = callResult531;
        if (value581 == 0) {
            return callResult531;
        } else {
            const uint32_t atomicValue831 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value581)->value));
            if (atomicValue831 != 0) {
                return callResult531;
            } else {
                const uint64_t value891 = *reinterpret_cast<const uint64_t*>(value581);
                const uint64_t callResult921 = reinterpret_cast<DispatchInterface1410e0890_5c*>(value581)->Invoke();
                return callResult921;
            }
        }
    }
}
}   // namespace f4m_1410e0890

// @f4 0x1410e08f0
// CombatBehaviorAvoidThreatBase::Exit   combatbehavioravoidthreat.cpp:277
namespace f4m_1410e0900 {
class CombatPath;
class BSPathingRequest;

// src: RTTI for BSHandleRefObject and its Actor base subobject
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        const unsigned int count =
            _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if ((count & 0x3FF) == 0)
            DeleteThis();
    }
};

// src: RTTI for Actor and TESObjectREFR, position inferred from path restart
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    NiPoint3 position;
};

class Actor : public TESObjectREFR
{
};

// src: PC_PDB_2019 0x140023870
template <class T>
class NiPointer
{
public:
    NiPointer() throw() : pointer(0) {}
    ~NiPointer() throw()
    {
        if (pointer)
            pointer->DecRefCount();
    }

    T* get() const { return pointer; }

    void adopt(T* acquired) throw() { pointer = acquired; }

private:
    T* pointer;
};

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    explicit BSUntypedPointerHandle(unsigned int value) : value(value) {}

    unsigned int GetValue() const { return value; }
    bool HasValue() const { return value != 0; }

private:
    unsigned int value;
};

template <class T, class UntypedHandle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public UntypedHandle
{
public:
    explicit BSPointerHandle(unsigned int value) : UntypedHandle(value) {}
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer) throw(); // Q14: Handle resolution does not unwind the temporary.
};

extern const BSPointerHandle<Actor> BSUntypedPointerHandle_hNull;

// src: reasoned handle lookup inputs for a possibly borrowed actor
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(T* directPointer, const BSPointerHandle<T>& handle) throw() :
        directPointer(directPointer), handle((directPointer ? BSUntypedPointerHandle_hNull : handle).GetValue())
    {
    }

    T* directPointer;
    BSPointerHandle<T> handle;
};

// src: PC_PDB_2019 0x140ff8fd0
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(const CombatHandlePtr<T>& source, NiPointer<T>& owner) throw()
    {
        // Q14: The temporary keeps its reference only until the caller adopts it.
        NiPointer<T>* lookup = new (&lookupStorage) NiPointer<T>();
        if (source.handle.HasValue())
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(source.handle, *lookup);
            T* acquired = lookup->get();
            pointer = acquired;
            owner.adopt(acquired);
        }
        else
        {
            pointer = source.directPointer;
        }
    }

    T* operator->() const { return pointer; }
    operator T*() const { return pointer; }

private:
    typename std::aligned_storage<sizeof(NiPointer<T>), __alignof(NiPointer<T>)>::type lookupStorage;
    T* pointer;
};

// src: PC_PDB_2019 0x1410e0190, attacker fields inferred from handle resolution
class CombatBehaviorContextAvoidThreat
{
public:
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64;
    BSPointerHandle<Actor> attackerHandle;
    uint32_t : 32;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64;
    Actor* attacker;
};

// src: reasoned active context entry
class CombatBehaviorContextEntry
{
public:
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64;
    CombatBehaviorContextAvoidThreat* context;
};

// src: PC_PDB_2019 0x1410c7930, state and active context inferred from exit
class CombatBehaviorThread
{
public:
    enum State
    {
        Aborted = 2
    };

    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64;
    State state;
    uint32_t : 32;
    uint64_t : 64;
    CombatBehaviorContextEntry* activeContext;
};

// src: reasoned thread-local value for the current combat behavior thread
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// src: PC_PDB_2019 0x1410e0900
template <class Context>
class CombatBehaviorContextAction
{
};

template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    operator T*() const { return pointer; }

private:
    T* pointer;
};

struct BSTSmartPointerIntrusiveRefCount;

class CombatBehaviorAvoidThreatBase : public CombatBehaviorContextAction<CombatBehaviorContextAvoidThreat>
{
public:
    void Exit();

protected:
    void RestartInterruptedPath(const NiPoint3& position) throw(); // src: PC_PDB_2019 0x1410e0ad0

private:
    NiPointer<CombatPath> spPath;
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spInterruptedPath;
};

// src: PC_PDB_2019 0x1410e0900
void CombatBehaviorAvoidThreatBase::Exit()
{
    const CombatBehaviorContextAvoidThreat* context = CombatBehaviorController_pCurrentThread->activeContext->context;
    const BSPointerHandle<Actor> attackerHandle = context->attackerHandle;
    const CombatHandlePtr<Actor> attackerSource(context->attacker, attackerHandle);
    NiPointer<Actor> attackerOwner;
    Actor* attacker;
    {
        const CombatHandlePtrProxy<Actor> spattacker(attackerSource, attackerOwner);
        attacker = spattacker;
    }
    if (attacker && spInterruptedPath && CombatBehaviorController_pCurrentThread->state != CombatBehaviorThread::Aborted)
        RestartInterruptedPath(attacker->position);
}
}   // namespace f4m_1410e0900

// @f4 0x1410e09e0
// CombatBehaviorAvoidThreatBase::SaveGame   combatbehavioravoidthreat.cpp:303
namespace f4m_1410e09f0 {
typedef void (*StoredCallback1)(uint64_t, uint64_t);
void CombatObjectT_Save(uint64_t, uint64_t);
void PathingStreamSaveGame_ctor(uint64_t, uint64_t);
void PathingStreamSaveGame_dtor(uint64_t);

void CombatBehaviorAvoidThreatBase_SaveGame(uint64_t *argument1,uint64_t argument2)

{
  int64_t alStack_18 [2];
  
  CombatObjectT_Save((uint64_t)(argument2),(uint64_t)(*argument1));
  PathingStreamSaveGame_ctor((uint64_t)(alStack_18),(uint64_t)(argument2));
  (*reinterpret_cast<const StoredCallback1*>((alStack_18[0] + 0x60)))((uint64_t)(alStack_18), (uint64_t)(argument1 + 1));
  PathingStreamSaveGame_dtor((uint64_t)(alStack_18));
  return;
}
}   // namespace f4m_1410e09f0

// @f4 0x1410e0a40
// CombatBehaviorAvoidThreatBase::LoadGame   combatbehavioravoidthreat.cpp:315
namespace f4m_1410e0a50 {
uint64_t CombatObjectT_Load(uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t PathingStreamLoadGame_ctor(uint64_t, uint64_t);
typedef uint64_t (*MemberCallback1410e0a50_58)(uint64_t, uint64_t);
uint64_t PathingStreamLoadGame_dtor(uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface1410e0a50_3a {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t CombatBehaviorAvoidThreatBase_LoadGame(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    uint64_t outputValue1;
    const uint64_t callResult191 = CombatObjectT_Load(arg2, arg2, arg3, arg4);
    const uint64_t value241 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value241 == callResult191)) {
        if (!(callResult191 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult191)->value);
        }
        *reinterpret_cast<uint64_t*>(arg1) = callResult191;
        if (!(value241 == 0)) {
            const uint32_t atomicValue491 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value241)->value));
            if (!(atomicValue491 != 0)) {
                const uint64_t value551 = *reinterpret_cast<const uint64_t*>(value241);
                reinterpret_cast<DispatchInterface1410e0a50_3a*>(value241)->Invoke();
            }
        }
    }
    PathingStreamLoadGame_ctor(reinterpret_cast<uintptr_t>(&outputValue1), arg2);
    const uint64_t value741 = outputValue1;
    (*reinterpret_cast<const MemberCallback1410e0a50_58*>(value741 + 0x68))(reinterpret_cast<uintptr_t>(&outputValue1), arg1 + 0x8);
    const uint64_t callResult961 = PathingStreamLoadGame_dtor(reinterpret_cast<uintptr_t>(&outputValue1));
    return callResult961;
}
}   // namespace f4m_1410e0a50

// @f4 0x1410e0ac0
// CombatBehaviorAvoidThreatBase::RestartInterruptedPath   combatbehavioravoidthreat.cpp:288
namespace f4m_1410e0ad0 {
class DispatchInterface1410e0ad0_44 {
public:

    virtual uint64_t Invoke(uint32_t, uint64_t, uint64_t) = 0;
};

void CombatBehaviorAvoidThreatBase_RestartInterruptedPath(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (value1 == 0) {
        return;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg2);
    *reinterpret_cast<uint32_t*>(value1 + 0x10) = value2;
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arg2 + 0x4);
    *reinterpret_cast<uint32_t*>(value1 + 0x14) = value4;
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
    *reinterpret_cast<uint32_t*>(value1 + 0x18) = value6;
    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    *reinterpret_cast<uint8_t*>(value8 + 0x3a) = (*reinterpret_cast<const uint8_t*>(value8 + 0x3a) | 2);
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (value10 == 0) {
        return;
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = 0;
    const uint32_t atomicValue12 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value10 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue12 != 0) {
        return;
    }
    reinterpret_cast<DispatchInterface1410e0ad0_44*>(value10)->Invoke(1, arg1, arg4);
    return;
}
}   // namespace f4m_1410e0ad0

// @f4 0x1410e1790
// CombatBehaviorEvadeThreat::SaveGame   combatbehavioravoidthreat.cpp:470
namespace f4m_1410e17a0 {
class TargetVisitor {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void Visit(void* target);
};

struct VisitorStorage {
    void* vtable;
    void* data;
};

struct Actor;
void CombatObjectT_Save(Actor* actor, void* key);
void PathingStreamSaveGame_ctor(VisitorStorage* visitor, Actor* actor);
void PathingStreamSaveGame_dtor(VisitorStorage* visitor);

struct TargetInfo {
    void CombatBehaviorEvadeThreat_SaveGame(Actor* actor);

    void* key;
    uint64_t target;
};

// Updates the actor and visits the target with a temporary visitor.
void TargetInfo::CombatBehaviorEvadeThreat_SaveGame(Actor* actor) {
    CombatObjectT_Save(actor, key);
    VisitorStorage visitor;
    PathingStreamSaveGame_ctor(&visitor, actor);
    reinterpret_cast<TargetVisitor*>(&visitor)->Visit(&target);
    PathingStreamSaveGame_dtor(&visitor);
}
}   // namespace f4m_1410e17a0

// @f4 0x1410e2800
// CombatBehaviorDodgeThreat::SaveGame   combatbehavioravoidthreat.cpp:683
namespace f4m_1410e2810 {
void AITimer_SaveGame(uint64_t, uint64_t);
void PathingStreamSaveGame_ctor(uint64_t, uint64_t);
void PathingStreamSaveGame_dtor(uint64_t);
void CombatObjectT_Save(uint64_t, uint64_t);

void CombatBehaviorDodgeThreat_SaveGame(uint64_t *arg1,uint64_t arg2)
{
  CombatObjectT_Save((uint64_t)(arg2), (uint64_t)(*arg1));
  {
    int64_t value1 [2];
    PathingStreamSaveGame_ctor((uint64_t)(value1), (uint64_t)(arg2));
    (*(void (**)(uint64_t,uint64_t))(value1[0] + 0x60))((uint64_t)(value1), (uint64_t)(arg1 + 1));
    PathingStreamSaveGame_dtor((uint64_t)(value1));
  }
  CombatObjectT_Save((uint64_t)(arg2), (uint64_t)(arg1[2]));
  AITimer_SaveGame((uint64_t)(arg1 + 3), (uint64_t)(arg2));
  AITimer_SaveGame((uint64_t)(arg1 + 4), (uint64_t)(arg2));
  return;
}
}   // namespace f4m_1410e2810

// @f4 0x1410e2880
// CombatBehaviorDodgeThreat::LoadGame   combatbehavioravoidthreat.cpp:694
namespace f4m_1410e2890 {
class AITimer;
class BGSLoadFormBuffer;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class CombatBehaviorAvoidThreatBase;
class CombatObjectSaveLoadManager;

// The engine's reference-counted base: a private stand-in.
// src: PDB 1.10.155 (class name, member names)
// A private stand-in; its name is the shared map's.
// src: PDB 1.10.155 (class size)
class AITimer
{
public:
    // src: PC_PDB_2019 0x140e8f110
    void LoadGame(BGSLoadGameBuffer*);

    uint8_t unknown000[0x8];
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    uint32_t IncRefCount() { return _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    uint32_t DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (newRefCount == 0)
        {
            DeleteThis();
        }
        return newRefCount;
    }

    uint32_t m_uiRefCount;
};

// The engine's counted pointer: a private stand-in. It releases its object through its own Release member.
// src: PDB 1.10.155 (class name, member names, Acquire, Release and their parameter name)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(NULL) {}
    NiPointer(const NiPointer& other) : m_pObject(other.m_pObject)
    {
        if (m_pObject)
        {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer() { Release(m_pObject); }

    T* Acquire(T* apObject)
    {
        if (apObject)
        {
            apObject->IncRefCount();
        }
        return apObject;
    }
    void Release(T* apObject)
    {
        if (apObject)
        {
            apObject->DecRefCount();
        }
    }

    NiPointer& operator=(const NiPointer& rhs)
    {
        if (m_pObject != rhs.m_pObject)
        {
            T* pOld = m_pObject;
            m_pObject = Acquire(rhs.m_pObject);
            Release(pOld);
        }
        return *this;
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOld);
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class CombatBehaviorDodgeThreat;
class CombatAimController;

class CombatBehaviorAvoidThreatBase
{
public:
    // src: PC_PDB_2019 0x1410e0a50
    void LoadGame(BGSLoadFormBuffer*);

    uint8_t unknown000[0x10];
};

class CombatBehaviorDodgeThreat : public CombatBehaviorAvoidThreatBase
{
public:
    void LoadGame(BGSLoadFormBuffer*);

    NiPointer<CombatAimController> spAimController;
    AITimer unknown018;
    AITimer unknown020;
};

class CombatObject : public NiRefObject
{
public:
};

class CombatAimController : public CombatObject
{
public:
};

template <class, class, class, class> class CombatObjectT;
template <>
class CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>
{
public:
    // src: PC_PDB_2019 0x14108b190
    static CombatObject* Load(BGSLoadGameBuffer*);
};

class BGSLoadGameBuffer
{
};

class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
};

// src: PC_PDB_2019 0x1410e2890 (function name)
// src: PDB 1.10.155 (parameter names, class names, member names, member types, base classes)
void CombatBehaviorDodgeThreat::LoadGame(BGSLoadFormBuffer* loadGameBuffer)
{
    CombatObject* entry;

    CombatBehaviorAvoidThreatBase::LoadGame(loadGameBuffer);
    entry = CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(loadGameBuffer);
    this->spAimController = static_cast<CombatAimController*>(entry);
    this->unknown018.LoadGame(loadGameBuffer);
    this->unknown020.LoadGame(loadGameBuffer);
}
}   // namespace f4m_1410e2890

// @f4 0x1410e3860
// CombatBehaviorAvoidThreat::LoadGame   combatbehavioravoidthreat.cpp:938
namespace f4m_1410e3870 {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


class RefObj_1410e3870 {
public:
    virtual void FUN_slot0();
    virtual void FUN_Destroy();
    volatile long ref;
};

extern void CombatBehaviorAvoidThreatBase_LoadGame(void* self) throw();
extern RefObj_1410e3870* CombatObjectT_Load(void* src) throw();
extern void AITimer_LoadGame(void* dst, void* src) throw();
extern void BGSLoadGameBuffer_LoadDataEndian(void* src, void* dst, int a, int b) throw();

struct Holder_1410e3870 {
    char pad[0x10];
    RefObj_1410e3870* obj;
    char f18[8];
    char f20[8];
    char f28[8];
    void CombatBehaviorAvoidThreat_LoadGame(void* src);
};

void Holder_1410e3870::CombatBehaviorAvoidThreat_LoadGame(void* src)
{
    CombatBehaviorAvoidThreatBase_LoadGame(this);
    RefObj_1410e3870* n = CombatObjectT_Load(src);
    RefObj_1410e3870* old = obj;
    if (old != n) {
        if (n) _InterlockedIncrement(&n->ref);
        obj = n;
        if (old && AtomicDecrement(&old->ref) == 0) old->FUN_Destroy();
    }
    AITimer_LoadGame(f18, src);
    AITimer_LoadGame(f20, src);
    BGSLoadGameBuffer_LoadDataEndian(src, f28, 4, 4);
}
}   // namespace f4m_1410e3870

// @f4 0x1410e3be0
// CombatBehaviorAvoidThreatCover::SaveGame   combatbehavioravoidthreat.cpp:1011
namespace f4m_1410e3bf0 {
struct Stream_1410e3bf0;

class WriterBase_1410e3bf0
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Write(void* field);

    char pad08[8];
};

class Writer_FUN_140f3fe10 : public WriterBase_1410e3bf0
{
public:
    Writer_FUN_140f3fe10(Stream_1410e3bf0* stream) throw();
};

struct Inner_1410e3bf0
{
    void AITimer_SaveGame(Stream_1410e3bf0* stream) throw();
};

struct Object_1410e3bf0
{
    void CombatBehaviorAvoidThreatCover_SaveGame(Stream_1410e3bf0* stream);

    void* header;           // 0x00
    char field08[8];        // 0x08
    Inner_1410e3bf0 inner;  // 0x10
};

void CombatObjectT_Save(Stream_1410e3bf0* stream, void* header) throw();
void PathingStreamSaveGame_dtor(WriterBase_1410e3bf0* writer) throw();

void Object_1410e3bf0::CombatBehaviorAvoidThreatCover_SaveGame(Stream_1410e3bf0* stream)
{
    CombatObjectT_Save(stream, header);
    {
        Writer_FUN_140f3fe10 writer(stream);
        WriterBase_1410e3bf0& base = writer;
        base.Write(&field08);
        PathingStreamSaveGame_dtor(&writer);
    }
    inner.AITimer_SaveGame(stream);
}
}   // namespace f4m_1410e3bf0

// @f4 0x1410e3c40
// CombatBehaviorAvoidThreatCover::LoadGame   combatbehavioravoidthreat.cpp:1020
namespace f4m_1410e3c50 {
// CombatBehaviorAvoidThreatCover_LoadGame: hands the argument to the object itself, then to its member at +0x10.
// src: reasoned (name unknown)

struct Arg_1410e3c50;

struct Member_1410e3c50 {
    uint64_t unk00;  // 00

    void AITimer_LoadGame(Arg_1410e3c50* a_arg);
};

struct Object_1410e3c50 {
    uint64_t         unk00;   // 00
    uint64_t         unk08;   // 08
    Member_1410e3c50 member;  // 10

    void CombatBehaviorAvoidThreatBase_LoadGame(Arg_1410e3c50* a_arg);
    void CombatBehaviorAvoidThreatCover_LoadGame(Arg_1410e3c50* a_arg);
};

void Object_1410e3c50::CombatBehaviorAvoidThreatCover_LoadGame(Arg_1410e3c50* a_arg)
{
    CombatBehaviorAvoidThreatBase_LoadGame(a_arg);
    member.AITimer_LoadGame(a_arg);
}
}   // namespace f4m_1410e3c50

// @f4 0x1410e3e00
// CombatBehaviorTreeAvoidThreat::Initialize   combatbehavioravoidthreat.cpp:110
namespace f4m_1410e3e10 {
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


extern const char DAT_142d68f58;
extern const char DAT_142d68e98;
extern const char DAT_142d0ad98;
extern const char DAT_142d68dd8;
extern const char DAT_142d68fb8;
extern const char DAT_142d0acd8;
extern const char DAT_142d66d08;
extern const char DAT_142d68d18;
extern const char DAT_142d0d708;
extern const char DAT_142d69018;
extern const char DAT_142d68c58;
extern const char DAT_142d68b98;
extern const char DAT_142d68b38;
extern const char DAT_142d68a78;
extern const char DAT_142d68a18;

struct AvoidContext;
typedef bool (*TestThreat)(AvoidContext*);
struct NamedNode : TreeNode { FixedString resource; };
struct ResourceNode : NamedNode { unsigned priority,flags; };
struct TestNode : TreeNode { TestThreat test; };
struct ConditionalNode : TestNode { bool enabled; };
struct ValueNode : TreeNode { TreeNode* child; TestThreat test; };
extern FixedString CombatMovementResource;
void BSFixedString_ctor_2(FixedString*,const FixedString*);
bool CombatBehaviorContextAvoidThreat_CheckShouldUseCover(AvoidContext*);
bool CombatBehaviorContextAvoidThreat_CheckShouldAvoid(AvoidContext*);
bool CombatBehaviorContextAvoidThreat_CheckShouldDodge(AvoidContext*);
bool CombatBehaviorContextAvoidThreat_CheckShouldEvade(AvoidContext*);
bool CombatBehaviorContextAvoidThreat_ProcessThreats(AvoidContext*);

void CombatBehaviorTreeAvoidThreat_Initialize(BehaviorTree* tree) {
    NamedNode* reset;
    if (NamedNode* storage=AllocateNode<NamedNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&DAT_142d68f58;
        BSFixedString_ctor_2(&storage->resource,&CombatMovementResource);
        reset=storage;
    } else {
        reset=0;
    }
    TreeNode* movement;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&DAT_142d68e98;
        movement=storage;
    } else {
        movement=0;
    }
    TreeNode* sequence;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&DAT_142d0ad98;
        sequence=storage;
    } else {
        sequence=0;
    }
    TreeNode* cover;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&DAT_142d68dd8;
        cover=storage;
    } else {
        cover=0;
    }
    ConditionalNode* useCover;
    if (ConditionalNode* storage=AllocateNode<ConditionalNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&DAT_142d68fb8;
        storage->test=CombatBehaviorContextAvoidThreat_CheckShouldUseCover;
        storage->enabled=true;
        useCover=storage;
    } else {
        useCover=0;
    }
    char useCoverLabel[260];
    FormatTextBuffer(useCoverLabel,sizeof(useCoverLabel),"ConditionalNode - %s","Avoid Threat Using Cover");
    FixedString useCoverName;
    BSFixedString_op_assign(&useCover->name,BSFixedString_ctor(&useCoverName,useCoverLabel));
    BSFixedString_dtor(&useCoverName);
    CombatBehaviorTreeNode_AddChild(useCover,cover);
    TreeBranch coverBranch;
    CombatBehaviorTree_AddNode(&coverBranch,"Avoid Threat Using Cover",cover);
    TreeNode* selector;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&DAT_142d0acd8;
        selector=storage;
    } else {
        selector=0;
    }
    ResourceNode* avoidResource;
    if (ResourceNode* storage=AllocateNode<ResourceNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&DAT_142d66d08;
        BSFixedString_ctor_2(&storage->resource,&CombatMovementResource);
        storage->priority=5;
        storage->flags=1;
        avoidResource=storage;
    } else {
        avoidResource=0;
    }
    ConditionalNode* shouldAvoid;
    if (ConditionalNode* storage=AllocateNode<ConditionalNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&DAT_142d68fb8;
        storage->test=CombatBehaviorContextAvoidThreat_CheckShouldAvoid;
        storage->enabled=true;
        shouldAvoid=storage;
    } else {
        shouldAvoid=0;
    }
    char shouldAvoidLabel[260];
    FormatTextBuffer(shouldAvoidLabel,sizeof(shouldAvoidLabel),"ConditionalNode - %s","Check Should Avoid");
    FixedString shouldAvoidName;
    BSFixedString_op_assign(&shouldAvoid->name,BSFixedString_ctor(&shouldAvoidName,shouldAvoidLabel));
    BSFixedString_dtor(&shouldAvoidName);
    CombatBehaviorTreeNode_AddChild(shouldAvoid,avoidResource);
    TreeBranch avoidResourceBranch;
    CombatBehaviorTree_AddNode(&avoidResourceBranch,"Check Should Avoid",avoidResource);
    TreeNode* dodgeCover;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&DAT_142d68dd8;
        dodgeCover=storage;
    } else {
        dodgeCover=0;
    }
    TreeNode* dodge;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&DAT_142d68d18;
        dodge=storage;
    } else {
        dodge=0;
    }
    TreeNode* chooseDodge;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&DAT_142d0d708;
        chooseDodge=storage;
    } else {
        chooseDodge=0;
    }
    ValueNode* dodgeValue;
    if (ValueNode* storage=AllocateNode<ValueNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&DAT_142d69018;
        storage->child=chooseDodge;
        storage->test=CombatBehaviorContextAvoidThreat_CheckShouldUseCover;
        dodgeValue=storage;
    } else {
        dodgeValue=0;
    }
    FixedString dodgeValueName;
    BSFixedString_op_assign(&chooseDodge->name,BSFixedString_ctor(&dodgeValueName,"Dodge Selector"));
    BSFixedString_dtor(&dodgeValueName);
    char dodgeValueLabel[260];
    FormatTextBuffer(dodgeValueLabel,sizeof(dodgeValueLabel),"ValueNode - %s","Dodge Selector");
    TreeBranch dodgeValueBranch;
    CombatBehaviorTree_AddNode(&dodgeValueBranch,dodgeValueLabel,dodgeValue);
    ResourceNode* dodgeResource;
    if (ResourceNode* storage=AllocateNode<ResourceNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&DAT_142d66d08;
        BSFixedString_ctor_2(&storage->resource,&CombatMovementResource);
        storage->priority=5;
        storage->flags=1;
        dodgeResource=storage;
    } else {
        dodgeResource=0;
    }
    ConditionalNode* shouldDodge;
    if (ConditionalNode* storage=AllocateNode<ConditionalNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&DAT_142d68fb8;
        storage->test=CombatBehaviorContextAvoidThreat_CheckShouldDodge;
        storage->enabled=true;
        shouldDodge=storage;
    } else {
        shouldDodge=0;
    }
    char shouldDodgeLabel[260];
    FormatTextBuffer(shouldDodgeLabel,sizeof(shouldDodgeLabel),"ConditionalNode - %s","Check Should Dodge");
    FixedString shouldDodgeName;
    BSFixedString_op_assign(&shouldDodge->name,BSFixedString_ctor(&shouldDodgeName,shouldDodgeLabel));
    BSFixedString_dtor(&shouldDodgeName);
    CombatBehaviorTreeNode_AddChild(shouldDodge,dodgeResource);
    TreeBranch dodgeResourceBranch;
    CombatBehaviorTree_AddNode(&dodgeResourceBranch,"Check Should Dodge",dodgeResource);
    TreeNode* evade;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&DAT_142d68c58;
        evade=storage;
    } else {
        evade=0;
    }
    ResourceNode* evadeResource;
    if (ResourceNode* storage=AllocateNode<ResourceNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&DAT_142d66d08;
        BSFixedString_ctor_2(&storage->resource,&CombatMovementResource);
        storage->priority=5;
        storage->flags=1;
        evadeResource=storage;
    } else {
        evadeResource=0;
    }
    ConditionalNode* shouldEvade;
    if (ConditionalNode* storage=AllocateNode<ConditionalNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&DAT_142d68fb8;
        storage->test=CombatBehaviorContextAvoidThreat_CheckShouldEvade;
        storage->enabled=true;
        shouldEvade=storage;
    } else {
        shouldEvade=0;
    }
    char shouldEvadeLabel[260];
    FormatTextBuffer(shouldEvadeLabel,sizeof(shouldEvadeLabel),"ConditionalNode - %s","Check Should Evade");
    FixedString shouldEvadeName;
    BSFixedString_op_assign(&shouldEvade->name,BSFixedString_ctor(&shouldEvadeName,shouldEvadeLabel));
    BSFixedString_dtor(&shouldEvadeName);
    CombatBehaviorTreeNode_AddChild(shouldEvade,evadeResource);
    TreeBranch evadeResourceBranch;
    CombatBehaviorTree_AddNode(&evadeResourceBranch,"Check Should Evade",evadeResource);
    TestNode* process;
    if (TestNode* storage=AllocateNode<TestNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&DAT_142d68b98;
        storage->test=CombatBehaviorContextAvoidThreat_ProcessThreats;
        process=storage;
    } else {
        process=0;
    }
    TreeNode* threatSelector;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&DAT_142d68b38;
        threatSelector=storage;
    } else {
        threatSelector=0;
    }
    TreeNode* context;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&DAT_142d68a78;
        context=storage;
    } else {
        context=0;
    }
    TreeNode* wait;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&DAT_142d68a18;
        wait=storage;
    } else {
        wait=0;
    }
    TreeBranch resetBranch;
    TreeBranch* resetBranchLink=CombatBehaviorTree_AddNode(&resetBranch,"Reset Movement Resource",reset);
    TreeBranch movementBranch;
    TreeBranch* movementBranchLink=CombatBehaviorTree_AddNode(&movementBranch,"Avoid Threat",movement);
    TreeBranch* movementChildren=CombatBehaviorTree_TreeBuilder_op_convert(movementBranchLink,resetBranchLink);
    TreeBranch sequenceBranch;
    TreeBranch* sequenceBranchLink=CombatBehaviorTree_AddNode(&sequenceBranch,"Avoid Threat Sequence",sequence);
    TreeBranch* sequenceChildren=CombatBehaviorTree_TreeBuilder_op_at(sequenceBranchLink,movementChildren);
    TreeBranch* coverChildren=CombatBehaviorTree_TreeBuilder_op_convert(&coverBranch,sequenceChildren);
    TreeBranch selectorBranch;
    TreeBranch* selectorBranchLink=CombatBehaviorTree_AddNode(&selectorBranch,"Avoid Threat Selector",selector);
    TreeBranch* selectorChildren=CombatBehaviorTree_TreeBuilder_op_at(selectorBranchLink,coverChildren);
    TreeBranch* avoidResourceChildren=CombatBehaviorTree_TreeBuilder_op_at(&avoidResourceBranch,selectorChildren);
    TreeBranch dodgeCoverBranch;
    TreeBranch* dodgeCoverBranchLink=CombatBehaviorTree_AddNode(&dodgeCoverBranch,"Dodge Threat Using Cover",dodgeCover);
    TreeBranch dodgeBranch;
    TreeBranch* dodgeBranchLink=CombatBehaviorTree_AddNode(&dodgeBranch,"Dodge Threat",dodge);
    TreeBranch* dodgeChildren=CombatBehaviorTree_TreeBuilder_op_convert(dodgeBranchLink,dodgeCoverBranchLink);
    TreeBranch* dodgeValueChildren=CombatBehaviorTree_TreeBuilder_op_at(&dodgeValueBranch,dodgeChildren);
    TreeBranch* dodgeResourceChildren=CombatBehaviorTree_TreeBuilder_op_at(&dodgeResourceBranch,dodgeValueChildren);
    TreeBranch evadeBranch;
    TreeBranch* evadeBranchLink=CombatBehaviorTree_AddNode(&evadeBranch,"Evade Threat",evade);
    TreeBranch* evadeResourceChildren=CombatBehaviorTree_TreeBuilder_op_at(&evadeResourceBranch,evadeBranchLink);
    TreeBranch processBranch;
    TreeBranch* processBranchLink=CombatBehaviorTree_AddNode(&processBranch,"Process Threats",process);
    TreeBranch* processChildren=CombatBehaviorTree_TreeBuilder_op_convert(processBranchLink,evadeResourceChildren);
    TreeBranch* dodgeAndEvade=CombatBehaviorTree_TreeBuilder_op_convert(processChildren,dodgeResourceChildren);
    TreeBranch* allThreatResponses=CombatBehaviorTree_TreeBuilder_op_convert(dodgeAndEvade,avoidResourceChildren);
    TreeBranch threatSelectorBranch;
    
    TreeBranch* threatSelectorChildren=CombatBehaviorTree_TreeBuilder_op_at(CombatBehaviorTree_AddNode(&threatSelectorBranch,"Avoid Threat Selector",threatSelector),allThreatResponses);
    TreeBranch contextBranch;
    TreeBranch* contextBranchLink=CombatBehaviorTree_AddNode(&contextBranch,"Avoid Threat Context",context);
    TreeBranch* contextChildren=CombatBehaviorTree_TreeBuilder_op_at(contextBranchLink,threatSelectorChildren);
    TreeBranch waitBranch;
    TreeBranch* waitBranchLink=CombatBehaviorTree_AddNode(&waitBranch,"Wait For Threat",wait);
    TreeBranch* waitChildren=CombatBehaviorTree_TreeBuilder_op_at(waitBranchLink,contextChildren);
    CombatBehaviorTree_CreateTree(tree,CombatBehaviorTree_TreeBuilder_GetNode(waitChildren));
    waitBranch.Release();
    contextBranch.Release();
    threatSelectorBranch.Release();
    processBranch.Release();
    evadeResourceBranch.Release();
    evadeBranch.Release();
    dodgeResourceBranch.Release();
    dodgeValueBranch.Release();
    dodgeBranch.Release();
    dodgeCoverBranch.Release();
    avoidResourceBranch.Release();
    selectorBranch.Release();
    coverBranch.Release();
    sequenceBranch.Release();
    movementBranch.Release();
    resetBranch.Release();
}
}   // namespace f4m_1410e3e10

// @f4 0x1410e4d60
// CombatPathingGoalPolicyAvoidThreat::SaveGame   combatbehavioravoidthreat.cpp:755
namespace f4m_1410e4d70 {
struct ByteBuffer_1410e4d70 {
    void* vtable;        
    char* data;          
    uint32_t size;       
    uint32_t position;   
};

struct Vec2Source_1410e4d70 {
    uint8_t unk00[0x8];
    float x;             
    float y;             
};

void BGSSaveGameBuffer_ExpandBuffer(ByteBuffer_1410e4d70* buffer, uint32_t newSize);

void CombatPathingGoalPolicyAvoidThreat_SaveGame(Vec2Source_1410e4d70* source, ByteBuffer_1410e4d70* buffer)
{
    float x = source->x;
    uint32_t newPosition = buffer->position + 4;
    if (newPosition > buffer->size)
        BGSSaveGameBuffer_ExpandBuffer(buffer, newPosition);
    *reinterpret_cast<float*>(buffer->data + buffer->position) = x;
    buffer->position = newPosition;

    float y = source->y;
    newPosition = buffer->position + 4;
    if (newPosition > buffer->size)
        BGSSaveGameBuffer_ExpandBuffer(buffer, newPosition);
    *reinterpret_cast<float*>(buffer->data + buffer->position) = y;
    buffer->position = newPosition;
}
}   // namespace f4m_1410e4d70

// @f4 0x1410e4df0
// CombatPathingGoalPolicyAvoidThreat::LoadGame   combatbehavioravoidthreat.cpp:765
namespace f4m_1410e4e00 {
struct Object;

struct Member8_Object
{
	char data[0x4];
};

struct Memberc_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
	Memberc_Object kc;
};

void BGSLoadGameBuffer_LoadDataEndian(unsigned __int64, void*, unsigned int, unsigned int);

void CombatPathingGoalPolicyAvoidThreat_LoadGame(Object* apThis, unsigned __int64 auiArg1)
{
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->k8, 4, 4);
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->kc, 4, 4);
}
}   // namespace f4m_1410e4e00

// @f4 0x1410e4e50
// <lambda_b1be00bfcbbf71ecd32c335b87fe30a9>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1410e4e60 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_b1be00bf_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_2((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_1410e4e60

// @f4 0x1410e4f60
// <lambda_dcbe2644074b7c0536d3e88bb2482523>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1410e4f70 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_dcbe2644_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1410e4f70

// @f4 0x1410e4f80
// <lambda_dcbe2644074b7c0536d3e88bb2482523>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1410e4f90 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_dcbe2644(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_1410e4f90

// @f4 0x1410e5090
// <lambda_dc72a21b97c429d2feac31e5af954a27>::operator()   combatsharedpath.inl:260
namespace f4m_1410e50a0 {
struct Object_1410e50a0 {
    virtual void unk00();
    virtual void unk08();

    void Release()
    {
        if ((_InterlockedDecrement(&packedRefCount) & 0x3ff) == 0)
            unk08();
    }

    long packedRefCount;
};

struct Reference_1410e50a0 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    Object_1410e50a0 handleRef;
};

struct PathSource_1410e50a0 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    const void* points;
    uint64_t unk98;
    uint32_t pointCount;
};

struct Params_1410e50a0 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38;
    PathSource_1410e50a0* source;
    uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    float radius;
};

struct Filter_1410e50a0 {
    Params_1410e50a0* params;
};

struct __declspec(align(16)) ReferenceHolder_1410e50a0 {
    Reference_1410e50a0* pointer;
};

void BSPointerHandleManagerInterface_GetSmartPointer(const uint32_t* handle, Reference_1410e50a0** reference);
float CombatUtilities_CalculateDistanceSquared(Reference_1410e50a0* reference, const void* points);

static inline const void* PointsOrNull_1410e50a0(const PathSource_1410e50a0* source)
{
    return source->pointCount == 0 ? 0 : source->points;
}

static inline bool IsBeyondRadius_1410e50a0(const Filter_1410e50a0* self, Reference_1410e50a0* reference)
{
    float distance = CombatUtilities_CalculateDistanceSquared(reference, PointsOrNull_1410e50a0(self->params->source));
    float radius = self->params->radius;
    return distance > radius * radius;
}

// src: PC_PDB_2019 0x1410e50a0
int lambda_dc72a21b_op_call(Filter_1410e50a0* self, const uint32_t* ahPartner, uint8_t* arbRemove)
{
    uint32_t isOutside = 0;
    uint32_t target = *ahPartner;
    ReferenceHolder_1410e50a0 sppartner;
    sppartner.pointer = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(&target, &sppartner.pointer);

    Reference_1410e50a0* reference = sppartner.pointer;
    if (!reference || IsBeyondRadius_1410e50a0(self, reference))
        isOutside = 1;
    *arbRemove = (uint8_t)isOutside;

    if (reference)
        reference->handleRef.Release();
    return 1;
}
}   // namespace f4m_1410e50a0

// @f4 0x1410e5160
// <lambda_dbf58dfc8c785474a4447502cc4d4c0c>::operator()   combatsharedpath.inl:260
namespace f4m_1410e5170 {
struct Reference_1410e50a0;
struct Reference_140853bf0;

struct Object_1410e5170 {
    virtual void unk00();
    virtual void unk08();

    void Release()
    {
        if ((_InterlockedDecrement(&packedRefCount) & 0x3ff) == 0)
            unk08();
    }

    long packedRefCount;
};

struct Reference_1410e5170 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    Object_1410e5170 handleRef;
};

struct PathSource_1410e5170 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    const void* points;
    uint64_t unk98;
    uint32_t pointCount;
};

struct Params_1410e5170 {
    uint64_t field00; uint64_t field08; uint64_t field10; uint64_t field18; uint64_t field20; uint64_t field28; uint64_t field30; uint64_t field38; uint64_t field40; uint64_t field48; uint64_t field50; uint64_t field58; uint64_t field60; uint64_t field68; uint64_t field70;
    PathSource_1410e5170* source;
    uint64_t field80; uint64_t field88; uint64_t field90; uint64_t field98; uint64_t fieldA0; uint64_t fieldA8; uint64_t fieldB0; uint64_t fieldB8; uint64_t fieldC0;
    float radius;
};

struct Filter_1410e5170 {
    Params_1410e5170* params;
};

struct __declspec(align(16)) ReferenceHolder_1410e5170 {
    Reference_1410e5170* pointer;
};
void BSPointerHandleManagerInterface_GetSmartPointer(const uint32_t*,Reference_1410e50a0**);
float CombatUtilities_CalculateDistanceSquared(Reference_1410e50a0*,const void*);

static inline const void* PointsOrNull_1410e5170(const PathSource_1410e5170* source)
{
    return source->pointCount == 0 ? 0 : source->points;
}

static inline bool IsBeyondRadius_1410e5170(const Filter_1410e5170* self, Reference_1410e5170* reference)
{
    float distance = CombatUtilities_CalculateDistanceSquared((Reference_1410e50a0*)((Reference_140853bf0*)reference), PointsOrNull_1410e5170(self->params->source));
    float radius = self->params->radius;
    return distance > radius * radius;
}

// src: PC_PDB_2019 0x1410e5170
int lambda_dbf58dfc_op_call(Filter_1410e5170* self, const uint32_t* ahPartner, uint8_t* arbRemove)
{
    uint32_t isOutside = 0;
    uint32_t target = *ahPartner;
    ReferenceHolder_1410e5170 sppartner;
    sppartner.pointer = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(&target, (Reference_1410e50a0**)((Reference_140853bf0**)&sppartner.pointer));

    Reference_1410e5170* reference = sppartner.pointer;
    if (!reference || IsBeyondRadius_1410e5170(self, reference))
        isOutside = 1;
    *arbRemove = (uint8_t)isOutside;

    if (reference)
        reference->handleRef.Release();
    return 1;
}
}   // namespace f4m_1410e5170

// @f4 0x1410e5ac0
// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_dbf58dfc8c785474a4447502cc4d4c0c> >   bstarray.h:614
namespace f4m_1410e5ad0 {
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

extern bool BSPointerHandleManagerInterface_GetSmartPointer(unsigned &handle, Actor *&reference);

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
    BSPointerHandleManagerInterface_GetSmartPointer(handle, retained);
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
}   // namespace f4m_1410e5ad0

// @f4 0x1410e5cd0
// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_dc72a21b97c429d2feac31e5af954a27> >   bstarray.h:614
namespace f4m_1410e5ce0 {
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

extern bool BSPointerHandleManagerInterface_GetSmartPointer(unsigned &handle, Actor *&reference);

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
    BSPointerHandleManagerInterface_GetSmartPointer(handle, retained);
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
void BSTArray_ConditionalRemove_2(HandleList &list, const ProximityVisitor<0x40> &visit,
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
}   // namespace f4m_1410e5ce0

// @f4 0x1410e6dc0
// BSTArray<NiPointer<CombatThreat>,BSTArrayHeapAllocator>::ForEach<<lambda_627558ed2f36f2814ba651d21ffb7052> >   bstarray.h:712
namespace f4m_1410e6dd0 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int lambda_627558ed_op_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_3(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = lambda_627558ed_op_call(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1410e6dd0

// @f4 0x1410e8740
// CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextAvoidThreat,CombatBehaviorContextBase> >::CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContext   combatblackboard.inl:580
namespace f4m_1410e8750 {
// src: reasoned name. One field of a data layout: it constructs its part of the block (virtual slot 3).
class LayoutField {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Construct(void* part);  // 03 (reasoned name)

    char unk08[8];
    uint32_t offset;  // 10
};

// src: reasoned name. A data layout: its fields and the size of the block they describe.
struct DataLayout {
    LayoutField** fields;  // 00
    uint32_t capacity;     // 08
    char unk0C[4];
    uint32_t count;        // 10
    char unk14[4];
    uint32_t size;         // 18
};

// src: reasoned name. An object whose data block at +0x8 is described by a layout.
struct LayoutData8 {
    char unk00[0x8];
    char block[1];  // 8
};

DataLayout* BSTSingletonImplicit_QInstance();  // the layout of the block

// src: reasoned name (one instance of a template). Clears the block and lets every field of the layout construct
// its part; returns the object.
LayoutData8* CombatStaticBlackboard_ctor(LayoutData8* object)
{
    DataLayout* layout = BSTSingletonImplicit_QInstance();
    if (layout->count) {
        memset(object->block, 0, layout->size);
        for (uint32_t i = 0; i < layout->count; ++i) {
            LayoutField* field = layout->fields[i];
            field->Construct(reinterpret_cast<char*>(object) + field->offset);
        }
    }
    return object;
}
}   // namespace f4m_1410e8750

// @f4 0x1410e88c0
// CombatBehaviorTreeAvoidThreat::CombatBehaviorTreeAvoidThreat   combatbehavioravoidthreat.cpp:104
namespace f4m_1410e88d0 {
extern const char DAT_142cbd698[];          // "AvoidThreat"
extern const unsigned char DAT_142d67fd0[]; // CombatBehaviorTreeAvoidThreat vftable  // src: PDB 1.10.155

extern void CombatBehaviorTree_ctor(void *thisPtr, const char *apName); // CombatBehaviorTree::CombatBehaviorTree  // src: PDB 1.10.155

// CombatBehaviorTreeAvoidThreat::CombatBehaviorTreeAvoidThreat  // src: PDB 1.10.155
void *CombatBehaviorTreeAvoidThreat_ctor(void *thisPtr)
{
    CombatBehaviorTree_ctor(thisPtr, DAT_142cbd698);
    *reinterpret_cast<const void **>(thisPtr) = DAT_142d67fd0;
    return thisPtr;
}
}   // namespace f4m_1410e88d0

// @f4 0x1410e88f0
// CombatPathingGoalPolicyAvoidThreat::CombatPathingGoalPolicyAvoidThreat   combatbehavioravoidthreat.cpp:725
namespace f4m_1410e8900 {
float TESObjectREFR_GetHealth(uint64_t);

uint64_t CombatPathingGoalPolicyAvoidThreat_ctor(uint64_t arg1, uint64_t arg2, float arg3)
{
    *reinterpret_cast<float*>(arg1 + 0x8) = arg3;
    *reinterpret_cast<uint64_t*>(arg1) = 0;
    const float callResult1 = TESObjectREFR_GetHealth(arg2);
    *reinterpret_cast<float*>(arg1 + 0xc) = callResult1;
    return arg1;
}
}   // namespace f4m_1410e8900

// @f4 0x1410eef90
// CombatPathingGoalPolicyAvoidThreat::IsGoal   combatbehavioravoidthreat.cpp:745
namespace f4m_1410eefa0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object2* __restrict m0; // +0x0
    float m8; // +0x8
    float mc; // +0xc
};

struct Object2
{
    uint8_t pad0[0x170];
    Object3* m170; // +0x170
};

struct Object3
{
    uint8_t pad0[0xc0];
    float mc0; // +0xc0
    char padc4[0x7c];
    int m140; // +0x140
};

struct Object4
{
    int8_t pad0[0x10u];
    uint8_t m10; // +0x10
};

extern float DAT_143722ec8;
extern float DAT_143722f40;
extern void* __restrict DAT_1458d3478;
float CombatThreatMap_CalculateThreatScore(void*, void*, void*, float, float, float, float) throw();
bool CombatPathingGoalPolicyAvoidThreat_IsGoal(Object* __restrict apArg1, Object4* __restrict apArg2)
{
    uint32_t tmp;
    float value2;
    value2 = (&apArg1->m0->m170->mc0)[0];
    tmp = (&apArg1->m0->m170->m140)[0];
    float score = CombatThreatMap_CalculateThreatScore(DAT_1458d3478, &tmp, &apArg2->m10, value2, (&apArg1->mc)[0], 0.0f, DAT_143722f40);
    float threshold = DAT_143722ec8 * (&apArg1->m8)[0];
    return threshold > score;
}
}   // namespace f4m_1410eefa0

// @f4 0x1410ef3e0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAvoidThreatCover>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_1410ef3f0 {
struct Arg1;
struct Blob1;
struct Blob2;

struct Arg1
{
	unsigned __int64 u0;
	char pad08[0x4];
	unsigned int uc;
	char pad10[0x110];
	unsigned int u120;
};

struct Blob1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned int u10;
	unsigned int u14;
};

struct Member10_Blob2
{
	char data[0x8];
};

struct Blob2
{
	char pad00[0x10];
	Member10_Blob2 k10;
};

void CombatBehaviorStack_CheckBuffer(Arg1*, unsigned int);
void CombatBehaviorAvoidThreatBase_LoadGame(Blob2*, unsigned __int64);
void AITimer_LoadGame(void*, unsigned __int64);

void CombatBehaviorTreeNodeObjectBase_LoadGame_4(void*, Arg1* apArg1, unsigned __int64 auiArg2)
{
	unsigned int v0 = apArg1->uc + 0x18;
	CombatBehaviorStack_CheckBuffer(apArg1, v0);
	unsigned int v1 = apArg1->uc;
	apArg1->uc = v0;
	Blob1* v2 = (Blob1*)((char*)apArg1->u0 + (unsigned __int64)v1);
	if (v2)
	{
	v2->u10 = 0xff7fffff;
	v2->u14 = 0xff7fffff;
	v2->u0 = 0;
	v2->u8 = 0;
	}
	Blob2* v3 = (Blob2*)((char*)apArg1->u0 + (unsigned __int64)apArg1->u120);
	CombatBehaviorAvoidThreatBase_LoadGame(v3, auiArg2);
	AITimer_LoadGame(&v3->k10, auiArg2);
}
}   // namespace f4m_1410ef3f0

// @f4 0x1410ef530
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorEvadeThreat>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_1410ef540 {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    // Makes room for bytes (rounded up to 4) on top of the stack; returns where they start.  src: reasoned
    void* Allocate(uint32_t bytes)
    {
        uint32_t newSize = size + ((bytes + 3) & ~3u);
        CombatBehaviorStack_CheckBuffer(newSize);
        uint32_t offset = size;
        size = newSize;
        return buffer + offset;
    }

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// A buffer a saved game is read from.  src: RTTI
class BGSLoadFormBuffer;

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::SetFailed(bool)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_SetFailed(bool failed);
    // CombatBehaviorThread::Ascend(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Ascend();

    // The running node's object.  src: reasoned
    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }

    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    uint32_t objectOffset;  // src: reasoned (where the running node's object starts)
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// A behavior that evades a threat.  src: RTTI (name); layout src: reasoned (0x18 bytes, cleared)
class CombatBehaviorEvadeThreat {
public:
    CombatBehaviorEvadeThreat() : first(0), second(0), third(0) {}

    // CombatBehaviorEvadeThreat::Enter(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorEvadeThreat_Enter();
    void Enter() { CombatBehaviorEvadeThreat_Enter(); }
    // CombatBehaviorAvoidThreatBase::LoadGame(BGSLoadFormBuffer*)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorAvoidThreatBase_LoadGame(BGSLoadFormBuffer* buffer);
    void LoadGame(BGSLoadFormBuffer* buffer) { CombatBehaviorAvoidThreatBase_LoadGame(buffer); }

    void* first;  // src: reasoned (three values, cleared)
    void* second;
    void* third;
};

// The part of a behavior tree node that keeps its behavior object on the thread's stack.  src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObjectBase {
public:
    void LoadGame(CombatBehaviorThread* thread, BGSLoadFormBuffer* buffer);
};

// Loads the node: makes its behavior object on top of the thread's stack and lets it read its saved state.
// src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorEvadeThreat>::LoadGame(CombatBehaviorThread* thread, BGSLoadFormBuffer* buffer)
{
    new (thread->stack.Allocate(sizeof(CombatBehaviorEvadeThreat))) CombatBehaviorEvadeThreat;
    thread->GetObject<CombatBehaviorEvadeThreat>()->LoadGame(buffer);
}
}   // namespace f4m_1410ef540

// @f4 0x1410ef6a0
// CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>::LoadGame   combatpath.inl:207
namespace f4m_1410ef6b0 {
struct Object;

struct Member10_Object
{
	char data[0x4];
};

struct Member14_Object
{
	char data[0x4];
};

struct Member18_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Member10_Object k10;
	Member14_Object k14;
	Member18_Object k18;
};

void CombatPathRequest_LoadGame();
void BGSLoadGameBuffer_LoadDataEndian(unsigned __int64, void*, unsigned int, unsigned int);
void CombatPathingSearchPolicyStandard_LoadGame(void*, unsigned __int64);

void CombatPathRequestGeneric_LoadGame(Object* apThis, unsigned __int64 auiArg1)
{
	CombatPathRequest_LoadGame();
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->k10, 4, 4);
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->k14, 4, 4);
	CombatPathingSearchPolicyStandard_LoadGame(&apThis->k18, auiArg1);
}
}   // namespace f4m_1410ef6b0

// @f4 0x1410ef700
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::LoadGame   combatpath.inl:73
namespace f4m_1410ef710 {
// src: symbol map (BGSLoadGameBuffer)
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

class Actor;

class BGSLoadGameBuffer
{
public:
    virtual ~BGSLoadGameBuffer();

    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& handle);
};

void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);     // UpdateInitState: creates the singleton
extern MemoryManager DAT_1438cc980;                               // the memory manager singleton
extern uint32_t DAT_1438cce00;                                    // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: RTTI (BSPathingRequest)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy() { delete this; }

    volatile long m_refCount;   // 08
};

// src: PC_PDB_2019 (BSPathingSolution)
class BSPathingSolution
{
public:
    void BSPathingSolution_dtor();                                         // destructor

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy()
    {
        BSPathingSolution_dtor();
        GetMemoryManager().Deallocate(this, false);
    }

    volatile long m_refCount;   // 00
};

// src: symbol map (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pointer(0) {}
    explicit BSTSmartPointer(T* pointer) : m_pointer(pointer)
    {
        if (m_pointer)
            _InterlockedIncrement(&m_pointer->m_refCount);
    }

    // src: reasoned name (drops the reference without the destructor)
    void Release()
    {
        T* pointer = m_pointer;
        if (pointer && _InterlockedDecrement(&pointer->m_refCount) == 0)
            pointer->Destroy();
    }

    T* m_pointer;
};

// src: RTTI (BSPathingStreamRead)
class BSPathingStreamRead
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
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    // src: reasoned name (slot 13, reads a pathing request smart pointer)
    virtual void ReadRequest(BSTSmartPointer<BSPathingRequest>& request);
    // src: reasoned name (slot 14, reads a pathing solution smart pointer)
    virtual void ReadSolution(BSTSmartPointer<BSPathingSolution>& solution);
};

// src: symbol map (PathingStreamLoadGame); constructor and destructor are out of line
struct PathingStreamLoadGame
{
    void PathingStreamLoadGame_ctor(BGSLoadGameBuffer* buffer);                // constructor
    void PathingStreamLoadGame_dtor();                                         // destructor

    BSPathingStreamRead& Stream() { return *reinterpret_cast<BSPathingStreamRead*>(this); }

    void* m_vtable;                 // 00
    BGSLoadGameBuffer* m_buffer;    // 08
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath
{
public:
    virtual ~CombatPath();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    virtual void vf0d();
    virtual void vf0e();
    virtual void vf0f();
    virtual void vf10();
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    // src: reasoned name (slot 18, the pathing request of the path)
    virtual BSPathingRequest* GetPathingRequest() const;

    // src: reasoned name (the request state of the path)
    int32_t GetState() const { return eState; }

    uint8_t pad08[0x14 - 0x08];
    int32_t eState;                 // 14
    uint8_t pad18[0x40 - 0x18];
};

// src: PC_PDB_2019 (CombatPathManager)
class CombatPathManager
{
public:
    bool SetPath(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request, const BSTSmartPointer<BSPathingSolution>& solution);
    bool QueueRequest(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request);
};

extern CombatPathManager* DAT_145a5c770;    // the combat path manager


class BSPathingLOSGridMap;
class BSPathingLOSMap;

// src: PC_PDB_2019 (CombatCoveredPath)
class CombatCoveredPath : public CombatPath
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    // src: reasoned name (the request state of the covered path)
    int32_t GetState() const { return m_coveredState; }

    int32_t m_coveredState;         // 40
    uint8_t pad44[0x78 - 0x44];
};

// src: PC_PDB_2019 (CombatSharedPathT<T>)
template <class T>
class CombatSharedPathT : public T
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    // src: reasoned name (the request state of the shared path)
    int32_t GetState() const { return m_sharedState; }

    uint8_t padShared[0x40];
    int32_t m_sharedState;          // +40
    uint8_t padShared44[0x58 - 0x44];
};

// src: PC_PDB_2019 (CombatPathingGoalPolicy)
class CombatPathingGoalPolicy
{
public:
    void* pSearch;                  // 00 (reasoned name: the search the policy belongs to)
};

// src: PC_PDB_2019 (CombatPathingGoalPolicyAvoidThreat)
class CombatPathingGoalPolicyAvoidThreat : public CombatPathingGoalPolicy
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        apLoadGameBuffer->LoadDataEndian(&fCurrentThreatScore, sizeof(fCurrentThreatScore), sizeof(fCurrentThreatScore));
        apLoadGameBuffer->LoadDataEndian(&fActorHealth, sizeof(fActorHealth), sizeof(fActorHealth));
    }

    float fCurrentThreatScore;      // 08
    float fActorHealth;             // 0c
};

// src: symbol map (CombatPathingSearchPolicyStandard)
class CombatPathingSearchPolicyStandard
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad00[0x18];
};

// src: PC_PDB_2019 (CombatPathDestinationNone)
class CombatPathDestinationNone
{
public:
    void LoadGame(BGSLoadGameBuffer*) {}
};
// src: symbol map (CombatPathingRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathingRequestGeneric
{
};

// src: symbol map (CombatPathRequest<T>)
template <class T>
class CombatPathRequest
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    void* m_request;                // 00
};

// src: PC_PDB_2019 (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >::LoadGame(apLoadGameBuffer);
        GoalPolicy.LoadGame(apLoadGameBuffer);
        SearchPolicy.LoadGame(apLoadGameBuffer);
    }

    Goal GoalPolicy;                // 08
    Search SearchPolicy;            // 20
};


// src: PC_PDB_2019 (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 0x1410ef710
template <class Path, class Request, class Destination>
void CombatPathT<Path, Request, Destination>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    Path::LoadGame(apLoadGameBuffer);
    Request::LoadGame(apLoadGameBuffer);
    Destination::LoadGame(apLoadGameBuffer);
    if (this->GetState() == 8) {
        PathingStreamLoadGame stream;
        stream.PathingStreamLoadGame_ctor(apLoadGameBuffer);
        BSTSmartPointer<BSPathingSolution> sppath;
        stream.Stream().ReadSolution(sppath);
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        DAT_145a5c770->SetPath(this, request, sppath);
        request.Release();
        sppath.Release();
        stream.PathingStreamLoadGame_dtor();
    } else if (this->GetState() == 7) {
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        DAT_145a5c770->QueueRequest(this, request);
        request.Release();
    }
}

template class CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>;
}   // namespace f4m_1410ef710

// @f4 0x1410ef8a0
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::LoadGame   combatpath.inl:73
namespace f4m_1410ef8b0 {
// src: symbol map (BGSLoadGameBuffer)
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

class Actor;

class BGSLoadGameBuffer
{
public:
    virtual ~BGSLoadGameBuffer();

    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& handle);
};

void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);     // UpdateInitState: creates the singleton
extern MemoryManager DAT_1438cc980;                               // the memory manager singleton
extern uint32_t DAT_1438cce00;                                    // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: RTTI (BSPathingRequest)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy() { delete this; }

    volatile long m_refCount;   // 08
};

// src: PC_PDB_2019 (BSPathingSolution)
class BSPathingSolution
{
public:
    void BSPathingSolution_dtor();                                         // destructor

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy()
    {
        BSPathingSolution_dtor();
        GetMemoryManager().Deallocate(this, false);
    }

    volatile long m_refCount;   // 00
};

// src: symbol map (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pointer(0) {}
    explicit BSTSmartPointer(T* pointer) : m_pointer(pointer)
    {
        if (m_pointer)
            _InterlockedIncrement(&m_pointer->m_refCount);
    }

    // src: reasoned name (drops the reference without the destructor)
    void Release()
    {
        T* pointer = m_pointer;
        if (pointer && _InterlockedDecrement(&pointer->m_refCount) == 0)
            pointer->Destroy();
    }

    T* m_pointer;
};

// src: RTTI (BSPathingStreamRead)
class BSPathingStreamRead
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
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    // src: reasoned name (slot 13, reads a pathing request smart pointer)
    virtual void ReadRequest(BSTSmartPointer<BSPathingRequest>& request);
    // src: reasoned name (slot 14, reads a pathing solution smart pointer)
    virtual void ReadSolution(BSTSmartPointer<BSPathingSolution>& solution);
};

// src: symbol map (PathingStreamLoadGame); constructor and destructor are out of line
struct PathingStreamLoadGame
{
    void PathingStreamLoadGame_ctor(BGSLoadGameBuffer* buffer);                // constructor
    void PathingStreamLoadGame_dtor();                                         // destructor

    BSPathingStreamRead& Stream() { return *reinterpret_cast<BSPathingStreamRead*>(this); }

    void* m_vtable;                 // 00
    BGSLoadGameBuffer* m_buffer;    // 08
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath
{
public:
    virtual ~CombatPath();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    virtual void vf0d();
    virtual void vf0e();
    virtual void vf0f();
    virtual void vf10();
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    // src: reasoned name (slot 18, the pathing request of the path)
    virtual BSPathingRequest* GetPathingRequest() const;

    // src: reasoned name (the request state of the path)
    int32_t GetState() const { return eState; }

    uint8_t pad08[0x14 - 0x08];
    int32_t eState;                 // 14
    uint8_t pad18[0x40 - 0x18];
};

// src: PC_PDB_2019 (CombatPathManager)
class CombatPathManager
{
public:
    bool SetPath(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request, const BSTSmartPointer<BSPathingSolution>& solution);
    bool QueueRequest(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request);
};

extern CombatPathManager* DAT_145a5c770;    // the combat path manager


class BSPathingLOSGridMap;
class BSPathingLOSMap;

// src: PC_PDB_2019 (CombatSharedPathT<T>)
template <class T>
class CombatSharedPathT : public T
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    // src: reasoned name (the request state of the shared path)
    int32_t GetState() const { return m_sharedState; }

    uint8_t padShared[0x40];
    int32_t m_sharedState;          // +40
    uint8_t padShared44[0x58 - 0x44];
};

// src: PC_PDB_2019 (CombatPathingGoalPolicy)
class CombatPathingGoalPolicy
{
public:
    void* pSearch;                  // 00 (reasoned name: the search the policy belongs to)
};

// src: PC_PDB_2019 (CombatPathingGoalPolicyAvoidThreat)
class CombatPathingGoalPolicyAvoidThreat : public CombatPathingGoalPolicy
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        apLoadGameBuffer->LoadDataEndian(&fCurrentThreatScore, sizeof(fCurrentThreatScore), sizeof(fCurrentThreatScore));
        apLoadGameBuffer->LoadDataEndian(&fActorHealth, sizeof(fActorHealth), sizeof(fActorHealth));
    }

    float fCurrentThreatScore;      // 08
    float fActorHealth;             // 0c
};

// src: symbol map (CombatPathingSearchPolicyStandard)
class CombatPathingSearchPolicyStandard
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad00[0x18];
};

// src: PC_PDB_2019 (CombatPathDestinationNone)
class CombatPathDestinationNone
{
public:
    void LoadGame(BGSLoadGameBuffer*) {}
};
// src: symbol map (CombatPathingRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathingRequestGeneric
{
};

// src: symbol map (CombatPathRequest<T>)
template <class T>
class CombatPathRequest
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    void* m_request;                // 00
};

// src: PC_PDB_2019 (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >::LoadGame(apLoadGameBuffer);
        GoalPolicy.LoadGame(apLoadGameBuffer);
        SearchPolicy.LoadGame(apLoadGameBuffer);
    }

    Goal GoalPolicy;                // 08
    Search SearchPolicy;            // 20
};


// src: PC_PDB_2019 (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 0x1410ef8b0
template <class Path, class Request, class Destination>
void CombatPathT<Path, Request, Destination>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    Path::LoadGame(apLoadGameBuffer);
    Request::LoadGame(apLoadGameBuffer);
    Destination::LoadGame(apLoadGameBuffer);
    if (this->GetState() == 8) {
        PathingStreamLoadGame stream;
        stream.PathingStreamLoadGame_ctor(apLoadGameBuffer);
        BSTSmartPointer<BSPathingSolution> sppath;
        stream.Stream().ReadSolution(sppath);
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        DAT_145a5c770->SetPath(this, request, sppath);
        request.Release();
        sppath.Release();
        stream.PathingStreamLoadGame_dtor();
    } else if (this->GetState() == 7) {
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        DAT_145a5c770->QueueRequest(this, request);
        request.Release();
    }
}

template class CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>;
}   // namespace f4m_1410ef8b0

// @f4 0x1410efa40
// CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::LoadGame   combatpath.inl:73
namespace f4m_1410efa50 {
// src: symbol map (BGSLoadGameBuffer)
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

class Actor;

class BGSLoadGameBuffer
{
public:
    virtual ~BGSLoadGameBuffer();

    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& handle);
};

void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);     // UpdateInitState: creates the singleton
extern MemoryManager DAT_1438cc980;                               // the memory manager singleton
extern uint32_t DAT_1438cce00;                                    // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: RTTI (BSPathingRequest)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy() { delete this; }

    volatile long m_refCount;   // 08
};

// src: PC_PDB_2019 (BSPathingSolution)
class BSPathingSolution
{
public:
    void BSPathingSolution_dtor();                                         // destructor

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy()
    {
        BSPathingSolution_dtor();
        GetMemoryManager().Deallocate(this, false);
    }

    volatile long m_refCount;   // 00
};

// src: symbol map (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pointer(0) {}
    explicit BSTSmartPointer(T* pointer) : m_pointer(pointer)
    {
        if (m_pointer)
            _InterlockedIncrement(&m_pointer->m_refCount);
    }

    // src: reasoned name (drops the reference without the destructor)
    void Release()
    {
        T* pointer = m_pointer;
        if (pointer && _InterlockedDecrement(&pointer->m_refCount) == 0)
            pointer->Destroy();
    }

    T* m_pointer;
};

// src: RTTI (BSPathingStreamRead)
class BSPathingStreamRead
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
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    // src: reasoned name (slot 13, reads a pathing request smart pointer)
    virtual void ReadRequest(BSTSmartPointer<BSPathingRequest>& request);
    // src: reasoned name (slot 14, reads a pathing solution smart pointer)
    virtual void ReadSolution(BSTSmartPointer<BSPathingSolution>& solution);
};

// src: symbol map (PathingStreamLoadGame); constructor and destructor are out of line
struct PathingStreamLoadGame
{
    void PathingStreamLoadGame_ctor(BGSLoadGameBuffer* buffer);                // constructor
    void PathingStreamLoadGame_dtor();                                         // destructor

    BSPathingStreamRead& Stream() { return *reinterpret_cast<BSPathingStreamRead*>(this); }

    void* m_vtable;                 // 00
    BGSLoadGameBuffer* m_buffer;    // 08
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath
{
public:
    virtual ~CombatPath();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    virtual void vf0d();
    virtual void vf0e();
    virtual void vf0f();
    virtual void vf10();
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    // src: reasoned name (slot 18, the pathing request of the path)
    virtual BSPathingRequest* GetPathingRequest() const;

    // src: reasoned name (the request state of the path)
    int32_t GetState() const { return eState; }

    uint8_t pad08[0x14 - 0x08];
    int32_t eState;                 // 14
    uint8_t pad18[0x40 - 0x18];
};

// src: PC_PDB_2019 (CombatPathManager)
class CombatPathManager
{
public:
    bool SetPath(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request, const BSTSmartPointer<BSPathingSolution>& solution);
    bool QueueRequest(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request);
};

extern CombatPathManager* DAT_145a5c770;    // the combat path manager


class BSPathingLOSGridMap;
class BSPathingLOSMap;

// src: PC_PDB_2019 (CombatCoveredPath)
class CombatCoveredPath : public CombatPath
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    // src: reasoned name (the request state of the covered path)
    int32_t GetState() const { return m_coveredState; }

    int32_t m_coveredState;         // 40
    uint8_t pad44[0x78 - 0x44];
};

// src: PC_PDB_2019 (CombatPathingGoalPolicy)
class CombatPathingGoalPolicy
{
public:
    void* pSearch;                  // 00 (reasoned name: the search the policy belongs to)
};

// src: PC_PDB_2019 (CombatPathingGoalPolicyAvoidThreat)
class CombatPathingGoalPolicyAvoidThreat : public CombatPathingGoalPolicy
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        apLoadGameBuffer->LoadDataEndian(&fCurrentThreatScore, sizeof(fCurrentThreatScore), sizeof(fCurrentThreatScore));
        apLoadGameBuffer->LoadDataEndian(&fActorHealth, sizeof(fActorHealth), sizeof(fActorHealth));
    }

    float fCurrentThreatScore;      // 08
    float fActorHealth;             // 0c
};

// src: symbol map (CombatPathingSearchPolicyStandard)
class CombatPathingSearchPolicyStandard
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad00[0x18];
};

// src: PC_PDB_2019 (CombatPathDestinationNone)
class CombatPathDestinationNone
{
public:
    void LoadGame(BGSLoadGameBuffer*) {}
};
// src: symbol map (CombatPathingRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathingRequestGeneric
{
};

// src: symbol map (CombatPathRequest<T>)
template <class T>
class CombatPathRequest
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    void* m_request;                // 00
};

// src: PC_PDB_2019 (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >::LoadGame(apLoadGameBuffer);
        GoalPolicy.LoadGame(apLoadGameBuffer);
        SearchPolicy.LoadGame(apLoadGameBuffer);
    }

    Goal GoalPolicy;                // 08
    Search SearchPolicy;            // 20
};


// src: PC_PDB_2019 (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 0x1410efa50
template <class Path, class Request, class Destination>
void CombatPathT<Path, Request, Destination>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    Path::LoadGame(apLoadGameBuffer);
    Request::LoadGame(apLoadGameBuffer);
    Destination::LoadGame(apLoadGameBuffer);
    if (this->GetState() == 8) {
        PathingStreamLoadGame stream;
        stream.PathingStreamLoadGame_ctor(apLoadGameBuffer);
        BSTSmartPointer<BSPathingSolution> sppath;
        stream.Stream().ReadSolution(sppath);
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        DAT_145a5c770->SetPath(this, request, sppath);
        request.Release();
        sppath.Release();
        stream.PathingStreamLoadGame_dtor();
    } else if (this->GetState() == 7) {
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        DAT_145a5c770->QueueRequest(this, request);
        request.Release();
    }
}

template class CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>;
}   // namespace f4m_1410efa50

// @f4 0x1410efbd0
// CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::LoadGame   combatpath.inl:73
namespace f4m_1410efbe0 {
// src: symbol map (BGSLoadGameBuffer)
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

class Actor;

class BGSLoadGameBuffer
{
public:
    virtual ~BGSLoadGameBuffer();

    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& handle);
};

void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);     // UpdateInitState: creates the singleton
extern MemoryManager DAT_1438cc980;                               // the memory manager singleton
extern uint32_t DAT_1438cce00;                                    // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: RTTI (BSPathingRequest)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy() { delete this; }

    volatile long m_refCount;   // 08
};

// src: PC_PDB_2019 (BSPathingSolution)
class BSPathingSolution
{
public:
    void BSPathingSolution_dtor();                                         // destructor

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy()
    {
        BSPathingSolution_dtor();
        GetMemoryManager().Deallocate(this, false);
    }

    volatile long m_refCount;   // 00
};

// src: symbol map (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pointer(0) {}
    explicit BSTSmartPointer(T* pointer) : m_pointer(pointer)
    {
        if (m_pointer)
            _InterlockedIncrement(&m_pointer->m_refCount);
    }

    // src: reasoned name (drops the reference without the destructor)
    void Release()
    {
        T* pointer = m_pointer;
        if (pointer && _InterlockedDecrement(&pointer->m_refCount) == 0)
            pointer->Destroy();
    }

    T* m_pointer;
};

// src: RTTI (BSPathingStreamRead)
class BSPathingStreamRead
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
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    // src: reasoned name (slot 13, reads a pathing request smart pointer)
    virtual void ReadRequest(BSTSmartPointer<BSPathingRequest>& request);
    // src: reasoned name (slot 14, reads a pathing solution smart pointer)
    virtual void ReadSolution(BSTSmartPointer<BSPathingSolution>& solution);
};

// src: symbol map (PathingStreamLoadGame); constructor and destructor are out of line
struct PathingStreamLoadGame
{
    void PathingStreamLoadGame_ctor(BGSLoadGameBuffer* buffer);                // constructor
    void PathingStreamLoadGame_dtor();                                         // destructor

    BSPathingStreamRead& Stream() { return *reinterpret_cast<BSPathingStreamRead*>(this); }

    void* m_vtable;                 // 00
    BGSLoadGameBuffer* m_buffer;    // 08
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath
{
public:
    virtual ~CombatPath();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    virtual void vf0d();
    virtual void vf0e();
    virtual void vf0f();
    virtual void vf10();
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    // src: reasoned name (slot 18, the pathing request of the path)
    virtual BSPathingRequest* GetPathingRequest() const;

    // src: reasoned name (the request state of the path)
    int32_t GetState() const { return eState; }

    uint8_t pad08[0x14 - 0x08];
    int32_t eState;                 // 14
    uint8_t pad18[0x40 - 0x18];
};

// src: PC_PDB_2019 (CombatPathManager)
class CombatPathManager
{
public:
    bool SetPath(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request, const BSTSmartPointer<BSPathingSolution>& solution);
    bool QueueRequest(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request);
};

extern CombatPathManager* DAT_145a5c770;    // the combat path manager


// src: symbol map (CombatPathingGoalPolicyAvoidThreat)
class CombatPathingGoalPolicyAvoidThreat
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        apLoadGameBuffer->LoadDataEndian(&m_field08, sizeof(m_field08), sizeof(m_field08));
        apLoadGameBuffer->LoadDataEndian(&m_field0c, sizeof(m_field0c), sizeof(m_field0c));
    }

    uint8_t pad08[0x8];
    uint32_t m_field08;    // 08
    uint32_t m_field0c;    // 0c
};

// src: symbol map (CombatPathingSearchPolicyStandard)
class CombatPathingSearchPolicyStandard
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad00[0x18];
};

// src: PC_PDB_2019 (CombatPathDestinationNone)
class CombatPathDestinationNone
{
public:
    void LoadGame(BGSLoadGameBuffer*) {}
};
// src: symbol map (CombatPathingRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathingRequestGeneric
{
};

// src: symbol map (CombatPathRequest<T>)
template <class T>
class CombatPathRequest
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    void* m_request;                // 00
};

// src: PC_PDB_2019 (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >::LoadGame(apLoadGameBuffer);
        GoalPolicy.LoadGame(apLoadGameBuffer);
        SearchPolicy.LoadGame(apLoadGameBuffer);
    }

    Goal GoalPolicy;                // 08
    Search SearchPolicy;            // 20
};


// src: PC_PDB_2019 (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 0x1410efbe0
template <class Path, class Request, class Destination>
void CombatPathT<Path, Request, Destination>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    Path::LoadGame(apLoadGameBuffer);
    Request::LoadGame(apLoadGameBuffer);
    Destination::LoadGame(apLoadGameBuffer);
    if (this->GetState() == 8) {
        PathingStreamLoadGame stream;
        stream.PathingStreamLoadGame_ctor(apLoadGameBuffer);
        BSTSmartPointer<BSPathingSolution> sppath;
        stream.Stream().ReadSolution(sppath);
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        DAT_145a5c770->SetPath(this, request, sppath);
        request.Release();
        sppath.Release();
        stream.PathingStreamLoadGame_dtor();
    } else if (this->GetState() == 7) {
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        DAT_145a5c770->QueueRequest(this, request);
        request.Release();
    }
}

template class CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>;
}   // namespace f4m_1410efbe0

// @f4 0x1410efd60
// CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>::LoadGame   combatpathingrequestgeneric.inl:73
namespace f4m_1410efd70 {
struct Object;

struct Member170_Object
{
	char data[0x4];
};

struct Member174_Object
{
	char data[0x4];
};

struct Member178_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x170];
	Member170_Object k170;
	Member174_Object k174;
	Member178_Object k178;
};

void CombatPathingRequest_LoadGame();
void BGSLoadGameBuffer_LoadDataEndian(unsigned __int64, void*, unsigned int, unsigned int);
void CombatPathingSearchPolicyStandard_LoadGame(void*, unsigned __int64);

void CombatPathingRequestGeneric_LoadGame(Object* apThis, unsigned __int64 auiArg1)
{
	CombatPathingRequest_LoadGame();
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->k170, 4, 4);
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->k174, 4, 4);
	CombatPathingSearchPolicyStandard_LoadGame(&apThis->k178, auiArg1);
}
}   // namespace f4m_1410efd70

// @f4 0x1410efdc0
// CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextAvoidThreat,CombatBehaviorContextBase> >::LoadGame   combatblackboard.inl:644
namespace f4m_1410efdd0 {
// addr: 0x140886780
// src: reasoned name

extern "C" {
void* BSTSingletonImplicit_QInstance(void*);
uint32_t BGSLoadGameBuffer_LoadVariableSizedValue(void*);
void BSFixedString_ctor_3(void*);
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
        BSFixedString_ctor_3(&local);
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
}   // namespace f4m_1410efdd0

// @f4 0x1410f0350
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextAvoidThreat>::SaveGame   combatbehaviortreenode.inl:357
namespace f4m_1410f0360 {
struct Node_1410f0360 {
    uint64_t unk00;     
    uint32_t unk08;     
    uint32_t unk0c;     
    uint32_t value;     
};

struct Owner_1410f0360 {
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
    uint32_t offset;    
};

Node_1410f0360* CombatStaticBlackboard_SaveGame(void* slot, void* key);
int BGSSaveGameBuffer_SaveFormID(void* target, uint32_t value, uint32_t extra);

int CombatBehaviorTreeCreateContextNode_SaveGame(void* key, Owner_1410f0360* owner, void* target)
{
    Node_1410f0360** slot = (Node_1410f0360**)(owner->offset + owner->unk00);
    CombatStaticBlackboard_SaveGame(slot, target);
    Node_1410f0360* node = *slot;
    uint32_t value = node ? node->value : 0;
    return BGSSaveGameBuffer_SaveFormID(target, value, 0);
}
}   // namespace f4m_1410f0360

// @f4 0x1410f0450
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAvoidThreatCover>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_1410f0460 {
struct Stream_1410f0460;

class WriterBase_1410f0460
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Write(void* field);

    char pad08[8];
};

class Writer_FUN_140f3fe10 : public WriterBase_1410f0460
{
public:
    Writer_FUN_140f3fe10(Stream_1410f0460* stream) throw();
};

struct Inner_1410f0460
{
    void AITimer_SaveGame(Stream_1410f0460* stream) throw();
};

struct Target_1410f0460
{
    void* header;           // 0x00
    char field08[8];        // 0x08
    Inner_1410f0460 inner;  // 0x10
};

struct Context_1410f0460
{
    char* base;             // 0x00
    char pad08[0x118];
    uint32_t offset;        // 0x120
};

void CombatObjectT_Save(Stream_1410f0460* stream, void* header) throw();
void PathingStreamSaveGame_dtor(WriterBase_1410f0460* writer) throw();

struct Object_1410f0460
{
    void CombatBehaviorTreeNodeObjectBase_SaveGame_4(Context_1410f0460* ctx, Stream_1410f0460* stream);
};

void Object_1410f0460::CombatBehaviorTreeNodeObjectBase_SaveGame_4(Context_1410f0460* ctx, Stream_1410f0460* stream)
{
    Target_1410f0460* target = (Target_1410f0460*)(ctx->base + ctx->offset);
    CombatObjectT_Save(stream, target->header);
    {
        Writer_FUN_140f3fe10 writer(stream);
        WriterBase_1410f0460& base = writer;
        base.Write(&target->field08);
        PathingStreamSaveGame_dtor(&writer);
    }
    target->inner.AITimer_SaveGame(stream);
}
}   // namespace f4m_1410f0460

// @f4 0x1410f04d0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorEvadeThreat>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_1410f04e0 {
typedef void (*StoredCallback1)(uint64_t, uint64_t);
void CombatObjectT_Save(uint64_t, uint64_t);
void PathingStreamSaveGame_ctor(uint64_t, uint64_t);
void PathingStreamSaveGame_dtor(uint64_t);

void CombatBehaviorTreeNodeObjectBase_SaveGame_6(uint64_t argument1,int64_t *argument2,uint64_t argument3)

{
  uint32_t value1;
  int64_t value2;
  int64_t alStack_18 [2];
  
  value1 = *(uint32_t *)(argument2 + 0x24);
  value2 = *argument2;
  CombatObjectT_Save((uint64_t)(argument3),(uint64_t)(*(uint64_t *)((uint64_t)value1 + value2)));
  PathingStreamSaveGame_ctor((uint64_t)(alStack_18),(uint64_t)(argument3));
  (*reinterpret_cast<const StoredCallback1*>((alStack_18[0] + 0x60)))((uint64_t)(alStack_18), (uint64_t)((uint64_t *)((uint64_t)value1 + value2) + 1));
  PathingStreamSaveGame_dtor((uint64_t)(alStack_18));
  return;
}
}   // namespace f4m_1410f04e0

// @f4 0x1410f0a90
// CombatNavmeshSearchT<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::Search   combatpathbuilder.inl:305
namespace f4m_1410f0aa0 {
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

extern int32_t BSTArray_ForEach_4(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach_4(Shapes, fn) == 1;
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
            if (BSTArray_ForEach_4(spSearchArea->Shapes, fn) != 1) {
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

class CombatPathingGoalPolicyAvoidThreat {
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

// src: PC_PDB_2019 0x1410f0aa0
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::Search()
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
}   // namespace f4m_1410f0aa0

// @f4 0x1410f0c00
// CombatNavmeshSearchT<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>::Search   combatpathbuilder.inl:305
namespace f4m_1410f0c10 {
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

extern int32_t BSTArray_ForEach_4(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach_4(Shapes, fn) == 1;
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
            if (BSTArray_ForEach_4(spSearchArea->Shapes, fn) != 1) {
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

class CombatPathingGoalPolicyAvoidThreat {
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

// src: PC_PDB_2019 0x1410f0c10
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>::Search()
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
}   // namespace f4m_1410f0c10

// @f4 0x1410f1440
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAvoidThreatCover>::Update   combatbehaviortreenode.inl:38
namespace f4m_1410f1450 {
extern float AITimer_fTimer;
extern __declspec(thread) uint32_t CombatBehaviorController_pCurrentThread;
extern void CombatBehaviorThread_Ascend(uint64_t);

void CombatBehaviorTreeNodeObjectBase_Update_4(uint64_t argument1,int64_t *argument2)
{

  if (*(float *)((uint64_t)*(uint32_t *)(argument2 + 0x24) + 0x14 + *argument2) <=
      AITimer_fTimer - *(float *)((uint64_t)*(uint32_t *)(argument2 + 0x24) + 0x10 + *argument2)) {
    CombatBehaviorThread_Ascend((uint64_t)(*(uint64_t *)
                   &CombatBehaviorController_pCurrentThread));
    return;
  }
  return;
}
}   // namespace f4m_1410f1450

// @f4 0x1410f1680
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorImmediateFallbackSelector<NextChildSelector> >::Validate   combatbehaviortreenode.h:89
namespace f4m_1410f1690 {
class NextChildSelector;

template <class T> class CombatBehaviorImmediateFallbackSelector;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorNode_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is above 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorImmediateFallbackSelector<NextChildSelector>>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is above 0.
bool CombatBehaviorTreeNodeObjectBase_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorImmediateFallbackSelector<NextChildSelector>>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorNode_Validate(thread);
}
}   // namespace f4m_1410f1690

// @f4 0x142abcaa0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142abcab0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142abcab0

// @f4 0x142abcad0
// `dynamic initializer for 'AvoidThreatTree''   combatbehavioravoidthreat.cpp:147
namespace f4m_142abcae0 {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeAvoidThreat {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeAvoidThreat AvoidThreatTree_f;
// vtable of CombatBehaviorTreeAvoidThreat (src: RTTI)
extern const void* const DAT_142d67fd0[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);
// destroys the global tree at exit
extern void destroy_AvoidThreatTree();
int atexit_f(void (*func)());

// src: RTTI + STRING "AvoidThreat": dynamic initializer of the global CombatBehaviorTreeAvoidThreat
void InitCombatBehaviorTreeAvoidThreat()
{
    CombatBehaviorTree_ctor(&AvoidThreatTree_f, "AvoidThreat");
    AvoidThreatTree_f.vtable = DAT_142d67fd0;
    atexit_f(destroy_AvoidThreatTree);
}
}   // namespace f4m_142abcae0

// @f4 0x142abcb60
// `dynamic initializer for 'autoRegisterCombatPathingGoalPolicyAvoidThreat''   combatbehavioravoidthreat.cpp:739
namespace f4m_142abcb70 {

struct StaticSlot {
    void* vtable;
};

int CombatPathingRequestGeneric_GetClassType();
void AutoRegisterSmartPtrDerivedPathingType_ctor(StaticSlot* slot, int value);
void AutoRegisterPathBuilderFactory_ctor(StaticSlot* slot, int value);
void AutoRegisterCombatPathingRequestGenericPath_ctor(StaticSlot* slot);
int atexit_f(void (*callback)());
void destroy_autoRegisterCombatPathingGoalPolicyAvoidThreat();

extern StaticSlot autoRegisterCombatPathingGoalPolicyAvoidThreat_f;
extern StaticSlot DAT_145ad8d90;
extern StaticSlot DAT_145ad8d98;
extern StaticSlot DAT_145ad8da0;
extern StaticSlot DAT_145ad8da8;
extern StaticSlot DAT_145ad8db0;
extern char DAT_142d68458;
extern char DAT_142d68478;
extern char DAT_142d68490;
extern char DAT_142d684b0;
extern char DAT_142d684d0;
extern char DAT_142d684f0;

// Static initialiser: sets up six registered slots and their vtables, then registers cleanup.
void init_autoRegisterCombatPathingGoalPolicyAvoidThreat() {
    AutoRegisterSmartPtrDerivedPathingType_ctor(&autoRegisterCombatPathingGoalPolicyAvoidThreat_f, CombatPathingRequestGeneric_GetClassType());
    AutoRegisterPathBuilderFactory_ctor(&DAT_145ad8d90, CombatPathingRequestGeneric_GetClassType());
    AutoRegisterCombatPathingRequestGenericPath_ctor(&DAT_145ad8d98);
    autoRegisterCombatPathingGoalPolicyAvoidThreat_f.vtable = &DAT_142d68458;
    DAT_145ad8d90.vtable = &DAT_142d68478;
    DAT_145ad8d98.vtable = &DAT_142d68490;
    DAT_145ad8da0.vtable = &DAT_142d684b0;
    DAT_145ad8da8.vtable = &DAT_142d684d0;
    DAT_145ad8db0.vtable = &DAT_142d684f0;
    atexit_f(destroy_autoRegisterCombatPathingGoalPolicyAvoidThreat);
}
}   // namespace f4m_142abcb70

// @f4 0x142abcc00
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142abcc10 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142abcc10

// @f4 0x142abcc80
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142abcc90 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ad8dd4;
extern float DAT_145ad8dd8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145ad8dd4 = fBS2HkScaleSC_f;
	DAT_145ad8dd8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142abcc90

// @f4 0x142abccb0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142abccc0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ad8dc4;
extern float DAT_145ad8dc8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145ad8dc4 = fHk2BSScaleSC;
	DAT_145ad8dc8 = fHk2BSScaleSC;
}
}   // namespace f4m_142abccc0

// @f4 0x142bebb70
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bebb80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bebb80

// @f4 0x142bebb80
// `dynamic atexit destructor for 'AvoidThreatTree''
namespace f4m_142bebb90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AvoidThreatTree_f;
void CombatBehaviorTree_dtor(void *object);

void destroy_AvoidThreatTree_2() { CombatBehaviorTree_dtor(&AvoidThreatTree_f); }
}   // namespace f4m_142bebb90

// @f4 0x142bebb90
// `dynamic atexit destructor for 'autoRegisterCombatPathingGoalPolicyAvoidThreat''
namespace f4m_142bebba0 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142c69d00[];
extern unsigned char DAT_142c69d18[];
extern unsigned char DAT_142d096b8[];
extern void* autoRegisterCombatPathingGoalPolicyAvoidThreat_f;
extern void* DAT_145ad8d90;
extern void* DAT_145ad8d98;
extern void* DAT_145ad8da0;
extern void* DAT_145ad8da8;
extern void* DAT_145ad8db0;

void* destroy_autoRegisterCombatPathingGoalPolicyAvoidThreat()
{
    DAT_145ad8db0 = DAT_142d096b8;
    DAT_145ad8da8 = DAT_142d096b8;
    DAT_145ad8da0 = DAT_142d096b8;
    DAT_145ad8d98 = DAT_142d096b8;
    DAT_145ad8d90 = DAT_142c69d00;
    autoRegisterCombatPathingGoalPolicyAvoidThreat_f = DAT_142c69d18;
    return DAT_142c69d18;
}
}   // namespace f4m_142bebba0
