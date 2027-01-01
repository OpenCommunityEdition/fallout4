#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <stdint.h>
#include "MemoryManager.h"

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
