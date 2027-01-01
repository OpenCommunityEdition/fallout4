#include "f4_common.h"
#include <intrin.h>
#include "NiObject.h"
#include <stdint.h>
#include "BSTArray.h"
#include "NiPoint3.h"
#include <new>
#include <float.h>
#include <emmintrin.h>
#include "Setting.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <string.h>
#include <cstdint>
#include <windows.h>

// @f4 0x14113a510
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_14113a520 {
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
}   // namespace f4m_14113a520

// @f4 0x14113f3e0
// CombatBehaviorExpression<CombatBehaviorFunc1<bool (__cdecl*)(float),CombatBehaviorExpression<CombatBehaviorFunc1<float (__cdecl*)(SettingT<GameSettingCollection> *),SettingT<GameSettingCollection> *>    combatbehaviorexpression.h:63
namespace f4m_14113f3f0 {
class CallbackArgument;

// src: reasoned layout from this function: two callbacks (the second takes the argument at +0x10), run in turn
struct TwoCallbackOwner {
    void (*finish)();                          // 00
    void (*run)(CallbackArgument* argument);   // 08
    CallbackArgument* argument;                // 10
};

// src: the function's name is not known. Runs the +8 callback on the +0x10 argument, then the +0 callback.
void CombatBehaviorExpression_op_lessbool(TwoCallbackOwner* owner)
{
    owner->run(owner->argument);
    owner->finish();
}
}   // namespace f4m_14113f3f0

// @f4 0x14113f470
// CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatState,bool (__cdecl CombatState::*)(void)> >::operator<bool> bool   combatbehaviorexpression.h:63
namespace f4m_14113f480 {
extern "C" {
    void* CombatBehaviorController_GetCurrentCombatState();
}

void CombatBehaviorExpression_op_lessbool_3(void* self) {
    void* target_func = CombatBehaviorController_GetCurrentCombatState();
    void* vtable_entry = *(void**)self;
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    typedef void (*FuncType)(void*);
    FuncType func = (FuncType)(*(void**)self);
    func(target_func);
}
}   // namespace f4m_14113f480

// @f4 0x14113f490
// CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatState,bool (__cdecl CombatState::*)(void)>,OpNot> >::operator<bool> bool   combatbehaviorexpression.h:63
namespace f4m_14113f4a0 {
struct ThreadContext;
ThreadContext* CombatBehaviorController_GetCurrentCombatState();

struct ThreadContextPredicate
{
    bool (*test)(ThreadContext*);
};

bool CombatBehaviorExpression_op_lessbool_4(const ThreadContextPredicate* predicate)
{
    return !predicate->test(CombatBehaviorController_GetCurrentCombatState());
}
}   // namespace f4m_14113f4a0

// @f4 0x14113f4b0
// CombatBehaviorFunc1<bool (__cdecl*)(float),CombatBehaviorExpression<CombatBehaviorFunc1<float (__cdecl*)(SettingT<GameSettingCollection> *),SettingT<GameSettingCollection> *> > >::operator<bool> bool   combatbehaviorexpression.h:99
namespace f4m_14113f4c0 {
class CallbackArgument;

// src: reasoned layout from this function: two callbacks (the second takes the argument at +0x10), run in turn
struct TwoCallbackOwner {
    void (*finish)();                          // 00
    void (*run)(CallbackArgument* argument);   // 08
    CallbackArgument* argument;                // 10
};

// src: the function's name is not known. Runs the +8 callback on the +0x10 argument, then the +0 callback.
void CombatBehaviorFunc1_op_lessbool(TwoCallbackOwner* owner)
{
    owner->run(owner->argument);
    owner->finish();
}
}   // namespace f4m_14113f4c0

// @f4 0x14113f540
// CombatBehaviorMemberFunc<CombatState,bool (__cdecl CombatState::*)(void)>::operator<bool> bool   combatbehaviorexpression.h:144
namespace f4m_14113f550 {
// src: PDB 1.10.155  CombatBehaviorController::GetCurrentCombatState
struct CombatState;
CombatState* CombatBehaviorController_GetCurrentCombatState();

// src: PDB 1.10.155  CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)()>
struct CombatBehaviorMemberFunc
{
    bool (*Function)(CombatState*);
};

// src: PDB 1.10.155  CombatBehaviorMemberFunc<...>::operator bool
bool CombatBehaviorMemberFunc_op_lessbool_2(CombatBehaviorMemberFunc* pthis)
{
    CombatState* currentState = CombatBehaviorController_GetCurrentCombatState();
    return pthis->Function(currentState);
}
}   // namespace f4m_14113f550

// @f4 0x14113f560
// CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatState,bool (__cdecl CombatState::*)(void)>,OpNot>::operator<bool> bool   combatbehaviorexpression.h:50
namespace f4m_14113f570 {
struct FunctionTable
{
    bool (*unknown000)(void* self);
};

void* CombatBehaviorController_GetCurrentCombatState();

bool CombatBehaviorUnaryExpression_op_lessbool(FunctionTable* table)
{
    void* self = CombatBehaviorController_GetCurrentCombatState();
    return !table->unknown000(self);
}
}   // namespace f4m_14113f570

// @f4 0x14113f9b0
// CombatBehaviorStack::Allocate<CombatBehaviorFaceAngle>   combatbehaviorstack.inl:74
namespace f4m_14113f9c0 {
class Elem_FUN_14116d0c0
{
public:
    Elem_FUN_14116d0c0(float a, int b) throw();
    char storage[0x10];
};

struct Buffer_14113f9c0;
void CombatBehaviorStack_CheckBuffer(Buffer_14113f9c0* self, uint32_t newSize);

struct Buffer_14113f9c0;
struct Slot_14113f9c0
{
    Slot_14113f9c0(Buffer_14113f9c0* b, uint32_t o) : buffer(b), offset(o) {}
    Buffer_14113f9c0* buffer;   // 0
    uint32_t offset;            // 8
};

struct Buffer_14113f9c0
{
    char* data;                 // 0
    char pad[4];
    uint32_t size;              // 0xc

    Slot_14113f9c0 CombatBehaviorStack_Allocate_2();
};
Slot_14113f9c0 Buffer_14113f9c0::CombatBehaviorStack_Allocate_2()
{
    uint32_t newSize = size + 0x10;
    CombatBehaviorStack_CheckBuffer(this, newSize);
    uint32_t oldSize = size;
    Slot_14113f9c0 result(this, oldSize);
    size = newSize;
    new (data + oldSize) Elem_FUN_14116d0c0(0.0f, 0);
    return result;
}
}   // namespace f4m_14113f9c0

// @f4 0x14113fc80
// CombatBehaviorStack::Allocate<CombatBehaviorForceSuccess>   combatbehaviorstack.inl:74
namespace f4m_14113fc90 {
// A growable buffer with its used size at +0x0c.  src: reasoned name
struct Buffer {
    char unknown000[0xc];
    uint32_t size;
};

// Where a reserved field lives.  src: reasoned name
struct Cursor {
    Buffer* buffer;
    uint32_t offset;
};

void CombatBehaviorStack_CheckBuffer(Buffer* buffer, uint32_t size);

// Reserves four bytes at the end and returns where they are.
Cursor* CombatBehaviorStack_Allocate_6(Buffer* buffer, Cursor* out)
{
    uint32_t newSize = buffer->size + 4;
    CombatBehaviorStack_CheckBuffer(buffer, newSize);
    uint32_t offset = buffer->size;
    out->buffer = buffer;
    out->offset = offset;
    buffer->size = newSize;
    return out;
}
}   // namespace f4m_14113fc90

// @f4 0x14113fe80
// CombatBehaviorStack::Allocate<CombatBehaviorTrackTarget>   combatbehaviorstack.inl:74
namespace f4m_14113fe90 {
// src: shared allocator-growth helper, bound by address in the symbol map.
void CombatBehaviorStack_CheckBuffer(void* buffer, uint32_t byteCount);

// src: neighbour pushes build a ref-counted payload from a float seed and a flag.
void CombatBehaviorTrackTarget_ctor(void* slot, float seed, bool flag);

// Float seed stored alongside the other curve constants in the image.
extern float DAT_142c48d68;

// Growable byte arena: data pointer at +0, capacity at +8, byte count at +0xC.
struct Arena
{
    uint8_t* data;
    uint32_t capacity;
    uint32_t count;
};

// Handle handed back to the caller: owning arena at +0 and the count before
// the append at +8.
struct ArenaHandle
{
    Arena* arena;
    uint32_t count;
};

ArenaHandle* CombatBehaviorStack_Allocate_9(Arena* __restrict arena, ArenaHandle* __restrict out)
{
    uint32_t count = arena->count;
    uint32_t next = count + 8;
    CombatBehaviorStack_CheckBuffer(arena, next);

    uint32_t cur = arena->count;
    out->arena = arena;
    uintptr_t slot = (uintptr_t)arena->data + cur;
    out->count = cur;
    arena->count = next;

    if (slot)
        CombatBehaviorTrackTarget_ctor((void*)slot, DAT_142c48d68, true);

    return out;
}
}   // namespace f4m_14113fe90

// @f4 0x141140920
// CombatBehaviorTree::CreateConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (__cdecl*)(float),CombatBehaviorExpression<CombatBehaviorFunc1<float (__cdecl*)(SettingT<GameSettingCollecti   combatbehaviortree.inl:178
namespace f4m_141140930 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

extern "C" void MemoryManager_UpdateInitState(void* pool, int* initState);
extern "C" void* MemoryManager_Allocate(void* pool, size_t size, uint32_t alignment, bool aligned);
extern "C" void CombatBehaviorTreeNode_ctor(void* object);

extern const void* const DAT_142d6f588[];

class CombatBehaviorTreeNode
{
public:
    CombatBehaviorTreeNode() {}

    virtual ~CombatBehaviorTreeNode() {}

    uint8_t pad08[0x20];
    void* field28;
    void* field30;
    void* field38;
    bool field40;
    uint8_t pad41[7];
};

template <class T>
class CombatBehaviorExpression
{
public:
    void* field00;
    void* field08;
    void* field10;
};

template <class Func, class Expr>
class CombatBehaviorFunc1
{
public:
    Func function;
    Expr expression;
};

class CombatBehaviorTree
{
public:
    static CombatBehaviorTreeNode* CreateConditionalNode(
        const CombatBehaviorExpression<
            CombatBehaviorFunc1<
                bool (*)(float),
                CombatBehaviorExpression<
                    CombatBehaviorFunc1<
                        float (*)(SettingT<GameSettingCollection>*),
                        SettingT<GameSettingCollection>*
                    >
                >
            >
        >& arCondition,
        bool abFail);
};

// src: PC_PDB_2019 0x141140930
CombatBehaviorTreeNode* CombatBehaviorTree::CreateConditionalNode(
    const CombatBehaviorExpression<
        CombatBehaviorFunc1<
            bool (*)(float),
            CombatBehaviorExpression<
                CombatBehaviorFunc1<
                    float (*)(SettingT<GameSettingCollection>*),
                    SettingT<GameSettingCollection>*
                >
            >
        >
    >& arCondition,
    bool abFail)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }

    void* memory = MemoryManager_Allocate(DAT_1438cc980, 0x48, 0, false);
    CombatBehaviorTreeNode* node = static_cast<CombatBehaviorTreeNode*>(memory);
    if (node) {
        CombatBehaviorTreeNode_ctor(node);
        *reinterpret_cast<const void**>(node) = DAT_142d6f588;
        node->field28 = arCondition.field00;
        node->field30 = arCondition.field08;
        node->field38 = arCondition.field10;
        node->field40 = abFail;
        return node;
    }
    return 0;
}
}   // namespace f4m_141140930

// @f4 0x141141050
// CombatBehaviorTree::CreateObject<CombatBehaviorEnableBlackboardFlag,CombatBlackboardFlag *>   combatbehaviortree.inl:109
namespace f4m_141141060 {
struct Node {
    void* vtable;
    uint8_t field_08[0x20];
    uint64_t field_28;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142d6f3a8;

extern void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool flag);
extern void MemoryManager_UpdateInitState(void* heap, void* state);
extern void CombatBehaviorTreeNode_ctor(Node* node);

// Allocates and constructs a node holding a copy of the source value.
Node* CombatBehaviorTree_CreateObject(uint64_t* source)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    Node* node = static_cast<Node*>(MemoryManager_Allocate(&DAT_1438cc980, 0x30, 0, false));
    if (node != 0) {
        CombatBehaviorTreeNode_ctor(node);
        node->vtable = &DAT_142d6f3a8;
        node->field_28 = *source;
        return node;
    }
    return 0;
}
}   // namespace f4m_141141060

// @f4 0x1411410d0
// CombatBehaviorTree::CreateObject<CombatBehaviorFaceAngle,float,bool>   combatbehaviortree.inl:119
namespace f4m_1411410e0 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state) throw();

class CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() throw();
    virtual void Unk00();

    void* operator new(size_t size) throw() {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980.Allocate(size, 0, false);
    }

    void* name;
    CombatBehaviorTreeNode* parent;
    CombatBehaviorTreeNode** children;
    uint32_t childCount;
    uint32_t childCapacity;
};

class CombatBehaviorFaceAngle;

template <class T, class A, class B>
class CombatBehaviorTreeNodeObject2 : public CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNodeObject2(const A& a, const B& b) : arg1(a), arg2(b) {}
    virtual void Unk00();
    A arg1;
    B arg2;
};

CombatBehaviorTreeNode* CombatBehaviorTree_CreateObject_2(const float* angle, const bool* flag)
{
    return new CombatBehaviorTreeNodeObject2<CombatBehaviorFaceAngle, float, bool>(*angle, *flag);
}
}   // namespace f4m_1411410e0

// @f4 0x1411413a0
// CombatBehaviorTree::CreateObject<CombatBehaviorForceSuccess>   combatbehaviortree.inl:100
namespace f4m_1411413b0 {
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

class CombatBehaviorForceSuccess;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorForceSuccess>::Create();
}   // namespace f4m_1411413b0

// @f4 0x141141580
// CombatBehaviorTree::CreateObject<CombatBehaviorTrackTarget>   combatbehaviortree.inl:100
namespace f4m_141141590 {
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

class CombatBehaviorTrackTarget;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorTrackTarget>::Create();
}   // namespace f4m_141141590

// @f4 0x141141720
// CombatBehaviorStack::Deallocate<CombatBehaviorFaceAngle>   combatbehaviorstack.inl:138
namespace f4m_141141730 {
extern "C" {
    void CombatBehaviorFaceAngle_dtor(void* param);
}

struct TargetObject {
    void* vtable;
    uint32_t unk_field_1;
    uint32_t unk_field_0x0c;
};

void CombatBehaviorStack_Deallocate_2(TargetObject* self) {
    uint32_t val = self->unk_field_0x0c;
    val -= 0x10;
    
    void* base = self->vtable;
    void* param = (uint8_t*)base + val;
    
    CombatBehaviorFaceAngle_dtor(param);
    
    self->unk_field_0x0c -= 0x10;
}
}   // namespace f4m_141141730

// @f4 0x1411418c0
// CombatBehaviorStack::Deallocate<CombatBehaviorMoveToReference>   combatbehaviorstack.inl:138
namespace f4m_1411418d0 {
extern "C" {
    void CombatBehaviorFollowPath_dtor(void* param);
}

void CombatBehaviorStack_Deallocate_7(void* self) {
    uint32_t* field_ptr = (uint32_t*)((uint8_t*)self + 0xC);
    uint32_t val = *field_ptr;
    void* base_ptr = *(void**)self;
    void* target_ptr = (void*)((uint8_t*)base_ptr + (uintptr_t)(val - 8));
    CombatBehaviorFollowPath_dtor(target_ptr);
    *field_ptr -= 8;
}
}   // namespace f4m_1411418d0

// @f4 0x141141900
// CombatBehaviorStack::Deallocate<CombatBehaviorTrackTarget>   combatbehaviorstack.inl:138
namespace f4m_141141910 {
extern "C" {
    void CombatBehaviorTrackTarget_dtor(void* param);
}

void CombatBehaviorStack_Deallocate_8(void* self) {
    uint32_t* field_ptr = (uint32_t*)((uint8_t*)self + 0xC);
    uint32_t val = *field_ptr;
    void* base_ptr = *(void**)self;
    void* target_ptr = (void*)((uint8_t*)base_ptr + (uintptr_t)(val - 8));
    CombatBehaviorTrackTarget_dtor(target_ptr);
    *field_ptr -= 8;
}
}   // namespace f4m_141141910

// @f4 0x1411419b0
// CombatBehaviorTree::EvaluateFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatState,bool (__cdecl CombatState::*)(void)> > >   combatbehaviortree.inl:160
namespace f4m_1411419c0 {
struct Node {
    void* vtable;
    uint8_t field_08[0x20];
    uint64_t field_28;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142d6f288;

extern void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool flag);
extern void MemoryManager_UpdateInitState(void* heap, void* state);
extern void CombatBehaviorTreeNode_ctor(Node* node);

// Allocates and constructs a node holding a copy of the source value.
Node* CombatBehaviorTree_EvaluateFunction_2(uint64_t* source)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    Node* node = static_cast<Node*>(MemoryManager_Allocate(&DAT_1438cc980, 0x30, 0, false));
    if (node != 0) {
        CombatBehaviorTreeNode_ctor(node);
        node->vtable = &DAT_142d6f288;
        node->field_28 = *source;
        return node;
    }
    return 0;
}
}   // namespace f4m_1411419c0

// @f4 0x141141a30
// CombatBehaviorTree::EvaluateFunction<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatState,bool (__cdecl CombatState::*)(void)>,OpNot> > >   combatbehaviortree.inl:160
namespace f4m_141141a40 {
struct Node {
    void* vtable;
    uint8_t field_08[0x20];
    uint64_t field_28;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142d6efe8;

extern void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool flag);
extern void MemoryManager_UpdateInitState(void* heap, void* state);
extern void CombatBehaviorTreeNode_ctor(Node* node);

// Allocates and constructs a node holding a copy of the source value.
Node* CombatBehaviorTree_EvaluateFunction_3(uint64_t* source)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    Node* node = static_cast<Node*>(MemoryManager_Allocate(&DAT_1438cc980, 0x30, 0, false));
    if (node != 0) {
        CombatBehaviorTreeNode_ctor(node);
        node->vtable = &DAT_142d6efe8;
        node->field_28 = *source;
        return node;
    }
    return 0;
}
}   // namespace f4m_141141a40

// @f4 0x141143240
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (__cdecl*)(float),CombatBehaviorExpression<CombatBehaviorFunc1<float (__cdecl*)(SettingT<GameSettingCollection> *),S   combatbehaviortreenode.h:224
namespace f4m_141143250 {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x20];
	unsigned __int64 u28;
	unsigned __int64 u30;
	unsigned __int64 u38;
	unsigned char u40;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
};

extern void* DAT_142d6f588[];
void CombatBehaviorTreeNode_ctor();

Object* CombatBehaviorTreeConditionalNode_ctor(Object* apThis, Arg1* apArg1, unsigned char auiArg2)
{
	CombatBehaviorTreeNode_ctor();
	apThis->pVtable = DAT_142d6f588;
	apThis->u28 = apArg1->u0;
	apThis->u30 = apArg1->u8;
	apThis->u38 = apArg1->u10;
	apThis->u40 = (unsigned char)((unsigned char)auiArg2);
	return apThis;
}
}   // namespace f4m_141143250

// @f4 0x1411433e0
// CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatState,bool (__cdecl CombatState::*)(void)> > >::CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpr   combatbehaviortreenode.h:194
namespace f4m_1411433f0 {
extern void* DAT_142d6f288[];
void CombatBehaviorTreeNode_ctor(void* apThis);

void** CombatBehaviorTreeNodeEvaluateFunction_ctor_2(void** apThis, void* const* apFunc)
{
	CombatBehaviorTreeNode_ctor(apThis);
	*apThis = DAT_142d6f288;
	apThis[5] = *apFunc;
	return apThis;
}
}   // namespace f4m_1411433f0

// @f4 0x141143420
// CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatState,bool (__cdecl CombatState::*)(void)>,OpNot> > >::CombatBehaviorTreeNo   combatbehaviortreenode.h:194
namespace f4m_141143430 {
extern void* DAT_142d6efe8[];
void CombatBehaviorTreeNode_ctor(void* apThis);

void** CombatBehaviorTreeNodeEvaluateFunction_ctor_3(void** apThis, void* const* apFunc)
{
	CombatBehaviorTreeNode_ctor(apThis);
	*apThis = DAT_142d6efe8;
	apThis[5] = *apFunc;
	return apThis;
}
}   // namespace f4m_141143430

// @f4 0x141143460
// CombatBehaviorTreeNodeObject1<CombatBehaviorEnableBlackboardFlag,CombatBlackboardFlag *>::CombatBehaviorTreeNodeObject1<CombatBehaviorEnableBlackboardFlag,CombatBlackboardFlag *>   combatbehaviortreenode.h:110
namespace f4m_141143470 {
extern void* DAT_142d6f3a8[];
void CombatBehaviorTreeNode_ctor(void* apThis);

void** CombatBehaviorTreeNodeObject1_ctor(void** apThis, void* const* apFunc)
{
	CombatBehaviorTreeNode_ctor(apThis);
	*apThis = DAT_142d6f3a8;
	apThis[5] = *apFunc;
	return apThis;
}
}   // namespace f4m_141143470

// @f4 0x1411434e0
// CombatBehaviorTreeNodeObject2<CombatBehaviorFaceAngle,float,bool>::CombatBehaviorTreeNodeObject2<CombatBehaviorFaceAngle,float,bool>   combatbehaviortreenode.h:122
namespace f4m_1411434f0 {
extern "C" void CombatBehaviorTreeNode_ctor(void* self);
extern "C" void* DAT_142d6f168;

struct CombatBehaviorTreeNodeObject2_1411434f0 {
    void* vtable;
    uint64_t unk08[4];
    uint32_t unk28;
    uint8_t unk2c;
};

extern "C" CombatBehaviorTreeNodeObject2_1411434f0* CombatBehaviorTreeNodeObject2_ctor(
    CombatBehaviorTreeNodeObject2_1411434f0* self, uint32_t* value, uint8_t* flag)
{
    CombatBehaviorTreeNode_ctor(self);
    self->vtable = &DAT_142d6f168;
    self->unk28 = *value;
    self->unk2c = *flag;
    return self;
}
}   // namespace f4m_1411434f0

// @f4 0x141143640
// CombatBehaviorTreeNodeObject<CombatBehaviorForceSuccess>::CombatBehaviorTreeNodeObject<CombatBehaviorForceSuccess>
namespace f4m_141143650 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d6f528[];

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
    vftable = DAT_142d6f528;
    return this;
}
}   // namespace f4m_141143650

// @f4 0x1411436d0
// CombatBehaviorTreeNodeObject<CombatBehaviorTrackTarget>::CombatBehaviorTreeNodeObject<CombatBehaviorTrackTarget>
namespace f4m_1411436e0 {
struct DispatchObject1411436e0 { const void* dispatch; };
extern const char DAT_142d6f0a8[];
void CombatBehaviorTreeNode_ctor(DispatchObject1411436e0* self);

DispatchObject1411436e0* CombatBehaviorTreeNodeObject_ctor_6(DispatchObject1411436e0* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = DAT_142d6f0a8;
    return self;
}
}   // namespace f4m_1411436e0

// @f4 0x141143700
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorEnableBlackboardFlag>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorEnableBlackboardFlag>
namespace f4m_141143710 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d6f348[];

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
    vftable = DAT_142d6f348;
    return this;
}
}   // namespace f4m_141143710

// @f4 0x141143730
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFaceAngle>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorFaceAngle>
namespace f4m_141143740 {
struct DispatchObject141143740 { const void* dispatch; };
extern const char DAT_142d6f108[];
void CombatBehaviorTreeNode_ctor(DispatchObject141143740* self);

DispatchObject141143740* CombatBehaviorTreeNodeObjectBase_ctor_2(DispatchObject141143740* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = DAT_142d6f108;
    return self;
}
}   // namespace f4m_141143740

// @f4 0x141143820
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorForceSuccess>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorForceSuccess>
namespace f4m_141143830 {
struct DispatchObject141143830 { const void* dispatch; };
extern const char DAT_142d6f4c8[];
void CombatBehaviorTreeNode_ctor(DispatchObject141143830* self);

DispatchObject141143830* CombatBehaviorTreeNodeObjectBase_ctor_7(DispatchObject141143830* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = DAT_142d6f4c8;
    return self;
}
}   // namespace f4m_141143830

// @f4 0x1411438e0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorTrackTarget>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorTrackTarget>
namespace f4m_1411438f0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d6f048[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_ctor_11();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_ctor_11()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = DAT_142d6f048;
    return this;
}
}   // namespace f4m_1411438f0

// @f4 0x141145b20
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (__cdecl*)(float),CombatBehaviorExpression<CombatBehaviorFunc1<float (__cdecl*)(SettingT<GameSettingCollection> *),S
namespace f4m_141145b30 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class GameSettingCollection;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorFunc1;

template <class T> class CombatBehaviorTreeConditionalNode;

template <class T> class SettingT;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(SettingT<GameSettingCollection>*), SettingT<GameSettingCollection>*>>>>>* object);  // CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(SettingT<GameSettingCollection>*), SettingT<GameSettingCollection>*>>>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(SettingT<GameSettingCollection>*), SettingT<GameSettingCollection>*>>>>>'s vtable, .?AV?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorFunc1@P6A_NM@ZV?$CombatBehaviorExpression@V?$CombatBehaviorFunc1@P6AMPEAV?$SettingT@VGameSettingCollection@@@@@ZPEAV1@@@@@@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(SettingT<GameSettingCollection>*), SettingT<GameSettingCollection>*>>>>>* object, unsigned int flags)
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
}   // namespace f4m_141145b30

// @f4 0x141145d60
// CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatState,bool (__cdecl CombatState::*)(void)> > >::`scalar deleting destructor'
namespace f4m_141145d70 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatState;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T> class CombatBehaviorTreeNodeEvaluateFunction;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)()>>>* object);  // CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)()>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)()>>>'s vtable, .?AV?$CombatBehaviorTreeNodeEvaluateFunction@V?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatState@@P81@EAA_NXZ@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)()>>>* object, unsigned int flags)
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
}   // namespace f4m_141145d70

// @f4 0x141145dc0
// CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatState,bool (__cdecl CombatState::*)(void)>,OpNot> > >::`scalar deleting des
namespace f4m_141145dd0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatState;

struct OpNot;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T> class CombatBehaviorTreeNodeEvaluateFunction;

template <class T0, class T1> class CombatBehaviorUnaryExpression;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)()>, OpNot>>>* object);  // CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)()>, OpNot>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)()>, OpNot>>>'s vtable, .?AV?$CombatBehaviorTreeNodeEvaluateFunction@V?$CombatBehaviorExpression@V?$CombatBehaviorUnaryExpression@V?$CombatBehaviorMemberFunc@VCombatState@@P81@EAA_NXZ@@UOpNot@@@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)()>, OpNot>>>* object, unsigned int flags)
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
}   // namespace f4m_141145dd0

// @f4 0x141145e20
// CombatBehaviorTreeNodeObject1<CombatBehaviorEnableBlackboardFlag,CombatBlackboardFlag *>::`scalar deleting destructor'
namespace f4m_141145e30 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorEnableBlackboardFlag;

class CombatBlackboardFlag;

template <class T0, class T1> class CombatBehaviorTreeNodeObject1;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject1<CombatBehaviorEnableBlackboardFlag, CombatBlackboardFlag*>* object);  // CombatBehaviorTreeNodeObject1<CombatBehaviorEnableBlackboardFlag, CombatBlackboardFlag*>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject1<CombatBehaviorEnableBlackboardFlag, CombatBlackboardFlag*>'s vtable, .?AV?$CombatBehaviorTreeNodeObject1@VCombatBehaviorEnableBlackboardFlag@@PEAVCombatBlackboardFlag@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject1<CombatBehaviorEnableBlackboardFlag, CombatBlackboardFlag*>* object, unsigned int flags)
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
}   // namespace f4m_141145e30

// @f4 0x141145ee0
// CombatBehaviorTreeNodeObject2<CombatBehaviorFaceAngle,float,bool>::`scalar deleting destructor'
namespace f4m_141145ef0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorFaceAngle;

template <class T0, class T1, class T2> class CombatBehaviorTreeNodeObject2;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject2<CombatBehaviorFaceAngle, float, bool>* object);  // CombatBehaviorTreeNodeObject2<CombatBehaviorFaceAngle, float, bool>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject2<CombatBehaviorFaceAngle, float, bool>'s vtable, .?AV?$CombatBehaviorTreeNodeObject2@VCombatBehaviorFaceAngle@@M_N@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject2<CombatBehaviorFaceAngle, float, bool>* object, unsigned int flags)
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
}   // namespace f4m_141145ef0

// @f4 0x141146120
// CombatBehaviorTreeNodeObject<CombatBehaviorForceSuccess>::`scalar deleting destructor'
namespace f4m_141146130 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorForceSuccess;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorForceSuccess>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorForceSuccess>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorForceSuccess>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorForceSuccess@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorForceSuccess>* object, unsigned int flags)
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
}   // namespace f4m_141146130

// @f4 0x141146240
// CombatBehaviorTreeNodeObject<CombatBehaviorTrackTarget>::`scalar deleting destructor'
namespace f4m_141146250 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorTrackTarget;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorTrackTarget>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorTrackTarget>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorTrackTarget>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorTrackTarget@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorTrackTarget>* object, unsigned int flags)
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
}   // namespace f4m_141146250

// @f4 0x1411462a0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorEnableBlackboardFlag>::`scalar deleting destructor'
namespace f4m_1411462b0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorEnableBlackboardFlag;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorEnableBlackboardFlag>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorEnableBlackboardFlag>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorEnableBlackboardFlag>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorEnableBlackboardFlag@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorEnableBlackboardFlag>* object, unsigned int flags)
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
}   // namespace f4m_1411462b0

// @f4 0x141146300
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFaceAngle>::`scalar deleting destructor'
namespace f4m_141146310 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorFaceAngle;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFaceAngle>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorFaceAngle>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFaceAngle>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorFaceAngle@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFaceAngle>* object, unsigned int flags)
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
}   // namespace f4m_141146310

// @f4 0x1411464e0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorForceSuccess>::`scalar deleting destructor'
namespace f4m_1411464f0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorForceSuccess;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorForceSuccess>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorForceSuccess>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorForceSuccess>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorForceSuccess@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorForceSuccess>* object, unsigned int flags)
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
}   // namespace f4m_1411464f0

// @f4 0x141146660
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorTrackTarget>::`scalar deleting destructor'
namespace f4m_141146670 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorTrackTarget;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorTrackTarget>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorTrackTarget>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorTrackTarget>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorTrackTarget@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorTrackTarget>* object, unsigned int flags)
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
}   // namespace f4m_141146670

// @f4 0x141146cf0
// CombatBehaviorFaceAngle::`scalar deleting destructor'
namespace f4m_141146d00 {
// CombatBehaviorFaceAngle::`scalar deleting destructor' // src: PDB 1.10.155

struct CombatBehaviorFaceAngle; // src: PDB 1.10.155

void __fastcall CombatBehaviorFaceAngle_dtor(CombatBehaviorFaceAngle* thisptr);
void __fastcall MemoryManager_UpdateInitState(unsigned char* cbuffer, unsigned* uinitFence);
void __fastcall MemoryManager_Deallocate(unsigned char* cbuffer, void* ptr, int a3);

extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

CombatBehaviorFaceAngle* __fastcall CombatBehaviorFaceAngle_scalar_deleting_destructor(CombatBehaviorFaceAngle* thisptr, int deallocate) {
  CombatBehaviorFaceAngle_dtor(thisptr);
  if (deallocate & 1) {
    if (DAT_1438cce00 != 2) {
      MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, thisptr, 0);
  }
  return thisptr;
}
}   // namespace f4m_141146d00

// @f4 0x141146f60
// CombatBehaviorMoveToReference::`scalar deleting destructor'
namespace f4m_141146f70 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorFollowPath_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorMoveToReference_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    CombatBehaviorFollowPath_dtor(apArg1, apArg2);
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
}   // namespace f4m_141146f70

// @f4 0x141146fc0
// CombatBehaviorTrackTarget::`scalar deleting destructor'
namespace f4m_141146fd0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTrackTarget_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTrackTarget_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    CombatBehaviorTrackTarget_dtor(apArg1, apArg2);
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
}   // namespace f4m_141146fd0

// @f4 0x1411470b0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorEnableBlackboardFlag>::Abort   combatbehaviortreenode.inl:48
namespace f4m_1411470c0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorEnableBlackboardFlag;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorEnableBlackboardFlag>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorEnableBlackboardFlag>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_1411470c0

// @f4 0x1411470e0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFaceAngle>::Abort   combatbehaviortreenode.inl:48
namespace f4m_1411470f0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorFaceAngle;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFaceAngle>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFaceAngle>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_1411470f0

// @f4 0x1411471d0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorForceSuccess>::Abort   combatbehaviortreenode.inl:48
namespace f4m_1411471e0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorForceSuccess;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorForceSuccess>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorForceSuccess>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_1411471e0

// @f4 0x141147230
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorMoveToReference>::Abort   combatbehaviortreenode.inl:48
namespace f4m_141147240 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorMoveToReference;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorMoveToReference>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorMoveToReference>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_141147240

// @f4 0x141147290
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorTrackTarget>::Abort   combatbehaviortreenode.inl:48
namespace f4m_1411472a0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorTrackTarget;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorTrackTarget>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorTrackTarget>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_1411472a0

// @f4 0x141148d90
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (__cdecl*)(float),CombatBehaviorExpression<CombatBehaviorFunc1<float (__cdecl*)(SettingT<GameSettingCollection> *),S   combatbehaviortreenode.inl:214
namespace f4m_141148da0 {
typedef uint64_t (*Callback0R)(void);
typedef void (*Callback1V)(uint64_t);
extern void CombatBehaviorThread_Ascend(uint64_t);
extern void CombatBehaviorThread_Descend(uint64_t, uint64_t);

void CombatBehaviorTreeConditionalNode_Enter(int64_t argument1,int64_t argument2)
{
  char value1;

  ((Callback1V)(*(uint64_t *)(argument1 + 0x30)))((uint64_t)(*(uint64_t *)(argument1 + 0x38)));
  value1 = (char)(((Callback0R)(*(uint64_t *)(argument1 + 0x28)))());
  if (value1 != '\0') {
    CombatBehaviorThread_Descend((uint64_t)(argument2), (uint64_t)(0));
    return;
  }
  if (*(char *)(argument1 + 0x40) != '\0') {
    *(uint32_t *)(argument2 + 0x148) = 1;
  }
  CombatBehaviorThread_Ascend((uint64_t)(argument2));
  return;
}
}   // namespace f4m_141148da0

// @f4 0x141149020
// CombatBehaviorTreeNodeObject1<CombatBehaviorEnableBlackboardFlag,CombatBlackboardFlag *>::Enter   combatbehaviortreenode.inl:107
namespace f4m_141149030 {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorEnableBlackboardFlag_ctor(void* ptr, void* arg);
extern "C" void CombatBehaviorEnableBlackboardFlag_Enter(void* ptr);

struct Cls_141149030 {
    void* data;
    uint8_t unk08[0x04];
    uint32_t offset0c;
    uint8_t unk10[0x110];
    uint32_t offset120;
};

extern "C" void CombatBehaviorTreeNodeObject1_Enter(void* self, Cls_141149030* obj)
{
    uint32_t newOffset = obj->offset0c + 8;
    CombatBehaviorStack_CheckBuffer(obj, newOffset);
    uint32_t oldOffset = obj->offset0c;
    obj->offset0c = newOffset;
    uint8_t* p = reinterpret_cast<uint8_t*>(obj->data) + oldOffset;
    if (p != nullptr) {
        CombatBehaviorEnableBlackboardFlag_ctor(p, *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x28));
    }
    CombatBehaviorEnableBlackboardFlag_Enter(reinterpret_cast<uint8_t*>(obj->data) + obj->offset120);
}
}   // namespace f4m_141149030

// @f4 0x1411490e0
// CombatBehaviorTreeNodeObject2<CombatBehaviorFaceAngle,float,bool>::Enter   combatbehaviortreenode.inl:119
namespace f4m_1411490f0 {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorFaceAngle_ctor(void* ptr, float value, uint8_t flag);

struct Cls_1411490f0 {
    uint8_t unk00[0x28];
    float f28;
    uint8_t unk2c;
};

struct Buf_1411490f0 {
    void* data;
    uint32_t unk08;
    uint32_t size;
};

extern "C" void CombatBehaviorTreeNodeObject2_Enter(Cls_1411490f0* self, Buf_1411490f0* buf)
{
    uint32_t newSize = buf->size + 0x10;
    CombatBehaviorStack_CheckBuffer(buf, newSize);
    uint32_t oldSize = buf->size;
    buf->size = newSize;
    uint8_t* ptr = static_cast<uint8_t*>(buf->data) + oldSize;
    if (ptr != nullptr) {
        CombatBehaviorFaceAngle_ctor(ptr, self->f28, self->unk2c);
    }
}
}   // namespace f4m_1411490f0

// @f4 0x141149420
// CombatBehaviorTreeNodeObject<CombatBehaviorTrackTarget>::Enter   combatbehaviortreenode.inl:95
namespace f4m_141149430 {
struct BehaviorArena;
struct BehaviorState;

void CombatBehaviorStack_CheckBuffer(BehaviorArena* arena, uint32_t requiredSize);

struct BehaviorArena
{
    uint8_t* data;
    uint32_t capacity;
    uint32_t usedSize;

    void* Reserve(uint32_t size)
    {
        const uint32_t newSize = usedSize + size;
        CombatBehaviorStack_CheckBuffer(this, newSize);
        const uint32_t offset = usedSize;
        usedSize = newSize;
        return data + offset;
    }
};

struct BehaviorStateSlot
{
    BehaviorState* state;

    BehaviorStateSlot(float limit, bool enabled) throw();
};

void CombatBehaviorTrackTarget_ctor(BehaviorStateSlot* slot, float limit, bool enabled) throw();

inline BehaviorStateSlot::BehaviorStateSlot(float limit, bool enabled) throw()
{
    CombatBehaviorTrackTarget_ctor(this, limit, enabled);
}

struct BehaviorNode
{
    void CombatBehaviorTreeNodeObject_Enter_5(BehaviorArena* arena);
};

void BehaviorNode::CombatBehaviorTreeNodeObject_Enter_5(BehaviorArena* arena)
{
    new (arena->Reserve(sizeof(BehaviorStateSlot))) BehaviorStateSlot(FLT_MAX, true);
}
}   // namespace f4m_141149430

// @f4 0x141149770
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorEnableBlackboardFlag>::Exit   combatbehaviortreenode.inl:25
namespace f4m_141149780 {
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
class CombatBehaviorEnableBlackboardFlag {
public:
    // The data it keeps on the behavior stack (8 bytes).  src: reasoned
    struct Context {
        uint8_t pad00[0x8];
    };

    // CombatBehaviorEnableBlackboardFlag::Exit  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorEnableBlackboardFlag_Exit();
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void Exit(CombatBehaviorThread* thread);
};

// Leaves the current T and pops its data.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorEnableBlackboardFlag>::Exit(CombatBehaviorThread* thread)
{
    thread->GetObject<CombatBehaviorEnableBlackboardFlag>()->CombatBehaviorEnableBlackboardFlag_Exit();
    CombatBehaviorStack& stack = thread->stack;
    const uint32_t popped = (sizeof(CombatBehaviorEnableBlackboardFlag::Context) + 3) & ~3u;
    CombatBehaviorEnableBlackboardFlag::Context* context = reinterpret_cast<CombatBehaviorEnableBlackboardFlag::Context*>(stack.buffer + (stack.size - popped));
    (void)context;
    stack.size -= popped;
}
}   // namespace f4m_141149780

// @f4 0x1411497a0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFaceAngle>::Exit   combatbehaviortreenode.inl:25
namespace f4m_1411497b0 {
struct Stack_1411497b0
{
    char* base;             // 0x00
    char pad08[4];
    uint32_t used;          // 0x0c
};

void CombatBehaviorFaceAngle_dtor(void* item);

void CombatBehaviorTreeNodeObjectBase_Exit(void* self, Stack_1411497b0* stack)
{
    CombatBehaviorFaceAngle_dtor(stack->base + (stack->used - 0x10));
    stack->used -= 0x10;
}
}   // namespace f4m_1411497b0

// @f4 0x141149950
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorForceSuccess>::Exit   combatbehaviortreenode.inl:25
namespace f4m_141149960 {
// Argument block whose counter field sits at offset 0x0C.
struct CombatBehaviorNodeArg {
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
};

// Stand-in for the behavior tree node object base (RTTI: CombatBehaviorTreeNodeObjectBase).
class CombatBehaviorTreeNodeObjectBase {
public:
    virtual void CombatBehaviorTreeNodeObjectBase_Exit_4(CombatBehaviorNodeArg* a_arg);
};

// Virtual slot 3: lower the argument's counter by four.
void CombatBehaviorTreeNodeObjectBase::CombatBehaviorTreeNodeObjectBase_Exit_4(CombatBehaviorNodeArg* a_arg) {
    a_arg->unk0c -= 4;
}
}   // namespace f4m_141149960

// @f4 0x1411499a0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorMoveToReference>::Exit   combatbehaviortreenode.inl:25
namespace f4m_1411499b0 {
extern "C" {
    void CombatBehaviorFollowPath_dtor(void* param1);
}

struct TargetObject {
    void* unk_field_0;
    uint32_t unk_field_1;
    uint32_t unk_field_2;
};

void CombatBehaviorTreeNodeObjectBase_Exit_6(TargetObject* self, TargetObject* unk_arg1) {
    uint32_t size = unk_arg1->unk_field_2;
    void* base = unk_arg1->unk_field_0;
    
    size -= 8;
    void* target_ptr = (uint8_t*)base + size;
    
    CombatBehaviorFollowPath_dtor(target_ptr);
    
    unk_arg1->unk_field_2 -= 8;
}
}   // namespace f4m_1411499b0

// @f4 0x1411499e0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorTrackTarget>::Exit   combatbehaviortreenode.inl:25
namespace f4m_1411499f0 {
extern "C" {
    void CombatBehaviorTrackTarget_dtor(void* param1);
}

struct TargetObject {
    void* unk_field_0;
    uint32_t unk_field_1;
    uint32_t unk_field_2;
};

void CombatBehaviorTreeNodeObjectBase_Exit_8(TargetObject* self, TargetObject* unk_arg1) {
    uint32_t size = unk_arg1->unk_field_2;
    void* base = unk_arg1->unk_field_0;
    
    size -= 8;
    void* target_ptr = (uint8_t*)base + size;
    
    CombatBehaviorTrackTarget_dtor(target_ptr);
    
    unk_arg1->unk_field_2 -= 8;
}
}   // namespace f4m_1411499f0

// @f4 0x141149bd0
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (__cdecl*)(float),CombatBehaviorExpression<CombatBehaviorFunc1<float (__cdecl*)(SettingT<GameSettingCollection> *),S   combatbehaviortreenode.h:231
namespace f4m_141149be0 {
extern int DAT_145ad96e0;
extern unsigned char DAT_145ad96d8[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type();

void* CombatBehaviorTreeConditionalNode_GetClassType()
{
    if ((DAT_145ad96e0 & 1) == 0)
    {
        DAT_145ad96e0 = DAT_145ad96e0 | 1;
        BSFixedString_ctor(DAT_145ad96d8, "CombatBehaviorTreeConditionalNode");
        atexit_f(GetClassType_2_destroy_type);
    }
    return DAT_145ad96d8;
}
}   // namespace f4m_141149be0

// @f4 0x141149d50
// CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatState,bool (__cdecl CombatState::*)(void)> > >::GetClassType   combatbehaviortreenode.h:199
namespace f4m_141149d60 {
extern int DAT_145ad96a0;
extern unsigned char DAT_145ad9698[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_5();

void* CombatBehaviorTreeNodeEvaluateFunction_GetClassType_2()
{
    if ((DAT_145ad96a0 & 1) == 0)
    {
        DAT_145ad96a0 = DAT_145ad96a0 | 1;
        BSFixedString_ctor(DAT_145ad9698, "CombatBehaviorTreeNodeEvaluateFunction");
        atexit_f(GetClassType_2_destroy_type_5);
    }
    return DAT_145ad9698;
}
}   // namespace f4m_141149d60

// @f4 0x141149db0
// CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatState,bool (__cdecl CombatState::*)(void)>,OpNot> > >::GetClassType   combatbehaviortreenode.h:199
namespace f4m_141149dc0 {
extern int DAT_145ad9660;
extern unsigned char DAT_145ad9658[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_6();

void* CombatBehaviorTreeNodeEvaluateFunction_GetClassType_3()
{
    if ((DAT_145ad9660 & 1) == 0)
    {
        DAT_145ad9660 = DAT_145ad9660 | 1;
        BSFixedString_ctor(DAT_145ad9658, "CombatBehaviorTreeNodeEvaluateFunction");
        atexit_f(GetClassType_2_destroy_type_6);
    }
    return DAT_145ad9658;
}
}   // namespace f4m_141149dc0

// @f4 0x141149e10
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorEnableBlackboardFlag>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_141149e20 {
extern int DAT_145ad96b0;
extern unsigned char DAT_145ad96a8[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_7();

void* CombatBehaviorTreeNodeObjectBase_GetClassType()
{
    if ((DAT_145ad96b0 & 1) == 0)
    {
        DAT_145ad96b0 = DAT_145ad96b0 | 1;
        BSFixedString_ctor(DAT_145ad96a8, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_7);
    }
    return DAT_145ad96a8;
}
}   // namespace f4m_141149e20

// @f4 0x141149e70
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFaceAngle>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_141149e80 {
extern int DAT_145ad9680;
extern unsigned char DAT_145ad9678[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_8();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_2()
{
    if ((DAT_145ad9680 & 1) == 0)
    {
        DAT_145ad9680 = DAT_145ad9680 | 1;
        BSFixedString_ctor(DAT_145ad9678, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_8);
    }
    return DAT_145ad9678;
}
}   // namespace f4m_141149e80

// @f4 0x14114a050
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorForceSuccess>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_14114a060 {
extern int DAT_145ad96d0;
extern unsigned char DAT_145ad96c8[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_13();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_7()
{
    if ((DAT_145ad96d0 & 1) == 0)
    {
        DAT_145ad96d0 = DAT_145ad96d0 | 1;
        BSFixedString_ctor(DAT_145ad96c8, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_13);
    }
    return DAT_145ad96c8;
}
}   // namespace f4m_14114a060

// @f4 0x14114a110
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorMoveToReference>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_14114a120 {
extern int DAT_145ad96c0;
extern unsigned char DAT_145ad96b8[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_15();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_9()
{
    if ((DAT_145ad96c0 & 1) == 0)
    {
        DAT_145ad96c0 = DAT_145ad96c0 | 1;
        BSFixedString_ctor(DAT_145ad96b8, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_15);
    }
    return DAT_145ad96b8;
}
}   // namespace f4m_14114a120

// @f4 0x14114a1d0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorTrackTarget>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_14114a1e0 {
extern int DAT_145ad9670;
extern unsigned char DAT_145ad9668[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_17();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_11()
{
    if ((DAT_145ad9670 & 1) == 0)
    {
        DAT_145ad9670 = DAT_145ad9670 | 1;
        BSFixedString_ctor(DAT_145ad9668, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_17);
    }
    return DAT_145ad9668;
}
}   // namespace f4m_14114a1e0

// @f4 0x14114ba70
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (__cdecl*)(float),CombatBehaviorExpression<CombatBehaviorFunc1<float (__cdecl*)(SettingT<GameSettingCollection> *),S   combatbehaviortreenode.h:230
namespace f4m_14114ba80 {
extern int DAT_145ad96e0;
extern unsigned char DAT_145ad96d8[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type();

void* CombatBehaviorTreeConditionalNode_GetType()
{
    if ((DAT_145ad96e0 & 1) == 0)
    {
        DAT_145ad96e0 = DAT_145ad96e0 | 1;
        BSFixedString_ctor(DAT_145ad96d8, "CombatBehaviorTreeConditionalNode");
        atexit_f(GetClassType_2_destroy_type);
    }
    return DAT_145ad96d8;
}
}   // namespace f4m_14114ba80

// @f4 0x14114bbf0
// CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatState,bool (__cdecl CombatState::*)(void)> > >::GetType   combatbehaviortreenode.h:198
namespace f4m_14114bc00 {
extern unsigned char DAT_145ad9698;   // the registered node's storage
extern int DAT_145ad96a0;             // registration-state flags (bit 0 = registered)
extern unsigned char GetClassType_2_destroy_type_19;   // argument block passed to the registrar
// The game's existing string literal "CombatBehaviorTreeNodeEvaluateFunction"
// (its .rdata copy; referenced instead of emitting a duplicate).  src: the string content
extern unsigned char DAT_142d0cbf8;

// Placeholder callees (Q9 debt): bound by address, signatures inferred from the call sites.
extern void BSFixedString_ctor(unsigned char* out, const char* name);
extern int atexit_f(void* arg);

void* CombatBehaviorTreeNodeEvaluateFunction_GetType_2()
{
    int flags = DAT_145ad96a0;
    unsigned char* result;
    if ((flags & 1) != 0) {
        result = &DAT_145ad9698;
    } else {
        flags |= 1;
        result = &DAT_145ad9698;
        DAT_145ad96a0 = flags;
        BSFixedString_ctor(result, (const char*)&DAT_142d0cbf8);
        atexit_f(&GetClassType_2_destroy_type_19);
    }
    return result;
}
}   // namespace f4m_14114bc00

// @f4 0x14114bc50
// CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatState,bool (__cdecl CombatState::*)(void)>,OpNot> > >::GetType   combatbehaviortreenode.h:198
namespace f4m_14114bc60 {
extern int DAT_145ad9660;
extern unsigned char DAT_145ad9658[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_6();

void* CombatBehaviorTreeNodeEvaluateFunction_GetType_3()
{
    if ((DAT_145ad9660 & 1) == 0)
    {
        DAT_145ad9660 = DAT_145ad9660 | 1;
        BSFixedString_ctor(DAT_145ad9658, "CombatBehaviorTreeNodeEvaluateFunction");
        atexit_f(GetClassType_2_destroy_type_6);
    }
    return DAT_145ad9658;
}
}   // namespace f4m_14114bc60

// @f4 0x14114bcb0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorEnableBlackboardFlag>::GetType   combatbehaviortreenode.h:91
namespace f4m_14114bcc0 {
extern int DAT_145ad96b0;
extern unsigned char DAT_145ad96a8[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_7();

void* CombatBehaviorTreeNodeObjectBase_GetType()
{
    if ((DAT_145ad96b0 & 1) == 0)
    {
        DAT_145ad96b0 = DAT_145ad96b0 | 1;
        BSFixedString_ctor(DAT_145ad96a8, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_7);
    }
    return DAT_145ad96a8;
}
}   // namespace f4m_14114bcc0

// @f4 0x14114bd10
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFaceAngle>::GetType   combatbehaviortreenode.h:91
namespace f4m_14114bd20 {
extern int DAT_145ad9680;
extern unsigned char DAT_145ad9678[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_8();

void* CombatBehaviorTreeNodeObjectBase_GetType_2()
{
    if ((DAT_145ad9680 & 1) == 0)
    {
        DAT_145ad9680 = DAT_145ad9680 | 1;
        BSFixedString_ctor(DAT_145ad9678, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_8);
    }
    return DAT_145ad9678;
}
}   // namespace f4m_14114bd20

// @f4 0x14114bef0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorForceSuccess>::GetType   combatbehaviortreenode.h:91
namespace f4m_14114bf00 {
extern int DAT_145ad96d0;
extern unsigned char DAT_145ad96c8[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_13();

void* CombatBehaviorTreeNodeObjectBase_GetType_7()
{
    if ((DAT_145ad96d0 & 1) == 0)
    {
        DAT_145ad96d0 = DAT_145ad96d0 | 1;
        BSFixedString_ctor(DAT_145ad96c8, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_13);
    }
    return DAT_145ad96c8;
}
}   // namespace f4m_14114bf00

// @f4 0x14114bfb0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorMoveToReference>::GetType   combatbehaviortreenode.h:91
namespace f4m_14114bfc0 {
extern int DAT_145ad96c0;
extern unsigned char DAT_145ad96b8[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_15();

void* CombatBehaviorTreeNodeObjectBase_GetType_9()
{
    if ((DAT_145ad96c0 & 1) == 0)
    {
        DAT_145ad96c0 = DAT_145ad96c0 | 1;
        BSFixedString_ctor(DAT_145ad96b8, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_15);
    }
    return DAT_145ad96b8;
}
}   // namespace f4m_14114bfc0

// @f4 0x14114c070
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorTrackTarget>::GetType   combatbehaviortreenode.h:91
namespace f4m_14114c080 {
extern int DAT_145ad9670;
extern unsigned char DAT_145ad9668[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_17();

void* CombatBehaviorTreeNodeObjectBase_GetType_11()
{
    if ((DAT_145ad9670 & 1) == 0)
    {
        DAT_145ad9670 = DAT_145ad9670 | 1;
        BSFixedString_ctor(DAT_145ad9668, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_17);
    }
    return DAT_145ad9668;
}
}   // namespace f4m_14114c080

// @f4 0x14114c420
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFaceAngle>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_14114c430 {
struct Arg1;

struct Arg1
{
	unsigned __int64 u0;
	char pad08[0x4];
	unsigned int uc;
	char pad10[0x110];
	unsigned int u120;
};

void CombatBehaviorStack_CheckBuffer(Arg1*, unsigned int);
void CombatBehaviorFaceAngle_ctor(unsigned __int64, float, unsigned int);
void CombatBehaviorFaceAngle_LoadGame(unsigned __int64, unsigned __int64);

void CombatBehaviorTreeNodeObjectBase_LoadGame_2(void*, Arg1* apArg1, unsigned __int64 auiArg2)
{
	unsigned int v0 = apArg1->uc + 0x10;
	CombatBehaviorStack_CheckBuffer(apArg1, v0);
	unsigned int v1 = apArg1->uc;
	apArg1->uc = v0;
	unsigned __int64 v2 = (unsigned __int64)v1 + apArg1->u0;
	if ((v2))
	{
	CombatBehaviorFaceAngle_ctor(v2, 0.0f, 0);
	}
	CombatBehaviorFaceAngle_LoadGame((unsigned __int64)apArg1->u120 + apArg1->u0, auiArg2);
}
}   // namespace f4m_14114c430

// @f4 0x14114c630
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorForceSuccess>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_14114c640 {
void CombatBehaviorStack_CheckBuffer(void*, int);

void CombatBehaviorTreeNodeObjectBase_LoadGame_6(void* apArg1, void* apArg2)
{
    int offset = *(int*)((uintptr_t)apArg2 + 0xc);
    offset += 4;
    CombatBehaviorStack_CheckBuffer(apArg2, offset);
    *(int*)((uintptr_t)apArg2 + 0xc) = offset;
}
}   // namespace f4m_14114c640

// @f4 0x14114c7a0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorTrackTarget>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_14114c7b0 {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorTrackTarget_ctor(void* ptr, float value, bool flag);
extern "C" void CombatBehaviorTrackTarget_LoadGame(void* ptr, void* arg);
extern "C" float DAT_142c48d68;

struct Cls_14114c7b0 {
    uint8_t unk00[8];
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

extern "C" void CombatBehaviorTreeNodeObjectBase_LoadGame_10(Cls_14114c7b0* self, Cls_14114c7b0* obj, void* arg)
{
    uint32_t ebx = obj->unk0c + 8;
    CombatBehaviorStack_CheckBuffer(obj, ebx);
    uint32_t ecx = obj->unk0c;
    obj->unk0c = ebx;
    void* ptr = static_cast<uint8_t*>(*reinterpret_cast<void**>(obj)) + ecx;
    if (ptr != nullptr) {
        CombatBehaviorTrackTarget_ctor(ptr, DAT_142c48d68, true);
    }
    void* ptr2 = static_cast<uint8_t*>(*reinterpret_cast<void**>(obj)) + obj->unk120;
    CombatBehaviorTrackTarget_LoadGame(ptr2, arg);
}
}   // namespace f4m_14114c7b0

// @f4 0x14114d470
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorEnableBlackboardFlag>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_14114d480 {
// Per-node storage: the entry table base and the index of the selected entry.
struct CombatBehaviorNodeData {
    void* entries;          // +0x00
    char pad[0x118];
    uint32_t entryIndex;    // +0x120
};

extern "C" void CombatBehaviorEnableBlackboardFlag_SaveGame(void* entry, void* array);

// CombatBehaviorTreeNodeObjectBase_SaveGame: CombatBehaviorTreeNodeObjectBase<CombatBehaviorEnableBlackboardFlag>
// virtual function slot 6.  Appends the node's selected entry to the given array.
void CombatBehaviorTreeNodeObjectBase_SaveGame(void*, CombatBehaviorNodeData* node, void* array) {
    CombatBehaviorEnableBlackboardFlag_SaveGame(reinterpret_cast<char*>(node->entries) + node->entryIndex, array);
}
}   // namespace f4m_14114d480

// @f4 0x14114d490
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFaceAngle>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_14114d4a0 {
struct Context;
struct Arg;

// A block with a base pointer and a stored offset at +0x120.  src: reasoned name
struct Blob {
    char* base;
    char unknown008[0x118];
    uint32_t offset;
};

void CombatBehaviorFaceAngle_SaveGame(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void CombatBehaviorTreeNodeObjectBase_SaveGame_2(Context* context, Blob* blob, Arg* arg)
{
    CombatBehaviorFaceAngle_SaveGame(blob->base + blob->offset, arg);
}
}   // namespace f4m_14114d4a0

// @f4 0x14114d600
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorForceSuccess>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_14114d610 {
// Does nothing (an empty override or callback).
void CombatBehaviorTreeNodeObjectBase_SaveGame_7()
{
}
}   // namespace f4m_14114d610

// @f4 0x14114d650
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorMoveToReference>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_14114d660 {
struct Context;
struct Arg;

// A block with a base pointer and a stored offset at +0x120.  src: reasoned name
struct Blob {
    char* base;
    char unknown008[0x118];
    uint32_t offset;
};

void CombatBehaviorFollowPath_SaveGame(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void CombatBehaviorTreeNodeObjectBase_SaveGame_9(Context* context, Blob* blob, Arg* arg)
{
    CombatBehaviorFollowPath_SaveGame(blob->base + blob->offset, arg);
}
}   // namespace f4m_14114d660

// @f4 0x14114d680
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorTrackTarget>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_14114d690 {
struct Context;
struct Arg;

// A block with a base pointer and a stored offset at +0x120.  src: reasoned name
struct Blob {
    char* base;
    char unknown008[0x118];
    uint32_t offset;
};

void CombatBehaviorTrackTarget_SaveGame(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void CombatBehaviorTreeNodeObjectBase_SaveGame_11(Context* context, Blob* blob, Arg* arg)
{
    CombatBehaviorTrackTarget_SaveGame(blob->base + blob->offset, arg);
}
}   // namespace f4m_14114d690

// @f4 0x14114e5e0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorEnableBlackboardFlag>::Update   combatbehaviortreenode.inl:38
namespace f4m_14114e5f0 {
struct CombatBehaviorThread;

class CombatBehaviorNodeVariant;

// src: reasoned name. The behavior thread this OS thread is running, a thread
// local whose slot sits at 0x8f0.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// Moves a behavior thread to the current node's parent node.
void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// Slot 5 of the node's vtable: the node is done, so the running behavior thread
// goes back to its parent node.
void CombatBehaviorTreeNodeObjectBase_Update(CombatBehaviorNodeVariant* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_14114e5f0

// @f4 0x14114e610
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFaceAngle>::Update   combatbehaviortreenode.inl:38
namespace f4m_14114e620 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread14114e620 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorFaceAngle_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode14114e620 {
    void CombatBehaviorTreeNodeObjectBase_Update_2(BehaviorThread14114e620* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode14114e620::CombatBehaviorTreeNodeObjectBase_Update_2(BehaviorThread14114e620* thread)
{
    CombatBehaviorFaceAngle_Update(thread->stack + thread->frameOffset);
}
}   // namespace f4m_14114e620

// @f4 0x14114e660
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorForceSuccess>::Update   combatbehaviortreenode.inl:38
namespace f4m_14114e670 {
struct CombatBehaviorThread;

class CombatBehaviorDecoratorNode;

// src: reasoned name. The behavior thread this OS thread is running, a thread
// local whose slot sits at 0x8f0.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// Moves a behavior thread to the current node's parent node.
void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// Slot 5 of the node's vtable: the node is done, so the running behavior thread
// goes back to its parent node.
void CombatBehaviorTreeNodeObjectBase_Update_7(CombatBehaviorDecoratorNode* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_14114e670

// @f4 0x14114e6a0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorMoveToReference>::Update   combatbehaviortreenode.inl:38
namespace f4m_14114e6b0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread14114e6b0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorFollowPath_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode14114e6b0 {
    void CombatBehaviorTreeNodeObjectBase_Update_9(BehaviorThread14114e6b0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode14114e6b0::CombatBehaviorTreeNodeObjectBase_Update_9(BehaviorThread14114e6b0* thread)
{
    CombatBehaviorFollowPath_Update(thread->stack + thread->frameOffset);
}
}   // namespace f4m_14114e6b0

// @f4 0x14114e6c0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorTrackTarget>::Update   combatbehaviortreenode.inl:38
namespace f4m_14114e6d0 {
// Does nothing (an empty override or callback).
void CombatBehaviorTreeNodeObjectBase_Update_11()
{
}
}   // namespace f4m_14114e6d0

// @f4 0x14114e6d0
// CombatBehaviorTrackTarget::Update   combatbehaviormisc.h:53
namespace f4m_14114e6e0 {
// Does nothing (an empty override or callback).
void CombatBehaviorTrackTarget_Update()
{
}
}   // namespace f4m_14114e6e0

// @f4 0x14114e820
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (__cdecl*)(float),CombatBehaviorExpression<CombatBehaviorFunc1<float (__cdecl*)(SettingT<GameSettingCollection> *),S   combatbehaviortreenode.inl:231
namespace f4m_14114e830 {
struct Other_14114e830
{
    uint8_t unk00[0x20];
    uint32_t state; // 0x20
};

struct Object_14114e830
{
    bool CombatBehaviorTreeConditionalNode_Validate(const Other_14114e830* other) const;
};

// Whether the other object is in state 1.
bool Object_14114e830::CombatBehaviorTreeConditionalNode_Validate(const Other_14114e830* other) const
{
    return other->state == 1;
}
}   // namespace f4m_14114e830

// @f4 0x14114e870
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorEnableBlackboardFlag>::Validate   combatbehaviortreenode.h:89
namespace f4m_14114e880 {
class CombatBehaviorEnableBlackboardFlag;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorBranch_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 1

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorEnableBlackboardFlag>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 1.
bool CombatBehaviorTreeNodeObjectBase_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorEnableBlackboardFlag>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorBranch_Validate(thread);
}
}   // namespace f4m_14114e880

// @f4 0x14114e880
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFaceAngle>::Validate   combatbehaviortreenode.h:89
namespace f4m_14114e890 {
class CombatBehaviorFaceAngle;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFaceAngle>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_2(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFaceAngle>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace f4m_14114e890

// @f4 0x14114e8d0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorForceSuccess>::Validate   combatbehaviortreenode.h:89
namespace f4m_14114e8e0 {
class CombatBehaviorForceSuccess;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorForceSuccess>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_7(CombatBehaviorTreeNodeObjectBase<CombatBehaviorForceSuccess>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace f4m_14114e8e0

// @f4 0x14114e8f0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorMoveToReference>::Validate   combatbehaviortreenode.h:89
namespace f4m_14114e900 {
class CombatBehaviorMoveToReference;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorMoveToReference>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_9(CombatBehaviorTreeNodeObjectBase<CombatBehaviorMoveToReference>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace f4m_14114e900

// @f4 0x14114e910
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorTrackTarget>::Validate   combatbehaviortreenode.h:89
namespace f4m_14114e920 {
class CombatBehaviorTrackTarget;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorTrackTarget>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_11(CombatBehaviorTreeNodeObjectBase<CombatBehaviorTrackTarget>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace f4m_14114e920

// @f4 0x142abdae0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142abdaf0 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142abdaf0

// @f4 0x142abdb00
// `dynamic initializer for 'DEG_180''   bscoremath.h:56
namespace f4m_142abdb10 {
extern float DEG_1_f;
extern float DEG_180_f;

// Derives one global setting from another at startup.
void init_DEG_180()
{
    DEG_180_f = DEG_1_f * 180.0f;
}
}   // namespace f4m_142abdb10

// @f4 0x142abdb20
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142abdb30 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142abdb30

// @f4 0x142bec540
// `CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (__cdecl*)(float),CombatBehaviorExpression<CombatBehaviorFunc1<float (__cdecl*)(SettingT<GameSettingCollection> *),
namespace f4m_142bec550 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad96d8;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type() { BSFixedString_dtor(&DAT_145ad96d8); }
}   // namespace f4m_142bec550

// @f4 0x142bec580
// `CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatState,bool (__cdecl CombatState::*)(void)> > >::GetClassType'::`2'::`dynamic atexit destructor for 'type
namespace f4m_142bec590 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad9698;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_5() { BSFixedString_dtor(&DAT_145ad9698); }
}   // namespace f4m_142bec590

// @f4 0x142bec590
// `CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatState,bool (__cdecl CombatState::*)(void)>,OpNot> > >::GetClassType'::`2':
namespace f4m_142bec5a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad9658;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_6() { BSFixedString_dtor(&DAT_145ad9658); }
}   // namespace f4m_142bec5a0

// @f4 0x142bec5a0
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorEnableBlackboardFlag>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bec5b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad96a8;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_7() { BSFixedString_dtor(&DAT_145ad96a8); }
}   // namespace f4m_142bec5b0

// @f4 0x142bec5b0
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorFaceAngle>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bec5c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad9678;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_8() { BSFixedString_dtor(&DAT_145ad9678); }
}   // namespace f4m_142bec5c0

// @f4 0x142bec600
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorForceSuccess>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bec610 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad96c8;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_13() { BSFixedString_dtor(&DAT_145ad96c8); }
}   // namespace f4m_142bec610

// @f4 0x142bec620
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorMoveToReference>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bec630 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad96b8;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_15() { BSFixedString_dtor(&DAT_145ad96b8); }
}   // namespace f4m_142bec630

// @f4 0x142bec640
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorTrackTarget>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bec650 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad9668;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_17() { BSFixedString_dtor(&DAT_145ad9668); }
}   // namespace f4m_142bec650
