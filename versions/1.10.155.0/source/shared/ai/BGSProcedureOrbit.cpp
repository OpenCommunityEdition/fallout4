#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <new>
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x1406ea0f0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_1406ea100 {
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
}   // namespace f4m_1406ea100

// @f4 0x1406ea110
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_1406ea120 {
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
}   // namespace f4m_1406ea120

// @f4 0x1406ea150
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_1406ea160 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1406ea160

// @f4 0x1406ea160
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406ea170 {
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
}   // namespace f4m_1406ea170

// @f4 0x1406ea1b0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406ea1c0 {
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
}   // namespace f4m_1406ea1c0

// @f4 0x1406ea200
// BGSProcedureOrbit::GetNumParamsExpected   bgsprocedureorbit.cpp:69
namespace f4m_1406ea210 {
// src: RTTI .?AVBGSProcedureOrbit@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureOrbit {
public:
    virtual uint32_t BGSProcedureOrbit_GetNumParamsExpected();  // vtable slot 17
    virtual bool BGSProcedureOrbit_GetContinueWhenDone();  // vtable slot 23
};

// Returns the constant 5 for this class.
uint32_t BGSProcedureOrbit::BGSProcedureOrbit_GetNumParamsExpected()
{
    return 5;
}
}   // namespace f4m_1406ea210

// @f4 0x1406ea210
// BGSProcedureOrbit::InitExecState   bgsprocedureorbit.cpp:88
namespace f4m_1406ea220 {
class Mover {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual bool IsActive();
};

struct Inner {
    uint64_t unk00;
    Mover* mover;
};

struct ActionData {
    __forceinline bool IsQueued() const {
        return ((flags >> 13) & 1) != 0;
    }
    __forceinline uint8_t GetSlot() const {
        return slot;
    }
    uint8_t unk00[0x24];
    uint32_t flags;
    uint8_t unk28[3];
    uint8_t slot;
};

struct Actor {
    uint8_t unk000[0x128];
    struct Equipment {
        uint16_t ActorState_GetMoveModeForMaxSpeed(uint8_t slot);
        void ActorState_DoSetMoveMode(uint16_t index);
    } equipment;
};

int32_t Actor_GetProcessLevel(Actor* actor);

struct ActionInfo {
    Actor* actor;
    uint8_t unk08[0x10];
    ActionData* data;
};

struct ActionContext {
    ActionInfo* info;
    Inner* inner;
};

void BGSProcessContext_SetNodeFailed(ActionContext* context);

struct Handler {
    void BGSProcedureBase_AllocateLocation(ActionContext* context, void* unused, Mover** mover);
    void BGSProcedureOrbit_InitExecState(ActionContext* context);
};

// Starts the mover if needed and queues the equipment change.
void Handler::BGSProcedureOrbit_InitExecState(ActionContext* context) {
    Inner* inner = context->inner;
    if (inner->mover && inner->mover->IsActive()) {
        return;
    }
    BGSProcedureBase_AllocateLocation(context, 0, &inner->mover);
    if (inner->mover && inner->mover->IsActive()) {
        Actor* actor = context->info->actor;
        int32_t state = Actor_GetProcessLevel(actor);
        if (state != 2 && state != 3) {
            return;
        }
        ActionData* data = context->info->data;
        if (!data->IsQueued()) {
            return;
        }
        uint16_t index = actor->equipment.ActorState_GetMoveModeForMaxSpeed(data->GetSlot());
        if (index != 0x40) {
            actor->equipment.ActorState_DoSetMoveMode(index);
        }
    } else {
        BGSProcessContext_SetNodeFailed(context);
    }
}
}   // namespace f4m_1406ea220

// @f4 0x1406ea2f0
// BGSProcedureOrbit::InitActorLocation   bgsprocedureorbit.cpp:142
namespace f4m_1406ea300 {
class TESObjectCELL;
class TESWorldSpace;
class BGSPackageDataList;

enum FLY_STATE {
    FLY_STATE_NONE,
    FLY_STATE_TAKEOFF,
    FLY_STATE_CRUISING
};

class Actor;
struct ActorVtbl {
    void *pad0[0x460 / 8];
    void *(*GetFlightController)(Actor *);
    void *pad1[(0x638 - 0x468) / 8];
    float (*GetHeading)(const Actor *);
};

class TESObjectREFR {
public:
    void SetLocationOnReference(const NiPoint3 &arPoint);
    static void MoveRefToNewSpace(TESObjectREFR *apRef, TESObjectCELL *apInterior, TESWorldSpace *apWorld);
};
class Actor : public TESObjectREFR {
public:
    ActorVtbl *vtbl;
    void StartFlight(FLY_STATE aeState);
};

class TaskQueueInterface {
public:
    void QueueActorSetPosition(Actor *apActor, TESObjectCELL *apCell, const NiPoint3 &aLocation, float afHeading, bool abUpdatePitchRoll, bool aUpdate3dPosition);
};
extern TaskQueueInterface *TaskQueueInterface_pInstance;

class IAIWorldLocation {
public:
    virtual ~IAIWorldLocation();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual const NiPoint3 &GetLocation() const;
    virtual TESObjectCELL *GetCell() const;
    virtual TESWorldSpace *GetWorldSpace() const;
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual bool IsValid() const;
};

class BSIntrusiveRefCounted {
public:
    virtual ~BSIntrusiveRefCounted();
    long uiRefCount;
};

template <class T> class BSTSmartPointer {
public:
    T *pObject;
    void reset() {
        T *pOld = pObject;
        if (pOld) {
            pObject = 0;
            if (_InterlockedDecrement(&pOld->uiRefCount) == 0)
                delete pOld;
        }
    }
};

class IPackageData {
public:
    virtual ~IPackageData();
    unsigned char flags;
};
class BGSPackageDataFloat : public IPackageData {
public:
    float fData;
};

struct BGSProcedureOrbitExecState {
    void *vtable;
    const IAIWorldLocation *pLocation;
    BSTSmartPointer<BSIntrusiveRefCounted> spPath;
    bool bLanded;
};

struct PackageContext {
    Actor *actor;
    void *package;
    BGSPackageDataList *data;
};
class BGSProcessContext {
public:
    PackageContext *package;
    BGSProcedureOrbitExecState *state;
    BGSPackageDataList &Data() const { return *package->data; }
};

class BGSVisitProceduresInitActorLocation {
public:
    char pad[0x1f];
    bool bStop;
    bool bResult;
};

class BGSProcedureBase {
public:
    struct ParameterArray {
        void *entries;
        unsigned capacity;
        unsigned size;
        bool bPointerMode;
        IPackageData *BGSProcedureBase_ParameterArray_GetParam(unsigned aiIndex, BGSPackageDataList &aPackageDataList) const;
    };
    virtual ~BGSProcedureBase();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void InitExecState(BGSProcessContext &arContext) const;
    ParameterArray Parameters;
    float GetFloat(const BGSProcessContext &arContext, unsigned aiIndex, float afDefault) const {
        BGSPackageDataFloat *pParam = static_cast<BGSPackageDataFloat *>(Parameters.BGSProcedureBase_ParameterArray_GetParam(aiIndex, arContext.Data()));
        return pParam ? pParam->fData : afDefault;
    }
};

class BGSProcedureOrbit : public BGSProcedureBase {
public:
    char pad[0x38 - 0x20];
    virtual void InitActorLocation(BGSProcessContext &arContext, BGSVisitProceduresInitActorLocation &arVisitor) const;
};

// src: PC_PDB_2019 0x1406ea300
void BGSProcedureOrbit::InitActorLocation(BGSProcessContext &arContext, BGSVisitProceduresInitActorLocation &arVisitor) const {
    if (arVisitor.bStop) {
        arVisitor.bResult = false;
        return;
    }
    BGSProcedureOrbitExecState *pState = arContext.state;
    if (!pState->pLocation || !pState->pLocation->IsValid())
        InitExecState(arContext);
    if (pState->pLocation && pState->pLocation->IsValid()) {
        Actor *pActor = arContext.package->actor;
        const IAIWorldLocation *pLocation = pState->pLocation;
        NiPoint3 elevatedPos = pLocation->GetLocation();
        elevatedPos.z += GetFloat(arContext, 3, 1000.0f);
        pActor->SetLocationOnReference(elevatedPos);
        TESObjectCELL *pCell = pLocation->GetCell();
        TESWorldSpace *pWorld = pLocation->GetWorldSpace();
        TaskQueueInterface *pQueue = TaskQueueInterface_pInstance;
        pQueue->QueueActorSetPosition(pActor, pCell, elevatedPos, pActor->vtbl->GetHeading(pActor), false, false);
        if (pActor->vtbl->GetFlightController(pActor))
            pActor->StartFlight(FLY_STATE_CRUISING);
        else
            pState->bLanded = true;
        TESObjectREFR::MoveRefToNewSpace(pActor, pCell, pWorld);
        pState->spPath.reset();
    }
}
}   // namespace f4m_1406ea300

// @f4 0x1406ea4b0
// BGSProcedureOrbit::InitActorAnimPose   bgsprocedureorbit.cpp:218
namespace f4m_1406ea4c0 {
extern "C" {
    bool Actor_DoesFly(void* param1);
}

void BGSProcedureOrbit_InitActorAnimPose(void* param1, void** param2) {
    void* arg_rax_ptr = *param2;
    void* arg_rbx_ptr = param2;

    void* arg_rcx_ptr = *(void**)arg_rax_ptr;
    if (Actor_DoesFly(arg_rcx_ptr)) {
        void* arg_rax_offset8 = *(void**)((uint8_t*)arg_rbx_ptr + 8);
        ((uint8_t*)arg_rax_offset8)[0x18] = 1;
    }
}
}   // namespace f4m_1406ea4c0

// @f4 0x1406ea4e0
// BGSProcedureOrbit::GetContinueWhenDone   bgsprocedureorbit.cpp:244
namespace f4m_1406ea4f0 {
class BGSProcedureOrbit;

bool BGSProcedureOrbit_GetContinueWhenDone(const BGSProcedureOrbit*)
{
    return true;
}
}   // namespace f4m_1406ea4f0

// @f4 0x1406ea4f0
// BGSProcedureOrbit::Process   bgsprocedureorbit.cpp:254
namespace f4m_1406ea500 {
struct ActorProcess;
struct OrbitContext;
struct OrbitController;
class BGSProcedureOrbit;

struct OrbitControllerDispatch
{
    void (*baseMethods[19])();
    bool (*isActive)(OrbitController*);
};

struct OrbitController
{
    OrbitControllerDispatch* methods;

    bool IsActive() { return methods->isActive(this); }
};

struct OrbitActor
{
    uint8_t actorState[0x300];
    ActorProcess* process;
};

struct OrbitSubject
{
    OrbitActor* actor;
};

struct OrbitState
{
    void* movementData;
    OrbitController* controller;
};

struct OrbitContext
{
    OrbitSubject* subject;
    OrbitState* state;
};

struct OrbitProcedureDispatch
{
    void (*baseMethods[9])();
    void (*initialize)(BGSProcedureOrbit*, OrbitContext&);
};

int32_t Actor_GetProcessLevel(OrbitActor* actor);
void BGSProcedureOrbit_ProcessHigh(BGSProcedureOrbit* procedure, OrbitContext& context);
void BGSProcedureOrbit_ProcessLow(BGSProcedureOrbit* procedure, OrbitContext& context);

class BGSProcedureOrbit
{
    OrbitProcedureDispatch* methods;

public:
    void BGSProcedureOrbit_Process(OrbitContext& context);
};

void BGSProcedureOrbit::BGSProcedureOrbit_Process(OrbitContext& context)
{
    OrbitActor* actor = context.subject->actor;
    ActorProcess* process = actor->process;
    OrbitController* controller = context.state->controller;

    if (!controller || !controller->IsActive())
        methods->initialize(this, context);

    if (process)
    {
        switch (Actor_GetProcessLevel(actor))
        {
        case 0:
        case 1:
            BGSProcedureOrbit_ProcessHigh(this, context);
            break;
        case 2:
        case 3:
            BGSProcedureOrbit_ProcessLow(this, context);
            break;
        }
    }
}
}   // namespace f4m_1406ea500

// @f4 0x1406ea590
// BGSProcedureOrbit::InitSDM   bgsprocedureorbit.cpp:74
namespace f4m_1406ea5a0 {
class BGSProcedureOrbit; // src: RTTI
class IProcedure;        // src: RTTI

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
typedef BSTDerivedCreator<BGSProcedureOrbit, IProcedure>        ProcedureOrbitCreator;

extern "C" ProcedureFactoryManager* BSTSingletonImplicit_QInstance();

extern "C" BSFixedString BGSProcedureTyped_ProcedureTypeName;
extern "C" uint64_t      autoRegBGSProcedureOrbit_f;
extern "C" uint32_t      DAT_145a056a8;
extern "C" void          InitSDM_2_destroy_autoRegBGSProcedureOrbit();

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

void RegisterProcedureOrbitFactory() // src: RTTI
{
    BGSProcedureTyped_ProcedureTypeName.Assign( "Orbit" );

    if ( ( DAT_145a056a8 & 1 ) == 0 )
    {
        DAT_145a056a8 |= 1;
        void* self = new ( &autoRegBGSProcedureOrbit_f )
            AutoRegisterFactory<ProcedureOrbitCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &BSTSingletonImplicit_QInstance()->table;
        uint32_t               crc;
        BSCRC32_GenerateCRC( &crc, BGSProcedureTyped_ProcedureTypeName.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !BSTScatterTableKernel_SetAt( table, table->entries, hash, &BGSProcedureTyped_ProcedureTypeName, &self, &existing ) )
        {
            BSTScatterTableBase_Rehash( table );
        }
        new ( &autoRegBGSProcedureOrbit_f ) AutoRegisterCreator<BGSProcedureOrbit, ProcedureFactoryManager>();
        atexit_f( &InitSDM_2_destroy_autoRegBGSProcedureOrbit );
    }
}
}   // namespace f4m_1406ea5a0

// @f4 0x1406eab70
// BGSProcedureOrbit::ProcessLow   bgsprocedureorbit.cpp:438
namespace f4m_1406eab80 {
class BSPathingRequest {
public:
  virtual ~BSPathingRequest();
  long refCount;
};
struct Handle {
  unsigned value;
  Handle(const Handle &h) : value(h.value) {}
};
class PathingRequestFly : public BSPathingRequest {
public:
  char requestData[0x140 - 0x10];
  Handle actor;
  char flightData[0x1c];
  PathingRequestFly() throw();
};
extern void *op_new(size_t) throw();
template <class T> struct RequestPtr {
  T *ptr;
  RequestPtr() : ptr(0) {}
  RequestPtr(T *p) : ptr(p) {
    if (ptr)
      _InterlockedIncrement(&ptr->refCount);
  }
  RequestPtr(const RequestPtr &o) : ptr(o.ptr) {
    if (o.ptr)
      _InterlockedIncrement(&o.ptr->refCount);
  }
  template <class U> RequestPtr(const RequestPtr<U> &o) : ptr(o.ptr) {
    if (ptr)
      _InterlockedIncrement(&ptr->refCount);
  }
  operator bool() const { return ptr != 0; }
  ~RequestPtr() {
    T *old = ptr;
    if (old && !_InterlockedDecrement(&old->refCount))
      delete old;
  }
};
struct MovementPathing {
  virtual void reserved();
  virtual void GetCurrentRequest(RequestPtr<BSPathingRequest> &);
  virtual void reserved2();
  virtual unsigned GoalReached(const RequestPtr<BSPathingRequest> &);
  virtual unsigned GoalFailed(const RequestPtr<BSPathingRequest> &);
};
class MovementControllerNPC {
public:
  virtual ~MovementControllerNPC();
  virtual void reserved1();
  virtual void reserved2();
  virtual MovementPathing *QueryInterface(const void *);
  long refCount;
};
extern char IMovementQueryPathingState_TypeString;
class TESObjectCELL;
class TESWorldSpace;
class IAIWorldLocation {
public:
  virtual ~IAIWorldLocation();
  virtual void reserved1();
  virtual void reserved2();
  virtual void reserved3();
  virtual void reserved4();
  virtual void reserved5();
  virtual void reserved6();
  virtual const NiPoint3 &GetLocation() const;
  virtual TESObjectCELL *GetCell() const;
  virtual TESWorldSpace *GetWorldSpace() const;
};
enum FLY_STATE { FLY_STATE_CRUISING = 2 };
struct ActorMethods;
class Actor {
public:
  ActorMethods *methods;
  char referenceData[0x130 - 8];
  unsigned state;
  char actorData[0x300 - 0x134];
  void *process;
  Handle TESObjectREFR_GetHandle() throw();
  bool Actor_DoesFly() const throw();
  bool SetFlyState(FLY_STATE) throw();
  const RequestPtr<MovementControllerNPC> &Actor_QMovementControllerNPC() const throw();
  void Actor_BuildRequest(const RequestPtr<BSPathingRequest> &, const NiPoint3 &,
                     TESObjectCELL *, TESWorldSpace *, float, void *,
                     bool) throw();
  bool Actor_SetPathfindingGoal(const RequestPtr<BSPathingRequest> &) throw();
};
struct OrbitState {
  void *methods;
  IAIWorldLocation *location;
  RequestPtr<BSPathingRequest> request;
  bool startFlight;
};
struct BGSPackageDataList;
class BGSProcessContext {
public:
  struct Data {
    Actor *actor;
    void *package;
    BGSPackageDataList *parameters;
  } *data;
  OrbitState *state;
  BGSPackageDataList &Data() const { return *data->parameters; }
  void BGSProcessContext_SetNodeSucceeded() throw();
  void BGSProcessContext_SetNodeFailed() throw();
};
struct IPackageData {
  char header[16];
  float value;
  float GetValue() const { return value; }
};
struct ParameterArray {
  IPackageData *BGSProcedureBase_ParameterArray_GetParam(unsigned, BGSPackageDataList &) const throw();
};
class BGSProcedureOrbit {
public:
  virtual ~BGSProcedureOrbit();
  virtual void reserved1();
  virtual void reserved2();
  virtual void reserved3();
  virtual void reserved4();
  virtual void reserved5();
  virtual void reserved6();
  virtual void reserved7();
  virtual void reserved8();
  virtual void InitExecState(BGSProcessContext &) const;
  ParameterArray Parameters;
  void ProcessLow(BGSProcessContext &) const throw();
};
extern __declspec(thread) unsigned etMemContextS;
struct ScopedMemoryTag {
  unsigned saved;
  ScopedMemoryTag() : saved(etMemContextS) { etMemContextS = 0x4a; }
  ~ScopedMemoryTag() { etMemContextS = saved; }
};
namespace BSRandom {
float Float(float, float) throw();
}

extern void *BSTSmartPointer_op_assign(RequestPtr<BSPathingRequest> *, BSPathingRequest *) throw();

// src: PC_PDB_2019 0x1406eab80
void BGSProcedureOrbit::ProcessLow(BGSProcessContext &arContext) const
    throw() {
  Actor *actor = arContext.data->actor;
  OrbitState *state = arContext.state;
  if (!actor->process)
    return;
  InitExecState(arContext);
  if (!actor->Actor_DoesFly())
    return;
  if ((actor->state & 0x1c000) == 0x8000) {
    bool needsPath = true;
    if (state->request.ptr) {
      RequestPtr<MovementControllerNPC> controller(actor->Actor_QMovementControllerNPC());
      if (controller) {
        MovementPathing *pathing =
            controller.ptr->QueryInterface(&IMovementQueryPathingState_TypeString);
        if (pathing) {
          RequestPtr<BSPathingRequest> current;
          pathing->GetCurrentRequest(current);
          if (current.ptr && state->request.ptr == current.ptr) {
            if (pathing->GoalReached(current) == 1) {
              needsPath = false;
              arContext.BGSProcessContext_SetNodeSucceeded();
            } else
              needsPath = pathing->GoalFailed(current) == 1;
          }
        }
      }
    }
    if (!needsPath)
      return;
    ScopedMemoryTag tag;
    IPackageData *maxData = Parameters.BGSProcedureBase_ParameterArray_GetParam(2, arContext.Data());
    IPackageData *minData = Parameters.BGSProcedureBase_ParameterArray_GetParam(1, arContext.Data());
    float hi = maxData ? maxData->GetValue() : 3500.0f;
    float lo = minData ? minData->GetValue() : 3000.0f;
    if (lo > hi) {
      float t = hi;
      hi = lo;
      lo = t;
    }
    IAIWorldLocation *location = state->location;
    if (location) {
      const NiPoint3 &center = location->GetLocation();
      NiPoint3 centerPos = {center.x, center.y, center.z};
      float radius = BSRandom::Float(lo, hi);
      IPackageData *height = Parameters.BGSProcedureBase_ParameterArray_GetParam(3, arContext.Data());
      centerPos.z += height ? height->GetValue() : 1000.0f;
      RequestPtr<PathingRequestFly> sprequest(new (op_new(
          sizeof(PathingRequestFly))) PathingRequestFly());
      sprequest.ptr->actor = actor->TESObjectREFR_GetHandle();
      actor->Actor_BuildRequest(sprequest, centerPos, location->GetCell(),
                           location->GetWorldSpace(), radius, 0, false);
      if (actor->Actor_SetPathfindingGoal(sprequest))
        BSTSmartPointer_op_assign(&state->request, sprequest.ptr);
    } else
      arContext.BGSProcessContext_SetNodeFailed();
  } else
    actor->SetFlyState(FLY_STATE_CRUISING);
}
}   // namespace f4m_1406eab80

// @f4 0x1406eaf70
// BGSProcedureOrbitExecState::BGSProcedureOrbitExecState   bgsprocedureorbit.cpp:430
namespace f4m_1406eaf80 {
struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned short u18;
};
extern void* DAT_142cf74d8[];

Object* BGSProcedureOrbitExecState_ctor(Object* apThis)
{
	apThis->pVtable = DAT_142cf74d8;
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->u18 = 0;
	return apThis;
}
}   // namespace f4m_1406eaf80

// @f4 0x1406eafa0
// BGSProcedureOrbitExecState::~BGSProcedureOrbitExecState   bgsprocedureorbit.cpp:634
namespace f4m_1406eafb0 {
extern "C" void BGSProcedureOrbitExecState_RecycleChildren(void* self);
extern "C" void* DAT_142cf74d8;
extern "C" void* DAT_142c49808;

struct RefCounted_1406eafb0 {
    virtual void Release(uint32_t flags);
    volatile long refCount;
};

struct Obj_1406eafb0 {
    void* vtable;
    uint64_t unk08;
    RefCounted_1406eafb0* ref;
};

extern "C" void BGSProcedureOrbitExecState_dtor(Obj_1406eafb0* self)
{
    self->vtable = &DAT_142cf74d8;
    BGSProcedureOrbitExecState_RecycleChildren(self);
    RefCounted_1406eafb0* ref = self->ref;
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            ref->Release(1);
        }
    }
    self->vtable = &DAT_142c49808;
}
}   // namespace f4m_1406eafb0

// @f4 0x1406eaff0
// BGSProcedureOrbitExecState::RecycleChildren   bgsprocedureorbit.cpp:640
namespace f4m_1406eb000 {
extern "C" void* BSTSingletonImplicit_QInstance_2();
extern "C" void* BSTFactoryManager_GetFactory(void* a, void* b);

struct Obj_1406e5ff0 {
    uint64_t unk00;
    void* unk08;
};

extern "C" void BGSProcedureOrbitExecState_RecycleChildren(Obj_1406e5ff0* self)
{
    void* p = self->unk08;
    if (p != nullptr) {
        void** vtable = *reinterpret_cast<void***>(p);
        typedef void* (*FnB8)(void*);
        void* r = reinterpret_cast<FnB8>(vtable[0x17])(p);
        void* a = BSTSingletonImplicit_QInstance_2();
        void* b = BSTFactoryManager_GetFactory(a, r);
        if (b != nullptr) {
            void** vt = *reinterpret_cast<void***>(b);
            typedef void (*Fn10)(void*, void*);
            reinterpret_cast<Fn10>(vt[2])(b, p);
        }
        self->unk08 = nullptr;
    } else {
        self->unk08 = nullptr;
    }
}
}   // namespace f4m_1406eb000

// @f4 0x1406eb070
// BGSProcedureOrbitExecState::SaveGame   bgsprocedureorbit.cpp:547
namespace f4m_1406eb080 {
// addr: 0x1406eb080
// src: public symbol name, PC_PDB_2019 0x1406eb080 BGSProcedureOrbitExecState::SaveGame

class BSFixedString_1406eb080
{
public:
    const char* BSFixedString_QString() const;   // QString
};

class BGSSaveGameBuffer_1406eb080
{
public:
    void BGSSaveGameBuffer_SaveString(const char* apString, unsigned int auiLength);   // SaveString

    template <class T>
    void Put(T aValue, unsigned int auiSize)
    {
        unsigned int uiNewOffset = uiOffset + auiSize;
        if (uiNewOffset > uiSize)
            BGSSaveGameBuffer_ExpandBuffer(uiNewOffset);
        *(T*)(pBuffer + uiOffset) = aValue;
        uiOffset = uiNewOffset;
    }

    void SaveData(const void* apData, unsigned int auiSize, unsigned int auiType, unsigned int auiMeta)
    {
        if (auiSize == 1)
            Put(*(const unsigned char*)apData, auiSize);
        else
            FUN_140d09d10(apData, auiSize, auiType, auiMeta);
    }

    void FUN_140d09d10(const void* apData, unsigned int auiSize, unsigned int auiType, unsigned int auiMeta);   // SaveDataEndian

protected:
    void BGSSaveGameBuffer_ExpandBuffer(unsigned int auiNewSize);   // ExpandBuffer

    void* pVtbl;
    char* pBuffer;
    unsigned int uiSize;
    unsigned int uiOffset;
};

class IAIWorldLocation_1406eb080
{
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22();
    virtual const BSFixedString_1406eb080& GetSaveTypeName() const;
    virtual void SaveGame(BGSSaveGameBuffer_1406eb080* apSaveGameBuffer) const;
};

class BGSProcedureOrbitExecState_1406eb080
{
public:
    virtual void BGSProcedureOrbitExecState_SaveGame(BGSSaveGameBuffer_1406eb080* apSaveGameBuffer, void* __formal);

    const IAIWorldLocation_1406eb080* pTargetLocation;
    void* spPathingRequest;
    bool bInitInFlight;
    bool bHasPathingRequest;
};

// Writes the in-flight flag, the target location (if any) and the pathing request flag.
void BGSProcedureOrbitExecState_1406eb080::BGSProcedureOrbitExecState_SaveGame(BGSSaveGameBuffer_1406eb080* apSaveGameBuffer, void* __formal)
{
    apSaveGameBuffer->Put(bInitInFlight, sizeof(bool));
    bool bhasTargetLocation = pTargetLocation != 0;
    apSaveGameBuffer->SaveData(&bhasTargetLocation, sizeof(bool), 2, 0);
    if (bhasTargetLocation) {
        apSaveGameBuffer->BGSSaveGameBuffer_SaveString(pTargetLocation->GetSaveTypeName().BSFixedString_QString(), 0);
        pTargetLocation->SaveGame(apSaveGameBuffer);
    }
    bHasPathingRequest = spPathingRequest != 0;
    apSaveGameBuffer->Put(bHasPathingRequest, sizeof(bool));
}
}   // namespace f4m_1406eb080

// @f4 0x1406eb170
// BGSProcedureOrbitExecState::LoadGame   bgsprocedureorbit.cpp:565
namespace f4m_1406eb180 {
// src: symbol map (BSFixedString); constructor and destructor are out of line
class BSFixedString
{
public:
    void BSFixedString_ctor_2();       // constructor (empty string)
    void BSFixedString_dtor();       // destructor

    const char* m_data;
};

// src: symbol map (BSCRC32::GenerateCRC)
namespace BSCRC32
{
    void GenerateCRC(uint32_t& crc, uint64_t key, uint32_t seed);
}

// src: symbol map (BGSLoadGameBuffer)
class BGSLoadGameBuffer
{
public:
    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    void BGSLoadGameBuffer_LoadStringA(BSFixedString& string);                     // loads a pooled string
};

// src: PC_PDB_2019 (BGSLoadFormBuffer)
class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
};

class CustomActorPackageData;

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
    virtual void vf17();
    virtual void vf18();
    // src: reasoned name (slot 25, reads the location back)
    virtual void LoadGame(BGSLoadFormBuffer* buffer);
};

// src: symbol map (IBSTCreator<IAIWorldLocation>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const;          // slot 1
};

// src: symbol map (BSTFactoryManager<BSFixedString, IBSTCreator<T>, 16, BSTSingletonImplicit>)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    // src: reasoned name (an entry of the creator table)
    struct Entry
    {
        Key key;            // 00
        Creator* value;     // 08
        Entry* next;        // 10
    };

    // src: reasoned name (finds the entry of a key in the creator table)
    Entry* Find(const Key& key) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)key.m_data, 0);
        Entry* result = 0;
        if (m_entries) {
            Entry* entry = &m_entries[hash & (m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key.m_data == key.m_data) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != m_sentinel);
            }
        }
        return result;
    }

    // src: reasoned name (the creator registered for a type name)
    Creator* GetCreator(const Key& key) const
    {
        Entry* entry = Find(key);
        return entry ? entry->value : 0;
    }

    uint8_t pad00[0x0c];
    uint32_t m_capacity;        // 0c
    uint8_t pad10[0x18 - 0x10];
    Entry* m_sentinel;          // 18
    Entry m_storage[N];         // 20
    Entry* m_entries;           // 1a0
};

// src: symbol map (BSTSingletonImplicit<T>::QInstance)
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IAIWorldLocation>, 16, BSTSingletonImplicit> AIWorldLocationFactory;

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
    void reset()
    {
        T* pointer = m_pointer;
        if (pointer) {
            m_pointer = 0;
            if (_InterlockedDecrement(&pointer->m_refCount) == 0)
                delete pointer;
        }
    }

    T* m_pointer;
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
    virtual void vf06();
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData);   // slot 7
};

// src: PC_PDB_2019 (BGSProcedureOrbitExecState)
class BGSProcedureOrbitExecState : public IProcedureTreeExecState
{
public:
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData);

    const IAIWorldLocation* pTargetLocation;            // 08
    BSTSmartPointer<BSPathingRequest> spPathRequest;    // 10
    bool bInitInFlight;                                 // 18
    bool bHasPathingRequest;                            // 19
};

// src: PC_PDB_2019 0x1406eb180
void BGSProcedureOrbitExecState::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData*)
{
    apLoadGameBuffer->LoadDataEndian(&bInitInFlight, sizeof(bInitInFlight), sizeof(bInitInFlight));
    bool bhasTargetLocation;
    apLoadGameBuffer->LoadDataEndian(&bhasTargetLocation, sizeof(bhasTargetLocation), sizeof(bhasTargetLocation));
    if (bhasTargetLocation) {
        BSFixedString string;
        string.BSFixedString_ctor_2();
        apLoadGameBuffer->BGSLoadGameBuffer_LoadStringA(string);
        IAIWorldLocation* location = 0;
        IBSTCreator<IAIWorldLocation>* creator = BSTSingletonImplicit<AIWorldLocationFactory>::QInstance().GetCreator(string);
        if (creator)
            location = creator->Create();
        location->LoadGame(apLoadGameBuffer);
        pTargetLocation = location;
        string.BSFixedString_dtor();
    }
    apLoadGameBuffer->LoadDataEndian(&bHasPathingRequest, sizeof(bHasPathingRequest), sizeof(bHasPathingRequest));
    spPathRequest.reset();
}
}   // namespace f4m_1406eb180

// @f4 0x1406eb3a0
// BGSProcedureOrbitExecState::CleanUp   bgsprocedureorbit.cpp:611
namespace f4m_1406eb3b0 {
// src: reasoned (a reference-counted object, deleting destructor in slot 0)
struct Object_1406eb3b0
{
    virtual void DeleteThis(uint32_t free); // slot 0

    volatile long refCount; // 0x08
};

// src: reasoned (the actor; slot 140 returns its current package data)
class Actor_1406eb3b0
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk100();
    virtual void Unk101();
    virtual void Unk102();
    virtual void Unk103();
    virtual void Unk104();
    virtual void Unk105();
    virtual void Unk106();
    virtual void Unk107();
    virtual void Unk108();
    virtual void Unk109();
    virtual void Unk110();
    virtual void Unk111();
    virtual void Unk112();
    virtual void Unk113();
    virtual void Unk114();
    virtual void Unk115();
    virtual void Unk116();
    virtual void Unk117();
    virtual void Unk118();
    virtual void Unk119();
    virtual void Unk120();
    virtual void Unk121();
    virtual void Unk122();
    virtual void Unk123();
    virtual void Unk124();
    virtual void Unk125();
    virtual void Unk126();
    virtual void Unk127();
    virtual void Unk128();
    virtual void Unk129();
    virtual void Unk130();
    virtual void Unk131();
    virtual void Unk132();
    virtual void Unk133();
    virtual void Unk134();
    virtual void Unk135();
    virtual void Unk136();
    virtual void Unk137();
    virtual void Unk138();
    virtual void Unk139();
    virtual void* GetPackageData(); // slot 140
};

bool Actor_DoesFly(Actor_1406eb3b0* actor);
void Actor_StartFlight(Actor_1406eb3b0* actor, int32_t mode);

// src: RTTI
class BGSProcedureOrbitExecState
{
public:
    void BGSProcedureOrbitExecState_CleanUp(Actor_1406eb3b0** actor);

    uint8_t           unk00[0x10];
    Object_1406eb3b0* target; // 0x10
    bool              active; // 0x18
};

// Virtual slot 1: ends the orbit for a ready actor: resets it (mode 2) and drops the target.
void BGSProcedureOrbitExecState::BGSProcedureOrbitExecState_CleanUp(Actor_1406eb3b0** actorRef)
{
    Actor_1406eb3b0* actor = *actorRef;
    if (Actor_DoesFly(actor) && active && actor->GetPackageData())
    {
        active = false;
        Actor_StartFlight(actor, 2);
        Object_1406eb3b0* old = target;
        if (old)
        {
            target = NULL;
            if (_InterlockedDecrement(&old->refCount) == 0)
                old->DeleteThis(1);
        }
    }
}
}   // namespace f4m_1406eb3b0

// @f4 0x1406eb430
// <lambda_0a09e2c2186793fbed4b0686a687d0ff>::operator()   aiprocess.h:1380
namespace f4m_1406eb440 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_0a09e2c2_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_1406eb440

// @f4 0x1406eb460
// <lambda_dc8feabd0b397eb82cbe58c678f02824>::operator()   aiprocess.h:1395
namespace f4m_1406eb470 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_dc8feabd_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_1406eb470

// @f4 0x1406eb490
// <lambda_640311938f7c3ab367fed60edc90ea30>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406eb4a0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_64031193_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406eb4a0

// @f4 0x1406eb510
// <lambda_8eaf68599b7f8cff576db514b300b61a>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406eb520 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_8eaf6859_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406eb520

// @f4 0x1406eb5c0
// <lambda_b3da45fedfafe3f2e0b2c8b416d34f81>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406eb5d0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_b3da45fe_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1406eb5d0

// @f4 0x1406eb5e0
// <lambda_b3da45fedfafe3f2e0b2c8b416d34f81>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1406eb5f0 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_b3da45fe(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1406eb5f0

// @f4 0x1406eb630
// <lambda_3f6bf5c755a65151e89b4a484157535d>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406eb640 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1406eb640 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1406eb640 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1406eb640* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry1406eb640* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_3f6bf5c7_op_call(void* context, Entry1406eb640** item)
{
    EntryManager1406eb640* manager = DAT_1438ccfd0;
    Entry1406eb640* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1406eb640

// @f4 0x1406eb680
// <lambda_3f6bf5c755a65151e89b4a484157535d>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1406eb690 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_3f6bf5c7(ManagedObject* const& object)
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
}   // namespace f4m_1406eb690

// @f4 0x1406eb700
// <lambda_4406c47f870d42e27de8cc6167ba22cb>::operator()   aiprocess.h:1441
namespace f4m_1406eb710 {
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
int lambda_4406c47f_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_1406eb710

// @f4 0x1406eb740
// <lambda_2273324e6ffa66cc51773b9c5e55b20c>::operator()   aiprocess.h:1453
namespace f4m_1406eb750 {
void BSTArray_Add_2(void* apArg1);

int lambda_2273324e_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_1406eb750

// @f4 0x1406eb780
// <lambda_627ec0b8810b93e127a7f85fda1d3d86>::operator()   aiprocess.h:1441
namespace f4m_1406eb790 {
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
int lambda_627ec0b8_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add_2(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_1406eb790

// @f4 0x1406eb7f0
// BSTSmartPointer<PathingRequest,BSTSmartPointerIntrusiveRefCount>::operator=<PathingRequestFlyOrbit>   bstsmartpointer.h:224
namespace f4m_1406eb800 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	long iRefCount;
};

RefCounted** BSTSmartPointer_op_assign_2(RefCounted** apThis, RefCounted* const* apOther)
{
	RefCounted* pNew = *apOther;
	RefCounted* pOld = *apThis;
	if (pNew)
		_InterlockedIncrement(&pNew->iRefCount);
	*apThis = pNew;
	if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
		pOld->Dtor(1);
	return apThis;
}
}   // namespace f4m_1406eb800

// @f4 0x1406eb830
// AutoRegisterCreator<BGSProcedureOrbit,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::AutoRegisterCreator<BGSProcedureOrbit,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >   bstcreatefactory.h:124
namespace f4m_1406eb840 {
class BGSProcedureOrbit;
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
class AutoRegisterFactory<BSTDerivedCreator<BGSProcedureOrbit, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public BSTDerivedCreator<BGSProcedureOrbit, IProcedure > {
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
class AutoRegisterCreator<BGSProcedureOrbit, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<BGSProcedureOrbit, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<BGSProcedureOrbit, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<BGSProcedureOrbit, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >(key)
{
}
}   // namespace f4m_1406eb840

// @f4 0x1406eb880
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureOrbit,IProcedure>,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::AutoRegisterFactory<BSTDerivedCreator<BGSProcedureOrbit,IProcedure>,BSTCrea   bstfactory.h:205
namespace f4m_1406eb890 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf7578;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf7578;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance(object);
    BSTScatterTableBase_SetAtImpl(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406eb890

// @f4 0x1406eb8d0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureOrbitParamTypes>::BGSProcedureTyped<BGSProcedureBase,&kProcedureOrbitParamTypes>
namespace f4m_1406eb8e0 {
// The constructor of BGSProcedureTyped<BGSProcedureBase, kProcedureOrbitParamTypes>: builds the procedure base
// (an empty parameter array, a cleared flag and two cleared fields), then sets its own vtable.
// src: RTTI (the two vtables it stores and the template arguments in their names)

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

struct BGSProcedureParamInfo;  // src: RTTI (the template argument's type)
extern const BGSProcedureParamInfo kProcedureOrbitParamTypes[];  // src: RTTI (the template argument)

// One BSTArray: its heap block, then its count.
struct ParamArray_1406eb8e0 {
    ParamArray_1406eb8e0()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~ParamArray_1406eb8e0();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The procedure's parameters and whether they are set.
struct ParamList_1406eb8e0 {
    ParamList_1406eb8e0() { flag = false; }

    ParamArray_1406eb8e0 array;  // 00
    bool                 flag;   // 18
};

// The base of every AI procedure.  src: RTTI
class BGSProcedureBase {
public:
    BGSProcedureBase() : unk28(0), unk30(0) {}
    virtual ~BGSProcedureBase();

    ParamList_1406eb8e0  params;  // 08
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

template BGSProcedureTyped<BGSProcedureBase, kProcedureOrbitParamTypes>::BGSProcedureTyped();
}   // namespace f4m_1406eb8e0

// @f4 0x1406eb960
// BGSProcedureOrbit::BGSProcedureOrbit   bgsprocedureorbit.h:50
namespace f4m_1406eb970 {
// src: RTTI (vtable names BGSProcedureBase and BGSProcedureOrbit)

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
class BGSProcedureOrbit : public BGSProcedureBase
{
public:
    BGSProcedureOrbit();
};

BGSProcedureOrbit::BGSProcedureOrbit()
{
}
}   // namespace f4m_1406eb970

// @f4 0x1406eba50
// AutoRegisterCreator<BGSProcedureOrbit,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::`scalar deleting destructor'
namespace f4m_1406eba60 {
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
void* AutoRegisterCreator_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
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
}   // namespace f4m_1406eba60

// @f4 0x1406ebaa0
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureOrbit,IProcedure>,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::`scalar deleting destructor'
namespace f4m_1406ebab0 {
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
}   // namespace f4m_1406ebab0

// @f4 0x1406ebaf0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureOrbitParamTypes>::`scalar deleting destructor'
namespace f4m_1406ebb00 {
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
}   // namespace f4m_1406ebb00

// @f4 0x1406ebb50
// BGSTypedItem<BGSProcedureOrbitExecState,IProcedureTreeExecState>::`scalar deleting destructor'
namespace f4m_1406ebb60 {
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
}   // namespace f4m_1406ebb60

// @f4 0x1406ebba0
// BSTDerivedCreator<BGSProcedureOrbit,IProcedure>::`scalar deleting destructor'
namespace f4m_1406ebbb0 {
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
//   BSTDerivedCreator<BGSProcedureOrbit, IProcedure>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedureOrbit_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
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
}   // namespace f4m_1406ebbb0

// @f4 0x1406ebbf0
// BGSProcedureOrbit::`scalar deleting destructor'
namespace f4m_1406ebc00 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void BGSProcedureBase_dtor(void* object);

// src: RTTI (BGSProcedureOrbit, vtable slot 0 is its scalar deleting destructor)
class BGSProcedureOrbit
{
public:
	virtual ~BGSProcedureOrbit() { BGSProcedureBase_dtor(this); }

	void* BGSProcedureOrbit_scalar_deleting_destructor(unsigned int flags);
};

void* BGSProcedureOrbit::BGSProcedureOrbit_scalar_deleting_destructor(unsigned int flags)
{
	this->BGSProcedureOrbit::~BGSProcedureOrbit();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1406ebc00

// @f4 0x1406ebc50
// BGSProcedureOrbitExecState::`scalar deleting destructor'
namespace f4m_1406ebc60 {
struct OrbitTarget;
struct SharedOrbitData;
typedef void (*DeleteOrbitData)(SharedOrbitData*, uint32_t);

struct SharedOrbitDispatch
{
    DeleteOrbitData destroy;
};

struct SharedOrbitData
{
    const SharedOrbitDispatch* dispatchTable;
    volatile long references;
};

struct OrbitExecutionState
{
    const void* dispatchTable;
    OrbitTarget* target;
    SharedOrbitData* sharedData;
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* const DAT_142cf74d8[];
extern const void* const DAT_142c49808[];
void BGSProcedureOrbitExecState_RecycleChildren(OrbitExecutionState* state);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

OrbitExecutionState* BGSProcedureOrbitExecState_scalar_deleting_destructor(OrbitExecutionState* state, uint32_t flags)
{
    state->dispatchTable = DAT_142cf74d8;
    BGSProcedureOrbitExecState_RecycleChildren(state);
    SharedOrbitData* shared = state->sharedData;
    if (shared && !_InterlockedDecrement(&shared->references))
        shared->dispatchTable->destroy(shared, 1);

    state->dispatchTable = DAT_142c49808;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, state, false);
    }
    return state;
}
}   // namespace f4m_1406ebc60

// @f4 0x1406ebd90
// BSTDerivedCreator<BGSProcedureOrbit,IProcedure>::Destroy   bstcreatefactory.h:111
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
namespace f4m_1406ebda0 {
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
}   // namespace f4m_1406ebda0
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x1406ebdb0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureOrbitParamTypes>::GetParamRequired   bgsprocedure.h:354
namespace f4m_1406ebdc0 {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo kProcedureOrbitParamTypes_f[];

uint8_t BGSProcedureTyped_GetParamRequired(const void*, uint32_t index)
{
    return kProcedureOrbitParamTypes_f[index].type;
}
}   // namespace f4m_1406ebdc0

// @f4 0x1406ebdd0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureOrbitParamTypes>::QExpectedParamName   bgsprocedure.h:342
namespace f4m_1406ebde0 {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo kProcedureOrbitParamTypes_f[];

const char* BGSProcedureTyped_QExpectedParamName(const void*, uint32_t index)
{
    return kProcedureOrbitParamTypes_f[index].name;
}
}   // namespace f4m_1406ebde0

// @f4 0x1406ebdf0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureOrbitParamTypes>::QExpectedParamType   bgsprocedure.h:336
namespace f4m_1406ebe00 {
extern "C" {
    extern void* DAT_14373fae8[];
}

extern "C" void* BGSProcedureTyped_QExpectedParamType(void* unused_rcx, uint32_t edx) {
    uint64_t index = (uint64_t)edx * 3;
    return DAT_14373fae8[index];
}
}   // namespace f4m_1406ebe00

// @f4 0x1406ebe10
// BGSProcedureTyped<BGSProcedureBase,&kProcedureOrbitParamTypes>::QExpectedParamTypeName   bgsprocedure.h:348
namespace f4m_1406ebe20 {
// BGSProcedureTyped_QExpectedParamTypeName: calls virtual function 1 of the object in entry a_index of the table DAT_14373fae8.
// src: reasoned (name unknown)
class Inner_1406ebe20 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08
};

struct Entry_1406ebe20 {
    Inner_1406ebe20* object;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

extern Entry_1406ebe20 DAT_14373fae8[];

struct Object_1406ebe20 {
    uint64_t unk00;  // 00

    void BGSProcedureTyped_QExpectedParamTypeName(uint32_t a_index);
};

void Object_1406ebe20::BGSProcedureTyped_QExpectedParamTypeName(uint32_t a_index)
{
    DAT_14373fae8[a_index].object->Unk01();
}
}   // namespace f4m_1406ebe20

// @f4 0x1406ebe30
// BGSProcedureTyped<BGSProcedureBase,&kProcedureOrbitParamTypes>::QType   bgsprocedure.h:313
namespace f4m_1406ebe40 {
class BSFixedString;
extern BSFixedString BGSProcedureTyped_ProcedureTypeName;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureOrbitParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureOrbitParamTypes> {
public:
    virtual const BSFixedString& BGSProcedureTyped_QType() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureOrbitParamTypes>::BGSProcedureTyped_QType() const
{
    return BGSProcedureTyped_ProcedureTypeName;
}
}   // namespace f4m_1406ebe40

// @f4 0x1406ebe40
// BGSTypedItem<BGSProcedureOrbitExecState,IProcedureTreeExecState>::QType   bgstypeditem.h:46
namespace f4m_1406ebe50 {
class BSFixedString;
extern BSFixedString BGSTypedItem_TypeName;

class BGSProcedureOrbitExecState;
class IProcedureTreeExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureOrbitExecState, IProcedureTreeExecState> {
public:
    virtual const BSFixedString& BGSTypedItem_QType() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureOrbitExecState, IProcedureTreeExecState>::BGSTypedItem_QType() const
{
    return BGSTypedItem_TypeName;
}
}   // namespace f4m_1406ebe50

// @f4 0x1406ebe50
// BGSProcedureTyped<BGSProcedureBase,&kProcedureOrbitParamTypes>::QTypeS   bgsprocedure.h:314
namespace f4m_1406ebe60 {
// Returns the address of the static data object bound at this address.
extern "C" const char BGSProcedureTyped_ProcedureTypeName;

const char* BGSProcedureTyped_QTypeS()
{
    return &BGSProcedureTyped_ProcedureTypeName;
}
}   // namespace f4m_1406ebe60

// @f4 0x1406ebe60
// BSTSmartPointerIntrusiveRefCount<PathingRequestFlyOrbit>::Release   bstsmartpointer.h:428
namespace f4m_1406ebe70 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void BSTSmartPointerIntrusiveRefCount_Release(RefCounted* apObject)
{
	if (apObject && _InterlockedDecrement(&apObject->iRefCount) == 0)
		apObject->Dtor(1);
}
}   // namespace f4m_1406ebe70

// @f4 0x142a5d8d0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a5d8e0 {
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
}   // namespace f4m_142a5d8e0

// @f4 0x142a5d900
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a5d910 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a5d910

// @f4 0x142a5d910
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a5d920 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a5d920

// @f4 0x142a5d920
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a5d930 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a5d930

// @f4 0x142a5d930
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a5d940 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a5d940

// @f4 0x142a5d940
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a5d950 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a5d950

// @f4 0x142a5d950
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDoneParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a5d960 {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_2[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_ProcedureTypeName();

void init_ProcedureTypeName()
{
    BSFixedString_ctor_2(BGSProcedureTyped_ProcedureTypeName_2);
    atexit_f(destroy_ProcedureTypeName);
}
}   // namespace f4m_142a5d960

// @f4 0x142a5d970
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureOrbitParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a5d980 {
extern unsigned char BGSProcedureTyped_ProcedureTypeName[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_ProcedureTypeName_2();

void init_ProcedureTypeName_2()
{
    BSFixedString_ctor_2(BGSProcedureTyped_ProcedureTypeName);
    atexit_f(destroy_ProcedureTypeName_2);
}
}   // namespace f4m_142a5d980

// @f4 0x142a5d990
// `dynamic initializer for 'BGSTypedItem<BGSAIWorldLocationRefRadius,BGSAIWorldLocation>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5d9a0 {
extern unsigned char BGSTypedItem_TypeName_2[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName();

void init_TypeName()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_2);
    atexit_f(destroy_TypeName);
}
}   // namespace f4m_142a5d9a0

// @f4 0x142a5d9b0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureDoneExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5d9c0 {
extern unsigned char BGSTypedItem_TypeName_3[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_2();

void init_TypeName_2()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_3);
    atexit_f(destroy_TypeName_2);
}
}   // namespace f4m_142a5d9c0

// @f4 0x142a5d9d0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureOrbitExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5d9e0 {
extern unsigned char BGSTypedItem_TypeName[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_3();

void init_TypeName_3()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName);
    atexit_f(destroy_TypeName_3);
}
}   // namespace f4m_142a5d9e0

// @f4 0x142a5d9f0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5da00 {
extern unsigned char BGSTypedItem_TypeName_4[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_4();

void init_TypeName_4()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_4);
    atexit_f(destroy_TypeName_4);
}
}   // namespace f4m_142a5da00

// @f4 0x142a5da10
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5da20 {
extern unsigned char BGSTypedItem_TypeName_5[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_5();

void init_TypeName_5()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_5);
    atexit_f(destroy_TypeName_5);
}
}   // namespace f4m_142a5da20

// @f4 0x142a5da30
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5da40 {
extern unsigned char BGSTypedItem_TypeName_6[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_6();

void init_TypeName_6()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_6);
    atexit_f(destroy_TypeName_6);
}
}   // namespace f4m_142a5da40

// @f4 0x142a5da50
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5da60 {
extern unsigned char BGSTypedItem_TypeName_7[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_7();

void init_TypeName_7()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_7);
    atexit_f(destroy_TypeName_7);
}
}   // namespace f4m_142a5da60

// @f4 0x142a5da70
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5da80 {
extern unsigned char BGSTypedItem_TypeName_8[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_8();

void init_TypeName_8()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_8);
    atexit_f(destroy_TypeName_8);
}
}   // namespace f4m_142a5da80

// @f4 0x142a5da90
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5daa0 {
extern unsigned char BGSTypedItem_TypeName_9[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_9();

void init_TypeName_9()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_9);
    atexit_f(destroy_TypeName_9);
}
}   // namespace f4m_142a5daa0

// @f4 0x142a5dab0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5dac0 {
extern unsigned char BGSTypedItem_TypeName_10[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_10();

void init_TypeName_10()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_10);
    atexit_f(destroy_TypeName_10);
}
}   // namespace f4m_142a5dac0

// @f4 0x142a5dad0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5dae0 {
extern unsigned char BGSTypedItem_TypeName_11[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_11();

void init_TypeName_11()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_11);
    atexit_f(destroy_TypeName_11);
}
}   // namespace f4m_142a5dae0

// @f4 0x142a5daf0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5db00 {
extern unsigned char BGSTypedItem_TypeName_12[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_12();

void init_TypeName_12()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_12);
    atexit_f(destroy_TypeName_12);
}
}   // namespace f4m_142a5db00

// @f4 0x142a5db10
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a5db20 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a5db20

// @f4 0x142a5db30
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a5db40 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a5db40

// @f4 0x142a5db50
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a5db60 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a5db60

// @f4 0x142a5db60
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a5db70 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a5db70

// @f4 0x142a5db80
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a5db90 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a5db90

// @f4 0x142a5dba0
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142a5dbb0 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142a5dbb0

// @f4 0x142a5dbc0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a5dbd0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a5dbd0

// @f4 0x142a5dbe0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a5dbf0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a5dbf0

// @f4 0x142a5dc00
// `dynamic initializer for 'kProcedureOrbitParamTypes''   bgsprocedureorbit.cpp:61
namespace f4m_142a5dc10 {
extern const char* DAT_14373faf8;
extern const char* DAT_14373fb10;
extern const char* DAT_14373fb28;
extern const char* DAT_14373fb40;
extern int DAT_1458cd1d0;
extern int DAT_145a05138;
extern unsigned char DAT_142c49cf0[];
extern unsigned char DAT_142cf2de8[];
extern unsigned char DAT_14373faf0;
extern unsigned char DAT_14373fb08;
extern unsigned char DAT_14373fb20;
extern unsigned char DAT_14373fb38;
extern unsigned char DAT_14373fb50;
extern void* DAT_14373fae8;
extern void* DAT_14373fb00;
extern void* DAT_14373fb18;
extern void* DAT_14373fb30;
extern void* DAT_14373fb48;
extern void* DAT_1458cd1c8;
extern void* DAT_145a05130;
void* atexit_f(void (*)());
void QInstanceS_2_destroy_Instance();
void QInstanceS_2_destroy_Instance_2();

void init_kProcedureOrbitParamTypes()
{
    if ((DAT_145a05138 & 1) == 0)
    {
        DAT_145a05138 = DAT_145a05138 | 1;
        DAT_145a05130 = DAT_142cf2de8;
        atexit_f(QInstanceS_2_destroy_Instance_2);
    }
    DAT_14373faf0 = 1;
    DAT_14373fae8 = &DAT_145a05130;
    DAT_14373faf8 = "InnerRadius";
    if ((DAT_1458cd1d0 & 1) == 0)
    {
        DAT_1458cd1c8 = DAT_142c49cf0;
        DAT_1458cd1d0 = DAT_1458cd1d0 | 1;
        atexit_f(QInstanceS_2_destroy_Instance);
    }
    DAT_14373fb08 = 1;
    DAT_14373fb00 = &DAT_1458cd1c8;
    DAT_14373fb10 = "OuterRadius";
    if ((DAT_1458cd1d0 & 1) == 0)
    {
        DAT_1458cd1c8 = DAT_142c49cf0;
        DAT_1458cd1d0 = DAT_1458cd1d0 | 1;
        atexit_f(QInstanceS_2_destroy_Instance);
    }
    DAT_14373fb18 = &DAT_1458cd1c8;
    DAT_14373fb20 = 1;
    DAT_14373fb28 = "Height";
    if ((DAT_1458cd1d0 & 1) == 0)
    {
        DAT_1458cd1c8 = DAT_142c49cf0;
        DAT_1458cd1d0 = DAT_1458cd1d0 | 1;
        atexit_f(QInstanceS_2_destroy_Instance);
    }
    DAT_14373fb30 = &DAT_1458cd1c8;
    DAT_14373fb38 = 1;
    DAT_14373fb40 = "RotateClockwise";
    if ((DAT_1458cd1d0 & 1) == 0)
    {
        DAT_1458cd1c8 = DAT_142c49cf0;
        DAT_1458cd1d0 = DAT_1458cd1d0 | 1;
        atexit_f(QInstanceS_2_destroy_Instance);
    }
    DAT_14373fb48 = &DAT_1458cd1c8;
    DAT_14373fb50 = 0;
}
}   // namespace f4m_142a5dc10

// @f4 0x142a5dd70
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a5dd80 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a05694;
extern float DAT_145a05698;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a05694 = fBS2HkScaleSC_f;
	DAT_145a05698 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a5dd80

// @f4 0x142a5dda0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a5ddb0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a05684;
extern float DAT_145a05688;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a05684 = fHk2BSScaleSC;
	DAT_145a05688 = fHk2BSScaleSC;
}
}   // namespace f4m_142a5ddb0

// @f4 0x142bbb000
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bbb010 {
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
void DestroyNiPtrArray_142bbb010() {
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
}   // namespace f4m_142bbb010

// @f4 0x142bbb060
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bbb070 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bbb070

// @f4 0x142bbb070
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bbb080 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bbb080

// @f4 0x142bbb080
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bbb090 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bbb090

// @f4 0x142bbb090
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bbb0a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bbb0a0

// @f4 0x142bbb0a0
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDoneParamTypes>::ProcedureTypeName''
namespace f4m_142bbb0b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_2;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_2); }
}   // namespace f4m_142bbb0b0

// @f4 0x142bbb0b0
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureOrbitParamTypes>::ProcedureTypeName''
namespace f4m_142bbb0c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_2() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName); }
}   // namespace f4m_142bbb0c0

// @f4 0x142bbb0c0
// `dynamic atexit destructor for 'BGSTypedItem<BGSAIWorldLocationRefRadius,BGSAIWorldLocation>::TypeName''
namespace f4m_142bbb0d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_2;
void BSFixedString_dtor(void *object);

void destroy_TypeName() { BSFixedString_dtor(&BGSTypedItem_TypeName_2); }
}   // namespace f4m_142bbb0d0

// @f4 0x142bbb0d0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureDoneExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bbb0e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_3;
void BSFixedString_dtor(void *object);

void destroy_TypeName_2() { BSFixedString_dtor(&BGSTypedItem_TypeName_3); }
}   // namespace f4m_142bbb0e0

// @f4 0x142bbb0e0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureOrbitExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bbb0f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName;
void BSFixedString_dtor(void *object);

void destroy_TypeName_3() { BSFixedString_dtor(&BGSTypedItem_TypeName); }
}   // namespace f4m_142bbb0f0

// @f4 0x142bbb0f0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName''
namespace f4m_142bbb100 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_4;
void BSFixedString_dtor(void *object);

void destroy_TypeName_4() { BSFixedString_dtor(&BGSTypedItem_TypeName_4); }
}   // namespace f4m_142bbb100

// @f4 0x142bbb100
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bbb110 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_5;
void BSFixedString_dtor(void *object);

void destroy_TypeName_5() { BSFixedString_dtor(&BGSTypedItem_TypeName_5); }
}   // namespace f4m_142bbb110

// @f4 0x142bbb110
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bbb120 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_6;
void BSFixedString_dtor(void *object);

void destroy_TypeName_6() { BSFixedString_dtor(&BGSTypedItem_TypeName_6); }
}   // namespace f4m_142bbb120

// @f4 0x142bbb120
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bbb130 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_7;
void BSFixedString_dtor(void *object);

void destroy_TypeName_7() { BSFixedString_dtor(&BGSTypedItem_TypeName_7); }
}   // namespace f4m_142bbb130

// @f4 0x142bbb130
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bbb140 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_8;
void BSFixedString_dtor(void *object);

void destroy_TypeName_8() { BSFixedString_dtor(&BGSTypedItem_TypeName_8); }
}   // namespace f4m_142bbb140

// @f4 0x142bbb140
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bbb150 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_9;
void BSFixedString_dtor(void *object);

void destroy_TypeName_9() { BSFixedString_dtor(&BGSTypedItem_TypeName_9); }
}   // namespace f4m_142bbb150

// @f4 0x142bbb150
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bbb160 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_10;
void BSFixedString_dtor(void *object);

void destroy_TypeName_10() { BSFixedString_dtor(&BGSTypedItem_TypeName_10); }
}   // namespace f4m_142bbb160

// @f4 0x142bbb160
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bbb170 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_11;
void BSFixedString_dtor(void *object);

void destroy_TypeName_11() { BSFixedString_dtor(&BGSTypedItem_TypeName_11); }
}   // namespace f4m_142bbb170

// @f4 0x142bbb170
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bbb180 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_12;
void BSFixedString_dtor(void *object);

void destroy_TypeName_12() { BSFixedString_dtor(&BGSTypedItem_TypeName_12); }
}   // namespace f4m_142bbb180

// @f4 0x142bbb180
// `BGSProcedureOrbit::InitSDM'::`2'::`dynamic atexit destructor for 'autoRegBGSProcedureOrbit''
namespace f4m_142bbb190 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c49d38;
extern void* autoRegBGSProcedureOrbit_f;

void InitSDM_2_destroy_autoRegBGSProcedureOrbit_2()
{
    autoRegBGSProcedureOrbit_f = &DAT_142c49d38;
}
}   // namespace f4m_142bbb190
