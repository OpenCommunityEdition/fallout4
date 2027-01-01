#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <stdint.h>
#include "MemoryManager.h"

// @f4 0x140716c90
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_140716ca0 {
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
}   // namespace f4m_140716ca0

// @f4 0x140716cb0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_140716cc0 {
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
}   // namespace f4m_140716cc0

// @f4 0x140716cf0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_140716d00 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_140716d00

// @f4 0x140716d00
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140716d10 {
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
}   // namespace f4m_140716d10

// @f4 0x140716d50
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140716d60 {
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
}   // namespace f4m_140716d60

// @f4 0x140716da0
// BGSVisitProceduresProcess::Visit   bgsprocesscontext.cpp:59
namespace f4m_140716db0 {
struct Info_140716db0
{
    char pad00[0x24];
    uint32_t flags;             // 0x24

    bool IsActive() const { return (uint8_t)(flags >> 3) & 1; }
};

struct Node_140716db0
{
    char pad00[0x18];
    Info_140716db0* info;       // 0x18
    char pad20[0x33 - 0x20];
    uint8_t stop;               // 0x33
};

struct Item_140716db0
{
    Node_140716db0* node;       // 0x00
};

class Visitor_140716db0
{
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
    virtual void v10();
    virtual void v11();
    virtual void Visit(Item_140716db0* item);   // slot 12
};

class BGSVisitProceduresProcess_140716db0
{
public:
    virtual void v00();
    virtual void BGSVisitProceduresProcess_Visit(Visitor_140716db0* visitor, Item_140716db0* item);   // slot 1

    bool active;                // 0x08
};

void BGSVisitProceduresProcess_140716db0::BGSVisitProceduresProcess_Visit(Visitor_140716db0* visitor, Item_140716db0* item)
{
    if (item->node->info->IsActive())
        active = true;
    visitor->Visit(item);
    if (item->node->stop)
        active = false;
}
}   // namespace f4m_140716db0

// @f4 0x140716e00
// BGSVisitProceduresInitActorLocation::~BGSVisitProceduresInitActorLocation   bgsprocesscontext.cpp:78
namespace f4m_140716e10 {
typedef uint64_t (*StoredCallback1)(uint64_t);
typedef void (*StoredCallback2)(uint64_t, uint64_t);
extern uint8_t DAT_142c93808[];
extern uint8_t DAT_142cfb518[];
uint64_t BSTSingletonImplicit_QInstance();
uint64_t BSTFactoryManager_GetFactory(uint64_t, uint64_t);

void BGSVisitProceduresInitActorLocation_dtor(uint64_t *argument1)

{
  int64_t *value1;
  uint64_t value2;
  uint64_t value3;
  int64_t *value4;
  
  value1 = (int64_t *)argument1[1];
  *argument1 = (uint64_t)DAT_142cfb518;
  if (value1 != (int64_t *)0x0) {
    value2 = (*reinterpret_cast<const StoredCallback1*>((*value1 + 0xb8)))((uint64_t)(value1));
    value3 = BSTSingletonImplicit_QInstance();
    value4 = (int64_t *)BSTFactoryManager_GetFactory((uint64_t)(value3),(uint64_t)(value2));
    if (value4 != (int64_t *)0x0) {
      (*reinterpret_cast<const StoredCallback2*>((*value4 + 0x10)))((uint64_t)(value4), (uint64_t)(value1));
    }
  }
  argument1[1] = 0;
  *argument1 = (uint64_t)DAT_142c93808;
  return;
}
}   // namespace f4m_140716e10

// @f4 0x140716e80
// BGSVisitProceduresInitActorLocation::Visit   bgsprocesscontext.cpp:121
namespace f4m_140716e90 {
struct Ctx_140716e90 {
    char pad[0x32];
    uint8_t flag;
};

struct Visitor_140716e90;

struct Target_140716e90 {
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
    virtual void Process(Ctx_140716e90** ctx, Visitor_140716e90* visitor);
};

struct Visitor_140716e90 {
    virtual void v0();
    virtual void BGSVisitProceduresInitActorLocation_Visit(Target_140716e90* target, Ctx_140716e90** ctx);
    char pad[0x21 - 0x8];
    uint8_t stop;
};

void Visitor_140716e90::BGSVisitProceduresInitActorLocation_Visit(Target_140716e90* target, Ctx_140716e90** ctx) {
    if (!stop) {
        target->Process(ctx, this);
        if (stop)
            (*ctx)->flag = 0;
    }
}
}   // namespace f4m_140716e90

// @f4 0x140716ed0
// BGSVisitProceduresInitActorLocation::SetInitialLocation   bgsprocesscontext.cpp:86
namespace f4m_140716ee0 {
class BGSVisitProceduresInitActorLocation;
class IAIWorldLocation;
struct Owner_140004370;
void * ScatterTableFindValue_140004370(Owner_140004370 *, unsigned __int64 const &);
class BGSVisitProceduresInitActorLocation {
public:
    void SetInitialLocation(IAIWorldLocation const * apLoc);
};

uint8_t * BSTSingletonImplicit_QInstance();

// src: PC_PDB_2019 0x140716ee0
void BGSVisitProceduresInitActorLocation::SetInitialLocation(IAIWorldLocation const * apLoc)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)apLoc;
    int64_t *v1;
    uint64_t *p_Var2;
    int64_t *v4;
    uint64_t v5;

    if (a1 != (uint8_t *)0x0) {
        v1 = *(int64_t **)(self + 8);
        if (v1 != (int64_t *)0x0) {
            p_Var2 = (uint64_t *)(*(uint64_t (**)(int64_t *))(*v1 + 0xb8))(v1);
            v4 = (int64_t *)(((uint8_t *)(ScatterTableFindValue_140004370((Owner_140004370 *)((uint8_t *)(BSTSingletonImplicit_QInstance())), *(unsigned __int64 const *)(p_Var2)))));
            if (v4 != (int64_t *)0x0) {
                (*(void (**)(int64_t *, int64_t *))(*v4 + 0x10))(v4,v1);
            }
        }
        v5 = (*(uint64_t (**)(uint8_t *))(*(int64_t *)a1 + 8))(a1);
        self[0x21] = (uint8_t)0x1;
        *(uint64_t *)(self + 8) = v5;
    }
    return;
}
}   // namespace f4m_140716ee0

// @f4 0x140716f60
// BGSVisitProceduresInitActorLocation::SetInitialTarget   bgsprocesscontext.cpp:99
namespace f4m_140716f70 {
struct Record_140716f70
{
    unsigned __int64 field00, field08;
    void* object;
    unsigned __int64 field18;
    unsigned char field20;
    unsigned char assigned;
};

// src: reasoned - stores a nonnull object pointer and marks the record as assigned.
void AssignNonnullObject(Record_140716f70* record, void* object)
{
    if (object)
    {
        record->object = object;
        record->assigned = 1;
    }
}
}   // namespace f4m_140716f70

// @f4 0x140716f80
// BGSVisitProceduresInitActorLocation::SetInitialRef   bgsprocesscontext.cpp:109
namespace f4m_140716f90 {
struct HandleTarget {
    uint64_t pad00;
    uint32_t refFlags;
};

struct HandleEntry {
    uint32_t flags;
    uint32_t pad04;
    HandleTarget* obj;
};

extern "C" HandleEntry BSPointerHandleManager_HandleEntries[];

struct HandleOwner {
    uint8_t pad00[0x18];
    uint32_t handle;
    uint8_t pad1c[5];
    uint8_t valid;
};

static __forceinline bool IsValidHandle(uint32_t h) {
    uint32_t idx = h & 0x1fffff;
    HandleEntry& e = BSPointerHandleManager_HandleEntries[idx];
    if (!(e.flags & (1u << 26))) {
        return false;
    }
    if (((e.flags ^ h) & 0x3e00000) != 0) {
        return false;
    }
    return (e.obj->refFlags >> 11) == idx;
}

extern "C" void BGSVisitProceduresInitActorLocation_SetInitialRef(HandleOwner* self, const uint32_t* handlePtr) {
    uint32_t h = *handlePtr;
    if (IsValidHandle(h)) {
        self->handle = h;
        self->valid = 1;
    }
}
}   // namespace f4m_140716f90

// @f4 0x140716fe0
// BGSVisitProceduresInitActorAnimPose::Visit   bgsprocesscontext.cpp:140
namespace f4m_140716ff0 {
class Arg1;

class Arg1
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11(unsigned __int64);
};



void BGSVisitProceduresInitActorAnimPose_Visit(void*, Arg1* apArg1, unsigned __int64 auiArg2)
{
	apArg1->V11(auiArg2);
}
}   // namespace f4m_140716ff0

// @f4 0x140717000
// BGSVisitProceduresCheckGuardWarnTarget::BGSVisitProceduresCheckGuardWarnTarget   bgsprocesscontext.cpp:162
namespace f4m_140717010 {
struct Object;

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned char u10;
};

extern void* DAT_142cfb530[];

Object* BGSVisitProceduresCheckGuardWarnTarget_ctor(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->u8 = auiArg1;
	apThis->u10 = 0;
	apThis->pVtable = DAT_142cfb530;
	return apThis;
}
}   // namespace f4m_140717010

// @f4 0x140717020
// BGSVisitProceduresCheckGuardWarnTarget::Visit   bgsprocesscontext.cpp:169
namespace f4m_140717030 {
struct Object
{
    uint8_t unknown000[8];
    void* unknown008;
    uint8_t unknown010;
};

struct Interface
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual uint8_t unknown078(void* context, void* value);
};

void BGSVisitProceduresCheckGuardWarnTarget_Visit(Object* object, Interface* index, void* context)
{
    if (object->unknown010 == 0)
        object->unknown010 = index->unknown078(context, object->unknown008);
}
}   // namespace f4m_140717030

// @f4 0x140717060
// BGSProcessParams::BGSProcessParams   bgsprocesscontext.cpp:55
namespace f4m_140717070 {
struct Actor; // src: PDB 1.10.155
struct TESQuest; // src: PDB 1.10.155
struct BGSPackageDataList; // src: PDB 1.10.155
struct ActorPackage; // src: PDB 1.10.155
struct IVisitProcedures; // src: PDB 1.10.155

enum PROCESS_TYPE // src: PDB 1.10.155
{
};

int __cdecl Actor_GetProcessLevel(Actor *); // src: PDB 1.10.155

struct BGSProcessParams // src: PDB 1.10.155
{
  BGSProcessParams(
    Actor *arProcessingActor,
    ActorPackage *arActorPackage,
    TESQuest *apQuest,
    BGSPackageDataList *aPackageData,
    bool abEvaluateConditions,
    IVisitProcedures *arVisitor,
    float afSeconds,
    bool abPackageDone,
    bool abLoadIntoFurniture);

  Actor *rProcessingActor;          // +0x00
  TESQuest *pQuest;                 // +0x08
  BGSPackageDataList *PackageData;  // +0x10
  ActorPackage *rActorPackage;      // +0x18
  IVisitProcedures *rVisitor;       // +0x20
  float fSeconds;                   // +0x28
  PROCESS_TYPE eProcessLevel;       // +0x2c (4 bytes)
  bool bPackageDone;                // +0x30
  bool bEvaluateConditions;         // +0x31
  bool bContinueProcessing;         // +0x32
  bool bProcedureControlsSpeedAtPathEnd; // +0x33
  bool bLoadIntoFurniture;          // +0x34
};

BGSProcessParams::BGSProcessParams(
    Actor *arProcessingActor,
    ActorPackage *arActorPackage,
    TESQuest *apQuest,
    BGSPackageDataList *aPackageData,
    bool abEvaluateConditions,
    IVisitProcedures *arVisitor,
    float afSeconds,
    bool abPackageDone,
    bool abLoadIntoFurniture)
{
  PackageData = aPackageData;
  rProcessingActor = arProcessingActor;
  fSeconds = afSeconds;
  pQuest = apQuest;
  rActorPackage = arActorPackage;
  rVisitor = arVisitor;
  eProcessLevel = (PROCESS_TYPE)Actor_GetProcessLevel(arProcessingActor);
  bContinueProcessing = 0;
  bProcedureControlsSpeedAtPathEnd = 0;
  bPackageDone = abPackageDone;
  bEvaluateConditions = abEvaluateConditions;
  bLoadIntoFurniture = abLoadIntoFurniture;
}
}   // namespace f4m_140717070

// @f4 0x1407170d0
// BGSProcessContext::SetNodeSucceeded   bgsprocesscontext.cpp:180
namespace f4m_1407170e0 {
struct OwnerState_1407170e0
{
    char reserved[0x30];
    bool dirty;
};

struct StateFlags_1407170e0
{
    OwnerState_1407170e0* owner;
    char reserved08[8];
    bool flagA;
    bool flagB;
    bool notifyOwner;
};

// src: reasoned name (sets both flags; marks the owner dirty when notification is on)
void StateFlags_SetBoth_1407170e0(StateFlags_1407170e0* state)
{
    state->flagA = true;
    state->flagB = true;
    if (state->notifyOwner)
        state->owner->dirty = true;
}
}   // namespace f4m_1407170e0

// @f4 0x1407170f0
// BGSProcessContext::SetNodeFailed   bgsprocesscontext.cpp:191
namespace f4m_140717100 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void BGSProcessContext_SetNodeFailed(UnkObject* self) {
    self->unk10 = 1;
}
}   // namespace f4m_140717100

// @f4 0x140717100
// BGSVisitProceduresGetSandboxExecState::Visit   bgsprocesscontext.cpp:149
namespace f4m_140717110 {
class DispatchInterface140717110_16 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual void ReservedSlot23() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t BGSVisitProceduresGetSandboxExecState_Visit(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface140717110_16*>(arg2)->Invoke();
    if (static_cast<uint8_t>(callResult1) == 0) {
        return callResult1;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg3 + 0x8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value3;
    return value3;
}
}   // namespace f4m_140717110

// @f4 0x140717150
// <lambda_91f793ca6cd2a687c684a2a2218efd1b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140717160 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_91f793ca_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140717160

// @f4 0x1407171d0
// <lambda_713c5051d1c2675e8d19a5153d461bdc>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1407171e0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_713c5051_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407171e0

// @f4 0x140717260
// <lambda_3a3567780c34f9cce507d583065e3216>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140717270 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_3a356778_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140717270

// @f4 0x140717280
// <lambda_3a3567780c34f9cce507d583065e3216>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140717290 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_3a356778(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140717290

// @f4 0x1407172d0
// <lambda_476cef337a529d74d717b3d4e234a8e8>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1407172e0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1407172e0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1407172e0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1407172e0* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry1407172e0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_476cef33_op_call(void* context, Entry1407172e0** item)
{
    EntryManager1407172e0* manager = DAT_1438ccfd0;
    Entry1407172e0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1407172e0

// @f4 0x140717320
// <lambda_476cef337a529d74d717b3d4e234a8e8>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140717330 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_476cef33(ManagedObject* const& object)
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
}   // namespace f4m_140717330

// @f4 0x140717390
// BGSVisitProceduresCheckGuardWarnTarget::`scalar deleting destructor'
namespace f4m_1407173a0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c93808;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSVisitProceduresCheckGuardWarnTarget_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c93808;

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
}   // namespace f4m_1407173a0

// @f4 0x1407173e0
// BGSVisitProceduresInitActorLocation::`scalar deleting destructor'
namespace f4m_1407173f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BGSVisitProceduresInitActorLocation_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSVisitProceduresInitActorLocation_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BGSVisitProceduresInitActorLocation_dtor(apArg1, apArg2);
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
}   // namespace f4m_1407173f0

// @f4 0x142a62520
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a62530 {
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
}   // namespace f4m_142a62530

// @f4 0x142a62550
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a62560 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a62560

// @f4 0x142a62560
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a62570 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a62570

// @f4 0x142a62570
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a62580 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a62580

// @f4 0x142a62580
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a62590 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a62590

// @f4 0x142a62590
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a625a0 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142a625a0

// @f4 0x142a625b0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a625c0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a625c0

// @f4 0x142a625d0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a625e0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a625e0

// @f4 0x142a625e0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a625f0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a625f0

// @f4 0x142a62600
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a62610 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a62610

// @f4 0x142a62620
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a62630 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a62630

// @f4 0x142a62640
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a62650 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a62650

// @f4 0x142a62660
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a62670 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a05b84;
extern float DAT_145a05b88;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145a05b84 = fBS2HkScaleSC_f;
    DAT_145a05b88 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a62670

// @f4 0x142a62690
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a626a0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a05b74;
extern float DAT_145a05b78;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145a05b74 = fHk2BSScaleSC;
    DAT_145a05b78 = fHk2BSScaleSC;
}
}   // namespace f4m_142a626a0

// @f4 0x142bbc710
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bbc720 {
// src: modding community (handle reference count: low 10 bits count references)
struct BSHandleRefObject
{
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long refCount; // 0x08
};

struct HandleEntry_142bbc720
{
    uint32_t           handle;    // 0x00
    BSHandleRefObject* reference; // 0x08
};

extern HandleEntry_142bbc720 BSPointerHandleManager_HandleEntries[0x200000];

// Runs at exit: releases the reference held by every entry of the handle table, last entry first.
void destroy_HandleEntries()
{
    HandleEntry_142bbc720* entry = &BSPointerHandleManager_HandleEntries[0x200000];
    for (int32_t i = 0x1FFFFF; i >= 0; --i)
    {
        --entry;
        BSHandleRefObject* reference = entry->reference;
        if (reference)
        {
            if (((_InterlockedExchangeAdd(&reference->refCount, -1) - 1) & 0x3FF) == 0)
            {
                reference->DeleteThis();
            }
        }
    }
}
}   // namespace f4m_142bbc720

// @f4 0x142bbc770
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bbc780 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bbc780

// @f4 0x142bbc780
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bbc790 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bbc790

// @f4 0x142bbc790
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bbc7a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bbc7a0
