#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <emmintrin.h>
#include "MemoryManager.h"
#include <stddef.h>
#include <stdint.h>
#include <new>
#include <stdlib.h>
#include <atomic>
#include <windows.h>

// @f4 0x140f1ebc0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140f1ebd0 {
struct FUN_140f1ebd0_Target;

struct FUN_140f1ebd0_Registry {
    uint8_t base[0x200];
    uint8_t table[1];
};

void BSResource_Streamer_RescheduleEntry(void* table, FUN_140f1ebd0_Target* target, uint32_t id);

extern FUN_140f1ebd0_Registry* DAT_1458cd0a0;

// Registers the target under the given id when one is supplied; always reports false.
bool lambda_3917b636_op_call(const uint32_t* id, FUN_140f1ebd0_Target** target)
{
    if (*target) {
        BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0->table, *target, *id);
    }
    return false;
}
}   // namespace f4m_140f1ebd0

// @f4 0x140f1ec10
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140f1ec20 {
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
}   // namespace f4m_140f1ec20

// @f4 0x140f1ec80
// <lambda_b4f61d57904c0ffecd01dc78c216c0cd>::operator()   setting.h:704
namespace f4m_140f1ec90 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int lambda_b4f61d57_op_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_140f1ec90

// @f4 0x140f1ece0
// <lambda_8070c6ed09f52be4e953113e631d0082>::operator()   setting.h:728
namespace f4m_140f1ecf0 {
struct Item;
struct Unused;
// Tests items.  src: reasoned name
struct Checker {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual bool Check(Item* item) = 0;  // vtable +0x20
};

// A callback's captured state: where the combined answer goes, and the checker.  src: reasoned name
struct CheckAll {
    bool* result;
    Checker* checker;
};

// Folds the checker's answer for the item into the result; always continues.
int lambda_8070c6ed_op_call(CheckAll* state, Unused* unused, Item* item)
{
    if (item)
        *state->result &= state->checker->Check(item);
    return 1;
}
}   // namespace f4m_140f1ecf0

// @f4 0x140f1ed20
// ActorMover::ActorMover   actormover.cpp:80
namespace f4m_140f1ed30 {
struct Obj {
    void* m_vt;
    void* m_arg;
};

extern "C" char DAT_142d46fc0;
Obj* ActorMover_ctor(Obj* self, void* v) { self->m_arg = v; self->m_vt = &DAT_142d46fc0; return self; }
}   // namespace f4m_140f1ed30

// @f4 0x140f1ed40
// ActorMover::~ActorMover   actormover.cpp:86
namespace f4m_140f1ed50 {
// src: RTTI
class ActorMover
{
public:
    ActorMover() {}
    virtual ~ActorMover();

    void ActorMover_dtor();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void ActorMover::ActorMover_dtor()
{
    this->ActorMover::ActorMover();
}
}   // namespace f4m_140f1ed50

// @f4 0x140f1ed60
// ActorMover::SetGoal   actormover.cpp:100
namespace f4m_140f1ed70 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x8];
    void* m8;
    uint8_t ActorMover_SetGoal(void* apArg2);
};

struct Object2
{
    Object3* m0;
};

struct Object3
{
    virtual void vf0(int);
    virtual void vf1();
    virtual void vf2();
    virtual Object4* vf3(void*);
    int32_t m8;
};

struct Object4
{
    virtual void vf0();
    virtual uint8_t vf1(void*);
};

extern uint8_t IMovementSetGoal_TypeString[];
extern "C" Object2* Actor_QMovementControllerNPC(void*);

uint8_t Object::ActorMover_SetGoal(void* apArg2)
{
    uint8_t value8 = 0;
    Object2* result = Actor_QMovementControllerNPC(this->m8);
    Object3* value9 = result->m0;
    if (result->m0 != 0)
    {
        Object3* value2 = result->m0;
        _InterlockedIncrement((long*)&result->m0->m8);
        if (value2 != 0)
        {
            Object4* result2 = (Object4*)value2->vf3(IMovementSetGoal_TypeString);
            if (result2 != 0)
            {
                value8 = result2->vf1(apArg2);
            }
            if (_InterlockedDecrement((long*)&value2->m8) == 0)
            {
                value2->vf0(1);
            }
        }
        value9 = value2;
    }
    return value8;
}
}   // namespace f4m_140f1ed70

// @f4 0x140f1f040
// ActorMover::SetGoal   actormover.cpp:161
namespace f4m_140f1f050 {
struct Object;

struct Object
{
    uint8_t unknown000[0xb8];
    void* unknown0b8;
    uint8_t unknown0c0[0x10];
    uint8_t unknown0d0[0x8];
};

void* TESObjectREFR_GetWorldSpace(Object*);  // TESObjectREFR::GetWorldspace (src: f4decomp symbol map)
bool ActorMover_SetGoal_2(void*, uint8_t*, void*, void*, float, void*);  // ActorMover::SetGoal (src: PDB 1.10.155)

bool ActorMover_SetGoal_3(void* object, Object* object2, float amount, void* entry)
{
    void* node;
    bool flag;
    void* item;

    node = object2->unknown0b8;
    item = TESObjectREFR_GetWorldSpace(object2);
    flag = ActorMover_SetGoal_2(object, object2->unknown0d0, node, item, amount, entry);
    return flag;
}
}   // namespace f4m_140f1f050

// @f4 0x140f1f260
// ActorMover::SetGoalAndAngle   actormover.cpp:240
namespace f4m_140f1f270 {
class TESObjectCELL;
class TESWorldSpace;

class TESObjectREFR
{
public:
    TESWorldSpace* GetWorldspace();

    char pad00[0xb8];
    TESObjectCELL* parentCell;      // 0xb8
    char padc0[8];
    float rotZ;                     // 0xc8
    char padcc[4];
    float pos[3];                   // 0xd0
};

struct Owner_140f1f270;

void ActorMover_SetGoalAndAngle(Owner_140f1f270* self, const float* pos, TESObjectCELL* cell, TESWorldSpace* world,
                   float rot, float a, float b, void* extra);

void ActorMover_SetGoalAndAngle_2(Owner_140f1f270* self, TESObjectREFR* refr, float a, float b, void* extra)
{
    TESObjectCELL* cell = refr->parentCell;
    ActorMover_SetGoalAndAngle(self, refr->pos, cell, refr->GetWorldspace(), refr->rotZ, a, b, extra);
}
}   // namespace f4m_140f1f270

// @f4 0x140f1f3b0
// ActorMover::SetRequestAndPath   actormover.cpp:217
namespace f4m_140f1f3c0 {
struct Object2;
struct Object3;
struct Object4;

struct ActorMover
{
    uint8_t pad0[0x8];
    void* pActor;
};

struct Object2
{
    Object3* ptr;
};

struct Object3
{
    virtual void Release(int flag);
    virtual void unk1();
    virtual void unk2();
    virtual Object4* GetPath(void* request);
    int32_t refCount;
};

struct Object4
{
    virtual void unk0();
    virtual void unk1();
    virtual void unk2();
    virtual void SetRequestAndPath(void* request, void* path);
};

extern uint8_t IMovementSetGoal_TypeString[];
extern "C" Object2* Actor_QMovementControllerNPC(void* actor);

uint8_t ActorMover_SetRequestAndPath(ActorMover* mover, void* request, void* path)
{
    uint8_t result = 0;
    Object2* controller = Actor_QMovementControllerNPC(mover->pActor);
    Object3* movement = controller->ptr;
    if (controller->ptr != 0)
    {
        Object3* movement2 = controller->ptr;
        _InterlockedIncrement((long*)&controller->ptr->refCount);
        if (movement2)
        {
            Object4* pathObj = movement->GetPath(&IMovementSetGoal_TypeString);
            if (pathObj)
            {
                pathObj->SetRequestAndPath(path, request);
                result = 1;
            }
            if (_InterlockedDecrement((long*)&movement->refCount) == 0)
            {
                movement->Release(1);
            }
        }
    }
    return result;
}
}   // namespace f4m_140f1f3c0

// @f4 0x140f1f810
// ActorMover::ClearPath   actormover.cpp:289
namespace f4m_140f1f820 {
// ActorMover_ClearPath: ActorMover::ClearPath  // src: PDB 1.10.155

struct Actor; // src: PDB 1.10.155

struct ActorMover { // src: PDB 1.10.155
    void* vftable;  // +0
    Actor* pActor;  // +8

    void ClearPath(); // src: PDB 1.10.155
};

struct IMovementSetGoal; // src: PDB 1.10.155

// MovementControllerNPC vtable order. // src: PDB 1.10.155
struct MovementControllerNPC {
    virtual void DeletingDestructor(int flags) = 0;                    // +0x00
    virtual bool RegisterInterface(const void* name, void* iface) = 0; // +0x08
    virtual const void* GetInterface(const void* name) = 0;            // +0x10
    virtual IMovementSetGoal* GetInterface_2(const void* name) = 0;    // +0x18
    virtual void UnregisterInterface(const void* name) = 0;            // +0x20
    volatile long refCount; // +8  (BSIntrusiveRefCounted) // src: PDB 1.10.155
};

// IMovementSetGoal vtable order. // src: PDB 1.10.155
struct IMovementSetGoal {
    virtual void DestroyInterface() = 0;                        // +0x00 dtr_IMovementInterface
    virtual bool SetGoal(const void* request) = 0;              // +0x08
    virtual void SetRequestRestrictions(const void* request) = 0; // +0x10
    virtual void SetPath(const void* a, const void* b) = 0;      // +0x18
    virtual void ClearGoal() = 0;                                // +0x20
};

// Actor::QMovementControllerNPC result. // src: PDB 1.10.155
struct MovementControllerHolder {
    MovementControllerNPC* pPtr; // +0
};

extern "C" {
extern unsigned char IMovementSetGoal_TypeString[]; // IMovementSetGoal::TypeString // src: PDB 1.10.155
MovementControllerHolder* Actor_QMovementControllerNPC(Actor* actor); // Actor::QMovementControllerNPC // src: PDB 1.10.155
}

void ActorMover::ClearPath()
{
    MovementControllerHolder* __restrict pHolder = Actor_QMovementControllerNPC(pActor);
    MovementControllerNPC* pPtr = pHolder->pPtr;
    if (pPtr)
        _InterlockedIncrement(&pPtr->refCount);
    MovementControllerNPC* pSecond = pHolder->pPtr;
    if (pSecond) {
        IMovementSetGoal* pGoal = pSecond->GetInterface_2(IMovementSetGoal_TypeString);
        if (pGoal != nullptr)
            pGoal->ClearGoal();
        if (_InterlockedDecrement(&pSecond->refCount) == 0)
            pSecond->DeletingDestructor(1);
    }
}
}   // namespace f4m_140f1f820

// @f4 0x140f1f910
// ActorMover::SetLookAtTarget   actormover.cpp:347
namespace f4m_140f1f920 {
class ActorMover;
class NiPoint3;
class ActorMover {
public:
    void SetLookAtTarget(NiPoint3 const & arPoint, float afToleranceCCW, float afToleranceCW, float afNormalizedRotationSpeed, float afNormalizedRotationAcceleration);
};

extern uint8_t IMovementSetState_TypeString;
uint8_t * Actor_QMovementControllerNPC(uint8_t *);

// src: PC_PDB_2019 0x140f1f920
void ActorMover::SetLookAtTarget(NiPoint3 const & arPoint, float afToleranceCCW, float afToleranceCW, float afNormalizedRotationSpeed, float afNormalizedRotationAcceleration)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)&arPoint;
    int64_t *v1;
    uint8_t *v2;
    int64_t *v3;

    if (*(uint8_t **)(self + 8) != (uint8_t *)0x0) {
        v2 = Actor_QMovementControllerNPC(*(uint8_t **)(self + 8));
        v1 = *(int64_t **)v2;
        if (v1 != (int64_t *)0x0) {
            _InterlockedIncrement((long *)&*(int *)(v1 + 1));
            if (v1 > 0) {
                v3 = (int64_t *)(*(uint64_t (**)(int64_t *, uint8_t *))(*v1 + 0x18))(v1,&IMovementSetState_TypeString);
                if (v3 != (int64_t *)0x0) {
                    struct { uint32_t f0; float f1; float f2; float f3; float f4; float f5; float f6; } m_s48;
                    m_s48.f1 = *(float *)a1;
                    m_s48.f2 = *(float *)(a1 + 4);
                    m_s48.f0 = 2;
                    m_s48.f3 = *(float *)(a1 + 8);
                    m_s48.f4 = 0.0f;
                    m_s48.f5 = afToleranceCCW;
                    m_s48.f6 = afToleranceCW;
                    (*(void (**)(int64_t *, uint32_t *, float, float))(*v3 + 8))(v3,&m_s48.f0,afNormalizedRotationSpeed,afNormalizedRotationAcceleration);
                }
                v3 = v1 + 1;
                if (_InterlockedDecrement((long *)&*(int *)v3) == 0) {
                    (*(void (**)(int64_t *, uint64_t))*v1)(v1,1);
                }
            }
        }
    }
    return;
}
}   // namespace f4m_140f1f920

// @f4 0x140f1fb30
// ActorMover::HasLookAtTarget   actormover.cpp:361
namespace f4m_140f1fb40 {
typedef uint64_t vfunc_t(...);

class ActorMover;
class ActorMover {
public:
    bool HasLookAtTarget() const;
};

extern uint8_t IMovementQueryState_TypeString;
uint8_t * Actor_QMovementControllerNPC(uint8_t *);

// src: PC_PDB_2019 0x140f1fb40
bool ActorMover::HasLookAtTarget() const
{
    uint8_t *self = (uint8_t *)this;
    int64_t *v1;
    uint8_t *v2;
    int64_t *v3;
    int *v4;
    bool v5;

    v5 = false;
    v2 = Actor_QMovementControllerNPC(*(uint8_t **)(self + 8));
    v1 = *(int64_t **)v2;
    if (v1 != (int64_t *)0x0) {
        _InterlockedIncrement((long *)&*(int *)(v1 + 1));
        if (v1 > 0) {
            v3 = (int64_t *)(*(vfunc_t *)(*(vfunc_t **)(*v1 + 0x18)))(v1,&IMovementQueryState_TypeString);
            if (v3 != (int64_t *)0x0) {
                v4 = (int *)(*(vfunc_t *)(*(vfunc_t **)(*v3 + 8)))(v3);
                v5 = *v4 != 0;
            }
            v3 = v1 + 1;
            if (_InterlockedDecrement((long *)&*(int *)v3) == 0) {
                (*(vfunc_t *)(*(vfunc_t **)*v1))(v1,1);
            }
        }
    }
    return v5;
}
}   // namespace f4m_140f1fb40

// @f4 0x140f1fbb0
// ActorMover::ClearLookAtTarget   actormover.cpp:379
namespace f4m_140f1fbc0 {
typedef uint64_t vfunc_t(...);

class ActorMover;
class ActorMover {
public:
    void ClearLookAtTarget();
};

extern float NiPoint3_INFINITY_POINT3;
extern float DAT_1438487e4;
extern float DAT_1438487e8;
extern uint8_t IMovementSetState_TypeString;
uint8_t * Actor_QMovementControllerNPC(uint8_t *);

// src: PC_PDB_2019 0x140f1fbc0
void ActorMover::ClearLookAtTarget()
{
    uint8_t *self = (uint8_t *)this;
    int64_t *v1;
    uint8_t *v2;
    int64_t *v3;

    v2 = Actor_QMovementControllerNPC(*(uint8_t **)(self + 8));
    v1 = *(int64_t **)v2;
    if (v1 != (int64_t *)0x0) {
        _InterlockedIncrement((long *)&*(int *)(v1 + 1));
        if (v1 > 0) {
            v3 = (int64_t *)(*(uint64_t (**)(int64_t *, uint8_t *))(*v1 + 0x18))(v1,&IMovementSetState_TypeString);
            if (v3 != (int64_t *)0x0) {
                struct { uint32_t f0; float f1; float f2; float f3; float f4; uint32_t f5; uint32_t f6; } m_s28;
                m_s28.f0 = 0;
                m_s28.f5 = 0x7f7fffff;
                m_s28.f1 = NiPoint3_INFINITY_POINT3;
                m_s28.f2 = DAT_1438487e4;
                m_s28.f6 = 0x7f7fffff;
                m_s28.f3 = DAT_1438487e8;
                m_s28.f4 = 0.0f;
                (*(void (**)(int64_t *, uint32_t *))(*v3 + 0x10))(v3,&m_s28.f0);
            }
            v3 = v1 + 1;
            if (_InterlockedDecrement((long *)&*(int *)v3) == 0) {

                (*(vfunc_t *)(*(vfunc_t **)*v1))(v1,1);
                return;
            }
        }
    }
    return;
}
}   // namespace f4m_140f1fbc0

// @f4 0x140f20960
// ActorMover::DidPathingFail   actormover.cpp:587
namespace f4m_140f20970 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x8];
    void* pActor;
};

struct Object2
{
    Object3* m0;
};

struct Object3
{
    virtual void vf0(int);
    virtual void vf1();
    virtual void vf2();
    virtual Object4* vf3(void*);
    int m8;
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual uint8_t vf9();
};

extern unsigned char IMovementQueryPathingState_TypeString[];
Object2* Actor_QMovementControllerNPC(void*);

uint8_t ActorMover_DidPathingFail(Object* apArg1)
{
    uint8_t value8 = 0;
    Object2* result = (Object2*)Actor_QMovementControllerNPC(apArg1->pActor);
    Object3* value9 = result->m0;
    if (result->m0 != 0)
    {
        Object3* value2 = result->m0;
        _InterlockedIncrement((long*)&result->m0->m8);
        if (value2 != 0)
        {
            Object4* result2 = (Object4*)value2->vf3(IMovementQueryPathingState_TypeString);
            if (result2 != 0)
            {
                value8 = result2->vf9();
            }
            if (_InterlockedDecrement((long*)&value2->m8) == 0)
            {
                value2->vf0(1);
            }
        }
    }
    return value8;
}
}   // namespace f4m_140f20970

// @f4 0x140f209e0
// ActorMover::IsPathingComplete   actormover.cpp:608
namespace f4m_140f209f0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x8];
    void* pActor;
};

struct Object2
{
    Object3* m0;
};

struct Object3
{
    virtual void vf0(int);
    virtual void vf1();
    virtual void vf2();
    virtual Object4* vf3(void*);
    int32_t m8;
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual uint8_t vf10();
};

extern uint8_t IMovementQueryPathingState_TypeString[];
extern "C" Object2* Actor_QMovementControllerNPC(void*);

uint8_t ActorMover_IsPathingComplete(Object* a)
{
    uint8_t result = 1;
    Object2* controller = (Object2*)Actor_QMovementControllerNPC(a->pActor);
    Object3* movement = controller->m0;
    if (controller->m0 != 0)
    {
        Object3* pinned = controller->m0;
        _InterlockedIncrement((long*)&controller->m0->m8);
        if (pinned != 0)
        {
            Object4* path = (Object4*)pinned->vf3(&IMovementQueryPathingState_TypeString[0]);
            if (path != 0)
            {
                result = path->vf10();
            }
            if (_InterlockedDecrement((long*)&pinned->m8) == 0)
            {
                pinned->vf0(1);
            }
        }
    }
    return result;
}
}   // namespace f4m_140f209f0

// @f4 0x140f20b90
// ActorMover::IsRequestCompleteResend   actormover.cpp:672
namespace f4m_140f20ba0 {
extern uint8_t IMovementSetGoal_TypeString;
extern uint8_t IMovementQueryPathingState_TypeString;

class RefObj {
public:
    virtual void Release(unsigned int flags) = 0;
    virtual void unk08(void* arg) = 0;
    virtual void unk10() = 0;
    void DecRef()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            Release(1);
    }

    long refCount;
};

class Manager : public RefObj {
public:
    virtual RefObj* find(void* key) = 0;
};

class Entry : public RefObj {
public:
    virtual unsigned int state(void** p) = 0;
    virtual unsigned int check(void** p) = 0;
};

class BSPathingRequest : public RefObj {};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class R>
class BSTSmartPointer {
public:
    T* ptr;
    BSTSmartPointer() : ptr(0) {}
    BSTSmartPointer(const BSTSmartPointer& o) : ptr(o.ptr) {
        if (o.ptr)
            _InterlockedIncrement(&((RefObj*)o.ptr)->refCount);
    }
};

class MovementControllerNPC : public RefObj {};

class Actor {
public:
    virtual ~Actor() {}
    const BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount>& QMovementControllerNPC() const;
};

class ActorMover {
public:
    void* unk00;
    Actor* pActor;
    bool IsRequestCompleteResend(BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& arRequest, bool* apRequestFailedOut);
};

// src: PC_PDB_2019 0x140f20ba0
bool ActorMover::IsRequestCompleteResend(BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& arRequest, bool* apRequestFailedOut)
{
    bool result = true;
    bool out = result;

    BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount> ctrl = pActor->QMovementControllerNPC();
    RefObj* manager = (RefObj*)ctrl.ptr;
    int index = -1;

    if (manager)
    {
        RefObj* found = ((Manager*)manager)->find(&IMovementQueryPathingState_TypeString);
        if (found)
        {
            void* local = 0;
            found->unk08(&local);

            if (local && arRequest.ptr == local)
            {
                result = ((Entry*)found)->state(&local) == 1;
                out = ((Entry*)found)->check(&local) == 1;
            }
            else
            {
                result = false;
                out = false;
                RefObj* setter = ((Manager*)manager)->find(&IMovementSetGoal_TypeString);
                if (setter)
                    setter->unk08(&arRequest);
            }

            if (local)
            {
                ((RefObj*)local)->DecRef();
            }
        }
    }

    if (apRequestFailedOut)
        *apRequestFailedOut = out;

    if (manager)
    {
        manager->DecRef();
    }
    return result;
}
}   // namespace f4m_140f20ba0

// @f4 0x140f20ce0
// ActorMover::IsWaitingOnPath   actormover.cpp:771
namespace f4m_140f20cf0 {
struct Controller;
struct ControllerSource;
struct ControllerState;
struct InterfaceId;

extern const InterfaceId IMovementQueryPathingState_TypeString;

struct ControllerOperations
{
    void (*destroy)(Controller*, uint32_t);
    void (*retainResources)(Controller*);
    void (*releaseResources)(Controller*);
    ControllerState* (*query)(Controller*, const InterfaceId&);
};

struct Controller
{
    const ControllerOperations* operations;
    volatile long references;
};

struct StateOperations
{
    void (*reserved[13])();
    bool (*isReady)(ControllerState*);
};

struct ControllerState
{
    const StateOperations* operations;
};

struct ControllerReference
{
    Controller* controller;

    explicit ControllerReference(const ControllerReference& source) : controller(source.controller)
    {
        if (source.controller)
            _InterlockedIncrement(&source.controller->references);
    }

    void ReleaseNonNull()
    {
        if (!_InterlockedDecrement(&controller->references))
            controller->operations->destroy(controller, 1);
    }
};

struct ControllerTask
{
    void* dispatch;
    ControllerSource* source;

    bool ActorMover_IsWaitingOnPath();
};

const ControllerReference& Actor_QMovementControllerNPC(ControllerSource* source);

bool ControllerTask::ActorMover_IsWaitingOnPath()
{
    bool ready = false;
    ControllerReference retained(Actor_QMovementControllerNPC(source));
    if (retained.controller)
    {
        ControllerState* state = retained.controller->operations->query(retained.controller, IMovementQueryPathingState_TypeString);
        if (state)
            ready = state->operations->isReady(state);
        retained.ReleaseNonNull();
    }
    return ready;
}
}   // namespace f4m_140f20cf0

// @f4 0x140f20d60
// ActorMover::IsPathing   actormover.cpp:714
namespace f4m_140f20d70 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    virtual void* vf0(int);
    virtual void vf1();
    virtual void vf2();
    virtual Object4* vf3(void*);
    int m8; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual unsigned char vf11();
};


extern unsigned char IMovementQueryPathingState_TypeString[];
Object2* Actor_QMovementControllerNPC(void*);

unsigned char ActorMover_IsPathing(Object* apArg1)
{
    Object2* result;
    Object3* value3;
    void* value2;
    Object4* result2;
    unsigned char result3;
    void* result4;
    result = (Object2*)Actor_QMovementControllerNPC(apArg1->m8);
    value3 = result->m0;
    if (result->m0 != 0)
    {
        value2 = result->m0;
        _InterlockedIncrement((long*)&result->m0->m8);
        value3 = (Object3*)value2;
    }
    unsigned char value6;
    if (value3 != 0)
    {
        result2 = (Object4*)value3->vf3(IMovementQueryPathingState_TypeString);
        if (result2 == 0)
        {
            goto L_4c;
        }
        result3 = result2->vf11();
        if (result3 == 0)
        {
            goto L_4c;
        }
        value6 = 1;
    }
    else
    {
        L_4c: ;
        value6 = 0;
    }
    if (value3 != 0)
    {
        if (_InterlockedDecrement((long*)&value3->m8) == 0)
        {
            result4 = value3->vf0(1);
        }
    }
    return value6;
}
}   // namespace f4m_140f20d70

// @f4 0x140f20de0
// ActorMover::IsStopping   actormover.cpp:725
namespace f4m_140f20df0 {
class BSFixedString;
struct IMovementInterface;
struct BSTSmartPointerIntrusiveRefCount {};

// src: RTTI and movement controller symbols. Reference count inferred from ownership operations.
class MovementControllerNPC {
public:
    virtual ~MovementControllerNPC();
    virtual void ControllerVirtual1();
    virtual void ControllerVirtual2();
    virtual const IMovementInterface* GetInterface(const BSFixedString& name) const;

    long DecRef() { return _InterlockedDecrement(&refCount); }

    long refCount;
};

// src: Pathing request symbols. Reference count and type query inferred from usage.
class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
    virtual unsigned int GetType() const;

    long DecRef() { return _InterlockedExchangeAdd(&refCount, -1) - 1; }

    long refCount;
};

// src: Smart pointer types in the movement controller and pathing request signatures.
template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pointer(0) {}

    BSTSmartPointer(const BSTSmartPointer& other) : pointer(other.pointer) {
        if (pointer) {
            _InterlockedIncrement(&pointer->refCount);
        }
    }

    ~BSTSmartPointer() {
        T* object = pointer;
        if (object && object->DecRef() == 0) {
            delete object;
        }
    }

    T* Acquire() const {
        T* object = 0;
        if (pointer) {
            object = pointer;
            _InterlockedIncrement(&object->refCount);
        }
        return object;
    }

    T* get() const { return pointer; }
    T* operator->() const { return pointer; }

private:
    T* pointer;
};

// src: RTTI and MovementPathManagerArbiter symbols. Request query inferred from its output.
class IMovementQueryPathingState {
public:
    virtual ~IMovementQueryPathingState();
    virtual void GetCurrentRequest(BSPathingRequest*& request) const;
    virtual void PathingStateVirtual2();
    virtual void PathingStateVirtual3();
    virtual void PathingStateVirtual4();
    virtual void PathingStateVirtual5();
    virtual void PathingStateVirtual6();
    virtual void PathingStateVirtual7();
    virtual void PathingStateVirtual8();
    virtual void PathingStateVirtual9();
    virtual void PathingStateVirtual10();
    virtual bool IsPathing() const;
};

extern BSFixedString IMovementQueryPathingState_TypeString;

// src: PC_PDB_2019 movement controller getter.
class Actor {
public:
    const BSTSmartPointer<MovementControllerNPC>& QMovementControllerNPC() const;
};

unsigned int PathingRequestStopMoving_GetClassType(); // src: PC_PDB_2019 PathingRequestStopMoving::GetClassType

// src: PC_PDB_2019 ActorMover layout.
class ActorMover {
public:
    virtual ~ActorMover();
    bool IsStopping() const;

private:
    Actor* pActor;
};

// src: PC_PDB_2019 0x140f20df0
bool ActorMover::IsStopping() const {
    bool stopping = false;
    MovementControllerNPC* controller = pActor->QMovementControllerNPC().Acquire();
    if (controller) {
        const IMovementQueryPathingState* pathingState =
            reinterpret_cast<const IMovementQueryPathingState*>(controller->GetInterface(IMovementQueryPathingState_TypeString));
        if (pathingState && pathingState->IsPathing()) {
            BSPathingRequest* sprequest = 0;
            pathingState->GetCurrentRequest(sprequest);
            stopping = sprequest && sprequest->GetType() == PathingRequestStopMoving_GetClassType();
            BSPathingRequest* request = sprequest;
            if (request && request->DecRef() == 0) {
                delete request;
            }
        }
        if (controller->DecRef() == 0) {
            delete controller;
        }
    }
    return stopping;
}
}   // namespace f4m_140f20df0

// @f4 0x140f20ed0
// ActorMover::IsPathValid   actormover.cpp:749
namespace f4m_140f20ee0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x8];
    void* m8;
    unsigned char ActorMover_IsPathValid();
};

struct Object2
{
    Object3* m0;
};

struct Object3
{
    virtual void vf0(int);
    virtual void vf1();
    virtual void vf2();
    virtual Object4* vf3(void*);
    int m8;
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual unsigned char vf12();
};

extern unsigned char IMovementQueryPathingState_TypeString[];
Object2* Actor_QMovementControllerNPC(void*);

unsigned char Object::ActorMover_IsPathValid()
{
    unsigned char value8 = 0;
    Object2* result = (Object2*)Actor_QMovementControllerNPC(this->m8);
    Object3* value9 = result->m0;
    if (result->m0 != 0)
    {
        Object3* value2 = result->m0;
        _InterlockedIncrement((long*)&result->m0->m8);
        if (value2 != 0)
        {
            Object4* result2 = (Object4*)value2->vf3(IMovementQueryPathingState_TypeString);
            if (result2 != 0)
            {
                value8 = result2->vf12();
            }
            if (_InterlockedDecrement((long*)&value2->m8) == 0)
            {
                value2->vf0(1);
            }
        }
    }
    return value8;
}
}   // namespace f4m_140f20ee0

// @f4 0x140f21230
// ActorMover::GetCurrentSolution   actormover.cpp:917
namespace f4m_140f21240 {
struct BSTSmartPointerIntrusiveRefCount {};

template<class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};

// The pathing solution's real PDB name in this build is the container placeholder.
class Container14249c4f0 {
public:
    volatile long refCount;
    ~Container14249c4f0();
};

typedef Container14249c4f0 BSPathingSolution;

class SolutionProvider {
public:
    virtual ~SolutionProvider();
    virtual void unk08() = 0;
    virtual bool GetSolution(BSTSmartPointer<BSPathingSolution>&) = 0;
};

class MovementControllerNPC {
public:
    virtual ~MovementControllerNPC();
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual SolutionProvider* FindInterface(const uint8_t&) = 0;
    volatile long refCount;
    void Release();
};

class Actor {
public:
    const BSTSmartPointer<MovementControllerNPC>& QMovementControllerNPC() const throw();
};

class ActorMover {
public:
    virtual ~ActorMover();
    Actor* pActor;
    bool GetCurrentSolution(BSTSmartPointer<BSPathingSolution>& arspRetPathingSolution) const;
};

extern uint8_t IMovementQueryPathingState_TypeString;
extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;
extern "C" void MemoryManager_UpdateInitState(uint64_t*, int*);
extern "C" void MemoryManager_Deallocate(uint64_t*, void*, bool);

bool ActorMover::GetCurrentSolution(BSTSmartPointer<BSPathingSolution>& arspRetPathingSolution) const
{
    bool found = false;
    const long dec = -1;
    const BSTSmartPointer<MovementControllerNPC>& src = pActor->QMovementControllerNPC();
    MovementControllerNPC* controller = src.pPtr;
    if (src.pPtr)
        _InterlockedIncrement(&src.pPtr->refCount);
    if (controller) {

    SolutionProvider* provider = controller->FindInterface(IMovementQueryPathingState_TypeString);
    if (provider)
    {
        BSTSmartPointer<BSPathingSolution> spsolution;
        spsolution.pPtr = nullptr;
        if (provider->GetSolution(spsolution))
        {
            BSPathingSolution* previous = arspRetPathingSolution.pPtr;
            if (spsolution.pPtr != previous)
            {
                BSPathingSolution* incoming = spsolution.pPtr;
                if (incoming)
                    _InterlockedIncrement(&incoming->refCount);
                arspRetPathingSolution.pPtr = incoming;

                if (previous && _InterlockedExchangeAdd(&previous->refCount, dec) + dec == 0)
                {
                    previous->~BSPathingSolution();
                    if (DAT_1438cce00 != 2)
                        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                    MemoryManager_Deallocate(&DAT_1438cc980, previous, false);
                }
            }
            found = true;
        }
        BSPathingSolution* solution = spsolution.pPtr;
        if (solution && _InterlockedExchangeAdd(&solution->refCount, dec) + dec == 0)
        {
            solution->~BSPathingSolution();
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, solution, false);
        }
    }
    if (_InterlockedDecrement(&controller->refCount) == 0)
        delete controller;
    }
    return found;
}
}   // namespace f4m_140f21240

// @f4 0x140f21650
// ActorMover::SetFlee   actormover.cpp:792
namespace f4m_140f21660 {
struct LookupResult_140f21710;
struct RefObject_140f21710;

extern "C" char IMovementSetGoal_TypeString;

struct RefObject_140f21660
{
    virtual void unk00(int flags) = 0;
    virtual bool unk08(RefObject_140f21660** arg) = 0;
    virtual void unk10() = 0;
    virtual RefObject_140f21660* unk18(void* arg) = 0;

    long refCount;               
};

struct SearchContext_140f21660
{
    uint64_t unk00;              
    void* resolver;              
};

struct LookupResult_140f21660
{
    RefObject_140f21660* current; 
};

static inline void ReleaseRef_140f21660(RefObject_140f21660* object)
{
    if (object != 0 && _InterlockedDecrement(&object->refCount) == 0)
        object->unk00(1);
}
LookupResult_140f21710* Actor_QMovementControllerNPC(void*, RefObject_140f21710**);

bool ActorMover_SetFlee(SearchContext_140f21660* context, RefObject_140f21660** source)
{
    RefObject_140f21660* held = *source;
    if (held != 0)
        _InterlockedIncrement(&held->refCount);

    bool found = false;

    LookupResult_140f21660* result = reinterpret_cast<LookupResult_140f21660*>(Actor_QMovementControllerNPC(context->resolver, reinterpret_cast<RefObject_140f21710**>(source)));
    RefObject_140f21660* current = result->current;

    if (result->current != 0)
        _InterlockedIncrement(&current->refCount);

    if (current != 0)
    {
        RefObject_140f21660* other = current->unk18(&IMovementSetGoal_TypeString);
        if (other != 0)
            found = other->unk08(&held);

        if (_InterlockedDecrement(&current->refCount) == 0)
            current->unk00(1);
    }

    ReleaseRef_140f21660(held);
    return found;
}
}   // namespace f4m_140f21660

// @f4 0x140f21700
// ActorMover::SetHide   actormover.cpp:801
namespace f4m_140f21710 {
extern "C" char IMovementSetGoal_TypeString;

struct RefObject_140f21710
{
    virtual void unk00(int flags) = 0;
    virtual bool unk08(RefObject_140f21710** arg) = 0;
    virtual void unk10() = 0;
    virtual RefObject_140f21710* unk18(void* arg) = 0;

    long refCount;               
};

struct SearchContext_140f21710
{
    uint64_t unk00;              
    void* resolver;              
};

struct LookupResult_140f21710
{
    RefObject_140f21710* current; 
};

static inline void ReleaseRef_140f21710(RefObject_140f21710* object)
{
    if (object != 0 && _InterlockedDecrement(&object->refCount) == 0)
        object->unk00(1);
}

LookupResult_140f21710* Actor_QMovementControllerNPC(void* resolver, RefObject_140f21710** source);

bool ActorMover_SetHide(SearchContext_140f21710* context, RefObject_140f21710** source)
{
    RefObject_140f21710* held = *source;
    if (held != 0)
        _InterlockedIncrement(&held->refCount);

    bool found = false;

    LookupResult_140f21710* result = Actor_QMovementControllerNPC(context->resolver, source);
    RefObject_140f21710* current = result->current;

    if (result->current != 0)
        _InterlockedIncrement(&current->refCount);

    if (current != 0)
    {
        RefObject_140f21710* other = current->unk18(&IMovementSetGoal_TypeString);
        if (other != 0)
            found = other->unk08(&held);

        if (_InterlockedDecrement(&current->refCount) == 0)
            current->unk00(1);
    }

    ReleaseRef_140f21710(held);
    return found;
}
}   // namespace f4m_140f21710

// @f4 0x140f217b0
// ActorMover::SetGoalFromLOSRequest   actormover.cpp:810
namespace f4m_140f217c0 {
// src: PC_PDB_2019 0x140f217c0
class MovementControllerNPC { public: void** vtbl; };
class PathingRequestLOS { public: void** vtbl; };
struct BSTSmartPointerIntrusiveRefCount {};
struct RefCountedBase { void** vtbl; volatile long refCount; };

template<class T, class P> class BSTSmartPointer { public:
    T* ptr;
    BSTSmartPointer() throw() : ptr(0) {}
    BSTSmartPointer(BSTSmartPointer const& o) throw() : ptr(o.ptr)
    { if (o.ptr) _InterlockedIncrement(&((RefCountedBase*)ptr)->refCount); }
    ~BSTSmartPointer() throw()
    {
        T* old = ptr;
        if (old && _InterlockedDecrement(&((RefCountedBase*)old)->refCount) == 0)
            ((void(*)(RefCountedBase*,int))((RefCountedBase*)old)->vtbl[0])((RefCountedBase*)old, 1);
    }
    operator bool() const throw() { return ptr != 0; }
};

class Actor { public:
    BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount> const& QMovementControllerNPC() const throw();
};
struct ActorMover { void* vtbl; Actor* pActor;
    bool SetGoalFromLOSRequest(BSTSmartPointer<PathingRequestLOS, BSTSmartPointerIntrusiveRefCount> const& aspRequest) throw();
};
extern "C" { extern char IMovementSetGoal_TypeString[]; }

bool ActorMover::SetGoalFromLOSRequest(BSTSmartPointer<PathingRequestLOS, BSTSmartPointerIntrusiveRefCount> const& aspRequest) throw()
{
    BSTSmartPointer<PathingRequestLOS, BSTSmartPointerIntrusiveRefCount> request(aspRequest);
    bool result = false;
    BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount> controller(pActor->QMovementControllerNPC());
    if (controller)
    {
        RefCountedBase* p = ((RefCountedBase* (*)(MovementControllerNPC*, const void*))controller.ptr->vtbl[3])(controller.ptr, IMovementSetGoal_TypeString);
        if (p)
            result = ((bool (*)(RefCountedBase*, BSTSmartPointer<PathingRequestLOS, BSTSmartPointerIntrusiveRefCount> const&))p->vtbl[1])(p, request);
    }
    return result;
}
}   // namespace f4m_140f217c0

// @f4 0x140f21860
// ActorMover::SetSafeStraightLine   actormover.cpp:819
namespace f4m_140f21870 {
// src: PC_PDB_2019 0x140f21870

class MovementControllerNPC;
class PathingRequestSafeStraightLine;
struct BSTSmartPointerIntrusiveRefCount {};

struct RefBase {
    void** vtable; // +0
    volatile long refCount; // +8
};

template <class T, class Policy>
class BSTSmartPointer {
public:
    T* ptr; // +0
    BSTSmartPointer() throw() : ptr(0) {}
    BSTSmartPointer(const BSTSmartPointer& o) throw() : ptr(o.ptr)
    {
        if (o.ptr) _InterlockedIncrement(&((RefBase*)o.ptr)->refCount);
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& o) throw()
    {
        T* p = o.ptr;
        if (p) _InterlockedIncrement(&((RefBase*)p)->refCount);
        T* old = ptr;
        ptr = p;
        if (old && _InterlockedDecrement(&((RefBase*)old)->refCount) == 0) ((void (**)(void*, int))*(void***)old)[0](old, 1);
        return *this;
    }
    ~BSTSmartPointer() throw()
    {
        T* old = ptr;
        if (old && _InterlockedDecrement(&((RefBase*)old)->refCount) == 0) ((void (**)(void*, int))*(void***)old)[0](old, 1);
    }
};

class Actor {
public:
    char pad[8];
    void* pActorData; // +8
    const BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount>& QMovementControllerNPC() const;
};

extern "C" char IMovementSetGoal_TypeString[];

class ActorMover {
public:
    char pad[8];
    Actor* pActor; // +8
    bool SetSafeStraightLine(const BSTSmartPointer<PathingRequestSafeStraightLine, BSTSmartPointerIntrusiveRefCount>& aspRequest) throw();
};

bool ActorMover::SetSafeStraightLine(const BSTSmartPointer<PathingRequestSafeStraightLine, BSTSmartPointerIntrusiveRefCount>& aspRequest) throw()
{
    BSTSmartPointer<PathingRequestSafeStraightLine, BSTSmartPointerIntrusiveRefCount> request(aspRequest);
    bool ret = false;
    BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount> ctrl(pActor->QMovementControllerNPC());
    if (!!ctrl.ptr)
    {
        void** vt = *(void***)ctrl.ptr;
        void* result = ((void* (__fastcall *)(void*, const void*))vt[3])(ctrl.ptr, IMovementSetGoal_TypeString);
        if (result)
        {
            void** rvt = *(void***)result;
            ret = ((bool (__fastcall *)(void*, void*))rvt[1])(result, &request);
        }
    }
    return ret;
}
}   // namespace f4m_140f21870

// @f4 0x140f21910
// ActorMover::BuildRequest   actormover.cpp:972
namespace f4m_140f21920 {
struct Localm38;

struct Localm38
{
	char pad00[0x30];
};

extern unsigned __int64 DAT_1458cd038;
void Pathing_MakePathingLocation(unsigned __int64, void*, unsigned __int64, unsigned __int64, unsigned __int64);
void ActorMover_BuildRequest(unsigned __int64, unsigned __int64, void*, float, unsigned __int64, unsigned char);
void BSPathingLocation_dtor(void*);

void ActorMover_BuildRequest_2(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4, float afArg5, unsigned __int64 auiArg6)
{
	Localm38 kLocalm38;
	Pathing_MakePathingLocation(DAT_1458cd038, &kLocalm38, auiArg2, auiArg3, auiArg4);
	ActorMover_BuildRequest(auiArg0, auiArg1, &kLocalm38, afArg5, auiArg6, 0);
	BSPathingLocation_dtor(&kLocalm38);
}
}   // namespace f4m_140f21920

// @f4 0x140f22c60
// <lambda_f44117b8b2a3616d8b04b29714e68a7d>::operator()   aiprocess.h:1380
namespace f4m_140f22c70 {
void BSTArray_Add(void *object);

int lambda_f44117b8_op_call(void *object) {
  BSTArray_Add(*reinterpret_cast<void **>(object));
  return 1;
}
}   // namespace f4m_140f22c70

// @f4 0x140f22c90
// <lambda_406d4f93741f09f59de74a1e0c6f3840>::operator()   aiprocess.h:1395
namespace f4m_140f22ca0 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_406d4f93_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_140f22ca0

// @f4 0x140f22cc0
// <lambda_d42345d7a2560e1ac9b7fa1f3e973b8f>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140f22cd0 {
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
bool lambda_d42345d7_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_2((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140f22cd0

// @f4 0x140f22d40
// <lambda_88cab72873610bdb65b7a3f611551ce2>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140f22d50 {
struct Manager140f22d50 {
    char pad000[0x200];
    char handles[8];  // 200
};
extern Manager140f22d50* DAT_1438ccfd0;
// Register (id, object) in the manager's handle table.
void BSResource_Streamer_RescheduleEntry_3(void* handles, void* object, uint32_t id);

// Visitor: register each object under the visitor's id; always continue (returns 0 = keep going).
struct Visitor140f22d50 {
    uint32_t id;

    bool lambda_88cab728_op_call(void* const* object);
};

bool Visitor140f22d50::lambda_88cab728_op_call(void* const* object)
{
    if (*object != NULL)
    {
        BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0->handles, *object, id);
    }
    return false;
}
}   // namespace f4m_140f22d50

// @f4 0x140f22dd0
// <lambda_24e49ca539e01d47297cd207354a88ba>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140f22de0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_24e49ca5_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140f22de0

// @f4 0x140f22df0
// <lambda_24e49ca539e01d47297cd207354a88ba>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140f22e00 {
// Callee declarations
extern void __fastcall BSResource_EntryDB_Force(void* a1, void* a2);
extern void* DAT_1438ccfd8;

// Lambda helper: forces the handle through the global singleton, always succeeds // src: PDB 1.10.155
char __cdecl lambda_24e49ca5(void* aHandle) {
    BSResource_EntryDB_Force(DAT_1438ccfd8, aHandle);
    return 1;
}
}   // namespace f4m_140f22e00

// @f4 0x140f22e40
// <lambda_d7ad0377756a91a7a8c24900977bf5a2>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140f22e50 {
// Singleton holding the animation entry database; the entry database base is at +0x100.
extern unsigned __int64 DAT_1438ccfd0;

// Ctrl is a volatile atomic word in the resource entry.
struct AnimationDBCtrl
{
	volatile unsigned int Value;
};

struct AnimationDBEntry
{
	char NameID[0xc];
	AnimationDBCtrl Ctrl;
};

// BSResource::EntryDBBase<BShkbHkxDB::DBTraits>::ForceLoadEntry // src: PDB 1.10.155
extern void BSResource_EntryDBBase_ForceLoadEntry_2(void *aDBBase, AnimationDBEntry *aEntry);

// <lambda_d7ad0377756a91a7a8c24900977bf5a2>::operator() // src: PDB 1.10.155
bool lambda_d7ad0377_op_call(void *aHandle, AnimationDBEntry **aEntries)
{
	AnimationDBEntry *entry = *aEntries;
	unsigned __int64 instance = DAT_1438ccfd0;

	unsigned int state = entry->Ctrl.Value & 0x70000000u;
	state += 0xF0000000u;
	if ((state & 0xEFFFFFFFu) == 0)
	{
		BSResource_EntryDBBase_ForceLoadEntry_2((void *)(instance + 0x100), entry);
		(void)entry->Ctrl.Value;
	}
	return true;
}
}   // namespace f4m_140f22e50

// @f4 0x140f22e90
// <lambda_d7ad0377756a91a7a8c24900977bf5a2>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140f22ea0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_d7ad0377(ManagedObject* const& object)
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
}   // namespace f4m_140f22ea0

// @f4 0x140f22f30
// <lambda_a9ee9c3b6211d81163bec56205c93682>::operator()   aiprocess.h:1441
namespace f4m_140f22f40 {
struct EntryFilter140f22f40 { const uint8_t* acceptedType; void** receiver; };
void BSTArray_Add(void* receiver, const void* const* entry);

int lambda_a9ee9c3b_op_call(const EntryFilter140f22f40* self, const void* const* entry)
{
    const void* incoming = *entry;
    uint8_t expected = *self->acceptedType;
    uint8_t actual = static_cast<const uint8_t*>(incoming)[0x1a];
    if (actual == expected) {
        BSTArray_Add(*self->receiver, entry);
    }
    return 1;
}
}   // namespace f4m_140f22f40

// @f4 0x140f22f70
// <lambda_c46ea8251b4eda552ce3e890e840ca8e>::operator()   aiprocess.h:1453
namespace f4m_140f22f80 {
void BSTArray_Add_2(void* apArg1);

int lambda_c46ea825_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_140f22f80

// @f4 0x140f22fb0
// <lambda_d5ae83816531bd440b66a94e03479342>::operator()   aiprocess.h:1441
namespace f4m_140f22fc0 {
struct Form_140f22fc0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140f22fc0
{
    void* unk00;
};

void BSTArray_Add_2(void* collector, Form_140f22fc0** form);

struct Functor_140f22fc0
{
    const uint8_t* formType;
    Collector_140f22fc0** collector;

    uint32_t operator()(Form_140f22fc0** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_Add_2((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_d5ae8381_op_call(Functor_140f22fc0* self, Form_140f22fc0** form)
{
    return (*self)(form);
}
}   // namespace f4m_140f22fc0

// @f4 0x140f23060
// BSTSmartPointer<BSPathingRequest,BSTSmartPointerIntrusiveRefCount>::operator=<PathingRequestFly>   bstsmartpointer.h:224
namespace f4m_140f23070 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	long iRefCount;
};

RefCounted** BSTSmartPointer_op_assign(RefCounted** apThis, RefCounted* const* apOther)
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
}   // namespace f4m_140f23070

// @f4 0x140f230a0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,IBSTCreator<IMovementParameters> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsi   bstscattertable.h:962
namespace f4m_140f230b0 {
typedef void (*VisitFn)(void* key, void* val);

void BSTScatterTableBase_KillTable(void* self, VisitFn fn, bool resetCount)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint8_t* entries = *reinterpret_cast<uint8_t**>(base + 0x618);
    if (entries != nullptr) {
        uint32_t cap = *reinterpret_cast<uint32_t*>(base + 0x4);
        while (cap != 0) {
            --cap;
            if (*reinterpret_cast<void**>(entries + 0x10) != nullptr) {
                fn(entries, entries + 0x8);
                *reinterpret_cast<void**>(entries + 0x10) = nullptr;
            }
            entries += 0x18;
        }
        if (resetCount) {
            *reinterpret_cast<uint32_t*>(base + 0x4) = 0;
            *reinterpret_cast<void**>(base + 0x618) = nullptr;
        }
    } else {
        *reinterpret_cast<uint32_t*>(base + 0x4) = 0;
    }
    uint32_t cap = *reinterpret_cast<uint32_t*>(base + 0x4);
    *reinterpret_cast<uint32_t*>(base + 0x8) = cap;
    *reinterpret_cast<uint32_t*>(base + 0xc) = cap;
}
}   // namespace f4m_140f230b0

// @f4 0x140f23130
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IBSTCreator<IMovementParameters> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<un   bstscattertable.h:438
namespace f4m_140f23140 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_140f23140

// @f4 0x140f232a0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,IBSTCreator<IMovementParameters> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsi   bstscattertable.h:1058
namespace f4m_140f232b0 {
void BSCRC32_GenerateCRC(unsigned int* hash, unsigned int key, unsigned int seed);
bool BSTScatterTableKernel_SetAt(char* map, void* entries, unsigned int hash, unsigned int* key, void* value, bool* inserted);
void BSTScatterTableBase_Rehash(char* map);

// Inserts a key/value pair into the hash map, growing the table until the
// insert succeeds.
void BSTScatterTableBase_SetAtImpl(char* map, unsigned int* key, void* value, bool* inserted)
{
    unsigned int hashOut;
    BSCRC32_GenerateCRC(&hashOut, *key, 0);
    const unsigned int hash = hashOut;
    while (!BSTScatterTableKernel_SetAt(map, *(void**)(map + 0x618), hash, key, value, inserted))
    {
        BSTScatterTableBase_Rehash(map);
    }
}
}   // namespace f4m_140f232b0

// @f4 0x140f23340
// AutoRegisterCreator<MovementParameters,BSTSmartPointerPathingFactoryManager<IMovementParameters,64> >::AutoRegisterCreator<MovementParameters,BSTSmartPointerPathingFactoryManager<IMovementParameters,6   bstcreatefactory.h:124
namespace f4m_140f23350 {
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class IMovementParameters;
class MovementParameters;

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
    bool BSTScatterTableBase_SetAtImpl_2(uint32_t& key, IBSTCreator<IMovementParameters>*& creator);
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
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementParameters, IMovementParameters >, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64 > > : public BSTDerivedCreator<MovementParameters, IMovementParameters > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<IMovementParameters>* creator = this;
        BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl_2(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<MovementParameters, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementParameters, IMovementParameters >, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementParameters, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementParameters, IMovementParameters >, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64 > >(key)
{
}
}   // namespace f4m_140f23350

// @f4 0x140f23390
// AutoRegisterCreator<MovementParametersFixed,BSTSmartPointerPathingFactoryManager<IMovementParameters,64> >::AutoRegisterCreator<MovementParametersFixed,BSTSmartPointerPathingFactoryManager<IMovementPa   bstcreatefactory.h:124
namespace f4m_140f233a0 {
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class IMovementParameters;
class MovementParametersFixed;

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
    bool BSTScatterTableBase_SetAtImpl_2(uint32_t& key, IBSTCreator<IMovementParameters>*& creator);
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
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementParametersFixed, IMovementParameters >, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64 > > : public BSTDerivedCreator<MovementParametersFixed, IMovementParameters > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<IMovementParameters>* creator = this;
        BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl_2(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<MovementParametersFixed, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementParametersFixed, IMovementParameters >, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementParametersFixed, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementParametersFixed, IMovementParameters >, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64 > >(key)
{
}
}   // namespace f4m_140f233a0

// @f4 0x140f233e0
// AutoRegisterFactory<BSTDerivedCreator<MovementParameters,IMovementParameters>,BSTSmartPointerPathingFactoryManager<IMovementParameters,64> >::AutoRegisterFactory<BSTDerivedCreator<MovementParameters,I   bstfactory.h:205
namespace f4m_140f233f0 {
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class IMovementParameters;
class MovementParameters;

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
    bool BSTScatterTableBase_SetAtImpl_2(uint32_t& key, IBSTCreator<IMovementParameters>*& creator);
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
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<MovementParameters, IMovementParameters >, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<IMovementParameters>* creator = this;
    BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl_2(key, creator);
}
}   // namespace f4m_140f233f0

// @f4 0x140f23430
// AutoRegisterFactory<BSTDerivedCreator<MovementParametersFixed,IMovementParameters>,BSTSmartPointerPathingFactoryManager<IMovementParameters,64> >::AutoRegisterFactory<BSTDerivedCreator<MovementParamet   bstfactory.h:205
namespace f4m_140f23440 {
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class IMovementParameters;
class MovementParametersFixed;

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
    bool BSTScatterTableBase_SetAtImpl_2(uint32_t& key, IBSTCreator<IMovementParameters>*& creator);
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
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<MovementParametersFixed, IMovementParameters >, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<IMovementParameters>* creator = this;
    BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl_2(key, creator);
}
}   // namespace f4m_140f23440

// @f4 0x140f23480
// AutoRegisterSmartPtrDerivedPathingType<MovementParameters,IMovementParameters,64>::AutoRegisterSmartPtrDerivedPathingType<MovementParameters,IMovementParameters,64>   bstpathingfactory.h:127
namespace f4m_140f23490 {
extern const uint8_t DAT_142d47090;
extern const uint8_t DAT_142d470d0;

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

FactoryInstance* BSTSingletonImplicit_QInstance();
void BSCRC32_GenerateCRC(uint32_t* result, uint32_t id, int flags);
bool BSTScatterTableKernel_SetAt(FactoryManager* manager, void* registry, uint32_t hash, uint32_t* key,
                   Factory** owner, bool* inserted);
void BSTScatterTableBase_Rehash(FactoryManager* manager);

// Registers the factory with the factory manager, retrying until the registration is accepted.
Factory* AutoRegisterSmartPtrDerivedPathingType_ctor(Factory* factory, uint32_t id)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = id;
    factory->vtable = &DAT_142d47090;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance()->manager;
    BSCRC32_GenerateCRC(&hash, key, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt(manager, manager->registry, bucket, &id, &owner, &inserted)) {
        BSTScatterTableBase_Rehash(manager);
    }
    factory->vtable = &DAT_142d470d0;
    return factory;
}
}   // namespace f4m_140f23490

// @f4 0x140f23540
// AutoRegisterSmartPtrDerivedPathingType<MovementParametersFixed,IMovementParameters,64>::AutoRegisterSmartPtrDerivedPathingType<MovementParametersFixed,IMovementParameters,64>   bstpathingfactory.h:127
namespace f4m_140f23550 {
extern const uint8_t DAT_142d47110;
extern const uint8_t DAT_142d47150;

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

FactoryInstance* BSTSingletonImplicit_QInstance();
void BSCRC32_GenerateCRC(uint32_t* result, uint32_t id, int flags);
bool BSTScatterTableKernel_SetAt(FactoryManager* manager, void* registry, uint32_t hash, uint32_t* key,
                   Factory** owner, bool* inserted);
void BSTScatterTableBase_Rehash(FactoryManager* manager);

// Registers the factory with the factory manager, retrying until the registration is accepted.
Factory* AutoRegisterSmartPtrDerivedPathingType_ctor_2(Factory* factory, uint32_t id)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = id;
    factory->vtable = &DAT_142d47110;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance()->manager;
    BSCRC32_GenerateCRC(&hash, key, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt(manager, manager->registry, bucket, &id, &owner, &inserted)) {
        BSTScatterTableBase_Rehash(manager);
    }
    factory->vtable = &DAT_142d47150;
    return factory;
}
}   // namespace f4m_140f23550

// @f4 0x140f23840
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,IBSTCreator<IMovementParameters> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsi   bstscattertable.h:1024
namespace f4m_140f23850 {
struct HashEntry {
    uint64_t key;      // 00
    uint64_t value;    // 08
    HashEntry* next;   // 10

    void BSTScatterTableKernel_NoOpFunctor(uint64_t* item);
};

struct StaticHashTable {
    uint32_t unk00;
    uint32_t capacity;     // 04
    uint32_t free;         // 08
    uint32_t good;         // 0C
    const void* sentinel;  // 10
    HashEntry buffer[64];  // 18
    HashEntry* entries;    // 618

    void BSTScatterTableBase_dtor();
};

// Destroys every occupied entry, releases the entry block and resets the counters.
void StaticHashTable::BSTScatterTableBase_dtor()
{
    HashEntry* entry = entries;
    if (entry) {
        uint32_t remaining = capacity;
        while (remaining) {
            --remaining;
            if (entry->next) {
                entry->BSTScatterTableKernel_NoOpFunctor(&entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        capacity = 0;
        free = 0;
        entries = 0;
    } else {
        capacity = 0;
        free = 0;
    }
    good = 0;
}
}   // namespace f4m_140f23850

// @f4 0x140f23980
// AutoRegisterCreator<MovementParameters,BSTSmartPointerPathingFactoryManager<IMovementParameters,64> >::`scalar deleting destructor'
namespace f4m_140f23990 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class IMovementParameters;

class MovementParameters;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, int T1> class BSTSmartPointerPathingFactoryManager;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VIMovementParameters@@@@)
template <>
struct IBSTCreator<IMovementParameters> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementParameters@@VIMovementParameters@@@@)
template <>
struct BSTDerivedCreator<MovementParameters, IMovementParameters> : public IBSTCreator<IMovementParameters> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VMovementParameters@@VIMovementParameters@@@@V?$BSTSmartPointerPathingFactoryManager@VIMovementParameters@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementParameters, IMovementParameters>, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>> : public BSTDerivedCreator<MovementParameters, IMovementParameters> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VMovementParameters@@V?$BSTSmartPointerPathingFactoryManager@VIMovementParameters@@$0EA@@@@@)
template <>
struct AutoRegisterCreator<MovementParameters, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>> : public AutoRegisterFactory<BSTDerivedCreator<MovementParameters, IMovementParameters>, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<MovementParameters, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<MovementParameters, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<MovementParameters, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f23990

// @f4 0x140f239d0
// AutoRegisterCreator<MovementParametersFixed,BSTSmartPointerPathingFactoryManager<IMovementParameters,64> >::`scalar deleting destructor'
namespace f4m_140f239e0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class IMovementParameters;

class MovementParametersFixed;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, int T1> class BSTSmartPointerPathingFactoryManager;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VIMovementParameters@@@@)
template <>
struct IBSTCreator<IMovementParameters> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementParametersFixed@@VIMovementParameters@@@@)
template <>
struct BSTDerivedCreator<MovementParametersFixed, IMovementParameters> : public IBSTCreator<IMovementParameters> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VMovementParametersFixed@@VIMovementParameters@@@@V?$BSTSmartPointerPathingFactoryManager@VIMovementParameters@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementParametersFixed, IMovementParameters>, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>> : public BSTDerivedCreator<MovementParametersFixed, IMovementParameters> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VMovementParametersFixed@@V?$BSTSmartPointerPathingFactoryManager@VIMovementParameters@@$0EA@@@@@)
template <>
struct AutoRegisterCreator<MovementParametersFixed, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>> : public AutoRegisterFactory<BSTDerivedCreator<MovementParametersFixed, IMovementParameters>, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<MovementParametersFixed, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<MovementParametersFixed, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<MovementParametersFixed, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f239e0

// @f4 0x140f23a20
// AutoRegisterFactory<BSTDerivedCreator<MovementParameters,IMovementParameters>,BSTSmartPointerPathingFactoryManager<IMovementParameters,64> >::`scalar deleting destructor'
namespace f4m_140f23a30 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class IMovementParameters;

class MovementParameters;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, int T1> class BSTSmartPointerPathingFactoryManager;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VIMovementParameters@@@@)
template <>
struct IBSTCreator<IMovementParameters> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementParameters@@VIMovementParameters@@@@)
template <>
struct BSTDerivedCreator<MovementParameters, IMovementParameters> : public IBSTCreator<IMovementParameters> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VMovementParameters@@VIMovementParameters@@@@V?$BSTSmartPointerPathingFactoryManager@VIMovementParameters@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementParameters, IMovementParameters>, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>> : public BSTDerivedCreator<MovementParameters, IMovementParameters> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<MovementParameters, IMovementParameters>, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<MovementParameters, IMovementParameters>, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<MovementParameters, IMovementParameters>, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f23a30

// @f4 0x140f23a70
// AutoRegisterFactory<BSTDerivedCreator<MovementParametersFixed,IMovementParameters>,BSTSmartPointerPathingFactoryManager<IMovementParameters,64> >::`scalar deleting destructor'
namespace f4m_140f23a80 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class IMovementParameters;

class MovementParametersFixed;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, int T1> class BSTSmartPointerPathingFactoryManager;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VIMovementParameters@@@@)
template <>
struct IBSTCreator<IMovementParameters> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementParametersFixed@@VIMovementParameters@@@@)
template <>
struct BSTDerivedCreator<MovementParametersFixed, IMovementParameters> : public IBSTCreator<IMovementParameters> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VMovementParametersFixed@@VIMovementParameters@@@@V?$BSTSmartPointerPathingFactoryManager@VIMovementParameters@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementParametersFixed, IMovementParameters>, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>> : public BSTDerivedCreator<MovementParametersFixed, IMovementParameters> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<MovementParametersFixed, IMovementParameters>, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<MovementParametersFixed, IMovementParameters>, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<MovementParametersFixed, IMovementParameters>, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f23a80

// @f4 0x140f23ac0
// AutoRegisterSmartPtrDerivedPathingType<MovementParameters,IMovementParameters,64>::`scalar deleting destructor'
namespace f4m_140f23ad0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class IMovementParameters;

class MovementParameters;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class T0, class T1, int T2> struct AutoRegisterSmartPtrDerivedPathingType;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, int T1> class BSTSmartPointerPathingFactoryManager;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VIMovementParameters@@@@)
template <>
struct IBSTCreator<IMovementParameters> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementParameters@@VIMovementParameters@@@@)
template <>
struct BSTDerivedCreator<MovementParameters, IMovementParameters> : public IBSTCreator<IMovementParameters> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VMovementParameters@@VIMovementParameters@@@@V?$BSTSmartPointerPathingFactoryManager@VIMovementParameters@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementParameters, IMovementParameters>, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>> : public BSTDerivedCreator<MovementParameters, IMovementParameters> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VMovementParameters@@V?$BSTSmartPointerPathingFactoryManager@VIMovementParameters@@$0EA@@@@@)
template <>
struct AutoRegisterCreator<MovementParameters, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>> : public AutoRegisterFactory<BSTDerivedCreator<MovementParameters, IMovementParameters>, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AU?$AutoRegisterSmartPtrDerivedPathingType@VMovementParameters@@VIMovementParameters@@$0EA@@@)
template <>
struct AutoRegisterSmartPtrDerivedPathingType<MovementParameters, IMovementParameters, 64> : public AutoRegisterCreator<MovementParameters, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>> {
public:
    virtual ~AutoRegisterSmartPtrDerivedPathingType() {}
};

// src: RTTI (slot 0 of AutoRegisterSmartPtrDerivedPathingType<MovementParameters, IMovementParameters, 64>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterSmartPtrDerivedPathingType<MovementParameters, IMovementParameters, 64>* object, unsigned int flags)
{
    object->AutoRegisterSmartPtrDerivedPathingType<MovementParameters, IMovementParameters, 64>::~AutoRegisterSmartPtrDerivedPathingType();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f23ad0

// @f4 0x140f23b10
// AutoRegisterSmartPtrDerivedPathingType<MovementParametersFixed,IMovementParameters,64>::`scalar deleting destructor'
namespace f4m_140f23b20 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class IMovementParameters;

class MovementParametersFixed;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class T0, class T1, int T2> struct AutoRegisterSmartPtrDerivedPathingType;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, int T1> class BSTSmartPointerPathingFactoryManager;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VIMovementParameters@@@@)
template <>
struct IBSTCreator<IMovementParameters> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementParametersFixed@@VIMovementParameters@@@@)
template <>
struct BSTDerivedCreator<MovementParametersFixed, IMovementParameters> : public IBSTCreator<IMovementParameters> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VMovementParametersFixed@@VIMovementParameters@@@@V?$BSTSmartPointerPathingFactoryManager@VIMovementParameters@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementParametersFixed, IMovementParameters>, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>> : public BSTDerivedCreator<MovementParametersFixed, IMovementParameters> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VMovementParametersFixed@@V?$BSTSmartPointerPathingFactoryManager@VIMovementParameters@@$0EA@@@@@)
template <>
struct AutoRegisterCreator<MovementParametersFixed, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>> : public AutoRegisterFactory<BSTDerivedCreator<MovementParametersFixed, IMovementParameters>, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AU?$AutoRegisterSmartPtrDerivedPathingType@VMovementParametersFixed@@VIMovementParameters@@$0EA@@@)
template <>
struct AutoRegisterSmartPtrDerivedPathingType<MovementParametersFixed, IMovementParameters, 64> : public AutoRegisterCreator<MovementParametersFixed, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>> {
public:
    virtual ~AutoRegisterSmartPtrDerivedPathingType() {}
};

// src: RTTI (slot 0 of AutoRegisterSmartPtrDerivedPathingType<MovementParametersFixed, IMovementParameters, 64>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterSmartPtrDerivedPathingType<MovementParametersFixed, IMovementParameters, 64>* object, unsigned int flags)
{
    object->AutoRegisterSmartPtrDerivedPathingType<MovementParametersFixed, IMovementParameters, 64>::~AutoRegisterSmartPtrDerivedPathingType();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f23b20

// @f4 0x140f23b60
// BSTDerivedCreator<MovementParameters,IMovementParameters>::`scalar deleting destructor'
namespace f4m_140f23b70 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class IMovementParameters;

class MovementParameters;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VIMovementParameters@@@@)
template <>
struct IBSTCreator<IMovementParameters> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementParameters@@VIMovementParameters@@@@)
template <>
struct BSTDerivedCreator<MovementParameters, IMovementParameters> : public IBSTCreator<IMovementParameters> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<MovementParameters, IMovementParameters>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<MovementParameters, IMovementParameters>* object, unsigned int flags)
{
    object->BSTDerivedCreator<MovementParameters, IMovementParameters>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f23b70

// @f4 0x140f23bb0
// BSTDerivedCreator<MovementParametersFixed,IMovementParameters>::`scalar deleting destructor'
namespace f4m_140f23bc0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class IMovementParameters;

class MovementParametersFixed;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VIMovementParameters@@@@)
template <>
struct IBSTCreator<IMovementParameters> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementParametersFixed@@VIMovementParameters@@@@)
template <>
struct BSTDerivedCreator<MovementParametersFixed, IMovementParameters> : public IBSTCreator<IMovementParameters> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<MovementParametersFixed, IMovementParameters>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<MovementParametersFixed, IMovementParameters>* object, unsigned int flags)
{
    object->BSTDerivedCreator<MovementParametersFixed, IMovementParameters>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f23bc0

// @f4 0x140f23c00
// BSTScatterTableEntry<unsigned int,IBSTCreator<IMovementParameters> const *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140f23c10 {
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
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140f23c10

// @f4 0x140f23c50
// IBSTCreator<IMovementParameters>::`scalar deleting destructor'
namespace f4m_140f23c60 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class IMovementParameters;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VIMovementParameters@@@@)
template <>
struct IBSTCreator<IMovementParameters> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (slot 0 of IBSTCreator<IMovementParameters>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(IBSTCreator<IMovementParameters>* object, unsigned int flags)
{
    object->IBSTCreator<IMovementParameters>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f23c60

// @f4 0x140f23ca0
// ActorMover::`scalar deleting destructor'
namespace f4m_140f23cb0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVActorMover@@)
class ActorMover {
public:
    virtual ~ActorMover() {}

    void* ScalarDeletingDestructor(unsigned int flags);
};

// src: RTTI (slot 0 of ActorMover's vtable: its scalar deleting destructor, written out). Runs the destructor chain,
// which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ActorMover::ScalarDeletingDestructor(unsigned int flags)
{
    this->ActorMover::~ActorMover();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_140f23cb0

// @f4 0x140f23d20
// BSTDerivedCreator<MovementParameters,IMovementParameters>::Create   bstcreatefactory.h:110
namespace f4m_140f23d30 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Makes objects of a class derived from Base.  src: modding community (Buffout 4 PDB)
template <class T, class Base>
struct BSTDerivedCreator {
    Base* Create();
};

// The settings of a moving actor.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class IMovementParameters {
public:
    IMovementParameters() : refCount(0) {}
    virtual ~IMovementParameters();

    uint32_t refCount;
};

// A speed that starts unset (-1).  src: reasoned
struct Speed {
    Speed() : value(-1.0f) {}

    float value;
};

// How fast an actor moves and turns.  src: RTTI (vtable name); layout src: reasoned
class MovementParameters : public IMovementParameters {
public:
    MovementParameters()
    {
    }
    ~MovementParameters();

    Speed walkSpeed;
    Speed runSpeed;
    Speed rotateSpeed;
    Speed rotateRunSpeed;
    Speed acceleration;
    Speed deceleration;
    Speed turnSpeed;
};

// Allocates and constructs a new MovementParameters.  src: modding community (Buffout 4 PDB)
template <>
IMovementParameters* BSTDerivedCreator<MovementParameters, IMovementParameters>::Create()
{
    void* memory = GetMemoryManager().MemoryManager_Allocate(0x30, 0, false);  // sizeof(MovementParameters)
    return memory ? new (memory) MovementParameters : 0;
}
}   // namespace f4m_140f23d30

// @f4 0x140f23db0
// BSTDerivedCreator<MovementParametersFixed,IMovementParameters>::Create   bstcreatefactory.h:110
namespace f4m_140f23dc0 {
class MemoryManager;
class MovementParametersFixed;
class IMovementParameters;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern MovementParametersFixed* MovementParametersFixed_ctor(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<MovementParametersFixed, IMovementParameters> {
public:
    virtual ~BSTDerivedCreator();
    virtual MovementParametersFixed* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
MovementParametersFixed* BSTDerivedCreator<MovementParametersFixed, IMovementParameters>::Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x30;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return MovementParametersFixed_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_140f23dc0

// @f4 0x140f23e10
// BSTDerivedCreator<MovementParameters,IMovementParameters>::Destroy   bstcreatefactory.h:111
namespace f4m_140f23e20 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MovementParameters;

template <class TDerived, class TBase> struct BSTDerivedCreator;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AVIMovementParameters@@)
class IMovementParameters : public BSIntrusiveRefCounted {
public:
    virtual ~IMovementParameters() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<MovementParameters, IMovementParameters>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<MovementParameters, IMovementParameters>* creator, IMovementParameters* object)
{
    delete object;
}
}   // namespace f4m_140f23e20

// @f4 0x140f23e30
// BSTDerivedCreator<MovementParametersFixed,IMovementParameters>::Destroy   bstcreatefactory.h:111
namespace f4m_140f23e40 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MovementParametersFixed;

template <class TDerived, class TBase> struct BSTDerivedCreator;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AVIMovementParameters@@)
class IMovementParameters : public BSIntrusiveRefCounted {
public:
    virtual ~IMovementParameters() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<MovementParametersFixed, IMovementParameters>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<MovementParametersFixed, IMovementParameters>* creator, IMovementParameters* object)
{
    delete object;
}
}   // namespace f4m_140f23e40

// @f4 0x140f23e50
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IBSTCreator<IMovementParameters> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<un   bstscattertable.h:211
namespace f4m_140f23e60 {
struct Self140f23e60 {
    void* f0;
    void* f1;
    void* value;
};

void BSTScatterTableKernel_DestructEntry(Self140f23e60* self)
{
    self->value = nullptr;
}
}   // namespace f4m_140f23e60

// @f4 0x140f23e60
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IBSTCreator<IMovementParameters> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<un   bstscattertable.h:236
namespace f4m_140f23e70 {
// BSTScatterTableEntry<uint, IBSTCreator<IMovementParameters>*>: one slot of the hash table.
struct UintIBSTCreatorIMovementParametersEntry {
    uint32_t key;
    void* value;
    UintIBSTCreatorIMovementParametersEntry* next;
};

// BSTScatterTableKernel for keys uint and values IBSTCreator<IMovementParameters>*: the counts of a hash table.
struct UintIBSTCreatorIMovementParametersEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintIBSTCreatorIMovementParametersEntry* GetNewEntry(UintIBSTCreatorIMovementParametersEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintIBSTCreatorIMovementParametersEntry* UintIBSTCreatorIMovementParametersEntryKernel::GetNewEntry(UintIBSTCreatorIMovementParametersEntry* entries)
{
    UintIBSTCreatorIMovementParametersEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_140f23e70

// @f4 0x140f23f20
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IBSTCreator<IMovementParameters> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<un   bstscattertable.h:148
namespace f4m_140f23f30 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_140f23f30

// @f4 0x140f23f30
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<IMovementParameters>,64,BSTSingletonImplicit> >::QInstance   bstsingleton.h:412
namespace f4m_140f23f40 {
// src: PC_PDB_2019 0x140f23f40
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<IMovementParameters>,64,BSTSingletonImplicit> >::QInstance
// (Game/AI/Movement/ActorMover.cpp): waits on the init barrier, constructs the movement-parameters factory map once and
// returns it.

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class IMovementParameters;

// src: PC_PDB_2019 (IBSTCreator<T>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const = 0;
};

// src: PC_PDB_2019 (BSTScatterTableEntry<Key, const Creator*>)
template <class Key, class Creator>
struct FactoryMapEntry
{
    Key key;                            // 00
    const Creator* value;               // 08
    FactoryMapEntry* next;              // 10
};

// The scatter tables' shared end-of-chain sentinel ("deadbeef").
extern char DAT_143797f50;

// src: PC_PDB_2019 (BSTFactoryManager: a BSTStaticHashMap<Key, const Creator*, N>, reduced)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    typedef FactoryMapEntry<Key, Creator> Entry;

    BSTFactoryManager() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((Entry*)&DAT_143797f50), pEntries(0) {}
    ~BSTFactoryManager();

    uint64_t uiHashPad;                 // 00
    uint32_t uiPad08;                   // 08
    uint32_t uiCapacity;                // 0c
    uint32_t uiFree;                    // 10
    uint32_t uiGood;                    // 14
    Entry* pSentinel;                   // 18
    Entry staticEntries[N];             // 20
    Entry* pEntries;                    // 620 (N = 64)
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef BSTFactoryManager<unsigned int, IBSTCreator<IMovementParameters>, 64, BSTSingletonImplicit> MovementParametersFactory;

extern unsigned int DAT_145ad28f0;
extern uint32_t DAT_145ad2f28;
extern MovementParametersFactory DAT_145ad2900;
void QInstance_10_destroy_instance();

template <>
MovementParametersFactory& BSTSingletonImplicit<MovementParametersFactory>::QInstance()
{
    struct SpinCounter { unsigned int uiCount; };
    unsigned int uiBarrier = DAT_145ad28f0;
    if (uiBarrier != 2)
    {
        uiBarrier = (unsigned int)_InterlockedCompareExchange((long*)&DAT_145ad28f0, 1, 0);
        if (uiBarrier == 1)
        {
            SpinCounter spin = { 0 };
            do
            {
                if (spin.uiCount < 10000)
                {
                    ++spin.uiCount;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
                uiBarrier = DAT_145ad28f0;
            } while (uiBarrier == 1);
        }
    }

    if (!(DAT_145ad2f28 & 1))
    {
        DAT_145ad2f28 |= 1;
        new (&DAT_145ad2900) MovementParametersFactory;
        atexit(QInstance_10_destroy_instance);
    }

    if (uiBarrier == 0)
    {
        _mm_mfence();
        DAT_145ad28f0 = 2;
    }
    return DAT_145ad2900;
}
}   // namespace f4m_140f23f40

// @f4 0x140f24060
// BSTFactoryManager<unsigned int,IBSTCreator<IMovementParameters>,64,BSTSingletonImplicit>::RegisterFactory   bstfactory.h:100
namespace f4m_140f24070 {
struct Arg;

// An object with a member at +0x08.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[8];
    Member member;

    bool BSTFactoryManager_RegisterFactory(Arg* first, Arg* second);
};

void BSTScatterTableBase_SetAtImpl_2(Member* member, Arg* first, Arg** second);

// Hands both arguments to the member; always succeeds.
bool Holder::BSTFactoryManager_RegisterFactory(Arg* first, Arg* second)
{
    BSTScatterTableBase_SetAtImpl_2(&member, first, &second);
    return true;
}
}   // namespace f4m_140f24070

// @f4 0x140f24080
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,IBSTCreator<IMovementParameters> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsi   bstscattertable.h:916
namespace f4m_140f24090 {
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);
extern void BSTScatterTableKernel_SetAt_2(void* table, void* entries, uint32_t hash, void* entry);

void BSTScatterTableBase_Rehash(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t oldCap = *reinterpret_cast<uint32_t*>(base + 0x4);
    uint8_t* oldEntries = *reinterpret_cast<uint8_t**>(base + 0x618);
    uint32_t newCap = (oldCap != 0) ? (oldCap * 2) : 0x40;
    uint8_t* newEntries = base + 0x18;
    *reinterpret_cast<uint32_t*>(base + 0x4) = newCap;
    *reinterpret_cast<uint32_t*>(base + 0x8) = newCap;
    *reinterpret_cast<uint8_t**>(base + 0x618) = newEntries;
    *reinterpret_cast<uint32_t*>(base + 0xc) = newCap;
    if (newEntries != nullptr && newCap != 0) {
        uint8_t* p = newEntries + 0x10;
        uint32_t n = newCap;
        do {
            *reinterpret_cast<void**>(p) = nullptr;
            p += 0x18;
            --n;
        } while (n != 0);
    }
    if (oldEntries != nullptr && oldCap != 0) {
        uint32_t n = oldCap;
        do {
            --n;
            if (*reinterpret_cast<void**>(oldEntries + 0x10) != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, *reinterpret_cast<uint32_t*>(oldEntries), 0);
                BSTScatterTableKernel_SetAt_2(self, *reinterpret_cast<void**>(base + 0x618), hash, oldEntries);
            }
            oldEntries += 0x18;
        } while (n != 0);
    }
}
}   // namespace f4m_140f24090

// @f4 0x140f24160
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IBSTCreator<IMovementParameters> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<un   bstscattertable.h:370
namespace f4m_140f24170 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_2(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_140f24170

// @f4 0x140f242b0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,IBSTCreator<IMovementParameters> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsi   bstscattertable.h:1077
namespace f4m_140f242c0 {
void BSCRC32_GenerateCRC(uint32_t* a_hash, uint32_t a_value, uint32_t a_seed);
bool BSTScatterTableKernel_SetAt(char* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, void* a_value, bool* a_inserted);
void BSTScatterTableBase_Rehash(char* a_map);

// Inserts a key/value pair into the hash map, growing the table until the
// insert succeeds.
void BSTScatterTableBase_SetAtImpl_2(char* a_map, const uint32_t* a_key, void* a_value)
{
	uint32_t hashOut;
	BSCRC32_GenerateCRC(&hashOut, *a_key, 0);
	const uint32_t hash = hashOut;
	bool inserted;
	while (!BSTScatterTableKernel_SetAt(a_map, *reinterpret_cast<void**>(a_map + 0x618), hash, a_key, a_value, &inserted)) {
		BSTScatterTableBase_Rehash(a_map);
	}
}
}   // namespace f4m_140f242c0

// @f4 0x142aadfe0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142aadff0 {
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
}   // namespace f4m_142aadff0

// @f4 0x142aae010
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142aae020 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142aae020

// @f4 0x142aae020
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142aae030 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142aae030

// @f4 0x142aae030
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142aae040 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142aae040

// @f4 0x142aae040
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142aae050 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142aae050

// @f4 0x142aae050
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142aae060 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_4();

void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142aae060

// @f4 0x142aae060
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142aae070 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142aae070

// @f4 0x142aae080
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142aae090 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142aae090

// @f4 0x142aae0a0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142aae0b0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142aae0b0

// @f4 0x142aae0b0
// `anonymous namespace'::`dynamic initializer for 'autoRegisterMovementParameters''   actormover.cpp:72
namespace f4m_142aae0c0 {
extern int DAT_1458ceaf0;
extern unsigned char DAT_145ad28b8[];
void AutoRegisterSmartPtrDerivedPathingType_ctor(void*, int);
void BSCRC32_GenerateCRC_2(void*, const char*, int, int);
void atexit_f(void (*)());
void destroy_autoRegisterMovementParameters();

void init_autoRegisterMovementParameters()
{
    if (DAT_1458ceaf0 == 0)
    {
        BSCRC32_GenerateCRC_2(&DAT_1458ceaf0, "MovementParameters", 0, 0);
    }
    AutoRegisterSmartPtrDerivedPathingType_ctor(DAT_145ad28b8, DAT_1458ceaf0);
    atexit_f(destroy_autoRegisterMovementParameters);
}
}   // namespace f4m_142aae0c0

// @f4 0x142aae100
// `anonymous namespace'::`dynamic initializer for 'autoRegisterMovementParametersFixed''   actormover.cpp:73
namespace f4m_142aae110 {
extern int DAT_145a5e400;
extern unsigned char DAT_145ad28c0[];
void AutoRegisterSmartPtrDerivedPathingType_ctor_2(void*, int);
void BSCRC32_GenerateCRC_2(void*, const char*, int, int);
void atexit_f(void (*)());
void destroy_autoRegisterMovementParametersFixed();

void init_autoRegisterMovementParametersFixed()
{
    if (DAT_145a5e400 == 0)
    {
        BSCRC32_GenerateCRC_2(&DAT_145a5e400, "MovementParametersFixed", 0, 0);
    }
    AutoRegisterSmartPtrDerivedPathingType_ctor_2(DAT_145ad28c0, DAT_145a5e400);
    atexit_f(destroy_autoRegisterMovementParametersFixed);
}
}   // namespace f4m_142aae110

// @f4 0x142aae150
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142aae160 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142aae160

// @f4 0x142aae250
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142aae260 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142aae260

// @f4 0x142aae270
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142aae280 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142aae280

// @f4 0x142aae370
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142aae380 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142aae380

// @f4 0x142aae390
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142aae3a0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142aae3a0

// @f4 0x142aae3b0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142aae3c0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ad28e4;
extern float DAT_145ad28e8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145ad28e4 = fBS2HkScaleSC_f;
	DAT_145ad28e8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142aae3c0

// @f4 0x142aae3e0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142aae3f0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ad28d4;
extern float DAT_145ad28d8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145ad28d4 = fHk2BSScaleSC;
	DAT_145ad28d8 = fHk2BSScaleSC;
}
}   // namespace f4m_142aae3f0

// @f4 0x142be4d50
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142be4d60 {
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
void DestroyNiPtrArray_142be4d60() {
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
}   // namespace f4m_142be4d60

// @f4 0x142be4db0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142be4dc0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142be4dc0

// @f4 0x142be4dc0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142be4dd0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142be4dd0

// @f4 0x142be4dd0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142be4de0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142be4de0

// @f4 0x142be4de0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142be4df0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142be4df0

// @f4 0x142be4df0
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterMovementParameters''
namespace f4m_142be4e00 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d47050;
extern void* DAT_145ad28b8;

void destroy_autoRegisterMovementParameters()
{
    DAT_145ad28b8 = &DAT_142d47050;
}
}   // namespace f4m_142be4e00

// @f4 0x142be4e00
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterMovementParametersFixed''
namespace f4m_142be4e10 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d47050;
extern void* DAT_145ad28c0;

void destroy_autoRegisterMovementParametersFixed()
{
    DAT_145ad28c0 = &DAT_142d47050;
}
}   // namespace f4m_142be4e10

// @f4 0x142be4f10
// `BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<IMovementParameters>,64,BSTSingletonImplicit> >::QInstance'::`10'::`dynamic atexit destructor for 'instance''
namespace f4m_142be4f20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad2908;
void BSTScatterTableBase_dtor(void *object);

void QInstance_10_destroy_instance() { BSTScatterTableBase_dtor(&DAT_145ad2908); }
}   // namespace f4m_142be4f20
