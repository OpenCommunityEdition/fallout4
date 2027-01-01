#include "f4_common.h"
#include <stdint.h>
#include "TESObjectREFR.h"
#include <string.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "TESForm.h"
#include "NiRefObject.h"

// @f4 0x141185fb0
// CombatBehaviorComposite<CombatBehaviorMovementIdle,CombatBehaviorTrackTarget>::CombatBehaviorComposite<CombatBehaviorMovementIdle,CombatBehaviorTrackTarget><float>   combatbehavior.h:113
namespace f4m_141185fc0 {
uint64_t CombatBehaviorIdle_ctor(uint64_t, float);
uint64_t CombatBehaviorTrackTarget_ctor(uint64_t, float, uint8_t);

extern float DAT_142c48d68;

uint64_t CombatBehaviorComposite_ctor(uint64_t arg1, uint64_t arg2)
{
    const float value1 = *reinterpret_cast<const float*>(arg2);
    CombatBehaviorIdle_ctor(arg1, value1);
    const float value3 = DAT_142c48d68;
    CombatBehaviorTrackTarget_ctor(arg1 + 0x8, value3, 1);
    return arg1;
}
}   // namespace f4m_141185fc0

// @f4 0x141186ac0
// CombatBehaviorStack::Allocate<CombatBehaviorComposite<CombatBehaviorMovementIdle,CombatBehaviorTrackTarget> >   combatbehaviorstack.inl:74
namespace f4m_141186ad0 {
uint64_t CombatBehaviorStack_CheckBuffer(uint64_t, uint32_t);
uint64_t CombatBehaviorIdle_ctor(uint64_t, float);
uint64_t CombatBehaviorTrackTarget_ctor(uint64_t, float, uint8_t);

extern float DAT_142c5fdb0;
extern float DAT_142c48d68;

uint64_t CombatBehaviorStack_Allocate(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    CombatBehaviorStack_CheckBuffer(arg1, (value1 + 16));
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = (value1 + 16);
    *reinterpret_cast<uint64_t*>(arg2) = arg1;
    *reinterpret_cast<uint32_t*>(arg2 + 0x8) = value3;
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1);
    if ((static_cast<uint64_t>(value3) + value7) == 0) {
        return arg2;
    }
    const float value8 = DAT_142c5fdb0;
    CombatBehaviorIdle_ctor((static_cast<uint64_t>(value3) + value7), value8);
    const float value10 = DAT_142c48d68;
    CombatBehaviorTrackTarget_ctor((static_cast<uint64_t>(value3) + value7) + 0x8, value10, 1);
    return arg2;
}
}   // namespace f4m_141186ad0

// @f4 0x141186b30
// CombatBehaviorStack::Allocate<CombatBehaviorComposite<CombatBehaviorMovementIdle,CombatBehaviorTrackTarget>,float>   combatbehaviorstack.inl:86
namespace f4m_141186b40 {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorIdle_ctor(void* self, float value);
extern "C" void CombatBehaviorTrackTarget_ctor(void* self, float value, bool flag);
extern "C" float DAT_142c48d68;

struct Cls_141186b40 {
    void* data;
    uint32_t unk08;
    uint32_t unk0c;
};

extern "C" void* CombatBehaviorStack_Allocate_2(Cls_141186b40* self, void** out, float* value)
{
    uint32_t old = self->unk0c;
    uint32_t newSize = old + 0x10;
    CombatBehaviorStack_CheckBuffer(self, newSize);
    uint32_t prev = self->unk0c;
    self->unk0c = newSize;
    *out = self;
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(out) + 8) = prev;
    uint8_t* ptr = static_cast<uint8_t*>(self->data) + prev;
    if (ptr != nullptr) {
        CombatBehaviorIdle_ctor(ptr, *value);
        CombatBehaviorTrackTarget_ctor(ptr + 8, DAT_142c48d68, true);
    }
    return out;
}
}   // namespace f4m_141186b40

// @f4 0x141186db0
// CombatBehaviorTree::CreateObject<CombatBehaviorComposite<CombatBehaviorMovementIdle,CombatBehaviorTrackTarget>,float>   combatbehaviortree.inl:109
namespace f4m_141186dc0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
// Vtable of CombatBehaviorTreeNodeObject1<CombatBehaviorIdle, float>.
extern char DAT_142d73bf8;

// A behaviour-tree node: its vtable and the value copied from the caller.
struct CombatBehaviorTreeNode {
    const void* vtable;
    uint8_t gap_08[0x20];
    uint32_t value;
};

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint32_t size, uint32_t alignment, bool aligned);
void CombatBehaviorTreeNode_ctor(CombatBehaviorTreeNode* node);

// Allocates a 0x30-byte node, runs the base initialiser on it, installs the node's vtable and copies a value.
CombatBehaviorTreeNode* CombatBehaviorTree_CreateObject(const uint32_t* value)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    CombatBehaviorTreeNode* node = static_cast<CombatBehaviorTreeNode*>(MemoryManager_Allocate(&DAT_1438cc980, 0x30, 0, false));
    if (node != 0)
    {
        CombatBehaviorTreeNode_ctor(node);
        node->vtable = &DAT_142d73bf8;
        node->value = *value;
        return node;
    }

    return 0;
}
}   // namespace f4m_141186dc0

// @f4 0x141186f30
// CombatBehaviorStack::Deallocate<CombatBehaviorComposite<CombatBehaviorMovementIdle,CombatBehaviorTrackTarget> >   combatbehaviorstack.inl:138
namespace f4m_141186f40 {
class CombatBehaviorIdle {
    float duration;
    float elapsed;
};

class CombatBehaviorMovementIdle : public CombatBehaviorIdle {};
class CombatTrackTargetAimController;

class CombatBehaviorTrackTarget {
public:
    ~CombatBehaviorTrackTarget();

private:
    CombatTrackTargetAimController* aimController;
};

template <class First, class Second>
class CombatBehaviorComposite {
    First first;
    Second second;
};

class CombatBehaviorStack {
public:
    template <class Object>
    void Deallocate();

private:
    char* buffer;
    uint32_t capacity;
    uint32_t used;
};

typedef CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorTrackTarget> IdleAndTrack;

// src: PC_PDB_2019 0x141186f40
template <>
void CombatBehaviorStack::Deallocate<IdleAndTrack>()
{
    const uint32_t size = sizeof(IdleAndTrack);
    reinterpret_cast<IdleAndTrack*>(buffer + (used - size))->~IdleAndTrack();
    used -= size;
}
}   // namespace f4m_141186f40

// @f4 0x1411871b0
// CombatBehaviorComposite<CombatBehaviorMovementIdle,CombatBehaviorTrackTarget>::CombatBehaviorComposite<CombatBehaviorMovementIdle,CombatBehaviorTrackTarget>   combatbehavior.h:112
namespace f4m_1411871c0 {
uint64_t CombatBehaviorIdle_ctor(uint64_t, float);
uint64_t CombatBehaviorTrackTarget_ctor(uint64_t, float, uint8_t);

extern float DAT_142c5fdb0;
extern float DAT_142c48d68;

uint64_t CombatBehaviorComposite_ctor_2(uint64_t arg1)
{
    const float value1 = DAT_142c5fdb0;
    CombatBehaviorIdle_ctor(arg1, value1);
    const float value3 = DAT_142c48d68;
    CombatBehaviorTrackTarget_ctor(arg1 + 0x8, value3, 1);
    return arg1;
}
}   // namespace f4m_1411871c0

// @f4 0x1411872e0
// CombatBehaviorTreeNodeObject1<CombatBehaviorComposite<CombatBehaviorMovementIdle,CombatBehaviorTrackTarget>,float>::CombatBehaviorTreeNodeObject1<CombatBehaviorComposite<CombatBehaviorMovementIdle,Com   combatbehaviortreenode.h:110
namespace f4m_1411872f0 {
// CombatBehaviorTreeNodeObject1<T, float>: a behavior tree node object holding one float argument.  src: RTTI CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float>
struct CombatBehaviorTreeNodeObject1_CombatBehaviorComposite_CombatBehaviorMovementIdle_CombatBehaviorTrackTarget_float {
    const void* const* vtable;
    uint8_t node[0x20];
    float arg1;
};

// vtable of CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float> (src: RTTI)
extern const void* const DAT_142d73bf8[];
// CombatBehaviorTreeNode base constructor
void CombatBehaviorTreeNode_ctor(void* node);

// src: RTTI: constructor of CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float> (base node, own vtable, the float argument)
CombatBehaviorTreeNodeObject1_CombatBehaviorComposite_CombatBehaviorMovementIdle_CombatBehaviorTrackTarget_float* ConstructCombatBehaviorTreeNodeObject1_CombatBehaviorComposite_CombatBehaviorMovementIdle_CombatBehaviorTrackTarget_float(CombatBehaviorTreeNodeObject1_CombatBehaviorComposite_CombatBehaviorMovementIdle_CombatBehaviorTrackTarget_float* object, const float& arg1)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = DAT_142d73bf8;
    object->arg1 = arg1;
    return object;
}
}   // namespace f4m_1411872f0

// @f4 0x141187390
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorMovementIdle,CombatBehaviorTrackTarget> >::CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorMovementIdle,Co
namespace f4m_1411873a0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d73b98[];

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
    vftable = DAT_142d73b98;
    return this;
}
}   // namespace f4m_1411873a0

// @f4 0x141187770
// CombatBehaviorComposite<CombatBehaviorMovementIdle,CombatBehaviorTrackTarget>::`scalar deleting destructor'
namespace f4m_141187780 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void CombatBehaviorTrackTarget_dtor(void*, int);

void* CombatBehaviorComposite_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    CombatBehaviorTrackTarget_dtor((char*)apArg1 + 8, apArg2);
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
}   // namespace f4m_141187780

// @f4 0x1411877d0
// CombatBehaviorTreeNodeObject1<CombatBehaviorComposite<CombatBehaviorMovementIdle,CombatBehaviorTrackTarget>,float>::`scalar deleting destructor'
namespace f4m_1411877e0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorMovementIdle;

class CombatBehaviorTrackTarget;

template <class T0, class T1> class CombatBehaviorComposite;

template <class T0, class T1> class CombatBehaviorTreeNodeObject1;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject1<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorTrackTarget>, float>* object);  // CombatBehaviorTreeNodeObject1<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorTrackTarget>, float>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject1<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorTrackTarget>, float>'s vtable, .?AV?$CombatBehaviorTreeNodeObject1@V?$CombatBehaviorComposite@VCombatBehaviorMovementIdle@@VCombatBehaviorTrackTarget@@@@M@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject1<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorTrackTarget>, float>* object, unsigned int flags)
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
}   // namespace f4m_1411877e0

// @f4 0x1411878f0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorMovementIdle,CombatBehaviorTrackTarget> >::`scalar deleting destructor'
namespace f4m_141187900 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorMovementIdle;

class CombatBehaviorTrackTarget;

template <class T0, class T1> class CombatBehaviorComposite;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorTrackTarget>>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorTrackTarget>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorTrackTarget>>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@V?$CombatBehaviorComposite@VCombatBehaviorMovementIdle@@VCombatBehaviorTrackTarget@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorTrackTarget>>* object, unsigned int flags)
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
}   // namespace f4m_141187900

// @f4 0x141187bf0
// CombatBehaviorComposite<CombatBehaviorMovementIdle,CombatBehaviorTrackTarget>::Abort   combatbehavior.inl:39
namespace f4m_141187c00 {
// CombatBehaviorComposite_Abort: runs CombatBehaviorThread_Ascend on the thread's current context, and once more when that context's state at
// +0x14C is 1. The context is a thread-local placeholder global; its type is a private stand-in.

struct ThreadContext
{
    uint8_t unknown000[0x14C];
    int32_t state;
};

extern __declspec(thread) ThreadContext* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(ThreadContext* context);

void CombatBehaviorComposite_Abort()
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
    if (CombatBehaviorController_pCurrentThread->state == 1)
        CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_141187c00

// @f4 0x141187c40
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorMovementIdle,CombatBehaviorTrackTarget> >::Abort   combatbehaviortreenode.inl:48
namespace f4m_141187c50 {
struct CombatTask;

struct CombatContext
{
    uint64_t behaviorState[39];
    CombatTask* activeTask;
    CombatTask* previousTask;
    uint32_t flags;
    uint32_t taskState;
};

extern __declspec(thread) CombatContext* CombatBehaviorController_pCurrentThread;
void CombatBehaviorThread_Ascend(CombatContext* context);

void CombatBehaviorTreeNodeObjectBase_Abort()
{
    CombatContext*& context = CombatBehaviorController_pCurrentThread;
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
    if (context->taskState == 1)
        return CombatBehaviorThread_Ascend(context);
}
}   // namespace f4m_141187c50

// @f4 0x141187cc0
// CombatBehaviorComposite<CombatBehaviorMovementIdle,CombatBehaviorTrackTarget>::Enter   combatbehavior.inl:17
namespace f4m_141187cd0 {
void CombatBehaviorMovementIdle_Enter();

void CombatBehaviorComposite_Enter(void)
{
    CombatBehaviorMovementIdle_Enter();
    return;
}
}   // namespace f4m_141187cd0

// @f4 0x141187cd0
// CombatBehaviorTreeNodeObject1<CombatBehaviorComposite<CombatBehaviorMovementIdle,CombatBehaviorTrackTarget>,float>::Enter   combatbehaviortreenode.inl:107
namespace f4m_141187ce0 {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorIdle_ctor(void* self, float value);
extern "C" void CombatBehaviorTrackTarget_ctor(void* self, float value, bool flag);
extern "C" void CombatBehaviorMovementIdle_Enter(void* self);
extern "C" float DAT_142c48d68;

struct Cls_141187ce0 {
    void* data;
    uint8_t unk08[4];
    uint32_t unk0c;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

struct Cls_141187ce0_b {
    uint8_t unk00[0x28];
    float unk28;
};

extern "C" void CombatBehaviorTreeNodeObject1_Enter(Cls_141187ce0_b* self, Cls_141187ce0* a)
{
    uint32_t ebx = a->unk0c + 0x10;
    CombatBehaviorStack_CheckBuffer(a, ebx);
    uint32_t eax = a->unk0c;
    a->unk0c = ebx;
    uint8_t* rbx = reinterpret_cast<uint8_t*>(a->data) + eax;
    if (rbx != nullptr) {
        CombatBehaviorIdle_ctor(rbx, self->unk28);
        CombatBehaviorTrackTarget_ctor(rbx + 8, DAT_142c48d68, true);
    }
    CombatBehaviorMovementIdle_Enter(reinterpret_cast<uint8_t*>(a->data) + a->unk120);
}
}   // namespace f4m_141187ce0

// @f4 0x141187de0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorMovementIdle,CombatBehaviorTrackTarget> >::Exit   combatbehaviortreenode.inl:25
namespace f4m_141187df0 {
// The base of reference-counted engine objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    // Drops one reference; the last one deletes the object.  src: modding community (Buffout 4 PDB)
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

// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    CombatBehaviorStack stack;
};

// src: RTTI (class key)
class CombatBehaviorMovementIdle {
};

// A behavior that keeps watching a target.  src: RTTI (name); layout src: reasoned (8 bytes)
class CombatBehaviorTrackTarget {
public:
    ~CombatBehaviorTrackTarget() { CombatBehaviorTrackTarget_dtor(); }

    // CombatBehaviorTrackTarget::~CombatBehaviorTrackTarget(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorTrackTarget_dtor();

    uint64_t data;
};

// Two behaviors run together.  src: RTTI (name); layout src: reasoned (the second behavior at +8)
template <class First, class Second>
class CombatBehaviorComposite {
public:
    First first;
    uint8_t pad[8 - sizeof(First)];
    Second second;
};

// The part of a behavior tree node that keeps its behavior object on the thread's stack.  src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObjectBase {
public:
    void Exit(CombatBehaviorThread* thread);
};

// Leaves the node: destroys its behavior object on top of the thread's stack.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorTrackTarget>>::Exit(CombatBehaviorThread* thread)
{
    CombatBehaviorStack& stack = thread->stack;
    reinterpret_cast<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorTrackTarget>*>(stack.buffer + (stack.size - static_cast<uint32_t>(sizeof(CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorTrackTarget>))))->~CombatBehaviorComposite();
    stack.size -= sizeof(CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorTrackTarget>);
}
}   // namespace f4m_141187df0

// @f4 0x141187e20
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorMovementIdle,CombatBehaviorTrackTarget> >::GetClassType   combatbehaviortreenode.h:92
namespace f4m_141187e30 {
struct FixedString
{
    const char* text;
};

extern uint32_t DAT_145ad9d38;
extern FixedString DAT_145ad9d30;

void BSFixedString_ctor(FixedString* string, const char* text);
void GetClassType_2_destroy_type();
void atexit_f(void (*cleanup)());

const FixedString* CombatBehaviorTreeNodeObjectBase_GetClassType()
{
    FixedString* nodeName = &DAT_145ad9d30;
    if (!(DAT_145ad9d38 & 1))
    {
        DAT_145ad9d38 |= 1;
        BSFixedString_ctor(nodeName, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type);
    }
    return nodeName;
}
}   // namespace f4m_141187e30

// @f4 0x141187f40
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorMovementIdle,CombatBehaviorTrackTarget> >::GetType   combatbehaviortreenode.h:91
namespace f4m_141187f50 {
extern int DAT_145ad9d38;
extern unsigned char DAT_145ad9d30[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type();

void* CombatBehaviorTreeNodeObjectBase_GetType()
{
    if ((DAT_145ad9d38 & 1) == 0)
    {
        DAT_145ad9d38 = DAT_145ad9d38 | 1;
        BSFixedString_ctor(DAT_145ad9d30, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type);
    }
    return DAT_145ad9d30;
}
}   // namespace f4m_141187f50

// @f4 0x141188170
// CombatBehaviorComposite<CombatBehaviorMovementIdle,CombatBehaviorTrackTarget>::LoadGame   combatbehavior.inl:68
namespace f4m_141188180 {
void CombatBehaviorIdle_LoadGame(void* apThis);
void CombatBehaviorTrackTarget_LoadGame(void* apThis, void* apArg);

void CombatBehaviorComposite_LoadGame(char* apThis, void* apArg)
{
	CombatBehaviorIdle_LoadGame(apThis);
	CombatBehaviorTrackTarget_LoadGame(apThis + 8, apArg);
}
}   // namespace f4m_141188180

// @f4 0x1411881a0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorMovementIdle,CombatBehaviorTrackTarget> >::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_1411881b0 {
extern float DAT_142c5fdb0;
extern float DAT_142c48d68;

void CombatBehaviorStack_CheckBuffer(void* context, uint32_t size);
void CombatBehaviorIdle_ctor(void* object, float scale);
void CombatBehaviorTrackTarget_ctor(void* object, float value, bool flag);
void CombatBehaviorIdle_LoadGame(void* object, void* data);
void CombatBehaviorTrackTarget_LoadGame(void* object, void* data);

struct Builder_1411881b0
{
    uint8_t* base;                   
    uint8_t unk08[4];                
    uint32_t count;                  
    uint8_t unk10[0x110];            
    uint32_t otherOffset;            
};

void CombatBehaviorTreeNodeObjectBase_LoadGame(void* context, Builder_1411881b0* builder, void* data)
{
    uint32_t newCount = builder->count + 0x10;
    CombatBehaviorStack_CheckBuffer(builder, newCount);
    uint32_t oldCount = builder->count;
    builder->count = newCount;

    uint8_t* slot = oldCount + builder->base;
    if (slot != 0) {
        CombatBehaviorIdle_ctor(slot, DAT_142c5fdb0);
        CombatBehaviorTrackTarget_ctor(slot + 8, DAT_142c48d68, true);
    }

    uint8_t* other = builder->otherOffset + builder->base;
    CombatBehaviorIdle_LoadGame(other, data);
    CombatBehaviorTrackTarget_LoadGame(other + 8, data);
}
}   // namespace f4m_1411881b0

// @f4 0x141188270
// CombatBehaviorComposite<CombatBehaviorMovementIdle,CombatBehaviorTrackTarget>::SaveGame   combatbehavior.inl:59
namespace f4m_141188280 {
void CombatBehaviorIdle_SaveGame(void* apThis);
void CombatBehaviorTrackTarget_SaveGame(void* apThis, void* apArg);

void CombatBehaviorComposite_SaveGame(char* apThis, void* apArg)
{
	CombatBehaviorIdle_SaveGame(apThis);
	CombatBehaviorTrackTarget_SaveGame(apThis + 8, apArg);
}
}   // namespace f4m_141188280

// @f4 0x1411882a0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorMovementIdle,CombatBehaviorTrackTarget> >::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_1411882b0 {
uint64_t CombatBehaviorIdle_SaveGame(uint64_t, uint64_t);
uint64_t CombatBehaviorTrackTarget_SaveGame(uint64_t, uint64_t);

uint64_t CombatBehaviorTreeNodeObjectBase_SaveGame(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2 + 0x120);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2);
    CombatBehaviorIdle_SaveGame((static_cast<uint64_t>(value1) + value2), arg3);
    return CombatBehaviorTrackTarget_SaveGame((static_cast<uint64_t>(value1) + value2) + 0x8, arg3);
}
}   // namespace f4m_1411882b0

// @f4 0x1411882f0
// CombatBehaviorComposite<CombatBehaviorMovementIdle,CombatBehaviorTrackTarget>::Update   combatbehavior.inl:28
namespace f4m_141188300 {
void CombatBehaviorIdle_Update();

void CombatBehaviorComposite_Update(void)
{
    CombatBehaviorIdle_Update();
    return;
}
}   // namespace f4m_141188300

// @f4 0x141188300
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorMovementIdle,CombatBehaviorTrackTarget> >::Update   combatbehaviortreenode.inl:38
namespace f4m_141188310 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread141188310 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorIdle_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode141188310 {
    void CombatBehaviorTreeNodeObjectBase_Update(BehaviorThread141188310* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode141188310::CombatBehaviorTreeNodeObjectBase_Update(BehaviorThread141188310* thread)
{
    CombatBehaviorIdle_Update(thread->stack + thread->frameOffset);
}
}   // namespace f4m_141188310

// @f4 0x141188320
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorMovementIdle,CombatBehaviorTrackTarget> >::Validate   combatbehaviortreenode.h:89
namespace f4m_141188330 {
class CombatBehaviorMovementIdle;

class CombatBehaviorTrackTarget;

template <class T0, class T1> class CombatBehaviorComposite;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorTrackTarget>>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorTrackTarget>>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace f4m_141188330

// @f4 0x142bece20
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorMovementIdle,CombatBehaviorTrackTarget> >::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bece30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad9d30;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type() { BSFixedString_dtor(&DAT_145ad9d30); }
}   // namespace f4m_142bece30
