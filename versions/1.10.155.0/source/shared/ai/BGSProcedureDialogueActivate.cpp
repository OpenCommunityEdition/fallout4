#include "f4_common.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <new>
#include <stdint.h>
#include <atomic>
#include <intrin.h>
#include "BSTArray.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x1406c9450
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_1406c9460 {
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
}   // namespace f4m_1406c9460

// @f4 0x1406c9470
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_1406c9480 {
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
}   // namespace f4m_1406c9480

// @f4 0x1406c94b0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_1406c94c0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1406c94c0

// @f4 0x1406c94c0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406c94d0 {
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
}   // namespace f4m_1406c94d0

// @f4 0x1406c9510
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406c9520 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(DispatchSink* sink, Record* record);

bool lambda_4b841932_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1406c9520

// @f4 0x1406c9560
// BGSProcedureDialogueActivate::GetNumParamsExpected   bgsproceduredialogueactivate.cpp:81
namespace f4m_1406c9570 {
// src: RTTI .?AVBGSProcedureDialogueActivate@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureDialogueActivate {
public:
    virtual uint32_t BGSProcedureDialogueActivate_GetNumParamsExpected();  // vtable slot 17
};

// Returns the constant 3 for this class.
uint32_t BGSProcedureDialogueActivate::BGSProcedureDialogueActivate_GetNumParamsExpected()
{
    return 3;
}
}   // namespace f4m_1406c9570

// @f4 0x1406c9570
// BGSProcedureDialogueActivate::InitExecState   bgsproceduredialogueactivate.cpp:101
namespace f4m_1406c9580 {
extern __declspec(thread) unsigned etMemContextS;

struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned id) : previous(etMemContextS) {
    etMemContextS = id;
  }
  ~MemoryContext() throw() { etMemContextS = previous; }
};

class BSHandleRefObject : public NiRefObject {
public:
  void DecRefCount() throw() {
    unsigned refs =
        _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if (!(refs & 0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
extern const unsigned BSUntypedPointerHandle_hNull;
template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  NiPointer(const NiPointer &rhs) : m_pObject(rhs.m_pObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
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
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(BSUntypedPointerHandle_hNull) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
class HandleManager
    : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5>> {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry
    BSPointerHandleManager_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  IsValid(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle) {
    const unsigned int iIndex = aHandle.iBits & 0x1fffff;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        BSPointerHandleManager_HandleEntries[iIndex];
    bool bValid = false;
    if ((rEntry.iHandleEntryBits & 0x4000000) &&
        (rEntry.iHandleEntryBits & 0x3e00000) == (aHandle.iBits & 0x3e00000))
      bValid = (rEntry.spPointer.m_pObject->m_uiRefCount >> 11) == iIndex;
    return bValid;
  }
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut) throw();
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        BSPointerHandleManager_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefrHandles;

class Actor;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
class AIProcess;
class Actor : public TESObjectREFR {
public:
  char refAndActorState[0x300 - 0x30];
  AIProcess *pCurrentProcess;
  ActorHandle GetActorHandle() throw();
};
class TESPackage;
class BGSPackageDataList;
struct TargetContext {
  Actor *actor;
  TESPackage *package;
  TargetContext(Actor &actor, TESPackage *package)
      : actor(&actor), package(package) {}
};
class IAITarget {
public:
  virtual void TargetMethod0();
  virtual void TargetMethod1();
  virtual void TargetMethod2();
  virtual void TargetMethod3();
  virtual ObjectHandle GetTarget(const TargetContext &) throw();
};
class IPackageData {
public:
  virtual ~IPackageData();
  unsigned char flags;
  bool Boolean() const { return ((flags >> 1) & 1) != 0; }
};
class TargetData : public IAITarget, public IPackageData {};

class IAIWorldLocation {
public:
  struct Methods {
    void *slots[19];
    bool (*IsValid)(const IAIWorldLocation *);
  } *methods;
  bool IsValid() const throw() { return methods->IsValid(this); }
};

class BGSAIWorldLocationRefRadius : public IAIWorldLocation {
public:
  static BGSAIWorldLocationRefRadius *
  Allocate(const NiPointer<TESObjectREFR> &aspRef, float afRadius) throw();
};

class BGSAIWorldLocationFactory {
public:
  static void DestroySafe(const IAIWorldLocation *) throw();
};
class BGSProcedureDialogueActivateExecState {
public:
  virtual ~BGSProcedureDialogueActivateExecState();
  const IAIWorldLocation *pWaitLocation;
  const IAIWorldLocation *pTargetTriggerLocation;
  void *spPathRequest;
  ActorHandle hActorToSpeakTo;
  float fEventWaitTimer;
  unsigned __int64 TopicSelection;
  void *pDialogueExecState;
  bool bHeadTrackTarget;
  ActorHandle GetActorToSpeakTo() const { return hActorToSpeakTo; }
};
struct PackageContext {
  Actor *actor;
  TESPackage *package;
  BGSPackageDataList *data;
};
class BGSProcessContext {
public:
  PackageContext *package;
  BGSProcedureDialogueActivateExecState *state;
  BGSPackageDataList &Data() const { return *package->data; }
};
class IPackageDataAIWorldLocationHandle;
class BGSProcedureBase {
public:
  struct ParameterArray {
    void *entries;
    unsigned capacity;
    unsigned size;
    bool bPointerMode;
    IPackageData *BGSProcedureBase_ParameterArray_GetParam(unsigned, BGSPackageDataList &) const throw();
  };
  virtual ~BGSProcedureBase();
  ParameterArray Parameters;
  IPackageDataAIWorldLocationHandle *
  AllocateLocation(BGSProcessContext &, unsigned,
                   const IAIWorldLocation *&) const throw();
  bool GetBool(const BGSProcessContext &context, unsigned index) const {
    IPackageData *pParam = Parameters.BGSProcedureBase_ParameterArray_GetParam(index, context.Data());
    return pParam ? pParam->Boolean() : true;
  }
};

class BGSProcedureDialogueActivate : public BGSProcedureBase {
public:
  virtual void InitExecState(BGSProcessContext &arContext) const throw();
};
// src: PC_PDB_2019 0x1406c9580
void BGSProcedureDialogueActivate::InitExecState(
    BGSProcessContext &arContext) const throw() {
  Actor *actor = arContext.package->actor;
  if (!actor->pCurrentProcess)
    return;
  BGSProcedureDialogueActivateExecState *state = arContext.state;
  if (BSPointerHandleManagerInterface<Actor, HandleManager>::IsValid(
          state->GetActorToSpeakTo()))
    return;
  TargetData *target =
      static_cast<TargetData *>(Parameters.BGSProcedureBase_ParameterArray_GetParam(0, arContext.Data()));
  TargetContext targContext(*actor, arContext.package->package);
  ObjectHandle htarget =
      target ? ObjectHandle(target->GetTarget(targContext)) : ObjectHandle();
  NiPointer<TESObjectREFR> sptarget;
  RefrHandles::GetSmartPointer(htarget, sptarget);
  if (sptarget) {
    Actor *targetActor = sptarget.m_pObject->cFormType == 0x41
                             ? static_cast<Actor *>(sptarget.m_pObject)
                             : 0;
    if (targetActor)
      state->hActorToSpeakTo = targetActor->GetActorHandle();
    if (!state->pWaitLocation || !state->pWaitLocation->IsValid()) {
      AllocateLocation(arContext, 1, state->pWaitLocation);
      if (!state->pWaitLocation || !state->pWaitLocation->IsValid()) {
        MemoryContext context(0x70);
        BGSAIWorldLocationFactory::DestroySafe(state->pWaitLocation);
        state->pWaitLocation =
            BGSAIWorldLocationRefRadius::Allocate(sptarget, 128.0f);
      }
    }
    state->bHeadTrackTarget = GetBool(arContext, 2);
  }
}
}   // namespace f4m_1406c9580

// @f4 0x1406c97b0
// BGSProcedureDialogueActivate::InitActorLocation   bgsproceduredialogueactivate.cpp:159
namespace f4m_1406c97c0 {
extern "C" void BGSVisitProceduresInitActorLocation_SetInitialLocation(void* self, void* ptr);

struct VTable_1406c97c0 {
    uint64_t unk_field_1[9];
    void* (__fastcall* func48)(void* self);
};

struct Obj_1406c97c0 {
    VTable_1406c97c0* vtable;
};

struct Inner_1406c97c0 {
    uint64_t unk_field_2;
    void* ptr;
};

struct Arg_1406c97c0 {
    uint64_t unk_field_3;
    Inner_1406c97c0* inner;
};

extern "C" void BGSProcedureDialogueActivate_InitActorLocation(Obj_1406c97c0* self, Arg_1406c97c0* arg, void* out)
{
    Inner_1406c97c0* inner = arg->inner;
    if (inner->ptr == nullptr) {
        self->vtable->func48(self);
    }
    void* ptr = inner->ptr;
    if (ptr != nullptr) {
        BGSVisitProceduresInitActorLocation_SetInitialLocation(out, ptr);
    }
}
}   // namespace f4m_1406c97c0

// @f4 0x1406c99c0
// BGSProcedureDialogueActivate::InitSDM   bgsproceduredialogueactivate.cpp:88
namespace f4m_1406c99d0 {
class BGSProcedureDialogueActivate; // src: RTTI
class IProcedure;                   // src: RTTI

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

typedef BSTCreateFactoryManager<BSFixedString, IProcedure, 256>     ProcedureFactoryManager;
typedef BSTDerivedCreator<BGSProcedureDialogueActivate, IProcedure> ProcedureDialogueActivateCreator;

extern "C" ProcedureFactoryManager* BSTSingletonImplicit_QInstance();

extern "C" BSFixedString BGSProcedureTyped_ProcedureTypeName;
extern "C" uint64_t      autoRegBGSProcedureDialogueActivate_f;
extern "C" uint32_t      DAT_145a05128;
extern "C" void          InitSDM_2_destroy_autoRegBGSProcedureDialogueActivate();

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

void RegisterProcedureDialogueActivateFactory() // src: RTTI
{
    BGSProcedureTyped_ProcedureTypeName.Assign( "DialogueActivate" );

    if ( ( DAT_145a05128 & 1 ) == 0 )
    {
        DAT_145a05128 |= 1;
        void* self = new ( &autoRegBGSProcedureDialogueActivate_f )
            AutoRegisterFactory<ProcedureDialogueActivateCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &BSTSingletonImplicit_QInstance()->table;
        uint32_t               crc;
        BSCRC32_GenerateCRC( &crc, BGSProcedureTyped_ProcedureTypeName.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !BSTScatterTableKernel_SetAt( table, table->entries, hash, &BGSProcedureTyped_ProcedureTypeName, &self, &existing ) )
        {
            BSTScatterTableBase_Rehash( table );
        }
        new ( &autoRegBGSProcedureDialogueActivate_f )
            AutoRegisterCreator<BGSProcedureDialogueActivate, ProcedureFactoryManager>();
        atexit_f( &InitSDM_2_destroy_autoRegBGSProcedureDialogueActivate );
    }
}
}   // namespace f4m_1406c99d0

// @f4 0x1406c9af0
// BGSProcedureDialogueActivateExecState::BGSProcedureDialogueActivateExecState   bgsproceduredialogueactivate.cpp:242
namespace f4m_1406c9b00 {
extern uint8_t DAT_142cf2d98[];
void BGSTopicSubtypeUnion_ctor(uint64_t);

uint64_t * BGSProcedureDialogueActivateExecState_ctor(uint64_t *argument1)

{
  *argument1 = (uint64_t)DAT_142cf2d98;
  argument1[1] = 0;
  argument1[2] = 0;
  argument1[3] = 0;
  *(uint32_t *)(argument1 + 4) = 0;
  *(uint32_t *)((int64_t)argument1 + 0x24) = 0xbf800000;
  BGSTopicSubtypeUnion_ctor((uint64_t)(argument1 + 5));
  argument1[6] = 0;
  *(uint16_t *)(argument1 + 7) = 0;
  *(uint8_t *)((int64_t)argument1 + 0x3a) = 0;
  return argument1;
}
}   // namespace f4m_1406c9b00

// @f4 0x1406c9c50
// BGSProcedureDialogueActivateExecState::~BGSProcedureDialogueActivateExecState   bgsproceduredialogueactivate.cpp:678
namespace f4m_1406c9c60 {
uint64_t BGSProcedureDialogueActivateExecState_RecycleChildren();
uint64_t BGSTopicSubtypeUnion_dtor(uint64_t);
class DispatchInterface1406c9c60_38 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern unsigned char DAT_142cf2d98[];
extern unsigned char DAT_142c49808[];

uint64_t BGSProcedureDialogueActivateExecState_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cf2d98);
    BGSProcedureDialogueActivateExecState_RecycleChildren();
    BGSTopicSubtypeUnion_dtor(arg1 + 0x28);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    if (value4 == 0) {
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c49808);
        return reinterpret_cast<uintptr_t>(DAT_142c49808);
    }
    const uint32_t atomicValue5 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value4 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue5 != 0) {
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c49808);
        return reinterpret_cast<uintptr_t>(DAT_142c49808);
    }
    reinterpret_cast<DispatchInterface1406c9c60_38*>(value4)->Invoke(1);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c49808);
    return reinterpret_cast<uintptr_t>(DAT_142c49808);
}
}   // namespace f4m_1406c9c60

// @f4 0x1406c9e00
// BGSProcedureDialogueActivateExecState::CleanUp   bgsproceduredialogueactivate.cpp:814
namespace f4m_1406c9e10 {
// src: RTTI .?AVBGSProcedureDialogueActivateExecState@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureDialogueActivateExecState {
public:
    virtual void BGSProcedureDialogueActivateExecState_CleanUp();  // vtable slot 1
};

// Does nothing in this class.
void BGSProcedureDialogueActivateExecState::BGSProcedureDialogueActivateExecState_CleanUp()
{
}
}   // namespace f4m_1406c9e10

// @f4 0x1406c9e10
// BGSProcedureDialogueActivateExecState::Process   bgsproceduredialogueactivate.cpp:250
namespace f4m_1406c9e20 {
extern "C" int Actor_GetProcessLevel(void* self);
extern "C" void BGSProcedureDialogueActivateExecState_ProcessLow(void* self, void* arg);
extern "C" void BGSProcedureDialogueActivateExecState_ProcessHigh(void* self, void* arg);

extern "C" void BGSProcedureDialogueActivateExecState_Process(void* self, void* arg)
{
    void* vtable = *reinterpret_cast<void**>(arg);
    void* obj = *reinterpret_cast<void**>(vtable);
    int result = Actor_GetProcessLevel(obj);
    if (result < 0) {
        return;
    }
    if (result > 1) {
        if (result > 3) {
            return;
        }
        BGSProcedureDialogueActivateExecState_ProcessLow(self, arg);
        return;
    }
    BGSProcedureDialogueActivateExecState_ProcessHigh(self, arg);
}
}   // namespace f4m_1406c9e20

// @f4 0x1406c9e70
// BGSProcedureDialogueActivateExecState::SaveGame   bgsproceduredialogueactivate.cpp:689
namespace f4m_1406c9e80 {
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

// src: RTTI (Actor)
class Actor : public TESForm, public BSHandleRefObject
{
};

// src: symbol map (BSPointerHandle<Actor>)
struct ActorHandle
{
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
bool BSPointerHandleManagerInterface_GetSmartPointer(ActorHandle& handle, Actor*& actor);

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
    BSPointerHandleManagerInterface_GetSmartPointer(handle, actor.m_pointer);
    return actor;
}

// src: symbol map (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveString(const char* string, uint32_t flags);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 8 bytes go through SaveDataEndian
    template <class T>
    void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 8) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                const T copy = value;
                const uint32_t size = m_size + sizeof(T);
                if (size > m_capacity)
                    ExpandBuffer(size);
                *(T*)(m_buffer + m_size) = copy;
                m_size = size;
            }
        }
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019 (BGSSaveFormBuffer)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    uint8_t pad18[0x30 - 0x18];
};

class CustomActorPackageData;

// src: RTTI (BSPathingRequest)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    volatile long m_refCount;   // 08
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T>
struct BSTSmartPointer
{
    BSTSmartPointer(const BSTSmartPointer& other) : m_pointer(other.m_pointer)
    {
        if (m_pointer)
            _InterlockedIncrement(&m_pointer->m_refCount);
    }

    T* m_pointer;
};

// src: RTTI (BSPathingStreamWrite)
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
    virtual void vf0a();
    virtual void vf0b();
    // src: reasoned name (slot 12, writes a pathing request smart pointer)
    virtual void WriteRequest(const BSTSmartPointer<BSPathingRequest>& request);
};

// src: symbol map (PathingStreamSaveGame); constructor and destructor are out of line
struct PathingStreamSaveGame
{
    void PathingStreamSaveGame_ctor(BGSSaveGameBuffer* buffer);                // constructor
    void PathingStreamSaveGame_dtor();                                         // destructor

    BSPathingStreamWrite& Stream() { return *reinterpret_cast<BSPathingStreamWrite*>(this); }

    void* m_vtable;                 // 00
    BGSSaveGameBuffer* m_buffer;    // 08
};

// src: RTTI (IAIWorldLocation)
class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();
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
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    // src: reasoned name (slot 23, the type name saved before the location)
    virtual const BSFixedString& GetSaveTypeName() const;
    virtual void SaveGame(BGSSaveFormBuffer* buffer) const;       // slot 24
};

// src: PC_PDB_2019 (BGSTopicSubtypeUnion)
class BGSTopicSubtypeUnion
{
public:
    void SaveGame(BGSSaveFormBuffer* buffer);

    uint8_t pad00[0x8];
};

// src: PC_PDB_2019 (IProcedureTreeExecState)
class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apCustomData);   // slot 6
};

class BGSProcedureDialogueExecState : public IProcedureTreeExecState
{
};

// src: PC_PDB_2019 (BGSProcedureDialogueActivateExecState)
class BGSProcedureDialogueActivateExecState : public IProcedureTreeExecState
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apCustomData);

    const IAIWorldLocation* pWaitLocation;                  // 08
    const IAIWorldLocation* pTargetTriggerLocation;         // 10
    BSTSmartPointer<BSPathingRequest> spPathRequest;        // 18
    ActorHandle hActorToSpeakTo;                            // 20
    float fEventWaitTimer;                                  // 24
    BGSTopicSubtypeUnion TopicSelection;                    // 28
    BGSProcedureDialogueExecState* pDialogueExecState;      // 30
    bool bHeadTrackTarget;                                  // 38
    bool bSceneRequested;                                   // 39
    bool bScenePlaying;                                     // 3a
};

// src: PC_PDB_2019 0x1406c9e80
void BGSProcedureDialogueActivateExecState::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apCustomData)
{
    bool bhasWaitLocation = pWaitLocation != 0;
    bool bhasTargetTriggerLocation = pTargetTriggerLocation != 0;
    bool bhasDialogueExecState = pDialogueExecState != 0;
    apSaveGameBuffer->Write(bhasWaitLocation);
    if (bhasWaitLocation) {
        apSaveGameBuffer->SaveString(pWaitLocation->GetSaveTypeName().QString(), 0);
        pWaitLocation->SaveGame(apSaveGameBuffer);
    }
    apSaveGameBuffer->Write(bhasTargetTriggerLocation);
    if (bhasTargetTriggerLocation) {
        apSaveGameBuffer->SaveString(pTargetTriggerLocation->GetSaveTypeName().QString(), 0);
        pTargetTriggerLocation->SaveGame(apSaveGameBuffer);
    }
    ActorPointer actor = LookupActor(hActorToSpeakTo);
    apSaveGameBuffer->SaveFormID(actor.m_pointer, 0);
    if (actor.m_pointer)
        actor.m_pointer->DecRefHandle();
    TopicSelection.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->Write(bhasDialogueExecState);
    if (bhasDialogueExecState)
        pDialogueExecState->SaveGame(apSaveGameBuffer, apCustomData);
    apSaveGameBuffer->Write(bHeadTrackTarget);
    PathingStreamSaveGame stream;
    stream.PathingStreamSaveGame_ctor(apSaveGameBuffer);
    BSTSmartPointer<BSPathingRequest> sprequest(spPathRequest);
    stream.Stream().WriteRequest(sprequest);
    BSPathingRequest* request = sprequest.m_pointer;
    if (request && _InterlockedDecrement(&request->m_refCount) == 0)
        delete request;
    stream.PathingStreamSaveGame_dtor();
}
}   // namespace f4m_1406c9e80

// @f4 0x1406ca400
// BGSProcedureDialogueActivateExecState::InitLoadGame   bgsproceduredialogueactivate.cpp:775
namespace f4m_1406ca410 {
struct FUN_1406ca410_Sub {
    void* vtable;
};

struct FUN_1406ca410_Obj {
    uint64_t unk00;
    FUN_1406ca410_Sub* unk08;
    FUN_1406ca410_Sub* unk10;
};

extern "C" void BGSProcedureDialogueActivateExecState_InitLoadGame(FUN_1406ca410_Obj* self, void* arg)
{
    FUN_1406ca410_Sub* a = self->unk08;
    if (a != nullptr) {
        void** vt = *reinterpret_cast<void***>(a);
        reinterpret_cast<void(*)(FUN_1406ca410_Sub*)>(vt[0x1A])(a);
    }
    FUN_1406ca410_Sub* b = self->unk10;
    if (b != nullptr) {
        void** vt = *reinterpret_cast<void***>(b);
        reinterpret_cast<void(*)(FUN_1406ca410_Sub*, void*)>(vt[0x1A])(b, arg);
    }
}
}   // namespace f4m_1406ca410

// @f4 0x1406caf00
// <lambda_4fc2d153cafd8919e1e849be8849f90a>::operator()   aiprocess.h:1380
namespace f4m_1406caf10 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_4fc2d153_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_1406caf10

// @f4 0x1406caf30
// <lambda_6583f6abed82d2600308fef964ff767e>::operator()   aiprocess.h:1395
namespace f4m_1406caf40 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_6583f6ab_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_1406caf40

// @f4 0x1406caf50
// UnitTestBGSProcedureDialogueActivate   bgsproceduredialogueactivate.cpp:822
namespace f4m_1406caf60 {
struct BSFixedString_1406caf60 {
    const char* data;
};

struct _Obj_1406caf60 {
    void** vtbl;
    void Destroy() {
        typedef void (__fastcall *Fn)(void*, int);
        ((Fn)vtbl[0])(this, 1);
    }
};

struct _Val_1406caf60 {
    void** vtbl;
    _Obj_1406caf60* GetObj() {
        typedef _Obj_1406caf60* (__fastcall *Fn)(void*);
        return ((Fn)vtbl[1])(this);
    }
};

struct _Entry_1406caf60 {
    const char* key;
    _Val_1406caf60* val;
    _Entry_1406caf60* next;
};

extern "C" {
    extern BSFixedString_1406caf60 BGSProcedureTyped_ProcedureTypeName;
    void BSCRC32_GenerateCRC(uint32_t* outHash, const char* key, uint32_t seed);
}

struct _Table_1406caf60 {
    uint8_t unk00[0x0c];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t sentinelIdx;
    _Entry_1406caf60* sentinel;
    uint8_t unk20[0x1820 - 0x20];
    _Entry_1406caf60* entries;

    _Entry_1406caf60* Find(uint32_t h, const BSFixedString_1406caf60& key) {
        _Entry_1406caf60* res = 0;
        if (entries) {
            _Entry_1406caf60* cur = &entries[h & (capacity - 1)];
            if (cur && cur->next) {
                do {
                    if (cur->key == key.data) {
                        res = cur;
                        break;
                    }
                    cur = cur->next;
                } while (cur && cur != sentinel);
            }
        }
        return res;
    }
};

extern "C" _Table_1406caf60* BSTSingletonImplicit_QInstance();

// Looks up a named entry in the scatter table and destroys its bound object.
// src: reasoned name
void DestroyNamedEntry_1406caf60() {
    _Table_1406caf60* tbl = BSTSingletonImplicit_QInstance();
    const BSFixedString_1406caf60& k = BGSProcedureTyped_ProcedureTypeName;
    uint32_t h;
    BSCRC32_GenerateCRC(&h, k.data, 0);
    _Entry_1406caf60* found = tbl->Find(h, k);
    if (found && found->val) {
        _Obj_1406caf60* obj = found->val->GetObj();
        if (obj) {
            obj->Destroy();
        }
    }
}
}   // namespace f4m_1406caf60

// @f4 0x1406cb010
// <lambda_91fb3ca8c26bf5e1b029cc678a56eeab>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406cb020 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_91fb3ca8_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406cb020

// @f4 0x1406cb090
// <lambda_2d5e564827748454808fc54423dc331f>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406cb0a0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_2d5e5648_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406cb0a0

// @f4 0x1406cb140
// <lambda_40ae85ddbf1fbd6086e64812577c7a6d>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406cb150 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(DispatchSink* sink, Record* record);

bool lambda_40ae85dd_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1406cb150

// @f4 0x1406cb190
// <lambda_40ae85ddbf1fbd6086e64812577c7a6d>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1406cb1a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_40ae85dd(ManagedObject* const& object)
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
}   // namespace f4m_1406cb1a0

// @f4 0x1406cb210
// <lambda_51631390c2de5e9439309174fae320dd>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406cb220 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_51631390_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1406cb220

// @f4 0x1406cb230
// <lambda_51631390c2de5e9439309174fae320dd>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1406cb240 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_51631390(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1406cb240

// @f4 0x1406cb280
// <lambda_0464432cfe0728b801dbc33128cb0dda>::operator()   aiprocess.h:1441
namespace f4m_1406cb290 {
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
int lambda_0464432c_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_1406cb290

// @f4 0x1406cb2c0
// <lambda_59cf8b06b8e093011faec2b5585d5e19>::operator()   aiprocess.h:1453
namespace f4m_1406cb2d0 {
void BSTArray_Add_2(void* apArg1);

int lambda_59cf8b06_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_1406cb2d0

// @f4 0x1406cb300
// <lambda_f2c7aff5a290f47bad4d893436972479>::operator()   aiprocess.h:1441
namespace f4m_1406cb310 {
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
int lambda_f2c7aff5_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add_2(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_1406cb310

// @f4 0x1406cb350
// AutoRegisterCreator<BGSProcedureDialogueActivate,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::AutoRegisterCreator<BGSProcedureDialogueActivate,BSTCreateFactoryManager<BSFixedString,IProced   bstcreatefactory.h:124
namespace f4m_1406cb360 {
class BGSProcedureDialogueActivate;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class IProcedure;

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
    bool BSTScatterTableBase_SetAtImpl(BSFixedString& key, IBSTCreator<IProcedure>*& creator);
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
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<BGSProcedureDialogueActivate, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public BSTDerivedCreator<BGSProcedureDialogueActivate, IProcedure > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IProcedure>* creator = this;
        BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<BGSProcedureDialogueActivate, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<BGSProcedureDialogueActivate, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<BGSProcedureDialogueActivate, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<BGSProcedureDialogueActivate, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >(key)
{
}
}   // namespace f4m_1406cb360

// @f4 0x1406cb3a0
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureDialogueActivate,IProcedure>,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::AutoRegisterFactory<BSTDerivedCreator<BGSProcedureDialogueActiva   bstfactory.h:205
namespace f4m_1406cb3b0 {
extern const unsigned char DAT_142cf2e28[];

struct AutoRegisterFactory // src: PDB 1.10.155
{
    const void* vftable; // src: PDB 1.10.155
};

struct BSTFactoryManager // src: PDB 1.10.155
{
    char padding[8];
    void* factories; // src: PDB 1.10.155 (scatter table)
};

extern BSTFactoryManager* BSTSingletonImplicit_QInstance(); // src: PDB 1.10.155 (QInstance)
extern void BSTScatterTableBase_SetAtImpl(void* aTable, const void* aIdentifier, const void** aCreator); // src: PDB 1.10.155 (SetAtImpl)

// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureDialogueActivate,IProcedure>,...>::AutoRegisterFactory  // src: PDB 1.10.155
AutoRegisterFactory* AutoRegisterFactory_ctor(AutoRegisterFactory* aThis, const void* aIdentifier)
{
    aThis->vftable = DAT_142cf2e28;
    const void* registered = aThis;
    BSTFactoryManager* manager = BSTSingletonImplicit_QInstance();
    BSTScatterTableBase_SetAtImpl(&manager->factories, aIdentifier, &registered);
    return aThis;
}
}   // namespace f4m_1406cb3b0

// @f4 0x1406cb400
// BGSProcedureTyped<BGSProcedureBase,&kProcedureDialogueActivateParamTypes>::BGSProcedureTyped<BGSProcedureBase,&kProcedureDialogueActivateParamTypes>
namespace f4m_1406cb410 {
// The constructor of BGSProcedureTyped<BGSProcedureBase, kProcedureDialogueActivateParamTypes>: builds the procedure base
// (an empty parameter array, a cleared flag and two cleared fields), then sets its own vtable.
// src: RTTI (the two vtables it stores and the template arguments in their names)

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

struct BGSProcedureParamInfo;  // src: RTTI (the template argument's type)
extern const BGSProcedureParamInfo kProcedureDialogueActivateParamTypes[];  // src: RTTI (the template argument)

// One BSTArray: its heap block, then its count.
struct ParamArray_1406cb410 {
    ParamArray_1406cb410()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~ParamArray_1406cb410();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The procedure's parameters and whether they are set.
struct ParamList_1406cb410 {
    ParamList_1406cb410() { flag = false; }

    ParamArray_1406cb410 array;  // 00
    bool                 flag;   // 18
};

// The base of every AI procedure.  src: RTTI
class BGSProcedureBase {
public:
    BGSProcedureBase() : unk28(0), unk30(0) {}
    virtual ~BGSProcedureBase();

    ParamList_1406cb410  params;  // 08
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

template BGSProcedureTyped<BGSProcedureBase, kProcedureDialogueActivateParamTypes>::BGSProcedureTyped();
}   // namespace f4m_1406cb410

// @f4 0x1406cb490
// BGSProcedureDialogueActivate::BGSProcedureDialogueActivate   bgsproceduredialogueactivate.h:54
namespace f4m_1406cb4a0 {
struct ProcedureCondition;
struct ConditionArrayStorage
{
    ProcedureCondition* entries;
    uint32_t capacity;
    uint32_t count;
};

ConditionArrayStorage* BSTArrayHeapAllocator_ctor(ConditionArrayStorage* storage);
uint32_t* BSTArrayBase_ctor(uint32_t* count);

struct ConditionArray
{
    ConditionArrayStorage storage;
    uint32_t count;
};

struct ProcedureConditions
{
    ConditionArray array;
    bool active;

    ProcedureConditions()
    {
        BSTArrayHeapAllocator_ctor(&array.storage);
        BSTArrayBase_ctor(&array.count);
        active = false;
    }
};

class BGSProcedureBase
{
public:
    BGSProcedureBase() : procedureFlags(0), parent(0) {}

    virtual void Execute();

    ProcedureConditions conditions;
    uint32_t procedureFlags;
    BGSProcedureBase* parent;
};

class BGSProcedureDialogueActivate : public BGSProcedureBase
{
public:
    BGSProcedureDialogueActivate() {}
    BGSProcedureDialogueActivate* BGSProcedureDialogueActivate_ctor();
};

BGSProcedureDialogueActivate* BGSProcedureDialogueActivate::BGSProcedureDialogueActivate_ctor()
{
    this->BGSProcedureDialogueActivate::BGSProcedureDialogueActivate();
    return this;
}
}   // namespace f4m_1406cb4a0

// @f4 0x1406cb550
// AutoRegisterCreator<BGSProcedureDialogueActivate,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::`scalar deleting destructor'
namespace f4m_1406cb560 {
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
//   AutoRegisterCreator<BGSProcedureDialogueActivate, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* AutoRegisterCreator_BGSProcedureDialogueActivate_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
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
}   // namespace f4m_1406cb560

// @f4 0x1406cb5a0
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureDialogueActivate,IProcedure>,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::`scalar deleting destructor'
namespace f4m_1406cb5b0 {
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
}   // namespace f4m_1406cb5b0

// @f4 0x1406cb5f0
// BGSPackageDataTypeCheck<IPackageDataAIWorldLocationHandle,BGSPackageDataLocation>::`scalar deleting destructor'
namespace f4m_1406cb600 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c49858;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSPackageDataTypeCheck_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c49858;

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
}   // namespace f4m_1406cb600

// @f4 0x1406cb640
// BGSProcedureTyped<BGSProcedureBase,&kProcedureDialogueActivateParamTypes>::`scalar deleting destructor'
namespace f4m_1406cb650 {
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
}   // namespace f4m_1406cb650

// @f4 0x1406cb6a0
// BGSTypedItem<BGSProcedureDialogueActivateExecState,IProcedureTreeExecState>::`scalar deleting destructor'
namespace f4m_1406cb6b0 {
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
}   // namespace f4m_1406cb6b0

// @f4 0x1406cb6f0
// BSTDerivedCreator<BGSProcedureDialogueActivate,IProcedure>::`scalar deleting destructor'
namespace f4m_1406cb700 {
class IProcedure;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

template <class Product>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}

    IBSTCreator* BSTDerivedCreator_scalar_deleting_destructor(uint32_t deletionFlags)
    {
        this->IBSTCreator::~IBSTCreator();
        if (deletionFlags & 1)
        {
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, this, false);
        }
        return this;
    }
};

template class IBSTCreator<IProcedure>;
}   // namespace f4m_1406cb700

// @f4 0x1406cb740
// BGSProcedureDialogueActivate::`scalar deleting destructor'
namespace f4m_1406cb750 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void BGSProcedureBase_dtor(void* object);

// src: RTTI (BGSProcedureDialogueActivate, vtable slot 0 is its scalar deleting destructor)
class BGSProcedureDialogueActivate
{
public:
	virtual ~BGSProcedureDialogueActivate() { BGSProcedureBase_dtor(this); }

	void* BGSProcedureDialogueActivate_scalar_deleting_destructor(unsigned int flags);
};

void* BGSProcedureDialogueActivate::BGSProcedureDialogueActivate_scalar_deleting_destructor(unsigned int flags)
{
	this->BGSProcedureDialogueActivate::~BGSProcedureDialogueActivate();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1406cb750

// @f4 0x1406cb7a0
// BGSProcedureDialogueActivateExecState::`scalar deleting destructor'
namespace f4m_1406cb7b0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    Object2* m18; // +0x18
    uint8_t pad20[0x8];
    unsigned char m28; // +0x28
};

struct Object2
{
    virtual void* vf0(int);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_142c49808[];
extern unsigned char DAT_142cf2d98[];
extern unsigned char DAT_1438cc980[];
void* BGSTopicSubtypeUnion_dtor(void*);
void* BGSProcedureDialogueActivateExecState_RecycleChildren(Object*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* BGSProcedureDialogueActivateExecState_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142cf2d98;
    BGSProcedureDialogueActivateExecState_RecycleChildren(apArg1, apArg2);
    BGSTopicSubtypeUnion_dtor(&apArg1->m28);
    if (apArg1->m18 != 0)
    {
        Object2* value3 = apArg1->m18;
        if (_InterlockedDecrement((long*)&apArg1->m18->m8) == 0)
        {
            value3->vf0(1);
        }
    }
    apArg1->m0 = DAT_142c49808;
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
}   // namespace f4m_1406cb7b0

// @f4 0x1406cb8d0
// BSTDerivedCreator<BGSProcedureDialogueActivate,IProcedure>::Destroy   bstcreatefactory.h:111
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
namespace f4m_1406cb8e0 {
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
}   // namespace f4m_1406cb8e0
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x1406cb8f0
// BGSPackageDataTypeCheck<IPackageDataAIWorldLocationHandle,BGSPackageDataLocation>::GetDefaultTypeName   ipackagedata.h:148
namespace f4m_1406cb900 {
// src: reasoned name

extern unsigned char kPackageDataLocationTypeName[];

void* BGSPackageDataTypeCheck_GetDefaultTypeName()
{
    return kPackageDataLocationTypeName;
}
}   // namespace f4m_1406cb900

// @f4 0x1406cb900
// BGSProcedureDialogueActivateExecState::GetDialogueTopicSelection   bgsproceduredialogueactivate.h:89
namespace f4m_1406cb910 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint8_t unk28;
};

void* BGSProcedureDialogueActivateExecState_GetDialogueTopicSelection(UnkObject* self) {
    return &self->unk28;
}
}   // namespace f4m_1406cb910

// @f4 0x1406cb910
// TESPackage::GetDialogueWait   package.h:164
namespace f4m_1406cb920 {
struct Record_1406cb920
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned int flags;
};
unsigned char TESPackage_GetDialogueWait(const Record_1406cb920* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 5);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace f4m_1406cb920

// @f4 0x1406cb920
// BGSProcedureTyped<BGSProcedureBase,&kProcedureDialogueActivateParamTypes>::GetParamRequired   bgsprocedure.h:354
namespace f4m_1406cb930 {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo kProcedureDialogueActivateParamTypes_f[];

uint8_t BGSProcedureTyped_GetParamRequired(const void*, uint32_t index)
{
    return kProcedureDialogueActivateParamTypes_f[index].type;
}
}   // namespace f4m_1406cb930

// @f4 0x1406cb940
// BGSPackageDataTypeCheck<IPackageDataAIWorldLocationHandle,BGSPackageDataLocation>::GetTypeName   ipackagedata.h:143
namespace f4m_1406cb950 {
extern int DAT_145a05118;
extern unsigned char DAT_145a05110[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QTypeS_2_destroy_str();

void* BGSPackageDataTypeCheck_GetTypeName()
{
    if ((DAT_145a05118 & 1) == 0)
    {
        DAT_145a05118 = DAT_145a05118 | 1;
        BSFixedString_ctor(DAT_145a05110, "Location");
        atexit_f(QTypeS_2_destroy_str);
    }
    return DAT_145a05110;
}
}   // namespace f4m_1406cb950

// @f4 0x1406cb9a0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureDialogueActivateParamTypes>::QExpectedParamName   bgsprocedure.h:342
namespace f4m_1406cb9b0 {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo kProcedureDialogueActivateParamTypes_f[];

const char* BGSProcedureTyped_QExpectedParamName(const void*, uint32_t index)
{
    return kProcedureDialogueActivateParamTypes_f[index].name;
}
}   // namespace f4m_1406cb9b0

// @f4 0x1406cb9c0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureDialogueActivateParamTypes>::QExpectedParamType   bgsprocedure.h:336
namespace f4m_1406cb9d0 {
extern "C" {
    extern void* DAT_14373c4b8[];
}

extern "C" void* BGSProcedureTyped_QExpectedParamType(void* unused_rcx, uint32_t edx) {
    uint64_t index = (uint64_t)edx * 3;
    return DAT_14373c4b8[index];
}
}   // namespace f4m_1406cb9d0

// @f4 0x1406cb9e0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureDialogueActivateParamTypes>::QExpectedParamTypeName   bgsprocedure.h:348
namespace f4m_1406cb9f0 {
// BGSProcedureTyped_QExpectedParamTypeName: calls virtual function 1 of the object in entry a_index of the table DAT_14373c4b8.
// src: reasoned (name unknown)
class Inner_1406cb9f0 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08
};

struct Entry_1406cb9f0 {
    Inner_1406cb9f0* object;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

extern Entry_1406cb9f0 DAT_14373c4b8[];

struct Object_1406cb9f0 {
    uint64_t unk00;  // 00

    void BGSProcedureTyped_QExpectedParamTypeName(uint32_t a_index);
};

void Object_1406cb9f0::BGSProcedureTyped_QExpectedParamTypeName(uint32_t a_index)
{
    DAT_14373c4b8[a_index].object->Unk01();
}
}   // namespace f4m_1406cb9f0

// @f4 0x1406cba00
// BSTSingletonSDM<BGSAIOperationsMeter,BSTSingletonSDMOpStaticBuffer>::QInstance   bstsingleton.h:200
namespace f4m_1406cba10 {
extern void* DAT_145a01710;

void* BSTSingletonSDM_QInstance()
{
    return DAT_145a01710;
}
}   // namespace f4m_1406cba10

// @f4 0x1406cba10
// BSTSingletonSDMBase<BSTSDMTraits<BGSAIOperationsMeter,BSTSingletonSDMOpStaticBuffer<BGSAIOperationsMeter> > >::QInstance   bstsingleton.h:138
namespace f4m_1406cba20 {
extern void* DAT_145a01710;

void* BSTSingletonSDMBase_QInstance()
{
    return DAT_145a01710;
}
}   // namespace f4m_1406cba20

// @f4 0x1406cba20
// BGSPackageDataTypeCheck<IPackageDataAIWorldLocationHandle,BGSPackageDataLocation>::QInstanceS   ipackagedata.h:153
namespace f4m_1406cba30 {
extern "C" void* DAT_142cf2de8;
extern "C" void* QInstanceS_2_destroy_Instance;
extern "C" uint32_t DAT_145a05138;
extern "C" void* DAT_145a05130;
extern "C" void atexit_f(void* self);

extern "C" void* BGSPackageDataTypeCheck_QInstanceS()
{
    uint32_t flags = DAT_145a05138;
    if ((flags & 1) == 0) {
        DAT_145a05138 = flags | 1;
        DAT_145a05130 = &DAT_142cf2de8;
        atexit_f(&QInstanceS_2_destroy_Instance);
    }
    return &DAT_145a05130;
}
}   // namespace f4m_1406cba30

// @f4 0x1406cba60
// BGSProcedureTyped<BGSProcedureBase,&kProcedureDialogueActivateParamTypes>::QType   bgsprocedure.h:313
namespace f4m_1406cba70 {
class BSFixedString;
extern BSFixedString BGSProcedureTyped_ProcedureTypeName;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureDialogueActivateParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureDialogueActivateParamTypes> {
public:
    virtual const BSFixedString& BGSProcedureTyped_QType() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureDialogueActivateParamTypes>::BGSProcedureTyped_QType() const
{
    return BGSProcedureTyped_ProcedureTypeName;
}
}   // namespace f4m_1406cba70

// @f4 0x1406cba70
// BGSTypedItem<BGSProcedureDialogueActivateExecState,IProcedureTreeExecState>::QType   bgstypeditem.h:46
namespace f4m_1406cba80 {
class BSFixedString;
extern BSFixedString BGSTypedItem_TypeName;

class BGSProcedureDialogueActivateExecState;
class IProcedureTreeExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureDialogueActivateExecState, IProcedureTreeExecState> {
public:
    virtual const BSFixedString& BGSTypedItem_QType() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureDialogueActivateExecState, IProcedureTreeExecState>::BGSTypedItem_QType() const
{
    return BGSTypedItem_TypeName;
}
}   // namespace f4m_1406cba80

// @f4 0x1406cba80
// BGSProcedureTyped<BGSProcedureBase,&kProcedureDialogueActivateParamTypes>::QTypeS   bgsprocedure.h:314
namespace f4m_1406cba90 {
// src: reasoned name

extern unsigned char BGSProcedureTyped_ProcedureTypeName[];

void* BGSProcedureTyped_QTypeS()
{
    return BGSProcedureTyped_ProcedureTypeName;
}
}   // namespace f4m_1406cba90

// @f4 0x1406cba90
// IAIWorldLocationHandle::QTypeS   iaiworldlocation.h:136
namespace f4m_1406cbaa0 {
extern int DAT_145a05118;
extern unsigned char DAT_145a05110[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QTypeS_2_destroy_str();

void* IAIWorldLocationHandle_QTypeS()
{
    if ((DAT_145a05118 & 1) == 0)
    {
        DAT_145a05118 = DAT_145a05118 | 1;
        BSFixedString_ctor(DAT_145a05110, "Location");
        atexit_f(QTypeS_2_destroy_str);
    }
    return DAT_145a05110;
}
}   // namespace f4m_1406cbaa0

// @f4 0x142a58b90
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a58ba0 {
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
}   // namespace f4m_142a58ba0

// @f4 0x142a58bc0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a58bd0 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a58bd0

// @f4 0x142a58bd0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a58be0 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a58be0

// @f4 0x142a58be0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a58bf0 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a58bf0

// @f4 0x142a58bf0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a58c00 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a58c00

// @f4 0x142a58c00
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a58c10 {
extern uint8_t destroy_MaxKeyValue_4;
void* atexit_f(void*);

void* init_MaxKeyValue_4(void) {
    return atexit_f(&destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a58c10

// @f4 0x142a58c10
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDialogueActivateParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a58c20 {
void BSFixedString_ctor_2(void* object);
void atexit_f(void (*callback)());
void destroy_ProcedureTypeName();
extern uint64_t BGSProcedureTyped_ProcedureTypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_ProcedureTypeName() {
    BSFixedString_ctor_2(&BGSProcedureTyped_ProcedureTypeName);
    atexit_f(destroy_ProcedureTypeName);
}
}   // namespace f4m_142a58c20

// @f4 0x142a58c30
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDialogueParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a58c40 {
void BSFixedString_ctor_2(void* object);
void atexit_f(void (*callback)());
void destroy_ProcedureTypeName_2();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_2;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_ProcedureTypeName_2() {
    BSFixedString_ctor_2(&BGSProcedureTyped_ProcedureTypeName_2);
    atexit_f(destroy_ProcedureTypeName_2);
}
}   // namespace f4m_142a58c40

// @f4 0x142a58c50
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDoneParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a58c60 {
void BSFixedString_ctor_2(void* object);
void atexit_f(void (*callback)());
void destroy_ProcedureTypeName_3();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_3;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_ProcedureTypeName_3() {
    BSFixedString_ctor_2(&BGSProcedureTyped_ProcedureTypeName_3);
    atexit_f(destroy_ProcedureTypeName_3);
}
}   // namespace f4m_142a58c60

// @f4 0x142a58c70
// `dynamic initializer for 'BGSTypedItem<BGSAIWorldLocationRefRadius,BGSAIWorldLocation>::TypeName''   bgstypeditem.h:57
namespace f4m_142a58c80 {
void BSFixedString_ctor_2(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName();
extern uint64_t BGSTypedItem_TypeName_2;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName() {
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_2);
    atexit_f(destroy_TypeName);
}
}   // namespace f4m_142a58c80

// @f4 0x142a58c90
// `dynamic initializer for 'BGSTypedItem<BGSProcedureDialogueActivateExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a58ca0 {
void BSFixedString_ctor_2(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_2();
extern uint64_t BGSTypedItem_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_2() {
    BSFixedString_ctor_2(&BGSTypedItem_TypeName);
    atexit_f(destroy_TypeName_2);
}
}   // namespace f4m_142a58ca0

// @f4 0x142a58cb0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureDialogueExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a58cc0 {
void BSFixedString_ctor_2(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_3();
extern uint64_t BGSTypedItem_TypeName_3;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_3() {
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_3);
    atexit_f(destroy_TypeName_3);
}
}   // namespace f4m_142a58cc0

// @f4 0x142a58cd0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureDoneExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a58ce0 {
void BSFixedString_ctor_2(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_4();
extern uint64_t BGSTypedItem_TypeName_4;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_4() {
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_4);
    atexit_f(destroy_TypeName_4);
}
}   // namespace f4m_142a58ce0

// @f4 0x142a58cf0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName''   bgstypeditem.h:57
namespace f4m_142a58d00 {
void BSFixedString_ctor_2(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_5();
extern uint64_t BGSTypedItem_TypeName_5;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_5() {
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_5);
    atexit_f(destroy_TypeName_5);
}
}   // namespace f4m_142a58d00

// @f4 0x142a58d10
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a58d20 {
void BSFixedString_ctor_2(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_6();
extern uint64_t BGSTypedItem_TypeName_6;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_6() {
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_6);
    atexit_f(destroy_TypeName_6);
}
}   // namespace f4m_142a58d20

// @f4 0x142a58d30
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a58d40 {
void BSFixedString_ctor_2(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_7();
extern uint64_t BGSTypedItem_TypeName_7;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_7() {
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_7);
    atexit_f(destroy_TypeName_7);
}
}   // namespace f4m_142a58d40

// @f4 0x142a58d50
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a58d60 {
void BSFixedString_ctor_2(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_8();
extern uint64_t BGSTypedItem_TypeName_8;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_8() {
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_8);
    atexit_f(destroy_TypeName_8);
}
}   // namespace f4m_142a58d60

// @f4 0x142a58d70
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a58d80 {
void BSFixedString_ctor_2(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_9();
extern uint64_t BGSTypedItem_TypeName_9;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_9() {
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_9);
    atexit_f(destroy_TypeName_9);
}
}   // namespace f4m_142a58d80

// @f4 0x142a58d90
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a58da0 {
void BSFixedString_ctor_2(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_10();
extern uint64_t BGSTypedItem_TypeName_10;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_10() {
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_10);
    atexit_f(destroy_TypeName_10);
}
}   // namespace f4m_142a58da0

// @f4 0x142a58db0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a58dc0 {
// One of a table of startup thunks: each builds its global helper object and
// then hands the associated table entry to the shared check routine.

extern uint32_t BGSTypedItem_TypeName_11;
extern uint32_t destroy_TypeName_11;

void BSFixedString_ctor_2(void* helper);
int atexit_f(void* entry);

int init_TypeName_11() {
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_11);
    return atexit_f(&destroy_TypeName_11);
}
}   // namespace f4m_142a58dc0

// @f4 0x142a58dd0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a58de0 {
void BSFixedString_ctor_2(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_12();
extern uint64_t BGSTypedItem_TypeName_12;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_12() {
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_12);
    atexit_f(destroy_TypeName_12);
}
}   // namespace f4m_142a58de0

// @f4 0x142a58df0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a58e00 {
void BSFixedString_ctor_2(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_13();
extern uint64_t BGSTypedItem_TypeName_13;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_13() {
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_13);
    atexit_f(destroy_TypeName_13);
}
}   // namespace f4m_142a58e00

// @f4 0x142a58e10
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a58e20 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a58e20

// @f4 0x142a58e30
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a58e40 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a58e40

// @f4 0x142a58e50
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a58e60 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a58e60

// @f4 0x142a58e60
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a58e70 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a58e70

// @f4 0x142a58e80
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a58e90 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a58e90

// @f4 0x142a58ea0
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142a58eb0 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142a58eb0

// @f4 0x142a58ec0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a58ed0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a58ed0

// @f4 0x142a58ee0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a58ef0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a58ef0

// @f4 0x142a58f00
// `dynamic initializer for 'kProcedureDialogueActivateParamTypes''   bgsproceduredialogueactivate.cpp:74
namespace f4m_142a58f10 {
// init_kProcedureDialogueActivateParamTypes: static initialiser for a package procedure's parameter table: three entries
// ("Location", "LookAtTarget" and an unnamed bool), each pointing at its shared type-check object,
// which is built on first use and destroyed at exit.

class IAITarget;
class BGSPackageDataRef;
class IPackageDataAIWorldLocationHandle;
class BGSPackageDataLocation;
class BGSPackageDataBool;

template <class Interface, class Data>
class BGSPackageDataTypeCheck
{
public:
    virtual bool Check(void* a_data);
};

struct ParamEntry
{
    void* typeCheck;
    bool required;
    const char* name;
};

extern uint32_t DAT_1458cd1b0;
extern uint32_t DAT_145a05138;
extern uint32_t DAT_1458cd1c0;
extern BGSPackageDataTypeCheck<IAITarget, BGSPackageDataRef> DAT_1458cd1a8;
extern BGSPackageDataTypeCheck<IPackageDataAIWorldLocationHandle, BGSPackageDataLocation> DAT_145a05130;
extern BGSPackageDataTypeCheck<BGSPackageDataBool, BGSPackageDataBool> DAT_1458cd1b8;
extern ParamEntry DAT_14373c4b8;
extern ParamEntry DAT_14373c4d0;
extern ParamEntry DAT_14373c4e8;

void QInstanceS_2_destroy_Instance_2();
void QInstanceS_2_destroy_Instance();
void QInstanceS_2_destroy_Instance_3();
int atexit_f(void (*a_function)());

void init_kProcedureDialogueActivateParamTypes()
{
    if (!(DAT_1458cd1b0 & 1)) {
        DAT_1458cd1b0 |= 1;
        new (&DAT_1458cd1a8) BGSPackageDataTypeCheck<IAITarget, BGSPackageDataRef>;
        atexit_f(QInstanceS_2_destroy_Instance_2);
    }
    DAT_14373c4b8.required = true;
    DAT_14373c4b8.typeCheck = &DAT_1458cd1a8;
    DAT_14373c4b8.name = "Location";
    if (!(DAT_145a05138 & 1)) {
        DAT_145a05138 |= 1;
        new (&DAT_145a05130) BGSPackageDataTypeCheck<IPackageDataAIWorldLocationHandle, BGSPackageDataLocation>;
        atexit_f(QInstanceS_2_destroy_Instance);
    }
    DAT_14373c4d0.required = true;
    DAT_14373c4d0.typeCheck = &DAT_145a05130;
    DAT_14373c4d0.name = "LookAtTarget";
    if (!(DAT_1458cd1c0 & 1)) {
        DAT_1458cd1c0 |= 1;
        new (&DAT_1458cd1b8) BGSPackageDataTypeCheck<BGSPackageDataBool, BGSPackageDataBool>;
        atexit_f(QInstanceS_2_destroy_Instance_3);
    }
    DAT_14373c4e8.required = true;
    DAT_14373c4e8.typeCheck = &DAT_1458cd1b8;
}
}   // namespace f4m_142a58f10

// @f4 0x142a58ff0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a59000 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a05104;
extern float DAT_145a05108;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a05104 = fBS2HkScaleSC_f;
	DAT_145a05108 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a59000

// @f4 0x142a59020
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a59030 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a050f4;
extern float DAT_145a050f8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a050f4 = fHk2BSScaleSC;
	DAT_145a050f8 = fHk2BSScaleSC;
}
}   // namespace f4m_142a59030

// @f4 0x142bb96b0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bb96c0 {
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
void DestroyNiPtrArray_142bb96c0() {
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
}   // namespace f4m_142bb96c0

// @f4 0x142bb9710
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bb9720 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bb9720

// @f4 0x142bb9720
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bb9730 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bb9730

// @f4 0x142bb9730
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bb9740 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142bb9740

// @f4 0x142bb9740
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bb9750 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142bb9750

// @f4 0x142bb9750
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDialogueActivateParamTypes>::ProcedureTypeName''
namespace f4m_142bb9760 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_4() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName); }
}   // namespace f4m_142bb9760

// @f4 0x142bb9760
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDialogueParamTypes>::ProcedureTypeName''
namespace f4m_142bb9770 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_2;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_5() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_2); }
}   // namespace f4m_142bb9770

// @f4 0x142bb9770
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDoneParamTypes>::ProcedureTypeName''
namespace f4m_142bb9780 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_3;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_6() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_3); }
}   // namespace f4m_142bb9780

// @f4 0x142bb9780
// `dynamic atexit destructor for 'BGSTypedItem<BGSAIWorldLocationRefRadius,BGSAIWorldLocation>::TypeName''
namespace f4m_142bb9790 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_2;
void BSFixedString_dtor(void *object);

void destroy_TypeName_14() { BSFixedString_dtor(&BGSTypedItem_TypeName_2); }
}   // namespace f4m_142bb9790

// @f4 0x142bb9790
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureDialogueActivateExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bb97a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName;
void BSFixedString_dtor(void *object);

void destroy_TypeName_15() { BSFixedString_dtor(&BGSTypedItem_TypeName); }
}   // namespace f4m_142bb97a0

// @f4 0x142bb97a0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureDialogueExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bb97b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_3;
void BSFixedString_dtor(void *object);

void destroy_TypeName_16() { BSFixedString_dtor(&BGSTypedItem_TypeName_3); }
}   // namespace f4m_142bb97b0

// @f4 0x142bb97b0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureDoneExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bb97c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_4;
void BSFixedString_dtor(void *object);

void destroy_TypeName_17() { BSFixedString_dtor(&BGSTypedItem_TypeName_4); }
}   // namespace f4m_142bb97c0

// @f4 0x142bb97c0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName''
namespace f4m_142bb97d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_5;
void BSFixedString_dtor(void *object);

void destroy_TypeName_18() { BSFixedString_dtor(&BGSTypedItem_TypeName_5); }
}   // namespace f4m_142bb97d0

// @f4 0x142bb97d0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bb97e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_6;
void BSFixedString_dtor(void *object);

void destroy_TypeName_19() { BSFixedString_dtor(&BGSTypedItem_TypeName_6); }
}   // namespace f4m_142bb97e0

// @f4 0x142bb97e0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bb97f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_7;
void BSFixedString_dtor(void *object);

void destroy_TypeName_20() { BSFixedString_dtor(&BGSTypedItem_TypeName_7); }
}   // namespace f4m_142bb97f0

// @f4 0x142bb97f0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bb9800 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_8;
void BSFixedString_dtor(void *object);

void destroy_TypeName_21() { BSFixedString_dtor(&BGSTypedItem_TypeName_8); }
}   // namespace f4m_142bb9800

// @f4 0x142bb9800
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bb9810 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_9;
void BSFixedString_dtor(void *object);

void destroy_TypeName_22() { BSFixedString_dtor(&BGSTypedItem_TypeName_9); }
}   // namespace f4m_142bb9810

// @f4 0x142bb9810
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bb9820 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_10;
void BSFixedString_dtor(void *object);

void destroy_TypeName_23() { BSFixedString_dtor(&BGSTypedItem_TypeName_10); }
}   // namespace f4m_142bb9820

// @f4 0x142bb9820
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bb9830 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_11;
void BSFixedString_dtor(void *object);

void destroy_TypeName_24() { BSFixedString_dtor(&BGSTypedItem_TypeName_11); }
}   // namespace f4m_142bb9830

// @f4 0x142bb9830
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bb9840 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_12;
void BSFixedString_dtor(void *object);

void destroy_TypeName_25() { BSFixedString_dtor(&BGSTypedItem_TypeName_12); }
}   // namespace f4m_142bb9840

// @f4 0x142bb9840
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bb9850 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_13;
void BSFixedString_dtor(void *object);

void destroy_TypeName_26() { BSFixedString_dtor(&BGSTypedItem_TypeName_13); }
}   // namespace f4m_142bb9850

// @f4 0x142bb9850
// `BGSPackageDataTypeCheck<IPackageDataAIWorldLocationHandle,BGSPackageDataLocation>::QInstanceS'::`2'::`dynamic atexit destructor for 'Instance''
namespace f4m_142bb9860 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c49858;
extern void* DAT_145a05130;

void QInstanceS_2_destroy_Instance_4()
{
    DAT_145a05130 = &DAT_142c49858;
}
}   // namespace f4m_142bb9860

// @f4 0x142bb9860
// `BGSProcedureDialogueActivate::InitSDM'::`2'::`dynamic atexit destructor for 'autoRegBGSProcedureDialogueActivate''
namespace f4m_142bb9870 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c49d38;
extern void* autoRegBGSProcedureDialogueActivate_f;

void InitSDM_2_destroy_autoRegBGSProcedureDialogueActivate_2()
{
    autoRegBGSProcedureDialogueActivate_f = &DAT_142c49d38;
}
}   // namespace f4m_142bb9870

// @f4 0x142bb9870
// `IAIWorldLocationHandle::QTypeS'::`2'::`dynamic atexit destructor for 'str''
namespace f4m_142bb9880 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a05110;
void BSFixedString_dtor(void *object);

void QTypeS_2_destroy_str() { BSFixedString_dtor(&DAT_145a05110); }
}   // namespace f4m_142bb9880
