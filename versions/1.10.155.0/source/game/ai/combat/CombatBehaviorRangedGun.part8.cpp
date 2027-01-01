#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "TESForm.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "NiObject.h"
#include "BSFixedString.h"
#include <emmintrin.h>
#include "BSTArray.h"
#include <float.h>
#include <new>
#include <string.h>
#include <atomic>
#include <windows.h>

// @f4 0x140893fa0
// CombatBehaviorTree::AddValueNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGun,enum CombatBehaviorContextGun::ATTACK_TYPE (__cdecl CombatBehaviorContextGun::*)(void)const>   combatbehaviortree.h:72
namespace f4m_140893fb0 {
void CombatBehaviorTree_AddValueNodeT(void* apThis);

void* CombatBehaviorTree_AddValueNode(void* apThis)
{
	CombatBehaviorTree_AddValueNodeT(apThis);
	return apThis;
}
}   // namespace f4m_140893fb0

// @f4 0x1408942c0
// CombatBehaviorStack::Allocate<CombatBehaviorGunBurstFire>   combatbehaviorstack.inl:74
namespace f4m_1408942d0 {
// An append-only byte buffer.
struct Buffer {
    uint8_t* data;      // 0x00
    uint32_t capacity;  // 0x08
    uint32_t size;      // 0x0C
};

// A position inside a buffer: the buffer and a byte offset.
struct Cursor {
    Buffer* buffer;   // 0x00
    uint32_t offset;  // 0x08
};

void CombatBehaviorStack_CheckBuffer(Buffer* buffer, uint32_t newSize);

Cursor* CombatBehaviorStack_Allocate_4(Buffer* __restrict buffer, Cursor* __restrict result)
{
    uint32_t newSize = buffer->size + 24;

    CombatBehaviorStack_CheckBuffer(buffer, newSize);

    uint32_t offset = buffer->size;
    result->buffer = buffer;
    result->offset = offset;
    buffer->size = newSize;

    float* values = (float*)(buffer->data + offset);
    if (values) {
        values[0] = -3.402823466e+38f;
        values[1] = -3.402823466e+38f;
        values[2] = -3.402823466e+38f;
        values[3] = -3.402823466e+38f;
        values[4] = -3.402823466e+38f;
        values[5] = -3.402823466e+38f;
    }

    return result;
}
}   // namespace f4m_1408942d0

// @f4 0x140894340
// CombatBehaviorStack::Allocate<CombatBehaviorGunFire>   combatbehaviorstack.inl:74
namespace f4m_140894350 {
// CombatBehaviorStack_Allocate_5: appends a new 8-byte record to a byte buffer: makes room for it (CombatBehaviorStack_CheckBuffer), builds it in place
// (two floats at the lowest finite value) and returns a handle of the buffer and the record's offset. The buffer, the record and the handle are private stand-ins in own words; the record's fields are named by
// their offsets.

struct Record
{
    Record() : unknown00(-FLT_MAX), unknown04(-FLT_MAX) {}

    float unknown00;
    float unknown04;
};

struct ByteBuffer;

struct RecordHandle
{
    ByteBuffer* buffer;
    uint32_t offset;
};

struct ByteBuffer
{
    RecordHandle CombatBehaviorStack_Allocate_5();
    void CombatBehaviorStack_CheckBuffer(uint32_t size);   // makes room for the given size

    uint8_t* data;
    uint32_t unknown008;
    uint32_t size;
};

RecordHandle ByteBuffer::CombatBehaviorStack_Allocate_5()
{
    uint32_t newSize = size + sizeof(Record);
    CombatBehaviorStack_CheckBuffer(newSize);
    RecordHandle handle = { this, size };
    size = newSize;
    new (data + handle.offset) Record;
    return handle;
}
}   // namespace f4m_140894350

// @f4 0x1408943a0
// CombatBehaviorStack::Allocate<CombatBehaviorGunFireCharge>   combatbehaviorstack.inl:74
namespace f4m_1408943b0 {
// CombatBehaviorStack_Allocate_6: appends a new 16-byte record to a byte buffer: makes room for it (CombatBehaviorStack_CheckBuffer), builds it in place
// (four floats at the lowest finite value) and returns a handle of the buffer and the record's offset. The buffer, the record and the handle are private stand-ins in own words; the record's fields are named by
// their offsets.

struct Record
{
    Record() : unknown00(-FLT_MAX), unknown04(-FLT_MAX), unknown08(-FLT_MAX), unknown0c(-FLT_MAX) {}

    float unknown00;
    float unknown04;
    float unknown08;
    float unknown0c;
};

struct ByteBuffer;

struct RecordHandle
{
    ByteBuffer* buffer;
    uint32_t offset;
};

struct ByteBuffer
{
    RecordHandle CombatBehaviorStack_Allocate_6();
    void CombatBehaviorStack_CheckBuffer(uint32_t size);   // makes room for the given size

    uint8_t* data;
    uint32_t unknown008;
    uint32_t size;
};

RecordHandle ByteBuffer::CombatBehaviorStack_Allocate_6()
{
    uint32_t newSize = size + sizeof(Record);
    CombatBehaviorStack_CheckBuffer(newSize);
    RecordHandle handle = { this, size };
    size = newSize;
    new (data + handle.offset) Record;
    return handle;
}
}   // namespace f4m_1408943b0

// @f4 0x1408944e0
// CombatBehaviorStack::Allocate<CombatBehaviorGunSuppressiveBurstFire>   combatbehaviorstack.inl:74
namespace f4m_1408944f0 {
// An append-only byte buffer.
struct Buffer {
    uint8_t* data;      // 0x00
    uint32_t capacity;  // 0x08
    uint32_t size;      // 0x0C
};

// A position inside a buffer: the buffer and a byte offset.
struct Cursor {
    Buffer* buffer;   // 0x00
    uint32_t offset;  // 0x08
};

void CombatBehaviorStack_CheckBuffer(Buffer* buffer, uint32_t newSize);

Cursor* CombatBehaviorStack_Allocate_8(Buffer* __restrict buffer, Cursor* __restrict result)
{
    uint32_t newSize = buffer->size + 24;

    CombatBehaviorStack_CheckBuffer(buffer, newSize);

    uint32_t offset = buffer->size;
    result->buffer = buffer;
    result->offset = offset;
    buffer->size = newSize;

    float* values = (float*)(buffer->data + offset);
    if (values) {
        values[0] = -3.402823466e+38f;
        values[1] = -3.402823466e+38f;
        values[2] = -3.402823466e+38f;
        values[3] = -3.402823466e+38f;
        values[4] = -3.402823466e+38f;
        values[5] = -3.402823466e+38f;
    }

    return result;
}
}   // namespace f4m_1408944f0

// @f4 0x1408950f0
// CombatBehaviorEventSink<CombatBehaviorGunReload,CombatAnimationEvent>::CombatBehaviorEventSink<CombatBehaviorGunReload,CombatAnimationEvent>   combatbehaviorflowcontrol.inl:336
namespace f4m_140895100 {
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
}   // namespace f4m_140895100

// @f4 0x140895700
// CombatBehaviorTreeValueNodeT<unsigned int,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGun,enum CombatBehaviorContextGun::ATTACK_TYPE (__cdecl CombatBehaviorContextGun::*)(vo   combatbehaviortreenode.h:281
namespace f4m_140895710 {
// CombatBehaviorTreeValueNodeT<I, CombatBehaviorExpression<...>>: a behavior tree node that evaluates a bound
// member-function expression.  src: RTTI
struct CombatBehaviorExpressionMemberFunc8 {
    void* function;
};
struct CombatBehaviorTreeValueNodeT_140895710 {
    const void* const* vtable;
    uint8_t node[0x20];
    void* value;
    CombatBehaviorExpressionMemberFunc8 expression;
};

// vtable of this CombatBehaviorTreeValueNodeT instantiation (src: RTTI)
extern const void* const DAT_142d0de28[];
// CombatBehaviorTreeNode base constructor
void CombatBehaviorTreeNode_ctor(void* node);

// src: RTTI: constructor of
// ??_7?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextGun@@P81@EBA?AW4ATTACK_TYPE@1@XZ@@@@@@6B@
CombatBehaviorTreeValueNodeT_140895710* ConstructCombatBehaviorTreeValueNodeT_140895710(CombatBehaviorTreeValueNodeT_140895710* object, const CombatBehaviorExpressionMemberFunc8& expression, void* value)
{
    CombatBehaviorTreeNode_ctor(object);
    object->value = value;
    object->vtable = DAT_142d0de28;
    object->expression = expression;
    return object;
}
}   // namespace f4m_140895710

// @f4 0x140895900
// CombatBehaviorGunReload::CombatBehaviorGunReload
namespace f4m_140895910 {
void CombatBehaviorEventSink_ctor(char* part);  // sets up the part

// src: reasoned name (a constructor, written out). Sets up the part at +1 and returns the object.
char* CombatBehaviorGunReload_ctor(char* object)
{
    CombatBehaviorEventSink_ctor(object + 1);
    return object;
}
}   // namespace f4m_140895910

// @f4 0x140895b30
// CombatBehaviorEventSink<CombatBehaviorGunReload,CombatAnimationEvent>::~CombatBehaviorEventSink<CombatBehaviorGunReload,CombatAnimationEvent>   combatbehaviorflowcontrol.inl:349
namespace f4m_140895b40 {
// The thread-local pointer at offset 0x8f0 holds the per-thread context used here.
extern __declspec(thread) void* CombatBehaviorController_pCurrentThread;
extern uint32_t CombatEventT_uiEventID;

uint64_t CombatPtr_ctor(void* out, void* context, uint64_t index);
uint64_t CombatEventSource_Unregister(void* object, uint32_t mode, uint64_t value);

struct LocalResult {
    uint64_t first;
    uint64_t second;
};

void CombatBehaviorEventSink_dtor(uint64_t count) {
    void* context = CombatBehaviorController_pCurrentThread;
    uint64_t index = count ? count - 1 : 0;
    void* holder = *reinterpret_cast<void**>(reinterpret_cast<char*>(context) + 0x158);
    void* object = *reinterpret_cast<void**>(reinterpret_cast<char*>(holder) + 0x68);
    LocalResult local;
    uint64_t value = CombatPtr_ctor(&local, context, index);
    CombatEventSource_Unregister(object, CombatEventT_uiEventID, value);
}
}   // namespace f4m_140895b40

// @f4 0x140896a30
// CombatBehaviorTreeValueNodeT<unsigned int,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGun,enum CombatBehaviorContextGun::ATTACK_TYPE (__cdecl CombatBehaviorContextGun::*)(vo
namespace f4m_140896a40 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeValueNodeT_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace f4m_140896a40

// @f4 0x140897670
// CombatBehaviorEventSink<CombatBehaviorGunReload,CombatAnimationEvent>::EvalBehaviorFunction   combatbehaviorflowcontrol.inl:329
namespace f4m_140897680 {
// src: reasoned name. A guard taken on the object's first word for the duration of a call (constructed by
// 0x1409b3c40, released by 0x1409b3c70).
struct ObjectCallGuard {
    void* unk00;
};

void AutoSetCurrentCombatBehaviorThread_ctor(ObjectCallGuard* guard, void* target);  // takes the guard
void AutoSetCurrentCombatBehaviorThread_dtor(ObjectCallGuard* guard);                // releases the guard
void* CombatPtr_GetObjectA(void* owner);                          // the object to call
void CombatBehaviorGunReload_ProcessEvent(void* object, void* argument);                // the call made under the guard

// src: reasoned name. An owner whose first word is guarded during the call.
struct GuardedCallOwner {
    void* target;  // 00
};

// src: reasoned name (one instance of a guarded-call template). Takes the guard on the owner's target, makes the
// call on the owner's object with the argument, then releases the guard.
void CombatBehaviorEventSink_EvalBehaviorFunction(GuardedCallOwner* owner, void* argument)
{
    ObjectCallGuard guard;
    AutoSetCurrentCombatBehaviorThread_ctor(&guard, owner->target);
    CombatBehaviorGunReload_ProcessEvent(CombatPtr_GetObjectA(owner), argument);
    AutoSetCurrentCombatBehaviorThread_dtor(&guard);
}
}   // namespace f4m_140897680
