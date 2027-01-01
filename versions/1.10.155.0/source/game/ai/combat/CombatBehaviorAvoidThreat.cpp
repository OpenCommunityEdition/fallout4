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

// @f4 0x1410dfee0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_1410dfef0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1410dfef0

// @f4 0x1410dff00
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_1410dff10 {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool lambda_3763db3e_op_call(void **item);
};

bool HolderStub::lambda_3763db3e_op_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_1410dff10

// @f4 0x1410dff40
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_1410dff50 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1410dff50

// @f4 0x1410dff50
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1410dff60 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1410dff60

// @f4 0x1410dffa0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1410dffb0 {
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
}   // namespace f4m_1410dffb0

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

// @f4 0x1410e3cc0
// <lambda_a0942808d14a679284ecd6ee63296eef>::operator()   combatpathingrequest.h:70
namespace f4m_1410e3cd0 {
struct Node_1410e3cd0
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_1410e3cd0* a_node, Node_1410e3cd0* a_other);

extern MatchFunc** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct NodeRef_1410e3cd0
{
    Node_1410e3cd0* node;
};

uint32_t lambda_a0942808_op_call(NodeRef_1410e3cd0* a_this, Node_1410e3cd0* a_node)
{
    if ((a_node->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_1410e3cd0

// @f4 0x1410e3d30
// <lambda_5fa5b3a935e3c733d720ef6300a768b4>::operator()   combatpathingrequest.h:71
namespace f4m_1410e3d40 {
struct Node_1410e3d40
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_1410e3d40* a_node, Node_1410e3d40* a_other);

extern MatchFunc** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct NodeRef_1410e3d40
{
    Node_1410e3d40* node;
};

uint32_t lambda_5fa5b3a9_op_call(NodeRef_1410e3d40* a_this, Node_1410e3d40* a_node)
{
    if ((a_node->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_1410e3d40

// @f4 0x1410e3da0
// <lambda_1d429929c8350a6ba1a8166c392e4b04>::operator()   combatpathingrequest.h:72
namespace f4m_1410e3db0 {
struct CombatCondition
{
    uint16_t conditionId;
    uint8_t type;
    uint8_t flags;
};

struct CombatOperand
{
    uint16_t operandId;
    uint8_t type;
};

struct CombatConditionContext
{
    const CombatOperand* operand;
};

typedef uint8_t (*ConditionEvaluator)(const CombatCondition*, const CombatOperand*);
extern ConditionEvaluator** CombatMathUtilities_pCheckIntersectionFunctionArray;

uint32_t lambda_1d429929_op_call(const CombatConditionContext* context, const CombatCondition* condition)
{
    if (condition->flags & 0x80)
    {
        const CombatOperand* operand = context->operand;
        const uint8_t result = CombatMathUtilities_pCheckIntersectionFunctionArray[condition->type][operand->type](condition, operand);
        if (result != static_cast<uint8_t>(condition->flags & 1))
            return 0;
    }
    return 1;
}
}   // namespace f4m_1410e3db0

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

// @f4 0x1410e4ed0
// <lambda_0b4b677ec53f151a375a4baf24ccc74c>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1410e4ee0 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_0b4b677e_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1410e4ee0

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

// @f4 0x1410e4fd0
// <lambda_582565445ba3712dc0378ee90e1527be>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1410e4fe0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_58256544_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1410e4fe0

// @f4 0x1410e5020
// <lambda_582565445ba3712dc0378ee90e1527be>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1410e5030 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_58256544(ManagedObject* const& object)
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
}   // namespace f4m_1410e5030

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

// @f4 0x1410e52c0
// CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAvoidThreat,bool (__cdecl CombatBehaviorContextAvoidThreat::*)(void)const> >::operator<unsigned int> unsigned int   combatbehaviorexpression.h:63
namespace f4m_1410e52d0 {
struct CombatBehaviorTreeNode;
struct CombatBehaviorStack {
    unsigned char* pBuffer;
    unsigned int uiBufferSize, uiSize;
};
struct BehaviorFrame {
    const CombatBehaviorTreeNode* node;
    unsigned int offset;
};
struct BehaviorFrames {
    unsigned int capacity;
    union { BehaviorFrame* heap; BehaviorFrame local[16]; } storage;
    unsigned int size;
    const BehaviorFrame* data() const {
        return (capacity & 0x80000000) ? storage.local : storage.heap;
    }
};
class CombatBehaviorThread {
public:
    struct ObjectPtr {
        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };
    static CombatBehaviorThread* Current();
    CombatBehaviorStack Stack;
    BehaviorFrames StackFrameArray;
    unsigned int uiStackPosition;
    ObjectPtr ContextPtr;
};
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
inline CombatBehaviorThread* CombatBehaviorThread::Current(){return CombatBehaviorController_pCurrentThread;}
class CombatBehaviorContextAvoidThreat {};
template<class Context, class FunctionType> class CombatBehaviorMemberFunc { public: FunctionType Function; };
template<class E> class CombatBehaviorExpression {
public:
    E Expression;
    template<class T> operator T() const;
};
template<class Context> inline Context* CurrentBehaviorContext() {
    CombatBehaviorThread::ObjectPtr c = CombatBehaviorThread::Current()->ContextPtr;
    return reinterpret_cast<Context*>(c.pThread->Stack.pBuffer + c.pThread->StackFrameArray.data()[c.uiStackIndex].offset);
}
// src: PC_PDB_2019 0x1410e52d0
template<> template<>
CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAvoidThreat, bool (CombatBehaviorContextAvoidThreat::*)() const> >::operator unsigned int() const {
    return (CurrentBehaviorContext<CombatBehaviorContextAvoidThreat>()->*Expression.Function)();
}
}   // namespace f4m_1410e52d0

// @f4 0x1410e5320
// CombatBehaviorMemberFunc<CombatBehaviorContextAvoidThreat,bool (__cdecl CombatBehaviorContextAvoidThreat::*)(void)const>::operator<unsigned int> unsigned int   combatbehaviorexpression.h:144
namespace f4m_1410e5330 {
struct CombatBehaviorTreeNode;
struct CombatBehaviorStack {
    unsigned char* pBuffer;
    unsigned int uiBufferSize, uiSize;
};
struct BehaviorFrame {
    const CombatBehaviorTreeNode* node;
    unsigned int offset;
};
struct BehaviorFrames {
    unsigned int capacity;
    union { BehaviorFrame* heap; BehaviorFrame local[16]; } storage;
    unsigned int size;
    const BehaviorFrame* data() const {
        return (capacity & 0x80000000) ? storage.local : storage.heap;
    }
};
class CombatBehaviorThread {
public:
    struct ObjectPtr {
        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };
    static CombatBehaviorThread* Current();
    CombatBehaviorStack Stack;
    BehaviorFrames StackFrameArray;
    unsigned int uiStackPosition;
    ObjectPtr ContextPtr;
};
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
inline CombatBehaviorThread* CombatBehaviorThread::Current(){return CombatBehaviorController_pCurrentThread;}
class CombatBehaviorContextAvoidThreat {};
template<class Context, class FunctionType> class CombatBehaviorMemberFunc {
public:
    FunctionType Function;
    template<class T> operator T() const;
};
template<class Context> inline Context* CurrentBehaviorContext() {
    CombatBehaviorThread::ObjectPtr c = CombatBehaviorThread::Current()->ContextPtr;
    return reinterpret_cast<Context*>(c.pThread->Stack.pBuffer + c.pThread->StackFrameArray.data()[c.uiStackIndex].offset);
}
// src: PC_PDB_2019 0x1410e5330
template<> template<>
CombatBehaviorMemberFunc<CombatBehaviorContextAvoidThreat, bool (CombatBehaviorContextAvoidThreat::*)() const>::operator unsigned int() const {
    return (CurrentBehaviorContext<CombatBehaviorContextAvoidThreat>()->*Function)();
}
}   // namespace f4m_1410e5330

// @f4 0x1410e53e0
// CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAvoidThreat,bool (__cdecl CombatBehaviorContextAvoidThreat::*)(void)>,OpNot> >::operator<bool> bool   combatbehaviorexpression.h:63
namespace f4m_1410e53f0 {
class CombatBehaviorTreeNode;
class CombatBehaviorThread;

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatBehaviorContextAvoidThreat
{
public:
    void* pVtable;   // 0x00
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacity;
    union
    {
        void* heap;
        char local[N];
    };
};

// One frame of the behaviour thread: the node and the offset of its context on the byte stack.
struct CombatBehaviorStackFrame
{
    const CombatBehaviorTreeNode* pNode;   // 0x00
    uint32_t uiStackOffset;                // 0x08
};

struct CombatBehaviorStackFrameArray : BSTSmallArrayHeapAllocator<16 * sizeof(CombatBehaviorStackFrame)>, BSTArrayBase
{
    const CombatBehaviorStackFrame* GetData() const
    {
        return (capacity & 0x80000000) ? reinterpret_cast<const CombatBehaviorStackFrame*>(local) : static_cast<const CombatBehaviorStackFrame*>(heap);
    }
};

class CombatBehaviorStack
{
public:
    uint8_t* pBuffer;        // 0x00
    uint32_t uiBufferSize;   // 0x08
    uint32_t uiSize;         // 0x0C
};

class CombatBehaviorThread
{
public:
    struct ObjectPtr
    {
        CombatBehaviorThread* pThread;   // 0x00
        uint32_t uiStackIndex;           // 0x08

        template <class T>
        T* Get() const
        {
            return reinterpret_cast<T*>(pThread->Stack.pBuffer + pThread->StackFrameArray.GetData()[uiStackIndex].uiStackOffset);
        }
    };

    // The context object of the current thread's context frame.
    template <class T>
    static T* GetCurrentContext()
    {
        CombatBehaviorThread* pCurrent = CombatBehaviorController_pCurrentThread;
        ObjectPtr kContext = pCurrent->ContextPtr;
        return kContext.Get<T>();
    }

    CombatBehaviorStack Stack;                       // 0x000
    CombatBehaviorStackFrameArray StackFrameArray;   // 0x010
    uint32_t uiStackPosition;                        // 0x120
    ObjectPtr ContextPtr;                            // 0x128
};

template <class Context, class Func>
class CombatBehaviorMemberFunc
{
public:
    bool operator()() const { return (CombatBehaviorThread::GetCurrentContext<Context>()->*pFunc)(); }

    Func pFunc;   // 0x00
};

struct OpNot
{
};

template <class Expr, class Op>
class CombatBehaviorUnaryExpression
{
public:
    Expr kExpression;   // 0x00
};

template <class E>
class CombatBehaviorExpression;

template <class Expr, class Op>
class CombatBehaviorExpression<CombatBehaviorUnaryExpression<Expr, Op> >
{
public:
    template <class T>
    operator T() const;

    CombatBehaviorUnaryExpression<Expr, Op> kExpression;   // 0x00
};

typedef CombatBehaviorMemberFunc<CombatBehaviorContextAvoidThreat, bool (CombatBehaviorContextAvoidThreat::*)()> AvoidMemberFunc;

// Negates the avoid threat context member function result.
// src: PC_PDB_2019 0x1410e53f0
template <>
template <>
CombatBehaviorExpression<CombatBehaviorUnaryExpression<AvoidMemberFunc, OpNot> >::operator bool() const
{
    return !(CombatBehaviorThread::GetCurrentContext<CombatBehaviorContextAvoidThreat>()->*kExpression.kExpression.pFunc)();
}
}   // namespace f4m_1410e53f0

// @f4 0x1410e54e0
// CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAvoidThreat,bool (__cdecl CombatBehaviorContextAvoidThreat::*)(void)>,OpNot>::operator<bool> bool   combatbehaviorexpression.h:50
namespace f4m_1410e54f0 {
class CombatBehaviorTreeNode;
class CombatBehaviorThread;

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatBehaviorContextAvoidThreat
{
public:
    void* pVtable;   // 0x00
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacity;
    union
    {
        void* heap;
        char local[N];
    };
};

// One frame of the behaviour thread: the node and the offset of its context on the byte stack.
struct CombatBehaviorStackFrame
{
    const CombatBehaviorTreeNode* pNode;   // 0x00
    uint32_t uiStackOffset;                // 0x08
};

struct CombatBehaviorStackFrameArray : BSTSmallArrayHeapAllocator<16 * sizeof(CombatBehaviorStackFrame)>, BSTArrayBase
{
    const CombatBehaviorStackFrame* GetData() const
    {
        return (capacity & 0x80000000) ? reinterpret_cast<const CombatBehaviorStackFrame*>(local) : static_cast<const CombatBehaviorStackFrame*>(heap);
    }
};

class CombatBehaviorStack
{
public:
    uint8_t* pBuffer;        // 0x00
    uint32_t uiBufferSize;   // 0x08
    uint32_t uiSize;         // 0x0C
};

class CombatBehaviorThread
{
public:
    struct ObjectPtr
    {
        CombatBehaviorThread* pThread;   // 0x00
        uint32_t uiStackIndex;           // 0x08

        template <class T>
        T* Get() const
        {
            return reinterpret_cast<T*>(pThread->Stack.pBuffer + pThread->StackFrameArray.GetData()[uiStackIndex].uiStackOffset);
        }
    };

    // The context object of the current thread's context frame.
    template <class T>
    static T* GetCurrentContext()
    {
        CombatBehaviorThread* pCurrent = CombatBehaviorController_pCurrentThread;
        ObjectPtr kContext = pCurrent->ContextPtr;
        return kContext.Get<T>();
    }

    CombatBehaviorStack Stack;                       // 0x000
    CombatBehaviorStackFrameArray StackFrameArray;   // 0x010
    uint32_t uiStackPosition;                        // 0x120
    ObjectPtr ContextPtr;                            // 0x128
};

template <class Context, class Func>
class CombatBehaviorMemberFunc
{
public:
    bool operator()() const { return (CombatBehaviorThread::GetCurrentContext<Context>()->*pFunc)(); }

    Func pFunc;   // 0x00
};

struct OpNot
{
};

template <class Expr, class Op>
class CombatBehaviorUnaryExpression
{
public:
    template <class T>
    operator T() const;

    Expr kExpression;   // 0x00
};

typedef CombatBehaviorMemberFunc<CombatBehaviorContextAvoidThreat, bool (CombatBehaviorContextAvoidThreat::*)()> AvoidMemberFunc;

// Negates the search context member function's result.
// src: PC_PDB_2019 0x1410e54f0
template <>
template <>
CombatBehaviorUnaryExpression<AvoidMemberFunc, OpNot>::operator bool() const
{
    return !(CombatBehaviorThread::GetCurrentContext<CombatBehaviorContextAvoidThreat>()->*kExpression.pFunc)();
}
}   // namespace f4m_1410e54f0

// @f4 0x1410e55f0
// CombatBehaviorTree::AddValueNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAvoidThreat,bool (__cdecl CombatBehaviorContextAvoidThreat::*)(void)const> > >   combatbehaviortree.h:72
namespace f4m_1410e5600 {
void CombatBehaviorTree_AddValueNodeT(void* apThis);

void* CombatBehaviorTree_AddValueNode(void* apThis)
{
	CombatBehaviorTree_AddValueNodeT(apThis);
	return apThis;
}
}   // namespace f4m_1410e5600

// @f4 0x1410e5610
// CombatBehaviorTree::AddValueNodeT<unsigned int,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAvoidThreat,bool (__cdecl CombatBehaviorContextAvoidThreat::*)(void)const> > >   combatbehaviortree.inl:86
namespace f4m_1410e5620 {
struct Allocator {
    uint32_t state;
};

struct FixedString {
    const char* data;
};

struct Node {
    void* vtable;
    char field_08[0x20];
    void* field_28;
    void* field_30;
};

struct Owner {
    char field_00[8];
    FixedString field_08;
};

extern Allocator DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142d69018;

void MemoryManager_UpdateInitState(Allocator* allocator, int* guard);
void* MemoryManager_Allocate(Allocator* allocator, size_t size, uint32_t alignment, bool flag);
void CombatBehaviorTreeNode_ctor(Node* node);
FixedString* BSFixedString_ctor(FixedString* string, const char* text);
void BSFixedString_op_assign(FixedString* target, FixedString* source);
void BSFixedString_dtor(FixedString* string);
int BSsprintf(char* buffer, size_t size, const char* format, ...);
void CombatBehaviorTree_AddNode(void* result, const char* text, Node* node);

// Builds a node, registers the name on the owner and hands the node to the result.
void* CombatBehaviorTree_AddValueNodeT(void* result, const char* name, void** value, Owner* owner)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Node* memory = static_cast<Node*>(MemoryManager_Allocate(&DAT_1438cc980, 0x38, 0, false));
    Node* node;
    if (memory) {
        CombatBehaviorTreeNode_ctor(memory);
        memory->vtable = &DAT_142d69018;
        memory->field_28 = owner;
        memory->field_30 = *value;
        node = memory;
    } else {
        node = 0;
    }
    FixedString string;
    BSFixedString_op_assign(&owner->field_08, BSFixedString_ctor(&string, name));
    BSFixedString_dtor(&string);
    char buffer[0x104];
    BSsprintf(buffer, 0x104, "ValueNode - %s", name);
    CombatBehaviorTree_AddNode(result, buffer, node);
    return result;
}
}   // namespace f4m_1410e5620

// @f4 0x1410e5700
// CombatBehaviorStack::Allocate<CombatBehaviorImmediateFallbackSelector<NextChildSelector> >   combatbehaviorstack.inl:74
namespace f4m_1410e5710 {
extern float AITimer_fTimer; // the default weight

// A 0x10-byte record built in the buffer.
struct Record_1410e5710
{
    Record_1410e5710() : target(0xFFFFFFFF), weight(AITimer_fTimer), unk0C(0) {}

    uint32_t unk00;  // 0x00
    uint32_t target; // 0x04
    float    weight; // 0x08
    uint32_t unk0C;  // 0x0C
};

struct Buffer_1410e5710;

// A reference to a record by its offset in the buffer.
struct RecordRef_1410e5710
{
    Buffer_1410e5710* buffer; // 0x00
    uint32_t          offset; // 0x08
};

// A growable byte buffer of records.
struct Buffer_1410e5710
{
    RecordRef_1410e5710 CombatBehaviorStack_Allocate();
    void                CombatBehaviorStack_CheckBuffer(uint32_t size); // makes room for size bytes

    uint8_t* data;  // 0x00
    uint32_t unk08;
    uint32_t used;  // 0x0C
};

// Appends a default record and returns a reference to it.
RecordRef_1410e5710 Buffer_1410e5710::CombatBehaviorStack_Allocate()
{
    uint32_t size = used + sizeof(Record_1410e5710);
    CombatBehaviorStack_CheckBuffer(size);
    RecordRef_1410e5710 ref;
    ref.buffer = this;
    ref.offset = used;
    used = size;
    new (data + ref.offset) Record_1410e5710();
    return ref;
}
}   // namespace f4m_1410e5710

// @f4 0x1410e5770
// CombatBehaviorStack::Allocate<CombatBehaviorWaitForEvent<CombatNewThreatEvent> >   combatbehaviorstack.inl:74
namespace f4m_1410e5780 {
uint64_t CombatBehaviorStack_CheckBuffer(uint64_t, uint32_t);
uint64_t CombatBehaviorEventSink_ctor(uint64_t);

uint64_t CombatBehaviorStack_Allocate_2(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    CombatBehaviorStack_CheckBuffer(arg1, (value1 + 8));
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = (value1 + 8);
    *reinterpret_cast<uint64_t*>(arg2) = arg1;
    *reinterpret_cast<uint32_t*>(arg2 + 0x8) = value3;
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1);
    if ((static_cast<uint64_t>(value3) + value7) == 0) {
        return arg2;
    }
    CombatBehaviorEventSink_ctor((static_cast<uint64_t>(value3) + value7) + 0x1);
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(value3) + value7) + 0x4) = 3;
    return arg2;
}
}   // namespace f4m_1410e5780

// @f4 0x1410e57d0
// CombatBehaviorStack::Allocate<CombatBehaviorAvoidThreat>   combatbehaviorstack.inl:74
namespace f4m_1410e57e0 {
struct CombatBehaviorAvoidThreat
{
    uint64_t m_target;
    uint64_t m_threat;
    uint64_t m_behavior;
    uint32_t m_minDistance;
    uint32_t m_maxDistance;
    uint32_t m_minAngle;
    uint32_t m_maxAngle;
    uint32_t m_flags;
};

static inline void initAvoidThreat(CombatBehaviorAvoidThreat* p)
{
    p->m_minDistance = 0xff7fffffU;
    p->m_maxDistance = 0xff7fffffU;
    p->m_target = 0;
    (&p->m_minAngle)[0] = 0xff7fffffU;
    p->m_maxAngle = 0xff7fffffU;
    p->m_threat = 0;
    p->m_flags = 0;
    p->m_behavior = 0;
}

struct CombatBehaviorStack
{
    uint8_t* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;

    struct ObjectPtr
    {
        CombatBehaviorStack* pStack;
        uint32_t uiIndex;
    };

    ObjectPtr CombatBehaviorStack_Allocate_3();
};

extern "C" void CombatBehaviorStack_CheckBuffer(CombatBehaviorStack*, uint32_t);

CombatBehaviorStack::ObjectPtr CombatBehaviorStack::CombatBehaviorStack_Allocate_3()
{
    uint32_t newSize = uiSize + 0x30;
    CombatBehaviorStack_CheckBuffer(this, newSize);
    uint32_t index = uiSize;
    ObjectPtr result;
    result.pStack = this;
    result.uiIndex = index;
    uiSize = newSize;
    CombatBehaviorAvoidThreat* p = (CombatBehaviorAvoidThreat*)(pBuffer + index);
    if (p)
    {
        initAvoidThreat(p);
    }
    return result;
}
}   // namespace f4m_1410e57e0

// @f4 0x1410e5850
// CombatBehaviorStack::Allocate<CombatBehaviorAvoidThreatCover>   combatbehaviorstack.inl:74
namespace f4m_1410e5860 {
// CombatBehaviorStack_Allocate_4: appends a new 24-byte record to a byte buffer: makes room for it (CombatBehaviorStack_CheckBuffer), builds it in place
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
    RecordHandle CombatBehaviorStack_Allocate_4();
    void CombatBehaviorStack_CheckBuffer(uint32_t size);   // makes room for the given size

    uint8_t* data;
    uint32_t unknown008;
    uint32_t size;
};

RecordHandle ByteBuffer::CombatBehaviorStack_Allocate_4()
{
    uint32_t newSize = size + sizeof(Record);
    CombatBehaviorStack_CheckBuffer(newSize);
    RecordHandle handle = { this, size };
    size = newSize;
    new (data + handle.offset) Record;
    return handle;
}
}   // namespace f4m_1410e5860

// @f4 0x1410e58b0
// CombatBehaviorStack::Allocate<CombatBehaviorContextAvoidThreat>   combatbehaviorstack.inl:74
namespace f4m_1410e58c0 {
uint64_t BSTSingletonImplicit_QInstance();
uint64_t CombatBehaviorStack_CheckBuffer(uint64_t, uint32_t);
uint64_t CombatStaticBlackboard_ctor(uint64_t);

uint64_t CombatBehaviorStack_Allocate_5(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = BSTSingletonImplicit_QInstance();
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(callResult1 + 0x18);
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    CombatBehaviorStack_CheckBuffer(arg1, (((((value2 + 3) & 0xfffffffcu) + 8) & 0xfffffffcu) + value3));
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = (((((value2 + 3) & 0xfffffffcu) + 8) & 0xfffffffcu) + value3);
    *reinterpret_cast<uint64_t*>(arg2) = arg1;
    *reinterpret_cast<uint32_t*>(arg2 + 0x8) = value5;
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(arg1);
    if ((static_cast<uint64_t>(value5) + value9) == 0) {
        return arg2;
    }
    CombatStaticBlackboard_ctor((static_cast<uint64_t>(value5) + value9));
    *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(value5) + value9)) = 0;
    return arg2;
}
}   // namespace f4m_1410e58c0

// @f4 0x1410e5920
// CombatBehaviorStack::Allocate<CombatBehaviorDodgeThreat>   combatbehaviorstack.inl:74
namespace f4m_1410e5930 {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    template <class T>
    ObjectPtr Allocate();

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::SetFailed(bool)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_SetFailed(bool failed);
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend(uint32_t child);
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

// A time in the combat code; it starts as never.  src: reasoned
struct CombatTime {
    CombatTime() : time(-FLT_MAX) {}

    float time;
};

// A pointer that starts empty.  src: reasoned
struct CombatPointer {
    CombatPointer() : object(0) {}

    void* object;
};

// A behavior that dodges a threat.  src: RTTI (name); layout src: reasoned
class CombatBehaviorDodgeThreat {
public:
    CombatBehaviorDodgeThreat() : time1(-FLT_MAX), time2(-FLT_MAX), time3(-FLT_MAX), time4(-FLT_MAX) {}

    // CombatBehaviorDodgeThreat::Enter(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorDodgeThreat_Enter();
    void Enter() { CombatBehaviorDodgeThreat_Enter(); }

    CombatPointer first;
    CombatPointer second;
    CombatPointer third;
    float time1;
    float time2;
    float time3;
    float time4;
};

// Makes room for a CombatBehaviorDodgeThreat on top of the stack (rounded up to 4 bytes), constructs it there and returns where it is.
// src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorDodgeThreat>()
{
    uint32_t newSize = size + ((sizeof(CombatBehaviorDodgeThreat) + 3) & ~3u);
    CombatBehaviorStack_CheckBuffer(newSize);
    ObjectPtr object = { this, size };
    size = newSize;
    new (buffer + object.offset) CombatBehaviorDodgeThreat;
    return object;
}
}   // namespace f4m_1410e5930

// @f4 0x1410e59a0
// CombatBehaviorStack::Allocate<CombatBehaviorEvadeThreat>   combatbehaviorstack.inl:74
namespace f4m_1410e59b0 {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    template <class T>
    ObjectPtr Allocate();

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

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

    void* first;  // src: reasoned (three values, cleared)
    void* second;
    void* third;
};

// Makes room for a CombatBehaviorEvadeThreat on top of the stack (rounded up to 4 bytes), constructs it there and returns where it is.
// src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorEvadeThreat>()
{
    uint32_t newSize = size + ((sizeof(CombatBehaviorEvadeThreat) + 3) & ~3u);
    CombatBehaviorStack_CheckBuffer(newSize);
    ObjectPtr object = { this, size };
    size = newSize;
    new (buffer + object.offset) CombatBehaviorEvadeThreat;
    return object;
}
}   // namespace f4m_1410e59b0

// @f4 0x1410e5a00
// CombatBehaviorStack::Allocate<CombatBehaviorResetResource>   combatbehaviorstack.inl:74
namespace f4m_1410e5a10 {
struct BufferRef_140855d30_1410e5a10;

struct Buffer_140855d30_1410e5a10
{
    void CombatBehaviorStack_CheckBuffer(uint32_t a_size);
    BufferRef_140855d30_1410e5a10 CombatBehaviorStack_Allocate_6();

    char* data;          // 00
    uint32_t capacity;   // 08
    uint32_t size;       // 0C
};

struct BufferRef_140855d30_1410e5a10
{
    BufferRef_140855d30_1410e5a10(Buffer_140855d30_1410e5a10* a_buffer, uint32_t a_offset) : buffer(a_buffer), offset(a_offset) {}

    Buffer_140855d30_1410e5a10* buffer;  // 00
    uint32_t offset;           // 08
};

BufferRef_140855d30_1410e5a10 Buffer_140855d30_1410e5a10::CombatBehaviorStack_Allocate_6()
{
    const uint32_t newSize = size + 8;
    CombatBehaviorStack_CheckBuffer(newSize);
    const uint32_t offset = size;
    BufferRef_140855d30_1410e5a10 result(this, offset);
    size = newSize;
    new (data + offset) void*(0);
    return result;
}
}   // namespace f4m_1410e5a10

// @f4 0x1410e5a50
// CombatBehaviorStack::Allocate<CombatBehaviorResetResource,BSFixedString>   combatbehaviorstack.inl:86
namespace f4m_1410e5a60 {
struct Object;
struct Arg1;
struct Blob2;

struct Arg1;

struct Object
{
	Arg1 CombatBehaviorStack_Allocate_7(unsigned __int64 auiArg2);
	unsigned __int64 u0;
	char pad08[0x4];
	unsigned int uc;
};

struct Arg1
{
	Arg1(Object* apStack, unsigned int auiOffset) : p0(apStack), u8(auiOffset) {}
	Object* p0;
	unsigned int u8;
};

void CombatBehaviorStack_CheckBuffer(Object*, unsigned int);
void CombatBehaviorResetResource_ctor(Blob2*, unsigned __int64);

Arg1 Object::CombatBehaviorStack_Allocate_7(unsigned __int64 auiArg2)
{
	unsigned int v0 = this->uc + 8;
	CombatBehaviorStack_CheckBuffer(this, v0);
	unsigned int v1 = this->uc;
	Arg1 kResult(this, v1);
	this->uc = (unsigned int)v0;
	Blob2* v2 = (Blob2*)((char*)this->u0 + (unsigned __int64)v1);
	if (v2)
	{
	CombatBehaviorResetResource_ctor(v2, auiArg2);
	}
	return kResult;
}
}   // namespace f4m_1410e5a60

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

// @f4 0x1410e60e0
// CombatPathUtilities::CreateCombatPath<CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>   combatpathutilities.inl:69
namespace f4m_1410e60f0 {
// Factory: picks one of four object kinds from a type test and two flag bits,
// allocates it on the default heap, constructs it and runs its setup virtual.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Made_FUN_1410e60f0;

struct Flags_FUN_1410e60f0
{
	uint64_t bits;
};

struct MadeVtbl_FUN_1410e60f0
{
	void* slots[21];
	void (*Setup)(Made_FUN_1410e60f0* self, Flags_FUN_1410e60f0 flags); // 0xA8
};

struct Made_FUN_1410e60f0
{
	MadeVtbl_FUN_1410e60f0* vtbl;
};

struct Counted_FUN_1410e60f0
{
	uint8_t pad00[0x30];
	uint32_t count; // 0x30
};

struct Holder_FUN_1410e60f0
{
	uint8_t pad00[0x40];
	Counted_FUN_1410e60f0* counted; // 0x40
};

struct Source_FUN_1410e60f0
{
	uint8_t pad00[0x328];
	Holder_FUN_1410e60f0* holder; // 0x328
};

bool CombatPathUtilities_CheckUseCoveredPath(Source_FUN_1410e60f0* source, Flags_FUN_1410e60f0 flags);
bool CombatPathUtilities_CheckUseSharedPath(Source_FUN_1410e60f0* source, Flags_FUN_1410e60f0 flags);
bool TESObjectREFR_IsCellAttached(Source_FUN_1410e60f0* source);
Made_FUN_1410e60f0* CombatPathT_ctor(void* memory, Source_FUN_1410e60f0* source, void* target, void* extra, Flags_FUN_1410e60f0 flags);
Made_FUN_1410e60f0* CombatPathT_ctor_2(void* memory, Source_FUN_1410e60f0* source, void* target, void* extra, Flags_FUN_1410e60f0 flags);
Made_FUN_1410e60f0* CombatPathT_ctor_3(void* memory, Source_FUN_1410e60f0* source, void* target, void* extra, Flags_FUN_1410e60f0 flags);
Made_FUN_1410e60f0* CombatPathT_ctor_4(void* memory, Source_FUN_1410e60f0* source, void* target, void* extra, Flags_FUN_1410e60f0 flags);

static void* HeapAllocate(unsigned int size)
{
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

Made_FUN_1410e60f0* CombatPathUtilities_CreateCombatPath(Source_FUN_1410e60f0* source, void* target, void* extra, Flags_FUN_1410e60f0 flags)
{
	Made_FUN_1410e60f0* made;
	if (CombatPathUtilities_CheckUseCoveredPath(source, flags))
	{
		if (CombatPathUtilities_CheckUseSharedPath(source, flags))
		{
			void* memory = HeapAllocate(0x100);
			made = memory ? CombatPathT_ctor(memory, source, target, extra, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0xA8);
			made = memory ? CombatPathT_ctor_2(memory, source, target, extra, flags) : 0;
		}
	}
	else
	{
		if (CombatPathUtilities_CheckUseSharedPath(source, flags))
		{
			void* memory = HeapAllocate(0xC8);
			made = memory ? CombatPathT_ctor_3(memory, source, target, extra, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0x70);
			made = memory ? CombatPathT_ctor_4(memory, source, target, extra, flags) : 0;
		}
	}
	made->vtbl->Setup(made, flags);
	return made;
}
}   // namespace f4m_1410e60f0

// @f4 0x1410e62c0
// CombatBehaviorTree::CreateConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAvoidThreat,bool (__cdecl CombatBehaviorContextAvoidThreat::*)(void)const> > >   combatbehaviortree.inl:178
namespace f4m_1410e62d0 {
// Heap that node allocations come from, and its initialisation flag.
extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142d68fb8;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint32_t size, uint32_t alignment, bool clear);
void CombatBehaviorTreeNode_ctor(void* node);

// Node with a vtable, a 64-bit value and a flag byte, 0x38 bytes.
struct TreeNode {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    uint64_t value;
    bool flag;
};

static inline void* AllocateFromHeap(uint32_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

// Allocates a node, constructs its base, and stores the flag and a copy of the source value.
TreeNode* CombatBehaviorTree_CreateConditionalNode(const uint64_t* source, bool flag)
{
    TreeNode* node = static_cast<TreeNode*>(AllocateFromHeap(0x38));
    if (node != 0) {
        CombatBehaviorTreeNode_ctor(node);
        node->vtable = &DAT_142d68fb8;
        node->value = *source;
        node->flag = flag;
        return node;
    }
    return 0;
}
}   // namespace f4m_1410e62d0

// @f4 0x1410e6350
// CombatBehaviorTree::CreateContext<CombatBehaviorContextAvoidThreat>   combatbehaviortree.inl:186
namespace f4m_1410e6360 {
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
class CombatBehaviorContextAvoidThreat;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeCreateContextNode<CombatBehaviorContextAvoidThreat>::Create();
}   // namespace f4m_1410e6360

// @f4 0x1410e6460
// CombatPathUtilities::CreateGenericPath<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>   combatpathutilities.h:59
namespace f4m_1410e6470 {
struct Counted {
    virtual void Destroy(uint32_t flags);
    uint32_t refCount;
};

struct KeyPart {
    void* first;
    void* second;
};

struct ValuePart {
    void* first;
    void* second;
    void* third;
};

struct Request {
    Counted* handle;
    KeyPart key;
    ValuePart value;
};

struct Target {
    void* CombatPathUtilities_CreateCombatPath(Request* req, void** scratch);
    void* CombatPathUtilities_CreateGenericPath(KeyPart* key, ValuePart* value);
};

void* Target::CombatPathUtilities_CreateGenericPath(KeyPart* key, ValuePart* value)
{
    void* scratch;
    Request req;
    req.handle = 0;
    req.key = *key;
    req.value = *value;
    void* result = CombatPathUtilities_CreateCombatPath(&req, &scratch);
    if (req.handle) {
        if (_InterlockedDecrement((long*)&req.handle->refCount) == 0)
            req.handle->Destroy(1);
    }
    return result;
}
}   // namespace f4m_1410e6470

// @f4 0x1410e64d0
// CombatPathUtilities::CreateGenericPath<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard,CombatPathDestinationNone>   combatpathutilities.inl:19
namespace f4m_1410e64e0 {
// src: RTTI
class Actor;
// src: RTTI
class CombatPath;

// src: RTTI
class CombatPathingGoalPolicy {
public:
    void* pSearch;
};

// src: RTTI
class CombatPathingGoalPolicyAvoidThreat : public CombatPathingGoalPolicy {
public:
    float fCurrentThreatScore;
    float fActorHealth;
};

// src: RTTI
class CombatPathingRequest;

// src: RTTI
class CombatPathingSearchPolicy {
public:
    void* pSearch;
};

// src: RTTI
class CombatPathingSearchPolicyStandard : public CombatPathingSearchPolicy {
public:
    CombatPathingRequest* pRequest;
    bool bBackwardSearch;
    bool bLargeActor;
    bool bCanWalk;
    bool bCanSwim;
    bool bCanFloat;
};

// src: RTTI
class CombatPathDestination {
};

// src: RTTI
class CombatPathDestinationNone : public CombatPathDestination {
};

// src: PC_PDB_2019 CombatFlagsT<__int64>
template <class T>
class CombatFlagsT {
public:
    T Flags;
};

// Reference-counted object owned by a path request.
struct RefCounted_1410e64e0 {
    virtual void Destroy_1410e64e0(int aFlags);
    long iRefCount;
};

// Intrusive pointer to a reference-counted object.
struct Object_1410e64e0 {
    RefCounted_1410e64e0* pObject;

    Object_1410e64e0() : pObject(0) {}
    ~Object_1410e64e0()
    {
        if (pObject && _InterlockedDecrement(&pObject->iRefCount) == 0)
            pObject->Destroy_1410e64e0(1);
    }
};

// src: PC_PDB_2019 CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>
template <class G, class S>
class CombatPathRequestGeneric {
public:
    Object_1410e64e0 spRequest;
    G GoalData;
    S SearchData;

    CombatPathRequestGeneric(const G& arGoal, const S& arSearch)
        : GoalData(arGoal), SearchData(arSearch) {}
};

// src: PC_PDB_2019 CombatPathUtilities
class CombatPathUtilities {
public:
    template <class G, class S, class D>
    static CombatPath* CreateGenericPath(Actor* apActor, const G& arGoalPolicy, const S& arSearchPolicy,
                                         const D& arDestination, CombatFlagsT<__int64> aParameters);

protected:
    // src: PC_PDB_2019 0x1410e60f0
    template <class R, class D>
    static CombatPath* CreateCombatPath(Actor* apActor, const R& arRequest, const D& arDestination,
                                        CombatFlagsT<__int64> aParameters) throw();
};

// src: PC_PDB_2019 0x1410e64e0
template <>
CombatPath* CombatPathUtilities::CreateGenericPath<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard,
                                                  CombatPathDestinationNone>(
    Actor* apActor, const CombatPathingGoalPolicyAvoidThreat& arGoalPolicy,
    const CombatPathingSearchPolicyStandard& arSearchPolicy, const CombatPathDestinationNone& arDestination,
    CombatFlagsT<__int64> aParameters)
{
    CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard> request(
        arGoalPolicy, arSearchPolicy);
    return CreateCombatPath(apActor, request, arDestination, aParameters);
}
}   // namespace f4m_1410e64e0

// @f4 0x1410e6550
// CombatBehaviorTree::CreateObject<CombatBehaviorImmediateFallbackSelector<NextChildSelector> >   combatbehaviortree.inl:100
namespace f4m_1410e6560 {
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

// src: RTTI
class NextChildSelector;
// src: RTTI
template <class Selector>
class CombatBehaviorImmediateFallbackSelector;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorImmediateFallbackSelector<NextChildSelector> >::Create();
}   // namespace f4m_1410e6560

// @f4 0x1410e65c0
// CombatBehaviorTree::CreateObject<CombatBehaviorWaitForEvent<CombatNewThreatEvent> >   combatbehaviortree.inl:100
namespace f4m_1410e65d0 {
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

// src: RTTI
class CombatNewThreatEvent;
// src: RTTI
template <class Selector>
class CombatBehaviorWaitForEvent;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorWaitForEvent<CombatNewThreatEvent> >::Create();
}   // namespace f4m_1410e65d0

// @f4 0x1410e6630
// CombatBehaviorTree::CreateObject<CombatBehaviorAvoidThreat>   combatbehaviortree.inl:100
namespace f4m_1410e6640 {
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

class CombatBehaviorAvoidThreat;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorAvoidThreat>::Create();
}   // namespace f4m_1410e6640

// @f4 0x1410e66a0
// CombatBehaviorTree::CreateObject<CombatBehaviorAvoidThreatCover>   combatbehaviortree.inl:100
namespace f4m_1410e66b0 {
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

class CombatBehaviorAvoidThreatCover;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorAvoidThreatCover>::Create();
}   // namespace f4m_1410e66b0

// @f4 0x1410e6710
// CombatBehaviorTree::CreateObject<CombatBehaviorDodgeThreat>   combatbehaviortree.inl:100
namespace f4m_1410e6720 {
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

class CombatBehaviorDodgeThreat;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorDodgeThreat>::Create();
}   // namespace f4m_1410e6720

// @f4 0x1410e6780
// CombatBehaviorTree::CreateObject<CombatBehaviorEvadeThreat>   combatbehaviortree.inl:100
namespace f4m_1410e6790 {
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

class CombatBehaviorEvadeThreat;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorEvadeThreat>::Create();
}   // namespace f4m_1410e6790

// @f4 0x1410e67f0
// CombatBehaviorTree::CreateObject<CombatBehaviorResetResource,BSFixedString>   combatbehaviortree.inl:109
namespace f4m_1410e6800 {
// CombatBehaviorTreeNode: the base of every node in a combat behavior tree.  // src: PDB 1.10.155
struct CombatBehaviorTreeNode
{
    const void *pvfTable;                    // 0x00
    unsigned __int8 padName[0x8];           // 0x08  BSFixedString Name
    CombatBehaviorTreeNode *pParent;        // 0x10
    CombatBehaviorTreeNode **pChildArray;    // 0x18
    unsigned int uiChildCount;              // 0x20
};

// A node carrying one data member beyond the base node.  // src: PDB 1.10.155
template <class DataT>
struct CombatBehaviorTreeNodeObject1 : CombatBehaviorTreeNode
{
    DataT Data1; // 0x28
};

// CombatBehaviorTree: builds and owns the nodes of a combat behavior tree.  // src: PDB 1.10.155
namespace CombatBehaviorTree
{
    CombatBehaviorTreeNodeObject1<BSFixedString> *CreateObject(const BSFixedString *arData1);
}

// The reset-resource node this factory builds.  // src: PDB 1.10.155
typedef CombatBehaviorTreeNodeObject1<BSFixedString> CombatBehaviorResetResource;

// The node buffer shared by the behavior tree, guarded by the init fence next to it.
extern "C" unsigned char DAT_1438cc980[]; // combat behavior tree node buffer
extern "C" unsigned DAT_1438cce00;        // init fence: 2 when the buffer exists
// Vtable of CombatBehaviorTreeNodeObject1<CombatBehaviorResetResource, BSFixedString>.
extern "C" const void *DAT_142d68f58[];   // src: PDB 1.10.155

// MemoryManager::UpdateInitState, MemoryManager::Allocate.  // src: PDB 1.10.155
void MemoryManager_UpdateInitState(void *apBuffer, unsigned *apInitFence);
void *MemoryManager_Allocate(void *apBuffer, unsigned int aSize, unsigned int aAlign, bool aZero);
// CombatBehaviorTreeNode::CombatBehaviorTreeNode.  // src: PDB 1.10.155
void CombatBehaviorTreeNode_ctor(CombatBehaviorTreeNode *pThis);
// BSFixedString::BSFixedString.  // src: PDB 1.10.155
void BSFixedString_ctor_2(BSFixedString *pThis, const BSFixedString *arRhs);

// Builds one reset-resource node from the supplied string data.
CombatBehaviorResetResource *CombatBehaviorTree::CreateObject(const BSFixedString *arData1)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

    CombatBehaviorResetResource *node =
        (CombatBehaviorResetResource *)MemoryManager_Allocate(DAT_1438cc980, 0x30u, 0u, false);
    if (node != nullptr)
    {
        CombatBehaviorTreeNode_ctor(node);
        node->pvfTable = DAT_142d68f58;
        BSFixedString_ctor_2(&node->Data1, arData1);
        return node;
    }
    return node;
}
}   // namespace f4m_1410e6800

// @f4 0x1410e6880
// CombatBehaviorStack::Deallocate<CombatBehaviorWaitForEvent<CombatNewThreatEvent> >   combatbehaviorstack.inl:138
namespace f4m_1410e6890 {
void CombatBehaviorWaitForEvent_scalar_deleting_destructor(void* item, void* replacement);

// A stack of 8-byte items kept in a byte buffer.
struct ByteStack {
    void CombatBehaviorStack_Deallocate();

    char* buffer;
    uint32_t unk08;
    uint32_t used;
};

// Pops the top item: releases it, then drops its 8 bytes.
void ByteStack::CombatBehaviorStack_Deallocate()
{
    CombatBehaviorWaitForEvent_scalar_deleting_destructor(buffer + (used - 8), 0);
    used -= 8;
}
}   // namespace f4m_1410e6890

// @f4 0x1410e68b0
// CombatBehaviorStack::Deallocate<CombatBehaviorAvoidThreat>   combatbehaviorstack.inl:138
namespace f4m_1410e68c0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x4];
    int mc; // +0xc
};

struct Object2
{
    Object5* m0; // +0x0
    Object4* m8; // +0x8
    Object3* m10; // +0x10
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object4
{
    virtual void vf0(int);
    int m8; // +0x8
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};



void CombatBehaviorStack_Deallocate_2(Object* apArg1)
{
    Object2* sub = (Object2*)((uint8_t*)apArg1->m0 + ((unsigned __int64)(unsigned int)(apArg1->mc - 0x30)));
    if (sub->m10 != 0)
    {
        Object3* value2 = sub->m10;
        long count0 = _InterlockedDecrement((long*)&sub->m10->m8);
        if (count0 == 0)
        {
            value2->vf1();
        }
    }
    if (sub->m8 != 0)
    {
        Object4* value3 = sub->m8;
        if (_InterlockedDecrement((long*)&sub->m8->m8) == 0)
        {
            value3->vf0(1);
        }
    }
    if (sub->m0 != 0)
    {
        Object5* value4 = sub->m0;
        if (_InterlockedDecrement((long*)&sub->m0->m8) == 0)
        {
            value4->vf1();
        }
    }
    apArg1->mc += -0x30;
}
}   // namespace f4m_1410e68c0

// @f4 0x1410e6930
// CombatBehaviorStack::Deallocate<CombatBehaviorAvoidThreatCover>   combatbehaviorstack.inl:138
namespace f4m_1410e6940 {
class Node {
public:
    virtual void vfunc00();
    virtual void Destroy();
    long refCount;
};

class Handle {
public:
    virtual ~Handle();
    long refCount;
};

struct Entry {
    Node* node;
    Handle* handle;
    void* extra;
};

struct EntryStack {
    char* data;
    uint32_t field08;
    uint32_t size;
};

void CombatBehaviorStack_Deallocate_3(EntryStack* stack)
{
    uint32_t offset = stack->size - sizeof(Entry);
    Entry* entry = (Entry*)(stack->data + offset);
    Handle* handle = entry->handle;
    if (handle) {
        uint32_t newRefCount = _InterlockedDecrement(&handle->refCount);
        if (newRefCount == 0)
            delete handle;
    }
    Node* node = entry->node;
    if (node) {
        uint32_t newRefCount = _InterlockedDecrement(&node->refCount);
        if (newRefCount == 0)
            node->Destroy();
    }
    stack->size -= sizeof(Entry);
}
}   // namespace f4m_1410e6940

// @f4 0x1410e6990
// CombatBehaviorStack::Deallocate<CombatBehaviorContextAvoidThreat>   combatbehaviorstack.inl:138
namespace f4m_1410e69a0 {
struct Buffer
{
    uint8_t* data;
    uint8_t unknown008[4];
    uint32_t size;
};

struct AllocState
{
    uint8_t unknown000[0x18];
    uint32_t alignment;
};

AllocState* BSTSingletonImplicit_QInstance();

void CombatBehaviorContextAvoidThreat_dtor(uint8_t* destination);

void CombatBehaviorStack_Deallocate_4(Buffer* buffer)
{
    AllocState* state = BSTSingletonImplicit_QInstance();
    uint32_t size = buffer->size;
    uint32_t blockSize = ((state->alignment + 3) & 0xfffffffc) + 8;
    uint8_t* destination = buffer->data + (size - blockSize);
    CombatBehaviorContextAvoidThreat_dtor(destination);
    buffer->size -= (blockSize + 3) & 0xfffffffc;
}
}   // namespace f4m_1410e69a0

// @f4 0x1410e69d0
// CombatBehaviorStack::Deallocate<CombatBehaviorDodgeThreat>   combatbehaviorstack.inl:138
namespace f4m_1410e69e0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x4];
    int mc; // +0xc
};

struct Object2
{
    Object5* m0; // +0x0
    Object4* m8; // +0x8
    Object3* m10; // +0x10
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object4
{
    virtual void vf0(int);
    int m8; // +0x8
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};



void CombatBehaviorStack_Deallocate_5(Object* apArg1)
{
    Object2* sub = (Object2*)((uint8_t*)apArg1->m0 + ((unsigned __int64)(unsigned int)(apArg1->mc - 0x28)));
    if (sub->m10 != 0)
    {
        Object3* value2 = sub->m10;
        long count0 = _InterlockedDecrement((long*)&sub->m10->m8);
        if (count0 == 0)
        {
            value2->vf1();
        }
    }
    if (sub->m8 != 0)
    {
        Object4* value3 = sub->m8;
        if (_InterlockedDecrement((long*)&sub->m8->m8) == 0)
        {
            value3->vf0(1);
        }
    }
    if (sub->m0 != 0)
    {
        Object5* value4 = sub->m0;
        if (_InterlockedDecrement((long*)&sub->m0->m8) == 0)
        {
            value4->vf1();
        }
    }
    apArg1->mc += -0x28;
}
}   // namespace f4m_1410e69e0

// @f4 0x1410e6a50
// CombatBehaviorStack::Deallocate<CombatBehaviorEvadeThreat>   combatbehaviorstack.inl:138
namespace f4m_1410e6a60 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x4];
    int mc; // +0xc
};

struct Object2
{
    Object5* m0; // +0x0
    Object4* m8; // +0x8
    Object3* m10; // +0x10
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object4
{
    virtual void vf0(int);
    int m8; // +0x8
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};



void CombatBehaviorStack_Deallocate_6(Object* apArg1)
{
    Object2* sub = (Object2*)((uint8_t*)apArg1->m0 + ((unsigned __int64)(unsigned int)(apArg1->mc - 0x18)));
    if (sub->m10 != 0)
    {
        Object3* value2 = sub->m10;
        long count0 = _InterlockedDecrement((long*)&sub->m10->m8);
        if (count0 == 0)
        {
            value2->vf1();
        }
    }
    if (sub->m8 != 0)
    {
        Object4* value3 = sub->m8;
        if (_InterlockedDecrement((long*)&sub->m8->m8) == 0)
        {
            value3->vf0(1);
        }
    }
    if (sub->m0 != 0)
    {
        Object5* value4 = sub->m0;
        if (_InterlockedDecrement((long*)&sub->m0->m8) == 0)
        {
            value4->vf1();
        }
    }
    apArg1->mc += -0x18;
}
}   // namespace f4m_1410e6a60

// @f4 0x1410e6ad0
// CombatBehaviorStack::Deallocate<CombatBehaviorResetResource>   combatbehaviorstack.inl:138
namespace f4m_1410e6ae0 {
// src: modding community (NiRefObject: the reference count at +8; DeleteThis is vtable slot 1)
class PopStackObject {
public:
    virtual ~PopStackObject();
    virtual void DeleteThis();

    volatile long refCount;  // 08
};

// src: reasoned layout from this function: a 8-byte stack element, a reference-counted pointer first
struct PopStackElement8 {
    PopStackObject* object;  // 00

    ~PopStackElement8() throw()
    {
        PopStackObject* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0) {
            released->DeleteThis();
        }
    }
};

// src: reasoned layout from this function: a byte stack (data, capacity, used size)
struct PopStack8 {
    uint8_t* data;       // 00
    uint32_t capacity;   // 08
    uint32_t size;       // 0C
};

// src: the function's name is not known. Pops the stack's last 8-byte element: releases its pointer and shrinks the
// size.
void CombatBehaviorStack_Deallocate_7(PopStack8* stack)
{
    reinterpret_cast<PopStackElement8*>(stack->data + static_cast<uint32_t>(stack->size - static_cast<uint32_t>(sizeof(PopStackElement8))))->~PopStackElement8();
    stack->size -= sizeof(PopStackElement8);
}
}   // namespace f4m_1410e6ae0

// @f4 0x1410e6b00
// CombatBehaviorTree::EvaluateFunction<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAvoidThreat,bool (__cdecl CombatBehaviorContextAvoidThreat::*)   combatbehaviortree.inl:160
namespace f4m_1410e6b10 {
struct Node {
    void* vtable;
    uint8_t field_08[0x20];
    uint64_t field_28;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142d68b98;

extern void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool flag);
extern void MemoryManager_UpdateInitState(void* heap, void* state);
extern void CombatBehaviorTreeNode_ctor(Node* node);

// Allocates and constructs a node holding a copy of the source value.
Node* CombatBehaviorTree_EvaluateFunction(uint64_t* source)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    Node* node = static_cast<Node*>(MemoryManager_Allocate(&DAT_1438cc980, 0x30, 0, false));
    if (node != 0) {
        CombatBehaviorTreeNode_ctor(node);
        node->vtable = &DAT_142d68b98;
        node->field_28 = *source;
        return node;
    }
    return 0;
}
}   // namespace f4m_1410e6b10

// @f4 0x1410e6b80
// Find<BSFastNavmeshEdgeHandle,<lambda_77d020f952f03037e61100aeb62ee975>,BSTArrayHeapAllocator,unsigned short>   bstarrayalg.h:197
namespace f4m_1410e6b90 {
struct SearchEntry {
    char field_00[8];
    unsigned short key;
    char field_0a[14];
};

struct SearchKey {
    unsigned short key;
};

struct SearchArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    SearchEntry* entries() { return static_cast<SearchEntry*>(allocator.data); }
};

// Linear search of an array from a start index for the first entry whose key matches; -1 if none.
int Find_f(SearchArray* array, SearchKey* wanted, unsigned int start)
{
    int found = -1;
    for (unsigned int index = start; index < array->base.size && found == -1; ++index) {
        if (array->entries()[index].key == wanted->key)
            found = index;
    }
    return found;
}
}   // namespace f4m_1410e6b90

// @f4 0x1410e6bd0
// Find<BSFastNavmeshEdgeHandle,<lambda_804f46030769f81b92c38093627d0dd3>,BSTArrayHeapAllocator,unsigned short>   bstarrayalg.h:197
namespace f4m_1410e6be0 {
struct SearchEntry {
    char field_00[8];
    unsigned short key;
    char field_0a[14];
};

struct SearchKey {
    unsigned short key;
};

struct SearchArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    SearchEntry* entries() { return static_cast<SearchEntry*>(allocator.data); }
};

// Linear search of an array from a start index for the first entry whose key matches; -1 if none.
int Find_2(SearchArray* array, SearchKey* wanted, unsigned int start)
{
    int found = -1;
    for (unsigned int index = start; index < array->base.size && found == -1; ++index) {
        if (array->entries()[index].key == wanted->key)
            found = index;
    }
    return found;
}
}   // namespace f4m_1410e6be0

// @f4 0x1410e6c20
// BSTArray<CombatMathUtilities::GenericShape,BSTSmallArrayHeapAllocator<320> >::ForEach<<lambda_1d429929c8350a6ba1a8166c392e4b04> >   bstarray.h:712
namespace f4m_1410e6c30 {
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

// _lambda_1d429929c8350a6ba1a8166c392e4b04_: stops at the first flagged shape whose test result differs from its inverted bit (its type has no name in C++).
struct ShapeTest1d429929c8350a6ba1a8166c392e4b04 {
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

    // BSTArray<GenericShape, BSTSmallArrayHeapAllocator<320>>::ForEach<_lambda_1d429929c8350a6ba1a8166c392e4b04_>
    // src: modding community (Buffout 4 PDB)
    template <class Functor>
    BSContainer::ForEachResult BSTArray_ForEach(Functor& functor);

    uint32_t size;
};

// Calls functor on each shape until it asks to stop.
template <>
BSContainer::ForEachResult BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> >::BSTArray_ForEach<ShapeTest1d429929c8350a6ba1a8166c392e4b04>(ShapeTest1d429929c8350a6ba1a8166c392e4b04& functor)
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
}   // namespace f4m_1410e6c30

// @f4 0x1410e6cf0
// BSTArray<CombatMathUtilities::GenericShape,BSTSmallArrayHeapAllocator<320> >::ForEach<<lambda_5fa5b3a935e3c733d720ef6300a768b4> >   bstarray.h:712
namespace f4m_1410e6d00 {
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

// _lambda_5fa5b3a935e3c733d720ef6300a768b4_: stops at the first tested shape whose test result equals its inverted bit (its type has no name in C++).
struct ShapeTest5fa5b3a935e3c733d720ef6300a768b4 {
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

    // BSTArray<GenericShape, BSTSmallArrayHeapAllocator<320>>::ForEach<_lambda_5fa5b3a935e3c733d720ef6300a768b4_>
    // src: modding community (Buffout 4 PDB)
    template <class Functor>
    BSContainer::ForEachResult BSTArray_ForEach_2(Functor& functor);

    uint32_t size;
};

// Calls functor on each shape until it asks to stop.
template <>
BSContainer::ForEachResult BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> >::BSTArray_ForEach_2<ShapeTest5fa5b3a935e3c733d720ef6300a768b4>(ShapeTest5fa5b3a935e3c733d720ef6300a768b4& functor)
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
}   // namespace f4m_1410e6d00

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

// @f4 0x1410e6e50
// CombatPathBuilderUtilities::GetBuilderType<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard> const >   combatpathbuilder.inl:82
namespace f4m_1410e6e60 {
extern void BSCRC32_GenerateCRC(uint32_t* hash, const char* string, int unk1, int unk2);
// "CombatPathBuilderStandard"
extern const char DAT_142d090b8[];
extern uint32_t DAT_145a59518;
extern uint32_t DAT_145a59514;
extern uint32_t DAT_145a59520;
extern uint32_t DAT_145a5951c;

// Path object flags at +0x144.  src: reasoned layout (bit tests)
struct CombatPath1410e6e60 {
    uint8_t unk000[0x144];
    union {
        uint32_t flags;
        uint8_t lowFlags;
    };

    inline bool IsBuilt() const { return ((flags >> 1) & 1) != 0; }
    inline bool IsOpen() const { return (lowFlags & 1) != 0; }
};

__forceinline uint32_t GetStandardBuilderTypeId1410e6e60()
{
    if (!(DAT_145a59518 & 1)) {
        DAT_145a59518 |= 1;
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, DAT_142d090b8, 0, 0);
        DAT_145a59514 = hash;
    }
    return DAT_145a59514;
}

__forceinline uint32_t GetOpenBuilderTypeId1410e6e60()
{
    if (!(DAT_145a59520 & 1)) {
        DAT_145a59520 |= 1;
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, "CombatPathBuilderOpen", 0, 0);
        DAT_145a5951c = hash;
    }
    return DAT_145a5951c;
}

// src: reasoned name (name hash of the path builder type the path uses: standard when both flag bits are set, else open)
uint32_t CombatPath_GetPathBuilderTypeId_1410e6e60(CombatPath1410e6e60* path)
{
    bool built = path->IsBuilt();
    if (built && path->IsOpen())
        return GetStandardBuilderTypeId1410e6e60();
    if (built && !path->IsOpen())
        return GetOpenBuilderTypeId1410e6e60();
    return GetOpenBuilderTypeId1410e6e60();
}
}   // namespace f4m_1410e6e60

// @f4 0x1410e6f00
// CombatPathBuilderUtilities::GetBuilderType<CombatPathingGoalPolicyAvoidThreat>   combatpathbuilder.inl:78
namespace f4m_1410e6f10 {
extern unsigned int DAT_145a59520;
extern unsigned int DAT_145a5951c;
void BSCRC32_GenerateCRC(unsigned int* crc, const char* text, int mode, unsigned int seed);

// src: string (CRC32 of "CombatPathBuilderOpen", cached in a function-local static)
unsigned int GetTypeCRC_CombatPathBuilderOpen_1410e6f10()
{
    if (!(DAT_145a59520 & 1))
    {
        DAT_145a59520 |= 1;
        unsigned int crc;
        BSCRC32_GenerateCRC(&crc, "CombatPathBuilderOpen", 0, 0);
        DAT_145a5951c = crc;
    }
    return DAT_145a5951c;
}
}   // namespace f4m_1410e6f10

// @f4 0x1410e6fa0
// CombatNavmeshSearch::GetGoalPolicy<CombatPathingGoalPolicyAvoidThreat>   combatpathbuilder.h:325
namespace f4m_1410e6fb0 {
class CombatPathingTypeSink
{
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual bool WriteTypeID(uint32_t typeID);
};

extern uint32_t DAT_145ad8de4;
extern uint32_t DAT_145ad8de0;
void BSCRC32_GenerateCRC(uint32_t* typeID, const char* name, void* arg3, void* arg4);

// src: STRING "CombatPathingGoalPolicyAvoidThreat": hands the class's lazily registered type id to the sink
void WriteCombatPathingGoalPolicyAvoidThreatType(CombatPathingTypeSink* sink)
{
    uint32_t typeID;
    if (!(DAT_145ad8de4 & 1)) {
        DAT_145ad8de4 |= 1;
        typeID = 0;
        BSCRC32_GenerateCRC(&typeID, "CombatPathingGoalPolicyAvoidThreat", nullptr, nullptr);
        DAT_145ad8de0 = typeID;
    }
    sink->WriteTypeID(DAT_145ad8de0);
}
}   // namespace f4m_1410e6fb0

// @f4 0x1410e7160
// CombatBehaviorStack::GetObjectSize<CombatBehaviorContextAvoidThreat>   combatbehaviorstack.h:97
namespace f4m_1410e7170 {
struct Data
{
    uint8_t unknown000[0x18];
    uint32_t unknown018;
};

Data* BSTSingletonImplicit_QInstance();

uint32_t CombatBehaviorStack_GetObjectSize()
{
    return ((BSTSingletonImplicit_QInstance()->unknown018 + 3) & 0xfffffffc) + 8;
}
}   // namespace f4m_1410e7170

// @f4 0x1410e7180
// CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorContextAvoidThreat>   combatbehaviorstack.h:50
namespace f4m_1410e7190 {
struct UnknownStruct {
    uint8_t pad0[0x18];
    uint32_t field18;
};

UnknownStruct* BSTSingletonImplicit_QInstance();

int CombatBehaviorStackUtilities_GetObjectSize()
{
    UnknownStruct* ptr = BSTSingletonImplicit_QInstance();
    int value = ptr->field18;
    value += 3;
    value &= 0xfffffffc;
    value += 8;
    return value;
}
}   // namespace f4m_1410e7190

// @f4 0x1410e7220
// AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone> >::A   combatobject.h:106
namespace f4m_1410e7230 {
extern char DAT_142d68378;
extern char DAT_142d683b8;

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
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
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
    object->vtable = &DAT_142d68378;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_2()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash(manager);
    }
    object->vtable = &DAT_142d683b8;
    return object;
}
}   // namespace f4m_1410e7230

// @f4 0x1410e72e0
// AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone> >::AutoRegi   combatobject.h:106
namespace f4m_1410e72f0 {
extern char DAT_142d682f8;
extern char DAT_142d68338;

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
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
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
    object->vtable = &DAT_142d682f8;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_2()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash(manager);
    }
    object->vtable = &DAT_142d68338;
    return object;
}
}   // namespace f4m_1410e72f0

// @f4 0x1410e73a0
// AutoRegisterCombatObject<CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone> >::AutoRegisterCombatOb   combatobject.h:106
namespace f4m_1410e73b0 {
extern char DAT_142d68278;
extern char DAT_142d682b8;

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
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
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
    object->vtable = &DAT_142d68278;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_2()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash(manager);
    }
    object->vtable = &DAT_142d682b8;
    return object;
}
}   // namespace f4m_1410e73b0

// @f4 0x1410e7460
// AutoRegisterCombatObject<CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone> >::AutoRegisterCombatObject<Co   combatobject.h:106
namespace f4m_1410e7470 {
extern char DAT_142d681f8;
extern char DAT_142d68238;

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
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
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
    object->vtable = &DAT_142d681f8;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_2()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash(manager);
    }
    object->vtable = &DAT_142d68238;
    return object;
}
}   // namespace f4m_1410e7470

// @f4 0x1410e7520
// AutoRegisterCombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard,CombatPathDestinationNone>::AutoRegisterCombatPathingRequestGeneric<CombatPathingGoalPolicy   combatpathingrequestgeneric.h:98
namespace f4m_1410e7530 {
extern int CombatPathingRequestGeneric_GetClassType();
extern void AutoRegisterSmartPtrDerivedPathingType_ctor(void* subobject, int value);
extern void AutoRegisterPathBuilderFactory_ctor(void* subobject, int value);
extern void AutoRegisterCombatPathingRequestGenericPath_ctor(void* subobject);

extern char DAT_142d68458;
extern char DAT_142d68478;
extern char DAT_142d68490;
extern char DAT_142d684b0;
extern char DAT_142d684d0;
extern char DAT_142d684f0;

struct MultiBaseObject {
    void* vtable0;
    void* vtable1;
    void* vtable2;
    void* vtable3;
    void* vtable4;
    void* vtable5;
};

// Constructor of an object with several base sub-objects, each with its own vtable.
MultiBaseObject* AutoRegisterCombatPathingRequestGeneric_ctor(MultiBaseObject* object)
{
    AutoRegisterSmartPtrDerivedPathingType_ctor(&object->vtable0, CombatPathingRequestGeneric_GetClassType());
    AutoRegisterPathBuilderFactory_ctor(&object->vtable1, CombatPathingRequestGeneric_GetClassType());
    AutoRegisterCombatPathingRequestGenericPath_ctor(&object->vtable2);
    object->vtable0 = &DAT_142d68458;
    object->vtable1 = &DAT_142d68478;
    object->vtable2 = &DAT_142d68490;
    object->vtable3 = &DAT_142d684b0;
    object->vtable4 = &DAT_142d684d0;
    object->vtable5 = &DAT_142d684f0;
    return object;
}
}   // namespace f4m_1410e7530

// @f4 0x1410e75b0
// AutoRegisterCombatPathingRequestGenericPath<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard,CombatPathDestinationNone>::AutoRegisterCombatPathingRequestGenericPath<CombatPathingGo
namespace f4m_1410e75c0 {
struct Part {
    void* vtable;
};

struct Request {
    Part part_00;
    Part part_08;
    Part part_10;
    Part part_18;
};

extern char DAT_142d683d8;
extern char DAT_142d683f8;
extern char DAT_142d68418;
extern char DAT_142d68438;

void AutoRegisterCombatObject_ctor_4(Part* part);
void AutoRegisterCombatObject_ctor_3(Part* part);
void AutoRegisterCombatObject_ctor_2(Part* part);
void AutoRegisterCombatObject_ctor(Part* part);

// Constructs the four sub-objects, then installs their vtables.
Request* AutoRegisterCombatPathingRequestGenericPath_ctor(Request* object)
{
    AutoRegisterCombatObject_ctor_4(&object->part_00);
    AutoRegisterCombatObject_ctor_3(&object->part_08);
    AutoRegisterCombatObject_ctor_2(&object->part_10);
    AutoRegisterCombatObject_ctor(&object->part_18);
    object->part_00.vtable = &DAT_142d683d8;
    object->part_08.vtable = &DAT_142d683f8;
    object->part_10.vtable = &DAT_142d68418;
    object->part_18.vtable = &DAT_142d68438;
    return object;
}
}   // namespace f4m_1410e75c0

// @f4 0x1410e7630
// AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>,BSTCreate   bstcreatefactory.h:124
namespace f4m_1410e7640 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationNone;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyAvoidThreat;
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
    bool BSTScatterTableBase_SetAtImpl(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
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
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_2()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_1410e7640

// @f4 0x1410e7680
// AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>,BSTCreateFactory   bstcreatefactory.h:124
namespace f4m_1410e7690 {
// RTTI vtables installed by this constructor (src: RTTI symbols in the executable):
// ??_7?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@...@@6B@ at 0x142d682f8
// ??_7?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@...@@6B@ at 0x142d68318
extern "C" char DAT_142d682f8[];
extern "C" char DAT_142d68318[];

extern "C" void* BSTSingletonImplicit_QInstance_2(void* self);
extern "C" void BSTScatterTableBase_SetAtImpl(void* creator, void* arg, void** storage);

// Constructor of the AutoRegisterCreator for the AvoidThreat shared combat path.  src: RTTI.
// The inlined AutoRegisterFactory base constructor stamps the factory vtable, builds the
// creator in a local slot and registers it; the derived constructor then stamps its own vtable.
void* RegisterAvoidThreatSharedPathCreator(void* self, void* arg)
{
    *(void**)self = &DAT_142d682f8;
    void* local = self;
    void* creator = BSTSingletonImplicit_QInstance_2(self);
    BSTScatterTableBase_SetAtImpl((void*)((uintptr_t)creator + 8), arg, &local);
    *(void**)self = &DAT_142d68318;
    return self;
}
}   // namespace f4m_1410e7690

// @f4 0x1410e76d0
// AutoRegisterCreator<CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>,BSTCreateFactoryManager<unsi   bstcreatefactory.h:124
namespace f4m_1410e76e0 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationNone;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyAvoidThreat;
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
    bool BSTScatterTableBase_SetAtImpl(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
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
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_2()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_1410e76e0

// @f4 0x1410e7720
// AutoRegisterCreator<CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>,BSTCreateFactoryManager<unsigned in   bstcreatefactory.h:124
namespace f4m_1410e7730 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationNone;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyAvoidThreat;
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
    bool BSTScatterTableBase_SetAtImpl(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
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
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_2()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_1410e7730

// @f4 0x1410e7770
// AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::AutoRegisterCreator<C   bstcreatefactory.h:124
namespace f4m_1410e7780 {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class CombatPathingGoalPolicyAvoidThreat;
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
    bool BSTScatterTableBase_SetAtImpl_2(uint32_t& key, IBSTCreator<BSPathingRequest>*& creator);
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
class AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard >, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard >, BSPathingRequest > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<BSPathingRequest>* creator = this;
        BSTSingletonImplicit_QInstance_3()->creators.BSTScatterTableBase_SetAtImpl_2(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard >, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard >, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >(key)
{
}
}   // namespace f4m_1410e7780

// @f4 0x1410e77c0
// AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinat   bstfactory.h:205
namespace f4m_1410e77d0 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationNone;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyAvoidThreat;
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
    bool BSTScatterTableBase_SetAtImpl(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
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
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_2()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
}
}   // namespace f4m_1410e77d0

// @f4 0x1410e7810
// AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone   bstfactory.h:205
namespace f4m_1410e7820 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationNone;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyAvoidThreat;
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
    bool BSTScatterTableBase_SetAtImpl(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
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
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_2()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
}
}   // namespace f4m_1410e7820

// @f4 0x1410e7860
// AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>,CombatObje   bstfactory.h:205
namespace f4m_1410e7870 {
// vftable (src: RTTI): the AutoRegisterFactory.
extern const void* const DAT_142d68278[];

struct Key1410e7870 {
    const void* data;
};

struct FactoryManager1410e7870 {
    void* vftable;       // 00
    char factories[1];   // 08 (map key -> creator)
};
// The factory manager singleton.
FactoryManager1410e7870* BSTSingletonImplicit_QInstance_2();
// Register a creator under a key.
void BSTScatterTableBase_SetAtImpl(void* factories, const Key1410e7870& key, void* const& creator);

// Stand-in for the AutoRegisterFactory.
struct AutoRegisterFactory1410e7870 {
    const void* const* vftable;

    AutoRegisterFactory1410e7870* AutoRegisterFactory_ctor(const Key1410e7870& key);
};

// src: RTTI - AutoRegisterFactory constructor: register this factory under `key`.
AutoRegisterFactory1410e7870* AutoRegisterFactory1410e7870::AutoRegisterFactory_ctor(const Key1410e7870& key)
{
    vftable = DAT_142d68278;
    void* self = this;
    BSTScatterTableBase_SetAtImpl(BSTSingletonImplicit_QInstance_2()->factories, key, self);
    return this;
}
}   // namespace f4m_1410e7870

// @f4 0x1410e78b0
// AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>,CombatObjectBase>   bstfactory.h:205
namespace f4m_1410e78c0 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationNone;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyAvoidThreat;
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
    bool BSTScatterTableBase_SetAtImpl(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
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
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_2()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
}
}   // namespace f4m_1410e78c0

// @f4 0x1410e7900
// AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,BSPathingRequest>,BSTSmartPointerPathingFactoryManager<BSPathing   bstfactory.h:205
namespace f4m_1410e7910 {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class CombatPathingGoalPolicyAvoidThreat;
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
    bool BSTScatterTableBase_SetAtImpl_2(uint32_t& key, IBSTCreator<BSPathingRequest>*& creator);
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
AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard >, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingRequest>* creator = this;
    BSTSingletonImplicit_QInstance_3()->creators.BSTScatterTableBase_SetAtImpl_2(key, creator);
}
}   // namespace f4m_1410e7910

// @f4 0x1410e7950
// AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathingRequestBuilder>::AutoRegisterPathBuilderFactory<CombatPath   bspathfind.h:553
namespace f4m_1410e7960 {
class CombatPathingGoalPolicyAvoidThreat;
class CombatPathingSearchPolicyStandard;
template <class T0, class T1>
class CombatPathingRequestGeneric;
class CombatPathingRequestBuilder;

char* BSTSingletonImplicit_QInstance_4();
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);
bool BSTScatterTableKernel_SetAt_2(char* registry, void* entries, unsigned int hash, unsigned int* key, void** factory, bool* inserted);
void BSTScatterTableBase_Rehash_2(char* registry);

// src: RTTI (AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathingRequestBuilder>)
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
    BSCRC32_GenerateCRC_2(&hashOut, key, 0);
    const unsigned int hash = hashOut;
    bool inserted;
    while (!BSTScatterTableKernel_SetAt_2(registry, *(void**)(registry + 0x618), hash, &typeId, &factory, &inserted))
    {
        BSTScatterTableBase_Rehash_2(registry);
    }
}

template AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathingRequestBuilder>::AutoRegisterPathBuilderFactory(unsigned int);
}   // namespace f4m_1410e7960

// @f4 0x1410e7a10
// AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,BSPathingRequest,64>::AutoRegisterSmartPtrDerivedPathingType<Co   bstpathingfactory.h:127
namespace f4m_1410e7a20 {
extern const uint8_t DAT_142d68160;
extern const uint8_t DAT_142d681a0;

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
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
bool BSTScatterTableKernel_SetAt_3(FactoryManager* manager, void* registry, uint32_t hash, uint32_t* key,
                   Factory** owner, bool* inserted);
void BSTScatterTableBase_Rehash_3(FactoryManager* manager);

// Registers the factory with the factory manager, retrying until the registration is accepted.
Factory* AutoRegisterSmartPtrDerivedPathingType_ctor(Factory* factory, uint32_t id)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = id;
    factory->vtable = &DAT_142d68160;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_3()->manager;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_3(manager, manager->registry, bucket, &id, &owner, &inserted)) {
        BSTScatterTableBase_Rehash_3(manager);
    }
    factory->vtable = &DAT_142d681a0;
    return factory;
}
}   // namespace f4m_1410e7a20

// @f4 0x1410e7b50
// CombatBehaviorContext<CombatBehaviorContextAvoidThreat>::CombatBehaviorContext<CombatBehaviorContextAvoidThreat>
namespace f4m_1410e7b60 {
void CombatStaticBlackboard_ctor(void* apThis);

void* CombatBehaviorContext_ctor(void* apThis)
{
	CombatStaticBlackboard_ctor(apThis);
	return apThis;
}
}   // namespace f4m_1410e7b60

// @f4 0x1410e7b70
// CombatBehaviorEventSink<CombatBehaviorWaitForEvent<CombatNewThreatEvent>,CombatNewThreatEvent const >::CombatBehaviorEventSink<CombatBehaviorWaitForEvent<CombatNewThreatEvent>,CombatNewThreatEvent con   combatbehaviorflowcontrol.inl:336
namespace f4m_1410e7b80 {
struct Target;

struct Manager {
    char field_000[0x68];
    Target* target;
};

struct Context {
    char field_000[0x158];
    Manager* manager;
};

struct Request {
    void* field_00;
    void* field_08;
    void* callback;
};

extern __declspec(thread) Context* CombatBehaviorController_pCurrentThread;
extern int CombatEventT_uiEventID;

void CombatPtr_ctor(Request* request, Context* context, char* item);
void CombatBehaviorEventSink_EvalBehaviorFunction();
void CombatEventSource_Register(Target* target, int id, Request* request);

// Builds a request for an item and its context and hands it to the context's target.
char* CombatBehaviorEventSink_ctor(char* object)
{
    Context* context = CombatBehaviorController_pCurrentThread;
    Request request;
    CombatPtr_ctor(&request, context, object ? object - 1 : 0);
    request.callback = CombatBehaviorEventSink_EvalBehaviorFunction;
    CombatEventSource_Register(context->manager->target, CombatEventT_uiEventID, &request);
    return object;
}
}   // namespace f4m_1410e7b80

// @f4 0x1410e7c60
// CombatBehaviorStaticBlackboard<CombatBehaviorContextAvoidThreat,CombatBehaviorContextBase>::CombatBehaviorStaticBlackboard<CombatBehaviorContextAvoidThreat,CombatBehaviorContextBase>
namespace f4m_1410e7c70 {
struct ComponentBlock
{
    void CombatStaticBlackboard_ctor();
    ComponentBlock* CombatBehaviorStaticBlackboard_ctor();
};

// Runs the block's initialiser and returns the block.
ComponentBlock* ComponentBlock::CombatBehaviorStaticBlackboard_ctor()
{
    CombatStaticBlackboard_ctor();
    return this;
}
}   // namespace f4m_1410e7c70

// @f4 0x1410e7c80
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAvoidThreat,bool (__cdecl CombatBehaviorContextAvoidThreat::*)(void)const> > >::CombatBehaviorT   combatbehaviortreenode.h:224
namespace f4m_1410e7c90 {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x20];
	unsigned __int64 u28;
	unsigned char u30;
};

struct Arg1
{
	unsigned __int64 u0;
};

extern void* DAT_142d68fb8[];
void CombatBehaviorTreeNode_ctor();

Object* CombatBehaviorTreeConditionalNode_ctor(Object* apThis, Arg1* apArg1, unsigned char auiArg2)
{
	CombatBehaviorTreeNode_ctor();
	apThis->pVtable = DAT_142d68fb8;
	apThis->u28 = apArg1->u0;
	apThis->u30 = (unsigned char)((unsigned char)auiArg2);
	return apThis;
}
}   // namespace f4m_1410e7c90

// @f4 0x1410e7cd0
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextAvoidThreat>::CombatBehaviorTreeCreateContextNode<CombatBehaviorContextAvoidThreat>
namespace f4m_1410e7ce0 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void CombatBehaviorTreeNode_ctor(ConstructedObject* object);

extern const char DAT_142d68a78;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* CombatBehaviorTreeCreateContextNode_ctor(ConstructedObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &DAT_142d68a78;
    return object;
}
}   // namespace f4m_1410e7ce0

// @f4 0x1410e7d00
// CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAvoidThreat,bool (__cdecl CombatBehaviorContextAvoidThreat::   combatbehaviortreenode.h:194
namespace f4m_1410e7d10 {
extern void* DAT_142d68b98[];
void CombatBehaviorTreeNode_ctor(void* apThis);

void** CombatBehaviorTreeNodeEvaluateFunction_ctor(void** apThis, void* const* apFunc)
{
	CombatBehaviorTreeNode_ctor(apThis);
	*apThis = DAT_142d68b98;
	apThis[5] = *apFunc;
	return apThis;
}
}   // namespace f4m_1410e7d10

// @f4 0x1410e7d40
// CombatBehaviorTreeNodeObject1<CombatBehaviorResetResource,BSFixedString>::CombatBehaviorTreeNodeObject1<CombatBehaviorResetResource,BSFixedString>   combatbehaviortreenode.h:110
namespace f4m_1410e7d50 {
struct FUN_1410e7d50_Object {
    void** vtable;
    uint8_t base[0x20];
    void* name;
};

void CombatBehaviorTreeNode_ctor(FUN_1410e7d50_Object* object);
void BSFixedString_ctor_2(void* destination, void* source);

extern void* DAT_142d68f58[];

// Constructor: runs the base constructor, installs the vtable and copies the fixed string argument.
FUN_1410e7d50_Object* CombatBehaviorTreeNodeObject1_ctor(FUN_1410e7d50_Object* object, void* name)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = DAT_142d68f58;
    BSFixedString_ctor_2(&object->name, name);
    return object;
}
}   // namespace f4m_1410e7d50

// @f4 0x1410e7d80
// CombatBehaviorTreeNodeObject<CombatBehaviorImmediateFallbackSelector<NextChildSelector> >::CombatBehaviorTreeNodeObject<CombatBehaviorImmediateFallbackSelector<NextChildSelector> >
namespace f4m_1410e7d90 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d68b38[];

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
    vftable = DAT_142d68b38;
    return this;
}
}   // namespace f4m_1410e7d90

// @f4 0x1410e7db0
// CombatBehaviorTreeNodeObject<CombatBehaviorWaitForEvent<CombatNewThreatEvent> >::CombatBehaviorTreeNodeObject<CombatBehaviorWaitForEvent<CombatNewThreatEvent> >
namespace f4m_1410e7dc0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d68a18[];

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
    vftable = DAT_142d68a18;
    return this;
}
}   // namespace f4m_1410e7dc0

// @f4 0x1410e7de0
// CombatBehaviorTreeNodeObject<CombatBehaviorAvoidThreat>::CombatBehaviorTreeNodeObject<CombatBehaviorAvoidThreat>
namespace f4m_1410e7df0 {
// vftable of CombatBehaviorTreeNodeObject<CombatBehaviorAvoidThreat>.  src: RTTI
extern const void* const DAT_142d68e98[];

struct BehaviorNode1410e7df0 {
    const void* const* vftable;

    BehaviorNode1410e7df0* CombatBehaviorTreeNodeObject_ctor_3();
};
// CombatBehaviorTreeNode base constructor.
void CombatBehaviorTreeNode_ctor(BehaviorNode1410e7df0* node);

// src: RTTI - CombatBehaviorTreeNodeObject<CombatBehaviorAvoidThreat> constructor.
BehaviorNode1410e7df0* BehaviorNode1410e7df0::CombatBehaviorTreeNodeObject_ctor_3()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = DAT_142d68e98;
    return this;
}
}   // namespace f4m_1410e7df0

// @f4 0x1410e7e10
// CombatBehaviorTreeNodeObject<CombatBehaviorAvoidThreatCover>::CombatBehaviorTreeNodeObject<CombatBehaviorAvoidThreatCover>
namespace f4m_1410e7e20 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d68dd8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObject_ctor_4();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObject_ctor_4()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = DAT_142d68dd8;
    return this;
}
}   // namespace f4m_1410e7e20

// @f4 0x1410e7e40
// CombatBehaviorTreeNodeObject<CombatBehaviorDodgeThreat>::CombatBehaviorTreeNodeObject<CombatBehaviorDodgeThreat>
namespace f4m_1410e7e50 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d68d18[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObject_ctor_5();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObject_ctor_5()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = DAT_142d68d18;
    return this;
}
}   // namespace f4m_1410e7e50

// @f4 0x1410e7e70
// CombatBehaviorTreeNodeObject<CombatBehaviorEvadeThreat>::CombatBehaviorTreeNodeObject<CombatBehaviorEvadeThreat>
namespace f4m_1410e7e80 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d68c58[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObject_ctor_6();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObject_ctor_6()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = DAT_142d68c58;
    return this;
}
}   // namespace f4m_1410e7e80

// @f4 0x1410e7ea0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorImmediateFallbackSelector<NextChildSelector> >::CombatBehaviorTreeNodeObjectBase<CombatBehaviorImmediateFallbackSelector<NextChildSelector> >
namespace f4m_1410e7eb0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d68ad8[];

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
    vftable = DAT_142d68ad8;
    return this;
}
}   // namespace f4m_1410e7eb0

// @f4 0x1410e7ed0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForEvent<CombatNewThreatEvent> >::CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForEvent<CombatNewThreatEvent> >
namespace f4m_1410e7ee0 {
struct CombatNodeDispatch;
struct CombatWaitForNewThreatNode;

extern const CombatNodeDispatch DAT_142d689b8;
extern void CombatBehaviorTreeNode_ctor(CombatWaitForNewThreatNode* node);

struct CombatWaitForNewThreatNode {
    const CombatNodeDispatch* dispatch;

    CombatWaitForNewThreatNode* CombatBehaviorTreeNodeObjectBase_ctor_2();
};

CombatWaitForNewThreatNode* CombatWaitForNewThreatNode::CombatBehaviorTreeNodeObjectBase_ctor_2() {
    CombatBehaviorTreeNode_ctor(this);
    dispatch = &DAT_142d689b8;
    return this;
}
}   // namespace f4m_1410e7ee0

// @f4 0x1410e7f00
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAvoidThreat>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorAvoidThreat>
namespace f4m_1410e7f10 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d68e38[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_ctor_3();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_ctor_3()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = DAT_142d68e38;
    return this;
}
}   // namespace f4m_1410e7f10

// @f4 0x1410e7f30
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAvoidThreatCover>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorAvoidThreatCover>
namespace f4m_1410e7f40 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d68d78[];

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
    vftable = DAT_142d68d78;
    return this;
}
}   // namespace f4m_1410e7f40

// @f4 0x1410e7f60
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorDodgeThreat>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorDodgeThreat>
namespace f4m_1410e7f70 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d68cb8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_ctor_5();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_ctor_5()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = DAT_142d68cb8;
    return this;
}
}   // namespace f4m_1410e7f70

// @f4 0x1410e7f90
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorEvadeThreat>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorEvadeThreat>
namespace f4m_1410e7fa0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d68bf8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_ctor_6();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_ctor_6()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = DAT_142d68bf8;
    return this;
}
}   // namespace f4m_1410e7fa0

// @f4 0x1410e7fc0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorResetResource>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorResetResource>
namespace f4m_1410e7fd0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d68ef8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_ctor_7();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_ctor_7()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = DAT_142d68ef8;
    return this;
}
}   // namespace f4m_1410e7fd0

// @f4 0x1410e7ff0
// CombatBehaviorTreeValueNodeT<unsigned int,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAvoidThreat,bool (__cdecl CombatBehaviorContextAvoidThreat::*)(void)const> > >::CombatB   combatbehaviortreenode.h:281
namespace f4m_1410e8000 {
// CombatBehaviorTreeValueNodeT<I, CombatBehaviorExpression<...>>: a behavior tree node that evaluates a bound
// member-function expression.  src: RTTI
struct CombatBehaviorExpressionMemberFunc8 {
    void* function;
};
struct CombatBehaviorTreeValueNodeT_1410e8000 {
    const void* const* vtable;
    uint8_t node[0x20];
    void* value;
    CombatBehaviorExpressionMemberFunc8 expression;
};

// vtable of this CombatBehaviorTreeValueNodeT instantiation (src: RTTI)
extern const void* const DAT_142d69018[];
// CombatBehaviorTreeNode base constructor
void CombatBehaviorTreeNode_ctor(void* node);

// src: RTTI: constructor of
// ??_7?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextAvoidThreat@@P81@EBA_NXZ@@@@@@6B@
CombatBehaviorTreeValueNodeT_1410e8000* ConstructCombatBehaviorTreeValueNodeT_1410e8000(CombatBehaviorTreeValueNodeT_1410e8000* object, const CombatBehaviorExpressionMemberFunc8& expression, void* value)
{
    CombatBehaviorTreeNode_ctor(object);
    object->value = value;
    object->vtable = DAT_142d69018;
    object->expression = expression;
    return object;
}
}   // namespace f4m_1410e8000

// @f4 0x1410e8050
// CombatBehaviorWaitForEvent<CombatNewThreatEvent>::CombatBehaviorWaitForEvent<CombatNewThreatEvent>   combatbehaviorflowcontrol.h:377
namespace f4m_1410e8060 {
// src: reasoned name. The part built at +1.
struct BytePart3 {
    char unk[3];
};

void CombatBehaviorEventSink_ctor(BytePart3* part);  // builds the part

// src: reasoned name. A 32-bit value passed as a struct.
struct WordValue {
    uint32_t value;  // 00
};

// src: reasoned name. A byte, a three-byte part and a 32-bit value.
struct PartAndValue {
    char unk00;        // 00
    BytePart3 part;    // 01
    WordValue value;   // 04
};

// src: reasoned name. Builds the part, then stores the value.
PartAndValue* CombatBehaviorWaitForEvent_ctor(PartAndValue* object, WordValue value)
{
    CombatBehaviorEventSink_ctor(&object->part);
    object->value = value;
    return object;
}
}   // namespace f4m_1410e8060

// @f4 0x1410e8080
// CombatBehaviorWaitForEventBase<CombatBehaviorWaitForEvent<CombatNewThreatEvent>,CombatNewThreatEvent>::CombatBehaviorWaitForEventBase<CombatBehaviorWaitForEvent<CombatNewThreatEvent>,CombatNewThreatEv   combatbehaviorflowcontrol.h:356
namespace f4m_1410e8090 {
// src: reasoned name. The part built at +1.
struct BytePart3 {
    char unk[3];
};

void CombatBehaviorEventSink_ctor(BytePart3* part);  // builds the part

// src: reasoned name. A 32-bit value passed as a struct.
struct WordValue {
    uint32_t value;  // 00
};

// src: reasoned name. A byte, a three-byte part and a 32-bit value.
struct PartAndValue {
    char unk00;        // 00
    BytePart3 part;    // 01
    WordValue value;   // 04
};

// src: reasoned name. Builds the part, then stores the value.
PartAndValue* CombatBehaviorWaitForEventBase_ctor(PartAndValue* object, WordValue value)
{
    CombatBehaviorEventSink_ctor(&object->part);
    object->value = value;
    return object;
}
}   // namespace f4m_1410e8090

// @f4 0x1410e80b0
// CombatDelegate<void __cdecl(CombatNewThreatEvent const &)>::CombatDelegate<void __cdecl(CombatNewThreatEvent const &)>   combatdelegate.h:87
namespace f4m_1410e80c0 {
void CombatPtr_ctor(void*, void*, void*, uint64_t);

struct Self {
    void* unk00;
    void* unk08;
    uint64_t field10;
};

Self* CombatDelegate_ctor(Self* self, void* a2, void* a3, uint64_t a4)
{
    CombatPtr_ctor(self, a2, a3, a4);
    self->field10 = a4;
    return self;
}
}   // namespace f4m_1410e80c0

// @f4 0x1410e80e0
// CombatNavmeshSearchT<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::CombatNavmeshSearchT<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearc   combatpathbuilder.inl:203
namespace f4m_1410e80f0 {
struct SearchPolicy_1410e80f0 {
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint8_t unk14;
    uint32_t unk18;
    uint8_t unk1c;
};

struct Search_1410e80f0 {
    uint8_t unk00[0x170];
    void* unk170;
    uint8_t unk178[0x50];
    uint32_t unk1c8;
    void* unk1d0;
    uint8_t unk1d8[0x08];
    void* unk1e0;
    void* unk1e8;
    uint32_t unk1f0;
    uint8_t unk1f4;
    uint32_t unk1f8;
    uint8_t unk1fc;
};

void CombatNavmeshSearch_ctor(Search_1410e80f0* search);
void CombatPathingSearchPolicyStandard_Setup(SearchPolicy_1410e80f0* policy, Search_1410e80f0* search);
float CombatTunnelPathController_CalculateTunnelCost(void* object);

extern void* DAT_142d69118;

Search_1410e80f0* CombatNavmeshSearchT_ctor(Search_1410e80f0* search)
{
    CombatNavmeshSearch_ctor(search);

    search->unk1d0 = 0;

    SearchPolicy_1410e80f0* policy = (SearchPolicy_1410e80f0*)&search->unk1e0;
    policy->unk00 = 0;
    policy->unk08 = 0;
    policy->unk14 = 0;
    policy->unk18 = 0;
    policy->unk1c = 0;
    policy->unk10 = 0x10000;

    void* unk170 = search->unk170;
    *(void**)search = &DAT_142d69118;

    if (!((bool(*)(void*, void*))((*(void***)unk170)[0x40 / 8]))(unk170, search))
        search->unk1c8 = 2;

    search->unk1d0 = search;
    CombatPathingSearchPolicyStandard_Setup(policy, search);

    void* inner = *(void**)policy;
    void* unk170b = *(void**)((uint8_t*)inner + 0x170);
    float result = CombatTunnelPathController_CalculateTunnelCost(unk170b);

    policy->unk1c = 0;
    *(float*)&policy->unk18 = result;

    return search;
}
}   // namespace f4m_1410e80f0

// @f4 0x1410e8200
// CombatNavmeshSearchTunnel<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>::CombatNavmeshSearchTunnel<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>   combattunnelpath.inl:96
namespace f4m_1410e8210 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d69178[];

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
    vftable = DAT_142d69178;
    return this;
}
}   // namespace f4m_1410e8210

// @f4 0x1410e8230
// CombatPathBuilderT<CombatPathBuilderOpen,CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>::CombatPathBuilderT<CombatPathBuilderOpen,CombatPathingGoalPolicyAvoidThreat,CombatPathin   combatpathbuilder.h:175
namespace f4m_1410e8240 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d69078[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatPathBuilderT_ctor();
};
// Base class constructor.
void CombatPathBuilderOpen_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatPathBuilderT_ctor()
{
    CombatPathBuilderOpen_ctor(this);
    vftable = DAT_142d69078;
    return this;
}
}   // namespace f4m_1410e8240

// @f4 0x1410e8330
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::CombatPathT<CombatSharedPath   combatpath.h:256
namespace f4m_1410e8340 {
void CombatPath_ctor(void* path, void* a, void* b) throw();
void CombatCoveredPath_ctor(void* path, void* a, void* b) throw();
void CombatSharedPathT_ctor(void* path, void* a, void* b) throw();
void CombatSharedPathT_ctor_2(void* path, void* a, void* b) throw();
void CombatPathRequestFlight_ctor(void* request) throw();
void CombatPathingGoalPolicySearch_ctor(void* data, const void* other) throw();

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

// src: RTTI (CombatPathDestinationNone)
class CombatPathDestinationNone {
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
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CombatPathT(void*, const CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>*, const CombatPathDestinationNone*, void*);
}   // namespace f4m_1410e8340

// @f4 0x1410e83b0
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::CombatPathT<CombatSharedPath   combatpath.h:252
namespace f4m_1410e83c0 {
// src: RTTI (all class names below)
class CombatCoveredPath;
class CombatPathingGoalPolicyAvoidThreat;
class CombatPathingSearchPolicyStandard;

template <class Path> class CombatSharedPathT;
void CombatSharedPathT_ctor_3(CombatSharedPathT<CombatCoveredPath>* path) throw();

template <>
class __declspec(novtable) CombatSharedPathT<CombatCoveredPath>
{
public:
    CombatSharedPathT() { CombatSharedPathT_ctor_3(this); }
    virtual ~CombatSharedPathT();

    char padding[0xc8];
};

template <class GoalPolicy, class SearchPolicy>
class CombatPathRequestGeneric
{
public:
    CombatPathRequestGeneric() : pRequest(0), pPathingData(0), pGoal(0), pSearch(0), usAttempts(0), usPriority(1), bComplete(false) {}

    void*    pRequest;      // D0
    void*    pPathingData;  // D8
    void*    pUnknownE0;    // E0
    void*    pGoal;         // E8
    void*    pSearch;       // F0
    uint16_t usAttempts;    // F8
    uint16_t usPriority;    // FA
    bool     bComplete;     // FC
};

class CombatPathDestinationNone
{
};

template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    CombatPathT();
    virtual ~CombatPathT();
};

template <class Path, class Request, class Destination>
CombatPathT<Path, Request, Destination>::CombatPathT()
{
}

template CombatPathT<CombatSharedPathT<CombatCoveredPath>,
                     CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>,
                     CombatPathDestinationNone>::CombatPathT();
}   // namespace f4m_1410e83c0

// @f4 0x1410e8400
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::CombatPathT<CombatSharedPathT<Comba   combatpath.h:256
namespace f4m_1410e8410 {
void CombatPath_ctor(void* path, void* a, void* b) throw();
void CombatCoveredPath_ctor(void* path, void* a, void* b) throw();
void CombatSharedPathT_ctor(void* path, void* a, void* b) throw();
void CombatSharedPathT_ctor_2(void* path, void* a, void* b) throw();
void CombatPathRequestFlight_ctor(void* request) throw();
void CombatPathingGoalPolicySearch_ctor(void* data, const void* other) throw();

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

// src: RTTI (CombatPathDestinationNone)
class CombatPathDestinationNone {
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
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CombatPathT(void*, const CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>*, const CombatPathDestinationNone*, void*);
}   // namespace f4m_1410e8410

// @f4 0x1410e8480
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::CombatPathT<CombatSharedPathT<Comba   combatpath.h:252
namespace f4m_1410e8490 {
// Base class constructor: CombatSharedPathT<CombatPath>::CombatSharedPathT<CombatPath>.
extern "C" void CombatSharedPathT_ctor_4(void* self);

// Vftable of CombatPathT<CombatSharedPathT<CombatPath>,
// CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,
// CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>.
extern char DAT_142d687b8[];

// Minimal stand-in for the CombatPathT layout used by this constructor.
struct CombatPathFields {
    void* vftable;              // +0x00
    char reserved0[0x98 - 0x08];
    void* field98;              // +0x98
    void* fieldA0;              // +0xa0
    char reserved1[0x08];
    void* fieldB0;              // +0xb0
    void* fieldB8;              // +0xb8
    uint32_t flags;             // +0xc0
    uint8_t flagByte;           // +0xc4
    char reserved2[0x03];
};

// src: PC_PDB_2019 0x1410e8490
CombatPathFields* CombatPathT_ctor_5(CombatPathFields* self)
{
    CombatSharedPathT_ctor_4(self);
    self->field98 = 0;
    self->fieldA0 = 0;
    self->fieldB0 = 0;
    self->fieldB8 = 0;
    self->flagByte = 0;
    uint32_t* fp = &self->flags;
    *fp = 0x10000;
    self->vftable = &DAT_142d687b8;
    return self;
}
}   // namespace f4m_1410e8490

// @f4 0x1410e84d0
// CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::CombatPathT<CombatCoveredPath,CombatPathRequest   combatpath.h:256
namespace f4m_1410e84e0 {
void CombatPath_ctor(void* path, void* a, void* b) throw();
void CombatCoveredPath_ctor(void* path, void* a, void* b) throw();
void CombatSharedPathT_ctor(void* path, void* a, void* b) throw();
void CombatSharedPathT_ctor_2(void* path, void* a, void* b) throw();
void CombatPathRequestFlight_ctor(void* request) throw();
void CombatPathingGoalPolicySearch_ctor(void* data, const void* other) throw();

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

// src: RTTI (CombatPathDestinationNone)
class CombatPathDestinationNone {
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
template CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CombatPathT(void*, const CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>*, const CombatPathDestinationNone*, void*);
}   // namespace f4m_1410e84e0

// @f4 0x1410e8550
// CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::CombatPathT<CombatCoveredPath,CombatPathRequest   combatpath.h:252
namespace f4m_1410e8560 {
// src: PDB 1.10.155

// Supporting types named by the target's vtable symbol.  src: PDB 1.10.155
class CombatPathingGoalPolicyAvoidThreat {};
class CombatPathingSearchPolicyStandard {};

class CombatPathDestinationNone {};

// The request base holds the path request state.  Its inline constructor is
// folded into the derived constructor before the derived vptr is installed.
template <class GoalPolicy, class SearchPolicy>
class CombatPathRequestGeneric {
public:
    CombatPathRequestGeneric()
        : f00(0), f08(0), f18(0), f20(0), f28(0x10000), f2c(0)
    {
    }

    uint64_t f00;
    uint64_t f08;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint32_t f28;
    uint8_t  f2c;
};

// The base path type is polymorphic: its vptr sits at offset 0 and the derived
// class overwrites it once construction is complete.
class CombatCoveredPath {
public:
    CombatCoveredPath();
    virtual ~CombatCoveredPath();

    uint64_t pathNode;
    uint64_t pathData;
    uint64_t pathStart;
    uint64_t pathEnd;
    uint64_t pathCurrent;
    uint64_t pathTarget;
    uint64_t pathFlags;
    uint64_t pathCost;
    uint64_t pathParent;
    uint64_t pathScratch;
    uint64_t pathTemp1;
    uint64_t pathTemp2;
    uint64_t pathTemp3;
    uint64_t pathTemp4;
};

template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request {
public:
    CombatPathT() {}
};

template CombatPathT<
    CombatCoveredPath,
    CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>,
    CombatPathDestinationNone
>::CombatPathT();
}   // namespace f4m_1410e8560

// @f4 0x1410e85a0
// CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::CombatPathT<CombatPath,CombatPathRequestGeneric<Combat   combatpath.h:256
namespace f4m_1410e85b0 {
void CombatPath_ctor(void* path, void* a, void* b) throw();
void CombatCoveredPath_ctor(void* path, void* a, void* b) throw();
void CombatSharedPathT_ctor(void* path, void* a, void* b) throw();
void CombatSharedPathT_ctor_2(void* path, void* a, void* b) throw();
void CombatPathRequestFlight_ctor(void* request) throw();
void CombatPathingGoalPolicySearch_ctor(void* data, const void* other) throw();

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

// src: RTTI (CombatPathDestinationNone)
class CombatPathDestinationNone {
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
template CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CombatPathT(void*, const CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>*, const CombatPathDestinationNone*, void*);
}   // namespace f4m_1410e85b0

// @f4 0x1410e8680
// CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>::CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>   combatpathingrequestgeneric.h:59
namespace f4m_1410e8690 {
struct Object;
struct Arg1;
struct Arg2;

struct Object
{
	void** pVtable;
	char pad08[0x160];
	unsigned __int64 u168;
	unsigned __int64 u170;
	unsigned __int64 u178;
	unsigned __int64 u180;
	unsigned __int64 u188;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

struct Arg2
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
};

extern void* DAT_142d68518[];
void CombatPathingRequest_ctor();

Object* CombatPathingRequestGeneric_ctor(Object* apThis, Arg1* apArg1, Arg2* apArg2)
{
	CombatPathingRequest_ctor();
	apThis->pVtable = DAT_142d68518;
	apThis->u168 = apArg1->u0;
	apThis->u170 = apArg1->u8;
	apThis->u178 = apArg2->u0;
	apThis->u180 = apArg2->u8;
	apThis->u188 = apArg2->u10;
	return apThis;
}
}   // namespace f4m_1410e8690

// @f4 0x1410e86f0
// CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>::CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>   combatpathingrequestgeneric.h:58
namespace f4m_1410e8700 {
struct Object
{
	void** pVtable;
	char pad08[0x160];
	volatile unsigned __int64 u168;
	char pad170[0x8];
	volatile unsigned __int64 u178;
	volatile unsigned __int64 u180;
	volatile unsigned int u188;
	volatile unsigned char u18c;
};
extern void* DAT_142d68518[];
void CombatPathingRequest_ctor(Object* apThis);

Object* CombatPathingRequestGeneric_ctor_2(Object* apThis)
{
	CombatPathingRequest_ctor(apThis);
	apThis->pVtable = DAT_142d68518;
	apThis->u168 = 0;
	apThis->u178 = 0;
	apThis->u180 = 0;
	apThis->u18c = 0;
	apThis->u188 = 0x10000;
	return apThis;
}
}   // namespace f4m_1410e8700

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

// @f4 0x1410e87c0
// CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextAvoidThreat,CombatBehaviorContextBase> >::CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase
namespace f4m_1410e87d0 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* CombatStaticBlackboardMemberArray_ctor(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace f4m_1410e87d0

// @f4 0x1410e8840
// CombatBehaviorContextAvoidThreat::CombatBehaviorContextAvoidThreat
namespace f4m_1410e8850 {
struct Object
{
	unsigned __int64 u0;
};
void CombatStaticBlackboard_ctor(Object* apThis);

Object* CombatBehaviorContextAvoidThreat_ctor(Object* apThis)
{
	CombatStaticBlackboard_ctor(apThis);
	apThis->u0 = 0;
	return apThis;
}
}   // namespace f4m_1410e8850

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

// @f4 0x1410e8b00
// CombatBehaviorContext<CombatBehaviorContextAvoidThreat>::~CombatBehaviorContext<CombatBehaviorContextAvoidThreat>
namespace f4m_1410e8b10 {
// Applies every member descriptor of the object's type to the matching member of this object: each descriptor gets
// the address of its field, found by its offset.

class MemberDescriptor1410e8b10
{
public:
	virtual void Unk00();
	virtual void Unk08();
	virtual void Unk10();
	virtual void Unk18();
	virtual void Apply(void* a_field);

	uint64_t unk08;   // 08
	uint32_t offset;  // 10
};

struct DescriptorArray1410e8b10 : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

struct DescribedObject1410e8b10
{
	DescriptorArray1410e8b10* BSTSingletonImplicit_QInstance();
	void CombatBehaviorContext_dtor();

	uint64_t unk00;  // 00
};

void DescribedObject1410e8b10::CombatBehaviorContext_dtor()
{
	DescriptorArray1410e8b10* descriptors = BSTSingletonImplicit_QInstance();
	if (descriptors->size) {
		for (uint32_t i = 0; i < descriptors->size; ++i) {
			MemberDescriptor1410e8b10* descriptor = static_cast<MemberDescriptor1410e8b10**>(descriptors->data)[i];
			descriptor->Apply(reinterpret_cast<char*>(this) + descriptor->offset);
		}
	}
}
}   // namespace f4m_1410e8b10

// @f4 0x1410e8b60
// CombatBehaviorEventSink<CombatBehaviorWaitForEvent<CombatNewThreatEvent>,CombatNewThreatEvent const >::~CombatBehaviorEventSink<CombatBehaviorWaitForEvent<CombatNewThreatEvent>,CombatNewThreatEvent co   combatbehaviorflowcontrol.inl:349
namespace f4m_1410e8b70 {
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

// src: reasoned name. The part of the object before the one the caller holds (0x1 bytes).
struct EventObjectFront1 {
    char unk[0x1];
};

// src: reasoned name. The part of the object the caller holds.
struct EventObjectBack {
    char unk;
};

// src: reasoned name. The object the event is about, reached from the part the caller holds.
struct EventObject1 : public EventObjectFront1, public EventObjectBack {
};

// src: reasoned name. A handle to the object, built for the event.
struct EventObjectHandle {
    void* value;  // 00
    void* unk08;  // 08
};

EventObjectHandle* CombatPtr_ctor(EventObjectHandle* handle, ThreadState* state, void* object);  // makes the handle
void CombatEventSource_Unregister(EventHandler* handler, uint32_t event, EventObjectHandle* handle);  // sends the event

extern uint32_t CombatEventT_uiEventID;  // the event's id

// src: reasoned name (one instance of a template). Makes a handle to the whole object with the running thread's state
// and sends the event to that state's event handler.
void CombatBehaviorEventSink_dtor(EventObjectBack* part)
{
    ThreadState* state = CombatBehaviorController_pCurrentThread;
    EventObject1* object = static_cast<EventObject1*>(part);
    EventHandler* handler = reinterpret_cast<ThreadStateView158*>(state)->owner->handler;
    EventObjectHandle handle;
    CombatEventSource_Unregister(handler, CombatEventT_uiEventID, CombatPtr_ctor(&handle, state, object));
}
}   // namespace f4m_1410e8b70

// @f4 0x1410e8bc0
// CombatBehaviorStaticBlackboard<CombatBehaviorContextAvoidThreat,CombatBehaviorContextBase>::~CombatBehaviorStaticBlackboard<CombatBehaviorContextAvoidThreat,CombatBehaviorContextBase>
namespace f4m_1410e8bd0 {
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
}   // namespace f4m_1410e8bd0

// @f4 0x1410e8c50
// CombatBehaviorTreeNodeObject1<CombatBehaviorResetResource,BSFixedString>::~CombatBehaviorTreeNodeObject1<CombatBehaviorResetResource,BSFixedString>
namespace f4m_1410e8c60 {
struct Object {
    uint8_t pad0[0x28];
    uintptr_t vtable;
};

void BSFixedString_dtor(Object* obj);
void CombatBehaviorTreeNode_dtor(Object* obj);

void CombatBehaviorTreeNodeObject1_dtor(Object* obj)
{
    BSFixedString_dtor(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 0x28));
    CombatBehaviorTreeNode_dtor(obj);
}
}   // namespace f4m_1410e8c60

// @f4 0x1410e8d50
// CombatBehaviorWaitForEvent<CombatNewThreatEvent>::~CombatBehaviorWaitForEvent<CombatNewThreatEvent>
namespace f4m_1410e8d60 {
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

// src: reasoned name. The part of the object before the one the caller holds (0x1 bytes).
struct EventObjectFront1 {
    char unk[0x1];
};

// src: reasoned name. The part of the object the caller holds.
struct EventObjectHeldPart {
    char unk;

    EventObjectHeldPart* Part()
    {
        return this;
    }
};

// src: reasoned name. The object the event is about, reached from the part the caller holds.
struct HeldEventObject1 : public EventObjectFront1, public EventObjectHeldPart {
};

// src: reasoned name. A handle to the object, built for the event.
struct EventObjectHandle {
    void* value;  // 00
    void* unk08;  // 08
};

EventObjectHandle* CombatPtr_ctor(EventObjectHandle* handle, ThreadState* state, void* object);  // makes the handle
void CombatEventSource_Unregister(EventHandler* handler, uint32_t event, EventObjectHandle* handle);  // sends the event

extern uint32_t CombatEventT_uiEventID;  // the event's id

// src: reasoned name (one instance of a template). Makes a handle to the whole object with the running thread's state
// and sends the event to that state's event handler.
void CombatBehaviorWaitForEvent_dtor(HeldEventObject1* whole)
{
    EventObjectHeldPart* part = whole->Part();
    ThreadState* state = CombatBehaviorController_pCurrentThread;
    HeldEventObject1* object = static_cast<HeldEventObject1*>(part);
    EventHandler* handler = reinterpret_cast<ThreadStateView158*>(state)->owner->handler;
    EventObjectHandle handle;
    CombatEventSource_Unregister(handler, CombatEventT_uiEventID, CombatPtr_ctor(&handle, state, object));
}
}   // namespace f4m_1410e8d60

// @f4 0x1410e8db0
// CombatBehaviorWaitForEventBase<CombatBehaviorWaitForEvent<CombatNewThreatEvent>,CombatNewThreatEvent>::~CombatBehaviorWaitForEventBase<CombatBehaviorWaitForEvent<CombatNewThreatEvent>,CombatNewThreatE
namespace f4m_1410e8dc0 {
struct EventGroup;
struct EventTable;

struct ThreadContext
{
    EventGroup* GetGroup() const
    {
        const size_t groupOffset = 0x158;
        return *reinterpret_cast<EventGroup* const*>(reinterpret_cast<const unsigned char*>(this) + groupOffset);
    }
};

struct EventGroup
{
    EventTable* GetTable() const
    {
        const size_t tableOffset = 0x68;
        return *reinterpret_cast<EventTable* const*>(reinterpret_cast<const unsigned char*>(this) + tableOffset);
    }
};

struct EventValue
{
    ThreadContext* context;
    int32_t relativeValue;
};

struct TrackedEvent
{
    uint8_t eventType;
    uint8_t eventTag;
};

extern __declspec(thread) ThreadContext* CombatBehaviorController_pCurrentThread;
extern uint32_t CombatEventT_uiEventID;

EventValue* CombatPtr_ctor(EventValue* result, ThreadContext* context, const void* value);
void CombatEventSource_Unregister(EventTable* table, uint32_t eventID, const EventValue* value);

void CombatBehaviorWaitForEventBase_dtor(TrackedEvent* event)
{
    const uint8_t* tag = &event->eventTag;
    ThreadContext* thread = CombatBehaviorController_pCurrentThread;
    const void* value = tag ? tag - offsetof(TrackedEvent, eventTag) : 0;

    EventTable* table = thread->GetGroup()->GetTable();
    EventValue encoded;
    CombatEventSource_Unregister(table, CombatEventT_uiEventID, CombatPtr_ctor(&encoded, thread, value));
}
}   // namespace f4m_1410e8dc0

// @f4 0x1410e8e40
// CombatPathBuilderT<CombatPathBuilderOpen,CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>::~CombatPathBuilderT<CombatPathBuilderOpen,CombatPathingGoalPolicyAvoidThreat,CombatPathi
namespace f4m_1410e8e50 {
struct Object1410e8e50 {
    char pad00[0x80];
    char member[8];  // 80

    void CombatPathBuilderT_dtor();
};
// Destructor of the member at +0x80.
void CombatRayCastPath_dtor(void* member);
// Base class destructor.
void CombatPathBuilder_dtor(Object1410e8e50* object);

// Destructor: destroy the member at +0x80, then the base.
void Object1410e8e50::CombatPathBuilderT_dtor()
{
    CombatRayCastPath_dtor(member);
    CombatPathBuilder_dtor(this);
}
}   // namespace f4m_1410e8e50

// @f4 0x1410e8ea0
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::~CombatPathT<CombatSharedPat   combatpath.h:257
namespace f4m_1410e8eb0 {
uint64_t CombatSharedPathT_dtor(uint64_t);
class DispatchInterface1410e8eb0_3c {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
uint64_t CombatPath_Fail();

extern unsigned char DAT_142d688b8[];

uint64_t CombatPathT_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d688b8);
    const uint32_t value191 = *reinterpret_cast<const uint32_t*>(arg1 + 0x14);
    if (!((value191 - 1) > 3)) {
        CombatPath_Fail();
    }
    const uint64_t value341 = *reinterpret_cast<const uint64_t*>(arg1 + 0xd0);
    if (!(value341 == 0)) {
        const uint32_t atomicValue461 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value341 + 0x8)->fetch_sub(1) - 1);
        if (!(atomicValue461 != 0)) {
            const uint64_t value521 = *reinterpret_cast<const uint64_t*>(value341);
            reinterpret_cast<DispatchInterface1410e8eb0_3c*>(value341)->Invoke(1);
        }
    }
    return CombatSharedPathT_dtor(arg1);
}
}   // namespace f4m_1410e8eb0

// @f4 0x1410e8ef0
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::~CombatPathT<CombatSharedPathT<Comb   combatpath.h:257
namespace f4m_1410e8f00 {
// CombatPathT_dtor_2 destroys a CombatPathT<...> path object: it restores the
// object's own vtable, tears down the request for a subset of path states,
// releases the held destination object and forwards remaining work to its
// base-class destructor. Names of the vtable and callees come from RTTI and
// the shared symbol map.
extern "C" void CombatPath_Fail(void* self);
extern "C" void CombatSharedPathT_dtor_2(void* self);
extern "C" long _InterlockedDecrement(volatile long* value);

// Vtable of CombatPathT<CombatSharedPathT<CombatPath>,
// CombatPathRequestGeneric<AvoidThreat, SearchStandard>, CombatPathDestinationNone>.
extern void* DAT_142d687b8;

struct HeldObject {
    void (**vtable)(HeldObject*, int); // +0x00
    volatile long refCount;        // +0x08
};

struct PathObject {
    void** vtable;                 // +0x00
    unsigned char gap08[0x14 - 0x08];
    uint32_t state;                // +0x14
    unsigned char gap18[0x98 - 0x18];
    HeldObject* held;              // +0x98
};

void CombatPathT_dtor_2(PathObject* self) {
    self->vtable = &DAT_142d687b8;
    uint32_t state = self->state;
    if (state - 1u <= 3u) {
        CombatPath_Fail(self);
    }
    HeldObject* held = self->held;
    if (held) {
        if (_InterlockedDecrement(&held->refCount) == 0) {
            held->vtable[0](held, 1);
        }
    }
    CombatSharedPathT_dtor_2(self);
}
}   // namespace f4m_1410e8f00

// @f4 0x1410e8f40
// CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::~CombatPathT<CombatCoveredPath,CombatPathReques   combatpath.h:257
namespace f4m_1410e8f50 {
// vftable of CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation>.  src: RTTI
extern const void* const DAT_142d686b8[];

// A reference-counted object (BSIntrusiveRefCounted with a virtual destructor).
struct RefCountedObject {
    virtual void DeleteThis(uint32_t flags);  // scalar deleting destructor
    volatile long refCount;  // 08
};

struct CombatPath {
    const void* const* vftable;  // 00
    char pad08[0xc];
    uint32_t state;              // 14
    char pad18[0x60];
    RefCountedObject* request;   // 78

    void CombatPathT_dtor_3();
};
// Stop the path while it is pending or running.
void CombatPath_Fail(CombatPath* path);
// Base class destructor.
void CombatCoveredPath_dtor(CombatPath* path);

// src: RTTI - CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation> destructor.
void CombatPath::CombatPathT_dtor_3()
{
    vftable = DAT_142d686b8;
    if (state >= 1 && state <= 4)
    {
        CombatPath_Fail(this);
    }
    RefCountedObject* object = request;
    if (object != NULL && _InterlockedDecrement(&object->refCount) == 0)
    {
        object->DeleteThis(1);
    }
    CombatCoveredPath_dtor(this);
}
}   // namespace f4m_1410e8f50

// @f4 0x1410e8f90
// CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::~CombatPathT<CombatPath,CombatPathRequestGeneric<Comba   combatpath.h:257
namespace f4m_1410e8fa0 {
extern char DAT_142d685b8;

void CombatPath_Fail(void* object);
void* CombatPath_dtor(void* object);

struct ReferenceCounted {
    virtual ~ReferenceCounted();
    long refCount;
};

struct ObjectWithShared {
    void* vtable;
    uint64_t field_08;
    uint32_t field_10;
    int32_t state;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
    ReferenceCounted* shared;
};

// Restores the vtable, releases the state owned by the path, then runs the base destructor.
void* CombatPathT_dtor_4(ObjectWithShared* object)
{
    object->vtable = &DAT_142d685b8;

    if (object->state >= 1 && object->state <= 4)
    {
        CombatPath_Fail(object);
    }

    ReferenceCounted* shared = object->shared;
    if (shared)
    {
        if (_InterlockedDecrement(&shared->refCount) == 0)
        {
            delete shared;
        }
    }

    return CombatPath_dtor(object);
}
}   // namespace f4m_1410e8fa0

// @f4 0x1410e8ff0
// CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextAvoidThreat,CombatBehaviorContextBase> >::~CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContex   combatblackboard.inl:601
namespace f4m_1410e9000 {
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
}   // namespace f4m_1410e9000

// @f4 0x1410e9050
// CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextAvoidThreat,CombatBehaviorContextBase> >::~CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBas
namespace f4m_1410e9060 {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray on the game heap.
struct HeapArray : BSTArrayHeapAllocator, BSTArrayBase
{
    void CombatStaticBlackboardMemberArray_dtor();
};

// Destroys the array: frees the block, empties the count, then destroys the base and the allocator.
void HeapArray::CombatStaticBlackboardMemberArray_dtor()
{
    if (data)
    {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1410e9060

// @f4 0x1410e9090
// CombatBehaviorAvoidThreat::~CombatBehaviorAvoidThreat
namespace f4m_1410e90a0 {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface1410e9270_4c {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface1410e9270_39 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
class DispatchInterface1410e9270_1f {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

struct ObservedLayout1 {
    uint64_t field0;
    uint64_t field8;
    uint64_t field10;
};

void CombatBehaviorAvoidThreat_dtor(const ObservedLayout1* typed1)
{
    const uint64_t value131 = typed1->field10;
    if (!(value131 == 0)) {
        const uint32_t atomicValue221 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value131)->value));
        if (!(atomicValue221 != 0)) {
            const uint64_t value281 = *reinterpret_cast<const uint64_t*>(value131);
            reinterpret_cast<DispatchInterface1410e9270_1f*>(value131)->Invoke();
        }
    }
    const uint64_t value341 = typed1->field8;
    if (!(value341 == 0)) {
        const uint32_t atomicValue431 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value341)->value));
        if (!(atomicValue431 != 0)) {
            const uint64_t value491 = *reinterpret_cast<const uint64_t*>(value341);
            reinterpret_cast<DispatchInterface1410e9270_39*>(value341)->Invoke(1);
        }
    }
    const uint64_t value591 = typed1->field0;
    if (!(value591 == 0)) {
        const uint32_t atomicValue671 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value591)->value));
        if (!(atomicValue671 != 0)) {
            const uint64_t value731 = *reinterpret_cast<const uint64_t*>(value591);
            reinterpret_cast<DispatchInterface1410e9270_4c*>(value591)->Invoke();
        }
    }
}
}   // namespace f4m_1410e90a0

// @f4 0x1410e90f0
// CombatBehaviorAvoidThreatBase::~CombatBehaviorAvoidThreatBase
namespace f4m_1410e9100 {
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

// The part of an object that this teardown touches: a reference-counted pointer at +0 (deleted through its
// second virtual) and one at +0x8 (deleted through its first virtual, the deleting destructor).
struct RefPointerPaire9100
{
	NiPointer<NiRefObject>      m_first;   // 0
	NiPointer<DeletedRefObject> m_second;  // 8

	void CombatBehaviorAvoidThreatBase_dtor();
};

// The teardown written out: the pointers are released last to first (members in reverse order).
void RefPointerPaire9100::CombatBehaviorAvoidThreatBase_dtor()
{
	m_second.Release();
	m_first.Release();
}
}   // namespace f4m_1410e9100

// @f4 0x1410e9140
// CombatBehaviorAvoidThreatCover::~CombatBehaviorAvoidThreatCover
namespace f4m_1410e9150 {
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

// The part of an object that this teardown touches: a reference-counted pointer at +0 (deleted through its
// second virtual) and one at +0x8 (deleted through its first virtual, the deleting destructor).
struct RefPointerPaire9150
{
	NiPointer<NiRefObject>      m_first;   // 0
	NiPointer<DeletedRefObject> m_second;  // 8

	void CombatBehaviorAvoidThreatCover_dtor();
};

// The teardown written out: the pointers are released last to first (members in reverse order).
void RefPointerPaire9150::CombatBehaviorAvoidThreatCover_dtor()
{
	m_second.Release();
	m_first.Release();
}
}   // namespace f4m_1410e9150

// @f4 0x1410e9190
// CombatBehaviorContextAvoidThreat::~CombatBehaviorContextAvoidThreat
namespace f4m_1410e91a0 {
class Counted {
public:
    virtual void V00();
    virtual void DeleteThis();
    int32_t refCount;
};

class Listener {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void Apply(void* target);

    uint64_t unk08;
    uint32_t offset;
};

struct SingletonArray_1410effb0 {
    Listener** data;
    uint64_t capacity;
    uint32_t size;
};

SingletonArray_1410effb0* GetSingletonArray_1410effb0();

struct Holder {
    Counted* owner;
};

void CombatBehaviorContextAvoidThreat_dtor(Holder* self)
{
    Counted* old = self->owner;
    if (old) {
        uint32_t remaining = _InterlockedDecrement((long*)&old->refCount);
        if (remaining == 0)
            old->DeleteThis();
    }
    SingletonArray_1410effb0* array = GetSingletonArray_1410effb0();
    uint32_t count = array->size;
    if (count) {
        uint32_t i = 0;
        while (i < array->size) {
            {
                Listener* l = array->data[i];
                l->Apply((uint8_t*)self + l->offset);
                ++i;
            }
        }
    }
}
}   // namespace f4m_1410e91a0

// @f4 0x1410e9200
// CombatBehaviorDodgeThreat::~CombatBehaviorDodgeThreat
namespace f4m_1410e9210 {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface1410e9210_4c {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface1410e9210_39 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
class DispatchInterface1410e9210_1f {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

struct ObservedLayout1 {
    uint64_t field0;
    uint64_t field8;
    uint64_t field10;
};

void CombatBehaviorDodgeThreat_dtor(const ObservedLayout1* typed1)
{
    const uint64_t value131 = typed1->field10;
    if (!(value131 == 0)) {
        const uint32_t atomicValue221 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value131)->value));
        if (!(atomicValue221 != 0)) {
            const uint64_t value281 = *reinterpret_cast<const uint64_t*>(value131);
            reinterpret_cast<DispatchInterface1410e9210_1f*>(value131)->Invoke();
        }
    }
    const uint64_t value341 = typed1->field8;
    if (!(value341 == 0)) {
        const uint32_t atomicValue431 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value341)->value));
        if (!(atomicValue431 != 0)) {
            const uint64_t value491 = *reinterpret_cast<const uint64_t*>(value341);
            reinterpret_cast<DispatchInterface1410e9210_39*>(value341)->Invoke(1);
        }
    }
    const uint64_t value591 = typed1->field0;
    if (!(value591 == 0)) {
        const uint32_t atomicValue671 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value591)->value));
        if (!(atomicValue671 != 0)) {
            const uint64_t value731 = *reinterpret_cast<const uint64_t*>(value591);
            reinterpret_cast<DispatchInterface1410e9210_4c*>(value591)->Invoke();
        }
    }
}
}   // namespace f4m_1410e9210

// @f4 0x1410e9260
// CombatBehaviorEvadeThreat::~CombatBehaviorEvadeThreat
namespace f4m_1410e9270 {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface1410e9270_4c {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface1410e9270_39 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
class DispatchInterface1410e9270_1f {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

struct ObservedLayout1 {
    uint64_t field0;
    uint64_t field8;
    uint64_t field10;
};

void CombatBehaviorEvadeThreat_dtor(const ObservedLayout1* typed1)
{
    const uint64_t value131 = typed1->field10;
    if (!(value131 == 0)) {
        const uint32_t atomicValue221 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value131)->value));
        if (!(atomicValue221 != 0)) {
            const uint64_t value281 = *reinterpret_cast<const uint64_t*>(value131);
            reinterpret_cast<DispatchInterface1410e9270_1f*>(value131)->Invoke();
        }
    }
    const uint64_t value341 = typed1->field8;
    if (!(value341 == 0)) {
        const uint32_t atomicValue431 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value341)->value));
        if (!(atomicValue431 != 0)) {
            const uint64_t value491 = *reinterpret_cast<const uint64_t*>(value341);
            reinterpret_cast<DispatchInterface1410e9270_39*>(value341)->Invoke(1);
        }
    }
    const uint64_t value591 = typed1->field0;
    if (!(value591 == 0)) {
        const uint32_t atomicValue671 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value591)->value));
        if (!(atomicValue671 != 0)) {
            const uint64_t value731 = *reinterpret_cast<const uint64_t*>(value591);
            reinterpret_cast<DispatchInterface1410e9270_4c*>(value591)->Invoke();
        }
    }
}
}   // namespace f4m_1410e9270

// @f4 0x1410e9370
// AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone> >::`
namespace f4m_1410e9380 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyAvoidThreat;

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

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>> : public AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410e9380

// @f4 0x1410e93c0
// AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone> >::`scalar
namespace f4m_1410e93d0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyAvoidThreat;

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

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>> : public AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410e93d0

// @f4 0x1410e9410
// AutoRegisterCombatObject<CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone> >::`scalar deleting des
namespace f4m_1410e9420 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyAvoidThreat;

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

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>> : public AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410e9420

// @f4 0x1410e9460
// AutoRegisterCombatObject<CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone> >::`scalar deleting destructor
namespace f4m_1410e9470 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyAvoidThreat;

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

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>> : public AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410e9470

// @f4 0x1410e94b0
// AutoRegisterCombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard,CombatPathDestinationNone>::`scalar deleting destructor'
namespace f4m_1410e94c0 {
extern "C" {
    extern void* DAT_142c69d00[];
    extern void* DAT_142c69d18[];
    extern void* DAT_142d096b8[];
    extern uint32_t DAT_1438cce00;
    extern MemoryManager DAT_1438cc980;
    void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
}

struct _1410e94c0_Creators {
    void* v0;
    void* v1;
    void* v2;
    void* v3;
    void* v4;
    void* v5;
    // Restores factory base vtables and optionally frees object memory.
    // src: RTTI
    void* ScalarDtor_1410e94c0(uint32_t flags);
};

void* _1410e94c0_Creators::ScalarDtor_1410e94c0(uint32_t flags) {
    v5 = DAT_142d096b8;
    v4 = DAT_142d096b8;
    v3 = DAT_142d096b8;
    v2 = DAT_142d096b8;
    v1 = DAT_142c69d00;
    v0 = DAT_142c69d18;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_1410e94c0

// @f4 0x1410e9530
// AutoRegisterCombatPathingRequestGenericPath<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard,CombatPathDestinationNone>::`scalar deleting destructor'
namespace f4m_1410e9540 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142d096b8;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct MultiBaseObject {
    void* baseVtable0;
    void* baseVtable1;
    void* baseVtable2;
    void* baseVtable3;
};

// Resets the vtable pointers of the four bases to the base vtable, then frees the object when the low flag bit is set.
void* AutoRegisterCombatPathingRequestGenericPath_scalar_deleting_destructor(MultiBaseObject* object, uint32_t flags)
{
    object->baseVtable3 = &DAT_142d096b8;
    object->baseVtable2 = &DAT_142d096b8;
    object->baseVtable1 = &DAT_142d096b8;
    object->baseVtable0 = &DAT_142d096b8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1410e9540

// @f4 0x1410e9590
// AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>,BSTCreate
namespace f4m_1410e95a0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyAvoidThreat;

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

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410e95a0

// @f4 0x1410e95e0
// AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>,BSTCreateFactory
namespace f4m_1410e95f0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyAvoidThreat;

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

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410e95f0

// @f4 0x1410e9630
// AutoRegisterCreator<CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>,BSTCreateFactoryManager<unsi
namespace f4m_1410e9640 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyAvoidThreat;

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

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410e9640

// @f4 0x1410e9680
// AutoRegisterCreator<CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>,BSTCreateFactoryManager<unsigned in
namespace f4m_1410e9690 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyAvoidThreat;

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

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410e9690

// @f4 0x1410e96d0
// AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::`scalar deleting dest
namespace f4m_1410e96e0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSPathingRequest;

class CombatPathingGoalPolicyAvoidThreat;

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

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VBSPathingRequest@@@@)
template <>
struct BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, BSPathingRequest> : public IBSTCreator<BSPathingRequest> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VBSPathingRequest@@@@V?$BSTSmartPointerPathingFactoryManager@VBSPathingRequest@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>> : public BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, BSPathingRequest> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@V?$BSTSmartPointerPathingFactoryManager@VBSPathingRequest@@$0EA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410e96e0

// @f4 0x1410e9720
// AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinat
namespace f4m_1410e9730 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyAvoidThreat;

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

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410e9730

// @f4 0x1410e9770
// AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone
namespace f4m_1410e9780 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyAvoidThreat;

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

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410e9780

// @f4 0x1410e97c0
// AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>,CombatObje
namespace f4m_1410e97d0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyAvoidThreat;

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

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410e97d0

// @f4 0x1410e9810
// AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>,CombatObjectBase>
namespace f4m_1410e9820 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyAvoidThreat;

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

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410e9820

// @f4 0x1410e9860
// AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,BSPathingRequest>,BSTSmartPointerPathingFactoryManager<BSPathing
namespace f4m_1410e9870 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSPathingRequest;

class CombatPathingGoalPolicyAvoidThreat;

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

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VBSPathingRequest@@@@)
template <>
struct BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, BSPathingRequest> : public IBSTCreator<BSPathingRequest> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VBSPathingRequest@@@@V?$BSTSmartPointerPathingFactoryManager@VBSPathingRequest@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>> : public BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, BSPathingRequest> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410e9870

// @f4 0x1410e98b0
// AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathingRequestBuilder>::`scalar deleting destructor'
namespace f4m_1410e98c0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatPathingGoalPolicyAvoidThreat;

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

// src: RTTI (.?AV?$AutoRegisterPathBuilderFactory@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathingRequestBuilder@@@@)
template <>
class AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathingRequestBuilder> : public CombatPathingRequestBuilder {
public:
    virtual ~AutoRegisterPathBuilderFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathingRequestBuilder>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathingRequestBuilder>* object, unsigned int flags)
{
    object->AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathingRequestBuilder>::~AutoRegisterPathBuilderFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410e98c0

// @f4 0x1410e9900
// AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,BSPathingRequest,64>::`scalar deleting destructor'
namespace f4m_1410e9910 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSPathingRequest;

class CombatPathingGoalPolicyAvoidThreat;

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

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VBSPathingRequest@@@@)
template <>
struct BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, BSPathingRequest> : public IBSTCreator<BSPathingRequest> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VBSPathingRequest@@@@V?$BSTSmartPointerPathingFactoryManager@VBSPathingRequest@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>> : public BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, BSPathingRequest> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@V?$BSTSmartPointerPathingFactoryManager@VBSPathingRequest@@$0EA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AU?$AutoRegisterSmartPtrDerivedPathingType@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VBSPathingRequest@@$0EA@@@)
template <>
struct AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, BSPathingRequest, 64> : public AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>> {
public:
    virtual ~AutoRegisterSmartPtrDerivedPathingType() {}
};

// src: RTTI (slot 0 of AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, BSPathingRequest, 64>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, BSPathingRequest, 64>* object, unsigned int flags)
{
    object->AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, BSPathingRequest, 64>::~AutoRegisterSmartPtrDerivedPathingType();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410e9910

// @f4 0x1410e9950
// BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>,CombatObjec
namespace f4m_1410e9960 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyAvoidThreat;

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

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410e9960

// @f4 0x1410e99a0
// BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>,CombatObjectBase>:
namespace f4m_1410e99b0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyAvoidThreat;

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

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410e99b0

// @f4 0x1410e99f0
// BSTDerivedCreator<CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>,CombatObjectBase>::`scalar del
namespace f4m_1410e9a00 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyAvoidThreat;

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

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410e9a00

// @f4 0x1410e9a40
// BSTDerivedCreator<CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>,CombatObjectBase>::`scalar deleting d
namespace f4m_1410e9a50 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyAvoidThreat;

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

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410e9a50

// @f4 0x1410e9a90
// BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,BSPathingRequest>::`scalar deleting destructor'
namespace f4m_1410e9aa0 {
class BSPathingRequest;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, uint32_t options);

inline void ReleaseMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
}

// Creator base for BSPathingRequest factories: the virtual destructor releases the object when the delete flag is set.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}

    IBSTCreator* BSTDerivedCreator_scalar_deleting_destructor(uint8_t deleteFlags)
    {
        this->IBSTCreator::~IBSTCreator();
        if (deleteFlags & 1)
        {
            ReleaseMemory(this);
        }
        return this;
    }
};

template class IBSTCreator<BSPathingRequest>;
}   // namespace f4m_1410e9aa0

// @f4 0x1410e9ae0
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAvoidThreat,bool (__cdecl CombatBehaviorContextAvoidThreat::*)(void)const> > >::`scalar deletin
namespace f4m_1410e9af0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorContextAvoidThreat;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T> class CombatBehaviorTreeConditionalNode;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAvoidThreat, bool (CombatBehaviorContextAvoidThreat::*)() const>>>* object);  // CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAvoidThreat, bool (CombatBehaviorContextAvoidThreat::*)() const>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAvoidThreat, bool (CombatBehaviorContextAvoidThreat::*)() const>>>'s vtable, .?AV?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextAvoidThreat@@P81@EBA_NXZ@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAvoidThreat, bool (CombatBehaviorContextAvoidThreat::*)() const>>>* object, unsigned int flags)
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
}   // namespace f4m_1410e9af0

// @f4 0x1410e9b40
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextAvoidThreat>::`scalar deleting destructor'
namespace f4m_1410e9b50 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorContextAvoidThreat;

template <class T> class CombatBehaviorTreeCreateContextNode;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeCreateContextNode<CombatBehaviorContextAvoidThreat>* object);  // CombatBehaviorTreeCreateContextNode<CombatBehaviorContextAvoidThreat>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeCreateContextNode<CombatBehaviorContextAvoidThreat>'s vtable, .?AV?$CombatBehaviorTreeCreateContextNode@VCombatBehaviorContextAvoidThreat@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeCreateContextNode<CombatBehaviorContextAvoidThreat>* object, unsigned int flags)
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
}   // namespace f4m_1410e9b50

// @f4 0x1410e9ba0
// CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAvoidThreat,bool (__cdecl CombatBehaviorContextAvoidThreat::
namespace f4m_1410e9bb0 {
struct MemoryManager;
struct Object;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void CombatBehaviorTreeNode_dtor(Object* object);

Object* CombatBehaviorTreeNodeEvaluateFunction_scalar_deleting_destructor(Object* object, uint32_t flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1410e9bb0

// @f4 0x1410e9c00
// CombatBehaviorTreeNodeObject1<CombatBehaviorResetResource,BSFixedString>::`scalar deleting destructor'
namespace f4m_1410e9c10 {
struct OwnedObject;

struct Object_1410e9c10
{
    void* vtable;
    uint8_t unk08[0x20];
    void* member;
};

extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

void BSFixedString_dtor(void** member);
void CombatBehaviorTreeNode_dtor(Object_1410e9c10* object);
void MemoryManager_UpdateInitState(uint64_t*,int*);
void MemoryManager_Deallocate(uint64_t*,OwnedObject*,int);

// Scalar deleting destructor: tears the object down and frees it when bit 0 of the flags is set.
Object_1410e9c10* CombatBehaviorTreeNodeObject1_scalar_deleting_destructor(Object_1410e9c10* object, unsigned int deleteFlags)
{
    BSFixedString_dtor(&object->member);
    CombatBehaviorTreeNode_dtor(object);
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState((uint64_t*)&DAT_1438cc980, (int*)&DAT_1438cce00);
        MemoryManager_Deallocate((uint64_t*)&DAT_1438cc980, (OwnedObject*)object, false);
    }
    return object;
}
}   // namespace f4m_1410e9c10

// @f4 0x1410e9c70
// CombatBehaviorTreeNodeObject<CombatBehaviorImmediateFallbackSelector<NextChildSelector> >::`scalar deleting destructor'
namespace f4m_1410e9c80 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class NextChildSelector;

template <class T> class CombatBehaviorImmediateFallbackSelector;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorImmediateFallbackSelector<NextChildSelector>>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorImmediateFallbackSelector<NextChildSelector>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorImmediateFallbackSelector<NextChildSelector>>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@V?$CombatBehaviorImmediateFallbackSelector@VNextChildSelector@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorImmediateFallbackSelector<NextChildSelector>>* object, unsigned int flags)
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
}   // namespace f4m_1410e9c80

// @f4 0x1410e9cd0
// CombatBehaviorTreeNodeObject<CombatBehaviorWaitForEvent<CombatNewThreatEvent> >::`scalar deleting destructor'
namespace f4m_1410e9ce0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatNewThreatEvent;

template <class T> class CombatBehaviorTreeNodeObject;

template <class T> class CombatBehaviorWaitForEvent;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorWaitForEvent<CombatNewThreatEvent>>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorWaitForEvent<CombatNewThreatEvent>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorWaitForEvent<CombatNewThreatEvent>>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@V?$CombatBehaviorWaitForEvent@VCombatNewThreatEvent@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorWaitForEvent<CombatNewThreatEvent>>* object, unsigned int flags)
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
}   // namespace f4m_1410e9ce0

// @f4 0x1410e9d30
// CombatBehaviorTreeNodeObject<CombatBehaviorAvoidThreat>::`scalar deleting destructor'
namespace f4m_1410e9d40 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorAvoidThreat;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorAvoidThreat>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorAvoidThreat>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorAvoidThreat>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorAvoidThreat@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorAvoidThreat>* object, unsigned int flags)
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
}   // namespace f4m_1410e9d40

// @f4 0x1410e9d90
// CombatBehaviorTreeNodeObject<CombatBehaviorAvoidThreatCover>::`scalar deleting destructor'
namespace f4m_1410e9da0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorAvoidThreatCover;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorAvoidThreatCover>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorAvoidThreatCover>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorAvoidThreatCover>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorAvoidThreatCover@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorAvoidThreatCover>* object, unsigned int flags)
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
}   // namespace f4m_1410e9da0

// @f4 0x1410e9df0
// CombatBehaviorTreeNodeObject<CombatBehaviorDodgeThreat>::`scalar deleting destructor'
namespace f4m_1410e9e00 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorDodgeThreat;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorDodgeThreat>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorDodgeThreat>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorDodgeThreat>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorDodgeThreat@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorDodgeThreat>* object, unsigned int flags)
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
}   // namespace f4m_1410e9e00

// @f4 0x1410e9e50
// CombatBehaviorTreeNodeObject<CombatBehaviorEvadeThreat>::`scalar deleting destructor'
namespace f4m_1410e9e60 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorEvadeThreat;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorEvadeThreat>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorEvadeThreat>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorEvadeThreat>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorEvadeThreat@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorEvadeThreat>* object, unsigned int flags)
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
}   // namespace f4m_1410e9e60

// @f4 0x1410e9eb0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorImmediateFallbackSelector<NextChildSelector> >::`scalar deleting destructor'
namespace f4m_1410e9ec0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class NextChildSelector;

template <class T> class CombatBehaviorImmediateFallbackSelector;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorImmediateFallbackSelector<NextChildSelector>>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorImmediateFallbackSelector<NextChildSelector>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorImmediateFallbackSelector<NextChildSelector>>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@V?$CombatBehaviorImmediateFallbackSelector@VNextChildSelector@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorImmediateFallbackSelector<NextChildSelector>>* object, unsigned int flags)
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
}   // namespace f4m_1410e9ec0

// @f4 0x1410e9f10
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForEvent<CombatNewThreatEvent> >::`scalar deleting destructor'
namespace f4m_1410e9f20 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatNewThreatEvent;

template <class T> class CombatBehaviorTreeNodeObjectBase;

template <class T> class CombatBehaviorWaitForEvent;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForEvent<CombatNewThreatEvent>>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForEvent<CombatNewThreatEvent>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForEvent<CombatNewThreatEvent>>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@V?$CombatBehaviorWaitForEvent@VCombatNewThreatEvent@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForEvent<CombatNewThreatEvent>>* object, unsigned int flags)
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
}   // namespace f4m_1410e9f20

// @f4 0x1410e9f70
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAvoidThreat>::`scalar deleting destructor'
namespace f4m_1410e9f80 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorAvoidThreat;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAvoidThreat>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorAvoidThreat>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorAvoidThreat>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorAvoidThreat@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAvoidThreat>* object, unsigned int flags)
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
}   // namespace f4m_1410e9f80

// @f4 0x1410e9fd0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAvoidThreatCover>::`scalar deleting destructor'
namespace f4m_1410e9fe0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorAvoidThreatCover;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAvoidThreatCover>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorAvoidThreatCover>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorAvoidThreatCover>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorAvoidThreatCover@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAvoidThreatCover>* object, unsigned int flags)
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
}   // namespace f4m_1410e9fe0

// @f4 0x1410ea030
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorDodgeThreat>::`scalar deleting destructor'
namespace f4m_1410ea040 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorDodgeThreat;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorDodgeThreat>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorDodgeThreat>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorDodgeThreat>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorDodgeThreat@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorDodgeThreat>* object, unsigned int flags)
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
}   // namespace f4m_1410ea040

// @f4 0x1410ea090
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorEvadeThreat>::`scalar deleting destructor'
namespace f4m_1410ea0a0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorEvadeThreat;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorEvadeThreat>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorEvadeThreat>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorEvadeThreat>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorEvadeThreat@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorEvadeThreat>* object, unsigned int flags)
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
}   // namespace f4m_1410ea0a0

// @f4 0x1410ea0f0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorResetResource>::`scalar deleting destructor'
namespace f4m_1410ea100 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorResetResource;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorResetResource>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorResetResource>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorResetResource>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorResetResource@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorResetResource>* object, unsigned int flags)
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
}   // namespace f4m_1410ea100

// @f4 0x1410ea150
// CombatBehaviorTreeValueNodeT<unsigned int,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAvoidThreat,bool (__cdecl CombatBehaviorContextAvoidThreat::*)(void)const> > >::`scalar
namespace f4m_1410ea160 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorContextAvoidThreat;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T0, class T1> class CombatBehaviorTreeValueNodeT;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAvoidThreat, bool (CombatBehaviorContextAvoidThreat::*)() const>>>* object);  // CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAvoidThreat, bool (CombatBehaviorContextAvoidThreat::*)() const>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAvoidThreat, bool (CombatBehaviorContextAvoidThreat::*)() const>>>'s vtable, .?AV?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextAvoidThreat@@P81@EBA_NXZ@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAvoidThreat, bool (CombatBehaviorContextAvoidThreat::*)() const>>>* object, unsigned int flags)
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
}   // namespace f4m_1410ea160

// @f4 0x1410ea1b0
// CombatBehaviorWaitForEvent<CombatNewThreatEvent>::`scalar deleting destructor'
namespace f4m_1410ea1c0 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern unsigned int CombatEventT_uiEventID;

class CombatNewThreatEvent;
template <class Event> class CombatBehaviorWaitForEvent;

class MemoryManager
{
public:
    friend class CombatBehaviorWaitForEvent<CombatNewThreatEvent>;
    void Deallocate(void* memory, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

class CombatBehaviorThread;
struct NewThreatListener;

class CombatPtr
{
public:
    void* thread;
    void* behavior;
};

class CombatEventSource
{
protected:
    friend struct NewThreatListener;
    void Unregister(unsigned int event, const CombatPtr& listener);
};

struct CombatEventState
{
    unsigned char state[0x68];
    CombatEventSource* source;
};

class CombatBehaviorThread
{
public:
    unsigned char threadState[0x158];
    CombatEventState* events;
};

struct NewThreatContext {};
struct NewThreatListener
{
    ~NewThreatListener();
};

template <>
class CombatBehaviorWaitForEvent<CombatNewThreatEvent> : public NewThreatContext, public NewThreatListener
{
public:
    void* CombatBehaviorWaitForEvent_scalar_deleting_destructor(unsigned int flags);
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
const CombatPtr& CombatPtr_ctor(CombatPtr* listener, CombatBehaviorThread* thread, CombatBehaviorWaitForEvent<CombatNewThreatEvent>* behavior);

inline NewThreatListener::~NewThreatListener()
{
    CombatBehaviorThread* thread = CombatBehaviorController_pCurrentThread;
    CombatBehaviorWaitForEvent<CombatNewThreatEvent>* behavior = static_cast<CombatBehaviorWaitForEvent<CombatNewThreatEvent>*>(this);
    CombatEventSource* source = thread->events->source;
    CombatPtr listener;
    const CombatPtr& listenerPtr = CombatPtr_ctor(&listener, thread, behavior);
    source->Unregister(CombatEventT_uiEventID, listenerPtr);
}

// src: PC_PDB_2019 0x1410ea1c0 (scalar deleting destructor)
void* CombatBehaviorWaitForEvent<CombatNewThreatEvent>::CombatBehaviorWaitForEvent_scalar_deleting_destructor(unsigned int flags)
{
    this->~CombatBehaviorWaitForEvent<CombatNewThreatEvent>();
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager::UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_1410ea1c0

// @f4 0x1410ea260
// CombatNavmeshSearchT<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::`scalar deleting destructor'
namespace f4m_1410ea270 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatPathingGoalPolicyAvoidThreat;

class CombatPathingSearchPolicyStandard;

template <class T0, class T1> class CombatNavmeshSearchT;

template <class T> class CombatPathingSearchPolicyTunnel;

void CombatNavmeshSearch_dtor(CombatNavmeshSearchT<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>* object);  // CombatNavmeshSearchT<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>'s destructor

// src: RTTI (slot 0 of CombatNavmeshSearchT<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>'s vtable, .?AV?$CombatNavmeshSearchT@VCombatPathingGoalPolicyAvoidThreat@@V?$CombatPathingSearchPolicyTunnel@VCombatPathingSearchPolicyStandard@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatNavmeshSearchT<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>* object, unsigned int flags)
{
    CombatNavmeshSearch_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410ea270

// @f4 0x1410ea2c0
// CombatNavmeshSearchT<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>::`scalar deleting destructor'
namespace f4m_1410ea2d0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatPathingGoalPolicyAvoidThreat;

class CombatPathingSearchPolicyStandard;

template <class T0, class T1> class CombatNavmeshSearchT;

void CombatNavmeshSearch_dtor(CombatNavmeshSearchT<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>* object);  // CombatNavmeshSearchT<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>'s destructor

// src: RTTI (slot 0 of CombatNavmeshSearchT<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>'s vtable, .?AV?$CombatNavmeshSearchT@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatNavmeshSearchT<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>* object, unsigned int flags)
{
    CombatNavmeshSearch_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410ea2d0

// @f4 0x1410ea320
// CombatNavmeshSearchTunnel<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>::`scalar deleting destructor'
namespace f4m_1410ea330 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatPathingGoalPolicyAvoidThreat;

class CombatPathingSearchPolicyStandard;

template <class T0, class T1> class CombatNavmeshSearchTunnel;

void CombatNavmeshSearch_dtor(CombatNavmeshSearchTunnel<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>* object);  // CombatNavmeshSearchTunnel<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>'s destructor

// src: RTTI (slot 0 of CombatNavmeshSearchTunnel<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>'s vtable, .?AV?$CombatNavmeshSearchTunnel@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatNavmeshSearchTunnel<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>* object, unsigned int flags)
{
    CombatNavmeshSearch_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410ea330

// @f4 0x1410ea380
// CombatPathBuilderT<CombatPathBuilderOpen,CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>::`scalar deleting destructor'
namespace f4m_1410ea390 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Member80
{
	char data[0x8];
};

struct Object
{
	char pad00[0x80];
	Member80 k80;
};
void CombatRayCastPath_dtor(void* apThis);
void CombatPathBuilder_dtor(Object* apThis);

Object* CombatPathBuilderT_scalar_deleting_destructor(Object* apThis, unsigned int auiFlags)
{
	CombatRayCastPath_dtor(&apThis->k80);
	CombatPathBuilder_dtor(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_1410ea390

// @f4 0x1410ea3f0
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::`scalar deleting destructor'
namespace f4m_1410ea400 {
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

// CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>.  src: RTTI
struct CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyAvoidThreat_SearchPolicyStandard_DestinationNone {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0xb8];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@6B@
extern const void* const DAT_142d688b8[];
void CombatPath_Fail(CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyAvoidThreat_SearchPolicyStandard_DestinationNone* path);
void CombatSharedPathT_dtor(CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyAvoidThreat_SearchPolicyStandard_DestinationNone* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyAvoidThreat_SearchPolicyStandard_DestinationNone* CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyAvoidThreat_SearchPolicyStandard_DestinationNone_ScalarDeletingDestructor(CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyAvoidThreat_SearchPolicyStandard_DestinationNone* path, uint32_t flags)
{
    path->vtable = DAT_142d688b8;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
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
}   // namespace f4m_1410ea400

// @f4 0x1410ea480
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::`scalar deleting destructor'
namespace f4m_1410ea490 {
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

// CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>.  src: RTTI
struct CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicyAvoidThreat_SearchPolicyStandard_DestinationNone {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x80];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@6B@
extern const void* const DAT_142d687b8[];
void CombatPath_Fail(CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicyAvoidThreat_SearchPolicyStandard_DestinationNone* path);
void CombatSharedPathT_dtor_2(CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicyAvoidThreat_SearchPolicyStandard_DestinationNone* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicyAvoidThreat_SearchPolicyStandard_DestinationNone* CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicyAvoidThreat_SearchPolicyStandard_DestinationNone_ScalarDeletingDestructor(CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicyAvoidThreat_SearchPolicyStandard_DestinationNone* path, uint32_t flags)
{
    path->vtable = DAT_142d687b8;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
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
}   // namespace f4m_1410ea490

// @f4 0x1410ea510
// CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::`scalar deleting destructor'
namespace f4m_1410ea520 {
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

// CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>.  src: RTTI
struct CombatPathT_CoveredPath_RequestGeneric_GoalPolicyAvoidThreat_SearchPolicyStandard_DestinationNone {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x60];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@6B@
extern const void* const DAT_142d686b8[];
void CombatPath_Fail(CombatPathT_CoveredPath_RequestGeneric_GoalPolicyAvoidThreat_SearchPolicyStandard_DestinationNone* path);
void CombatCoveredPath_dtor(CombatPathT_CoveredPath_RequestGeneric_GoalPolicyAvoidThreat_SearchPolicyStandard_DestinationNone* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_CoveredPath_RequestGeneric_GoalPolicyAvoidThreat_SearchPolicyStandard_DestinationNone* CombatPathT_CoveredPath_RequestGeneric_GoalPolicyAvoidThreat_SearchPolicyStandard_DestinationNone_ScalarDeletingDestructor(CombatPathT_CoveredPath_RequestGeneric_GoalPolicyAvoidThreat_SearchPolicyStandard_DestinationNone* path, uint32_t flags)
{
    path->vtable = DAT_142d686b8;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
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
}   // namespace f4m_1410ea520

// @f4 0x1410ea5a0
// CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::`scalar deleting destructor'
namespace f4m_1410ea5b0 {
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

// CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>.  src: RTTI
struct CombatPathT_Path_RequestGeneric_GoalPolicyAvoidThreat_SearchPolicyStandard_DestinationNone {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x28];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@6B@
extern const void* const DAT_142d685b8[];
void CombatPath_Fail(CombatPathT_Path_RequestGeneric_GoalPolicyAvoidThreat_SearchPolicyStandard_DestinationNone* path);
void CombatPath_dtor(CombatPathT_Path_RequestGeneric_GoalPolicyAvoidThreat_SearchPolicyStandard_DestinationNone* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_Path_RequestGeneric_GoalPolicyAvoidThreat_SearchPolicyStandard_DestinationNone* CombatPathT_Path_RequestGeneric_GoalPolicyAvoidThreat_SearchPolicyStandard_DestinationNone_ScalarDeletingDestructor(CombatPathT_Path_RequestGeneric_GoalPolicyAvoidThreat_SearchPolicyStandard_DestinationNone* path, uint32_t flags)
{
    path->vtable = DAT_142d685b8;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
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
}   // namespace f4m_1410ea5b0

// @f4 0x1410ea630
// CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>::`scalar deleting destructor'
namespace f4m_1410ea640 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatPathingGoalPolicyAvoidThreat;

class CombatPathingSearchPolicyStandard;

template <class T0, class T1> class CombatPathingRequestGeneric;

void CombatPathingRequest_dtor(CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>* object);  // CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>'s destructor

// src: RTTI (slot 0 of CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>'s vtable, .?AV?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyAvoidThreat@@VCombatPathingSearchPolicyStandard@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>* object, unsigned int flags)
{
    CombatPathingRequest_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410ea640

// @f4 0x1410ea690
// CombatBehaviorAvoidThreat::`scalar deleting destructor'
namespace f4m_1410ea6a0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object4* m0; // +0x0
    Object3* m8; // +0x8
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void vf1(int);
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0(int);
    int m8; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorAvoidThreat_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->m10 != 0)
    {
        Object2* value = apArg1->m10;
        long count0 = _InterlockedDecrement((long*)&apArg1->m10->m8);
        if (count0 == 0)
        {
            value->vf1(apArg2);
        }
    }
    if (apArg1->m8 != 0)
    {
        Object3* value2 = apArg1->m8;
        if (_InterlockedDecrement((long*)&apArg1->m8->m8) == 0)
        {
            value2->vf0(1);
        }
    }
    if (apArg1->m0 != 0)
    {
        Object4* value3 = apArg1->m0;
        if (_InterlockedDecrement((long*)&apArg1->m0->m8) == 0)
        {
            value3->vf1();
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
}   // namespace f4m_1410ea6a0

// @f4 0x1410ea730
// CombatBehaviorAvoidThreatCover::`scalar deleting destructor'
namespace f4m_1410ea740 {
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
    virtual void vf0(int);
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

void* CombatBehaviorAvoidThreatCover_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->m8 != 0)
    {
        Object2* value = apArg1->m8;
        long count0 = _InterlockedDecrement((long*)&apArg1->m8->m8);
        if (count0 == 0)
        {
            value->vf0(1);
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
}   // namespace f4m_1410ea740

// @f4 0x1410ea7c0
// CombatBehaviorContextAvoidThreat::`scalar deleting destructor'
namespace f4m_1410ea7d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorContextAvoidThreat_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorContextAvoidThreat_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    CombatBehaviorContextAvoidThreat_dtor(apArg1, apArg2);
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
}   // namespace f4m_1410ea7d0

// @f4 0x1410ea820
// CombatBehaviorDodgeThreat::`scalar deleting destructor'
namespace f4m_1410ea830 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object4* m0; // +0x0
    Object3* m8; // +0x8
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void vf1(int);
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0(int);
    int m8; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorDodgeThreat_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->m10 != 0)
    {
        Object2* value = apArg1->m10;
        long count0 = _InterlockedDecrement((long*)&apArg1->m10->m8);
        if (count0 == 0)
        {
            value->vf1(apArg2);
        }
    }
    if (apArg1->m8 != 0)
    {
        Object3* value2 = apArg1->m8;
        if (_InterlockedDecrement((long*)&apArg1->m8->m8) == 0)
        {
            value2->vf0(1);
        }
    }
    if (apArg1->m0 != 0)
    {
        Object4* value3 = apArg1->m0;
        if (_InterlockedDecrement((long*)&apArg1->m0->m8) == 0)
        {
            value3->vf1();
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
}   // namespace f4m_1410ea830

// @f4 0x1410ea8c0
// CombatBehaviorEvadeThreat::`scalar deleting destructor'
namespace f4m_1410ea8d0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object4* m0; // +0x0
    Object3* m8; // +0x8
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void vf1(int);
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0(int);
    int m8; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorEvadeThreat_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->m10 != 0)
    {
        Object2* value = apArg1->m10;
        long count0 = _InterlockedDecrement((long*)&apArg1->m10->m8);
        if (count0 == 0)
        {
            value->vf1(apArg2);
        }
    }
    if (apArg1->m8 != 0)
    {
        Object3* value2 = apArg1->m8;
        if (_InterlockedDecrement((long*)&apArg1->m8->m8) == 0)
        {
            value2->vf0(1);
        }
    }
    if (apArg1->m0 != 0)
    {
        Object4* value3 = apArg1->m0;
        if (_InterlockedDecrement((long*)&apArg1->m0->m8) == 0)
        {
            value3->vf1();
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
}   // namespace f4m_1410ea8d0

// @f4 0x1410ea960
// CombatBehaviorResetResource::`scalar deleting destructor'
namespace f4m_1410ea970 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct RefCounted {
    virtual void Destroy();
    virtual void DeleteThis();
    uint32_t refCount;
};

struct Holder {
    RefCounted* object;
};

// Releases the held object, then frees the holder when the low flag bit is set.
Holder* CombatBehaviorResetResource_scalar_deleting_destructor(Holder* holder, uint32_t flags)
{
    RefCounted* object = holder->object;
    if (object) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0)
            object->DeleteThis();
    }

    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, holder, 0);
    }

    return holder;
}
}   // namespace f4m_1410ea970

// @f4 0x1410ea9d0
// CombatBehaviorContext<CombatBehaviorContextAvoidThreat>::Abort   combatbehaviorcontext.inl:23
namespace f4m_1410ea9e0 {
// src: PC_PDB_2019 0x1410ea9e0
class CombatBehaviorContextAvoidThreat;
template<class Context> class CombatBehaviorContext {
public:
    void Abort();
    void Fail();
};
struct CombatState {
    char behaviorData[0x148];
    unsigned state;
    unsigned previousState;
    unsigned flags;
    char contextData[12];
    CombatState* parent;
};
extern __declspec(thread) CombatState* CombatBehaviorController_pCurrentThread;
template<> void CombatBehaviorContext<CombatBehaviorContextAvoidThreat>::Abort() {
    CombatState* current = CombatBehaviorController_pCurrentThread;
    if (current->state == 2 && (static_cast<unsigned char>(current->flags >> 3) & 1) &&
        (!current->parent || current->parent->state != 2)) {
        current->state = 0;
        current->flags &= ~8u;
    }
    Fail();
}
}   // namespace f4m_1410ea9e0

// @f4 0x1410eaa40
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextAvoidThreat>::Abort   combatbehaviortreenode.inl:287
namespace f4m_1410eaa50 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1410eaa50 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorContext_Abort(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1410eaa50 {
    void CombatBehaviorTreeCreateContextNode_Abort(BehaviorThread1410eaa50* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1410eaa50::CombatBehaviorTreeCreateContextNode_Abort(BehaviorThread1410eaa50* thread)
{
    CombatBehaviorContext_Abort(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1410eaa50

// @f4 0x1410eaa50
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorImmediateFallbackSelector<NextChildSelector> >::Abort   combatbehaviortreenode.inl:48
namespace f4m_1410eaa60 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class NextChildSelector;

template <class T> class CombatBehaviorImmediateFallbackSelector;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorImmediateFallbackSelector<NextChildSelector>>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorImmediateFallbackSelector<NextChildSelector>>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_1410eaa60

// @f4 0x1410eaa80
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForEvent<CombatNewThreatEvent> >::Abort   combatbehaviortreenode.inl:48
namespace f4m_1410eaa90 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatNewThreatEvent;

template <class T> class CombatBehaviorTreeNodeObjectBase;

template <class T> class CombatBehaviorWaitForEvent;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForEvent<CombatNewThreatEvent>>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForEvent<CombatNewThreatEvent>>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_1410eaa90

// @f4 0x1410eaab0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAvoidThreat>::Abort   combatbehaviortreenode.inl:48
namespace f4m_1410eaac0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorAvoidThreat;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorAvoidThreat>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAvoidThreat>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_1410eaac0

// @f4 0x1410eaae0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAvoidThreatCover>::Abort   combatbehaviortreenode.inl:48
namespace f4m_1410eaaf0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorAvoidThreatCover;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorAvoidThreatCover>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAvoidThreatCover>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_1410eaaf0

// @f4 0x1410eab10
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorDodgeThreat>::Abort   combatbehaviortreenode.inl:48
namespace f4m_1410eab20 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorDodgeThreat;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorDodgeThreat>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorDodgeThreat>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_1410eab20

// @f4 0x1410eab40
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorEvadeThreat>::Abort   combatbehaviortreenode.inl:48
namespace f4m_1410eab50 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorEvadeThreat;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorEvadeThreat>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorEvadeThreat>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_1410eab50

// @f4 0x1410eab70
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorResetResource>::Abort   combatbehaviortreenode.inl:48
namespace f4m_1410eab80 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorResetResource;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorResetResource>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorResetResource>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_1410eab80

// @f4 0x1410eaba0
// BSTSmartPointerIntrusiveRefCount<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard> >::Acquire   bstsmartpointer.h:416
namespace f4m_1410eabb0 {
extern "C" long _InterlockedIncrement(long volatile*);
struct Obj {
    char m_pad_0x0[0x8];
    long m_refs;
};

Obj* BSTSmartPointerIntrusiveRefCount_Acquire(Obj* self) { if (self) _InterlockedIncrement(&self->m_refs); return self; }
}   // namespace f4m_1410eabb0

// @f4 0x1410eb320
// CombatNavmeshSearchT<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::AddStartNode   combatpathbuilder.inl:219
namespace f4m_1410eb330 {
// CombatNavmeshSearchT<CombatPathingGoalPolicyAvoidThreat,
//                      CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::AddStartNode
// Game/AI/Combat/CombatBehaviorAvoidThreat.cpp
//
// The start node is built in `node` and handed to AddNode as a by-value copy (an inline helper taking the
// node by value). That keeps `node` itself unexposed, so the key's triangle read after the virtual
// QNavmeshID call comes from a register, and the copy is what lands on the stack before the call.

template <class T>
class NiPointer
{
public:
    T* m_pObject;  // +0x00

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
};

template <class T>
class BSTSmartPointer
{
public:
    T* pPtr;  // +0x00

    T* operator->() const { return pPtr; }
};

class BSNavmesh
{
public:
    virtual ~BSNavmesh();
    virtual unsigned int QNavmeshID() const = 0;  // slot 1
};

struct BSFastNavmeshTriHandle
{
    BSNavmesh* pNavmesh;        // +0x00
    unsigned short iTriangle;   // +0x08

    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& arHandle) : pNavmesh(arHandle.pNavmesh), iTriangle(arHandle.iTriangle) {}

    unsigned int QKey() const { return (pNavmesh->QNavmeshID() << 16) | iTriangle; }
};

struct BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle
{
    NiPoint3 Location;  // +0x10
};

struct BSFastNavmeshEdgeHandle : public BSFastNavmeshTriHandle
{
    int iEdge;  // +0x10
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation
{
public:
    enum { FLAG_PREFERRED = 4 };

    float fDistance;            // +0x20
    unsigned short usUserData;  // +0x24
    unsigned char ucGoalIndex;  // +0x26
    unsigned char ucFlags;      // +0x27

    CombatNavmeshSearchNode() {}
    CombatNavmeshSearchNode(const BSFastNavmeshTriLocation& arLocation, bool abPreferred)
        : BSFastNavmeshTriLocation(arLocation), fDistance(0.0f), usUserData(0), ucGoalIndex(0),
          ucFlags(abPreferred ? FLAG_PREFERRED : 0)
    {
    }
};

template <class NODE, class LINK>
class AStarNode;

class CombatPathingSearchArea
{
public:
    bool CheckPreferredLocation(const NiPoint3& arLocation, float afRadius) const;
};

class CombatPathingRequest
{
public:
    unsigned int uiRefCount;                           // +0x00
    unsigned int uiRequestID;                          // +0x04
    NiPoint3 kStartLocations[15];                      // +0x08
    float fActorHeight;                                // +0xBC
    float fRadius;                                     // +0xC0 (ActorAttributes.fRadius)
    NiPoint3 kGoalLocations[12];                       // +0xC4
    unsigned int uiFlags;                              // +0x154
    NiPointer<CombatPathingSearchArea> spSearchArea;   // +0x158
};

template <class NODE, class LINK, int SIZE>
class AStarSearch
{
public:
    virtual ~AStarSearch();

    AStarNode<NODE, LINK>* AddNode(unsigned __int64 auiKey, const NODE& arNode, float afCost, float afHeuristic);

    AStarNode<NODE, LINK>* AddStartNodeCopy(unsigned __int64 auiKey, NODE aNode, float afCost, float afHeuristic)
    {
        AStarNode<NODE, LINK>* pNode = AddNode(auiKey, aNode, afCost, afHeuristic);
        if (!pStartAStarNode)
            pStartAStarNode = pNode;
        return pNode;
    }

    void* apOpenList[35];                       // +0x008
    AStarNode<NODE, LINK>* pStartAStarNode;     // +0x120
    AStarNode<NODE, LINK>* pGoalAStarNode;      // +0x128
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>
{
public:
    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddStartNode(
        const BSFastNavmeshTriLocation& arStartNode, float afCost) = 0;

    bool IsPreferredLocation(const NiPoint3& arLocation) const
    {
        CombatPathingSearchArea* pSearchArea = spRequest->spSearchArea;
        return pSearchArea && pSearchArea->CheckPreferredLocation(arLocation, spRequest->fRadius);
    }

    void* apSearchData[8];                                // +0x130
    BSTSmartPointer<CombatPathingRequest> spRequest;      // +0x170
    void* apSearchState[11];                              // +0x178
};

class CombatPathingGoalPolicyAvoidThreat
{
public:
    float GetHeuristic(const CombatNavmeshSearchNode& arNode) const { return 0.0f; }

    void* pSearch;                // +0x00
    NiPoint3 kValidLocation;      // +0x08
    float fValidDistance;         // +0x14
};

class CombatPathingSearchPolicyStandard
{
public:
    unsigned int GetNodeKey(const CombatNavmeshSearchNode& arNode) const { return arNode.QKey(); }

    void* pSearch;    // +0x00
    float fCostMult;  // +0x08
};

template <class POLICY>
class CombatPathingSearchPolicyTunnel : public POLICY
{
public:
    float fTunnelCost;  // +0x0C
    bool bTunneled;     // +0x10
};

template <class GOAL_POLICY, class SEARCH_POLICY>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GOAL_POLICY, public SEARCH_POLICY
{
public:
    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddStartNode(
        const BSFastNavmeshTriLocation& arStartNode, float afCost);
};

// src: PC_PDB_2019 0x1410eb330
template <>
AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>*
CombatNavmeshSearchT<CombatPathingGoalPolicyAvoidThreat,
                     CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::AddStartNode(
    const BSFastNavmeshTriLocation& arStartNode, float afCost)
{
    CombatNavmeshSearchNode node(arStartNode, IsPreferredLocation(arStartNode.Location));
    return AddStartNodeCopy(GetNodeKey(node), node, afCost, GetHeuristic(node));
}
}   // namespace f4m_1410eb330

// @f4 0x1410eb420
// CombatNavmeshSearchT<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>::AddStartNode   combatpathbuilder.inl:219
namespace f4m_1410eb430 {
// CombatNavmeshSearchT<CombatPathingGoalPolicyAvoidThreat,
//                      CombatPathingSearchPolicyStandard>::AddStartNode
// Game/AI/Combat/CombatBehaviorAvoidThreat.cpp
//
// The start node is built in `node` and handed to AddNode as a by-value copy (an inline helper taking the
// node by value). That keeps `node` itself unexposed, so the key's triangle read after the virtual
// QNavmeshID call comes from a register, and the copy is what lands on the stack before the call.

template <class T>
class NiPointer
{
public:
    T* m_pObject;  // +0x00

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
};

template <class T>
class BSTSmartPointer
{
public:
    T* pPtr;  // +0x00

    T* operator->() const { return pPtr; }
};

class BSNavmesh
{
public:
    virtual ~BSNavmesh();
    virtual unsigned int QNavmeshID() const = 0;  // slot 1
};

struct BSFastNavmeshTriHandle
{
    BSNavmesh* pNavmesh;        // +0x00
    unsigned short iTriangle;   // +0x08

    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& arHandle) : pNavmesh(arHandle.pNavmesh), iTriangle(arHandle.iTriangle) {}

    unsigned int QKey() const { return (pNavmesh->QNavmeshID() << 16) | iTriangle; }
};

struct BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle
{
    NiPoint3 Location;  // +0x10
};

struct BSFastNavmeshEdgeHandle : public BSFastNavmeshTriHandle
{
    int iEdge;  // +0x10
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation
{
public:
    enum { FLAG_PREFERRED = 4 };

    float fDistance;            // +0x20
    unsigned short usUserData;  // +0x24
    unsigned char ucGoalIndex;  // +0x26
    unsigned char ucFlags;      // +0x27

    CombatNavmeshSearchNode() {}
    CombatNavmeshSearchNode(const BSFastNavmeshTriLocation& arLocation, bool abPreferred)
        : BSFastNavmeshTriLocation(arLocation), fDistance(0.0f), usUserData(0), ucGoalIndex(0),
          ucFlags(abPreferred ? FLAG_PREFERRED : 0)
    {
    }
};

template <class NODE, class LINK>
class AStarNode;

class CombatPathingSearchArea
{
public:
    bool CheckPreferredLocation(const NiPoint3& arLocation, float afRadius) const;
};

class CombatPathingRequest
{
public:
    unsigned int uiRefCount;                           // +0x00
    unsigned int uiRequestID;                          // +0x04
    NiPoint3 kStartLocations[15];                      // +0x08
    float fActorHeight;                                // +0xBC
    float fRadius;                                     // +0xC0 (ActorAttributes.fRadius)
    NiPoint3 kGoalLocations[12];                       // +0xC4
    unsigned int uiFlags;                              // +0x154
    NiPointer<CombatPathingSearchArea> spSearchArea;   // +0x158
};

template <class NODE, class LINK, int SIZE>
class AStarSearch
{
public:
    virtual ~AStarSearch();

    AStarNode<NODE, LINK>* AddNode(unsigned __int64 auiKey, const NODE& arNode, float afCost, float afHeuristic);

    AStarNode<NODE, LINK>* AddStartNodeCopy(unsigned __int64 auiKey, NODE aNode, float afCost, float afHeuristic)
    {
        AStarNode<NODE, LINK>* pNode = AddNode(auiKey, aNode, afCost, afHeuristic);
        if (!pStartAStarNode)
            pStartAStarNode = pNode;
        return pNode;
    }

    void* apOpenList[35];                       // +0x008
    AStarNode<NODE, LINK>* pStartAStarNode;     // +0x120
    AStarNode<NODE, LINK>* pGoalAStarNode;      // +0x128
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>
{
public:
    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddStartNode(
        const BSFastNavmeshTriLocation& arStartNode, float afCost) = 0;

    bool IsPreferredLocation(const NiPoint3& arLocation) const
    {
        CombatPathingSearchArea* pSearchArea = spRequest->spSearchArea;
        return pSearchArea && pSearchArea->CheckPreferredLocation(arLocation, spRequest->fRadius);
    }

    void* apSearchData[8];                                // +0x130
    BSTSmartPointer<CombatPathingRequest> spRequest;      // +0x170
    void* apSearchState[11];                              // +0x178
};

class CombatPathingGoalPolicyAvoidThreat
{
public:
    float GetHeuristic(const CombatNavmeshSearchNode& arNode) const { return 0.0f; }

    void* pSearch;                // +0x00
    NiPoint3 kValidLocation;      // +0x08
    float fValidDistance;         // +0x14
};

class CombatPathingSearchPolicyStandard
{
public:
    unsigned int GetNodeKey(const CombatNavmeshSearchNode& arNode) const { return arNode.QKey(); }

    void* pSearch;    // +0x00
    float fCostMult;  // +0x08
};

template <class GOAL_POLICY, class SEARCH_POLICY>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GOAL_POLICY, public SEARCH_POLICY
{
public:
    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddStartNode(
        const BSFastNavmeshTriLocation& arStartNode, float afCost);
};

// src: PC_PDB_2019 0x1410eb430
template <>
AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>*
CombatNavmeshSearchT<CombatPathingGoalPolicyAvoidThreat,
                     CombatPathingSearchPolicyStandard>::AddStartNode(
    const BSFastNavmeshTriLocation& arStartNode, float afCost)
{
    CombatNavmeshSearchNode node(arStartNode, IsPreferredLocation(arStartNode.Location));
    return AddStartNodeCopy(GetNodeKey(node), node, afCost, GetHeuristic(node));
}
}   // namespace f4m_1410eb430

// @f4 0x1410eb520
// CombatNavmeshSearchT<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::AddStartNodes   combatpathbuilder.inl:229
namespace f4m_1410eb530 {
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
}   // namespace f4m_1410eb530

// @f4 0x1410eb580
// CombatNavmeshSearchT<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>::AddStartNodes   combatpathbuilder.inl:229
namespace f4m_1410eb590 {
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
}   // namespace f4m_1410eb590

// @f4 0x1410eb860
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::BuildPath   combatpath.h:273
namespace f4m_1410eb870 {
// src: reasoned name

void* CombatPathRequest_Build(void*, void*);

void* CombatPathT_BuildPath(char* rcx)
{
    return CombatPathRequest_Build(rcx + 208, rcx);
}
}   // namespace f4m_1410eb870

// @f4 0x1410eb870
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::BuildPath   combatpath.h:273
namespace f4m_1410eb880 {
// src: reasoned name

void* CombatPathRequest_Build(void*, void*);

void* CombatPathT_BuildPath_2(char* rcx)
{
    return CombatPathRequest_Build(rcx + 152, rcx);
}
}   // namespace f4m_1410eb880

// @f4 0x1410eb880
// CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::BuildPath   combatpath.h:273
namespace f4m_1410eb890 {
// src: reasoned name

void* CombatPathRequest_Build(void*, void*);

void* CombatPathT_BuildPath_3(char* rcx)
{
    return CombatPathRequest_Build(rcx + 120, rcx);
}
}   // namespace f4m_1410eb890

// @f4 0x1410eb890
// CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::BuildPath   combatpath.h:273
namespace f4m_1410eb8a0 {
// src: reasoned name

void* CombatPathRequest_Build(void*, void*);

void* CombatPathT_BuildPath_4(char* rcx)
{
    return CombatPathRequest_Build(rcx + 64, rcx);
}
}   // namespace f4m_1410eb8a0

// @f4 0x1410eb8a0
// CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard> >::CloneRequest   combatpath.h:295
namespace f4m_1410eb8b0 {
// CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard> >::CloneRequest
// src: PC_PDB_2019 0x1410eb8b0

// MemoryManager::Instance cbuffer and init fence.  // src: PDB 1.10.155
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

extern "C" {
void MemoryManager_UpdateInitState(void* cbuffer, unsigned int* uiinitFence);                      // MemoryManager::UpdateInitState
void* MemoryManager_Allocate(void* cbuffer, unsigned int size, void* alignment, bool zero); // MemoryManager::Allocate
}

class CombatNavmeshSearch;

// Goal policy data of the avoid-threat request.  // src: PDB 1.10.155
class CombatPathingGoalPolicyAvoidThreat
{
public:
    CombatPathingGoalPolicyAvoidThreat() throw() : pSearch(nullptr) {}

    CombatNavmeshSearch* pSearch;  // 0x00
    float fCurrentThreatScore;     // 0x08
    float fActorHealth;            // 0x0c
};

// Search policy data of the standard search.  // src: PDB 1.10.155
class CombatPathingSearchPolicyStandard
{
public:
    CombatPathingSearchPolicyStandard() throw()
        : pSearch(nullptr), pRequest(nullptr), uiSearchFlags(0x10000), bCanFloat(false) {}

    CombatNavmeshSearch* pSearch;  // 0x00
    void* pRequest;                // 0x08
    unsigned int uiSearchFlags;    // 0x10
    bool bCanFloat;                // 0x14
};

// Pathing request base: refcounted and polymorphic.  // src: PDB 1.10.155
class CombatPathingRequest
{
public:
    CombatPathingRequest() throw();
    virtual ~CombatPathingRequest();
    virtual unsigned int GetType();
    virtual void CopyTo(CombatPathingRequest* other);

    volatile long m_uiRefCount;  // 0x008
    char payload[0x15c];         // 0x00c (BSPathingRequest payload)
};

// Playable request for one goal/search policy pair.  // src: PDB 1.10.155
template <class GoalData, class SearchData>
class CombatPathingRequestGeneric : public CombatPathingRequest
{
public:
    CombatPathingRequestGeneric() throw() : Goal(), Search() {}

    virtual void CopyTo(CombatPathingRequest* other);

    GoalData Goal;      // 0x168
    SearchData Search;  // 0x178
};

typedef CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard> AvoidThreatRequest;

// Holder whose only member is the BSTSmartPointer to the request.  // src: PDB 1.10.155
template <class T>
class CombatPathRequest
{
public:
    T* spRequest;  // 0x00
};

typedef CombatPathRequest<AvoidThreatRequest> AvoidThreatRequestHolder;

// BSTSmartPointer assign: attach the new pointer, release the old one.  // src: CommonLibF4
static void AssignSlot(AvoidThreatRequest** slot, AvoidThreatRequest* copy)
{
    AvoidThreatRequest* oldPtr = *slot;
    if (copy != oldPtr) {
        if (copy)
            _InterlockedIncrement(&copy->m_uiRefCount);
        *slot = copy;
        if (oldPtr != nullptr) {
            if (_InterlockedDecrement(&oldPtr->m_uiRefCount) == 0)
                delete oldPtr;
        }
    }
}

AvoidThreatRequest* CombatPathRequest_CloneRequest(AvoidThreatRequestHolder* self)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

    AvoidThreatRequest* copy = new (MemoryManager_Allocate(DAT_1438cc980, 0x190u, nullptr, false)) AvoidThreatRequest;

    self->spRequest->CopyTo(copy);
    AssignSlot(&self->spRequest, copy);
    return self->spRequest;
}
}   // namespace f4m_1410eb8b0

// @f4 0x1410eb9a0
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::CloneRequest   combatpath.h:277
namespace f4m_1410eb9b0 {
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
}   // namespace f4m_1410eb9b0

// @f4 0x1410eb9b0
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::CloneRequest   combatpath.h:277
namespace f4m_1410eb9c0 {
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
}   // namespace f4m_1410eb9c0

// @f4 0x1410eb9c0
// CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::CloneRequest   combatpath.h:277
namespace f4m_1410eb9d0 {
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
}   // namespace f4m_1410eb9d0

// @f4 0x1410eb9d0
// CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::CloneRequest   combatpath.h:277
namespace f4m_1410eb9e0 {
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
}   // namespace f4m_1410eb9e0

// @f4 0x1410eb9e0
// CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>::CopyTo   combatpathingrequestgeneric.inl:14
namespace f4m_1410eb9f0 {
// CombatPathingRequest_CopyTo: helper invoked before the fields are copied.
void CombatPathingRequest_CopyTo(void* arg1, void* arg2);

// CombatPathingRequestGeneric: only the fields touched by this function are modelled.
// src: RTTI (class key from the owner of virtual slot 2)
struct CombatPathingRequestGeneric {
    uint64_t field00;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint64_t field30;
    uint64_t field38;
    uint64_t field40;
    uint64_t field48;
    uint64_t field50;
    uint64_t field58;
    uint64_t field60;
    uint64_t field68;
    uint64_t field70;
    uint64_t field78;
    uint64_t field80;
    uint64_t field88;
    uint64_t field90;
    uint64_t field98;
    uint64_t fieldA0;
    uint64_t fieldA8;
    uint64_t fieldB0;
    uint64_t fieldB8;
    uint64_t fieldC0;
    uint64_t fieldC8;
    uint64_t fieldD0;
    uint64_t fieldD8;
    uint64_t fieldE0;
    uint64_t fieldE8;
    uint64_t fieldF0;
    uint64_t fieldF8;
    uint64_t field100;
    uint64_t field108;
    uint64_t field110;
    uint64_t field118;
    uint64_t field120;
    uint64_t field128;
    uint64_t field130;
    uint64_t field138;
    uint64_t field140;
    uint64_t field148;
    uint64_t field150;
    uint64_t field158;
    uint64_t field160;
    uint64_t field168;
    uint64_t field170;
    uint64_t field178;
    uint64_t field180;
    uint64_t field188;
};

// CombatPathingRequestGeneric_CopyTo: virtual function slot 2 of the generic combat pathing request with the
// avoid-threat goal policy and the standard search policy (src: RTTI).
void CombatPathingRequestGeneric_CopyTo(CombatPathingRequestGeneric* self, CombatPathingRequestGeneric* out)
{
    CombatPathingRequest_CopyTo(self, out);
    out->field168 = self->field168;
    out->field170 = self->field170;
    out->field178 = self->field178;
    out->field180 = self->field180;
    out->field188 = self->field188;
}
}   // namespace f4m_1410eb9f0

// @f4 0x1410ebb70
// BSTDerivedCreator<CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>,CombatObjectBase>::Create   bstcreatefactory.h:110
namespace f4m_1410ebb80 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

class CombatObjectBase
{
};

class CombatCoveredPath
{
};

class CombatPathingGoalPolicyAvoidThreat
{
};

class CombatPathingSearchPolicyStandard
{
};

template <class GoalPolicy, class SearchPolicy>
class CombatPathRequestGeneric
{
public:
    CombatPathRequestGeneric() throw() : mode(0), searchType(1), done(0) {}

    uint16_t mode;
    uint16_t searchType;
    uint8_t done;
};

class CombatPathDestinationNone
{
};

class CombatPathBase_FUN_1408ab420
{
public:
    CombatPathBase_FUN_1408ab420() throw();
    virtual void Dummy0();

    char pad08[0x78 - 8];
};

class __declspec(novtable) CoveredPathData : public CombatPathBase_FUN_1408ab420
{
public:
    CoveredPathData() throw() : field78(0), field80(0), field90(0), field98(0) {}

    void* field78;
    void* field80;
    char pad88[8];
    void* field90;
    void* field98;
};

template <class Path, class Request, class Destination>
class CombatPathT : public CoveredPathData, public Request
{
public:
    CombatPathT() throw() {}

    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }

    virtual void Dummy();
};

typedef CombatPathT<CombatCoveredPath,
                    CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>,
                    CombatPathDestinationNone> CoveredPath_1410ebb80;

template <class Derived, class Base>
struct BSTDerivedCreator
{
    virtual void Dummy0();
    Base* BSTDerivedCreator_Create();
};

template <>
CombatObjectBase* BSTDerivedCreator<CoveredPath_1410ebb80, CombatObjectBase>::BSTDerivedCreator_Create()
{
    return (CombatObjectBase*)new CoveredPath_1410ebb80();
}
}   // namespace f4m_1410ebb80

// @f4 0x1410ebc00
// BSTDerivedCreator<CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>,CombatObjectBase>::Create   bstcreatefactory.h:110
namespace f4m_1410ebc10 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);

extern long NiRefObject_ms_uiObjects;

class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();
    virtual void DeleteThis();
    unsigned refCount;
};

class CombatObjectBase : public NiRefObject {
public:
    virtual ~CombatObjectBase();
};

class CombatObjectSaveLoadManager;
class BGSSaveGameBuffer;
class BGSLoadGameBuffer;
template<class T, class Manager, class Save, class Load>
class CombatObjectT : public CombatObjectBase {};
class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {};

struct AITimer {
    float fStartTime, fTargetTime;
    AITimer() : fStartTime(-FLT_MAX), fTargetTime(-FLT_MAX) {}
};

template<class T>
class NiPointer {
    T* ptr;
public:
    NiPointer() : ptr(nullptr) {}
};
class CombatPathController;
class CombatPath : public CombatObject {
    unsigned hActor, eState, eLastState, eSpeed;
    AITimer RetryTimer, WaitTimer;
    NiPointer<CombatPathController> spPathController;
    unsigned Flags;
public:
    CombatPath() : hActor(0), Flags(0) {}
};

class CombatPathingRequest;
class CombatPathingGoalPolicyAvoidThreat {
    CombatPathingRequest* pRequest;
    float fCurrentThreatScore, fActorHealth;
public:
    CombatPathingGoalPolicyAvoidThreat() : pRequest(nullptr) {}
};
class CombatPathingSearchPolicyStandard {
public:
    CombatPathingSearchPolicyStandard()
        : pState(0), pRequest(0), bBackwardSearch(false), bLargeActor(false),
          bCanWalk(true), bCanSwim(false), bCanFloat(false) {}
    void* pState;
    CombatPathingRequest* pRequest;
    bool bBackwardSearch, bLargeActor, bCanWalk, bCanSwim, bCanFloat;
};

template<class Goal, class Search>
class CombatPathRequestGeneric {
    CombatPathingRequest* pRequest;
    Goal GoalData;
    Search SearchData;
public:
    CombatPathRequestGeneric() : pRequest(nullptr) {}
};
class CombatPathDestinationNone {};

template<class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination {
public:
    virtual ~CombatPathT();
};
typedef CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone> AvoidThreatPath;

template<class Base>
class IBSTCreator {
public:
    virtual ~IBSTCreator();
    virtual Base* Create() const = 0;
};

template<class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template<>
// src: PC_PDB_2019 0x1410ebc10
CombatObjectBase* BSTDerivedCreator<AvoidThreatPath, CombatObjectBase>::Create() const {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    void* storage = MemoryManager_Allocate(&DAT_1438cc980, sizeof(AvoidThreatPath), 0, false);
    return new (storage) AvoidThreatPath;
}
}   // namespace f4m_1410ebc10

// @f4 0x1410ebcb0
// BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,BSPathingRequest>::Create   bstcreatefactory.h:110
namespace f4m_1410ebcc0 {
struct MemoryManager;
struct PathingTarget;
struct ThreatData;

struct AvoidThreatRequest
{
    const void* dispatch;
    std::aligned_storage<0x160, 8>::type baseRequest;
    PathingTarget* target;
    uint64_t goalConfiguration;
    ThreatData* threats;
    struct SearchState
    {
        void* context;
        uint32_t flags;
        bool hasGoal;

        void Initialize()
        {
            context = nullptr;
            hasGoal = false;
            flags = 0x10000;
        }
    };
    SearchState search;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* const DAT_142d68518[];

void MemoryManager_UpdateInitState(MemoryManager*, int32_t* state);
void* MemoryManager_Allocate(MemoryManager*, size_t bytes, uint32_t alignment, bool aligned);
void CombatPathingRequest_ctor(AvoidThreatRequest* request);

AvoidThreatRequest* BSTDerivedCreator_Create_2()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    AvoidThreatRequest* request = static_cast<AvoidThreatRequest*>(
        MemoryManager_Allocate(&DAT_1438cc980, sizeof(AvoidThreatRequest), 0, false));
    if (request)
    {
        CombatPathingRequest_ctor(request);
        request->dispatch = DAT_142d68518;
        request->target = nullptr;
        request->threats = nullptr;
        request->search.Initialize();
        return request;
    }
    return nullptr;
}
}   // namespace f4m_1410ebcc0

// @f4 0x1410ebd40
// CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>::CreateBuilder   combatpathingrequestgeneric.h:63
namespace f4m_1410ebd50 {
class CombatPathBuilder;
class BSPathingSolution;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCountPolicy> class BSTSmartPointer;
typedef BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> PathingSolutionPtr;

class CombatPathingGoalPolicyAvoidThreat;
class CombatPathingSearchPolicyStandard;

template <class GoalPolicy, class SearchPolicy> class CombatPathingRequestGeneric {
public:
    virtual CombatPathBuilder* CreateBuilder(const PathingSolutionPtr& solution);
};

typedef CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard> Request;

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

// src: PC_PDB_2019 0x1410ebd50
template <>
CombatPathBuilder* CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>::CreateBuilder(
    const PathingSolutionPtr& solution)
{
    const BuilderFlags& flags = *reinterpret_cast<const BuilderFlags*>(reinterpret_cast<const char*>(this) + 0x144);
    bool standard = flags.useStandardGoal();
    if (standard && !flags.finishedBuilding())
        standard = false;
    if (standard)
        return CombatPathBuilderUtilities_CreateBuilder(this, solution);
    return CombatPathBuilderUtilities::CreateBuilder<Request, CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>(this, solution);
}
}   // namespace f4m_1410ebd50

// @f4 0x1410ebd60
// CombatPathBuilderT<CombatPathBuilderOpen,CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>::CreateNavmeshSearch   combatpathbuilder.inl:162
namespace f4m_1410ebd70 {
// CombatPathBuilderT, virtual slot 6: makes the navmesh search for this
// builder. Mode 0 makes the plain search; modes 1-3 make the tunnel search.

extern int DAT_1438cce00;
extern char DAT_1438cc980;
// vtable of CombatNavmeshSearchTunnel<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>
extern char DAT_142d69178;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Owner_FUN_1410ebd70
{
    char pad[0x144];
    int flags;
};

struct PathBuilder_FUN_1410ebd70
{
    void* vtbl;
    Owner_FUN_1410ebd70* owner;
};

struct Search_FUN_1410ebd70
{
    void* vtbl;
};

void CombatNavmeshSearchT_ctor(void* memory, PathBuilder_FUN_1410ebd70* builder, Owner_FUN_1410ebd70** owner);
Search_FUN_1410ebd70* CombatNavmeshSearchT_ctor_2(void* memory, PathBuilder_FUN_1410ebd70* builder, Owner_FUN_1410ebd70** owner);

Search_FUN_1410ebd70* CombatPathBuilderT_CreateNavmeshSearch(PathBuilder_FUN_1410ebd70* self)
{
    switch ((self->owner->flags >> 30) & 3)
    {
    case 0:
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x1f8, 0, false);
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
            Search_FUN_1410ebd70* search = (Search_FUN_1410ebd70*)MemoryManager_Allocate(&DAT_1438cc980, 0x200, 0, false);
            if (search)
            {
                CombatNavmeshSearchT_ctor(search, self, &self->owner);
                search->vtbl = &DAT_142d69178;
                return search;
            }
            return 0;
        }
    }
    return 0;
}
}   // namespace f4m_1410ebd70

// @f4 0x1410ec540
// CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>::CreateRequest   combatpath.h:478
namespace f4m_1410ec550 {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void  MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state) throw();
void* MemoryManager_Allocate(MemoryManager* manager, uint64_t size, uint32_t alignment, bool aligned) throw();

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: reasoned (a reference-counted job object, deleting destructor in slot 0)
struct Job_1410ec550
{
    virtual void DeleteThis(uint32_t free); // slot 0

    volatile long refCount; // 0x08
};

Job_1410ec550* CombatPathingRequestGeneric_ctor(void* memory, void* settings, void* target); // constructs the job in place

// src: reasoned
struct Owner_1410ec550
{
    Job_1410ec550* CombatPathRequestGeneric_CreateRequest();

    Job_1410ec550* job;          // 0x00
    uint8_t        settings[0x10]; // 0x08
    uint8_t        target[0x10];   // 0x18
};

// Creates a new job from the owner's settings, makes it the current job and returns it.
Job_1410ec550* Owner_1410ec550::CombatPathRequestGeneric_CreateRequest()
{
    void* memory = MemoryManager_Allocate(&MemoryManager::GetSingleton(), 0x190, 0, false);
    Job_1410ec550* created = memory ? CombatPathingRequestGeneric_ctor(memory, settings, target) : NULL;
    Job_1410ec550* old = job;
    if (created != old)
    {
        if (created)
            _InterlockedIncrement(&created->refCount);
        job = created;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis(1);
    }
    return job;
}
}   // namespace f4m_1410ec550

// @f4 0x1410ec5d0
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::CreateRequest   combatpath.h:276
namespace f4m_1410ec5e0 {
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
}   // namespace f4m_1410ec5e0

// @f4 0x1410ec5e0
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::CreateRequest   combatpath.h:276
namespace f4m_1410ec5f0 {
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
}   // namespace f4m_1410ec5f0

// @f4 0x1410ec5f0
// CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::CreateRequest   combatpath.h:276
namespace f4m_1410ec600 {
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
}   // namespace f4m_1410ec600

// @f4 0x1410ec600
// CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::CreateRequest   combatpath.h:276
namespace f4m_1410ec610 {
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
}   // namespace f4m_1410ec610

// @f4 0x1410ec610
// CombatBehaviorStaticBlackboardBase<CombatBehaviorContextAvoidThreat,CombatBehaviorContextBase>::DeallocateBuffer   combatblackboard.inl:706
namespace f4m_1410ec620 {
// Does nothing (an empty override or callback).
void CombatBehaviorStaticBlackboardBase_DeallocateBuffer()
{
}
}   // namespace f4m_1410ec620

// @f4 0x1410ec620
// BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>,CombatObjec   bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_1410ec630 {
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
}   // namespace f4m_1410ec630
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1410ec640
// BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>,CombatObjectBase>:   bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_1410ec650 {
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
}   // namespace f4m_1410ec650
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1410ec660
// BSTDerivedCreator<CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>,CombatObjectBase>::Destroy   bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_1410ec670 {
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
}   // namespace f4m_1410ec670
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1410ec680
// BSTDerivedCreator<CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>,CombatObjectBase>::Destroy   bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_1410ec690 {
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
}   // namespace f4m_1410ec690
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1410ec6a0
// BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,BSPathingRequest>::Destroy   bstcreatefactory.h:111
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
namespace f4m_1410ec6b0 {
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
}   // namespace f4m_1410ec6b0
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x1410ec6c0
// CombatBehaviorContext<CombatBehaviorContextAvoidThreat>::Enter   combatbehaviorcontext.h:54
namespace f4m_1410ec6d0 {
// Does nothing (an empty override or callback).
void CombatBehaviorContext_Enter()
{
}
}   // namespace f4m_1410ec6d0

// @f4 0x1410ec6d0
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAvoidThreat,bool (__cdecl CombatBehaviorContextAvoidThreat::*)(void)const> > >::Enter   combatbehaviortreenode.inl:214
namespace f4m_1410ec6e0 {
typedef uint64_t code_t(...);


extern __declspec(thread) uint8_t CombatBehaviorController_pCurrentThread;
void CombatBehaviorThread_Ascend(int64_t a1);
void CombatBehaviorThread_Descend(int64_t a1,uint32_t a2);

void CombatBehaviorTreeConditionalNode_Enter(int64_t a1,int64_t a2)
{
  int64_t l1;
  int64_t *pl2;
  char c3;
  int64_t *pl4;
  
  l1 = *(int64_t *) ((int64_t)&CombatBehaviorController_pCurrentThread);
  pl2 = *(int64_t **)(l1 + 0x128);
  pl4 = pl2 + 3;
  if ((*(uint32_t *)(pl2 + 2) & 0x80000000) == 0) {
    pl4 = (int64_t *)(*(int64_t **)(l1 + 0x128))[3];
  }
  c3 = (char)((**(code_t **)(a1 + 0x28)) ((uint64_t)*(uint32_t *)(pl4 + (uint64_t)*(uint32_t *)(l1 + 0x130) * 2 + 1) + *(*(int64_t **)(l1 + 0x128))));
  if (c3 != '\0') {
    CombatBehaviorThread_Descend(a2,0);
    return;
  }
  if (*(char *)(a1 + 0x30) != '\0') {
    *(uint32_t *)(a2 + 0x148) = 1;
  }
  CombatBehaviorThread_Ascend(a2);
  return;
}
}   // namespace f4m_1410ec6e0

// @f4 0x1410ec830
// CombatBehaviorTreeNodeObject1<CombatBehaviorResetResource,BSFixedString>::Enter   combatbehaviortreenode.inl:107
namespace f4m_1410ec840 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned __int64 u0;
	char pad08[0x4];
	unsigned int uc;
	char pad10[0x110];
	unsigned int u120;
};

struct Member28_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x28];
	Member28_Object k28;
};

void CombatBehaviorStack_CheckBuffer(Arg1*, unsigned int);
void CombatBehaviorResetResource_ctor(unsigned __int64, void*);
void CombatBehaviorResetResource_Enter(unsigned __int64);

void CombatBehaviorTreeNodeObject1_Enter(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apArg1->uc + 8;
	CombatBehaviorStack_CheckBuffer(apArg1, v0);
	unsigned int v1 = apArg1->uc;
	apArg1->uc = v0;
	unsigned __int64 v2 = (unsigned __int64)v1 + apArg1->u0;
	if ((v2))
	{
	CombatBehaviorResetResource_ctor(v2, &apThis->k28);
	}
	CombatBehaviorResetResource_Enter((unsigned __int64)apArg1->u120 + apArg1->u0);
}
}   // namespace f4m_1410ec840

// @f4 0x1410ec890
// CombatBehaviorTreeNodeObject<CombatBehaviorImmediateFallbackSelector<NextChildSelector> >::Enter   combatbehaviortreenode.inl:95
namespace f4m_1410ec8a0 {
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

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::SetFailed(bool)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_SetFailed(bool failed);
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend(uint32_t child);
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

// The game time.  src: reasoned (a .data float read as "now" by several behaviors)
extern float AITimer_fTimer;

// Picks the next child.  src: modding community (Buffout 4 PDB)
class NextChildSelector {
};

// A selector that falls back to the next child at once.  src: RTTI (name); layout src: reasoned (0x10 bytes)
template <class Selector>
class CombatBehaviorImmediateFallbackSelector {
public:
    CombatBehaviorImmediateFallbackSelector() : child(-1), startTime(AITimer_fTimer), count(0) {}

    // CombatBehaviorFallbackSelector<NextChildSelector>::Enter(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorFallbackSelector_Enter();
    void Enter() { CombatBehaviorFallbackSelector_Enter(); }

    uint32_t unset;  // src: reasoned (not set by the constructor)
    uint32_t child;  // src: reasoned (-1: none)
    float startTime;  // src: reasoned (now)
    uint32_t count;  // src: reasoned (0)
};

// A tree node that keeps a behavior object on the thread's stack.  src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(CombatBehaviorThread* thread);
};

// Enters the node: makes its behavior object on top of the thread's stack and starts it.  src: modding community
// (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorImmediateFallbackSelector<NextChildSelector>>::Enter(CombatBehaviorThread* thread)
{
    new (thread->stack.Allocate(sizeof(CombatBehaviorImmediateFallbackSelector<NextChildSelector>))) CombatBehaviorImmediateFallbackSelector<NextChildSelector>;
    thread->GetObject<CombatBehaviorImmediateFallbackSelector<NextChildSelector>>()->Enter();
}
}   // namespace f4m_1410ec8a0

// @f4 0x1410ec8f0
// CombatBehaviorTreeNodeObject<CombatBehaviorWaitForEvent<CombatNewThreatEvent> >::Enter   combatbehaviortreenode.inl:95
namespace f4m_1410ec900 {
// Stand-in for the event waiter's sink member; its constructor is CombatBehaviorEventSink_ctor.
class EventSink_FUN_1410e7b80
{
public:
    EventSink_FUN_1410e7b80() throw();
};

// src: RTTI (CombatBehaviorTreeNodeObject<CombatBehaviorWaitForEvent<CombatNewThreatEvent>>, virtual slot 2)
struct WaitForEvent_1410ec900
{
    WaitForEvent_1410ec900() throw() : state(3) {}

    char tag;                         // 0x00
    EventSink_FUN_1410e7b80 sink;     // 0x01
    uint32_t state;                   // 0x04
};

struct BehaviorStack_1410ec900
{
    char* data;                       // 0x000
    uint32_t pad08;
    uint32_t top;                     // 0x00C
    char pad010[0x120 - 0x10];
    uint32_t frame;                   // 0x120
};

struct CombatContext_1410ec900
{
    char pad000[0x150];
    uint32_t flags;                   // 0x150
};

extern __declspec(thread) CombatContext_1410ec900* CombatBehaviorController_pCurrentThread;

void CombatBehaviorStack_CheckBuffer(BehaviorStack_1410ec900* stack, uint32_t size);

// Pushes a new wait-for-new-threat behavior, flags the current frame (4) and the thread's combat context (1).
void CombatBehaviorTreeNodeObject_Enter(void* node, BehaviorStack_1410ec900* stack)
{
    uint32_t top = stack->top + sizeof(WaitForEvent_1410ec900);
    CombatBehaviorStack_CheckBuffer(stack, top);
    uint32_t offset = stack->top;
    stack->top = top;
    new (stack->data + offset) WaitForEvent_1410ec900;
    *(uint32_t*)(stack->data + stack->frame + 4) |= 4;
    CombatBehaviorController_pCurrentThread->flags |= 1;
}
}   // namespace f4m_1410ec900

// @f4 0x1410ec970
// CombatBehaviorTreeNodeObject<CombatBehaviorAvoidThreat>::Enter   combatbehaviortreenode.inl:95
namespace f4m_1410ec980 {
extern "C" void CombatBehaviorStack_CheckBuffer(uint64_t, uint32_t);
extern "C" void CombatBehaviorAvoidThreat_Enter(uint64_t);

struct Words_1410ec980
{
    uint32_t unk18;                   
    uint32_t unk1c;                   
    uint32_t unk20;                   
    uint32_t unk24;                   
    uint32_t unk28;                   
};

struct Quads_1410ec980
{
    uint64_t unk00;                   
    uint64_t unk08;                   
    uint64_t unk10;                   
};

void CombatBehaviorTreeNodeObject_Enter_2(uint64_t arg1, int64_t* arg2)
{
    uint32_t value1;
    int value3;

    value3 = *(int*)((int64_t)arg2 + 0xc) + 0x30;
    CombatBehaviorStack_CheckBuffer((uint64_t)(arg2), (uint32_t)(value3));
    value1 = *(uint32_t*)((int64_t)arg2 + 0xc);
    *(int*)((int64_t)arg2 + 0xc) = value3;
    uint64_t base = (uint64_t)value1 + *arg2;
    if (base != 0) {
        Quads_1410ec980* quads = (Quads_1410ec980*)base;
        Words_1410ec980* words = (Words_1410ec980*)(base + 0x18);
        words->unk18 = 0xff7fffff;
        words->unk1c = 0xff7fffff;
        quads->unk00 = 0;
        words->unk20 = 0xff7fffff;
        words->unk24 = 0xff7fffff;
        quads->unk08 = 0;
        words->unk28 = 0;
        quads->unk10 = 0;
    }
    CombatBehaviorAvoidThreat_Enter((uint64_t)((uint64_t)*(uint32_t *)(arg2 + 0x24) + *arg2));
    return;
}
}   // namespace f4m_1410ec980

// @f4 0x1410ec9e0
// CombatBehaviorTreeNodeObject<CombatBehaviorAvoidThreatCover>::Enter   combatbehaviortreenode.inl:95
namespace f4m_1410ec9f0 {
void CombatBehaviorStack_CheckBuffer(void* object, int value);
void CombatBehaviorAvoidThreatCover_Enter(void* pointer);

struct Element
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint32_t unknown010;
    uint32_t unknown014;
};

struct Object
{
    uint8_t* base;
    uint8_t unknown008[4];
    uint32_t unknown00c;
    uint8_t unknown010[0x110];
    uint32_t unknown120;
};

void CombatBehaviorTreeNodeObject_Enter_3(void* context, Object* object)
{
    uint32_t nextOffset = object->unknown00c + 0x18;
    CombatBehaviorStack_CheckBuffer(object, nextOffset);
    uint32_t currentOffset = object->unknown00c;
    object->unknown00c = nextOffset;
    Element* element = (Element*)(object->base + currentOffset);
    if (element != nullptr)
    {
        element->unknown010 = 0xff7fffff;
        element->unknown014 = 0xff7fffff;
        element->unknown000 = 0;
        element->unknown008 = 0;
    }
    CombatBehaviorAvoidThreatCover_Enter(object->base + object->unknown120);
}
}   // namespace f4m_1410ec9f0

// @f4 0x1410eca40
// CombatBehaviorTreeNodeObject<CombatBehaviorDodgeThreat>::Enter   combatbehaviortreenode.inl:95
namespace f4m_1410eca50 {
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

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::SetFailed(bool)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_SetFailed(bool failed);
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend(uint32_t child);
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

// A time in the combat code; it starts as never.  src: reasoned
struct CombatTime {
    CombatTime() : time(-FLT_MAX) {}

    float time;
};

// A pointer that starts empty.  src: reasoned
struct CombatPointer {
    CombatPointer() : object(0) {}

    void* object;
};

// A behavior that dodges a threat.  src: RTTI (name); layout src: reasoned
class CombatBehaviorDodgeThreat {
public:
    CombatBehaviorDodgeThreat() : time1(-FLT_MAX), time2(-FLT_MAX), time3(-FLT_MAX), time4(-FLT_MAX) {}

    // CombatBehaviorDodgeThreat::Enter(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorDodgeThreat_Enter();
    void Enter() { CombatBehaviorDodgeThreat_Enter(); }

    CombatPointer first;
    CombatPointer second;
    CombatPointer third;
    float time1;
    float time2;
    float time3;
    float time4;
};

// A tree node that keeps a behavior object on the thread's stack.  src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(CombatBehaviorThread* thread);
};

// Enters the node: makes its behavior object on top of the thread's stack and starts it.  src: modding community
// (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorDodgeThreat>::Enter(CombatBehaviorThread* thread)
{
    new (thread->stack.Allocate(sizeof(CombatBehaviorDodgeThreat))) CombatBehaviorDodgeThreat;
    thread->GetObject<CombatBehaviorDodgeThreat>()->Enter();
}
}   // namespace f4m_1410eca50

// @f4 0x1410ecab0
// CombatBehaviorTreeNodeObject<CombatBehaviorEvadeThreat>::Enter   combatbehaviortreenode.inl:95
namespace f4m_1410ecac0 {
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

    void* first;  // src: reasoned (three values, cleared)
    void* second;
    void* third;
};

// A tree node that keeps a behavior object on the thread's stack.  src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(CombatBehaviorThread* thread);
};

// Enters the node: makes its behavior object on top of the thread's stack and starts it.  src: modding community
// (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorEvadeThreat>::Enter(CombatBehaviorThread* thread)
{
    new (thread->stack.Allocate(sizeof(CombatBehaviorEvadeThreat))) CombatBehaviorEvadeThreat;
    thread->GetObject<CombatBehaviorEvadeThreat>()->Enter();
}
}   // namespace f4m_1410ecac0

// @f4 0x1410ecb30
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextAvoidThreat>::EnterContext   combatbehaviortreenode.inl:332
namespace f4m_1410ecb40 {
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

// The context CombatBehaviorContextAvoidThreat behaviors run in.  src: RTTI
class CombatBehaviorContextAvoidThreat {
public:
    // Nothing to do here for this context.  src: reasoned
    void Enter() {}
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
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextAvoidThreat>::EnterContext(CombatBehaviorThread* thread, CombatBehaviorStack::ObjectPtr object)
{
    thread->stack.Push(thread->context);
    CombatBehaviorStack::ObjectPtr newContext = { &thread->stack, thread->lastObjectOffset - 1 };
    thread->context = newContext;
    void* node = thread->activeNode;
    CombatBehaviorContextAvoidThreat* context = object.Get<CombatBehaviorContextAvoidThreat>();
    context->Enter();
    if (node == thread->activeNode) {
        context->Update();
        if (thread->state != 1) {
            thread->CombatBehaviorThread_Descend(0);
        }
    }
}
}   // namespace f4m_1410ecb40

// @f4 0x1410ecbb0
// CombatBehaviorEventSink<CombatBehaviorWaitForEvent<CombatNewThreatEvent>,CombatNewThreatEvent const >::EvalBehaviorFunction   combatbehaviorflowcontrol.inl:329
namespace f4m_1410ecbc0 {
struct BehaviorContext;

// Saves the thread's current behavior context and installs another one.
struct ContextScope
{
    BehaviorContext* saved;
};

ContextScope* AutoSetCurrentCombatBehaviorThread_ctor(ContextScope* scope, BehaviorContext* context);
void AutoSetCurrentCombatBehaviorThread_dtor(ContextScope* scope);
void CombatBehaviorThread_Resume(BehaviorContext* context);

extern __declspec(thread) BehaviorContext* CombatBehaviorController_pCurrentThread;

struct NodeState
{
    uint32_t unk00;
    uint32_t flags;

    bool IsPending() const { return (flags >> 2) & 1; }
};

struct NodeInstance
{
    BehaviorContext* context;   // 00
    int32_t offset;             // 08

    NodeState* CombatPtr_GetObjectA();
    void CombatBehaviorEventSink_EvalBehaviorFunction();
};

void NodeInstance::CombatBehaviorEventSink_EvalBehaviorFunction()
{
    ContextScope scope;
    AutoSetCurrentCombatBehaviorThread_ctor(&scope, context);
    NodeState* state = CombatPtr_GetObjectA();
    if (state->IsPending())
    {
        state->flags &= ~4u;
        CombatBehaviorThread_Resume(CombatBehaviorController_pCurrentThread);
    }
    AutoSetCurrentCombatBehaviorThread_dtor(&scope);
}
}   // namespace f4m_1410ecbc0

// @f4 0x1410ecc30
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextAvoidThreat>::Exit   combatbehaviortreenode.inl:297
namespace f4m_1410ecc40 {
struct CombatBehaviorThread_1410ecc40
{
    char* pStack;
    uint32_t unk08;
    uint32_t uiStackSize;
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
    uint64_t first128;
    uint64_t second130;
};

struct StackEntry_1410ecc40
{
    uint64_t first;
    uint64_t second;
};

struct SingletonArray_1410effb0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    unsigned int uiCount;
};

extern "C" SingletonArray_1410effb0* BSTSingletonImplicit_QInstance() throw();
extern "C" void CombatBehaviorContextAvoidThreat_dtor(void*) throw();

// src: PC_PDB_2019 0x1410ecc40
void CombatBehaviorTreeCreateContextNode_Exit(void* apThis, CombatBehaviorThread_1410ecc40* apThread)
{
    uint32_t old = apThread->uiStackSize;
    const StackEntry_1410ecc40* pOld = (const StackEntry_1410ecc40*)(apThread->pStack + (old - 16));
    uint64_t first = pOld->first;
    uint64_t second = pOld->second;
    apThread->uiStackSize = old - 16;

    SingletonArray_1410effb0* pSingleton = BSTSingletonImplicit_QInstance();
    uint32_t size = 8 + ((pSingleton->uiCount + 3) & 0xfffffffcu);
    CombatBehaviorContextAvoidThreat_dtor(apThread->pStack + (apThread->uiStackSize - size));
    apThread->uiStackSize -= (size + 3) & 0xfffffffcu;
    uint64_t& rFirst = apThread->first128;
    uint64_t& rSecond = apThread->second130;
    rFirst = first;
    rSecond = second;
}
}   // namespace f4m_1410ecc40

// @f4 0x1410eccb0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorImmediateFallbackSelector<NextChildSelector> >::Exit   combatbehaviortreenode.inl:25
namespace f4m_1410eccc0 {
// Evaluation stack of the combat behavior tree interpreter: a base pointer and a
// byte offset marking the current top of the stack.
struct CombatBehaviorTreeStack {
    void* base;        // 0x00
    unsigned int unk08; // 0x08
    int top;           // 0x0C
};

// Stand-in for the node object base of the immediate-fallback selector tree.
class CombatBehaviorTreeNodeObjectBase {
public:
    virtual void CombatBehaviorTreeNodeObjectBase_Exit(CombatBehaviorTreeStack* stack);
};

// src: reasoned name - drops the top 16-byte frame from the evaluation stack.
void CombatBehaviorTreeNodeObjectBase::CombatBehaviorTreeNodeObjectBase_Exit(CombatBehaviorTreeStack* stack)
{
    stack->top -= 16;
}
}   // namespace f4m_1410eccc0

// @f4 0x1410eccc0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForEvent<CombatNewThreatEvent> >::Exit   combatbehaviortreenode.inl:25
namespace f4m_1410eccd0 {
// A list of 8-byte items: a pointer to the item storage, an unused word, and the byte count.
struct WaitForEventItemList {
    uint8_t* items;
    uint32_t field_8;
    uint32_t byteCount;
};

void* CombatBehaviorWaitForEvent_scalar_deleting_destructor(void* item, uint32_t flags);

// Removes the last 8-byte item from the list, passes it to CombatBehaviorWaitForEvent_scalar_deleting_destructor, and returns that call's result.
void* CombatBehaviorTreeNodeObjectBase_Exit_2(void*, WaitForEventItemList* list) {
    uint32_t lastOffset = list->byteCount - 8;
    void* result = CombatBehaviorWaitForEvent_scalar_deleting_destructor(list->items + lastOffset, 0);
    list->byteCount -= 8;
    return result;
}
}   // namespace f4m_1410eccd0

// @f4 0x1410eccf0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAvoidThreat>::Exit   combatbehaviortreenode.inl:25
namespace f4m_1410ecd00 {
// A node carrying a block-relative pointer: the base at +0, the byte offset at +0x120.  src: reasoned name
struct RelativePointerNode {
    char* base;             // 0x00
    uint8_t pad008[0x118];  // 0x08
    uint32_t offset;        // 0x120
};

extern "C" void CombatBehaviorAvoidThreatBase_Exit(void* data);
extern "C" void CombatBehaviorStack_Deallocate_2(void* node);

// Resolves the node's relative pointer, hands the result to the reader and then
// re-evaluates the node itself.  src: reasoned name
void CombatBehaviorTreeNodeObjectBase_Exit_3(void* self, RelativePointerNode* node)
{
    CombatBehaviorAvoidThreatBase_Exit(node->base + node->offset);
    CombatBehaviorStack_Deallocate_2(node);
}
}   // namespace f4m_1410ecd00

// @f4 0x1410ecd20
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAvoidThreatCover>::Exit   combatbehaviortreenode.inl:25
namespace f4m_1410ecd30 {
class CombatBehaviorThread {
public:
    unsigned char* stack;
    unsigned capacity, size;
    unsigned char executionState[0x110];
    unsigned currentFrame;
};

class CombatBehaviorTreeNode {
    const char* Name;
    CombatBehaviorTreeNode* pParent;
    CombatBehaviorTreeNode** pChildArray;
    unsigned uiChildCount;
public:
    virtual void Exit(CombatBehaviorThread* apThread) const = 0;
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis() throw();
    long refCount;
    long DecRefCount()
    {
        long remaining = _InterlockedDecrement(&refCount);
        if (!remaining)
            DeleteThis();
        return remaining;
    }
};

class CombatCoverReference {
public:
    virtual ~CombatCoverReference();
    long refCount;

};

template <class T>
class IntrusivePointer {
    T* ptr;
public:
    ~IntrusivePointer() throw()
    {
        if (ptr)
            ptr->DecRefCount();
    }
};

template <>
IntrusivePointer<CombatCoverReference>::~IntrusivePointer() throw()
{
    CombatCoverReference* reference = ptr;
    if (reference && !_InterlockedDecrement(&reference->refCount))
        delete reference;
}

class CombatBehaviorAvoidThreatCover {
public:
    IntrusivePointer<NiRefObject> object;
    IntrusivePointer<CombatCoverReference> cover;
    unsigned __int64 state;
};

extern void CombatBehaviorAvoidThreatBase_Exit(CombatBehaviorAvoidThreatCover*);

template <class T>
class CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
public:
    virtual void Exit(CombatBehaviorThread* apThread) const;
};

template <>
// src: PC_PDB_2019 0x1410ecd30
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorAvoidThreatCover>::Exit(CombatBehaviorThread* apThread) const
{
    CombatBehaviorAvoidThreatBase_Exit(reinterpret_cast<CombatBehaviorAvoidThreatCover*>(apThread->stack + apThread->currentFrame));
    const unsigned frameSize = sizeof(CombatBehaviorAvoidThreatCover);
    CombatBehaviorAvoidThreatCover* frame = reinterpret_cast<CombatBehaviorAvoidThreatCover*>(
        apThread->stack + (apThread->size - frameSize));
    frame->~CombatBehaviorAvoidThreatCover();
    apThread->size -= frameSize;
}
}   // namespace f4m_1410ecd30

// @f4 0x1410ecd90
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorDodgeThreat>::Exit   combatbehaviortreenode.inl:25
namespace f4m_1410ecda0 {
uint64_t CombatBehaviorAvoidThreatBase_Exit(uint64_t);
uint64_t CombatBehaviorStack_Deallocate_5(uint64_t);

uint64_t CombatBehaviorTreeNodeObjectBase_Exit_4(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2 + 0x120);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2);
    CombatBehaviorAvoidThreatBase_Exit((static_cast<uint64_t>(value1) + value2));
    return CombatBehaviorStack_Deallocate_5(arg2);
}
}   // namespace f4m_1410ecda0

// @f4 0x1410ecdc0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorEvadeThreat>::Exit   combatbehaviortreenode.inl:25
namespace f4m_1410ecdd0 {
// Points the buffer at the requested offset.  src: reasoned name
extern "C" void CombatBehaviorAvoidThreatBase_Exit(void* address);

// Finishes the operation on the buffer.  src: reasoned name
extern "C" void CombatBehaviorStack_Deallocate_6(void* buffer);

// The buffer: the block base at 0 and the current offset at 0x120.
// src: reasoned name
struct Buffer {
    uint8_t* base;      // 0x000
    uint8_t pad008[0x118];
    uint32_t offset;    // 0x120
};

// Moves the buffer to its stored offset and finishes it.
// src: reasoned name
void Buffer_Seek(void* unused, Buffer* buffer)
{
    CombatBehaviorAvoidThreatBase_Exit(buffer->base + buffer->offset);
    CombatBehaviorStack_Deallocate_6(buffer);
}
}   // namespace f4m_1410ecdd0

// @f4 0x1410ecdf0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorResetResource>::Exit   combatbehaviortreenode.inl:25
namespace f4m_1410ece00 {
// The base of reference-counted engine objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// A counted reference to a NiRefObject.  src: modding community (Buffout 4 PDB)
template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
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
class CombatBehaviorResetResource {
public:
    // The data it keeps on the behavior stack (8 bytes).  src: reasoned
    struct Context {
        NiPointer<NiRefObject> object00;
    };

    // CombatBehaviorResetResource::Exit  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorResetResource_Exit();
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void Exit(CombatBehaviorThread* thread);
};

// Leaves the current T and pops its data.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorResetResource>::Exit(CombatBehaviorThread* thread)
{
    thread->GetObject<CombatBehaviorResetResource>()->CombatBehaviorResetResource_Exit();
    CombatBehaviorStack& stack = thread->stack;
    const uint32_t popped = (sizeof(CombatBehaviorResetResource::Context) + 3) & ~3u;
    CombatBehaviorResetResource::Context* context = reinterpret_cast<CombatBehaviorResetResource::Context*>(stack.buffer + (stack.size - popped));
    context->~Context();
    stack.size -= popped;
}
}   // namespace f4m_1410ece00

// @f4 0x1410ece30
// CombatBehaviorContext<CombatBehaviorContextAvoidThreat>::Fail   combatbehaviorcontext.inl:35
namespace f4m_1410ece40 {
struct ScrapStackEntry_1410ece40
{
    void* data;            // 00
    unsigned int offset;   // 08
    unsigned int pad0C;    // 0C
};

struct ScrapStackEntryArray_1410ece40
{
    unsigned int capacity;        // 00, high bit set while the entries are stored locally
    unsigned int pad04;           // 04
    union
    {
        ScrapStackEntry_1410ece40* heap;
        ScrapStackEntry_1410ece40 local[16];
    } storage;                    // 08
    unsigned int size;            // 108

    ScrapStackEntry_1410ece40* GetData() { return (capacity & 0x80000000) ? storage.local : storage.heap; }
    ScrapStackEntry_1410ece40& operator[](unsigned int i) { return GetData()[i]; }
};

struct ScrapStack_1410ece40
{
    char* base;                   // 000
    unsigned long long unk08;     // 008
    ScrapStackEntryArray_1410ece40 entries; // 010
};

__declspec(thread) extern ScrapStack_1410ece40* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_SetFailed(ScrapStack_1410ece40* stack, bool flag);
void CombatBehaviorThread_Ascend(ScrapStack_1410ece40* stack);
void CombatBehaviorThread_Abort(ScrapStack_1410ece40* stack);

void CombatBehaviorContext_Fail(void* address)
{
    ScrapStack_1410ece40* stack = CombatBehaviorController_pCurrentThread;
    unsigned int index = stack->entries.size - 1;
    if (stack->base + stack->entries[index].offset == address)
    {
        CombatBehaviorThread_SetFailed(stack, true);
        CombatBehaviorThread_Ascend(stack);
    }
    else
    {
        CombatBehaviorThread_Abort(stack);
    }
}
}   // namespace f4m_1410ece40

// @f4 0x1410ecea0
// CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextAvoidThreat,CombatBehaviorContextBase> >::FindMember   combatblackboard.inl:568
namespace f4m_1410eceb0 {
struct Entry;

struct EntryArray
{
    BSTArrayHeapAllocator storage;
    BSTArrayBase base;
};

bool FindCombatBlackboardMember(Entry* entry, void* key);

Entry* CombatStaticBlackboardMemberArray_FindMember(EntryArray* array, void* key)
{
    uint32_t found = 0xFFFFFFFF;
    uint32_t count = array->base.size;
    for (uint32_t i = 0; i < count && found == 0xFFFFFFFF; ++i) {
        Entry** entries = static_cast<Entry**>(array->storage.data);
        if (FindCombatBlackboardMember(entries[i], key)) {
            found = i;
        }
    }
    return found != 0xFFFFFFFF ? static_cast<Entry**>(array->storage.data)[found] : 0;
}
}   // namespace f4m_1410eceb0

// @f4 0x1410ecf20
// CombatNavmeshSearchT<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::FinishSearch   combatpathbuilder.inl:378
namespace f4m_1410ecf30 {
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
}   // namespace f4m_1410ecf30

// @f4 0x1410ecf50
// CombatNavmeshSearchT<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>::FinishSearch   combatpathbuilder.inl:378
namespace f4m_1410ecf60 {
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
}   // namespace f4m_1410ecf60

// @f4 0x1410ecf80
// CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>::FinishedBuilding   combatpathingrequestgeneric.inl:50
namespace f4m_1410ecf90 {
void CombatPathingRequest_FinishedBuilding();

void CombatPathingRequestGeneric_FinishedBuilding(void)
{
    CombatPathingRequest_FinishedBuilding();
    return;
}
}   // namespace f4m_1410ecf90

// @f4 0x1410ecf90
// CombatBehaviorAccessors::GetAborted   combatbehavior.h:60
namespace f4m_1410ecfa0 {
struct ThreadState1410ecfa0 {
    char pad000[0x148];
    int32_t mode;  // 148
};

// The current thread's state object (thread-local).
extern __declspec(thread) ThreadState1410ecfa0* CombatBehaviorController_pCurrentThread;

// Whether the current thread's state is in mode 2.
bool CombatBehaviorAccessors_GetAborted()
{
    return CombatBehaviorController_pCurrentThread->mode == 2;
}
}   // namespace f4m_1410ecfa0

// @f4 0x1410ecfc0
// CombatBehaviorAccessors::GetAttackerHandle   combatbehavior.h:51
namespace f4m_1410ecfd0 {
extern __declspec(thread) uint64_t CombatBehaviorController_pCurrentThread;

uint64_t CombatBehaviorAccessors_GetAttackerHandle(uint64_t arg1)
{
    const uint64_t value251 = CombatBehaviorController_pCurrentThread;
    const uint64_t value291 = *reinterpret_cast<const uint64_t*>(value251 + 0x158);
    const uint64_t value361 = *reinterpret_cast<const uint64_t*>(value291 + 0x68);
    const uint32_t value401 = *reinterpret_cast<const uint32_t*>(value361 + 0x68);
    *reinterpret_cast<uint32_t*>(arg1) = value401;
    return arg1;
}
}   // namespace f4m_1410ecfd0

// @f4 0x1410ed000
// CombatBehaviorStaticBlackboardBase<CombatBehaviorContextAvoidThreat,CombatBehaviorContextBase>::GetBuffer   combatblackboard.inl:714
namespace f4m_1410ed010 {
void* CombatBehaviorStaticBlackboardBase_GetBuffer(void* value)
{
    return value;
}
}   // namespace f4m_1410ed010

// @f4 0x1410ed010
// CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>::GetBuilderType   combatpathingrequestgeneric.h:62
namespace f4m_1410ed020 {
void CombatPathBuilderUtilities_GetBuilderType();

void CombatPathingRequestGeneric_GetBuilderType(void)
{
    CombatPathBuilderUtilities_GetBuilderType();
    return;
}
}   // namespace f4m_1410ed020

// @f4 0x1410ed020
// CombatBehaviorContext<CombatBehaviorContextAvoidThreat>::GetClass   combatbehaviorcontext.inl:48
namespace f4m_1410ed030 {
// src: reasoned layout from this function: a 16-byte table entry (an offset at +8)
struct OffsetTableEntry {
    uint64_t unk00;    // 00
    uint32_t offset;   // 08
    uint32_t unk0C;    // 0C
};

// src: reasoned layout from this function: the table (a base, flags with 0x80000000 = entries stored in place at
// +0x18, else a pointer to them there)
struct OffsetTable {
    uint8_t* base;              // 00
    uint64_t unk08;             // 08
    uint32_t flags;             // 10
    uint32_t unk14;             // 14
    OffsetTableEntry* entries;  // 18
};

// src: reasoned layout from this function: the owner (the table at +0x128, the index at +0x130)
struct OffsetTableOwner {
    uint8_t unk000[0x128];
    OffsetTable* table;   // 128
    uint64_t index;       // 130
};

// src: the function's name is not known. Returns the table's base plus the offset of the owner's entry.
uint8_t* CombatBehaviorContext_GetClass(OffsetTableOwner* owner)
{
    OffsetTable* table = owner->table;
    uint64_t index = owner->index;
    OffsetTableEntry* entries = (table->flags & 0x80000000) ? reinterpret_cast<OffsetTableEntry*>(&table->entries)
                                                            : table->entries;
    return table->base + entries[static_cast<uint32_t>(index)].offset;
}
}   // namespace f4m_1410ed030

// @f4 0x1410ed050
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAvoidThreat,bool (__cdecl CombatBehaviorContextAvoidThreat::*)(void)const> > >::GetClassType   combatbehaviortreenode.h:231
namespace f4m_1410ed060 {
extern int DAT_145ad8ec8;
extern unsigned char DAT_145ad8ec0[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type();

void* CombatBehaviorTreeConditionalNode_GetClassType()
{
    if ((DAT_145ad8ec8 & 1) == 0)
    {
        DAT_145ad8ec8 = DAT_145ad8ec8 | 1;
        BSFixedString_ctor(DAT_145ad8ec0, "CombatBehaviorTreeConditionalNode");
        atexit_f(GetClassType_2_destroy_type);
    }
    return DAT_145ad8ec0;
}
}   // namespace f4m_1410ed060

// @f4 0x1410ed0b0
// CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAvoidThreat,bool (__cdecl CombatBehaviorContextAvoidThreat::   combatbehaviortreenode.h:199
namespace f4m_1410ed0c0 {
extern int DAT_145ad8e40;
extern unsigned char DAT_145ad8e38[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_2();

void* CombatBehaviorTreeNodeEvaluateFunction_GetClassType()
{
    if ((DAT_145ad8e40 & 1) == 0)
    {
        DAT_145ad8e40 = DAT_145ad8e40 | 1;
        BSFixedString_ctor(DAT_145ad8e38, "CombatBehaviorTreeNodeEvaluateFunction");
        atexit_f(GetClassType_2_destroy_type_2);
    }
    return DAT_145ad8e38;
}
}   // namespace f4m_1410ed0c0

// @f4 0x1410ed110
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorImmediateFallbackSelector<NextChildSelector> >::GetClassType   combatbehaviortreenode.h:92
namespace f4m_1410ed120 {
extern int DAT_145ad8e30;
extern unsigned char DAT_145ad8e28[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_3();

void* CombatBehaviorTreeNodeObjectBase_GetClassType()
{
    if ((DAT_145ad8e30 & 1) == 0)
    {
        DAT_145ad8e30 = DAT_145ad8e30 | 1;
        BSFixedString_ctor(DAT_145ad8e28, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_3);
    }
    return DAT_145ad8e28;
}
}   // namespace f4m_1410ed120

// @f4 0x1410ed170
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForEvent<CombatNewThreatEvent> >::GetClassType   combatbehaviortreenode.h:92
namespace f4m_1410ed180 {
extern int DAT_145ad8e20;
extern unsigned char DAT_145ad8e18[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_4();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_2()
{
    if ((DAT_145ad8e20 & 1) == 0)
    {
        DAT_145ad8e20 = DAT_145ad8e20 | 1;
        BSFixedString_ctor(DAT_145ad8e18, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_4);
    }
    return DAT_145ad8e18;
}
}   // namespace f4m_1410ed180

// @f4 0x1410ed1d0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAvoidThreat>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_1410ed1e0 {
extern int DAT_145ad8e80;
extern unsigned char DAT_145ad8e78[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_5();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_3()
{
    if ((DAT_145ad8e80 & 1) == 0)
    {
        DAT_145ad8e80 = DAT_145ad8e80 | 1;
        BSFixedString_ctor(DAT_145ad8e78, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_5);
    }
    return DAT_145ad8e78;
}
}   // namespace f4m_1410ed1e0

// @f4 0x1410ed230
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAvoidThreatCover>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_1410ed240 {
extern int DAT_145ad8e70;
extern unsigned char DAT_145ad8e68[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_6();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_4()
{
    if ((DAT_145ad8e70 & 1) == 0)
    {
        DAT_145ad8e70 = DAT_145ad8e70 | 1;
        BSFixedString_ctor(DAT_145ad8e68, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_6);
    }
    return DAT_145ad8e68;
}
}   // namespace f4m_1410ed240

// @f4 0x1410ed290
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorDodgeThreat>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_1410ed2a0 {
extern int DAT_145ad8e60;
extern unsigned char DAT_145ad8e58[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_7();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_5()
{
    if ((DAT_145ad8e60 & 1) == 0)
    {
        DAT_145ad8e60 = DAT_145ad8e60 | 1;
        BSFixedString_ctor(DAT_145ad8e58, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_7);
    }
    return DAT_145ad8e58;
}
}   // namespace f4m_1410ed2a0

// @f4 0x1410ed2f0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorEvadeThreat>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_1410ed300 {
extern int DAT_145ad8e50;
extern unsigned char DAT_145ad8e48[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_8();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_6()
{
    if ((DAT_145ad8e50 & 1) == 0)
    {
        DAT_145ad8e50 = DAT_145ad8e50 | 1;
        BSFixedString_ctor(DAT_145ad8e48, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_8);
    }
    return DAT_145ad8e48;
}
}   // namespace f4m_1410ed300

// @f4 0x1410ed350
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorResetResource>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_1410ed360 {
extern int DAT_145ad8e90;
extern unsigned char DAT_145ad8e88[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_9();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_7()
{
    if ((DAT_145ad8e90 & 1) == 0)
    {
        DAT_145ad8e90 = DAT_145ad8e90 | 1;
        BSFixedString_ctor(DAT_145ad8e88, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_9);
    }
    return DAT_145ad8e88;
}
}   // namespace f4m_1410ed360

// @f4 0x1410ed3b0
// CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>::GetClassType   combatpath.h:488
namespace f4m_1410ed3c0 {
extern void BSCRC32_GenerateCRC(uint32_t* hash, const char* string, int unk1, int unk2);
extern uint32_t CombatObjectBase_GenerateClassType(const char* name);
extern uint32_t DAT_145ad8dfc;
extern uint32_t DAT_145ad8df8;
extern uint32_t DAT_145ad8de4;
extern uint32_t DAT_145ad8de0;
extern uint32_t DAT_145a5ce5c;
extern uint32_t DAT_145a5ce58;

// src: STRING "CombatPathRequestGeneric" (type id of CombatPathRequestGeneric combined with its goal and search policy name hashes: CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard)
uint32_t GetCombatPathRequestGenericTypeId_1410ed3c0()
{
    if (!(DAT_145ad8dfc & 1)) {
        DAT_145ad8dfc |= 1;
        uint32_t goalHash;
        uint32_t searchHash;
        if (!(DAT_145ad8de4 & 1)) {
            DAT_145ad8de4 |= 1;
            goalHash = 0;
            BSCRC32_GenerateCRC(&goalHash, "CombatPathingGoalPolicyAvoidThreat", 0, 0);
            DAT_145ad8de0 = goalHash;
        }
        uint32_t goalPolicy = DAT_145ad8de0;
        if (!(DAT_145a5ce5c & 1)) {
            DAT_145a5ce5c |= 1;
            searchHash = 0;
            BSCRC32_GenerateCRC(&searchHash, "CombatPathingSearchPolicyStandard", 0, 0);
            DAT_145a5ce58 = searchHash;
        }
        uint32_t searchPolicy = DAT_145a5ce58;
        DAT_145ad8df8 = CombatObjectBase_GenerateClassType("CombatPathRequestGeneric") ^ searchPolicy ^ goalPolicy;
    }
    return DAT_145ad8df8;
}
}   // namespace f4m_1410ed3c0

// @f4 0x1410ed490
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::GetClassType   combatpath.h:260
namespace f4m_1410ed4a0 {
extern uint32_t DAT_145ad8e14;
extern uint32_t DAT_145ad8e10;
extern uint32_t DAT_145a5ce34;
extern uint32_t DAT_145a5ce30;

uint32_t CombatObjectBase_GenerateClassType(const char* name);
uint32_t CombatPathRequestGeneric_GetClassType();
uint32_t CombatSharedPathT_GetClassType();

// Lazily computes and caches a combined identifier.
uint32_t CombatPathT_GetClassType()
{
    if ((DAT_145ad8e14 & 1) == 0) {
        DAT_145ad8e14 |= 1;
        if ((DAT_145a5ce34 & 1) == 0) {
            DAT_145a5ce34 |= 1;
            DAT_145a5ce30 = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
        }
        uint32_t base = DAT_145a5ce30;
        uint32_t id = CombatPathRequestGeneric_GetClassType() ^ CombatSharedPathT_GetClassType() ^ base;
        DAT_145ad8e10 = id;
        return id;
    }
    return DAT_145ad8e10;
}
}   // namespace f4m_1410ed4a0

// @f4 0x1410ed520
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::GetClassType   combatpath.h:260
namespace f4m_1410ed530 {
extern uint32_t DAT_145ad8e0c;
extern uint32_t DAT_145ad8e08;
extern uint32_t DAT_145a5ce34;
extern uint32_t DAT_145a5ce30;

uint32_t CombatObjectBase_GenerateClassType(const char* name);
uint32_t CombatPathRequestGeneric_GetClassType();
uint32_t CombatSharedPathT_GetClassType_2();

// Lazily computes and caches a combined identifier.
uint32_t CombatPathT_GetClassType_2()
{
    if ((DAT_145ad8e0c & 1) == 0) {
        DAT_145ad8e0c |= 1;
        if ((DAT_145a5ce34 & 1) == 0) {
            DAT_145a5ce34 |= 1;
            DAT_145a5ce30 = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
        }
        uint32_t base = DAT_145a5ce30;
        uint32_t id = CombatPathRequestGeneric_GetClassType() ^ CombatSharedPathT_GetClassType_2() ^ base;
        DAT_145ad8e08 = id;
        return id;
    }
    return DAT_145ad8e08;
}
}   // namespace f4m_1410ed530

// @f4 0x1410ed5b0
// CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::GetClassType   combatpath.h:260
namespace f4m_1410ed5c0 {
extern uint32_t DAT_145a5ce30;
extern uint32_t DAT_145a5ce34;
extern uint32_t DAT_145a59524;
extern uint32_t DAT_145a59528;
extern uint32_t DAT_145ad8e00;
extern uint32_t DAT_145ad8e04;

uint32_t CombatPathRequestGeneric_GetClassType();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_3()
{
    if ((DAT_145ad8e04 & 1) == 0) {
        DAT_145ad8e04 |= 1;
        if ((DAT_145a59528 & 1) == 0) {
            DAT_145a59528 |= 1;
            DAT_145a59524 = CombatObjectBase_GenerateClassType("CombatCoveredPath");
        }
        uint32_t value = DAT_145a59524;
        if ((DAT_145a5ce34 & 1) == 0) {
            DAT_145a5ce34 |= 1;
            DAT_145a5ce30 = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
        }
        uint32_t value2 = DAT_145a5ce30;
        DAT_145ad8e00 = CombatPathRequestGeneric_GetClassType() ^ value2 ^ value;
    }
    return DAT_145ad8e00;
}
}   // namespace f4m_1410ed5c0

// @f4 0x1410ed660
// CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::GetClassType   combatpath.h:260
namespace f4m_1410ed670 {
extern uint32_t DAT_145a5ce30;
extern uint32_t DAT_145a5ce34;
extern uint32_t DAT_145a594f0;
extern uint32_t DAT_145a594f4;
extern uint32_t DAT_145ad8df0;
extern uint32_t DAT_145ad8df4;

uint32_t CombatPathRequestGeneric_GetClassType();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_4()
{
    if ((DAT_145ad8df4 & 1) == 0) {
        DAT_145ad8df4 |= 1;
        if ((DAT_145a594f4 & 1) == 0) {
            DAT_145a594f4 |= 1;
            DAT_145a594f0 = CombatObjectBase_GenerateClassType("CombatPath");
        }
        uint32_t value = DAT_145a594f0;
        if ((DAT_145a5ce34 & 1) == 0) {
            DAT_145a5ce34 |= 1;
            DAT_145a5ce30 = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
        }
        uint32_t value2 = DAT_145a5ce30;
        DAT_145ad8df0 = CombatPathRequestGeneric_GetClassType() ^ value2 ^ value;
    }
    return DAT_145ad8df0;
}
}   // namespace f4m_1410ed670

// @f4 0x1410ed710
// CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>::GetClassType   combatpathingrequestgeneric.h:72
namespace f4m_1410ed720 {
extern "C" {
    extern uint32_t DAT_145ad8dec;
    extern uint32_t DAT_145ad8de8;
    extern uint32_t DAT_145ad8de4;
    extern uint32_t DAT_145ad8de0;
    extern uint32_t DAT_145a5ce5c;
    extern uint32_t DAT_145a5ce58;
    void BSCRC32_GenerateCRC(uint32_t* outCrc, const char* str, uint32_t seed, uint32_t len);
    void BSCRC32_GenerateCRC_3(uint32_t* outHash, uint64_t val, uint32_t seed);
}

static __forceinline uint32_t GetPolicy1_1410ed720() {
    if (!(DAT_145ad8de4 & 1)) {
        DAT_145ad8de4 |= 1;
        uint32_t v = 0;
        BSCRC32_GenerateCRC(&v, "CombatPathingGoalPolicyAvoidThreat", 0, 0);
        DAT_145ad8de0 = v;
    }
    return DAT_145ad8de0;
}

static __forceinline uint32_t GetPolicy2_1410ed720() {
    if (!(DAT_145a5ce5c & 1)) {
        DAT_145a5ce5c |= 1;
        uint32_t v = 0;
        BSCRC32_GenerateCRC(&v, "CombatPathingSearchPolicyStandard", 0, 0);
        DAT_145a5ce58 = v;
    }
    return DAT_145a5ce58;
}

static __forceinline uint32_t CalcStrCrc_1410ed720(const char* s) {
    uint32_t h = 0;
    BSCRC32_GenerateCRC(&h, s, 0, 0);
    return h;
}

static __forceinline uint32_t CalcPairHash_1410ed720(uint64_t x) {
    uint32_t h;
    BSCRC32_GenerateCRC_3(&h, x, 0);
    return h;
}

// Computes and caches the combined policy hash for CombatPathingGoalPolicyAvoidThreat + CombatPathingSearchPolicyStandard.
// src: reasoned name
uint32_t GetPolicyHash_1410ed720() {
    if (!(DAT_145ad8dec & 1)) {
        DAT_145ad8dec |= 1;
        uint64_t comb = ((uint64_t)GetPolicy1_1410ed720() << 32) | GetPolicy2_1410ed720();
        DAT_145ad8de8 = CalcStrCrc_1410ed720("CombatPathingRequestGeneric") ^ CalcPairHash_1410ed720(comb);
    }
    return DAT_145ad8de8;
}
}   // namespace f4m_1410ed720

// @f4 0x1410ed820
// CombatPathingGoalPolicyAvoidThreat::GetClassType   combatbehavioravoidthreat.cpp:732
namespace f4m_1410ed830 {
void BSCRC32_GenerateCRC(uint32_t* id, const char* name, uint64_t unk3, uint64_t unk4); // computes a type id from a name

// The function's static id and its "initialised" flag, written out because a static local cannot be
// bound to these addresses by name.
extern uint32_t DAT_145ad8de0;
extern uint32_t DAT_145ad8de4;

// Returns the type id of CombatPathingGoalPolicyAvoidThreat.  src: STRING "CombatPathingGoalPolicyAvoidThreat"
uint32_t CombatPathingGoalPolicyAvoidThreat_GetClassType()
{
    if (!(DAT_145ad8de4 & 1))
    {
        DAT_145ad8de4 |= 1;
        uint32_t id = 0;
        BSCRC32_GenerateCRC(&id, "CombatPathingGoalPolicyAvoidThreat", 0, 0);
        DAT_145ad8de0 = id;
    }
    return DAT_145ad8de0;
}
}   // namespace f4m_1410ed830

// @f4 0x1410ed8c0
// CombatBehaviorContextChild<CombatBehaviorContextAvoidThreat,CombatBehaviorAction>::GetContext   combatbehaviorcontext.inl:16
namespace f4m_1410ed8d0 {
struct ScopedOffsetEntry
{
    void* owner;
    uint32_t offset;
};

struct ScopedOffsetTable
{
    char* base;
    uint64_t unk08;
    uint32_t sizeAndFlags;
    uint32_t unk14;
    ScopedOffsetEntry* entries;
};

struct ScopedOffsetContext
{
    char unk000[0x128];
    ScopedOffsetTable* table;
    uint64_t index;
};

extern __declspec(thread) ScopedOffsetContext* CombatBehaviorController_pCurrentThread;

// src: reasoned name (returns the current thread's entry address within its offset table)
char* GetThreadScopedEntryAddress_1410ed8d0()
{
    ScopedOffsetContext* context = CombatBehaviorController_pCurrentThread;
    ScopedOffsetTable* table = context->table;
    uint64_t index = context->index;
    ScopedOffsetEntry* entries;
    if (table->sizeAndFlags & 0x80000000)
        entries = (ScopedOffsetEntry*)&table->entries;
    else
        entries = table->entries;
    return table->base + entries[(uint32_t)index].offset;
}
}   // namespace f4m_1410ed8d0

// @f4 0x1410ed910
// CombatPathingGoalPolicy::GetGoalLocation   combatpathingpolicy.h:40
namespace f4m_1410ed920 {
// Always false (a trivial override).
bool CombatPathingGoalPolicy_GetGoalLocation()
{
    return false;
}
}   // namespace f4m_1410ed920

// @f4 0x1410ed920
// CombatNavmeshSearchT<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::GetGoalPolicy   combatpathbuilder.inl:554
namespace f4m_1410ed930 {
// Cached type id of the goal policy class, and the flag that guards its lookup.
extern uint32_t DAT_145ad8de0;
extern uint32_t DAT_145ad8de4;

// Resolves a class name to the engine's type id.
void BSCRC32_GenerateCRC(uint32_t* typeId, const char* className, int flags, int reserved);

struct CombatPathingGoalPolicyAvoidThreat {
};

// The search object; the goal policy sub-object follows the search state.
struct CombatNavmeshSearchT {
    unsigned char searchState[0x1d0];
    CombatPathingGoalPolicyAvoidThreat goalPolicy;
};

CombatPathingGoalPolicyAvoidThreat* CombatNavmeshSearchT_GetGoalPolicy(CombatNavmeshSearchT* self, uint32_t typeId)
{
    if ((DAT_145ad8de4 & 1) == 0) {
        DAT_145ad8de4 |= 1;
        uint32_t resolved = 0;
        BSCRC32_GenerateCRC(&resolved, "CombatPathingGoalPolicyAvoidThreat", 0, 0);
        DAT_145ad8de0 = resolved;
    }

    if (DAT_145ad8de0 == typeId && self != 0)
        return &self->goalPolicy;
    return 0;
}
}   // namespace f4m_1410ed930

// @f4 0x1410ed9a0
// CombatNavmeshSearchT<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>::GetGoalPolicy   combatpathbuilder.inl:554
namespace f4m_1410ed9b0 {
// Lazily computed goal-policy type hash and its one-time initialization flag.
extern "C" uint32_t DAT_145ad8de0;
extern "C" uint32_t DAT_145ad8de4;

// String hash: writes the hash of `text` into `out`.  src: callee of this virtual slot.
extern "C" uint32_t BSCRC32_GenerateCRC(uint32_t* out, const char* text, uint32_t mode, uint32_t seed);

// CombatNavmeshSearchT<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>
// virtual slot 8: returns the avoid-threat goal policy stored at offset 0x1d0 when the
// requested policy id matches this search's cached goal-policy type id.
void* CombatNavmeshSearchT_GetGoalPolicy_2(void* self, uint32_t goalPolicyId)
{
    uint32_t state = DAT_145ad8de4;
    uint32_t policyHash;
    if ((state & 1) == 0) {
        DAT_145ad8de4 = state | 1;
        policyHash = 0;
        BSCRC32_GenerateCRC(&policyHash, "CombatPathingGoalPolicyAvoidThreat", 0, 0);
        DAT_145ad8de0 = policyHash;
    } else {
        policyHash = DAT_145ad8de0;
    }

    if (policyHash == goalPolicyId && self != nullptr) {
        return (char*)self + 0x1d0;
    }
    return nullptr;
}
}   // namespace f4m_1410ed9b0

// @f4 0x1410eda20
// CombatBehaviorStaticBlackboardBase<CombatBehaviorContextAvoidThreat,CombatBehaviorContextBase>::GetMemberSize   combatblackboard.inl:733
namespace f4m_1410eda30 {
struct Object
{
    uint8_t pad0[0x18];
    int field;
};

Object* BSTSingletonImplicit_QInstance();

int CombatBehaviorStaticBlackboardBase_GetMemberSize()
{
    Object* obj = BSTSingletonImplicit_QInstance();
    return obj->field;
}
}   // namespace f4m_1410eda30

// @f4 0x1410ee610
// CombatBehaviorContext<CombatBehaviorContextAvoidThreat>::GetObjectExtraSize   combatbehaviorcontext.inl:67
namespace f4m_1410ee620 {
struct Result0;

struct Result0
{
	char pad00[0x18];
	unsigned int u18;
};

Result0* BSTSingletonImplicit_QInstance();

unsigned int CombatBehaviorContext_GetObjectExtraSize()
{
	Result0* r0 = BSTSingletonImplicit_QInstance();
	return (r0->u18 + 3) & 0xfffffffc;
}
}   // namespace f4m_1410ee620

// @f4 0x1410ee630
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::GetObjectType   combatpath.h:259
namespace f4m_1410ee640 {
void CombatPathT_GetClassType();

void CombatPathT_GetObjectType(void)
{
    CombatPathT_GetClassType();
    return;
}
}   // namespace f4m_1410ee640

// @f4 0x1410ee640
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::GetObjectType   combatpath.h:259
namespace f4m_1410ee650 {
void CombatPathT_GetClassType_2();

void CombatPathT_GetObjectType_2(void)
{
    CombatPathT_GetClassType_2();
    return;
}
}   // namespace f4m_1410ee650

// @f4 0x1410ee650
// CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::GetObjectType   combatpath.h:259
namespace f4m_1410ee660 {
void CombatPathT_GetClassType_3();

void CombatPathT_GetObjectType_3(void)
{
    CombatPathT_GetClassType_3();
    return;
}
}   // namespace f4m_1410ee660

// @f4 0x1410ee660
// CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::GetObjectType   combatpath.h:259
namespace f4m_1410ee670 {
void CombatPathT_GetClassType_4();

void CombatPathT_GetObjectType_4(void)
{
    CombatPathT_GetClassType_4();
    return;
}
}   // namespace f4m_1410ee670

// @f4 0x1410ee670
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::GetPathDestination   combatpath.inl:45
namespace f4m_1410ee680 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.

extern uint32_t DAT_145a5ce34;
extern uint32_t DAT_145a5ce30;

struct Actor
{
    uint8_t unknown000[0x100];
    uint8_t unknown100;
};

uint32_t CombatObjectBase_GenerateClassType(const char* className);

uint8_t* CombatPathT_GetPathDestination(Actor* object, uint32_t typeID)
{
    uint32_t cachedTypeID = DAT_145a5ce34;
    if ((cachedTypeID & 1) == 0)
    {
        DAT_145a5ce34 = cachedTypeID | 1;
        cachedTypeID = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
        DAT_145a5ce30 = cachedTypeID;
    }
    else
    {
        cachedTypeID = DAT_145a5ce30;
    }
    if (cachedTypeID == typeID && object != NULL)
        return &object->unknown100;
    return NULL;
}
}   // namespace f4m_1410ee680

// @f4 0x1410ee6e0
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::GetPathDestination   combatpath.inl:45
namespace f4m_1410ee6f0 {
extern "C" {
    extern uint32_t DAT_145a5ce34;
    extern uint32_t DAT_145a5ce30;
    uint32_t CombatObjectBase_GenerateClassType(const char* name);
}

struct _Base_1410ee6f0 {
    uint8_t unk00[0xc8];
};

struct _Derived_1410ee6f0 : _Base_1410ee6f0 {
    uint32_t dummy;
};

// Looks up cached RTTI/type id for "CombatPathDestinationNone" and casts obj with offset adjustment.
// src: reasoned name
// src: RTTI
_Derived_1410ee6f0* Cast_1410ee6f0(void* obj, uint32_t typeId) {
    uint32_t guard = DAT_145a5ce34;
    uint32_t id;
    if (!(guard & 1)) {
        DAT_145a5ce34 = guard | 1;
        id = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
        DAT_145a5ce30 = id;
    } else {
        id = DAT_145a5ce30;
    }
    return (id == typeId && obj) ? (_Derived_1410ee6f0*)((uint8_t*)obj + 0xc8) : 0;
}
}   // namespace f4m_1410ee6f0

// @f4 0x1410ee750
// CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::GetPathDestination   combatpath.inl:45
namespace f4m_1410ee760 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.

extern uint32_t DAT_145a5ce34;
extern uint32_t DAT_145a5ce30;

struct Actor
{
    uint8_t unknown000[0xa8];
    uint8_t unknown0a8;
};

uint32_t CombatObjectBase_GenerateClassType(const char* className);

uint8_t* CombatPathT_GetPathDestination_2(Actor* object, uint32_t typeId)
{
    uint32_t cachedTypeId;
    if ((DAT_145a5ce34 & 1) == 0)
    {
        DAT_145a5ce34 |= 1;
        cachedTypeId = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
        DAT_145a5ce30 = cachedTypeId;
    }
    else
    {
        cachedTypeId = DAT_145a5ce30;
    }
    if (cachedTypeId == typeId && object != NULL)
        return &object->unknown0a8;
    return NULL;
}
}   // namespace f4m_1410ee760

// @f4 0x1410ee7c0
// CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::GetPathDestination   combatpath.inl:45
namespace f4m_1410ee7d0 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.

struct Actor
{
    uint8_t unknown000[0x70];
    uint8_t unknown070;
};

extern uint32_t DAT_145a5ce34;
extern uint32_t DAT_145a5ce30;

uint32_t CombatObjectBase_GenerateClassType(const char* className);

uint8_t* CombatPathT_GetPathDestination_3(Actor* object, uint32_t typeID)
{
    uint32_t cachedTypeID = DAT_145a5ce34;
    if ((cachedTypeID & 1) == 0)
    {
        DAT_145a5ce34 = cachedTypeID | 1;
        cachedTypeID = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
        DAT_145a5ce30 = cachedTypeID;
    }
    else
    {
        cachedTypeID = DAT_145a5ce30;
    }
    if (cachedTypeID == typeID && object != NULL)
        return &object->unknown070;
    return NULL;
}
}   // namespace f4m_1410ee7d0

// @f4 0x1410ee830
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::GetPathRequest   combatpath.inl:36
namespace f4m_1410ee840 {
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
}   // namespace f4m_1410ee840

// @f4 0x1410ee870
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::GetPathRequest   combatpath.inl:36
namespace f4m_1410ee880 {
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
}   // namespace f4m_1410ee880

// @f4 0x1410ee8b0
// CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::GetPathRequest   combatpath.inl:36
namespace f4m_1410ee8c0 {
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
}   // namespace f4m_1410ee8c0

// @f4 0x1410ee8f0
// CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::GetPathRequest   combatpath.inl:36
namespace f4m_1410ee900 {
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
}   // namespace f4m_1410ee900

// @f4 0x1410ee930
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::GetPathType   combatpath.h:262
namespace f4m_1410ee940 {
void CombatSharedPathT_GetClassType();

void CombatPathT_GetPathType(void)
{
    CombatSharedPathT_GetClassType();
    return;
}
}   // namespace f4m_1410ee940

// @f4 0x1410ee940
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::GetPathType   combatpath.h:262
namespace f4m_1410ee950 {
void CombatSharedPathT_GetClassType_2();

void CombatPathT_GetPathType_2(void)
{
    CombatSharedPathT_GetClassType_2();
    return;
}
}   // namespace f4m_1410ee950

// @f4 0x1410ee950
// CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::GetPathType   combatpath.h:262
namespace f4m_1410ee960 {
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
}   // namespace f4m_1410ee960

// @f4 0x1410ee990
// CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::GetPathType   combatpath.h:262
namespace f4m_1410ee9a0 {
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
}   // namespace f4m_1410ee9a0

// @f4 0x1410ee9e0
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::GetPathingRequest   combatpath.h:275
namespace f4m_1410ee9f0 {
// CombatPathT_GetPathingRequest: qword getter at far offset 0xd0.
// src: reasoned â€” far-offset getter via byte arithmetic (Q4).
long long CombatPathT_GetPathingRequest(void* self) { return *(long long*)((char*)self + 0xd0); }
}   // namespace f4m_1410ee9f0

// @f4 0x1410ee9f0
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::GetPathingRequest   combatpath.h:275
namespace f4m_1410eea00 {
// CombatPathT_GetPathingRequest_2: qword getter at far offset 0x98.
// src: reasoned â€” far-offset getter via byte arithmetic (Q4).
long long CombatPathT_GetPathingRequest_2(void* self) { return *(long long*)((char*)self + 0x98); }
}   // namespace f4m_1410eea00

// @f4 0x1410eea00
// CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::GetPathingRequest   combatpath.h:275
namespace f4m_1410eea10 {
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
}   // namespace f4m_1410eea10

// @f4 0x1410eea10
// CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::GetPathingRequest   combatpath.h:275
namespace f4m_1410eea20 {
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
}   // namespace f4m_1410eea20

// @f4 0x1410eea20
// CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard> >::GetRequest   combatpath.h:293
namespace f4m_1410eea30 {
__int64 CombatPathRequest_GetRequest(const __int64* value)
{
    return *value;
}
}   // namespace f4m_1410eea30

// @f4 0x1410eea30
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::GetRequest   combatpath.h:274
namespace f4m_1410eea40 {
// CombatPathT_GetRequest: qword getter at far offset 0xd0.
// src: reasoned â€” far-offset getter via byte arithmetic (Q4).
long long CombatPathT_GetRequest(void* self) { return *(long long*)((char*)self + 0xd0); }
}   // namespace f4m_1410eea40

// @f4 0x1410eea40
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::GetRequest   combatpath.h:274
namespace f4m_1410eea50 {
// CombatPathT_GetRequest_2: qword getter at far offset 0x98.
// src: reasoned â€” far-offset getter via byte arithmetic (Q4).
long long CombatPathT_GetRequest_2(void* self) { return *(long long*)((char*)self + 0x98); }
}   // namespace f4m_1410eea50

// @f4 0x1410eea50
// CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::GetRequest   combatpath.h:274
namespace f4m_1410eea60 {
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
}   // namespace f4m_1410eea60

// @f4 0x1410eea60
// CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::GetRequest   combatpath.h:274
namespace f4m_1410eea70 {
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
}   // namespace f4m_1410eea70

// @f4 0x1410eea70
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::GetRequestType   combatpath.h:263
namespace f4m_1410eea80 {
void CombatPathRequestGeneric_GetClassType();

void CombatPathT_GetRequestType(void)
{
    CombatPathRequestGeneric_GetClassType();
    return;
}
}   // namespace f4m_1410eea80

// @f4 0x1410eea80
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::GetRequestType   combatpath.h:263
namespace f4m_1410eea90 {
void CombatPathRequestGeneric_GetClassType();

void CombatPathT_GetRequestType_2(void)
{
    CombatPathRequestGeneric_GetClassType();
    return;
}
}   // namespace f4m_1410eea90

// @f4 0x1410eea90
// CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::GetRequestType   combatpath.h:263
namespace f4m_1410eeaa0 {
void CombatPathRequestGeneric_GetClassType();

void CombatPathT_GetRequestType_3(void)
{
    CombatPathRequestGeneric_GetClassType();
    return;
}
}   // namespace f4m_1410eeaa0

// @f4 0x1410eeaa0
// CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::GetRequestType   combatpath.h:263
namespace f4m_1410eeab0 {
void CombatPathRequestGeneric_GetClassType();

void CombatPathT_GetRequestType_4(void)
{
    CombatPathRequestGeneric_GetClassType();
    return;
}
}   // namespace f4m_1410eeab0

// @f4 0x1410eeab0
// CombatNavmeshSearchT<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::GetSearchPolicy   combatpathbuilder.inl:563
namespace f4m_1410eeac0 {
extern void BSCRC32_GenerateCRC(uint32_t* hash, const char* string, int unk1, int unk2);
extern uint32_t DAT_145a5ce5c;
extern uint32_t DAT_145a5ce58;

// the path request's data ahead of its search policy base.  src: reasoned
struct CombatPathRequestData_1410eeac0 {
    char data[0x1e0];
};

// the search policy base subobject.  src: reasoned (named by the type string below)
struct CombatPathingSearchPolicy_1410eeac0 {
    uint32_t unk00;
};

struct CombatPathRequest_1410eeac0 : CombatPathRequestData_1410eeac0, CombatPathingSearchPolicy_1410eeac0 {
};

// src: reasoned name (returns the "CombatPathingSearchPolicyStandard" base when asked for that type id)
CombatPathingSearchPolicy_1410eeac0* GetSearchPolicy_1410eeac0(CombatPathRequest_1410eeac0* request, uint32_t typeID)
{
    if (!(DAT_145a5ce5c & 1)) {
        DAT_145a5ce5c |= 1;
        uint32_t hash = 0;
        BSCRC32_GenerateCRC(&hash, "CombatPathingSearchPolicyStandard", 0, 0);
        DAT_145a5ce58 = hash;
    }
    CombatPathingSearchPolicy_1410eeac0* policy = 0;
    if (DAT_145a5ce58 == typeID) policy = request;
    return policy;
}
}   // namespace f4m_1410eeac0

// @f4 0x1410eeb30
// CombatNavmeshSearchT<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>::GetSearchPolicy   combatpathbuilder.inl:563
namespace f4m_1410eeb40 {
extern void BSCRC32_GenerateCRC(uint32_t* hash, const char* string, int unk1, int unk2);
extern uint32_t DAT_145a5ce5c;
extern uint32_t DAT_145a5ce58;

// the path request's data ahead of its search policy base.  src: reasoned
struct CombatPathRequestData_1410eeb40 {
    char data[0x1e0];
};

// the search policy base subobject.  src: reasoned (named by the type string below)
struct CombatPathingSearchPolicy_1410eeb40 {
    uint32_t unk00;
};

struct CombatPathRequest_1410eeb40 : CombatPathRequestData_1410eeb40, CombatPathingSearchPolicy_1410eeb40 {
};

// src: reasoned name (returns the "CombatPathingSearchPolicyStandard" base when asked for that type id)
CombatPathingSearchPolicy_1410eeb40* GetSearchPolicy_1410eeb40(CombatPathRequest_1410eeb40* request, uint32_t typeID)
{
    if (!(DAT_145a5ce5c & 1)) {
        DAT_145a5ce5c |= 1;
        uint32_t hash = 0;
        BSCRC32_GenerateCRC(&hash, "CombatPathingSearchPolicyStandard", 0, 0);
        DAT_145a5ce58 = hash;
    }
    CombatPathingSearchPolicy_1410eeb40* policy = 0;
    if (DAT_145a5ce58 == typeID) policy = request;
    return policy;
}
}   // namespace f4m_1410eeb40

// @f4 0x1410eebc0
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAvoidThreat,bool (__cdecl CombatBehaviorContextAvoidThreat::*)(void)const> > >::GetType   combatbehaviortreenode.h:230
namespace f4m_1410eebd0 {
struct FixedString
{
    const char* text;
};

extern FixedString DAT_145ad8ec0;
extern uint32_t DAT_145ad8ec8;
void GetClassType_2_destroy_type();

void BSFixedString_ctor(FixedString* name, const char* text);
int atexit_f(void (*cleanup)());

FixedString* CombatBehaviorTreeConditionalNode_GetType()
{
    if (!(DAT_145ad8ec8 & 1))
    {
        DAT_145ad8ec8 |= 1;
        BSFixedString_ctor(&DAT_145ad8ec0, "CombatBehaviorTreeConditionalNode");
        atexit_f(GetClassType_2_destroy_type);
    }
    return &DAT_145ad8ec0;
}
}   // namespace f4m_1410eebd0

// @f4 0x1410eec20
// CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAvoidThreat,bool (__cdecl CombatBehaviorContextAvoidThreat::   combatbehaviortreenode.h:198
namespace f4m_1410eec30 {
extern int DAT_145ad8e40;
extern unsigned char DAT_145ad8e38[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_2();

void* CombatBehaviorTreeNodeEvaluateFunction_GetType()
{
    if ((DAT_145ad8e40 & 1) == 0)
    {
        DAT_145ad8e40 = DAT_145ad8e40 | 1;
        BSFixedString_ctor(DAT_145ad8e38, "CombatBehaviorTreeNodeEvaluateFunction");
        atexit_f(GetClassType_2_destroy_type_2);
    }
    return DAT_145ad8e38;
}
}   // namespace f4m_1410eec30

// @f4 0x1410eec80
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorImmediateFallbackSelector<NextChildSelector> >::GetType   combatbehaviortreenode.h:91
namespace f4m_1410eec90 {
extern int DAT_145ad8e30;
extern unsigned char DAT_145ad8e28[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_3();

void* CombatBehaviorTreeNodeObjectBase_GetType()
{
    if ((DAT_145ad8e30 & 1) == 0)
    {
        DAT_145ad8e30 = DAT_145ad8e30 | 1;
        BSFixedString_ctor(DAT_145ad8e28, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_3);
    }
    return DAT_145ad8e28;
}
}   // namespace f4m_1410eec90

// @f4 0x1410eece0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForEvent<CombatNewThreatEvent> >::GetType   combatbehaviortreenode.h:91
namespace f4m_1410eecf0 {
extern int DAT_145ad8e20;
extern unsigned char DAT_145ad8e18[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_4();

void* CombatBehaviorTreeNodeObjectBase_GetType_2()
{
    if ((DAT_145ad8e20 & 1) == 0)
    {
        DAT_145ad8e20 = DAT_145ad8e20 | 1;
        BSFixedString_ctor(DAT_145ad8e18, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_4);
    }
    return DAT_145ad8e18;
}
}   // namespace f4m_1410eecf0

// @f4 0x1410eed40
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAvoidThreat>::GetType   combatbehaviortreenode.h:91
namespace f4m_1410eed50 {
extern int DAT_145ad8e80;
extern unsigned char DAT_145ad8e78[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_5();

void* CombatBehaviorTreeNodeObjectBase_GetType_3()
{
    if ((DAT_145ad8e80 & 1) == 0)
    {
        DAT_145ad8e80 = DAT_145ad8e80 | 1;
        BSFixedString_ctor(DAT_145ad8e78, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_5);
    }
    return DAT_145ad8e78;
}
}   // namespace f4m_1410eed50

// @f4 0x1410eeda0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAvoidThreatCover>::GetType   combatbehaviortreenode.h:91
namespace f4m_1410eedb0 {
extern int DAT_145ad8e70;
extern unsigned char DAT_145ad8e68[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_6();

void* CombatBehaviorTreeNodeObjectBase_GetType_4()
{
    if ((DAT_145ad8e70 & 1) == 0)
    {
        DAT_145ad8e70 = DAT_145ad8e70 | 1;
        BSFixedString_ctor(DAT_145ad8e68, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_6);
    }
    return DAT_145ad8e68;
}
}   // namespace f4m_1410eedb0

// @f4 0x1410eee00
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorDodgeThreat>::GetType   combatbehaviortreenode.h:91
namespace f4m_1410eee10 {
extern uint32_t DAT_145ad8e60; // initialization guard bits
extern BSFixedString DAT_145ad8e58;

void BSFixedString_ctor(BSFixedString* str, const char* text);
void GetClassType_2_destroy_type_10();
int atexit_f(void (*function)());

// Returns the shared type name string of combat behavior tree object nodes.  src: STRING "CombatBehaviorTreeNodeObject"
BSFixedString* CombatBehaviorTreeNodeObjectBase_GetType_5()
{
    if (!(DAT_145ad8e60 & 1)) {
        DAT_145ad8e60 |= 1;
        BSFixedString_ctor(&DAT_145ad8e58, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_10);
    }
    return &DAT_145ad8e58;
}
}   // namespace f4m_1410eee10

// @f4 0x1410eee60
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorEvadeThreat>::GetType   combatbehaviortreenode.h:91
namespace f4m_1410eee70 {
extern int DAT_145ad8e50;
extern unsigned char DAT_145ad8e48[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_8();

void* CombatBehaviorTreeNodeObjectBase_GetType_6()
{
    if ((DAT_145ad8e50 & 1) == 0)
    {
        DAT_145ad8e50 = DAT_145ad8e50 | 1;
        BSFixedString_ctor(DAT_145ad8e48, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_8);
    }
    return DAT_145ad8e48;
}
}   // namespace f4m_1410eee70

// @f4 0x1410eeec0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorResetResource>::GetType   combatbehaviortreenode.h:91
namespace f4m_1410eeed0 {
extern int DAT_145ad8e90;
extern unsigned char DAT_145ad8e88[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_9();

void* CombatBehaviorTreeNodeObjectBase_GetType_7()
{
    if ((DAT_145ad8e90 & 1) == 0)
    {
        DAT_145ad8e90 = DAT_145ad8e90 | 1;
        BSFixedString_ctor(DAT_145ad8e88, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_9);
    }
    return DAT_145ad8e88;
}
}   // namespace f4m_1410eeed0

// @f4 0x1410eef20
// CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>::GetType   combatpathingrequestgeneric.h:71
namespace f4m_1410eef30 {
void CombatPathingRequestGeneric_GetClassType();

void CombatPathingRequestGeneric_GetType(void)
{
    CombatPathingRequestGeneric_GetClassType();
    return;
}
}   // namespace f4m_1410eef30

// @f4 0x1410eef30
// CombatBehaviorTreeValueNodeT<unsigned int,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAvoidThreat,bool (__cdecl CombatBehaviorContextAvoidThreat::*)(void)const> > >::GetValu   combatbehaviortreenode.h:283
namespace f4m_1410eef40 {
struct CombatBehaviorTreeNode;
struct CombatBehaviorStack {
    unsigned char* pBuffer;
    unsigned int uiBufferSize, uiSize;
};
struct BehaviorFrame {
    const CombatBehaviorTreeNode* node;
    unsigned int offset;
};
struct BehaviorFrames {
    unsigned int capacity;
    union { BehaviorFrame* heap; BehaviorFrame local[16]; } storage;
    unsigned int size;
    const BehaviorFrame* data() const {
        return (capacity & 0x80000000) ? storage.local : storage.heap;
    }
};
class CombatBehaviorThread {
public:
    struct ObjectPtr {
        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };
    static CombatBehaviorThread* Current();
    CombatBehaviorStack Stack;
    BehaviorFrames StackFrameArray;
    unsigned int uiStackPosition;
    ObjectPtr ContextPtr;
};
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
inline CombatBehaviorThread* CombatBehaviorThread::Current(){return CombatBehaviorController_pCurrentThread;}
class CombatBehaviorContextAvoidThreat {};
template<class Context, class FunctionType> class CombatBehaviorMemberFunc {
public:
    FunctionType Function;
    template<class T> operator T() const;
};
template<class E> class CombatBehaviorExpression {
public:
    E Expression;
    template<class T> operator T() const;
};
template<class Context> inline Context* CurrentBehaviorContext() {
    CombatBehaviorThread::ObjectPtr c = CombatBehaviorThread::Current()->ContextPtr;
    return reinterpret_cast<Context*>(c.pThread->Stack.pBuffer + c.pThread->StackFrameArray.data()[c.uiStackIndex].offset);
}
template<class Context, class FunctionType> template<class T> inline CombatBehaviorMemberFunc<Context,FunctionType>::operator T() const {
    return (CurrentBehaviorContext<Context>()->*Function)();
}
struct CombatBehaviorTreeNode {
public:
    virtual ~CombatBehaviorTreeNode();
    char pad08[0x28];
};
template<class T, class E> class CombatBehaviorTreeValueNodeT : public CombatBehaviorTreeNode {
public:
    E Value;
    virtual T GetValue() const;
};
// src: PC_PDB_2019 0x1410eef40
template<>
unsigned int CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAvoidThreat, bool (CombatBehaviorContextAvoidThreat::*)() const> > >::GetValue() const {
    return (CurrentBehaviorContext<CombatBehaviorContextAvoidThreat>()->*Value.Expression.Function)();
}
}   // namespace f4m_1410eef40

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

// @f4 0x1410ef010
// CombatNavmeshSearchT<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::IsGoalNode   combatpathbuilder.inl:465
namespace f4m_1410ef020 {
// AStarNode holds navigation data for one A* search node.
struct AStarNodeData
{
    uint64_t reserved[4];
};

struct AStarNode
{
    uint64_t reserved[1];
    AStarNodeData nodeData; // +0x08
};

// Goal policy subobject used to classify a candidate goal node.
struct CombatPathingGoalPolicyAvoidThreat
{
    bool CombatPathingGoalPolicyAvoidThreat_IsGoal(const AStarNodeData* data);
};

struct CombatNavmeshSearchT
{
    uint64_t reserved[0x1c0 / 8];
    const AStarNode* pAlternateGoalNode; // +0x1c0
    uint64_t reserved2[8 / 8];           // +0x1c8
    CombatPathingGoalPolicyAvoidThreat goalPolicy; // +0x1d0
};

void CombatNavmeshSearch_AddWaypoint(CombatNavmeshSearchT* search, const AStarNode* node);
void AStarSearch_BuildPathStart(CombatNavmeshSearchT* search);

// CombatNavmeshSearchT<...>::IsGoalNode  // src: PDB 1.10.155
bool CombatNavmeshSearchT_IsGoalNode(CombatNavmeshSearchT* search, const AStarNode* apNode)
{
    int isGoal = search->goalPolicy.CombatPathingGoalPolicyAvoidThreat_IsGoal(&apNode->nodeData);
    if (isGoal == 5)
    {
        CombatNavmeshSearch_AddWaypoint(search, apNode);
        AStarSearch_BuildPathStart(search);
    }
    else if (isGoal == 2)
    {
        search->pAlternateGoalNode = apNode;
    }
    return isGoal == 1;
}
}   // namespace f4m_1410ef020

// @f4 0x1410ef080
// CombatNavmeshSearchT<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>::IsGoalNode   combatpathbuilder.inl:465
namespace f4m_1410ef090 {
struct SearchPayload_1410ef090
{
    uint8_t unk00[8];
};

struct SearchNode_1410ef090
{
    uint64_t unk00;
    SearchPayload_1410ef090 unk08;
};

struct SearchState_1410ef090
{
    uint8_t unk00[8];
};

struct NavSearch_1410ef090
{
    uint8_t pad[0x1c0];
    SearchNode_1410ef090* unk1C0;
    uint8_t pad2[8];
    SearchState_1410ef090 unk1D0;
};

uint8_t CombatPathingGoalPolicyAvoidThreat_IsGoal(SearchState_1410ef090* state, SearchPayload_1410ef090* payload);
void CombatNavmeshSearch_AddWaypoint(NavSearch_1410ef090* self, SearchNode_1410ef090* node);
void AStarSearch_BuildPathStart(NavSearch_1410ef090* self);

bool CombatNavmeshSearchT_IsGoalNode_2(NavSearch_1410ef090* self, SearchNode_1410ef090* node)
{
    uint32_t result = CombatPathingGoalPolicyAvoidThreat_IsGoal(&self->unk1D0, &node->unk08);
    if (result == 5) {
        CombatNavmeshSearch_AddWaypoint(self, node);
        AStarSearch_BuildPathStart(self);
    } else if (result == 2) {
        self->unk1C0 = node;
    }
    return result == 1;
}
}   // namespace f4m_1410ef090

// @f4 0x1410ef110
// CombatBehaviorImmediateFallbackSelector<NextChildSelector>::LoadGame   combatbehaviorflowcontrol.inl:156
namespace f4m_1410ef120 {
struct Object;

struct Member4_Object
{
	char data[0x4];
};

struct Member8_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x4];
	Member4_Object k4;
	Member8_Object k8;
};

void BGSLoadGameBuffer_LoadDataEndian(unsigned __int64, void*, unsigned int, unsigned int);
void AITimer_LoadGame(void*, unsigned __int64);

void CombatBehaviorImmediateFallbackSelector_LoadGame(Object* apThis, unsigned __int64 auiArg1)
{
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->k4, 4, 4);
	AITimer_LoadGame(&apThis->k8, auiArg1);
}
}   // namespace f4m_1410ef120

// @f4 0x1410ef260
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorImmediateFallbackSelector<NextChildSelector> >::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_1410ef270 {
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
	char pad00[0x4];
	unsigned int u4;
	float f8;
	unsigned int uc;
};

struct Member4_Blob2
{
	char data[0x4];
};

struct Member8_Blob2
{
	char data[0x8];
};

struct Blob2
{
	char pad00[0x4];
	Member4_Blob2 k4;
	Member8_Blob2 k8;
};

extern float AITimer_fTimer;
void CombatBehaviorStack_CheckBuffer(Arg1*, unsigned int);
void BGSLoadGameBuffer_LoadDataEndian(unsigned __int64, void*, unsigned int, unsigned int);
void AITimer_LoadGame(void*, unsigned __int64);

void CombatBehaviorTreeNodeObjectBase_LoadGame(void*, Arg1* apArg1, unsigned __int64 auiArg2)
{
	unsigned int v0 = apArg1->uc + 0x10;
	CombatBehaviorStack_CheckBuffer(apArg1, v0);
	unsigned int v1 = apArg1->uc;
	apArg1->uc = v0;
	Blob1* v2 = (Blob1*)((char*)apArg1->u0 + (unsigned __int64)v1);
	if (v2)
	{
	v2->u4 = 0xffffffff;
	float v3 = AITimer_fTimer;
	v2->uc = 0;
	v2->f8 = v3;
	}
	Blob2* v4 = (Blob2*)((char*)apArg1->u0 + (unsigned __int64)apArg1->u120);
	BGSLoadGameBuffer_LoadDataEndian(auiArg2, &v4->k4, 4, 4);
	AITimer_LoadGame(&v4->k8, auiArg2);
}
}   // namespace f4m_1410ef270

// @f4 0x1410ef2f0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForEvent<CombatNewThreatEvent> >::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_1410ef300 {
struct SaveStream;
struct ContextNode;

struct Record
{
    uint8_t header;
    uint8_t context[3];
    uint32_t value;
};

struct RecordBuffer
{
    uint8_t* data;
    uint32_t capacity;
    uint32_t used;
    uint8_t writerState[0x110];
    uint32_t recordOffset;

    void CombatBehaviorStack_CheckBuffer(uint32_t required);
};

void CombatBehaviorEventSink_ctor(uint8_t* context);
void CombatFlagsT_LoadGame(void* destination, SaveStream* stream);

void CombatBehaviorTreeNodeObjectBase_LoadGame_2(ContextNode*, RecordBuffer* buffer, SaveStream* stream)
{
    const uint32_t newSize = buffer->used + sizeof(Record);
    buffer->CombatBehaviorStack_CheckBuffer(newSize);
    const uint32_t offset = buffer->used;
    buffer->used = newSize;
    Record* appended = reinterpret_cast<Record*>(buffer->data + offset);
    if (appended)
    {
        CombatBehaviorEventSink_ctor(appended->context);
        appended->value = 3;
    }

    Record* current = reinterpret_cast<Record*>(buffer->data + buffer->recordOffset);
    CombatFlagsT_LoadGame(&current->value, stream);
}
}   // namespace f4m_1410ef300

// @f4 0x1410ef360
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAvoidThreat>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_1410ef370 {
// Pair of values starting unset (lowest value).
struct UnsetTimer {
    float start;
    float end;
    UnsetTimer() : start(-FLT_MAX), end(-FLT_MAX) {}
};

// Pointer starting empty.
struct EmptyPointer {
    void* object;
    EmptyPointer() : object(0) {}
};

// Counter starting at zero.
struct ZeroCount {
    uint32_t value;
    ZeroCount() : value(0) {}
};

class CombatBehaviorAvoidThreat {  // src: RTTI
public:
    CombatBehaviorAvoidThreat() : unk08(0) {
        unk10 = 0;
    }

    EmptyPointer unk00;
    void* unk08;
    void* unk10;
    UnsetTimer unk18;
    UnsetTimer unk20;
    ZeroCount unk28;
};

// Behavior-tree context: a byte stack (data, capacity, size) and the current frame offset at +0x120.
struct CombatBehaviorContext {
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;

    void CombatBehaviorStack_CheckBuffer(uint32_t newSize);
    uint32_t& FrameOffset() { return *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(this) + 0x120); }
};

void CombatBehaviorAvoidThreat_LoadGame(void* frame, void* argument);

template <class T>
class CombatBehaviorTreeNodeObjectBase {  // src: RTTI
public:
    void CombatBehaviorTreeNodeObjectBase_LoadGame_3(CombatBehaviorContext& context, void* argument);
};

// Pushes a new behavior object onto the context's stack, then continues with the current frame.
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorAvoidThreat>::CombatBehaviorTreeNodeObjectBase_LoadGame_3(CombatBehaviorContext& context,
                                                                                  void* argument) {
    uint32_t newSize = context.size + sizeof(CombatBehaviorAvoidThreat);
    context.CombatBehaviorStack_CheckBuffer(newSize);
    uint32_t offset = context.size;
    context.size = newSize;
    new (context.data + offset) CombatBehaviorAvoidThreat();
    CombatBehaviorAvoidThreat_LoadGame(context.data + context.FrameOffset(), argument);
}
}   // namespace f4m_1410ef370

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

// @f4 0x1410ef590
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorResetResource>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_1410ef5a0 {
struct RecordSource;
struct Record
{
    uint64_t address;
};

struct RecordBuffer
{
    uint8_t* data;
    uint32_t capacity;
    uint32_t used;
    uint8_t writerState[0x110];
    uint32_t recordOffset;

    void CombatBehaviorStack_CheckBuffer(uint32_t required);
};

void CombatBehaviorResetResource_LoadGame(Record* record, const RecordSource* source);

void CombatBehaviorTreeNodeObjectBase_LoadGame_5(void*, RecordBuffer* buffer, const RecordSource* source)
{
    uint32_t newSize = buffer->used + sizeof(Record);
    buffer->CombatBehaviorStack_CheckBuffer(newSize);
    uint32_t offset = buffer->used;
    buffer->used = newSize;
    Record* appended = reinterpret_cast<Record*>(buffer->data + offset);
    if (appended)
        appended->address = 0;
    return CombatBehaviorResetResource_LoadGame(reinterpret_cast<Record*>(buffer->data + buffer->recordOffset), source);
}
}   // namespace f4m_1410ef5a0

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

// @f4 0x1410effa0
// BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextAvoidThreat,CombatBehaviorContextBase> > >::QInstance   bstsingleton.h:412
namespace f4m_1410effb0 {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);
extern "C" int atexit_f(void (*function)());
void QInstance_10_destroy_instance();

// BSTArray<T> with the heap allocator.  src: shared header layout
struct SingletonArray_1410effb0 {
    SingletonArray_1410effb0() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// one-time initialization state: 0 = not started, 1 = in progress, 2 = done; shared between threads.  src: reasoned
extern volatile long DAT_145ad8e94;
extern uint32_t DAT_145ad8eb8;
extern SingletonArray_1410effb0 DAT_145ad8e98;

// src: reasoned name (thread-safe accessor of a function-static BSTArray singleton)
SingletonArray_1410effb0* GetSingletonArray_1410effb0()
{
    long state = DAT_145ad8e94;
    if (state != 2) {
        state = _InterlockedCompareExchange(&DAT_145ad8e94, 1, 0);
        if (state == 1) {
            uint32_t spins = 0;
            do {
                Sleep(spins < 10000 ? (++spins, 0) : 1);
                state = DAT_145ad8e94;
            } while (state == 1);
        }
    }
    if (!(DAT_145ad8eb8 & 1)) {
        DAT_145ad8eb8 |= 1;
        DAT_145ad8e98.SingletonArray_1410effb0::SingletonArray_1410effb0();
        atexit_f(QInstance_10_destroy_instance);
    }
    if (state == 0) {
        _mm_mfence();
        DAT_145ad8e94 = 2;
    }
    return &DAT_145ad8e98;
}
}   // namespace f4m_1410effb0

// @f4 0x1410f00d0
// CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard> >::Queue   combatpath.inl:112
namespace f4m_1410f00e0 {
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
}   // namespace f4m_1410f00e0

// @f4 0x1410f0120
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::QueueRequest   combatpath.h:272
namespace f4m_1410f0130 {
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
}   // namespace f4m_1410f0130

// @f4 0x1410f0180
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::QueueRequest   combatpath.h:272
namespace f4m_1410f0190 {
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
}   // namespace f4m_1410f0190

// @f4 0x1410f01e0
// CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::QueueRequest   combatpath.h:272
namespace f4m_1410f01f0 {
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
}   // namespace f4m_1410f01f0

// @f4 0x1410f0240
// CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::QueueRequest   combatpath.h:272
namespace f4m_1410f0250 {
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
}   // namespace f4m_1410f0250

// @f4 0x1410f02f0
// CombatBehaviorImmediateFallbackSelector<NextChildSelector>::SaveGame   combatbehaviorflowcontrol.inl:146
namespace f4m_1410f0300 {
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t count);
extern "C" void AITimer_SaveGame(void* self, void* other);

struct Cls_1410f0300_a {
    uint32_t unk00;
    uint32_t value;
};

struct Cls_1410f0300_b {
    uint8_t unk00[8];
    void* data;
    uint32_t unk10;
    uint32_t size;
};

extern "C" void CombatBehaviorImmediateFallbackSelector_SaveGame(Cls_1410f0300_a* self, Cls_1410f0300_b* other)
{
    uint32_t value = self->value;
    uint32_t newSize = other->size + 4;
    if (newSize > other->unk10) {
        BGSSaveGameBuffer_ExpandBuffer(other, newSize);
    }
    uint32_t idx = other->size;
    *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(other->data) + idx) = value;
    other->size = newSize;
    AITimer_SaveGame(&self->unk00 + 2, other);
}
}   // namespace f4m_1410f0300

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

// @f4 0x1410f03a0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorImmediateFallbackSelector<NextChildSelector> >::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_1410f03b0 {
struct ByteBuffer_1410f03b0 {
    void* vtable;        
    char* data;          
    uint32_t size;       
    uint32_t position;   
};

struct BufferOwner_1410f03b0 {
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
    uint32_t offset;     
};

struct SourceWithCursor_1410f03b0 {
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

void BGSSaveGameBuffer_ExpandBuffer(ByteBuffer_1410f03b0* buffer, uint32_t newSize);
void* AITimer_SaveGame(void* target, void* value);

void* CombatBehaviorTreeNodeObjectBase_SaveGame(BufferOwner_1410f03b0* owner, SourceWithCursor_1410f03b0* source, ByteBuffer_1410f03b0* buffer)
{
    char* entries = reinterpret_cast<char*>(source->unk00 + source->offset);
    uint32_t value = *reinterpret_cast<uint32_t*>(entries + 4);
    uint32_t newPosition = buffer->position + 4;
    if (newPosition > buffer->size)
        BGSSaveGameBuffer_ExpandBuffer(buffer, newPosition);
    *reinterpret_cast<uint32_t*>(buffer->data + buffer->position) = value;
    buffer->position = newPosition;
    return AITimer_SaveGame(entries + 8, buffer);
}
}   // namespace f4m_1410f03b0

// @f4 0x1410f0410
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForEvent<CombatNewThreatEvent> >::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_1410f0420 {
// The serialized behavior node data.  src: reasoned name
struct NodeData {
    char* base;        // +0x00
    char pad08[0x118];
    uint32_t offset;   // +0x120
};

void* CombatFlagsT_SaveGame(void* data, void* arg);

// Passes the offset part of the node data to the reader.  src: reasoned name
void* CombatBehaviorTreeNodeObjectBase_SaveGame_2(void* self, NodeData* data, void* arg)
{
    uint64_t offset = (uint64_t)data->offset + 4;
    return CombatFlagsT_SaveGame((void*)((uintptr_t)data->base + offset), arg);
}
}   // namespace f4m_1410f0420

// @f4 0x1410f0430
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAvoidThreat>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_1410f0440 {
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
void CombatBehaviorAvoidThreat_SaveGame(void* element, void* arg);

// Resolves the source's element and forwards it.
void CombatBehaviorTreeNodeObjectBase_SaveGame_3(void* unused, LookupSource* source, void* arg)
{
    CombatBehaviorAvoidThreat_SaveGame(static_cast<char*>(source->unk000) + source->unk120, arg);
}
}   // namespace f4m_1410f0440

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

// @f4 0x1410f04b0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorDodgeThreat>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_1410f04c0 {
struct Context;
struct Arg;

// A block with a base pointer and a stored offset at +0x120.  src: reasoned name
struct Blob {
    char* base;
    char unknown008[0x118];
    uint32_t offset;
};

void CombatBehaviorDodgeThreat_SaveGame(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void CombatBehaviorTreeNodeObjectBase_SaveGame_5(Context* context, Blob* blob, Arg* arg)
{
    CombatBehaviorDodgeThreat_SaveGame(blob->base + blob->offset, arg);
}
}   // namespace f4m_1410f04c0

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

// @f4 0x1410f0530
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorResetResource>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_1410f0540 {
struct Context;
struct Arg;

// A block with a base pointer and a stored offset at +0x120.  src: reasoned name
struct Blob {
    char* base;
    char unknown008[0x118];
    uint32_t offset;
};

void CombatBehaviorResetResource_SaveGame(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void CombatBehaviorTreeNodeObjectBase_SaveGame_7(Context* context, Blob* blob, Arg* arg)
{
    CombatBehaviorResetResource_SaveGame(blob->base + blob->offset, arg);
}
}   // namespace f4m_1410f0540

// @f4 0x1410f0550
// CombatBehaviorWaitForEventBase<CombatBehaviorWaitForEvent<CombatNewThreatEvent>,CombatNewThreatEvent>::SaveGame   combatbehaviorflowcontrol.inl:405
namespace f4m_1410f0560 {
struct Object;

struct Object
{
    uint8_t pad0[0x4];
    unsigned char m4; // +0x4
};

void CombatFlagsT_SaveGame(void*);

void CombatBehaviorWaitForEventBase_SaveGame(Object* apArg1)
{
    CombatFlagsT_SaveGame(&apArg1->m4);
}
}   // namespace f4m_1410f0560

// @f4 0x1410f0560
// CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard> >::SaveGame   combatpath.inl:175
namespace f4m_1410f0570 {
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
}   // namespace f4m_1410f0570

// @f4 0x1410f05c0
// CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>::SaveGame   combatpath.inl:196
namespace f4m_1410f05d0 {
class BGSSaveFormBuffer;

class PathingObject
{
public:
    virtual ~PathingObject();

    long refCount;  // 08
};

struct PathingObjectPointer
{
    PathingObject* object;

    void Release()
    {
        PathingObject* current = object;
        if (current && !_InterlockedDecrement(&current->refCount))
            delete current;
    }
};

class BSPathingStreamWrite
{
public:
    virtual ~BSPathingStreamWrite();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void WriteObject(const PathingObjectPointer& object);
};

// Stack image of a PathingStreamSaveGame (vtable and save buffer).
struct PathingStreamSaveGameData
{
    const void* const* vtable;
    BGSSaveFormBuffer* buffer;
};

void PathingStreamSaveGame_ctor(PathingStreamSaveGameData* stream, BGSSaveFormBuffer* buffer);
void PathingStreamSaveGame_dtor(PathingStreamSaveGameData* stream);

struct PathingPart08
{
    void* unk00;
    void* unk08;

    void CombatPathingGoalPolicyAvoidThreat_SaveGame(BGSSaveFormBuffer* buffer);
};

struct PathingPart18
{
    void CombatPathingSearchPolicyStandard_SaveGame(BGSSaveFormBuffer* buffer);
};

struct PathingSaveOwner
{
    PathingObject* object;  // 00
    PathingPart08 part08;   // 08
    PathingPart18 part18;   // 18

    void CombatPathRequestGeneric_SaveGame(BGSSaveFormBuffer* buffer);
};

// Writes the owned pathing object through a save-game pathing stream, then saves both parts.
void PathingSaveOwner::CombatPathRequestGeneric_SaveGame(BGSSaveFormBuffer* buffer)
{
    {
        PathingStreamSaveGameData stream;
        PathingStreamSaveGame_ctor(&stream, buffer);
        PathingObjectPointer copy;
        copy.object = object;
        if (copy.object)
            _InterlockedIncrement(&copy.object->refCount);
        reinterpret_cast<BSPathingStreamWrite*>(&stream)->WriteObject(copy);
        copy.Release();
        PathingStreamSaveGame_dtor(&stream);
    }
    part08.CombatPathingGoalPolicyAvoidThreat_SaveGame(buffer);
    part18.CombatPathingSearchPolicyStandard_SaveGame(buffer);
}
}   // namespace f4m_1410f05d0

// @f4 0x1410f0650
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::SaveGame   combatpath.inl:53
namespace f4m_1410f0660 {
extern "C" {
void CombatSharedPathT_SaveGame(void* p, void* arg);
void CombatPathRequestGeneric_SaveGame(void* p, void* arg);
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
    CombatSharedPathT_SaveGame(self, arg);
    CombatPathRequestGeneric_SaveGame(self + 208, arg);
    if (*reinterpret_cast<uint32_t*>(self + 184) == 8) {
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
}   // namespace f4m_1410f0660

// @f4 0x1410f0720
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::SaveGame   combatpath.inl:53
namespace f4m_1410f0730 {
extern "C" {
void CombatSharedPathT_SaveGame_2(void* p, void* arg);
void CombatPathRequestGeneric_SaveGame(void* p, void* arg);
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
    CombatSharedPathT_SaveGame_2(self, arg);
    CombatPathRequestGeneric_SaveGame(self + 152, arg);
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
}   // namespace f4m_1410f0730

// @f4 0x1410f07f0
// CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::SaveGame   combatpath.inl:53
namespace f4m_1410f0800 {
extern "C" {
void CombatCoveredPath_SaveGame(void* p, void* arg);
void CombatPathRequestGeneric_SaveGame(void* p, void* arg);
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
    CombatCoveredPath_SaveGame(self, arg);
    CombatPathRequestGeneric_SaveGame(self + 120, arg);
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
}   // namespace f4m_1410f0800

// @f4 0x1410f08c0
// CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::SaveGame   combatpath.inl:53
namespace f4m_1410f08d0 {
extern "C" {
void CombatPath_SaveGame(void* p, void* arg);
void CombatPathRequestGeneric_SaveGame(void* p, void* arg);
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

void CombatPathT_SaveGame_4(uint8_t* self, void* arg)
{
    CombatPath_SaveGame(self, arg);
    CombatPathRequestGeneric_SaveGame(self + 64, arg);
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
}   // namespace f4m_1410f08d0

// @f4 0x1410f0990
// CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>::SaveGame   combatpathingrequestgeneric.inl:62
namespace f4m_1410f09a0 {
struct Object;

struct Member168_Object
{
	char data[0x10];
};

struct Member178_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x168];
	Member168_Object k168;
	Member178_Object k178;
};

void CombatPathingRequest_SaveGame();
void CombatPathingGoalPolicyAvoidThreat_SaveGame(void*, unsigned __int64);
void CombatPathingSearchPolicyStandard_SaveGame(void*, unsigned __int64);

void CombatPathingRequestGeneric_SaveGame(Object* apThis, unsigned __int64 auiArg1)
{
	CombatPathingRequest_SaveGame();
	CombatPathingGoalPolicyAvoidThreat_SaveGame(&apThis->k168, auiArg1);
	CombatPathingSearchPolicyStandard_SaveGame(&apThis->k178, auiArg1);
}
}   // namespace f4m_1410f09a0

// @f4 0x1410f09d0
// CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextAvoidThreat,CombatBehaviorContextBase> >::SaveGame   combatblackboard.inl:623
namespace f4m_1410f09e0 {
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
}   // namespace f4m_1410f09e0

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

// @f4 0x1410f1000
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::SetupDestination   combatpath.h:269
namespace f4m_1410f1010 {
// src: reasoned name

void* CombatPathDestinationNone_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination(char* rcx)
{
    return CombatPathDestinationNone_SetupRequest(rcx + 256, rcx);
}
}   // namespace f4m_1410f1010

// @f4 0x1410f1010
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::SetupDestination   combatpath.h:269
namespace f4m_1410f1020 {
// src: reasoned name

void* CombatPathDestinationNone_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_2(char* rcx)
{
    return CombatPathDestinationNone_SetupRequest(rcx + 200, rcx);
}
}   // namespace f4m_1410f1020

// @f4 0x1410f1020
// CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::SetupDestination   combatpath.h:269
namespace f4m_1410f1030 {
// src: reasoned name

void* CombatPathDestinationNone_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_3(char* rcx)
{
    return CombatPathDestinationNone_SetupRequest(rcx + 168, rcx);
}
}   // namespace f4m_1410f1030

// @f4 0x1410f1030
// CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::SetupDestination   combatpath.h:269
namespace f4m_1410f1040 {
// src: reasoned name

void* CombatPathDestinationNone_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_4(char* rcx)
{
    return CombatPathDestinationNone_SetupRequest(rcx + 112, rcx);
}
}   // namespace f4m_1410f1040

// @f4 0x1410f1040
// CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard> >::SetupRequest   combatpath.h:302
namespace f4m_1410f1050 {
// Does nothing (an empty override or callback).
void CombatPathRequest_SetupRequest()
{
}
}   // namespace f4m_1410f1050

// @f4 0x1410f1050
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::SetupRequest   combatpath.h:270
namespace f4m_1410f1060 {
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest()
{
}
}   // namespace f4m_1410f1060

// @f4 0x1410f1060
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::SetupRequest   combatpath.h:270
namespace f4m_1410f1070 {
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_2()
{
}
}   // namespace f4m_1410f1070

// @f4 0x1410f1070
// CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::SetupRequest   combatpath.h:270
namespace f4m_1410f1080 {
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_3()
{
}
}   // namespace f4m_1410f1080

// @f4 0x1410f1080
// CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::SetupRequest   combatpath.h:270
namespace f4m_1410f1090 {
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_4()
{
}
}   // namespace f4m_1410f1090

// @f4 0x1410f1090
// CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>::SetupSearch   combatpathingrequestgeneric.inl:30
namespace f4m_1410f10a0 {
struct CombatPathingRequest;

struct AvoidThreatSettings
{
    uint64_t data[2];
};

struct StandardSearchSettings
{
    uint64_t data[3];
};

struct PathingPolicySettings
{
    AvoidThreatSettings avoidThreat;
    StandardSearchSettings standardSearch;
};

struct CombatPathingSetup
{
    bool CombatPathingRequestGeneric_SetupSearch(CombatPathingRequest& request);

    const PathingPolicySettings& PolicySettings() const
    {
        return *reinterpret_cast<const PathingPolicySettings*>(
            reinterpret_cast<const unsigned char*>(this) + 0x168);
    }
};

bool CombatPathingRequest_SetupSearch(CombatPathingSetup* setup, CombatPathingRequest& request);
AvoidThreatSettings* CombatNavmeshSearch_GetGoalPolicy(CombatPathingRequest& request);
StandardSearchSettings* CombatNavmeshSearch_GetSearchPolicy(CombatPathingRequest& request);

bool CombatPathingSetup::CombatPathingRequestGeneric_SetupSearch(CombatPathingRequest& request)
{
    const bool ready = CombatPathingRequest_SetupSearch(this, request);
    if (ready)
    {
        if (AvoidThreatSettings* settings = CombatNavmeshSearch_GetGoalPolicy(request))
            memcpy(settings, &PolicySettings().avoidThreat, sizeof(*settings));
        if (StandardSearchSettings* settings = CombatNavmeshSearch_GetSearchPolicy(request))
            memcpy(settings, &PolicySettings().standardSearch, sizeof(*settings));
    }
    return ready;
}
}   // namespace f4m_1410f10a0

// @f4 0x1410f1200
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::StartRequest   combatpath.h:271
namespace f4m_1410f1210 {
// src: reasoned name

void* CombatPathRequest_Start(void*, void*);

void* CombatPathT_StartRequest(char* rcx)
{
    return CombatPathRequest_Start(rcx + 208, rcx);
}
}   // namespace f4m_1410f1210

// @f4 0x1410f1210
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::StartRequest   combatpath.h:271
namespace f4m_1410f1220 {
// src: reasoned name

void* CombatPathRequest_Start(void*, void*);

void* CombatPathT_StartRequest_2(char* rcx)
{
    return CombatPathRequest_Start(rcx + 152, rcx);
}
}   // namespace f4m_1410f1220

// @f4 0x1410f1220
// CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::StartRequest   combatpath.h:271
namespace f4m_1410f1230 {
// src: reasoned name

void* CombatPathRequest_Start(void*, void*);

void* CombatPathT_StartRequest_3(char* rcx)
{
    return CombatPathRequest_Start(rcx + 120, rcx);
}
}   // namespace f4m_1410f1230

// @f4 0x1410f1230
// CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::StartRequest   combatpath.h:271
namespace f4m_1410f1240 {
// src: reasoned name

void* CombatPathRequest_Start(void*, void*);

void* CombatPathT_StartRequest_4(char* rcx)
{
    return CombatPathRequest_Start(rcx + 64, rcx);
}
}   // namespace f4m_1410f1240

// @f4 0x1410f1240
// CombatNavmeshSearchT<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::StartSearch   combatpathbuilder.inl:361
namespace f4m_1410f1250 {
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
}   // namespace f4m_1410f1250

// @f4 0x1410f1290
// CombatNavmeshSearchT<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>::StartSearch   combatpathbuilder.inl:361
namespace f4m_1410f12a0 {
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
}   // namespace f4m_1410f12a0

// @f4 0x1410f12f0
// CombatBehaviorImmediateFallbackSelector<NextChildSelector>::Update   combatbehaviorflowcontrol.inl:134
namespace f4m_1410f1300 {
// src: PC_PDB_2019 0x1410f1300 (declaration types; members are read and written at byte offsets)

class CombatBehaviorThread {
public:
    enum RESULT { kSucceeded = 0, kFailed = 1 };

    void Ascend();
    void SetFailed(bool failed);

    bool IsFailed() const { return result == kFailed; }

    uint8_t unk000[0x148];
    uint32_t result;  // 148
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;  // the combat behavior thread running on this thread
extern float AITimer_fTimer;                                     // current combat time

class NextChildSelector {
};

template <class T>
class CombatBehaviorFallbackSelector {
public:
    void Enter();

    void Update()
    {
        if (CombatBehaviorController_pCurrentThread->IsFailed()) {
            CombatBehaviorController_pCurrentThread->SetFailed(false);
            Enter();
        } else {
            CombatBehaviorController_pCurrentThread->Ascend();
        }
    }

    uint8_t unk00;      // 00
    T selector;         // 01
    uint32_t childIndex;  // 04
};

template <class T>
class CombatBehaviorImmediateFallbackSelector : public CombatBehaviorFallbackSelector<T> {
public:
    void Update();

    float startTime;  // 08
    float duration;   // 0C
};

template <>
void CombatBehaviorImmediateFallbackSelector<NextChildSelector>::Update()
{
    if (CombatBehaviorController_pCurrentThread->IsFailed() && !((duration + startTime) - AITimer_fTimer >= 0.0f)) {
        CombatBehaviorThread* thread = CombatBehaviorController_pCurrentThread;
        thread->SetFailed(true);
        thread->Ascend();
    } else {
        CombatBehaviorFallbackSelector<NextChildSelector>::Update();
    }
}
}   // namespace f4m_1410f1300

// @f4 0x1410f1380
// CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAvoidThreat,bool (__cdecl CombatBehaviorContextAvoidThreat::   combatbehaviortreenode.inl:181
namespace f4m_1410f1390 {
struct CombatBehaviorTreeNode;
struct CombatBehaviorStack {
    unsigned char* pBuffer;
    unsigned int uiBufferSize, uiSize;
};
struct BehaviorFrame {
    const CombatBehaviorTreeNode* node;
    unsigned int offset;
};
struct BehaviorFrames {
    unsigned int capacity;
    union { BehaviorFrame* heap; BehaviorFrame local[16]; } storage;
    unsigned int size;
    const BehaviorFrame* data() const {
        return (capacity & 0x80000000) ? storage.local : storage.heap;
    }
};
class CombatBehaviorThread {
public:
    struct ObjectPtr {
        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };
    static CombatBehaviorThread* Current();
    CombatBehaviorStack Stack;
    BehaviorFrames StackFrameArray;
    unsigned int uiStackPosition;
    ObjectPtr ContextPtr;
    const void* pActiveNode;
    char pad140[8];
    int eStatus;
    void Ascend();
    void Descend(unsigned int auiChild);
};
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
inline CombatBehaviorThread* CombatBehaviorThread::Current(){return CombatBehaviorController_pCurrentThread;}
class CombatBehaviorContextAvoidThreat {};
struct OpNot {};
template<class Context, class F> class CombatBehaviorMemberFunc {
public:
    F Function;
};
template<class E, class Op> class CombatBehaviorUnaryExpression {
public:
    E Operand;
};
template<class E> class CombatBehaviorExpression {
public:
    E Expression;
};
template<class Context> inline Context* CurrentBehaviorContext() {
    CombatBehaviorThread::ObjectPtr c = CombatBehaviorThread::Current()->ContextPtr;
    return reinterpret_cast<Context*>(c.pThread->Stack.pBuffer + c.pThread->StackFrameArray.data()[c.uiStackIndex].offset);
}
struct CombatBehaviorTreeNode {
    virtual ~CombatBehaviorTreeNode();
    char pad08[0x20];
};
template<class E> class CombatBehaviorTreeNodeEvaluateFunction : public CombatBehaviorTreeNode {
public:
    E Value;
    virtual void Update(CombatBehaviorThread* apThread) const;
};
// src: PC_PDB_2019 0x1410f1390
template<>
void CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAvoidThreat, bool (CombatBehaviorContextAvoidThreat::*)()>, OpNot> > >::Update(CombatBehaviorThread* apThread) const {
    const void* pNode = apThread->pActiveNode;
    if (!(!(CurrentBehaviorContext<CombatBehaviorContextAvoidThreat>()->*Value.Expression.Operand.Function)()))
        apThread->eStatus = 1;
    if (pNode == apThread->pActiveNode)
        apThread->Ascend();
}
}   // namespace f4m_1410f1390

// @f4 0x1410f1410
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorImmediateFallbackSelector<NextChildSelector> >::Update   combatbehaviortreenode.inl:38
namespace f4m_1410f1420 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1410f1420 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorImmediateFallbackSelector_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1410f1420 {
    void CombatBehaviorTreeNodeObjectBase_Update(BehaviorThread1410f1420* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1410f1420::CombatBehaviorTreeNodeObjectBase_Update(BehaviorThread1410f1420* thread)
{
    CombatBehaviorImmediateFallbackSelector_Update(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1410f1420

// @f4 0x1410f1420
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForEvent<CombatNewThreatEvent> >::Update   combatbehaviortreenode.inl:38
namespace f4m_1410f1430 {
struct Ptr {
    unsigned __int64 m_base;
    char m_pad_0x8[0x118];
    unsigned m_off;
};

extern "C" void CombatBehaviorWaitForEventBase_Update(unsigned __int64, Ptr*);
void CombatBehaviorTreeNodeObjectBase_Update_2(int, Ptr* p) { CombatBehaviorWaitForEventBase_Update(p->m_off + p->m_base, p); }
}   // namespace f4m_1410f1430

// @f4 0x1410f1430
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAvoidThreat>::Update   combatbehaviortreenode.inl:38
namespace f4m_1410f1440 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1410f1440 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorAvoidThreat_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1410f1440 {
    void CombatBehaviorTreeNodeObjectBase_Update_3(BehaviorThread1410f1440* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1410f1440::CombatBehaviorTreeNodeObjectBase_Update_3(BehaviorThread1410f1440* thread)
{
    CombatBehaviorAvoidThreat_Update(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1410f1440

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

// @f4 0x1410f1490
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorDodgeThreat>::Update   combatbehaviortreenode.inl:38
namespace f4m_1410f14a0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1410f14a0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorDodgeThreat_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1410f14a0 {
    void CombatBehaviorTreeNodeObjectBase_Update_5(BehaviorThread1410f14a0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1410f14a0::CombatBehaviorTreeNodeObjectBase_Update_5(BehaviorThread1410f14a0* thread)
{
    CombatBehaviorDodgeThreat_Update(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1410f14a0

// @f4 0x1410f14a0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorEvadeThreat>::Update   combatbehaviortreenode.inl:38
namespace f4m_1410f14b0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1410f14b0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorEvadeThreat_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1410f14b0 {
    void CombatBehaviorTreeNodeObjectBase_Update_6(BehaviorThread1410f14b0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1410f14b0::CombatBehaviorTreeNodeObjectBase_Update_6(BehaviorThread1410f14b0* thread)
{
    CombatBehaviorEvadeThreat_Update(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1410f14b0

// @f4 0x1410f14b0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorResetResource>::Update   combatbehaviortreenode.inl:38
namespace f4m_1410f14c0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1410f14c0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorResetResource_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1410f14c0 {
    void CombatBehaviorTreeNodeObjectBase_Update_7(BehaviorThread1410f14c0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1410f14c0::CombatBehaviorTreeNodeObjectBase_Update_7(BehaviorThread1410f14c0* thread)
{
    CombatBehaviorResetResource_Update(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1410f14c0

// @f4 0x1410f14c0
// CombatBehaviorWaitForEventBase<CombatBehaviorWaitForEvent<CombatNewThreatEvent>,CombatNewThreatEvent>::Update   combatbehaviorflowcontrol.inl:368
namespace f4m_1410f14d0 {
class CombatNewThreatEvent;

class CombatBehaviorThread {
public:
    uint8_t unk00[0x148];
    int iStatus;
    uint32_t unk14c;
    uint32_t uiFlags;
    bool GetAscendingUpdate() const;
    void Ascend();
    void Descend(unsigned int);
    void SetFailed(bool);
    bool IsSucceeded() const { return iStatus == 1; }
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

template <class T>
class CombatFlagsT {
public:
    T flags;
    bool Get0() const { return (flags & 1) != 0; }
    bool Get1() const { return ((flags >> 1) & 1) != 0; }
};

class CombatBehaviorBranch {
public:
    uint32_t unk00;
};

template <class E>
class CombatBehaviorWaitForEvent;

template <class T, class E>
class CombatBehaviorWaitForEventBase : public CombatBehaviorBranch {
public:
    CombatFlagsT<unsigned int> Flags;
    void Update();
};

// src: PC_PDB_2019 0x1410f14d0
template <class T, class E>
void CombatBehaviorWaitForEventBase<T, E>::Update()
{
    CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
    if (pThread->GetAscendingUpdate()) {
        const bool bSucc = CombatBehaviorController_pCurrentThread->IsSucceeded(); if ((bSucc && Flags.Get1()) || (!bSucc && Flags.Get0())) {
            CombatBehaviorController_pCurrentThread->SetFailed(false);
            Flags.flags |= 4;
            pThread->uiFlags |= 1;
        } else {
            CombatBehaviorController_pCurrentThread->Ascend();
        }
    } else {
        CombatBehaviorController_pCurrentThread->Descend(0);
    }
}

template void CombatBehaviorWaitForEventBase<CombatBehaviorWaitForEvent<CombatNewThreatEvent>, CombatNewThreatEvent>::Update();
}   // namespace f4m_1410f14d0

// @f4 0x1410f1570
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextAvoidThreat>::UpdateContext   combatbehaviortreenode.inl:271
namespace f4m_1410f1580 {
extern __declspec(thread) void* volatile CombatBehaviorController_pCurrentThread;
void CreateContextNode_AvoidThreat_SyncThreadSlot() { CombatBehaviorController_pCurrentThread = CombatBehaviorController_pCurrentThread; }
}   // namespace f4m_1410f1580

// @f4 0x1410f15a0
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::UpdateDestination   combatpath.inl:21
namespace f4m_1410f15b0 {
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
}   // namespace f4m_1410f15b0

// @f4 0x1410f15d0
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::UpdateDestination   combatpath.inl:21
namespace f4m_1410f15e0 {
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
}   // namespace f4m_1410f15e0

// @f4 0x1410f1600
// CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::UpdateDestination   combatpath.inl:21
namespace f4m_1410f1610 {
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
}   // namespace f4m_1410f1610

// @f4 0x1410f1630
// CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::UpdateDestination   combatpath.inl:21
namespace f4m_1410f1640 {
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
}   // namespace f4m_1410f1640

// @f4 0x1410f1660
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAvoidThreat,bool (__cdecl CombatBehaviorContextAvoidThreat::*)(void)const> > >::Validate   combatbehaviortreenode.inl:231
namespace f4m_1410f1670 {
// CombatBehaviorTreeConditionalNode_Validate: true if the dword at 0x20 of arg2 equals 1.
// src: reasoned â€” cmp immediate + sete bool test on second arg (L34, Q4).
bool CombatBehaviorTreeConditionalNode_Validate(void* self, void* other) { return *(int*)((char*)other + 0x20) == 1; }
}   // namespace f4m_1410f1670

// @f4 0x1410f1670
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextAvoidThreat>::Validate   combatbehaviortreenode.inl:319
namespace f4m_1410f1680 {
// CombatBehaviorTreeCreateContextNode_Validate: true if the dword at 0x20 of arg2 equals 1.
// src: reasoned â€” cmp immediate + sete bool test on second arg (L34, Q4).
bool CombatBehaviorTreeCreateContextNode_Validate(void* self, void* other) { return *(int*)((char*)other + 0x20) == 1; }
}   // namespace f4m_1410f1680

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

// @f4 0x1410f1690
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForEvent<CombatNewThreatEvent> >::Validate   combatbehaviortreenode.h:89
namespace f4m_1410f16a0 {
class CombatNewThreatEvent;

template <class T> class CombatBehaviorTreeNodeObjectBase;

template <class T> class CombatBehaviorWaitForEvent;

struct CombatBehaviorThread;

bool CombatBehaviorBranch_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 1

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForEvent<CombatNewThreatEvent>>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 1.
bool CombatBehaviorTreeNodeObjectBase_Validate_2(CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForEvent<CombatNewThreatEvent>>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorBranch_Validate(thread);
}
}   // namespace f4m_1410f16a0

// @f4 0x1410f16a0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAvoidThreat>::Validate   combatbehaviortreenode.h:89
namespace f4m_1410f16b0 {
class CombatBehaviorAvoidThreat;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorAvoidThreat>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_3(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAvoidThreat>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace f4m_1410f16b0

// @f4 0x1410f16b0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAvoidThreatCover>::Validate   combatbehaviortreenode.h:89
namespace f4m_1410f16c0 {
class CombatBehaviorAvoidThreatCover;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorAvoidThreatCover>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_4(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAvoidThreatCover>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace f4m_1410f16c0

// @f4 0x1410f16c0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorDodgeThreat>::Validate   combatbehaviortreenode.h:89
namespace f4m_1410f16d0 {
class CombatBehaviorDodgeThreat;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorDodgeThreat>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_5(CombatBehaviorTreeNodeObjectBase<CombatBehaviorDodgeThreat>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace f4m_1410f16d0

// @f4 0x1410f16d0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorEvadeThreat>::Validate   combatbehaviortreenode.h:89
namespace f4m_1410f16e0 {
class CombatBehaviorEvadeThreat;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorEvadeThreat>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_6(CombatBehaviorTreeNodeObjectBase<CombatBehaviorEvadeThreat>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace f4m_1410f16e0

// @f4 0x1410f16e0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorResetResource>::Validate   combatbehaviortreenode.h:89
namespace f4m_1410f16f0 {
class CombatBehaviorResetResource;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorResetResource>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_7(CombatBehaviorTreeNodeObjectBase<CombatBehaviorResetResource>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace f4m_1410f16f0

// @f4 0x1410f16f0
// BSTArray<NiPointer<CombatThreat>,BSTArrayHeapAllocator>::begin   bstarray.inl:276
namespace f4m_1410f1700 {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source_1410f1700 {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* BSTArray_begin(Source_1410f1700* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace f4m_1410f1700

// @f4 0x1410f1710
// BSTArray<NiPointer<CombatThreat>,BSTArrayHeapAllocator>::end   bstarray.inl:297
namespace f4m_1410f1720 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_end(SourceStruct* self, uint64_t* dest) {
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
}   // namespace f4m_1410f1720

// @f4 0x142abca40
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142abca50 {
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
}   // namespace f4m_142abca50

// @f4 0x142abca70
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142abca80 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142abca80

// @f4 0x142abca80
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142abca90 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142abca90

// @f4 0x142abca90
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142abcaa0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142abcaa0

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

// @f4 0x142abcab0
// `dynamic initializer for 'CombatEventT<CombatNewThreatEvent>::uiEventID''   combatevent.inl:23
namespace f4m_142abcac0 {
extern "C" uint32_t DAT_145a594e0;
extern "C" uint32_t CombatEventT_uiEventID;

extern "C" uint32_t init_uiEventID()
{
    uint32_t value = DAT_145a594e0;
    CombatEventT_uiEventID = value;
    value++;
    DAT_145a594e0 = value;

    return value;
}
}   // namespace f4m_142abcac0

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

// @f4 0x142abcb10
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142abcb20 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142abcb20

// @f4 0x142abcb30
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142abcb40 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142abcb40

// @f4 0x142abcb50
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142abcb60 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142abcb60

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

// @f4 0x142abcc20
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142abcc30 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142abcc30

// @f4 0x142abcc40
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142abcc50 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142abcc50

// @f4 0x142abcc60
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142abcc70 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142abcc70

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

// @f4 0x142bebaf0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bebb00 {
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
void DestroyNiPtrArray_142bebb00() {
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
}   // namespace f4m_142bebb00

// @f4 0x142bebb50
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bebb60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bebb60

// @f4 0x142bebb60
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bebb70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bebb70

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

// @f4 0x142bebbd0
// `BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextAvoidThreat,CombatBehaviorContextBase> > >::QInstance'::`10'::`dynamic atexit destructor
namespace f4m_142bebbe0 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray DAT_145ad8e98;
void BSTArray_DestructItems(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void QInstance_10_destroy_instance()
{
    if (DAT_145ad8e98.heap.data) {
        BSTArray_DestructItems(&DAT_145ad8e98, 0, DAT_145ad8e98.base.size);
        DAT_145ad8e98.heap.Deallocate();
        DAT_145ad8e98.base.size = 0;
    }
    BSTArrayBase_dtor(&DAT_145ad8e98.base);
    BSTArrayHeapAllocator_dtor(&DAT_145ad8e98.heap);
}
}   // namespace f4m_142bebbe0

// @f4 0x142bebc30
// `CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAvoidThreat,bool (__cdecl CombatBehaviorContextAvoidThreat::*)(void)const> > >::GetClassType':
namespace f4m_142bebc40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad8ec0;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type() { BSFixedString_dtor(&DAT_145ad8ec0); }
}   // namespace f4m_142bebc40

// @f4 0x142bebc40
// `CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAvoidThreat,bool (__cdecl CombatBehaviorContextAvoidThreat:
namespace f4m_142bebc50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad8e38;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_2() { BSFixedString_dtor(&DAT_145ad8e38); }
}   // namespace f4m_142bebc50

// @f4 0x142bebc50
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorImmediateFallbackSelector<NextChildSelector> >::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bebc60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad8e28;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_3() { BSFixedString_dtor(&DAT_145ad8e28); }
}   // namespace f4m_142bebc60

// @f4 0x142bebc60
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForEvent<CombatNewThreatEvent> >::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bebc70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad8e18;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_4() { BSFixedString_dtor(&DAT_145ad8e18); }
}   // namespace f4m_142bebc70

// @f4 0x142bebc70
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorAvoidThreat>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bebc80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad8e78;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_5() { BSFixedString_dtor(&DAT_145ad8e78); }
}   // namespace f4m_142bebc80

// @f4 0x142bebc80
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorAvoidThreatCover>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bebc90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad8e68;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_6() { BSFixedString_dtor(&DAT_145ad8e68); }
}   // namespace f4m_142bebc90

// @f4 0x142bebc90
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorDodgeThreat>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bebca0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad8e58;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_7() { BSFixedString_dtor(&DAT_145ad8e58); }
}   // namespace f4m_142bebca0

// @f4 0x142bebca0
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorEvadeThreat>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bebcb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad8e48;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_8() { BSFixedString_dtor(&DAT_145ad8e48); }
}   // namespace f4m_142bebcb0

// @f4 0x142bebcb0
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorResetResource>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bebcc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad8e88;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_9() { BSFixedString_dtor(&DAT_145ad8e88); }
}   // namespace f4m_142bebcc0
