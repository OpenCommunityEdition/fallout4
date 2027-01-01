#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <new>
#include "MemoryManager.h"
#include <type_traits>
#include <stdint.h>
#include "BSSpinLock.h"
#include <cstdint>
#include "BSScrapArray.h"

// @f4 0x1406ebe80
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_1406ebe90 {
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
}   // namespace f4m_1406ebe90

// @f4 0x1406ebea0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_1406ebeb0 {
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
}   // namespace f4m_1406ebeb0

// @f4 0x1406ebee0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_1406ebef0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1406ebef0

// @f4 0x1406ebef0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406ebf00 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3917b636_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406ebf00

// @f4 0x1406ebf40
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406ebf50 {
// A record whose top flag bits give its kind.
struct Record {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    volatile uint32_t flags;
};

// Receiver at 0x100 inside the dispatcher.
struct DispatchSink {
    uint32_t unk00;
};

// Global dispatcher; only the sink at 0x100 is used here.
struct Dispatcher {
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
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(DispatchSink* sink, Record* record);

// Passes a record of kind 0x10000000 or 0x20000000 to the dispatcher's sink; always reports success.
bool lambda_4b841932_op_call(void* unused, Record** recordSlot)
{
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1406ebf50

// @f4 0x1406ebfa0
// <lambda_abd6c73b9a40160612116b5ff68b1ef0>::operator()   aiprocess.h:1380
namespace f4m_1406ebfb0 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_abd6c73b_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_1406ebfb0

// @f4 0x1406ebfd0
// <lambda_c834030c1fa15e36d122400f778fe29e>::operator()   aiprocess.h:1395
namespace f4m_1406ebfe0 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_c834030c_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_1406ebfe0

// @f4 0x1406ebff0
// BGSProcedurePatrol::GetNumParamsExpected   bgsprocedurepatrol.cpp:159
namespace f4m_1406ec000 {
// src: RTTI .?AVBGSProcedurePatrol@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedurePatrol {
public:
    virtual uint32_t BGSProcedurePatrol_GetNumParamsExpected();  // vtable slot 17
};

// Returns the constant 7 for this class.
uint32_t BGSProcedurePatrol::BGSProcedurePatrol_GetNumParamsExpected()
{
    return 7;
}
}   // namespace f4m_1406ec000

// @f4 0x1406ec210
// BGSProcedurePatrol::InitActorLocation   bgsprocedurepatrol.cpp:285
namespace f4m_1406ec220 {
// A form; bit 13 of its flags is tested here.
class TESForm {
public:
    virtual void Unk00() throw();

    bool IsDisabled() const throw() { return (flags >> 13) & 1; }

    uint64_t unk08;
    uint32_t flags;
    uint32_t unk14;
    uint64_t unk18;
};

// The counted part of an object that handles can refer to; the low ten bits of the count are the holders.
class BSHandleRefObject {
public:
    virtual void Unk00() throw();
    virtual void DeleteThis() throw();

    void DecRef() throw()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }

    volatile long refCount;
};

// src: RTTI
class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

// A handle to a reference.
struct ObjectRefHandle {
    ObjectRefHandle() throw() {}
    ObjectRefHandle(const ObjectRefHandle& other) throw() : value(other.value) {}

    uint32_t value;
};

// What a patrol is walking.
struct PatrolTarget {
    bool PatrolActorPackageData_QHasPatrolPoints() throw();
    ObjectRefHandle PatrolActorPackageData_GetCurrentReference() throw();
};

struct PatrolState {
    uint64_t unk00;
    uint64_t unk08;
    PatrolTarget* target;
};

struct ProcedureData {
    uint64_t unk00;
    PatrolState* state;
};

// Where the procedure reports what it will act on.
struct ProcedureResult {
    void BGSVisitProceduresInitActorLocation_SetInitialRef(ObjectRefHandle handle) throw();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    bool usable;
};

bool BSPointerHandleManagerInterface_GetSmartPointer(const ObjectRefHandle* handle, TESObjectREFR** reference) throw();

// The reference a handle stands for, with one count taken on it; null when it is gone.
inline TESObjectREFR* Resolve(const ObjectRefHandle& handle) throw()
{
    TESObjectREFR* reference = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(&handle, &reference);
    return reference;
}
bool TESObjectREFR_IsMarker(TESObjectREFR* reference) throw();

// src: RTTI
class BGSProcedurePatrol {
public:
    virtual void Slot00() throw();
    virtual void Slot01() throw();
    virtual void Slot02() throw();
    virtual void Slot03() throw();
    virtual void Slot04() throw();
    virtual void Slot05() throw();
    virtual void Slot06() throw();
    virtual void Slot07() throw();
    virtual void Slot08() throw();
    virtual void Prepare(ProcedureData* data) throw();
    virtual void BGSProcedurePatrol_InitActorLocation(ProcedureData* data, ProcedureResult* result) throw();
};

// Reports the reference the patrol is at; it counts as unusable when it is disabled.
void BGSProcedurePatrol::BGSProcedurePatrol_InitActorLocation(ProcedureData* data, ProcedureResult* result) throw()
{
    PatrolState* state = data->state;
    if (!state->target->PatrolActorPackageData_QHasPatrolPoints()) {
        Prepare(data);
    }
    ObjectRefHandle handle = state->target->PatrolActorPackageData_GetCurrentReference();
    TESObjectREFR* reference = Resolve(handle);
    if (reference) {
        result->BGSVisitProceduresInitActorLocation_SetInitialRef(handle);
        if (TESObjectREFR_IsMarker(reference) && reference->IsDisabled()) {
            result->usable = false;
        }
        reference->DecRef();
    }
}
}   // namespace f4m_1406ec220

// @f4 0x1406ec2d0
// BGSProcedurePatrol::InitActorAnimPose   bgsprocedurepatrol.cpp:323
namespace f4m_1406ec2e0 {
class Actor;
class BGSPackageDataList;
class BGSProcessContext;
class TESObjectCELL : public TESForm {
public:
  bool TestFlag(unsigned bit) const { return ((iFormFlags >> bit) & 1) != 0; }
};
class TESFurniture : public TESForm {
public:
  bool CanSleepOn();
};
class BSHandleRefObject : public NiRefObject {
public:
  void Release() {
    long count = _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if (!(count & 0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0x88];
  TESObjectCELL *pParentCell;
  char transform[0x20];
  TESForm *pObjectReference;
  bool TestFlag(unsigned bit) const { return ((iFormFlags >> bit) & 1) != 0; }
  bool IsMarker() const;
  bool IsFurniture() const;
  unsigned SetFirstFreeMarkerUsed(Actor &, bool);
};
template <int I, int A> class BSUntypedPointerHandle {};
template <class T, class Base = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle {
public:
  unsigned value;
  BSPointerHandle(const BSPointerHandle &rhs) : value(rhs.value) {}
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  explicit NiPointer(const RefHandle &handle);
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
  void reset() {
    if (ptr) {
      NiPointer previous;
      previous.ptr = ptr;
      ptr = 0;
    }
  }
  T *operator->() const { return ptr; }
  operator T *() const { return ptr; }
  NiPointer &operator=(T *apObject) {
    T *pold = ptr;
    if (pold != apObject) {
      if (apObject)
        apObject->IncRefCount();
      ptr = apObject;
      if (pold)
        pold->Release();
    }
    return *this;
  }
};
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(const BSPointerHandle<T> &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw();
};
struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];
// @f4-second-body 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T> &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned iBits = aHandle.value;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (static_cast<unsigned>(spSmartPointerOut.ptr->m_uiRefCount) >> 11) !=
            iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut.reset();
  }
  return spSmartPointerOut.ptr != 0;
}
template <>
inline NiPointer<TESObjectREFR>::NiPointer(const RefHandle &handle) : ptr(0) {
  BSPointerHandleManagerInterface<TESObjectREFR,
                                  HandleManager>::GetSmartPointer(handle,
                                                                  *this);
}
class AIProcess {
public:
  RefHandle AIProcess_GetCurrentFurniture() const;
};
extern bool BSPointerHandleManagerInterface_IsValid(const RefHandle &);
enum FLY_STATE { kFlyCruising = 2 };
class Actor : public TESObjectREFR {
public:
  char actorData[0x300 - 0xe8];
  AIProcess *pCurrentProcess;
  bool CanUseMount() const;
  void FindHorsetoRideOnLoad();
  void StartFlight(FLY_STATE);
  void UseFurniture(TESObjectREFR *furniture, unsigned index) {
    struct Methods {
      void *preceding[205];
      void (*useFurniture)(Actor *, TESObjectREFR *, unsigned);
    };
    (*reinterpret_cast<Methods **>(this))->useFurniture(this, furniture, index);
  }
};
extern bool Actor_DoesFly(const Actor *);
extern bool Actor_IsPathing(const Actor *);
class PatrolActorPackageData {
public:
  RefHandle GetCurrentReference();
  bool QHasPatrolPoints() const;
};
struct PackageTarget;
class IAITarget {
public:
  char policy[0x18];
  PackageTarget *pTarget;
};
extern void PackageTarget_SetTargType(PackageTarget *, int);
extern void PackageTarget_SetTargReference(PackageTarget *, TESObjectREFR *);
class IProcedureTreeExecState {};
class BGSProcedureSitSleepExecState : public IProcedureTreeExecState {
public:
  void InitSleep(IAITarget *);
  void InitSit(IAITarget *);
};
extern void BGSProcedureTreeExecStateFactory_DestroySafe(IProcedureTreeExecState *);
namespace BSCRC32 {
void GenerateCRC(unsigned &, unsigned __int64, unsigned);
}
struct ExecStateCreator {
  virtual void dummy();
  virtual IProcedureTreeExecState *Create();
};

template <class T> struct Entry {
  BSStringPool::Entry *key;
  T *value;
  Entry *next;
};
template <class T, unsigned N> struct FactoryManager {
  char pad0[0xc];
  unsigned capacity;
  char pad10[8];
  Entry<T> *sentinel;
  Entry<T> local[N];
  Entry<T> *entries;

  __forceinline Entry<T> *Find(const BSFixedString &name) {
    unsigned hash;
    BSCRC32::GenerateCRC(hash, (unsigned __int64)name.pData, 0);
    Entry<T> *found = 0;
    if (entries) {
      Entry<T> *e = entries + (hash & (capacity - 1));
      if (e && e->next) {
        do {
          if (e->key == name.pData) {
            found = e;
            break;
          }
          e = e->next;
          if (!e)
            break;
        } while (e != sentinel);
      }
    }
    return found;
  }
};
extern FactoryManager<ExecStateCreator, 256> &BSTSingletonImplicit_QInstance();
extern BSFixedString BGSTypedItem_TypeName;
struct BGSProcedurePatrolExecState {
  char treeState[0x10];
  PatrolActorPackageData *pPatrolData;
  void *pIdleMarkerState;
  BGSProcedureSitSleepExecState *pSitSleepState;
  IAITarget furniture;
  char travelState[0x32];
  bool bStartFlight;
};
struct BGSProcessContextData {
  Actor *pActor;
  void *pPackage;
  BGSPackageDataList *pPackageDataList;
  char processState[0x1c];
  bool initPose;
};
class BGSProcessContext {
public:
  BGSProcessContextData *pData;
  BGSProcedurePatrolExecState *pExecState;
  Actor &GetActor() const { return *pData->pActor; }
  BGSPackageDataList &GetPackageDataList() const {
    return *pData->pPackageDataList;
  }
};
struct IPackageData {
  virtual ~IPackageData();
  bool bInitialized : 1;
  bool bValue : 1;
};
class BGSProcedureBase {
public:
  class ParameterArray {
  public:
    void *pParams;
  };
  virtual ~BGSProcedureBase();
  virtual void procVf1();
  virtual void procVf2();
  virtual void procVf3();
  virtual void procVf4();
  virtual void procVf5();
  virtual void procVf6();
  virtual void procVf7();
  virtual void procVf8();
  virtual void StartProcedure(BGSProcessContext &arContext) const;
  ParameterArray Params;
};
extern IPackageData *BGSProcedureBase_ParameterArray_GetParam(const BGSProcedureBase::ParameterArray *,
                                   unsigned, BGSPackageDataList &);
class BGSProcedurePatrol : public BGSProcedureBase {
public:
  virtual void InitActorAnimPose(BGSProcessContext &) const throw();
};

// src: PC_PDB_2019 0x1406ec2e0
void BGSProcedurePatrol::InitActorAnimPose(BGSProcessContext &arContext) const
    throw() {
  BGSProcedurePatrolExecState *state = arContext.pExecState;
  Actor *actor = arContext.pData->pActor;
  if (!arContext.pData->initPose)
    return;
  if (!state->pPatrolData->QHasPatrolPoints())
    StartProcedure(arContext);
  IPackageData *ride =
      BGSProcedureBase_ParameterArray_GetParam(&Params, 4, arContext.GetPackageDataList());
  if ((ride ? ride->bValue : false) && actor->CanUseMount())
    actor->FindHorsetoRideOnLoad();
  state->bStartFlight = false;
  NiPointer<TESObjectREFR> sppatrolDestination(
      state->pPatrolData->GetCurrentReference());
  if (sppatrolDestination.ptr) {
    TESObjectREFR *destination = sppatrolDestination.ptr;
    TESObjectCELL *cell = actor->pParentCell;
    AIProcess *process = actor->pCurrentProcess;
    bool skyCell = Actor_DoesFly(actor) && cell ? cell->TestFlag(13) : false;
    bool inFurniture = Actor_DoesFly(actor) && process
                           ? BSPointerHandleManagerInterface_IsValid(process->AIProcess_GetCurrentFurniture())
                           : false;
    if ((destination->IsMarker() && destination->TestFlag(13)) ||
        (skyCell && !inFurniture)) {
      state->bStartFlight = true;
      actor->StartFlight(kFlyCruising);
    } else if (destination->IsFurniture() && !Actor_IsPathing(actor)) {
      unsigned marker =
          destination->SetFirstFreeMarkerUsed(arContext.GetActor(), true);
      if (marker != ~0u) {
        BGSProcedureTreeExecStateFactory_DestroySafe(state->pSitSleepState);
        TESFurniture *furniture =
            static_cast<TESFurniture *>(destination->pObjectReference);
        IProcedureTreeExecState *newState = 0;
        Entry<ExecStateCreator> *entry = BSTSingletonImplicit_QInstance().Find(BGSTypedItem_TypeName);
        if (entry && entry->value)
          newState = entry->value->Create();
        state->pSitSleepState =
            static_cast<BGSProcedureSitSleepExecState *>(newState);
        PackageTarget *target = state->furniture.pTarget;
        PackageTarget_SetTargType(target, 0);
        PackageTarget_SetTargReference(target, destination);
        if (furniture->CanSleepOn())
          state->pSitSleepState->InitSleep(&state->furniture);
        else
          state->pSitSleepState->InitSit(&state->furniture);
        arContext.pData->pActor->UseFurniture(destination, marker);
      }
    }
  }
}
}   // namespace f4m_1406ec2e0

// @f4 0x1406ec580
// BGSProcedurePatrol::Process   bgsprocedurepatrol.cpp:411
namespace f4m_1406ec590 {
struct Result_1406ec590
{
    uint64_t unk00;
    uint8_t flags;
};

struct Worker_1406ec590
{
    uint8_t unk00[0x300];
    uint64_t unk300;
};

struct Inner_1406ec590
{
    Worker_1406ec590* worker;
    uint8_t unk08[8];
    void* selector;
};

struct Other_1406ec590
{
    uint8_t unk00[0x79];
    uint8_t flag79;
};

struct Context_1406ec590
{
    Inner_1406ec590* inner;
    Other_1406ec590* other;
};

struct Source_1406ec590
{
    uint64_t unk00;
    uint64_t unk08;
};

extern "C" Result_1406ec590* BGSProcedureBase_ParameterArray_GetParam(void* buffer, int type, void* selector);
extern "C" int Actor_GetProcessLevel(Worker_1406ec590* worker);
extern "C" void BGSProcedurePatrol_ProcessLow(Source_1406ec590* source, Context_1406ec590* context);
extern "C" void BGSProcedurePatrol_ProcessHigh(Source_1406ec590* source, Context_1406ec590* context);
extern "C" void BGSProcedurePatrol_ProcessStaticPath(Source_1406ec590* source, Context_1406ec590* context);

// src: PC_PDB_2019 0x1406ec590
void BGSProcedurePatrol_Process(Source_1406ec590* source, Context_1406ec590* context)
{
    Inner_1406ec590* inner = context->inner;
    void* selector = inner->selector;
    Worker_1406ec590* worker = inner->worker;

    Result_1406ec590* result = BGSProcedureBase_ParameterArray_GetParam(&source->unk08, 5, selector);
    uint8_t flag;
    if (result != 0)
        flag = (result->flags >> 1) & 1;
    else
        flag = 0;

    Other_1406ec590* other = context->other;
    if (flag == 0) {
        if (worker->unk300 == 0)
            return;
        int kind = Actor_GetProcessLevel(worker);
        if (kind < 0)
            return;
        if (kind > 1) {
            if (kind > 3)
                return;
            if (other->flag79 != 0)
                return;
            BGSProcedurePatrol_ProcessLow(source, context);
        } else {
            BGSProcedurePatrol_ProcessHigh(source, context);
        }
    } else {
        if (other->flag79 != 0)
            return;
        BGSProcedurePatrol_ProcessStaticPath(source, context);
    }
}
}   // namespace f4m_1406ec590

// @f4 0x1406ec640
// BGSProcedurePatrol::InitSDM   bgsprocedurepatrol.cpp:164
namespace f4m_1406ec650 {
class BGSProcedurePatrol; // src: RTTI
class IProcedure;         // src: RTTI

class BSFixedString // src: RTTI
{
public:
    uint64_t data;

    void Assign( const char* text );
};

template <class Derived, class Base>
struct BSTDerivedCreator {}; // src: RTTI

struct ProcedureFactoryTable; // src: reasoned

extern "C" BSFixedString* BSFixedString_ctor( BSFixedString* outStr, const char* text );
extern "C" void           BSFixedString_op_assign( BSFixedString* dst, const BSFixedString* src );
extern "C" void           BSFixedString_dtor( BSFixedString* str );
extern "C" void           BSCRC32_GenerateCRC( uint32_t* outHash, uint64_t key, uint32_t seed );
extern "C" bool           BSTScatterTableKernel_SetAt(
    ProcedureFactoryTable* table,
    void*                  entries,
    uint32_t               hash,
    const BSFixedString*   key,
    void* const*           value,
    bool*                  existingOut );
extern "C" void BSTScatterTableBase_Rehash( ProcedureFactoryTable* table );
extern "C" int  atexit_f( void ( *func )() );

inline void BSFixedString::Assign( const char* text )
{
    BSFixedString temp;
    BSFixedString_op_assign( this, BSFixedString_ctor( &temp, text ) );
    BSFixedString_dtor( &temp );
}

struct ProcedureFactoryTable // src: reasoned
{
    uint8_t headerBytes[0x1818];
    void*   entries;
};

template <class Key, class Base, unsigned int Capacity>
class BSTCreateFactoryManager // src: RTTI
{
public:
    uint64_t              headerWord00;
    ProcedureFactoryTable table;
};

typedef BSTCreateFactoryManager<BSFixedString, IProcedure, 256> ProcedureFactoryManager;
typedef BSTDerivedCreator<BGSProcedurePatrol, IProcedure>       ProcedurePatrolCreator;

extern "C" ProcedureFactoryManager* BSTSingletonImplicit_QInstance_2();

extern "C" BSFixedString BGSProcedureTyped_ProcedureTypeName;
extern "C" uint64_t      autoRegBGSProcedurePatrol_f;
extern "C" uint32_t      DAT_145a05708;
extern "C" void          InitSDM_2_destroy_autoRegBGSProcedurePatrol();

template <class Creator, class FactoryManager>
class AutoRegisterFactory // src: RTTI
{
public:
    AutoRegisterFactory() {}
    virtual void Create() {}
};

template <class Product, class FactoryManager>
class AutoRegisterCreator // src: RTTI
    : public AutoRegisterFactory<BSTDerivedCreator<Product, IProcedure>, FactoryManager>
{
public:
    AutoRegisterCreator() {}
};

void RegisterProcedurePatrolFactory() // src: RTTI
{
    BGSProcedureTyped_ProcedureTypeName.Assign( "Patrol" );

    if ( ( DAT_145a05708 & 1 ) == 0 )
    {
        DAT_145a05708 |= 1;
        void* self = new ( &autoRegBGSProcedurePatrol_f )
            AutoRegisterFactory<ProcedurePatrolCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &BSTSingletonImplicit_QInstance_2()->table;
        uint32_t               crc;
        BSCRC32_GenerateCRC( &crc, BGSProcedureTyped_ProcedureTypeName.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !BSTScatterTableKernel_SetAt( table, table->entries, hash, &BGSProcedureTyped_ProcedureTypeName, &self, &existing ) )
        {
            BSTScatterTableBase_Rehash( table );
        }
        new ( &autoRegBGSProcedurePatrol_f ) AutoRegisterCreator<BGSProcedurePatrol, ProcedureFactoryManager>();
        atexit_f( &InitSDM_2_destroy_autoRegBGSProcedurePatrol );
    }
}
}   // namespace f4m_1406ec650

// @f4 0x1406edd90
// BGSProcedurePatrol::BuildAppropriatePathingRequest   bgsprocedurepatrol.cpp:1334
namespace f4m_1406edda0 {
extern __declspec(thread) int etMemContextS;   // thread-local memory context tag
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern const float DAT_142c48d68;

struct Actor;
struct TESObjectREFR;

// src: PDB 1.10.155
struct BGSProcessParams { Actor* rProcessingActor; };
// src: PDB 1.10.155
struct BGSProcessContext { BGSProcessParams* rParams; };

// src: PDB 1.10.155
struct Actor {
    void** vtable;                  // 0x00
    char pad0[0x130 - 8];
    uint32_t nFlyState;             // 0x130
};

// src: PDB 1.10.155
struct TESObjectREFR {
    void** vtable;                  // 0x00
    char pad0[0xb8 - 8];
    void* pParentCell;              // 0xb8
    char pad1[0xd0 - 0xc0];
    struct NiPoint3 { float x, y, z; } Location;  // 0xd0
};

// src: PDB 1.10.155
struct PathingRequest {
    void** vtable;                  // 0x00
    volatile long refCount;         // 0x08
    char pad0[0x83 - 0xc];
    uint8_t goalFlags;              // 0x83
};
// src: PDB 1.10.155
struct PathingRequestFly {
    void** vtable;                  // 0x00
    volatile long refCount;         // 0x08
    char pad0[0x140 - 0xc];
    uint32_t hRef;                  // 0x140
};

// BSTSmartPointer<PathingRequest,BSTSmartPointerIntrusiveRefCount>  // src: PDB 1.10.155
struct PathingRequestPtr { PathingRequest* pPtr; };

// The vtable tail holding the DoesFloat virtual.  // src: reasoned
struct ActorVTable {
    char pad0[0x2d0];
    bool (*DoesFloat)(void*);
};

typedef void (__fastcall* RequestDtor)(PathingRequest*, int);



extern void MemoryManager_UpdateInitState(void* pool, void* fence);          // MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void* MemoryManager_Allocate(void* pool, uint64_t size, unsigned align, bool clear);  // MemoryManager::Allocate  // src: PDB 1.10.155
extern void* PathingRequestFly_ctor(void* mem);                       // PathingRequestFly::PathingRequestFly  // src: PDB 1.10.155
extern void* PathingRequest_ctor(void* mem);                       // PathingRequest::PathingRequest  // src: PDB 1.10.155
extern void* TESObjectREFR_GetHandle(void* actor, void* out);          // TESObjectREFR::GetHandle  // src: PDB 1.10.155
extern void* TESObjectREFR_GetWorldSpace(TESObjectREFR* refr);             // TESObjectREFR::GetWorldspace  // src: PDB 1.10.155
extern void Actor_BuildRequest(Actor* actor, PathingRequestPtr* request, void* location,
                          void* cell, void* world, float radius, void* avoid, bool flag);  // Actor::BuildRequest  // src: PDB 1.10.155
extern bool TESObjectREFR_IsMarker(TESObjectREFR* refr);              // TESObjectREFR::IsMarker  // src: PDB 1.10.155

void BGSProcedurePatrol_BuildAppropriatePathingRequest(void* self, BGSProcessContext* context, TESObjectREFR* refr,
                   float patrolRadius, PathingRequestPtr* spRequest)
{
    struct TagSave { int value; } savedTag;
    savedTag.value = etMemContextS;
    etMemContextS = 0x4a;
    float radius = patrolRadius;
    Actor* actor = context->rParams->rProcessingActor;
    PathingRequestPtr* sp = spRequest;

    unsigned flyState = (actor->nFlyState >> 14) & 7;
    if (flyState != 0 && flyState != 5)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        void* mem = MemoryManager_Allocate(DAT_1438cc980, 0x160, 0, false);
        PathingRequestFly* fly;
        if (mem != nullptr)
        {
            fly = (PathingRequestFly*)PathingRequestFly_ctor(mem);
            if (fly != nullptr)
                _InterlockedIncrement(&fly->refCount);
        }
        else
            fly = nullptr;

        uint32_t handleBits;
        uint32_t* handle = (uint32_t*)TESObjectREFR_GetHandle(actor, &handleBits);
        fly->hRef = *handle;

        PathingRequest* previous = sp->pPtr;
        _InterlockedIncrement(&fly->refCount);
        sp->pPtr = (PathingRequest*)fly;
        if (previous != nullptr && _InterlockedDecrement(&previous->refCount) == 0)
            ((RequestDtor)previous->vtable[0])(previous, 1);

        int remaining = _InterlockedDecrement(&fly->refCount);
        radius = DAT_142c48d68;
        if (remaining == 0)
            ((RequestDtor)fly->vtable[0])((PathingRequest*)fly, 1);
    }
    else
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        void* mem = MemoryManager_Allocate(DAT_1438cc980, 0x140, 0, false);
        PathingRequest* request;
        if (mem != nullptr)
            request = (PathingRequest*)PathingRequest_ctor(mem);
        else
            request = nullptr;

        PathingRequest* previous = sp->pPtr;
        if (request != previous)
        {
            if (request != nullptr)
                _InterlockedIncrement(&request->refCount);
            sp->pPtr = request;
            if (previous != nullptr && _InterlockedDecrement(&previous->refCount) == 0)
                ((RequestDtor)previous->vtable[0])(previous, 1);
        }
    }

    PathingRequestPtr local;
    local.pPtr = sp->pPtr;
    if (local.pPtr != nullptr)
        _InterlockedIncrement(&local.pPtr->refCount);

    void* parentCell = refr->pParentCell;
    void* worldSpace = TESObjectREFR_GetWorldSpace(refr);
    Actor_BuildRequest(actor, &local, &refr->Location, parentCell, worldSpace, radius, nullptr, false);

    PathingRequest* localRequest = local.pPtr;
    if (localRequest != nullptr && _InterlockedDecrement(&localRequest->refCount) == 0)
        ((RequestDtor)localRequest->vtable[0])(localRequest, 1);

    PathingRequest* finalRequest = sp->pPtr;
    bool isMarker = TESObjectREFR_IsMarker(refr);
    finalRequest->goalFlags &= 0xfc;
    finalRequest->goalFlags |= isMarker ? 1 : 2;

    ActorVTable* actorVt = *(ActorVTable**)actor;
    if (actorVt->DoesFloat(actor))
    {
        ActorVTable* refrVt = *(ActorVTable**)refr;
        if (refrVt->DoesFloat(refr))
            sp->pPtr->goalFlags |= 0x10;
    }

    etMemContextS = savedTag.value;
}
}   // namespace f4m_1406edda0

// @f4 0x1406eecf0
// BGSProcedurePatrol::ClearBuildQueueAndRequests   bgsprocedurepatrol.cpp:1512
namespace f4m_1406eed00 {
struct Arg1;
struct Type1_8;
struct Type2_58;
class Type3_50;
class Type4_60;
class Type5_68;
struct Type6_70;

struct Arg1
{
	char pad00[0x8];
	Type1_8* p8;
};

struct Type1_8
{
	char pad00[0x50];
	Type3_50* p50;
	Type2_58* p58;
	Type4_60* p60;
	Type5_68* p68;
	Type6_70* p70;
};

struct Type2_58
{
	volatile long u0;
};

class Type3_50
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

class Type4_60
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

class Type5_68
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

struct Type6_70
{
	volatile long u0;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void BSPathingSolution_dtor(Type2_58*);
void MemoryManager_UpdateInitState(void*, void*);
void BSActorPathingMessageQueue_scalar_deleting_destructor(Type6_70*, unsigned int);

void BGSProcedurePatrol_ClearBuildQueueAndRequests(void*, Arg1* apArg1)
{
	Type1_8* v0 = apArg1->p8;
	Type2_58* v1 = v0->p58;
	if (v1)
	{
	v0->p58 = 0;
	if (!_InterlockedDecrement(&v1->u0))
	{
	BSPathingSolution_dtor(v1);
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate(v1, false);
	}
	}
	Type3_50* v2 = v0->p50;
	if (v2)
	{
	v0->p50 = 0;
	if (!_InterlockedDecrement(&v2->u8))
	{
	v2->V0(1);
	}
	}
	Type4_60* v3 = v0->p60;
	if (v3)
	{
	v0->p60 = 0;
	if (!_InterlockedDecrement(&v3->u8))
	{
	v3->V0(1);
	}
	}
	Type5_68* v4 = v0->p68;
	if (v4)
	{
	v0->p68 = 0;
	if (!_InterlockedDecrement(&v4->u8))
	{
	v4->V0(1);
	}
	}
	Type6_70* v5 = v0->p70;
	if (v5)
	{
	v0->p70 = 0;
	if (!_InterlockedDecrement(&v5->u0))
	{
	BSActorPathingMessageQueue_scalar_deleting_destructor(v5, 1);
	}
	}
}
}   // namespace f4m_1406eed00

// @f4 0x1406ef070
// BGSProcedurePatrol::ProcessLow   bgsprocedurepatrol.cpp:1573
namespace f4m_1406ef080 {
class TESObjectREFR;
class BGSProcessContext;
class TESFile;
class BGSVisitProceduresInitActorLocation;
class BGSPackageDataList;

// src: RTTI for the engine types. Opaque members cover data outside this routine.
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }

private:
    long refCount;
};

class TESObjectREFR {
public:
    bool IsSkyMarker() const;

    bool IsDeleted() const { return deleted; }

    std::aligned_storage<0x10, 8>::type formHeader;
    uint32_t : 5;
    uint32_t deleted : 1; // src: modding community (TESForm deleted flag)
    uint32_t : 26;
    std::aligned_storage<0xc, 4>::type formData;
    BSHandleRefObject handleRefObject;
    std::aligned_storage<0xe0, 8>::type referenceData;
};

template <class T>
class NiPointer {
public:
    NiPointer() : ptr(nullptr) {}

    T* get() const { return ptr; }

private:
    T* ptr;
};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public Handle {
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& result);
};

class AIProcess {
public:
    float GetTimeDelta() const;
};

// src: modding community (flight states)
enum FLY_STATE {
    kNotFlying = 0,
    kCruising = 2,
    kPerching = 5,
};

class Actor : public TESObjectREFR {
public:
    void StartFlight(FLY_STATE state);
    void StopFlight(bool immediate);

    std::aligned_storage<0x20, 8>::type actorInterfaces;
    uint32_t actorState;
    std::aligned_storage<0x1cc, 4>::type actorData;
    AIProcess* currentProcess;
};

bool Actor_DoesFly(Actor* actor);

class PlayerCharacter {
public:
    bool IsSleepingorResting();

    std::aligned_storage<0xb6c, 4>::type playerData;
    uint32_t sleepTimeSeconds;
};

extern PlayerCharacter* pPlayer;

// src: reasoned names for the stages of the low patrol procedure.
enum PatrolStage {
    kInit,
    kStartTravel,
    kTraveling,
    kAtReference,
};

class PatrolActorPackageData {
public:
    bool QHasPatrolPoints() const;

    virtual ~PatrolActorPackageData();
    PatrolStage stage;
};

BSPointerHandle<TESObjectREFR>* PatrolActorPackageData_GetCurrentReference(PatrolActorPackageData* patrolData, BSPointerHandle<TESObjectREFR>* handle);

class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
    void* parentState;
};

class BGSProcedurePatrolExecState : public IProcedureTreeExecState {
public:
    PatrolActorPackageData* patrolData;
    std::aligned_storage<0x58, 8>::type patrolState;
    void* buildQueue;
};

class BGSProcessParams {
public:
    Actor* actor;
    AIProcess* process;
    BGSPackageDataList* packageData;
};

// src: PC_PDB_2019
class BGSProcessContext {
public:
    void SetNodeFailed();

    BGSProcessParams& rParams;
    IProcedureTreeExecState& rExecState;
    bool bNodeDone;
    bool bNodeSucceeded;
    bool bSuccessCompletesPackage;
};

class BGSPackageDataBool {
public:
    virtual ~BGSPackageDataBool();
    uint8_t : 1;
    uint8_t value : 1;
    uint8_t : 6;
};

class BGSProcedureBase {
public:
    struct ParameterArray : BSTArrayHeapAllocator, BSTArrayBase {};

    virtual ~BGSProcedureBase();
    virtual void Load(TESFile* file);
    virtual void Save(TESFile* file);
    virtual void InitLoadGame(BGSProcessContext& context) const;
    virtual IProcedureTreeExecState* CreateExecState() const;
    virtual void Process(BGSProcessContext& context) const;
    virtual void InitActorLocation(BGSProcessContext& context, BGSVisitProceduresInitActorLocation& visiter) const;
    virtual void InitActorAnimPose(BGSProcessContext& context) const;
    virtual void Finish(BGSProcessContext& context) const;
    virtual void InitExecState(BGSProcessContext& context) const;

protected:
    ParameterArray parameters;
};

void* PackageDataArray_GetAt_1406c09e0(void* parameters, unsigned int index, void* packageData);

class BGSProcedurePatrol : public BGSProcedureBase {
protected:
    void ProcessLow(BGSProcessContext& arContext) const;
    void ClearBuildQueueAndRequests(BGSProcessContext& context) const;
    void StartTravelToRefLow(BGSProcessContext& context, bool patrolOption) const;
    float TravelingToNextRefLow(BGSProcessContext& context, bool patrolOption, float elapsed) const;
    float AtRefLow(BGSProcessContext& context, bool patrolOption, float elapsed) const;
};

// src: PC_PDB_2019 0x1406ef080
void BGSProcedurePatrol::ProcessLow(BGSProcessContext& arContext) const
{
    BGSProcedurePatrolExecState& execState = static_cast<BGSProcedurePatrolExecState&>(arContext.rExecState);
    Actor* actor = arContext.rParams.actor;
    if (execState.buildQueue)
        ClearBuildQueueAndRequests(arContext);

    PatrolActorPackageData* patrolData = execState.patrolData;
    if (!patrolData)
        return arContext.SetNodeFailed();

    const BGSProcessParams& params = arContext.rParams;
    BGSPackageDataList* packageData = params.packageData;
    AIProcess* process = actor->currentProcess;
    const BGSPackageDataBool* option = static_cast<const BGSPackageDataBool*>(
        PackageDataArray_GetAt_1406c09e0(const_cast<ParameterArray*>(&parameters), 4, packageData));
    const bool patrolOption = option ? option->value : false;

    float elapsed = process->GetTimeDelta();
    if (!pPlayer->IsSleepingorResting() ||
        static_cast<int32_t>((pPlayer->sleepTimeSeconds + 3599u) / 3600u) <= 24) {
        while (elapsed > 0.0f) {
            switch (patrolData->stage) {
            case kAtReference:
                elapsed = AtRefLow(arContext, patrolOption, elapsed);
                break;
            case kTraveling:
                elapsed = TravelingToNextRefLow(arContext, patrolOption, elapsed);
                break;
            case kInit:
                InitExecState(arContext);
                // Fall through to begin travel.
            case kStartTravel:
                if (!execState.patrolData->QHasPatrolPoints())
                    goto updateFlight;
                StartTravelToRefLow(arContext, patrolOption);
                if (arContext.bNodeDone)
                    goto updateFlight;
                break;
            default:
                goto updateFlight;
            }
        }
    }

updateFlight:
    if (!actor->IsDeleted() && Actor_DoesFly(actor)) {
        BSPointerHandle<TESObjectREFR> handle;
        const BSPointerHandle<TESObjectREFR>* destinationHandle = PatrolActorPackageData_GetCurrentReference(execState.patrolData, &handle);
        NiPointer<TESObjectREFR> sppatrolDestination;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(
            *destinationHandle, sppatrolDestination);
        TESObjectREFR* destination = sppatrolDestination.get();
        const bool skyMarker = destination && destination->IsSkyMarker();
        const uint32_t flyState = (actor->actorState >> 14) & 7;
        const bool flying = flyState != kNotFlying && flyState != kPerching;

        if (skyMarker) {
            if (!flying)
                actor->StartFlight(kCruising);
        } else if (flying) {
            actor->StopFlight(true);
        }
        if (destination)
            destination->handleRefObject.DecRefCount();
    }
}
}   // namespace f4m_1406ef080

// @f4 0x1406f0090
// BGSProcedurePatrol::GetWaitTimeForPatrolPoint   bgsprocedurepatrol.cpp:173
namespace f4m_1406f00a0 {
struct ValueKey;
struct ValueEntry {
    uint64_t unk00;
    uint64_t unk08;
    float value;
};
struct ValueTable;
ValueEntry* BGSProcedureBase_ParameterArray_GetParam_2(ValueTable* table, uint32_t kind, ValueKey* key);

struct ActorData;
struct CheckedActor;
const float* ExtraDataList_GetPatrolRefData(ActorData* data);
bool TESObjectREFR_IsFurniture(CheckedActor* actor);
struct ActorRace;
bool TESFurniture_IsSpecial(ActorRace* race);

inline ActorData* GetData(CheckedActor* actor) {
    return *reinterpret_cast<ActorData**>(reinterpret_cast<char*>(actor) + 0x100);
}
inline ActorRace* GetRace(CheckedActor* actor) {
    return *reinterpret_cast<ActorRace**>(reinterpret_cast<char*>(actor) + 0xE0);
}

extern float DAT_14371c470;

struct ValueSource {
    uint64_t unk00;
    ValueTable* tableStart;
};
inline ValueTable* Table(ValueSource* source) {
    return reinterpret_cast<ValueTable*>(reinterpret_cast<char*>(source) + 8);
}

// The actor's value: its own (clamped to 0), else the table entry for key, else a default for eligible actors.
float BGSProcedurePatrol_GetWaitTimeForPatrolPoint(ValueSource* source, ValueKey* key, CheckedActor* actor) {
    float result = 0.0f;
    if (actor) {
        const float* own = ExtraDataList_GetPatrolRefData(GetData(actor));
        if (own) {
            if (*own >= result) {
                result = *own;
            }
        } else {
            ValueEntry* entry = BGSProcedureBase_ParameterArray_GetParam_2(Table(source), 6, key);
            if (entry) {
                result = entry->value;
            } else if (TESObjectREFR_IsFurniture(actor) && GetRace(actor) && !TESFurniture_IsSpecial(GetRace(actor))) {
                result = DAT_14371c470;
            }
        }
    }
    return result;
}
}   // namespace f4m_1406f00a0

// @f4 0x1406f0250
// BGSProcedurePatrolExecState::~BGSProcedurePatrolExecState   bgsprocedurepatrol.cpp:2258
namespace f4m_1406f0260 {
struct Object;
struct Type1_70;
class Type2_68;
class Type3_60;
struct Type4_58;
class Type5_50;
class Type6_48;

struct Member28_Object
{
	char data[0x20];
};

struct Object
{
	void** pVtable;
	char pad08[0x20];
	Member28_Object k28;
	Type6_48* p48;
	Type5_50* p50;
	Type4_58* p58;
	Type3_60* p60;
	Type2_68* p68;
	Type1_70* p70;
};

struct Type1_70
{
	volatile long u0;
};

class Type2_68
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

class Type3_60
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

struct Type4_58
{
	volatile long u0;
};

class Type5_50
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

class Type6_48
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142cf7a48[];
extern void* DAT_142c49808[];
void BGSProcedurePatrolExecState_RecycleChildren();
void BSActorPathingMessageQueue_scalar_deleting_destructor(Type1_70*, unsigned int);
void BSPathingSolution_dtor(Type4_58*);
void MemoryManager_UpdateInitState(void*, void*);
void BGSPackageDataPointerTemplate_dtor(void*);

void BGSProcedurePatrolExecState_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142cf7a48;
	BGSProcedurePatrolExecState_RecycleChildren();
	Type1_70* v0 = apThis->p70;
	if (v0)
	{
	if (!_InterlockedDecrement(&v0->u0))
	{
	BSActorPathingMessageQueue_scalar_deleting_destructor(v0, 1);
	}
	}
	Type2_68* v1 = apThis->p68;
	if (v1)
	{
	if (!_InterlockedDecrement(&v1->u8))
	{
	v1->V0(1);
	}
	}
	Type3_60* v2 = apThis->p60;
	if (v2)
	{
	if (!_InterlockedDecrement(&v2->u8))
	{
	v2->V0(1);
	}
	}
	Type4_58* v3 = apThis->p58;
	if (v3)
	{
	if (!_InterlockedDecrement(&v3->u0))
	{
	BSPathingSolution_dtor(v3);
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate(v3, false);
	}
	}
	Type5_50* v4 = apThis->p50;
	if (v4)
	{
	if (!_InterlockedDecrement(&v4->u8))
	{
	v4->V0(1);
	}
	}
	Type6_48* v5 = apThis->p48;
	if (v5)
	{
	if (!_InterlockedDecrement(&v5->u8))
	{
	v5->V0(1);
	}
	}
	BGSPackageDataPointerTemplate_dtor(&apThis->k28);
	apThis->pVtable = DAT_142c49808;
}
}   // namespace f4m_1406f0260

// @f4 0x1406f0360
// BGSProcedurePatrolExecState::RecycleChildren   bgsprocedurepatrol.cpp:2264
namespace f4m_1406f0370 {
typedef void (*StoredCallback1)(uint64_t, uint64_t);
typedef uint64_t (*StoredCallback2)(uint64_t);
typedef void (*StoredCallback3)(uint64_t, uint64_t);
typedef uint64_t (*StoredCallback4)(uint64_t);
typedef void (*StoredCallback5)(uint64_t, uint64_t);
uint64_t BSTSingletonImplicit_QInstance();
uint64_t BSTFactoryManager_GetFactory(uint64_t, uint64_t);

void BGSProcedurePatrolExecState_RecycleChildren(int64_t argument1)



{

  uint64_t *value1;

  int64_t *value2;

  uint64_t value3;

  uint64_t value4;

  int64_t *value5;

  

  value1 = *(uint64_t **)(argument1 + 0x10);

  if (value1 != (uint64_t *)0x0) {

    (*reinterpret_cast<const StoredCallback1*>(*value1))((uint64_t)(value1), (uint64_t)(1));

  }

  value2 = *(int64_t **)(argument1 + 0x18);

  *(uint64_t *)(argument1 + 0x10) = 0;

  if (value2 != (int64_t *)0x0) {

    value3 = (*reinterpret_cast<const StoredCallback2*>((*value2 + 0x28)))((uint64_t)(value2));

    value4 = BSTSingletonImplicit_QInstance();

    value5 = (int64_t *)BSTFactoryManager_GetFactory((uint64_t)(value4),(uint64_t)(value3));

    if (value5 != (int64_t *)0x0) {

      (*reinterpret_cast<const StoredCallback3*>((*value5 + 0x10)))((uint64_t)(value5), (uint64_t)(value2));

    }

  }

  value2 = *(int64_t **)(argument1 + 0x20);

  *(uint64_t *)(argument1 + 0x18) = 0;

  if (value2 != (int64_t *)0x0) {

    value3 = (*reinterpret_cast<const StoredCallback4*>((*value2 + 0x28)))((uint64_t)(value2));

    value4 = BSTSingletonImplicit_QInstance();

    value5 = (int64_t *)BSTFactoryManager_GetFactory((uint64_t)(value4),(uint64_t)(value3));

    if (value5 != (int64_t *)0x0) {

      (*reinterpret_cast<const StoredCallback5*>((*value5 + 0x10)))((uint64_t)(value5), (uint64_t)(value2));

    }

  }

  *(uint64_t *)(argument1 + 0x20) = 0;

  return;

}
}   // namespace f4m_1406f0370

// @f4 0x1406f0440
// BGSProcedurePatrolExecState::CleanUp   bgsprocedurepatrol.cpp:2235
namespace f4m_1406f0450 {
uint64_t Actor_DoesFly(uint64_t);
typedef uint64_t (*MemberCallback1406f0450_28)(uint64_t);
uint64_t Actor_StartFlight(uint64_t, uint32_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface1406f0450_63 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

void BGSProcedurePatrolExecState_CleanUp(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t callResult191 = Actor_DoesFly(value101);
    if (!(static_cast<uint8_t>(callResult191) == 0)) {
        const uint8_t value281 = *reinterpret_cast<const uint8_t*>(arg1 + 0x7a);
        if (!(value281 == 0)) {
            const uint64_t value341 = *reinterpret_cast<const uint64_t*>(value101);
            const uint64_t callResult401 = (*reinterpret_cast<const MemberCallback1406f0450_28*>(value341 + 0x460))(value101);
            if (!(callResult401 == 0)) {
                *reinterpret_cast<uint8_t*>(arg1 + 0x7a) = 0;
                Actor_StartFlight(value101, 2);
                const uint64_t value681 = *reinterpret_cast<const uint64_t*>(arg1 + 0x48);
                if (!(value681 == 0)) {
                    *reinterpret_cast<uint64_t*>(arg1 + 0x48) = 0;
                    const uint32_t atomicValue851 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value681)->value));
                    if (!(atomicValue851 != 0)) {
                        const uint64_t value911 = *reinterpret_cast<const uint64_t*>(value681);
                        reinterpret_cast<DispatchInterface1406f0450_63*>(value681)->Invoke(1);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1406f0450

// @f4 0x1406f04c0
// BGSProcedurePatrolExecState::SaveGame   bgsprocedurepatrol.cpp:2095
namespace f4m_1406f04d0 {
class BGSSaveGameBuffer;
extern void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer *, unsigned);
class BGSSaveGameBuffer {
public:
  virtual ~BGSSaveGameBuffer();
  char *data;
  unsigned capacity, position;
  void BGSSaveGameBuffer_SaveDataEndian(const void *source, unsigned bytes, unsigned elementSize,
                     unsigned flags);
  template <class T>
  void SaveData(const T *source, unsigned bytes, unsigned flags = 0) {
    if (bytes == sizeof(T)) {
      T value = *source;
      unsigned end = position + sizeof(T);
      if (end > capacity)
        BGSSaveGameBuffer_ExpandBuffer(this, end);
      *reinterpret_cast<T *>(data + position) = value;
      position = end;
    } else {
      BGSSaveGameBuffer_SaveDataEndian(source, bytes, sizeof(T), flags);
    }
  }
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer {};

struct SavedPath {
  virtual ~SavedPath();
  long references;
  static void release(SavedPath *p) {
    if (p && !_InterlockedDecrement(&p->references))
      delete p;
  }
};
struct PathingStreamSaveGame {
  struct Methods {
    void *baseMethods[12];
    void (*writePath)(PathingStreamSaveGame *, SavedPath **);
    void (*writeLocation)(PathingStreamSaveGame *, const void *);
  } *methods;
  BGSSaveFormBuffer *buffer;
};
extern void PathingStreamSaveGame_ctor(PathingStreamSaveGame *, BGSSaveFormBuffer *);
extern void PathingStreamSaveGame_dtor(PathingStreamSaveGame *);

struct ProcedurePart {
  struct Methods {
    void *baseMethods[5];
    void (*saveValue)(ProcedurePart *, BGSSaveFormBuffer *);
    void (*saveState)(ProcedurePart *, BGSSaveFormBuffer *, void *);
  } *methods;
};

struct ProcedureState {
  void *methods;
  float elapsed;
  ProcedurePart *value, *target, *destination;
  char procedureData[32];
  SavedPath *path, *previousPath;
  void *location;
  SavedPath *nextPath, *finalPath;
  unsigned __int64 pathState;
  bool flags[3];
};

void BGSProcedurePatrolExecState_SaveGame(const ProcedureState *state, BGSSaveFormBuffer *out, void *context) {
  bool hasTarget = state->target != 0;
  bool hasDestination = state->destination != 0;
  out->SaveData(&state->elapsed, sizeof(state->elapsed));
  state->value->methods->saveValue(state->value, out);
  out->SaveData(&hasTarget, sizeof(hasTarget));
  if (state->target)
    state->target->methods->saveState(state->target, out, context);
  out->SaveData(&hasDestination, sizeof(hasDestination));
  if (hasDestination)
    state->destination->methods->saveState(state->destination, out, context);
  PathingStreamSaveGame archive;
  PathingStreamSaveGame_ctor(&archive, out);
  SavedPath *path = state->path;
  if (path)
    _InterlockedIncrement(&path->references);
  archive.methods->writePath(&archive, &path);
  out->SaveData(&state->flags[0], sizeof(bool));
  out->SaveData(&state->flags[1], sizeof(bool));
  out->SaveData(&state->flags[2], sizeof(bool));
  {
    SavedPath *next = state->previousPath;
    SavedPath *old = path;
    if (next)
      _InterlockedIncrement(&next->references);
    path = next;
    SavedPath::release(old);
    archive.methods->writePath(&archive, &path);
  }
  archive.methods->writeLocation(&archive, &state->location);
  {
    SavedPath *next = state->nextPath;
    SavedPath *old = path;
    if (next)
      _InterlockedIncrement(&next->references);
    path = next;
    SavedPath::release(old);
    archive.methods->writePath(&archive, &path);
  }
  {
    SavedPath *next = state->finalPath;
    SavedPath *old = path;
    if (next)
      _InterlockedIncrement(&next->references);
    path = next;
    SavedPath::release(old);
    archive.methods->writePath(&archive, &path);
  }
  SavedPath::release(path);
  PathingStreamSaveGame_dtor(&archive);
}
}   // namespace f4m_1406f04d0

// @f4 0x1406f0df0
// BGSProcedurePatrolExecState::InitLoadGame   bgsprocedurepatrol.cpp:2205
namespace f4m_1406f0e00 {
struct Handle_1406f0e00 { uint32_t value; };

struct LocalBuffer_1406f0e00 {
    uint64_t unk00;
    uint64_t unk08;
};

struct Handler_1406f0e00 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38(LocalBuffer_1406f0e00* buffer);
    struct Handle_1406f0e00* PatrolActorPackageData_GetCurrentReference(struct Handle_1406f0e00* out);
};

struct RefCounter_1406f0e00 {
    virtual void unk00();
    virtual void unk08();
    long refCount;
};

struct Result_1406f0e00 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    RefCounter_1406f0e00 counter;
};

struct NiPointer_1406f0e00 {
    Result_1406f0e00* ptr;
    NiPointer_1406f0e00() : ptr(0) {}
};

struct Link_1406f0e00 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void* unk28();
};

struct Match_1406f0e00 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(Link_1406f0e00* link);
};

struct Task_1406f0e00 {
    uint64_t unk00;
    uint64_t unk08;
    Handler_1406f0e00* handler;
    uint64_t unk18;
    Link_1406f0e00* link;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* controller;
};

void ActorPackageLoadFormBuffer_ctor(LocalBuffer_1406f0e00* buffer, void* arg, bool flag);


void BSPointerHandleManagerInterface_GetSmartPointer_2(const Handle_1406f0e00& handle, NiPointer_1406f0e00& out);
bool TESObjectREFR_IsFurniture(Result_1406f0e00* result);
void PackageTarget_SetTargType(void* controller, int value);
void PackageTarget_SetTargReference_2(void* controller, const Handle_1406f0e00& value);
void BGSProcedureSitSleepExecState_SetExternalTarget(Link_1406f0e00* link, uint64_t* field);
void* BSTSingletonImplicit_QInstance();
void* BSTFactoryManager_GetFactory(void* manager, void* key);

void BGSProcedurePatrolExecState_InitLoadGame(Task_1406f0e00* task, void* arg)
{
    LocalBuffer_1406f0e00 buffer;
    ActorPackageLoadFormBuffer_ctor(&buffer, arg, false);
    task->handler->unk38(&buffer);

    if (task->link != 0)
    {

        Handle_1406f0e00 first;
        const Handle_1406f0e00* handle = task->handler->PatrolActorPackageData_GetCurrentReference(&first);
        NiPointer_1406f0e00 found;
        BSPointerHandleManagerInterface_GetSmartPointer_2(*handle, found);
        NiPointer_1406f0e00 held = found;

        if (held.ptr != 0 && TESObjectREFR_IsFurniture(held.ptr))
        {
            void* controller = task->controller;
            PackageTarget_SetTargType(controller, 0);
            Handle_1406f0e00 second;
            PackageTarget_SetTargReference_2(controller, *task->handler->PatrolActorPackageData_GetCurrentReference(&second));
            BGSProcedureSitSleepExecState_SetExternalTarget(task->link, &task->unk28);
        }
        else
        {
            Link_1406f0e00* link = task->link;
            if (link != 0)
            {
                void* key = link->unk28();
                void* manager = BSTSingletonImplicit_QInstance();
                void* match = BSTFactoryManager_GetFactory(manager, key);
                if (match != 0)
                    ((Match_1406f0e00*)match)->unk10(link);
            }
            task->link = 0;
        }

        if (held.ptr != 0)
        {
            RefCounter_1406f0e00* counter = &held.ptr->counter;
            if ((_InterlockedDecrement(&counter->refCount) & 0x3ff) == 0)
                counter->unk08();
        }
    }
}
}   // namespace f4m_1406f0e00

// @f4 0x1406f0fd0
// `anonymous namespace'::SetDesiredMoveModeAndPathingSpeed   bgsprocedurepatrol.cpp:807
namespace f4m_1406f0fe0 {
extern "C" const float DAT_142c5bf78;

struct Actor;
struct AIProcess;

// src: PDB 1.10.155
struct ActorPackage {
    BSSpinLock packageLock;
    void* pPackage;
    void* pData;
    uint32_t hTarget;
    int iCurrentProcedureIndex;
    float fPackageStartTime;
    unsigned int iModifiedPackageFlag;
    unsigned __int16 iModifiedInterruptFlag;
    unsigned char ucActorPackageFlags;
    unsigned char ucPreferredSpeed;
};

// src: PDB 1.10.155
struct PathingRequest {
    char pad0[0x90];
    float fNormalizedSpeedAtGoal;
};

extern "C" ActorPackage* AIProcess_GetActorPackageThatIsRunning(AIProcess* arProcess);
extern "C" int AIProcess_CalculateMoveMode(AIProcess* arProcess, Actor* arActor, float afCurrentDistanceSqrC, float afRadiusSquared, float afScaledRadius, bool aUnused1, bool aUnused2);
extern "C" void AIProcess_SetActorsAnimation(AIProcess* arProcess, Actor* arActor, int aMoveMode, bool aFlag);
extern "C" float Actor_GetNormalizedSpeedFromMoveMode(Actor* arActor, bool aUnused1, bool aUnused2);

// src: PDB 1.10.155 `anonymous namespace'::SetDesiredMoveModeAndPathingSpeed
void SetDesiredMoveModeAndPathingSpeed_f(Actor* arActor, AIProcess* arProcess, PathingRequest* apRequest, float afCurrentDistanceSqrC, float afPatrolPointRadiusC)
{
    int moveMode = 65;

    ActorPackage* package = AIProcess_GetActorPackageThatIsRunning(arProcess);
    bool modified = package != nullptr ? (unsigned char)((package->iModifiedPackageFlag >> 13) & 1) != 0 : false;
    bool farFromGoal = false;
    if (modified)
    {
        farFromGoal = afCurrentDistanceSqrC > DAT_142c5bf78;
        if (farFromGoal)
        {
            float radiusSquared = afPatrolPointRadiusC * afPatrolPointRadiusC;
            float scaledRadius = radiusSquared * 4.0f;
            moveMode = AIProcess_CalculateMoveMode(arProcess, arActor, afCurrentDistanceSqrC, radiusSquared, scaledRadius, false, false);
        }
    }

    AIProcess_SetActorsAnimation(arProcess, arActor, moveMode, farFromGoal);

    if (apRequest != nullptr)
        apRequest->fNormalizedSpeedAtGoal = Actor_GetNormalizedSpeedFromMoveMode(arActor, false, false);
}
}   // namespace f4m_1406f0fe0

// @f4 0x1406f10d0
// <lambda_399255c97c21f3734652c7f359004f2d>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406f10e0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_399255c9_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406f10e0

// @f4 0x1406f1150
// <lambda_719c074099c4cc7c61ff098288d08c9c>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406f1160 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_719c0740_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406f1160

// @f4 0x1406f1200
// <lambda_d6fa3775b5313d5c34d22e8b93987c04>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406f1210 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_d6fa3775_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1406f1210

// @f4 0x1406f1250
// <lambda_d6fa3775b5313d5c34d22e8b93987c04>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1406f1260 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_d6fa3775(ManagedObject* const& object)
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
}   // namespace f4m_1406f1260

// @f4 0x1406f12d0
// <lambda_ea10e5a9fd840e2ccc88efbd9eecea1f>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406f12e0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_ea10e5a9_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1406f12e0

// @f4 0x1406f12f0
// <lambda_ea10e5a9fd840e2ccc88efbd9eecea1f>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1406f1300 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_ea10e5a9(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1406f1300

// @f4 0x1406f1380
// <lambda_d783daf596e47ab3490807a5fdce8542>::operator()   aiprocess.h:1441
namespace f4m_1406f1390 {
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
int lambda_d783daf5_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_1406f1390

// @f4 0x1406f13c0
// <lambda_46b2fccb62fe65f5f5bb230726a4de3f>::operator()   aiprocess.h:1453
namespace f4m_1406f13d0 {
void BSTArray_Add_2(void* apArg1);

int lambda_46b2fccb_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_1406f13d0

// @f4 0x1406f1400
// <lambda_e1aab45829c69d7b35c48bd01e14b3af>::operator()   aiprocess.h:1441
namespace f4m_1406f1410 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_Add_2(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_e1aab458_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add_2(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_1406f1410

// @f4 0x1406f1450
// BSTArray<BSPathingLocation,BSScrapArrayAllocator>::ConstructItems<BSPathingLocation const &>   bstarray.inl:1352
namespace f4m_1406f1460 {
void BSPathingLocation_ctor(void* item, void* context);

struct Item
{
    uint8_t unk00[0x30];
};

struct Owner
{
    uint8_t unk00[8];
    Item* items;
};

void BSTArray_ConstructItems(Owner* owner, uint32_t index, uint32_t count, void* context)
{
    uint64_t wideIndex = index;
    Item* item = (Item*)((uint8_t*)owner->items + (wideIndex * 3) * 16);
    for (uint32_t i = 0; i < count; ++i)
    {
        if (item)
            BSPathingLocation_ctor(item, context);
        item = (Item*)((uint8_t*)item + 0x30);
    }
}
}   // namespace f4m_1406f1460

// @f4 0x1406f14b0
// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::ForEach<`anonymous namespace'::BuildPathingLocationArrayFromRefs>   bstarray.h:676
namespace f4m_1406f14c0 {
// Predicate applied to one array element; returns 1 on success.
extern int BuildPathingLocationArrayFromRefs_op_call(void* context, int32_t* item);

// The game's dynamic array: heap allocator block followed by the base count.
struct ItemArray
{
    BSTArrayHeapAllocator allocator;  // data @ 0x00, capacity @ 0x08
    BSTArrayBase base;                // size @ 0x10

    int32_t* begin() const { return base.size == 0 ? 0 : static_cast<int32_t*>(allocator.data); }
    int32_t* end() const { return base.size == 0 ? 0 : static_cast<int32_t*>(allocator.data) + base.size; }
};

// BSTArray_ForEach: walks the array until the predicate reports a failure.
int BSTArray_ForEach(ItemArray* items, void* context)
{
    int32_t* it = items->begin();
    int32_t* end = items->end();
    int result = 1;
    while (it != end && (result = BuildPathingLocationArrayFromRefs_op_call(context, it)) == 1)
        ++it;
    return result;
}
}   // namespace f4m_1406f14c0

// @f4 0x1406f1530
// AutoRegisterCreator<BGSProcedurePatrol,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::AutoRegisterCreator<BGSProcedurePatrol,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >   bstcreatefactory.h:124
namespace f4m_1406f1540 {
struct FixedString;
struct ProcedureFactoryTable;
struct PatrolProcedureCreator;

struct ProcedureFactoryManager
{
    void* dispatch;
    ProcedureFactoryTable* Table()
    {
        return reinterpret_cast<ProcedureFactoryTable*>(this + 1);
    }
};

extern const void* DAT_142cf7b10[];
extern const void* DAT_142cf7b30[];

ProcedureFactoryManager* BSTSingletonImplicit_QInstance_2();
void BSTScatterTableBase_SetAtImpl(ProcedureFactoryTable* table, const FixedString& name,
                   PatrolProcedureCreator* const& creator);

struct PatrolProcedureCreator
{
    const void* dispatch;
    PatrolProcedureCreator* AutoRegisterCreator_ctor(const FixedString& name);
};

PatrolProcedureCreator* PatrolProcedureCreator::AutoRegisterCreator_ctor(const FixedString& name)
{
    dispatch = DAT_142cf7b10;
    PatrolProcedureCreator* creator = this;
    ProcedureFactoryManager* manager = BSTSingletonImplicit_QInstance_2();
    BSTScatterTableBase_SetAtImpl(manager->Table(), name, creator);
    dispatch = DAT_142cf7b30;
    return this;
}
}   // namespace f4m_1406f1540

// @f4 0x1406f1580
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedurePatrol,IProcedure>,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::AutoRegisterFactory<BSTDerivedCreator<BGSProcedurePatrol,IProcedure>,BSTCr   bstfactory.h:205
namespace f4m_1406f1590 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf7b10;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_2(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf7b10;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_2(object);
    BSTScatterTableBase_SetAtImpl(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406f1590

// @f4 0x1406f15d0
// BGSProcedureTyped<BGSProcedureBase,&kProcedurePatrolParamTypes>::BGSProcedureTyped<BGSProcedureBase,&kProcedurePatrolParamTypes>
namespace f4m_1406f15e0 {
// The constructor of BGSProcedureTyped<BGSProcedureBase, kProcedurePatrolParamTypes>: builds the procedure base
// (an empty parameter array, a cleared flag and two cleared fields), then sets its own vtable.
// src: RTTI (the two vtables it stores and the template arguments in their names)

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

struct BGSProcedureParamInfo;  // src: RTTI (the template argument's type)
extern const BGSProcedureParamInfo kProcedurePatrolParamTypes[];  // src: RTTI (the template argument)

// One BSTArray: its heap block, then its count.
struct ParamArray_1406f15e0 {
    ParamArray_1406f15e0()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~ParamArray_1406f15e0();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The procedure's parameters and whether they are set.
struct ParamList_1406f15e0 {
    ParamList_1406f15e0() { flag = false; }

    ParamArray_1406f15e0 array;  // 00
    bool                 flag;   // 18
};

// The base of every AI procedure.  src: RTTI
class BGSProcedureBase {
public:
    BGSProcedureBase() : unk28(0), unk30(0) {}
    virtual ~BGSProcedureBase();

    ParamList_1406f15e0  params;  // 08
    uint32_t             unk28;   // 28
    uint64_t             unk30;   // 30
};

// A procedure with a fixed table of parameter types.  src: RTTI
template <class Base, const BGSProcedureParamInfo* PARAMS>
class BGSProcedureTyped : public Base {
public:
    BGSProcedureTyped();
    virtual ~BGSProcedureTyped();
};

template <class Base, const BGSProcedureParamInfo* PARAMS>
BGSProcedureTyped<Base, PARAMS>::BGSProcedureTyped()
{
}

template BGSProcedureTyped<BGSProcedureBase, kProcedurePatrolParamTypes>::BGSProcedureTyped();
}   // namespace f4m_1406f15e0

// @f4 0x1406f1630
// BSScrapArray<BSPathingLocation>::BSScrapArray<BSPathingLocation>   bsscraparray.inl:35
namespace f4m_1406f1640 {
extern "C" void BSTArrayBase_ctor(void* self);
extern "C" void BSTArrayBase_InitialReserve(void* self, void* functor, uint32_t count, uint32_t itemSize);
extern "C" void* DAT_142c49db8;

struct BSScrapArrayAllocator_1406f1640 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    BSTArrayBase array;
};

struct Functor_1406f1640 {
    void* vtable;
    void* allocator;
};

extern "C" BSScrapArrayAllocator_1406f1640* BSScrapArray_ctor(BSScrapArrayAllocator_1406f1640* self, uint32_t count)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;
    BSTArrayBase_ctor(&self->array);
    Functor_1406f1640 functor;
    functor.vtable = &DAT_142c49db8;
    functor.allocator = self;
    BSTArrayBase_InitialReserve(&self->array, &functor, count, 0x30);
    return self;
}
}   // namespace f4m_1406f1640

// @f4 0x1406f16a0
// BSTArray<BSPathingLocation,BSScrapArrayAllocator>::BSTArray<BSPathingLocation,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_1406f16b0 {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    void* heap;
    void* storage;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<T, BSScrapArrayAllocator> for elements of 0x30 bytes.
struct ScrapRecordArray : BSScrapArrayAllocator, BSTArrayBase
{
};

BSTArrayBase* BSTArrayBase_ctor(BSTArrayBase* size);
bool BSTArrayBase_InitialReserve(BSTArrayBase* size, BSTArrayBase::IAllocatorFunctor* allocator,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array with room for initialCapacity elements.
ScrapRecordArray* BSTArray_ctor(ScrapRecordArray* array, uint32_t initialCapacity)
{
    array->heap = 0;
    array->storage = 0;
    array->capacity = 0;
    BSTArrayBase_ctor(array);
    ScrapAllocatorFunctor allocator(array);
    const uint32_t elementSize = 0x30;
    BSTArrayBase_InitialReserve(array, &allocator, initialCapacity, elementSize);
    return array;
}
}   // namespace f4m_1406f16b0

// @f4 0x1406f1720
// BGSProcedurePatrol::BGSProcedurePatrol   bgsprocedurepatrol.h:59
namespace f4m_1406f1730 {
// src: RTTI (vtable names BGSProcedureBase and BGSProcedurePatrol)

struct BGSProcedureParamInfo
{
    const char* name;
    uint32_t type;
};


void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

struct BGSProcedureBaseArray
{
    BGSProcedureBaseArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct BGSProcedureBaseUnknown28
{
    BGSProcedureBaseUnknown28() : count(0), data(0) {}

    uint32_t count;
    void* data;
};

class BGSProcedureBase
{
public:
    BGSProcedureBase() : unknown20(false)
    {
    }
    virtual ~BGSProcedureBase();

    BGSProcedureBaseArray unknown08;
    bool unknown20;
    BGSProcedureBaseUnknown28 unknown28;
};

// src: RTTI
class BGSProcedurePatrol : public BGSProcedureBase
{
public:
    BGSProcedurePatrol();
};

BGSProcedurePatrol::BGSProcedurePatrol()
{
}
}   // namespace f4m_1406f1730

// @f4 0x1406f17c0
// BSScrapArray<BSPathingLocation>::~BSScrapArray<BSPathingLocation>
namespace f4m_1406f17d0 {
void BSPathingLocation_dtor(void* item);
void BSScrapArrayAllocator_Deallocate(void* owner);
void BSTArrayBase_dtor(void* base);

struct Item {
    char data[0x30];
};

struct Owner {
    char unk00[8];
    Item* items;
    char unk10[8];
    uint32_t count;
};

// BSScrapArray_dtor: release the owned element array and clear the base.
void BSScrapArray_dtor(Owner* self)
{
    Item* item = self->items;
    if (item) {
        uint32_t count = self->count;
        if (count) {
            size_t remaining = count;
            do {
                BSPathingLocation_dtor(item);
                ++item;
            } while (--remaining);
        }
        BSScrapArrayAllocator_Deallocate(self);
        self->count = 0;
    }
    BSTArrayBase_dtor(&self->count);
}
}   // namespace f4m_1406f17d0

// @f4 0x1406f1820
// BSTArray<BSPathingLocation,BSScrapArrayAllocator>::~BSTArray<BSPathingLocation,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_1406f1830 {
extern void BSPathingLocation_dtor(void* elem);
extern void BSScrapArrayAllocator_Deallocate(void* self);
extern void BSTArrayBase_dtor(void* base);

void BSTArray_dtor(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint8_t* data = *reinterpret_cast<uint8_t**>(base + 0x8);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(base + 0x18);
        if (count != 0) {
            uint64_t n = count;
            do {
                BSPathingLocation_dtor(data);
                data += 0x30;
                --n;
            } while (n != 0);
        }
        BSScrapArrayAllocator_Deallocate(self);
        *reinterpret_cast<uint32_t*>(base + 0x18) = 0;
    }
    BSTArrayBase_dtor(base + 0x18);
}
}   // namespace f4m_1406f1830

// @f4 0x1406f18b0
// `anonymous namespace'::BuildPathingLocationArrayFromRefs::operator()   bgsprocedurepatrol.cpp:90
namespace f4m_1406f18c0 {
struct BuildPathingLocationArrayFromRefs;
struct Object2;
struct Object3;
struct Object4;

struct BuildPathingLocationArrayFromRefs
{
    Object2* m0;
};

struct Object2
{
    uint8_t pad0[0x8];
    void* m8;
    int m10;
    uint8_t pad14[0x4];
    int m18;
};

struct Object3
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct StackObj20
{
    void* m0;
    void* m8;
};

extern uint8_t DAT_142c496c8;
extern unsigned char DAT_142c49db8[];
extern void* DAT_1458cd038;
void* BSPointerHandleManagerInterface_GetSmartPointer_2(void*, void*);
void* Pathing_MakePathingLocation(void*, void*, void*);
int BSTArrayBase_AddUninitialized(void*, void*, int, int);
void* BSPathingLocation_ctor(void*, void*);
void* BSPathingLocation_dtor(void*);

int BuildPathingLocationArrayFromRefs_op_call(BuildPathingLocationArrayFromRefs* apThis, void* ahRef)
{
    void* tmp;
    unsigned char tmp2[48];
    StackObj20 tmp3;
    unsigned char tmp4[48];
    tmp = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_2(ahRef, &tmp);
    void* value15 = tmp;
    if (tmp != 0)
    {
        Object3* value2 = (Object3*)tmp;
        Pathing_MakePathingLocation(DAT_1458cd038, tmp2, tmp);
        Object2* value4 = apThis->m0;
        int value5 = apThis->m0->m10;
        void* value6 = &apThis->m0->m18;
        tmp3.m0 = DAT_142c49db8;
        tmp3.m8 = value4;
        int result3 = BSTArrayBase_AddUninitialized(value6, &tmp3, value5, 0x30);
        tmp3.m0 = &DAT_142c496c8;
        if (result3 != -1)
        {
            if (((uint8_t*)value4->m8 + ((uint64_t)(uint32_t)result3 * 48)) != 0)
            {
                BSPathingLocation_ctor((uint8_t*)value4->m8 + ((uint64_t)(uint32_t)result3 * 48), tmp2);
            }
        }
        BSPathingLocation_ctor(tmp4, (uint8_t*)apThis->m0->m8 + ((((unsigned __int64)(unsigned int)(apThis->m0->m18 - 1)) * 3) << 4));
        BSPathingLocation_dtor(tmp4);
        BSPathingLocation_dtor(tmp2);
        Object4* sub = (Object4*)&value2->m20;
        long result8 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result8 - 1) & 0x3ff) == 0)
        {
            sub->vf1();
        }
        value15 = value2;
    }
    return 1;
}
}   // namespace f4m_1406f18c0

// @f4 0x1406f19d0
// AutoRegisterCreator<BGSProcedurePatrol,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::`scalar deleting destructor'
namespace f4m_1406f19e0 {
class IProcedure;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSProcedurePatrol, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* AutoRegisterCreator_BGSProcedurePatrol_BSTCreateFactoryManager_BSFixedString_IProcedure_256_ScalarDeletingDestructor(IBSTCreator<IProcedure>* object, uint32_t flags)
{
    object->IBSTCreator<IProcedure>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1406f19e0

// @f4 0x1406f1a20
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedurePatrol,IProcedure>,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::`scalar deleting destructor'
namespace f4m_1406f1a30 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c49d38;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c49d38;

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
}   // namespace f4m_1406f1a30

// @f4 0x1406f1a70
// BGSProcedureTyped<BGSProcedureBase,&kProcedurePatrolParamTypes>::`scalar deleting destructor'
namespace f4m_1406f1a80 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BGSProcedureBase_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSProcedureTyped_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BGSProcedureBase_dtor(apArg1, apArg2);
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
}   // namespace f4m_1406f1a80

// @f4 0x1406f1ad0
// BGSTypedItem<BGSProcedurePatrolExecState,IProcedureTreeExecState>::`scalar deleting destructor'
namespace f4m_1406f1ae0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c49808;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSTypedItem_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c49808;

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
}   // namespace f4m_1406f1ae0

// @f4 0x1406f1b20
// BSTDerivedCreator<BGSProcedurePatrol,IProcedure>::`scalar deleting destructor'
namespace f4m_1406f1b30 {
class IProcedure;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<BGSProcedurePatrol, IProcedure>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedurePatrol_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedure>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406f1b30

// @f4 0x1406f1b70
// BGSProcedurePatrol::`scalar deleting destructor'
namespace f4m_1406f1b80 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void BGSProcedureBase_dtor(void* object);

// src: RTTI (BGSProcedurePatrol, vtable slot 0 is its scalar deleting destructor)
class BGSProcedurePatrol
{
public:
	virtual ~BGSProcedurePatrol() { BGSProcedureBase_dtor(this); }

	void* BGSProcedurePatrol_scalar_deleting_destructor(unsigned int flags);
};

void* BGSProcedurePatrol::BGSProcedurePatrol_scalar_deleting_destructor(unsigned int flags)
{
	this->BGSProcedurePatrol::~BGSProcedurePatrol();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1406f1b80

// @f4 0x1406f1bd0
// BGSProcedurePatrolExecState::`scalar deleting destructor'
namespace f4m_1406f1be0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BGSProcedurePatrolExecState_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSProcedurePatrolExecState_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BGSProcedurePatrolExecState_dtor(apArg1, apArg2);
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
}   // namespace f4m_1406f1be0

// @f4 0x1406f1c30
// BSPathingLocation::`scalar deleting destructor'
namespace f4m_1406f1c40 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSPathingLocation_dtor(void*, int);

void* BSPathingLocation_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSPathingLocation_dtor(apArg1, apArg2);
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
}   // namespace f4m_1406f1c40

// @f4 0x1406f1c90
// BSTArray<BSPathingLocation,BSScrapArrayAllocator>::Add   bstarray.inl:602
namespace f4m_1406f1ca0 {
extern void* DAT_142c49db8;
extern void* DAT_142c496c8;
extern uint32_t BSTArrayBase_AddUninitialized(void* a_base, void* a_functor, uint32_t a_capacity, uint32_t a_elemSize);
extern void BSPathingLocation_ctor(void* a_elem, const void* a_src);

struct Functor_1406f1ca0 {
    void* vftable;
    void* m_allocator;
};

struct Array_1406f1ca0 {
    uint64_t m_o00;
    uint8_t* m_o08;
    uint32_t m_o10;
    uint32_t m_o14;
    uint8_t m_o18[8];
};

uint32_t BSTArray_Add_3(Array_1406f1ca0* a_this, const void* a_src) {
    Functor_1406f1ca0 functor;
    functor.vftable = &DAT_142c49db8;
    functor.m_allocator = a_this;
    uint32_t idx = BSTArrayBase_AddUninitialized(a_this->m_o18, &functor, a_this->m_o10, 0x30);
    functor.vftable = &DAT_142c496c8;
    uint8_t* elem = a_this->m_o08 + (static_cast<uint64_t>(idx) * 0x30);
    if (elem) {
        BSPathingLocation_ctor(elem, a_src);
    }
    return idx;
}
}   // namespace f4m_1406f1ca0

// @f4 0x1406f1d90
// BSTArray<BSPathingLocation,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1406f1da0 {
struct BSPathingLocation;  // BSPathingLocation
class ScrapHeap;

// BSTArray<BSPathingLocation, BSScrapArrayAllocator>
struct BSPathingLocationArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPathingLocationArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 48  /* sizeof(BSPathingLocation) */);
}
}   // namespace f4m_1406f1da0

// @f4 0x1406f1dd0
// BSTArray<BSPathingLocation,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_1406f1de0 {
extern "C" void BSPathingLocation_dtor(void*);
extern "C" void BSScrapArrayAllocator_Deallocate(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint64_t v5;
};
struct Arr {
    uint64_t u0;
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void BSTArray_Clear(Arr* arr, bool freeMem) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                BSPathingLocation_dtor(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (freeMem) {
            BSScrapArrayAllocator_Deallocate(arr);
        }
        arr->size = 0;
    }
}
}   // namespace f4m_1406f1de0

// @f4 0x1406f1f10
// BSTDerivedCreator<BGSProcedurePatrol,IProcedure>::Destroy   bstcreatefactory.h:111
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
namespace f4m_1406f1f20 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedure_DESTRUCTOR_DECLARED
#define IProcedure_DESTRUCTOR_DECLARED
class IProcedure {
public:
    virtual ~IProcedure();
};
#endif

void BSTDerivedCreator_Destroy(void*, IProcedure* product)
{
    delete product;
}
}   // namespace f4m_1406f1f20
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x1406f1f30
// BSTArray<BSPathingLocation,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1406f1f40 {
void BSPathingLocation_dtor(void* element);

struct Element48_1406f1f40
{
    uint8_t unk00[0x30];
};

struct ElementOwner_1406f1f40
{
    void* unk00;
    Element48_1406f1f40* elements;
};

void BSTArray_DestructItems(ElementOwner_1406f1f40* owner, uint32_t index, uint32_t count)
{
    Element48_1406f1f40* element = &owner->elements[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        BSPathingLocation_dtor(element);
        ++element;
    }
}
}   // namespace f4m_1406f1f40

// @f4 0x1406f1fa0
// BGSProcedureTyped<BGSProcedureBase,&kProcedurePatrolParamTypes>::GetParamRequired   bgsprocedure.h:354
namespace f4m_1406f1fb0 {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo kProcedurePatrolParamTypes_f[];

uint8_t BGSProcedureTyped_GetParamRequired(const void*, uint32_t index)
{
    return kProcedurePatrolParamTypes_f[index].type;
}
}   // namespace f4m_1406f1fb0

// @f4 0x1406f1fc0
// GetPtr   bstsmartpointer.h:74
namespace f4m_1406f1fd0 {
struct Object_1406f1fd0
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t GetPtr_f(const Object_1406f1fd0* object)
{
    return object->value;
}
}   // namespace f4m_1406f1fd0

// @f4 0x1406f1fd0
// PatrolRefData::GetTimeAtRef   packagedatapatrol.h:100
namespace f4m_1406f1fe0 {
struct UnkObject {
    float unk00;
};

float PatrolRefData_GetTimeAtRef(UnkObject* self) {
    return self->unk00;
}
}   // namespace f4m_1406f1fe0

// @f4 0x1406f1fe0
// BSTArray<BSPathingLocation,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1406f1ff0 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 48);
}
}   // namespace f4m_1406f1ff0

// @f4 0x1406f2020
// BGSProcedureTyped<BGSProcedureBase,&kProcedurePatrolParamTypes>::QExpectedParamName   bgsprocedure.h:342
namespace f4m_1406f2030 {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo kProcedurePatrolParamTypes_f[];

const char* BGSProcedureTyped_QExpectedParamName(const void*, uint32_t index)
{
    return kProcedurePatrolParamTypes_f[index].name;
}
}   // namespace f4m_1406f2030

// @f4 0x1406f2040
// BGSProcedureTyped<BGSProcedureBase,&kProcedurePatrolParamTypes>::QExpectedParamType   bgsprocedure.h:336
namespace f4m_1406f2050 {
struct BGSProcedureParamInfo
{
    const char* name;    // 0x00
    uint64_t unk08;
    uint64_t unk10;
};

extern const BGSProcedureParamInfo DAT_14373fe98[];

// src: RTTI on the procedure parameter table, whose first entry is named "MinDistance".
// Looks up the parameter name stored in the table entry for the given index.
const char* BGSProcedureTyped_QExpectedParamType(const void* object, uint32_t index)
{
    return DAT_14373fe98[index].name;
}
}   // namespace f4m_1406f2050

// @f4 0x1406f2060
// BGSProcedureTyped<BGSProcedureBase,&kProcedurePatrolParamTypes>::QExpectedParamTypeName   bgsprocedure.h:348
namespace f4m_1406f2070 {
// BGSProcedureTyped_QExpectedParamTypeName: calls virtual function 1 of the object in entry a_index of the table DAT_14373fe98.
// src: reasoned (name unknown)
class Inner_1406f2070 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08
};

struct Entry_1406f2070 {
    Inner_1406f2070* object;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

extern Entry_1406f2070 DAT_14373fe98[];

struct Object_1406f2070 {
    uint64_t unk00;  // 00

    void BGSProcedureTyped_QExpectedParamTypeName(uint32_t a_index);
};

void Object_1406f2070::BGSProcedureTyped_QExpectedParamTypeName(uint32_t a_index)
{
    DAT_14373fe98[a_index].object->Unk01();
}
}   // namespace f4m_1406f2070

// @f4 0x1406f2080
// BGSProcessContext::QLoadIntoFurniture   bgsprocesscontext.h:273
namespace f4m_1406f2090 {
struct Inner1406f2090 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    uint32_t unk30;
    uint8_t value;
};

struct Outer1406f2090 {
    Inner1406f2090* inner;
};

uint8_t BGSProcessContext_QLoadIntoFurniture(const Outer1406f2090* self)
{
    return self->inner->value;
}
}   // namespace f4m_1406f2090

// @f4 0x1406f2090
// BGSProcessParams::QLoadIntoFurniture   bgsprocesscontext.h:187
namespace f4m_1406f20a0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t unk30;
    uint8_t unk34;
};

unsigned int BGSProcessParams_QLoadIntoFurniture(UnkObject* self) {
    return self->unk34;
}
}   // namespace f4m_1406f20a0

// @f4 0x1406f20a0
// BGSProcedureTyped<BGSProcedureBase,&kProcedurePatrolParamTypes>::QType   bgsprocedure.h:313
namespace f4m_1406f20b0 {
class BSFixedString;
extern BSFixedString BGSProcedureTyped_ProcedureTypeName;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedurePatrolParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedurePatrolParamTypes> {
public:
    virtual const BSFixedString& BGSProcedureTyped_QType() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedurePatrolParamTypes>::BGSProcedureTyped_QType() const
{
    return BGSProcedureTyped_ProcedureTypeName;
}
}   // namespace f4m_1406f20b0

// @f4 0x1406f20b0
// BGSTypedItem<BGSProcedurePatrolExecState,IProcedureTreeExecState>::QType   bgstypeditem.h:46
namespace f4m_1406f20c0 {
class BSFixedString;
extern BSFixedString BGSTypedItem_TypeName_2;

class BGSProcedurePatrolExecState;
class IProcedureTreeExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedurePatrolExecState, IProcedureTreeExecState> {
public:
    virtual const BSFixedString& BGSTypedItem_QType() const;
};

const BSFixedString& BGSTypedItem<BGSProcedurePatrolExecState, IProcedureTreeExecState>::BGSTypedItem_QType() const
{
    return BGSTypedItem_TypeName_2;
}
}   // namespace f4m_1406f20c0

// @f4 0x1406f20c0
// BGSProcedureTyped<BGSProcedureBase,&kProcedurePatrolParamTypes>::QTypeS   bgsprocedure.h:314
namespace f4m_1406f20d0 {
// Returns the address of the static data object bound at this address.
extern "C" const char BGSProcedureTyped_ProcedureTypeName;

const char* BGSProcedureTyped_QTypeS()
{
    return &BGSProcedureTyped_ProcedureTypeName;
}
}   // namespace f4m_1406f20d0

// @f4 0x1406f20d0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureUseIdleMarkerParamTypes>::QTypeS   bgsprocedure.h:314
namespace f4m_1406f20e0 {
// Returns the address of the static data object bound at this address.
extern "C" const char BGSProcedureTyped_ProcedureTypeName_2;

const char* BGSProcedureTyped_QTypeS_2()
{
    return &BGSProcedureTyped_ProcedureTypeName_2;
}
}   // namespace f4m_1406f20e0

// @f4 0x1406f20e0
// BSPathingLocation::QUnused   bspathinglocation.h:128
namespace f4m_1406f20f0 {
struct Self1406f20f0 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    uint16_t unk28;
    uint8_t flags;
};

bool BSPathingLocation_QUnused(const Self1406f20f0* self)
{
    return (self->flags & 2) > 0;
}
}   // namespace f4m_1406f20f0

// @f4 0x1406f20f0
// BGSProcessContext::SetProcedureControlsSpeedAtPathEnd   bgsprocesscontext.h:286
namespace f4m_1406f2100 {
struct PointerAtStart {
  char *pointer;
};

char *BGSProcessContext_SetProcedureControlsSpeedAtPathEnd(PointerAtStart *object) {
  char *target = object->pointer;
  target[0x33] = 1;
  return target;
}
}   // namespace f4m_1406f2100

// @f4 0x1406f2100
// BGSProcessParams::SetProcedureControlsSpeedAtPathEnd   bgsprocesscontext.h:196
namespace f4m_1406f2110 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint16_t unk30;
    uint8_t unk32;
    uint8_t unk33;
};

void BGSProcessParams_SetProcedureControlsSpeedAtPathEnd(UnkObject* self) {
    self->unk33 = 1;
}
}   // namespace f4m_1406f2110

// @f4 0x142a5ddd0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a5dde0 {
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
}   // namespace f4m_142a5dde0

// @f4 0x142a5de00
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a5de10 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a5de10

// @f4 0x142a5de10
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a5de20 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a5de20

// @f4 0x142a5de20
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142a5de30 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a5de30

// @f4 0x142a5de30
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a5de40 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a5de40

// @f4 0x142a5de40
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a5de50 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a5de50

// @f4 0x142a5de50
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142a5de60 {
void destroy_MaxKeyValue_5();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142a5de60

// @f4 0x142a5de60
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a5de70 {
void destroy_MaxKeyValue_6();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_6()
{
    atexit_f(destroy_MaxKeyValue_6);
}
}   // namespace f4m_142a5de70

// @f4 0x142a5de70
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDoneParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a5de80 {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_3[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_ProcedureTypeName();

void init_ProcedureTypeName()
{
    BSFixedString_ctor_2(BGSProcedureTyped_ProcedureTypeName_3);
    atexit_f(destroy_ProcedureTypeName);
}
}   // namespace f4m_142a5de80

// @f4 0x142a5de90
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedurePatrolParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a5dea0 {
extern unsigned char BGSProcedureTyped_ProcedureTypeName[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_ProcedureTypeName_2();

void init_ProcedureTypeName_2()
{
    BSFixedString_ctor_2(BGSProcedureTyped_ProcedureTypeName);
    atexit_f(destroy_ProcedureTypeName_2);
}
}   // namespace f4m_142a5dea0

// @f4 0x142a5deb0
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureSitParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a5dec0 {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_4[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_ProcedureTypeName_3();

void init_ProcedureTypeName_3()
{
    BSFixedString_ctor_2(BGSProcedureTyped_ProcedureTypeName_4);
    atexit_f(destroy_ProcedureTypeName_3);
}
}   // namespace f4m_142a5dec0

// @f4 0x142a5ded0
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureSleepParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a5dee0 {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_5[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_ProcedureTypeName_4();

void init_ProcedureTypeName_4()
{
    BSFixedString_ctor_2(BGSProcedureTyped_ProcedureTypeName_5);
    atexit_f(destroy_ProcedureTypeName_4);
}
}   // namespace f4m_142a5dee0

// @f4 0x142a5def0
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureUseIdleMarkerParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a5df00 {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_2[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_ProcedureTypeName_5();

void init_ProcedureTypeName_5()
{
    BSFixedString_ctor_2(BGSProcedureTyped_ProcedureTypeName_2);
    atexit_f(destroy_ProcedureTypeName_5);
}
}   // namespace f4m_142a5df00

// @f4 0x142a5df10
// `dynamic initializer for 'BGSTypedItem<BGSAIWorldLocationRefRadius,BGSAIWorldLocation>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5df20 {
extern unsigned char BGSTypedItem_TypeName_3[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName();

void init_TypeName()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_3);
    atexit_f(destroy_TypeName);
}
}   // namespace f4m_142a5df20

// @f4 0x142a5df30
// `dynamic initializer for 'BGSTypedItem<BGSProcedureDoneExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5df40 {
extern unsigned char BGSTypedItem_TypeName_4[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_2();

void init_TypeName_2()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_4);
    atexit_f(destroy_TypeName_2);
}
}   // namespace f4m_142a5df40

// @f4 0x142a5df50
// `dynamic initializer for 'BGSTypedItem<BGSProcedurePatrolExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5df60 {
extern unsigned char BGSTypedItem_TypeName_2[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_3();

void init_TypeName_3()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_2);
    atexit_f(destroy_TypeName_3);
}
}   // namespace f4m_142a5df60

// @f4 0x142a5df70
// `dynamic initializer for 'BGSTypedItem<BGSProcedureSitSleepExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5df80 {
extern unsigned char BGSTypedItem_TypeName[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_4();

void init_TypeName_4()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName);
    atexit_f(destroy_TypeName_4);
}
}   // namespace f4m_142a5df80

// @f4 0x142a5df90
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5dfa0 {
extern unsigned char BGSTypedItem_TypeName_5[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_5();

void init_TypeName_5()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_5);
    atexit_f(destroy_TypeName_5);
}
}   // namespace f4m_142a5dfa0

// @f4 0x142a5dfb0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5dfc0 {
extern unsigned char BGSTypedItem_TypeName_6[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_6();

void init_TypeName_6()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_6);
    atexit_f(destroy_TypeName_6);
}
}   // namespace f4m_142a5dfc0

// @f4 0x142a5dfd0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5dfe0 {
extern unsigned char BGSTypedItem_TypeName_7[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_7();

void init_TypeName_7()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_7);
    atexit_f(destroy_TypeName_7);
}
}   // namespace f4m_142a5dfe0

// @f4 0x142a5dff0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5e000 {
extern unsigned char BGSTypedItem_TypeName_8[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_8();

void init_TypeName_8()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_8);
    atexit_f(destroy_TypeName_8);
}
}   // namespace f4m_142a5e000

// @f4 0x142a5e010
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5e020 {
extern unsigned char BGSTypedItem_TypeName_9[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_9();

void init_TypeName_9()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_9);
    atexit_f(destroy_TypeName_9);
}
}   // namespace f4m_142a5e020

// @f4 0x142a5e030
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5e040 {
extern unsigned char BGSTypedItem_TypeName_10[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_10();

void init_TypeName_10()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_10);
    atexit_f(destroy_TypeName_10);
}
}   // namespace f4m_142a5e040

// @f4 0x142a5e050
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5e060 {
extern unsigned char BGSTypedItem_TypeName_11[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_11();

void init_TypeName_11()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_11);
    atexit_f(destroy_TypeName_11);
}
}   // namespace f4m_142a5e060

// @f4 0x142a5e070
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5e080 {
extern unsigned char BGSTypedItem_TypeName_12[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_12();

void init_TypeName_12()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_12);
    atexit_f(destroy_TypeName_12);
}
}   // namespace f4m_142a5e080

// @f4 0x142a5e090
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5e0a0 {
extern unsigned char BGSTypedItem_TypeName_13[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_13();

void init_TypeName_13()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_13);
    atexit_f(destroy_TypeName_13);
}
}   // namespace f4m_142a5e0a0

// @f4 0x142a5e0b0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureUseIdleMarkerExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5e0c0 {
extern unsigned char BGSTypedItem_TypeName_14[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_14();

void init_TypeName_14()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_14);
    atexit_f(destroy_TypeName_14);
}
}   // namespace f4m_142a5e0c0

// @f4 0x142a5e0d0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a5e0e0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a5e0e0

// @f4 0x142a5e0f0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a5e100 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a5e100

// @f4 0x142a5e110
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a5e120 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a5e120

// @f4 0x142a5e120
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a5e130 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a5e130

// @f4 0x142a5e140
// `anonymous namespace'::`dynamic initializer for 'fMaxAngleToBlendPathTangentsSC''   bgsprocedurepatrol.cpp:72
namespace f4m_142a5e150 {
extern float DEG_TO_RAD;
extern float DAT_142cf7b48;
extern float fMaxAngleToBlendPathTangentsSC_f;

void init_fMaxAngleToBlendPathTangentsSC()
{
	fMaxAngleToBlendPathTangentsSC_f = DAT_142cf7b48 * DEG_TO_RAD;
}
}   // namespace f4m_142a5e150

// @f4 0x142a5e160
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a5e170 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a5e170

// @f4 0x142a5e180
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142a5e190 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142a5e190

// @f4 0x142a5e1a0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a5e1b0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a5e1b0

// @f4 0x142a5e1c0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a5e1d0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a5e1d0

// @f4 0x142a5e1e0
// `dynamic initializer for 'kProcedurePatrolParamTypes''   bgsprocedurepatrol.cpp:149
namespace f4m_142a5e1f0 {
class BGSPackageDataBool;
class BGSPackageDataFloat;
class BGSPackageDataRef;
class IAITarget;


class PackageTypeInfo;
class IPackageDataTypeCheck {
public:
    virtual ~IPackageDataTypeCheck();
    virtual const PackageTypeInfo* GetInputType() const = 0;
    virtual const PackageTypeInfo* GetStorageType() const = 0;
};

template<class Input, class Storage>
class BGSPackageDataTypeCheck : public IPackageDataTypeCheck {
public:
    virtual const PackageTypeInfo* GetInputType() const;
    virtual const PackageTypeInfo* GetStorageType() const;
};

struct PackageParameter {
    const char* name;
    const IPackageDataTypeCheck* checker;
    bool required;
};

extern int atexit_f(void (*cleanup)());
extern PackageParameter kProcedurePatrolParamTypes_f[];

typedef BGSPackageDataTypeCheck<IAITarget, BGSPackageDataRef> RefTypeCheck;
extern RefTypeCheck DAT_1458cd1a8;
extern unsigned DAT_1458cd1b0;
extern void QInstanceS_2_destroy_Instance();

typedef BGSPackageDataTypeCheck<BGSPackageDataFloat, BGSPackageDataFloat> FloatTypeCheck;
extern FloatTypeCheck DAT_1458cd1c8;
extern unsigned DAT_1458cd1d0;
extern void QInstanceS_2_destroy_Instance_2();

typedef BGSPackageDataTypeCheck<BGSPackageDataBool, BGSPackageDataBool> BoolTypeCheck;
extern BoolTypeCheck DAT_1458cd1b8;
extern unsigned DAT_1458cd1c0;
extern void QInstanceS_2_destroy_Instance_3();

void init_kProcedurePatrolParamTypes()
{
    if (!(DAT_1458cd1b0 & 1)) {
        DAT_1458cd1b0 |= 1;
        new (&DAT_1458cd1a8) RefTypeCheck;
        atexit_f(QInstanceS_2_destroy_Instance);
    }
    kProcedurePatrolParamTypes_f[0].checker = &DAT_1458cd1a8;
    kProcedurePatrolParamTypes_f[0].required = true;

    kProcedurePatrolParamTypes_f[1].name = "PointRadius";
    if (!(DAT_1458cd1d0 & 1)) {
        DAT_1458cd1d0 |= 1;
        new (&DAT_1458cd1c8) FloatTypeCheck;
        atexit_f(QInstanceS_2_destroy_Instance_2);
    }
    kProcedurePatrolParamTypes_f[1].checker = &DAT_1458cd1c8;
    kProcedurePatrolParamTypes_f[1].required = true;

    kProcedurePatrolParamTypes_f[2].name = "Repeatable";
    if (!(DAT_1458cd1c0 & 1)) {
        DAT_1458cd1c0 |= 1;
        new (&DAT_1458cd1b8) BoolTypeCheck;
        atexit_f(QInstanceS_2_destroy_Instance_3);
    }
    kProcedurePatrolParamTypes_f[2].checker = &DAT_1458cd1b8;
    kProcedurePatrolParamTypes_f[2].required = true;

    kProcedurePatrolParamTypes_f[3].name = "StartAtNearestPoint";
    if (!(DAT_1458cd1c0 & 1)) {
        DAT_1458cd1c0 |= 1;
        new (&DAT_1458cd1b8) BoolTypeCheck;
        atexit_f(QInstanceS_2_destroy_Instance_3);
    }
    kProcedurePatrolParamTypes_f[3].checker = &DAT_1458cd1b8;
    kProcedurePatrolParamTypes_f[3].required = false;

    kProcedurePatrolParamTypes_f[4].name = "RideHorseIfPossible";
    if (!(DAT_1458cd1c0 & 1)) {
        DAT_1458cd1c0 |= 1;
        new (&DAT_1458cd1b8) BoolTypeCheck;
        atexit_f(QInstanceS_2_destroy_Instance_3);
    }
    kProcedurePatrolParamTypes_f[4].checker = &DAT_1458cd1b8;
    kProcedurePatrolParamTypes_f[4].required = false;

    kProcedurePatrolParamTypes_f[5].name = "StaticPathing";
    if (!(DAT_1458cd1c0 & 1)) {
        DAT_1458cd1c0 |= 1;
        new (&DAT_1458cd1b8) BoolTypeCheck;
        atexit_f(QInstanceS_2_destroy_Instance_3);
    }
    kProcedurePatrolParamTypes_f[5].checker = &DAT_1458cd1b8;
    kProcedurePatrolParamTypes_f[5].required = false;

    kProcedurePatrolParamTypes_f[6].name = "DefaultWaitTime";
    if (!(DAT_1458cd1d0 & 1)) {
        DAT_1458cd1d0 |= 1;
        new (&DAT_1458cd1c8) FloatTypeCheck;
        atexit_f(QInstanceS_2_destroy_Instance_2);
    }
    kProcedurePatrolParamTypes_f[6].checker = &DAT_1458cd1c8;
    kProcedurePatrolParamTypes_f[6].required = false;
}
}   // namespace f4m_142a5e1f0

// @f4 0x142a5e3f0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a5e400 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a056f4;
extern float DAT_145a056f8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a056f4 = fBS2HkScaleSC_f;
	DAT_145a056f8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a5e400

// @f4 0x142a5e420
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a5e430 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a056e4;
extern float DAT_145a056e8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a056e4 = fHk2BSScaleSC;
	DAT_145a056e8 = fHk2BSScaleSC;
}
}   // namespace f4m_142a5e430

// @f4 0x142bbb190
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bbb1a0 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void destroy_HandleEntries()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142bbb1a0

// @f4 0x142bbb1f0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bbb200 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bbb200

// @f4 0x142bbb200
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142bbb210 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bbb210

// @f4 0x142bbb210
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bbb220 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bbb220

// @f4 0x142bbb220
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bbb230 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bbb230

// @f4 0x142bbb230
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bbb240 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bbb240

// @f4 0x142bbb240
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bbb250 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bbb250

// @f4 0x142bbb250
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDoneParamTypes>::ProcedureTypeName''
namespace f4m_142bbb260 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_3;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_3); }
}   // namespace f4m_142bbb260

// @f4 0x142bbb260
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedurePatrolParamTypes>::ProcedureTypeName''
namespace f4m_142bbb270 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_2() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName); }
}   // namespace f4m_142bbb270

// @f4 0x142bbb270
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureSitParamTypes>::ProcedureTypeName''
namespace f4m_142bbb280 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_4;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_3() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_4); }
}   // namespace f4m_142bbb280

// @f4 0x142bbb280
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureSleepParamTypes>::ProcedureTypeName''
namespace f4m_142bbb290 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_5;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_4() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_5); }
}   // namespace f4m_142bbb290

// @f4 0x142bbb290
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureUseIdleMarkerParamTypes>::ProcedureTypeName''
namespace f4m_142bbb2a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_2;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_5() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_2); }
}   // namespace f4m_142bbb2a0

// @f4 0x142bbb2a0
// `dynamic atexit destructor for 'BGSTypedItem<BGSAIWorldLocationRefRadius,BGSAIWorldLocation>::TypeName''
namespace f4m_142bbb2b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_3;
void BSFixedString_dtor(void *object);

void destroy_TypeName() { BSFixedString_dtor(&BGSTypedItem_TypeName_3); }
}   // namespace f4m_142bbb2b0

// @f4 0x142bbb2b0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureDoneExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bbb2c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_4;
void BSFixedString_dtor(void *object);

void destroy_TypeName_2() { BSFixedString_dtor(&BGSTypedItem_TypeName_4); }
}   // namespace f4m_142bbb2c0

// @f4 0x142bbb2c0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedurePatrolExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bbb2d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_2;
void BSFixedString_dtor(void *object);

void destroy_TypeName_3() { BSFixedString_dtor(&BGSTypedItem_TypeName_2); }
}   // namespace f4m_142bbb2d0

// @f4 0x142bbb2d0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureSitSleepExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bbb2e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName;
void BSFixedString_dtor(void *object);

void destroy_TypeName_4() { BSFixedString_dtor(&BGSTypedItem_TypeName); }
}   // namespace f4m_142bbb2e0

// @f4 0x142bbb2e0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName''
namespace f4m_142bbb2f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_5;
void BSFixedString_dtor(void *object);

void destroy_TypeName_5() { BSFixedString_dtor(&BGSTypedItem_TypeName_5); }
}   // namespace f4m_142bbb2f0

// @f4 0x142bbb2f0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bbb300 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_6;
void BSFixedString_dtor(void *object);

void destroy_TypeName_6() { BSFixedString_dtor(&BGSTypedItem_TypeName_6); }
}   // namespace f4m_142bbb300

// @f4 0x142bbb300
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bbb310 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_7;
void BSFixedString_dtor(void *object);

void destroy_TypeName_7() { BSFixedString_dtor(&BGSTypedItem_TypeName_7); }
}   // namespace f4m_142bbb310

// @f4 0x142bbb310
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bbb320 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_8;
void BSFixedString_dtor(void *object);

void destroy_TypeName_8() { BSFixedString_dtor(&BGSTypedItem_TypeName_8); }
}   // namespace f4m_142bbb320

// @f4 0x142bbb320
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bbb330 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_9;
void BSFixedString_dtor(void *object);

void destroy_TypeName_9() { BSFixedString_dtor(&BGSTypedItem_TypeName_9); }
}   // namespace f4m_142bbb330

// @f4 0x142bbb330
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bbb340 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_10;
void BSFixedString_dtor(void *object);

void destroy_TypeName_10() { BSFixedString_dtor(&BGSTypedItem_TypeName_10); }
}   // namespace f4m_142bbb340

// @f4 0x142bbb340
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bbb350 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_11;
void BSFixedString_dtor(void *object);

void destroy_TypeName_11() { BSFixedString_dtor(&BGSTypedItem_TypeName_11); }
}   // namespace f4m_142bbb350

// @f4 0x142bbb350
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bbb360 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_12;
void BSFixedString_dtor(void *object);

void destroy_TypeName_12() { BSFixedString_dtor(&BGSTypedItem_TypeName_12); }
}   // namespace f4m_142bbb360

// @f4 0x142bbb360
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bbb370 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_13;
void BSFixedString_dtor(void *object);

void destroy_TypeName_13() { BSFixedString_dtor(&BGSTypedItem_TypeName_13); }
}   // namespace f4m_142bbb370

// @f4 0x142bbb370
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureUseIdleMarkerExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bbb380 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_14;
void BSFixedString_dtor(void *object);

void destroy_TypeName_14() { BSFixedString_dtor(&BGSTypedItem_TypeName_14); }
}   // namespace f4m_142bbb380

// @f4 0x142bbb380
// `BGSProcedurePatrol::InitSDM'::`2'::`dynamic atexit destructor for 'autoRegBGSProcedurePatrol''
namespace f4m_142bbb390 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c49d38;
extern void* autoRegBGSProcedurePatrol_f;

void InitSDM_2_destroy_autoRegBGSProcedurePatrol_2()
{
    autoRegBGSProcedurePatrol_f = &DAT_142c49d38;
}
}   // namespace f4m_142bbb390
