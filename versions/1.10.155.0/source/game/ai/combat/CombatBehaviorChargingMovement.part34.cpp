#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "Actor.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <new>
#include "NiRefObject.h"
#include <algorithm>
#include <type_traits>
#include "NiPoint3A.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <float.h>
#include "NiPoint3.h"
#include "BSPathingLocation.h"
#include "Setting.h"
#include <math.h>
#include <emmintrin.h>
#include "BSScrapArray.h"
#include <stdint.h>
#include <cstdint>
#include <string.h>
#include <atomic>
#include <stddef.h>
#include "BSFixedString.h"
#include <stdlib.h>
#include <cstring>

// @f4 0x140854100
// CombatBehaviorExpression<CombatBehaviorFunc1<float (__cdecl*)(Actor *),CombatBehaviorTree::CombatBehaviorAttacker> >::operator<float> float   combatbehaviorexpression.h:63
namespace f4m_140854110 {
// An object holding a callback pointer first and a sub-object at 0x08.
struct CallbackObject
{
    void (*callback)(void* value);  // 00
    int unk08;                      // 08
    int unk0C;
};

void* CombatBehaviorTree_CombatBehaviorAttacker_op_convert(void* slot);

// Hands the sub-object's value to the object's callback.
void CombatBehaviorExpression_op_lessfloat(CallbackObject* self)
{
    self->callback(CombatBehaviorTree_CombatBehaviorAttacker_op_convert(&self->unk08));
}
}   // namespace f4m_140854110

// @f4 0x140854250
// CombatBehaviorFunc1<float (__cdecl*)(Actor *),CombatBehaviorTree::CombatBehaviorAttacker>::operator<float> float   combatbehaviorexpression.h:99
namespace f4m_140854260 {
struct Actor; // opaque: only its address is passed on

// src: PDB 1.10.155
struct CombatBehaviorAttacker
{
    char m_reserved[8];
};

// src: PDB 1.10.155
struct CombatBehaviorFunc1
{
    float (*Function)(Actor *);         // +0x00
    CombatBehaviorAttacker Data1;       // +0x08
};

// CombatBehaviorTree::CombatBehaviorAttacker::operator Actor *
// src: PDB 1.10.155
extern Actor *CombatBehaviorTree_CombatBehaviorAttacker_op_convert(CombatBehaviorAttacker *pAttacker);

// CombatBehaviorFunc1<float (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>::operator float
// src: PDB 1.10.155
float CombatBehaviorFunc1_op_lessfloat(CombatBehaviorFunc1 *pThis)
{
    Actor *pActor = CombatBehaviorTree_CombatBehaviorAttacker_op_convert(&pThis->Data1);
    return pThis->Function(pActor);
}
}   // namespace f4m_140854260

// @f4 0x140854400
// CombatBehaviorExpression<CombatBehaviorFunc1<bool (__cdecl*)(float),CombatBehaviorExpression<CombatBehaviorFunc<float (__cdecl*)(void)> > > >::operator<bool> bool   combatbehaviorexpression.h:63
namespace f4m_140854410 {
// src: reasoned name. A step: a follow-up to run, and a function applied to the step itself.
struct SelfStep {
    void (*next)();               // 00
    void (*apply)(SelfStep* step);  // 08
};

// src: reasoned name (one instance of a template). Applies the step to itself, then runs the follow-up.
void CombatBehaviorExpression_op_lessbool(SelfStep* step)
{
    step->apply(step);
    step->next();
}
}   // namespace f4m_140854410

// @f4 0x140854510
// CombatBehaviorFunc1<bool (__cdecl*)(float),CombatBehaviorExpression<CombatBehaviorFunc<float (__cdecl*)(void)> > >::operator<bool> bool   combatbehaviorexpression.h:99
namespace f4m_140854520 {
// src: reasoned name. A step: a follow-up to run, and a function applied to the step itself.
struct SelfStep {
    void (*next)();               // 00
    void (*apply)(SelfStep* step);  // 08
};

// src: reasoned name (one instance of a template). Applies the step to itself, then runs the follow-up.
void CombatBehaviorFunc1_op_lessbool(SelfStep* step)
{
    step->apply(step);
    step->next();
}
}   // namespace f4m_140854520

// @f4 0x140854d50
// CombatBehaviorTree::AddValueNode<int>   combatbehaviortree.h:72
namespace f4m_140854d60 {
void CombatBehaviorTree_AddValueNodeT(void* apThis);

void* CombatBehaviorTree_AddValueNode(void* apThis)
{
	CombatBehaviorTree_AddValueNodeT(apThis);
	return apThis;
}
}   // namespace f4m_140854d60

// @f4 0x140854dd0
// CombatBehaviorTree::AddValueNodeF<CombatBehaviorExpression<CombatBehaviorFunc1<float (__cdecl*)(Actor *),CombatBehaviorTree::CombatBehaviorAttacker> > >   combatbehaviortree.h:75
namespace f4m_140854de0 {
void CombatBehaviorTree_AddValueNodeT_5(void* apThis);

void* CombatBehaviorTree_AddValueNodeF(void* apThis)
{
	CombatBehaviorTree_AddValueNodeT_5(apThis);
	return apThis;
}
}   // namespace f4m_140854de0

// @f4 0x140855430
// CombatBehaviorStack::Allocate<CombatBehaviorFallbackSelector<NextChildSelector> >   combatbehaviorstack.inl:74
namespace f4m_140855440 {
struct Result_140855440;

struct Entry_140855440 {
	uint32_t first;
	int marker;
};

struct Buffer_140855440 {
	char* data;
	uint32_t pad8;
	uint32_t size;

	void CombatBehaviorStack_CheckBuffer(uint32_t newSize);
	Result_140855440 CombatBehaviorStack_Allocate_3();
};

struct Result_140855440 {
	Buffer_140855440* buffer;
	uint32_t offset;
};

Result_140855440 Buffer_140855440::CombatBehaviorStack_Allocate_3()
{
	Result_140855440 r;
	uint32_t newSize = size + 8;
	CombatBehaviorStack_CheckBuffer(newSize);
	r.buffer = this;
	r.offset = size;
	size = newSize;
	Entry_140855440* p = (Entry_140855440*)(data + r.offset);
	if (p)
		p->marker = -1;
	return r;
}
}   // namespace f4m_140855440

// @f4 0x140855960
// CombatBehaviorStack::Allocate<CombatBehaviorForceFail>   combatbehaviorstack.inl:74
namespace f4m_140855970 {
struct Pool {
    uint8_t header[0xc];
    uint32_t count;
};

struct Range {
    Pool* pool;
    uint32_t first;
};

void CombatBehaviorStack_CheckBuffer(Pool* pool, uint32_t capacity);

Range* CombatBehaviorStack_Allocate_8(Pool* pool, Range* result) {
    uint32_t newCount = pool->count + 4;
    CombatBehaviorStack_CheckBuffer(pool, newCount);
    uint32_t firstIndex = pool->count;
    result->pool = pool;
    result->first = firstIndex;
    pool->count = newCount;
    return result;
}
}   // namespace f4m_140855970

// @f4 0x140855a70
// CombatBehaviorStack::Allocate<CombatBehaviorRepeat>   combatbehaviorstack.inl:74
namespace f4m_140855a80 {
struct Object;
struct Arg1;
struct Blob2;

struct Arg1;

struct Object
{
	Arg1 CombatBehaviorStack_Allocate_9();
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

struct Blob2
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
};

void CombatBehaviorStack_CheckBuffer(Object*, unsigned int);

Arg1 Object::CombatBehaviorStack_Allocate_9()
{
	unsigned int v0 = this->uc + 0x10;
	CombatBehaviorStack_CheckBuffer(this, v0);
	unsigned int v1 = this->uc;
	Arg1 kResult(this, v1);
	this->uc = (unsigned int)v0;
	Blob2* v2 = (Blob2*)((char*)this->u0 + (unsigned __int64)v1);
	if (v2)
	{
	v2->u0 = 3;
	v2->u4 = 0x3a83126f;
	v2->u8 = 0xff7fffff;
	v2->uc = 0xff7fffff;
	}
	return kResult;
}
}   // namespace f4m_140855a80

// @f4 0x140855b40
// CombatBehaviorStack::Allocate<CombatBehaviorSequence>   combatbehaviorstack.inl:74
namespace f4m_140855b50 {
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

// A behavior that runs its children in order.  src: RTTI (name); layout src: reasoned
class CombatBehaviorSequence {
public:
    CombatBehaviorSequence() : current(0) {}

    // Starts the behavior.  src: reasoned
    void Enter()
    {

    }

    uint32_t current;
};

// Makes room for a CombatBehaviorSequence on top of the stack (rounded up to 4 bytes), constructs it there and returns where it is.
// src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorSequence>()
{
    uint32_t newSize = size + ((sizeof(CombatBehaviorSequence) + 3) & ~3u);
    CombatBehaviorStack_CheckBuffer(newSize);
    ObjectPtr object = { this, size };
    size = newSize;
    new (buffer + object.offset) CombatBehaviorSequence;
    return object;
}
}   // namespace f4m_140855b50

// @f4 0x140856040
// CombatUtilities::CheckDistance<Actor *,NiPoint3>   combatutilities.h:209
namespace f4m_140856050 {
extern "C" {
    float CombatUtilities_CalculateDistanceSquared(void* param1, void* param2);
}

struct TargetObject {
    float unk_field_0;
    uint32_t unk_field_4;
};

void* CombatUtilities_CheckDistance(TargetObject* self, void* param_rdx, void* param_r8) {
    void* param_rax = *(void**)param_rdx;
    float result_xmm0 = CombatUtilities_CalculateDistanceSquared(param_rax, param_r8);
    self->unk_field_4 = 0;
    self->unk_field_0 = result_xmm0;
    return self;
}
}   // namespace f4m_140856050

// @f4 0x140856070
// CombatUtilities::CheckDistance<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR,HandleManager> >,CombatHandlePtr<Actor> >   combatutilities.h:209
namespace f4m_140856080 {
// src: reasoned name. An object whose pointer at +8 is passed on.
struct DataHolder_140856080 {
    void* unk00;  // 00
    void* data;   // 08
};

// src: reasoned name. A float result with a cleared word after it.
struct FloatResult_140856080 {
    float value;     // 00
    uint32_t extra;  // 04
};

float CombatUtilities_CalculateDistanceSquared_2(void* first, void* second);  // computes the value

// src: reasoned name (one instance of a template). Stores the computed float and clears the extra word; returns
// the result.
FloatResult_140856080* CombatUtilities_CheckDistance_2(FloatResult_140856080* result, void* const* first, const DataHolder_140856080* second)
{
    float value = CombatUtilities_CalculateDistanceSquared_2(*first, second->data);
    result->extra = 0;
    result->value = value;
    return result;
}
}   // namespace f4m_140856080

// @f4 0x1408560a0
// CombatUtilities::CheckDistance<CombatHandlePtr<Actor>,CombatHandlePtr<Actor> >   combatutilities.h:209
namespace f4m_1408560b0 {
// src: reasoned name. An object whose pointer at +8 is passed on.
struct DataHolder_1408560b0 {
    void* unk00;  // 00
    void* data;   // 08
};

// src: reasoned name. A float result with a cleared word after it.
struct FloatResult_1408560b0 {
    float value;     // 00
    uint32_t extra;  // 04
};

float CombatUtilities_CalculateDistanceSquared_2(void* first, void* second);  // computes the value

// src: reasoned name (one instance of a template). Stores the computed float and clears the extra word; returns
// the result.
FloatResult_1408560b0* CombatUtilities_CheckDistance_3(FloatResult_1408560b0* result, const DataHolder_1408560b0* first, const DataHolder_1408560b0* second)
{
    float value = CombatUtilities_CalculateDistanceSquared_2(first->data, second->data);
    result->extra = 0;
    result->value = value;
    return result;
}
}   // namespace f4m_1408560b0

// @f4 0x1408560d0
// CombatUtilities::CheckDistance<CombatHandlePtr<Actor>,NiPoint3>   combatutilities.h:209
namespace f4m_1408560e0 {
// src: reasoned name. An object whose pointer at +8 is passed on.
struct DataHolder_1408560e0 {
    void* unk00;  // 00
    void* data;   // 08
};

// src: reasoned name. A float result with a cleared word after it.
struct FloatResult_1408560e0 {
    float value;     // 00
    uint32_t extra;  // 04
};

float CombatUtilities_CalculateDistanceSquared(void* first, void* second);  // computes the value

// src: reasoned name (one instance of a template). Stores the computed float and clears the extra word; returns
// the result.
FloatResult_1408560e0* CombatUtilities_CheckDistance_4(FloatResult_1408560e0* result, const DataHolder_1408560e0* first, void* second)
{
    float value = CombatUtilities_CalculateDistanceSquared(first->data, second);
    result->extra = 0;
    result->value = value;
    return result;
}
}   // namespace f4m_1408560e0

// @f4 0x140856870
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmallArray<CombatDelegateBase,2> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocat   bstscattertable.h:606
namespace f4m_140856880 {
struct ScatterTableEntry140856880
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry140856880* next;
};

struct ScatterTable140856880
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry140856880* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove_140856880(ScatterTable140856880* table, ScatterTableEntry140856880* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry140856880* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry140856880* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry140856880* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140856880

// @f4 0x140856980
// BSTArray<BSTTuple<float,BSTTuple<unsigned int,bool> >,BSScrapArrayAllocator>::ConstructItems<BSTTuple<float,BSTTuple<unsigned int,bool> > const &>   bstarray.inl:1352
namespace f4m_140856990 {
template<class First, class Second>
struct BSTTuple {
    First first;
    Second second;

    BSTTuple(const BSTTuple& other) : first(other.first), second(other.second) {}
};

typedef BSTTuple<float, BSTTuple<unsigned, bool>> MovementEntry;

class ScrapHeap;
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* data;
    unsigned capacity;
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
    template <class P>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template <> template <>
// src: PC_PDB_2019 0x140856990
void BSTArray<MovementEntry, BSScrapArrayAllocator>::ConstructItems<const MovementEntry&>(unsigned aiStartIndex, unsigned aiCount, const MovementEntry& aP0)
{
    MovementEntry* next = static_cast<MovementEntry*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) MovementEntry(aP0);
}
}   // namespace f4m_140856990

// @f4 0x140857680
// CombatBehaviorTree::CreateConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (__cdecl*)(float),CombatBehaviorExpression<CombatBehaviorFunc<float (__cdecl*)(void)> > > > >   combatbehaviortree.inl:178
namespace f4m_140857690 {
// The combat behavior expression templates only have to name the node's
// vtable here; their bodies live in the game's own headers.
template <class T> class CombatBehaviorExpression;
template <class F> class CombatBehaviorFunc;
template <class F, class E> class CombatBehaviorFunc1;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

// Heap context initialiser, and the node base's constructor.
void MemoryManager_UpdateInitState(void* context, void* mode);
void CombatBehaviorTreeNode_ctor(void* object);

// The two function objects a conditional node copies out of its input.
struct CombatBehaviorNodeInput {
    void* condition;
    void* expression;
};

// src: RTTI
template <class Expr>
class CombatBehaviorTreeConditionalNode {
public:
    CombatBehaviorTreeConditionalNode() {}
    virtual void Unknown() {}
    uint8_t baseData[0x20];
    void* condition;
    void* expression;
    bool enabled;
};

typedef CombatBehaviorTreeConditionalNode<
    CombatBehaviorExpression<
        CombatBehaviorFunc1<bool (*)(float),
            CombatBehaviorExpression<CombatBehaviorFunc<float (*)(void)> > > > > CombatBehaviorConditionalNode;

inline void* operator new(size_t, void* where) { return where; }
inline void operator delete(void*, void*) {}

void* CombatBehaviorTree_CreateConditionalNode(CombatBehaviorNodeInput* input, bool flag)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    CombatBehaviorConditionalNode* node =
        static_cast<CombatBehaviorConditionalNode*>(DAT_1438cc980.Allocate(0x40, 0, false));
    if (node) {
        CombatBehaviorTreeNode_ctor(node);
        new (node) CombatBehaviorConditionalNode;
        node->condition = input->condition;
        node->expression = input->expression;
        node->enabled = flag;
        return node;
    }
    return 0;
}
}   // namespace f4m_140857690

// @f4 0x140857980
// CombatBehaviorTree::CreateExpression<float (__cdecl*)(Actor *),CombatBehaviorTree::CombatBehaviorAttacker>   combatbehaviortree.inl:276
namespace f4m_140857990 {
struct Pair {
    void* first;
    uint64_t second;
};

// CombatBehaviorTree_CreateExpression: returns a pair holding the given pointer, copied from a local.  src: reasoned name (placeholder kept)
Pair* CombatBehaviorTree_CreateExpression(Pair* result, void* first)
{
    Pair local;
    local.first = first;
    *result = local;
    return result;
}
}   // namespace f4m_140857990

// @f4 0x140857d60
// CombatBehaviorTree::CreateObject<CombatBehaviorChildSelector<RandomChanceChildSelector> >   combatbehaviortree.inl:100
namespace f4m_140857d70 {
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
class RandomChanceChildSelector;
// src: RTTI
template <class Selector>
class CombatBehaviorChildSelector;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorChildSelector<RandomChanceChildSelector> >::Create();
}   // namespace f4m_140857d70

// @f4 0x140857dd0
// CombatBehaviorTree::CreateObject<CombatBehaviorDynamicSelector<ConditionalChildSelector>,float>   combatbehaviortree.inl:109
namespace f4m_140857de0 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, uint32_t align, bool flag);
extern "C" void CombatBehaviorTreeNode_ctor(void* self);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;
extern "C" uint8_t DAT_142d0b5e8;

struct CombatBehaviorTreeNodeObject1_140857de0 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
};

extern "C" CombatBehaviorTreeNodeObject1_140857de0* CombatBehaviorTree_CreateObject(uint32_t* param)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    CombatBehaviorTreeNodeObject1_140857de0* obj =
        static_cast<CombatBehaviorTreeNodeObject1_140857de0*>(
            MemoryManager_Allocate(&DAT_1438cc980, 0x30, 0, false));
    if (obj != nullptr) {
        CombatBehaviorTreeNode_ctor(obj);
        obj->vtable = &DAT_142d0b5e8;
        obj->unk28 = *param;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_140857de0

// @f4 0x1408582f0
// CombatBehaviorTree::CreateObject<CombatBehaviorForceFail>   combatbehaviortree.inl:100
namespace f4m_140858300 {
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

class CombatBehaviorForceFail;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorForceFail>::Create();
}   // namespace f4m_140858300

// @f4 0x140858360
// CombatBehaviorTree::CreateObject<CombatBehaviorIdle,float>   combatbehaviortree.inl:109
namespace f4m_140858370 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
// Vtable of CombatBehaviorTreeNodeObject1<CombatBehaviorIdle, float>.
extern char DAT_142d0b948;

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
CombatBehaviorTreeNode* CombatBehaviorTree_CreateObject_7(const uint32_t* value)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    CombatBehaviorTreeNode* node = static_cast<CombatBehaviorTreeNode*>(MemoryManager_Allocate(&DAT_1438cc980, 0x30, 0, false));
    if (node != 0)
    {
        CombatBehaviorTreeNode_ctor(node);
        node->vtable = &DAT_142d0b948;
        node->value = *value;
        return node;
    }

    return 0;
}
}   // namespace f4m_140858370

// @f4 0x1408583e0
// CombatBehaviorTree::CreateObject<CombatBehaviorRepeat>   combatbehaviortree.inl:100
namespace f4m_1408583f0 {
struct MemoryManager;

struct BehaviorNode
{
    const void* dispatchTable;
    void* configuration;
    BehaviorNode* parent;
    const char* name;
    uint32_t flags;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* DAT_142d0ac18[];

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
BehaviorNode* CombatBehaviorTreeNode_ctor(BehaviorNode* node);

BehaviorNode* CombatBehaviorTree_CreateObject_8()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    BehaviorNode* node = static_cast<BehaviorNode*>(
        MemoryManager_Allocate(&DAT_1438cc980, sizeof(BehaviorNode), 0, false));
    if (node)
    {
        CombatBehaviorTreeNode_ctor(node);
        node->dispatchTable = DAT_142d0ac18;
        return node;
    }
    return 0;
}
}   // namespace f4m_1408583f0

// @f4 0x1408584c0
// CombatBehaviorTree::CreateObject<CombatBehaviorSequence>   combatbehaviortree.inl:100
namespace f4m_1408584d0 {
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

class CombatBehaviorSequence;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorSequence>::Create();
}   // namespace f4m_1408584d0

// @f4 0x1408588d0
// CombatBehaviorStack::Deallocate<CombatBehaviorDynamicSelector<ConditionalChildSelector> >   combatbehaviorstack.inl:138
namespace f4m_1408588e0 {
struct Object;
struct Object2;

struct Object
{
    void* __restrict m0; // +0x0
    uint8_t pad8[0x4];
    int mc; // +0xc
};

struct Object2
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorThread_dtor(void*, Object2*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void CombatBehaviorStack_Deallocate(Object* apArg1)
{
    auto t1 = (uint8_t*)apArg1->m0;
    Object2* sub = (Object2*)(t1 + ((unsigned __int64)(unsigned int)(apArg1->mc - 0x20)));
    if (sub->m8 != 0)
    {
        void* value2 = sub->m8;
        CombatBehaviorThread_dtor(sub->m8, sub);
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, value2, 0);
    }
    apArg1->mc += -0x20;
}
}   // namespace f4m_1408588e0

// @f4 0x140858de0
// Find<BSFastNavmeshEdgeHandle,ArrayEqualFunctor<BSFastNavmeshEdgeHandle,BSFastNavmeshEdgeHandle>,BSTArrayHeapAllocator,BSFastNavmeshEdgeHandle>   bstarrayalg.h:197
namespace f4m_140858df0 {
struct SearchEntry
{
    uint64_t key;
    uint16_t subKey;
    uint8_t unknown00A[0x6];
    uint32_t value;
};

struct SearchArray
{
    SearchEntry* entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

struct SearchValue
{
    uint64_t key;
    uint16_t subKey;
    uint8_t unknown00A[0x6];
    uint32_t value;
};

int Find_f(SearchArray* object, SearchValue* target, uint32_t startIndex)
{
    uint32_t count = object->count;
    int result = -1;
    uint32_t index = startIndex;
    for (; index < count; ++index)
    {
        if (result != -1)
            break;
        if (object->entries[index].key == target->key &&
            object->entries[index].subKey == target->subKey &&
            object->entries[index].value == target->value)
            result = index;
    }
    return result;
}
}   // namespace f4m_140858df0

// @f4 0x140858f80
// FindFirstGreaterEqualSorted<BSTTuple<float,BSTTuple<unsigned int,bool> >,TupleUtils::FirstObjectSortingFunctor<float,BSTTuple<unsigned int,bool> >,BSScrapArrayAllocator,BSTTuple<float,BSTTuple<unsigne   bstarrayalg.inl:262
namespace f4m_140858f90 {
// A pair of values.  src: modding community (Buffout 4 PDB)
template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

class ScrapHeap;

template <class T, class Allocator>
class BSTArray;

// BSTArray<BSTTuple<float, BSTTuple<uint32_t, bool>>, BSScrapArrayAllocator>
template <>
class BSTArray<BSTTuple<float, BSTTuple<uint32_t, bool>>, BSScrapArrayAllocator> : public BSScrapArrayAllocator, public BSTArrayBase {
};

namespace TupleUtils {
// Orders two pairs by their first values.  src: modding community (Buffout 4 PDB)
template <class T1, class T2>
struct FirstObjectSortingFunctor {
    int32_t operator()(const BSTTuple<T1, T2>& a, const BSTTuple<T1, T2>& b) const
    {
        if (a.first > b.first) {
            return 1;
        }
        if (b.first > a.first) {
            return -1;
        }
        return 0;
    }
};
}

// FindFirstGreaterEqualSorted  // src: modding community (Buffout 4 PDB)
template <class T, class Functor, class Allocator, class Key>
uint32_t FindFirstGreaterEqualSorted(BSTArray<T, Allocator>& array, Key& key, Functor& compare);

// Returns the index of the item that compares equal to key in a sorted array, or else the index where key would go.
// src: modding community (Buffout 4 PDB)
template <>
uint32_t FindFirstGreaterEqualSorted<BSTTuple<float, BSTTuple<uint32_t, bool>>, TupleUtils::FirstObjectSortingFunctor<float, BSTTuple<uint32_t, bool>>, BSScrapArrayAllocator, BSTTuple<float, BSTTuple<uint32_t, bool>>>(BSTArray<BSTTuple<float, BSTTuple<uint32_t, bool>>, BSScrapArrayAllocator>& array, BSTTuple<float, BSTTuple<uint32_t, bool>>& key, TupleUtils::FirstObjectSortingFunctor<float, BSTTuple<uint32_t, bool>>& compare)
{
    int32_t found = -1;
    int32_t low = 0;
    if (array.size) {
        int32_t high = array.size - 1;
        while (low <= high && found == -1) {
            uint32_t mid = low + ((high - low) >> 1);
            BSTTuple<float, BSTTuple<uint32_t, bool>>& item = static_cast<BSTTuple<float, BSTTuple<uint32_t, bool>>*>(array.data)[mid];
            int32_t order = compare(key, item);
            if (order < 0) {
                high = mid - 1;
            } else if (order > 0) {
                low = mid + 1;
            } else {
                found = mid;
            }
        }
    }
    if (found == -1) {
        found = low;
    }
    return found;
}
}   // namespace f4m_140858f90

// @f4 0x140859000
// FindFirstGreaterEqualSorted<BSTTuple<float,BSTTuple<unsigned int,bool> >,TupleUtils::FirstObjectSortingFunctor<float,BSTTuple<unsigned int,bool> >,BSScrapArrayAllocator,BSTTuple<float,BSTTuple<unsigne   bstarrayalg.inl:210
namespace f4m_140859010 {
template <class First, class Second>
struct BSTTuple {
    First first;
    Second second;
};

class ScrapHeap;

// The block of a BSTArray that lives on a scrap heap.
class BSScrapArrayAllocator {
public:
    ScrapHeap* m_pHeap;
    void* m_pData;
    uint32_t m_uiCapacity;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }
    bool QEmpty() const { return size == 0; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->m_pData)[auiIndex]; }
};

namespace TupleUtils {
// Orders tuples by their first member.
template <class First, class Second>
struct FirstObjectSortingFunctor {
    bool operator()(const BSTTuple<First, Second>& arLeft, const BSTTuple<First, Second>& arRight) const
    {
        return arRight.first > arLeft.first;
    }
};
}

// The search itself; the caller has already cleared the exact-match flag.
template <class T, class Functor, class Allocator, class Value>
__forceinline unsigned int FindFirstGreaterEqualSortedImpl(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor,
                                                           bool& arbFoundExact)
{
    int iFound = -1;
    int iLow = 0;
    if (arArray.QEmpty()) {
        return iLow;
    }
    int iHigh = arArray.QSize() - 1;
    while (iLow <= iHigh && iFound == -1) {
        const int iMid = iLow + ((iHigh - iLow) >> 1);
        if (!arFunctor(arArray[iMid], arValue)) {
            if (arFunctor(arValue, arArray[iMid])) {
                iHigh = iMid - 1;
            } else {
                iFound = iMid;
                arbFoundExact = true;
            }
        } else {
            iLow = iMid + 1;
        }
    }
    if (iFound != -1) {
        return iFound;
    }
    return iLow;
}

// Finds the place of a value in a sorted array: the index of an equal item when there is one, otherwise the index
// of the first greater item.
// src: PC_PDB_2019 0x140859010
template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    return FindFirstGreaterEqualSortedImpl(arArray, arValue, arFunctor, arbFoundExact);
}

typedef BSTTuple<unsigned int, bool> SearchValue;
typedef BSTTuple<float, SearchValue> FloatTuple;

template unsigned int FindFirstGreaterEqualSorted<FloatTuple, TupleUtils::FirstObjectSortingFunctor<float, SearchValue>, BSScrapArrayAllocator, FloatTuple>(
    const BSTArray<FloatTuple, BSScrapArrayAllocator>&, const FloatTuple&, const TupleUtils::FirstObjectSortingFunctor<float, SearchValue>&, bool&);


}   // namespace f4m_140859010

// @f4 0x1408592a0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTTuple<unsigned char,bool>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:1505
namespace f4m_1408592b0 {
extern "C" {
    void BSCRC32_GenerateCRC(void* outHash, uint32_t key, int seed);
    bool BSTScatterTableKernel_SetAt(void* tbl, void* entries, uint32_t hash, const uint32_t* keyPtr, const uint32_t* valPtr, void* outCreated);
    void BSTScatterTableBase_Rehash(void* tbl);
}

struct Entry_1408592b0 {
    uint32_t key;
    uint32_t val;
    Entry_1408592b0* next;
};

struct Table_1408592b0 {
    uint32_t pad00;
    uint32_t capacity;
    uint64_t pad08[3];
    Entry_1408592b0* entries;

    void InsertOrGrow(const uint32_t& k, const uint32_t& v)
    {
        uint32_t h;
        bool created;
        BSCRC32_GenerateCRC(&h, k, 0);
        uint32_t hh = h;
        if (!BSTScatterTableKernel_SetAt(this, entries, hh, &k, &v, &created)) {
            do {
                BSTScatterTableBase_Rehash(this);
            } while (!BSTScatterTableKernel_SetAt(this, entries, hh, &k, &v, &created));
        }
    }
};

struct Outer_1408592b0 {
    uint64_t pad0;
    Table_1408592b0 tbl;
};

struct DstWrap_1408592b0 {
    Outer_1408592b0* inner;
};


struct SrcTable_1408592b0 {
    uint32_t pad00;
    uint32_t capacity;
    uint64_t pad08[3];
    Entry_1408592b0* entries;

    // src: reasoned name
    void ScatterTable_CopyTo_1408592b0(DstWrap_1408592b0* dst);
};


// Copies all occupied 16-byte scatter-table entries into a destination wrapper table.
void SrcTable_1408592b0::ScatterTable_CopyTo_1408592b0(DstWrap_1408592b0* dst)
{
    Entry_1408592b0* cur = NULL;
    Entry_1408592b0* end = NULL;
    if (entries) {
        cur = entries;
        end = entries + capacity;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    Entry_1408592b0* end2 = entries ? entries + capacity : NULL;
    while (cur != end2) {
        dst->inner->tbl.InsertOrGrow(cur->key, cur->val);
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
}
}   // namespace f4m_1408592b0

// @f4 0x140859490
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmallArray<CombatDelegateBase,2> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocat   bstscattertable.h:342
namespace f4m_1408594a0 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace f4m_1408594a0

// @f4 0x14085a720
// IsInArray<BSFastNavmeshEdgeHandle,ArrayEqualFunctor<BSFastNavmeshEdgeHandle,BSFastNavmeshEdgeHandle>,BSTArrayHeapAllocator,BSFastNavmeshEdgeHandle>   bstarrayalg.h:305
namespace f4m_14085a730 {
struct Element_14085a730 {
    uint64_t unk00;
    uint16_t unk08;
    uint16_t pad0a;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t pad14;
};

struct Container_14085a730 {
    Element_14085a730* data;
    uint32_t unk08;
    uint32_t pad0c;
    uint32_t count;
};

extern "C" bool IsInArray_f(Container_14085a730* self, const Element_14085a730* key)
{
    uint32_t count = self->count;
    int32_t found = -1;
    uint32_t i = 0;
    if (count != 0) {
        uint64_t offset = 0;
        do {
            if (found != -1) {
                break;
            }
            Element_14085a730* elem = reinterpret_cast<Element_14085a730*>(
                reinterpret_cast<uint8_t*>(self->data) + offset);
            if (elem->unk00 == key->unk00 &&
                elem->unk08 == key->unk08 &&
                elem->unk10 == key->unk10) {
                found = static_cast<int32_t>(i);
            }
            ++i;
            offset += 0x18;
        } while (i < count);
    }
    return found != -1;
}
}   // namespace f4m_14085a730

// @f4 0x14085a790
// IsInArray<BSFastNavmeshEdgeHandle,BSTArrayHeapAllocator,BSFastNavmeshEdgeHandle>   bstarrayalg.h:310
namespace f4m_14085a7a0 {
struct Element_14085a730 {
    uint64_t unk00;
    uint16_t unk08;
    uint16_t pad0a;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t pad14;
};

struct Container_14085a730 {
    Element_14085a730* data;
    uint32_t unk08;
    uint32_t pad0c;
    uint32_t count;
};

extern "C" bool IsInArray_2(Container_14085a730* self, const Element_14085a730* key)
{
    uint32_t count = self->count;
    int32_t found = -1;
    uint32_t i = 0;
    if (count != 0) {
        uint64_t offset = 0;
        do {
            if (found != -1) {
                break;
            }
            Element_14085a730* elem = reinterpret_cast<Element_14085a730*>(
                reinterpret_cast<uint8_t*>(self->data) + offset);
            if (elem->unk00 == key->unk00 &&
                elem->unk08 == key->unk08 &&
                elem->unk10 == key->unk10) {
                found = static_cast<int32_t>(i);
            }
            ++i;
            offset += 0x18;
        } while (i < count);
    }
    return found != -1;
}
}   // namespace f4m_14085a7a0

// @f4 0x14085a800
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,IBSTCreator<CombatObjectBase> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsigne   bstscattertable.h:962
namespace f4m_14085a810 {
typedef void (*VisitFn)(void* key, void* val);

void BSTScatterTableBase_KillTable(void* self, VisitFn fn, bool resetCount)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint8_t* entries = *reinterpret_cast<uint8_t**>(base + 0x3018);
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
            *reinterpret_cast<void**>(base + 0x3018) = nullptr;
        }
    } else {
        *reinterpret_cast<uint32_t*>(base + 0x4) = 0;
    }
    uint32_t cap = *reinterpret_cast<uint32_t*>(base + 0x4);
    *reinterpret_cast<uint32_t*>(base + 0x8) = cap;
    *reinterpret_cast<uint32_t*>(base + 0xc) = cap;
}
}   // namespace f4m_14085a810

// @f4 0x14085a890
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTTuple<unsigned char,bool>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:962
namespace f4m_14085a8a0 {
extern "C" void MemoryManager_UpdateInitState(void *pool, int *state);
extern "C" void MemoryManager_Deallocate(void *pool, void *block, unsigned int mode);
extern "C" int DAT_1438cce00;
extern "C" unsigned char DAT_1438cc980[8];

struct NodeStub
{
    unsigned int unk00;
    unsigned int field4;
    void *field8;
};

struct OwnerStub
{
    unsigned int unk00;
    unsigned int count;
    unsigned int field8;
    unsigned int fieldC;
    void *unk10;
    void *unk18;
    NodeStub *list;

    void BSTScatterTableBase_KillTable_2(void (*callback)(NodeStub *, unsigned int *), unsigned char freeFlag);
};

// src: reasoned name - runs a callback over each list node, optionally frees the block, and resets the counts.
void OwnerStub::BSTScatterTableBase_KillTable_2(void (*callback)(NodeStub *, unsigned int *), unsigned char freeFlag)
{
    NodeStub *node = this->list;

    if (node != 0) {
        unsigned int count = this->count;
        while (count != 0) {
            --count;
            if (node->field8 != 0) {
                callback(node, &node->field4);
                node->field8 = 0;
            }
            ++node;
        }

        if (freeFlag) {
            void *block = this->list;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
            this->count = 0;
            this->list = 0;
        }
    } else {
        this->count = 0;
    }

    unsigned int c = this->count;
    this->field8 = c;
    this->fieldC = c;
}
}   // namespace f4m_14085a8a0

// @f4 0x14085a950
// CombatObjectT<CombatObject,CombatObjectSaveLoadManager,BGSSaveGameBuffer,BGSLoadGameBuffer>::Load<CombatAimController>   combatobject.h:47
namespace f4m_14085a960 {
// src: modding community (an NiRefObject seen through its first two virtual slots: destructor, then DeleteThis;
// reference count at +8). Named apart from the NiRefObject stand-ins already in these units.
class CountedRefObject {
public:
    virtual ~CountedRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct CountedRefHolder {
    CountedRefObject* object;
};

CountedRefObject* CombatObjectT_Load(void* owner);  // the owner's object

// src: reasoned name (one instance of a getter-into-NiPointer template). Stores the owner's object into the
// counted reference, taking a reference to it and dropping the old one.
void CombatObjectT_Load_2(void* owner, CountedRefHolder* result)
{
    CountedRefObject* object = CombatObjectT_Load(owner);
    CountedRefObject* old = result->object;
    if (old != object) {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
        result->object = object;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
}
}   // namespace f4m_14085a960

// @f4 0x14085aa10
// CombatObjectT<CombatObject,CombatObjectSaveLoadManager,BGSSaveGameBuffer,BGSLoadGameBuffer>::Load<CombatDisableAimController>   combatobject.h:47
namespace f4m_14085aa20 {
// src: modding community (an NiRefObject seen through its first two virtual slots: destructor, then DeleteThis;
// reference count at +8). Named apart from the NiRefObject stand-ins already in these units.
class CountedRefObject {
public:
    virtual ~CountedRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct CountedRefHolder {
    CountedRefObject* object;
};

CountedRefObject* CombatObjectT_Load(void* owner);  // the owner's object

// src: reasoned name (one instance of a getter-into-NiPointer template). Stores the owner's object into the
// counted reference, taking a reference to it and dropping the old one.
void CombatObjectT_Load_5(void* owner, CountedRefHolder* result)
{
    CountedRefObject* object = CombatObjectT_Load(owner);
    CountedRefObject* old = result->object;
    if (old != object) {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
        result->object = object;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
}
}   // namespace f4m_14085aa20

// @f4 0x14085ab50
// CombatObjectT<CombatObject,CombatObjectSaveLoadManager,BGSSaveGameBuffer,BGSLoadGameBuffer>::Load<CombatTargetSelectorPreferred>   combatobject.h:47
namespace f4m_14085ab60 {
// src: modding community (an NiRefObject seen through its first two virtual slots: destructor, then DeleteThis;
// reference count at +8). Named apart from the NiRefObject stand-ins already in these units.
class CountedRefObject {
public:
    virtual ~CountedRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct CountedRefHolder {
    CountedRefObject* object;
};

CountedRefObject* CombatObjectT_Load(void* owner);  // the owner's object

// src: reasoned name (one instance of a getter-into-NiPointer template). Stores the owner's object into the
// counted reference, taking a reference to it and dropping the old one.
void CombatObjectT_Load_10(void* owner, CountedRefHolder* result)
{
    CountedRefObject* object = CombatObjectT_Load(owner);
    CountedRefObject* old = result->object;
    if (old != object) {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
        result->object = object;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
}
}   // namespace f4m_14085ab60

// @f4 0x14085ab90
// CombatObjectT<CombatSharedObject,CombatObjectSharedSaveLoadManager,BGSSaveGameBuffer,BGSLoadGameBuffer>::LoadPointer<CombatMovementRequest>   combatobject.h:52
namespace f4m_14085aba0 {
// An intrusive reference-counted object whose disposal is chosen by the vtable.
struct RefCounted
{
    virtual void retain() = 0;
    virtual void dispose() = 0;

    volatile long refCount;
};

RefCounted* CombatObjectT_LoadPointer(void* arg, RefCounted** slot);

extern "C" long _InterlockedIncrement(volatile long* Addend);
extern "C" long _InterlockedDecrement(volatile long* Addend);

// Replaces the reference-counted pointer held in *slot, disposing the old value when its last reference goes away.
void CombatObjectT_LoadPointer_2(void* arg, RefCounted** slot)
{
    RefCounted* newPtr = CombatObjectT_LoadPointer(arg, slot);
    RefCounted* oldPtr = *slot;
    if (oldPtr != newPtr)
    {
        if (newPtr)
            _InterlockedIncrement(&newPtr->refCount);
        *slot = newPtr;
        if (oldPtr)
        {
            if (_InterlockedDecrement(&oldPtr->refCount) == 0)
                oldPtr->dispose();
        }
    }
}
}   // namespace f4m_14085aba0

// @f4 0x14085ac00
// RemoveAllEqual<CombatDelegateBase,ArrayEqualFunctor<CombatDelegateBase,CombatPtr>,BSTSmallArrayHeapAllocator<48>,CombatPtr>   bstarrayalg.h:428
namespace f4m_14085ac10 {
class CombatPtr {
public:
    const void* pPointer;
    unsigned int uiOffset;
};

class CombatDelegateBase {
public:
    bool operator==(const CombatPtr& other) const {
        return Object.pPointer == other.pPointer && Object.uiOffset == other.uiOffset;
    }

    CombatPtr Object;       // inferred name
    void (*pCallback)();    // inferred callback type and name
};

template<class T, class Value>
struct ArrayEqualFunctor {
    bool operator()(const T& item, const Value& value) const { return item == value; }
};

template<unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    template<class T> T* GetData() {
        return static_cast<T*>((uiCapacity >> 31) ? static_cast<void*>(&kData) : kData.pHeapBuffer);
    }

    uint32_t uiCapacity;
    union Data {
        void* pHeapBuffer;
        char cLocalBuffer[N];   // stores the array elements while they fit locally
    } kData;
};

template<class T>
class BSTArrayIterator {
public:
    BSTArrayIterator(T* entry) : pEntry(entry) {}
    bool operator!=(const BSTArrayIterator& rhs) const { return pEntry != rhs.pEntry; }
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }

    T* pEntry;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() { return size == 0 ? 0 : GetData<T>(); }
    BSTArrayIterator<T> end() { return size == 0 ? 0 : GetData<T>() + size; }

    BSTArrayIterator<T> IteratorAt(unsigned int index) {
        return size == 0 ? 0 : GetData<T>() + index;
    }

    unsigned int IndexOf(BSTArrayIterator<T> item) {
        return static_cast<unsigned int>(item.pEntry - GetData<T>());
    }

    void Remove(unsigned int index, unsigned int count) {
        if (count == size) {
            if (GetData<T>())
                size = 0;
        } else {
            unsigned int trailingCount = size - index - count;
            MoveItems(GetData<T>(), index, index + count, trailingCount, sizeof(T));
            size -= count;
        }
    }

};

// src: PC_PDB_2019 0x14085ac10
template<class T, class Functor, class Allocator, class Value>
unsigned int RemoveAllEqual(BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor)
{
    unsigned int originalSize = arArray.size;
    for (BSTArrayIterator<T> item = arArray.begin(); item != arArray.end();) {
        if (arFunctor(*item, arValue)) {
            unsigned int index = arArray.IndexOf(item);
            arArray.Remove(index, 1);
            item = arArray.IteratorAt(index);
        } else
            ++item;
    }
    return originalSize - arArray.size;
}

template unsigned int RemoveAllEqual<CombatDelegateBase, ArrayEqualFunctor<CombatDelegateBase, CombatPtr>,
    BSTSmallArrayHeapAllocator<48>, CombatPtr>(BSTArray<CombatDelegateBase, BSTSmallArrayHeapAllocator<48> >&,
    const CombatPtr&, const ArrayEqualFunctor<CombatDelegateBase, CombatPtr>&);
}   // namespace f4m_14085ac10

// @f4 0x14085af80
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmallArray<CombatDelegateBase,2> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocat   bstscattertable.h:438
namespace f4m_14085af90 {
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
bool BSTScatterTableKernel_SetAt_2(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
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
}   // namespace f4m_14085af90

// @f4 0x14085b0f0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IBSTCreator<CombatObjectBase> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsig   bstscattertable.h:438
namespace f4m_14085b100 {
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

extern HashEntry* BSTScatterTableKernel_GetNewEntry_2(HashTable* table, HashEntry* entries);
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
bool BSTScatterTableKernel_SetAt_3(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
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
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_2(table, entries);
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
}   // namespace f4m_14085b100

// @f4 0x14085b420
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmallArray<CombatDelegateBase,2> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator   bstscattertable.h:1058
namespace f4m_14085b430 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_2(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_2(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_2(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_2(object);
}
}   // namespace f4m_14085b430

// @f4 0x14085b4b0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,IBSTCreator<CombatObjectBase> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsigne   bstscattertable.h:1058
namespace f4m_14085b4c0 {
extern "C" {
void BSCRC32_GenerateCRC(unsigned int* outSlot, unsigned int, unsigned int);
unsigned char BSTScatterTableKernel_SetAt_3(void* self, void* list, unsigned int index, void* item, void* arg5, void* arg6);
void BSTScatterTableBase_Rehash_3(void* self);
}

struct EntryOwner_14085b4c0
{
    char pad_0[0x3018];
    void* entryList_3018;
};

// src: reasoned name
unsigned char ResolveEntryAndInvoke_14085b4c0(EntryOwner_14085b4c0* self, void** item, void* arg3, void* arg4)
{
    unsigned int slot;
    unsigned int index;
    unsigned char result;

    BSCRC32_GenerateCRC(&slot, *(unsigned int*)item, 0);
    index = slot;
    result = BSTScatterTableKernel_SetAt_3(self, self->entryList_3018, index, item, arg3, arg4);
    while (result == 0)
    {
        BSTScatterTableBase_Rehash_3(self);
        result = BSTScatterTableKernel_SetAt_3(self, self->entryList_3018, index, item, arg3, arg4);
    }
    return result;
}
}   // namespace f4m_14085b4c0

// @f4 0x14085b550
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTTuple<unsigned char,bool>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:1058
namespace f4m_14085b560 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_2(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash(object);
}
}   // namespace f4m_14085b560

// @f4 0x14085b5e0
// SortedInsert<BSTTuple<float,BSTTuple<unsigned int,bool> >,TupleUtils::FirstObjectSortingFunctor<float,BSTTuple<unsigned int,bool> >,BSScrapArrayAllocator>   bstarrayalg.inl:336
namespace f4m_14085b5f0 {
class SortedArray;
struct ArrayEntry;

extern int32_t FindFirstGreaterEqualSorted_f(const SortedArray* entries, const ArrayEntry& entry);
extern void BSTArray_Insert(SortedArray* entries, uint32_t index, const ArrayEntry& entry);

int32_t SortedInsert_f(SortedArray* entries, const ArrayEntry& entry)
{
    const int32_t index = FindFirstGreaterEqualSorted_f(entries, entry);
    if (index != -1)
        BSTArray_Insert(entries, index, entry);
    return index;
}
}   // namespace f4m_14085b5f0

// @f4 0x14085b620
// CombatBehaviorStack::StoreData<CombatBehaviorThread::ObjectPtr>   combatbehaviorstack.inl:150
namespace f4m_14085b630 {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);

struct Buf_14085b630 {
    uint8_t* data;
    uint32_t unk08;
    uint32_t size;
};

extern "C" void CombatBehaviorStack_StoreData(Buf_14085b630* self, const void* src)
{
    uint32_t oldSize = self->size;
    uint32_t newSize = oldSize + 0x10;
    CombatBehaviorStack_CheckBuffer(self, newSize);
    uint32_t prev = self->size;
    self->size = newSize;
    uint8_t* dest = self->data + prev;
    const uint64_t* s = static_cast<const uint64_t*>(src);
    *reinterpret_cast<uint64_t*>(dest) = s[0];
    *reinterpret_cast<uint64_t*>(dest + 8) = s[1];
}
}   // namespace f4m_14085b630

// @f4 0x14085ca30
// BSScrapArray<BSTTuple<float,BSTTuple<unsigned int,bool> > >::BSScrapArray<BSTTuple<float,BSTTuple<unsigned int,bool> > >   bsscraparray.inl:35
namespace f4m_14085ca40 {
// A BSTArray of 0xc-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArrayC : public BSScrapArrayAllocator, public BSTArrayBase {
};

void BSTArrayBase_ctor(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::BSScrapArray(uint32_t), one instance of the template, written out as a
// free function). Starts empty on the scrap heap and reserves room for the given number of 0xc-byte items.
ScrapArrayC* BSScrapArray_ctor(ScrapArrayC* array, uint32_t count)
{
    array->heap = 0;
    array->data = 0;
    array->capacity = 0;
    BSTArrayBase_ctor(array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    BSTArrayBase_InitialReserve(array, allocator, count, 0xc);
    return array;
}
}   // namespace f4m_14085ca40

// @f4 0x14085cb10
// BSTArray<CombatStaticBlackboardMemberBase const *,BSTArrayHeapAllocator>::BSTArray<CombatStaticBlackboardMemberBase const *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_14085cb20 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_14085cb20

// @f4 0x14085cb30
// BSTArray<BSTTuple<float,BSTTuple<unsigned int,bool> >,BSScrapArrayAllocator>::BSTArray<BSTTuple<float,BSTTuple<unsigned int,bool> >,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_14085cb40 {
// A BSTArray of 0xc-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArrayC : public BSScrapArrayAllocator, public BSTArrayBase {
};

void BSTArrayBase_ctor(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::BSScrapArray(uint32_t), one instance of the template, written out as a
// free function). Starts empty on the scrap heap and reserves room for the given number of 0xc-byte items.
ScrapArrayC* BSTArray_ctor_2(ScrapArrayC* array, uint32_t count)
{
    array->heap = 0;
    array->data = 0;
    array->capacity = 0;
    BSTArrayBase_ctor(array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    BSTArrayBase_InitialReserve(array, allocator, count, 0xc);
    return array;
}
}   // namespace f4m_14085cb40

// @f4 0x14085cc10
// BSTArray<CombatDelegateBase,BSTSmallArrayHeapAllocator<48> >::BSTArray<CombatDelegateBase,BSTSmallArrayHeapAllocator<48> >   bstarray.inl:43
namespace f4m_14085cc20 {
void BSTArrayBase_ctor(uint32_t*);

struct Object {
    uint32_t flags;
};

void* BSTArray_ctor_4(Object* obj)
{
    obj->flags = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint32_t*>(reinterpret_cast<uintptr_t>(obj) + 0x38));
    return obj;
}
}   // namespace f4m_14085cc20

// @f4 0x14085cd00
// BSTDefaultScatterTable<unsigned int,BSTTuple<unsigned char,bool> >::BSTDefaultScatterTable<unsigned int,BSTTuple<unsigned char,bool> >   bstscattertable.h:1679
namespace f4m_14085cd10 {
void BSTScatterTableBase_ctor(void* apThis);

void* BSTDefaultScatterTable_ctor(void* apThis)
{
	BSTScatterTableBase_ctor(apThis);
	return apThis;
}
}   // namespace f4m_14085cd10

// @f4 0x14085ce30
// BSTHashMap<unsigned int,BSTTuple<unsigned char,bool>,BSTDefaultScatterTable>::BSTHashMap<unsigned int,BSTTuple<unsigned char,bool>,BSTDefaultScatterTable>   bsthashmap.h:457
namespace f4m_14085ce40 {
struct Object {
    uint8_t unknown000[8];
    uint8_t unknown008;
};

struct SourceDetail {
    uint8_t unknown000[4];
    int32_t unknown004;
    int32_t unknown008;
};

struct Source {
    uint8_t unknown000[8];
    SourceDetail unknown008;
};

struct Context {
    Object* object;
};

void BSTScatterTableBase_ctor(void* detail, int32_t amount);
void BSTScatterTableBase_ForEachImpl(void* detail, Context* context);

Object* BSTHashMap_ctor(Object* object, Source* source)
{
    SourceDetail* detail = &source->unknown008;
    BSTScatterTableBase_ctor(&object->unknown008, detail->unknown004 - detail->unknown008);
    Context context;
    context.object = object;
    BSTScatterTableBase_ForEachImpl(detail, &context);
    return object;
}
}   // namespace f4m_14085ce40

// @f4 0x14085ceb0
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BSTTuple<unsigned char,bool>,BSTDefaultScatterTable<unsigned int,BSTTuple<unsigned char,bool> > > >::BSTHashMapBase<BSTHashMapTraits<unsigned int,BSTTuple<   bsthashmap.inl:16
namespace f4m_14085cec0 {
struct Object {
    uint8_t unknown000[8];
    uint8_t unknown008;
};

struct SourceDetail {
    uint8_t unknown000[4];
    int32_t unknown004;
    int32_t unknown008;
};

struct Source {
    uint8_t unknown000[8];
    SourceDetail unknown008;
};

struct Context {
    Object* object;
};

void BSTScatterTableBase_ctor(void* detail, int32_t amount);
void BSTScatterTableBase_ForEachImpl(void* detail, Context* context);

Object* BSTHashMapBase_ctor(Object* object, Source* source)
{
    SourceDetail* detail = &source->unknown008;
    BSTScatterTableBase_ctor(&object->unknown008, detail->unknown004 - detail->unknown008);
    Context context;
    context.object = object;
    BSTScatterTableBase_ForEachImpl(detail, &context);
    return object;
}
}   // namespace f4m_14085cec0

// @f4 0x14085cf30
// BSTScatterTable<unsigned int,BSTTuple<unsigned char,bool>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator,8>::BSTScatterTable<unsigned int,BSTTuple<unsign   bstscattertable.h:1593
namespace f4m_14085cf40 {
void BSTScatterTableBase_ctor(void* apThis);

void* BSTScatterTable_ctor(void* apThis)
{
	BSTScatterTableBase_ctor(apThis);
	return apThis;
}
}   // namespace f4m_14085cf40

// @f4 0x14085cf90
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTTuple<unsigned char,bool>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:1012
namespace f4m_14085cfa0 {
struct HashEntry
{
    uint64_t key;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    uint64_t field_18;
    HashEntry* entries;
};

extern char DAT_14374dd40;
extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* heap, int* state);
extern void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

// Initializes an empty scatter table with its capacity rounded up to a power of two and every entry marked free.
HashTable* BSTScatterTableBase_ctor(HashTable* table, uint32_t count)
{
    uint32_t capacity;
    if (count != 0) {
        capacity = 1;
        int bits = 31;
        while (capacity < count) {
            if (bits-- == 0)
                break;
            capacity += capacity;
        }
    } else {
        capacity = 0;
    }
    table->capacity = capacity;
    table->freeCount = capacity;
    table->freeCursor = capacity;
    table->chainEnd = reinterpret_cast<HashEntry*>(&DAT_14374dd40);
    HashEntry* entries;
    if (count != 0) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        entries = static_cast<HashEntry*>(MemoryManager_Allocate(&DAT_1438cc980, size_t(capacity) << 4, 0, false));
    } else {
        entries = 0;
    }
    table->entries = entries;
    if (count != 0 && entries && table->capacity) {
        uint32_t remaining = table->capacity;
        for (HashEntry* entry = entries; remaining; --remaining, ++entry)
            entry->next = 0;
    }
    return table;
}
}   // namespace f4m_14085cfa0

// @f4 0x14085d1f0
// BSTSmallArray<CombatDelegateBase,2>::BSTSmallArray<CombatDelegateBase,2>   bstsmallarray.inl:129
namespace f4m_14085d200 {
// BSTSmallArray_ctor: initialises an entry: marks its handle as unset (0x80000000) and initialises
// the element count of its array.

void BSTArrayBase_ctor(BSTArrayBase* a_base);

struct HandleEntry
{
    HandleEntry* BSTSmallArray_ctor();

    unsigned int handle;
    unsigned char pad04[0x34];
    BSTArrayBase base;
};

HandleEntry* HandleEntry::BSTSmallArray_ctor()
{
    handle = 0x80000000;
    BSTArrayBase_ctor(&base);
    return this;
}
}   // namespace f4m_14085d200

// @f4 0x14085e160
// CombatBehaviorTreeNodeObject<CombatBehaviorRepeat>::CombatBehaviorTreeNodeObject<CombatBehaviorRepeat>
namespace f4m_14085e170 {
extern char DAT_142d0ac18;

struct VtableObject {
    void* vtable;
};

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObject_ctor_11(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &DAT_142d0ac18;
    return object;
}
}   // namespace f4m_14085e170

// @f4 0x14085e520
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorRepeat>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorRepeat>
namespace f4m_14085e530 {
extern const unsigned char DAT_142d0abb8[];

extern "C" void CombatBehaviorTreeNode_ctor(void* self);

// CombatBehaviorTreeNodeObjectBase<CombatBehaviorRepeat> constructor // src: PDB 1.10.155
void** CombatBehaviorTreeNodeObjectBase_ctor_14(void** self) {
    CombatBehaviorTreeNode_ctor(self);
    *self = (void*)DAT_142d0abb8;
    return self;
}
}   // namespace f4m_14085e530

// @f4 0x14085e6a0
// CombatBehaviorTreeValueNode<unsigned int>::CombatBehaviorTreeValueNode<unsigned int>   combatbehaviortreenode.h:268
namespace f4m_14085e6b0 {
extern "C" void CombatBehaviorTreeNode_ctor(void* self);
extern "C" void* DAT_142d0bec8;

struct CombatBehaviorTreeValueNode_14085e6b0 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

extern "C" CombatBehaviorTreeValueNode_14085e6b0* CombatBehaviorTreeValueNode_ctor(CombatBehaviorTreeValueNode_14085e6b0* self, void* value)
{
    CombatBehaviorTreeNode_ctor(self);
    self->unk28 = value;
    self->vtable = &DAT_142d0bec8;
    return self;
}
}   // namespace f4m_14085e6b0

// @f4 0x14085e6e0
// CombatBehaviorTreeValueNode<float>::CombatBehaviorTreeValueNode<float>   combatbehaviortreenode.h:268
namespace f4m_14085e6f0 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x20];
	unsigned __int64 u28;
};

extern void* DAT_142d0c0b8[];
void CombatBehaviorTreeNode_ctor();

Object* CombatBehaviorTreeValueNode_ctor_2(Object* apThis, unsigned __int64 auiArg1)
{
	CombatBehaviorTreeNode_ctor();
	apThis->u28 = auiArg1;
	apThis->pVtable = DAT_142d0c0b8;
	return apThis;
}
}   // namespace f4m_14085e6f0

// @f4 0x14085e720
// CombatBehaviorTreeValueNodeT<unsigned int,int>::CombatBehaviorTreeValueNodeT<unsigned int,int>   combatbehaviortreenode.h:281
namespace f4m_14085e730 {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x20];
	unsigned __int64 u28;
	unsigned int u30;
};

struct Arg1
{
	unsigned int u0;
};

extern void* DAT_142d0bf28[];
void CombatBehaviorTreeNode_ctor();

Object* CombatBehaviorTreeValueNodeT_ctor(Object* apThis, Arg1* apArg1, unsigned __int64 auiArg2)
{
	CombatBehaviorTreeNode_ctor();
	apThis->u28 = auiArg2;
	apThis->pVtable = DAT_142d0bf28;
	apThis->u30 = apArg1->u0;
	return apThis;
}
}   // namespace f4m_14085e730

// @f4 0x14085e870
// CombatBehaviorTreeValueNodeT<float,CombatBehaviorExpression<CombatBehaviorFunc1<float (__cdecl*)(Actor *),CombatBehaviorTree::CombatBehaviorAttacker> > >::CombatBehaviorTreeValueNodeT<float,CombatBeha   combatbehaviortreenode.h:281
namespace f4m_14085e880 {
// CombatBehaviorTreeValueNodeT<I, CombatBehaviorExpression<...>>: a behavior tree node that evaluates a bound
// member-function expression.  src: RTTI
struct CombatBehaviorExpressionMemberFunc16 {
    void* function;
    uintptr_t adjustor;
};
struct CombatBehaviorTreeValueNodeT_14085e880 {
    const void* const* vtable;
    uint8_t node[0x20];
    void* value;
    CombatBehaviorExpressionMemberFunc16 expression;
};

// vtable of this CombatBehaviorTreeValueNodeT instantiation (src: RTTI)
extern const void* const DAT_142d0c118[];
// CombatBehaviorTreeNode base constructor
void CombatBehaviorTreeNode_ctor(void* node);

// src: RTTI: constructor of
// ??_7?$CombatBehaviorTreeValueNodeT@MV?$CombatBehaviorExpression@V?$CombatBehaviorFunc1@P6AMPEAVActor@@@ZVCombatBehaviorAttacker@CombatBehaviorTree@@@@@@@@6B@
CombatBehaviorTreeValueNodeT_14085e880* ConstructCombatBehaviorTreeValueNodeT_14085e880(CombatBehaviorTreeValueNodeT_14085e880* object, const CombatBehaviorExpressionMemberFunc16& expression, void* value)
{
    CombatBehaviorTreeNode_ctor(object);
    object->value = value;
    object->vtable = DAT_142d0c118;
    object->expression = expression;
    return object;
}
}   // namespace f4m_14085e880

// @f4 0x14085e8c0
// CombatDelegate<void __cdecl(CombatActorHitEvent const &)>::CombatDelegate<void __cdecl(CombatActorHitEvent const &)>   combatdelegate.h:87
namespace f4m_14085e8d0 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void CombatPtr_ctor(Object* object, uint64_t context, uint64_t source);

Object* CombatDelegate_ctor(Object* object, uint64_t context, uint64_t source, uint64_t value)
{
    CombatPtr_ctor(object, context, source);
    object->unknown010 = value;
    return object;
}
}   // namespace f4m_14085e8d0

// @f4 0x14085e8f0
// CombatDelegate<void __cdecl(CombatMeleeAttackEvent const &)>::CombatDelegate<void __cdecl(CombatMeleeAttackEvent const &)>   combatdelegate.h:87
namespace f4m_14085e900 {
extern "C" {
    void CombatPtr_ctor(void* param1);
}

struct TargetObject {
    uint64_t unk_field_0;
    uint64_t unk_field_1;
    void* unk_field_2;
};

TargetObject* CombatDelegate_ctor_2(TargetObject* self, void* unk_arg1, void* unk_arg2, void* unk_arg3) {
    void* arg_r9 = unk_arg3;
    
    CombatPtr_ctor(self);
    
    self->unk_field_2 = arg_r9;
    
    return self;
}
}   // namespace f4m_14085e900

// @f4 0x14085e920
// CombatDelegate<void __cdecl(CombatNonSupportContactEvent const &)>::CombatDelegate<void __cdecl(CombatNonSupportContactEvent const &)>   combatdelegate.h:87
namespace f4m_14085e930 {
extern "C" {
    void CombatPtr_ctor(void* param1);
}

struct TargetObject {
    uint64_t unk_field_0;
    uint64_t unk_field_1;
    void* unk_field_2;
};

TargetObject* CombatDelegate_ctor_3(TargetObject* self, void* unk_arg1, void* unk_arg2, void* unk_arg3) {
    void* arg_r9 = unk_arg3;
    
    CombatPtr_ctor(self);
    
    self->unk_field_2 = arg_r9;
    
    return self;
}
}   // namespace f4m_14085e930

// @f4 0x14085e970
// CombatHandlePtr<Actor>::CombatHandlePtr<Actor>   combatdefs.h:162
namespace f4m_14085e980 {
struct Source_14085e980
{
    void* first;        // 0x00
    uint32_t count;     // 0x08
};

struct Result_14085e980
{
    void* a;            // 0x00
    void* b;            // 0x08
};

void BSPointerHandleManagerInterface_GetSmartPointer_2(uint32_t* count, Result_14085e980* result) throw();

Result_14085e980* CombatHandlePtr_ctor(Result_14085e980* result, Source_14085e980* source)
{
    result->a = 0;
    if (source->count != 0) {
        BSPointerHandleManagerInterface_GetSmartPointer_2(&source->count, result);
        result->b = result->a;
    } else {
        result->b = source->first;
    }
    return result;
}
}   // namespace f4m_14085e980

// @f4 0x140860a40
// CombatBehaviorTreeCreateContextNodeBase::CombatBehaviorTreeCreateContextNodeBase
namespace f4m_140860a50 {
extern char DAT_142d09038;

struct VtableObject {
    void* vtable;
};

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeCreateContextNodeBase_ctor(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &DAT_142d09038;
    return object;
}
}   // namespace f4m_140860a50

// @f4 0x140860a70
// CombatBehaviorTreeWrapperNode::CombatBehaviorTreeWrapperNode   combatbehaviortreenode.h:241
namespace f4m_140860a80 {
// src: RTTI (??_7CombatBehaviorTreeWrapperNode@@6B@)
extern "C" uint8_t DAT_142d08fd8[];

// src: reasoned name — constructor of the wrapped node's base.
extern "C" void CombatBehaviorTreeNode_ctor(void* self) throw();

// src: RTTI (CombatBehaviorTreeWrapperNode)
struct CombatBehaviorTreeWrapperNode
{
    void* m_vtable;                      // 0x00
    uint8_t pad[0x28 - 0x08];
    void* m_wrapped;                     // 0x28
};

CombatBehaviorTreeWrapperNode* CombatBehaviorTreeWrapperNode_ctor(CombatBehaviorTreeWrapperNode* self, void* wrapped)
{
    CombatBehaviorTreeNode_ctor(self);
    self->m_wrapped = wrapped;
    self->m_vtable = DAT_142d08fd8;
    return self;
}
}   // namespace f4m_140860a80

// @f4 0x140860ae0
// CombatDelegateBase::CombatDelegateBase   combatdelegate.h:31
namespace f4m_140860af0 {
void CombatPtr_ctor(void* apThis, void* apA, void* apB);

void** CombatDelegateBase_ctor(void** apThis, void* apA, void* apB, void* apC)
{
	CombatPtr_ctor(apThis, apA, apB);
	apThis[2] = apC;
	return apThis;
}
}   // namespace f4m_140860af0

// @f4 0x140861770
// BSTArray<CombatBehaviorTreeNode *,BSTArrayHeapAllocator>::~BSTArray<CombatBehaviorTreeNode *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140861780 {
struct CombatBehaviorTreeNode;  // CombatBehaviorTreeNode
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<CombatBehaviorTreeNode*, BSTArrayHeapAllocator>
struct CombatBehaviorTreeNodePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void CombatBehaviorTreeNodePtrArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140861780

// @f4 0x1408617b0
// BSTArray<CombatStaticBlackboardMemberBase const *,BSTArrayHeapAllocator>::~BSTArray<CombatStaticBlackboardMemberBase const *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1408617c0 {
struct CombatStaticBlackboardMemberBase;  // CombatStaticBlackboardMemberBase
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<CombatStaticBlackboardMemberBase*, BSTArrayHeapAllocator>
struct CombatStaticBlackboardMemberBasePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_3();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void CombatStaticBlackboardMemberBasePtrArray::BSTArray_dtor_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1408617c0

// @f4 0x140861850
// BSTArray<BSPathingNode,BSTArrayHeapAllocator>::~BSTArray<BSPathingNode,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140861860 {
void BSPathingNode_dtor(uint64_t);
void BSTArrayHeapAllocator_Deallocate(uint64_t);
void BSTArrayBase_dtor(uint64_t);
void BSTArrayHeapAllocator_dtor(uint64_t);

void BSTArray_dtor_5(int64_t *argument1)

{
  int64_t value1;
  uint64_t value2;
  
  value1 = *argument1;
  if (value1 != 0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value2 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        BSPathingNode_dtor((uint64_t)(value1));
        value1 = value1 + 0x48;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    BSTArrayHeapAllocator_Deallocate((uint64_t)(argument1));
    *(uint32_t *)(argument1 + 2) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(argument1 + 2));
  BSTArrayHeapAllocator_dtor((uint64_t)(argument1));
  return;
}
}   // namespace f4m_140861860

// @f4 0x1408618c0
// BSTArray<CombatDelegateBase,BSTSmallArrayHeapAllocator<48> >::~BSTArray<CombatDelegateBase,BSTSmallArrayHeapAllocator<48> >   bstarray.inl:155
namespace f4m_1408618d0 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x30  bytes inline (count after the inline space).
struct SmallArray30  : public BSTSmallArrayHeapAllocator<0x30 >, public BSTArrayBase {
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(void* allocator);      // frees the heap block of a small array
void BSTArrayBase_dtor(BSTArrayBase* base);  // BSTArrayBase's destructor

// src: reasoned name (BSTSmallArray<T>::~BSTSmallArray, one instance of the template, written out as a free
// function; the items need no destructor). Frees the heap block when there is one, then runs the base destructor.
void BSTArray_dtor_6(SmallArray30 * array)
{
    void* data = (array->capacityAndFlag & 0x80000000) ? array->inlineData : array->heapData;
    if (data) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(array);
        array->size = 0;
    }
    BSTArrayBase_dtor(array);
}
}   // namespace f4m_1408618d0

// @f4 0x140861ce0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,IBSTCreator<CombatObjectBase> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsigne   bstscattertable.h:1024
namespace f4m_140861cf0 {
struct BehaviorKey;
struct BehaviorValue;

struct BehaviorEntry {
    BehaviorKey* key;
    BehaviorValue* value;
    BehaviorEntry* next;
};

void BSTScatterTableKernel_NoOpFunctor_2(BehaviorKey** key, BehaviorValue** value);

struct BehaviorTable {
    uint32_t population;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    BehaviorEntry* chainEnd;
    BehaviorEntry inlineEntries[512];
    BehaviorEntry* entries;

    void BSTScatterTableBase_dtor_2();
};

void BehaviorTable::BSTScatterTableBase_dtor_2()
{
    BehaviorEntry* entry = entries;
    if (entry)
    {
        uint32_t remaining = capacity;
        while (remaining)
        {
            --remaining;
            if (entry->next)
            {
                BSTScatterTableKernel_NoOpFunctor_2(&entry->key, &entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        capacity = 0;
        freeCount = 0;
        entries = 0;
        freeHint = 0;
    }
    else
    {
        capacity = 0;
        freeCount = 0;
        freeHint = 0;
    }
}
}   // namespace f4m_140861cf0

// @f4 0x140861d70
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTTuple<unsigned char,bool>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:1024
namespace f4m_140861d80 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct Key {
    uint32_t value;
};

struct Entry {
    uint32_t field_00;
    Key key;
    void* item;
};

struct CountPair {
    uint32_t used;
    uint32_t field_08;
};

struct EntryTable {
    uint32_t field_00;
    CountPair counts;
    uint32_t field_0c;
    uint32_t field_10;
    uint32_t field_14;
    uint32_t field_18;
    uint32_t field_1c;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor(Entry* entry, Key* key);

// Releases every entry's item, frees the entry block and resets the counters.
void BSTScatterTableBase_dtor(EntryTable* table)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t count = table->counts.used;
        if (count != 0) {
            do {
                --count;
                if (entry->item) {
                    BSTScatterTableKernel_NoOpFunctor(entry, &entry->key);
                    entry->item = 0;
                }
                ++entry;
            } while (count != 0);
        }
        void* memory = table->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        table->counts.used = 0;
        table->counts.field_08 = 0;
        table->entries = 0;
        table->field_0c = 0;
    } else {
        table->counts.used = 0;
        table->counts.field_08 = 0;
        table->field_0c = 0;
    }
}
}   // namespace f4m_140861d80

// @f4 0x140861ef0
// BSTSmallArray<CombatDelegateBase,2>::~BSTSmallArray<CombatDelegateBase,2>
namespace f4m_140861f00 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x30  bytes inline (count after the inline space).
struct SmallArray30  : public BSTSmallArrayHeapAllocator<0x30 >, public BSTArrayBase {
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(void* allocator);      // frees the heap block of a small array
void BSTArrayBase_dtor(BSTArrayBase* base);  // BSTArrayBase's destructor

// src: reasoned name (BSTSmallArray<T>::~BSTSmallArray, one instance of the template, written out as a free
// function; the items need no destructor). Frees the heap block when there is one, then runs the base destructor.
void BSTSmallArray_dtor_2(SmallArray30 * array)
{
    void* data = (array->capacityAndFlag & 0x80000000) ? array->inlineData : array->heapData;
    if (data) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(array);
        array->size = 0;
    }
    BSTArrayBase_dtor(array);
}
}   // namespace f4m_140861f00

// @f4 0x140861fa0
// CombatBehaviorDynamicSelector<ConditionalChildSelector>::~CombatBehaviorDynamicSelector<ConditionalChildSelector>   combatbehaviorflowcontrol.inl:198
namespace f4m_140861fb0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state);

// Stand-in for the owned block; its destructor is CombatBehaviorThread_dtor.
class Block_FUN_1410c7810
{
public:
	~Block_FUN_1410c7810() throw();

	static void operator delete(void* memory)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		((MemoryManager*)&DAT_1438cc980)->Deallocate(memory, false);
	}

	char data[16];
};

class Owner_140861fb0
{
public:
	void* pad00;
	Block_FUN_1410c7810* block;    // 0x08

	void CombatBehaviorDynamicSelector_dtor();
};

void Owner_140861fb0::CombatBehaviorDynamicSelector_dtor()
{
	delete block;
}
}   // namespace f4m_140861fb0

// @f4 0x140863d80
// CombatHandlePtr<Actor>::operator=   combatdefs.h:163
namespace f4m_140863d90 {
// src: modding community (BSHandleRefObject: reference count in the low 10 bits at +8, DeleteThis is vtable slot 1)
class HandleRefObject {
public:
    virtual ~HandleRefObject();
    virtual void DeleteThis();

    volatile long handleRefCount;  // 08
};

// src: modding community (TESObjectREFR: its BSHandleRefObject base at +0x20)
struct HandleTargetReference {
    uint8_t unk00[0x20];
    HandleRefObject handleRef;  // 20
};

// src: reasoned name. A held reference: the counted pointer and the plain copy of it.
struct HeldReferencePair {
    HandleTargetReference* counted;  // 00
    HandleTargetReference* plain;    // 08
};

// src: reasoned name (one instance of a setter template). Stores the reference both plainly and as a counted pointer
// (taking a reference to the new one and dropping the old one's); returns it.
HandleTargetReference* CombatHandlePtr_op_assign(HeldReferencePair* pair, HandleTargetReference* object)
{
    pair->plain = object;
    HandleTargetReference* old = pair->counted;
    if (old != object) {
        if (object) {
            _InterlockedIncrement(&object->handleRef.handleRefCount);
        }
        pair->counted = object;
        if (old) {
            HandleRefObject* ref = &old->handleRef;
            if ((_InterlockedDecrement(&ref->handleRefCount) & 0x3FF) == 0) {
                ref->DeleteThis();
            }
        }
        return pair->plain;
    }
    return object;
}
}   // namespace f4m_140863d90

// @f4 0x140863de0
// NiPointer<CombatAimController>::operator=   nismartpointer.h:155
namespace f4m_140863df0 {
// src: modding community (NiRefObject: virtual destructor, DeleteThis at slot 1, reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct NiPointer {
    NiRefObject* object;
};

// src: reasoned name (NiPointer<T>::operator=(T*), one instance of the template). Takes a reference to other,
// stores it and drops the old reference, deleting the old object when it was the last.
NiPointer* NiPointer_op_assign(NiPointer* self, NiRefObject* other)
{
    NiRefObject* old = self->object;
    if (old != other) {
        if (other) {
            _InterlockedIncrement(&other->refCount);
        }
        self->object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
    return self;
}
}   // namespace f4m_140863df0

// @f4 0x1408640e0
// NiPointer<CombatTargetSelectorPreferred>::operator=   nismartpointer.h:155
namespace f4m_1408640f0 {
// src: modding community (NiRefObject: virtual destructor, DeleteThis at slot 1, reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct NiPointer {
    NiRefObject* object;
};

// src: reasoned name (NiPointer<T>::operator=(T*), one instance of the template). Takes a reference to other,
// stores it and drops the old reference, deleting the old object when it was the last.
NiPointer* NiPointer_op_assign_13(NiPointer* self, NiRefObject* other)
{
    NiRefObject* old = self->object;
    if (old != other) {
        if (other) {
            _InterlockedIncrement(&other->refCount);
        }
        self->object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
    return self;
}
}   // namespace f4m_1408640f0

// @f4 0x1408649a0
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BSTTuple<unsigned char,bool>,BSTDefaultScatterTable<unsigned int,BSTTuple<unsigned char,bool> > > >::CopyKV<BSTHashMapTraits<unsigned int,BSTTuple<unsigned   bsthashmap.h:435
namespace f4m_1408649b0 {
void BSTScatterTableBase_SetAtImpl_5(void*);

int BSTHashMapBase_CopyKV_op_call(void* apArg1)
{
    void* v1 = *(void**)apArg1;
    v1 = (void*)((uintptr_t)v1 + 8);
    BSTScatterTableBase_SetAtImpl_5(v1);
    return 1;
}
}   // namespace f4m_1408649b0

// @f4 0x140865ba0
// BSTScatterTableEntry<unsigned int,BSTSmallArray<CombatDelegateBase,2> *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140865bb0 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct OwnedObject
{
    uint64_t unk00;
    uint64_t unk08;
    void* payload;             // 0x10
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_destructor(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140865bb0

// @f4 0x140865bf0
// BSTScatterTableEntry<unsigned int,IBSTCreator<CombatObjectBase> const *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140865c00 {
struct MemoryManager;
struct CombatNodeOwner;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

struct CombatNode {
    uint8_t nodeState[0x10];
    CombatNodeOwner* owner;

    CombatNode* BSTScatterTableEntry_scalar_deleting_destructor_2(uint32_t deletionFlags);
};

CombatNode* CombatNode::BSTScatterTableEntry_scalar_deleting_destructor_2(uint32_t deletionFlags) {
    owner = 0;
    if (deletionFlags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140865c00

// @f4 0x140865c40
// BSTScatterTableEntry<unsigned int,BSTTuple<unsigned char,bool>,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140865c50 {
// The same machine code as BSTScatterTableEntry<uint,uint,BSTScatterTableDefaultKVStorage>::`scalar_deleting_destructor'(uint) (0x140035510); the declarations below are named after that copy's types.

// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<uint, uint>: one slot of the hash table.
struct UintUintEntry {
    uint32_t key;
    uint32_t value;
    UintUintEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    UintUintEntry* BSTScatterTableEntry_scalar_deleting_destructor_3(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
UintUintEntry* UintUintEntry::BSTScatterTableEntry_scalar_deleting_destructor_3(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_140865c50

// @f4 0x140865c90
// BSTSmallArray<CombatDelegateBase,2>::`scalar deleting destructor'
namespace f4m_140865ca0 {
// src: PC_PDB_2019 0x140865ca0
// BSTSmallArray<CombatDelegateBase,2>::`scalar deleting destructor', 123 bytes:
// release the element buffer when it sits on the heap, chain to the base
// destructor, then free the object itself when the low flag bit is set.

extern "C" {
    extern char DAT_1438cc980[];        // cbuffer
    extern unsigned int DAT_1438cce00;  // uiinitFence
    void MemoryManager_UpdateInitState(char*, unsigned int*);   // MemoryManager::UpdateInitState
    void MemoryManager_Deallocate(char*, void*, bool);     // MemoryManager::Deallocate
    void BSTArrayBase_dtor(void*);                  // BSTArrayBase::~BSTArrayBase
    void BSTSmallArrayHeapAllocatorCore_Deallocate(void*);                  // BSTSmallArrayHeapAllocatorCore::Deallocate
}

class CombatDelegateBase;

// The inline-buffer allocator of a small array: a capacity word whose top bit
// says the elements live in the object, then the storage itself.
typedef struct {
    unsigned int m_uiCapacity;
    union {
        void* m_pHeap;
        char  m_pInline[0x30];
    };

    __forceinline void* Data() const {
        return (m_uiCapacity & 0x80000000u) ? (void*)m_pInline : m_pHeap;
    }
} SmallAllocator;

// One BSTSmallArray instantiation: the allocator at offset 0, the element
// count at 0x38.
typedef struct : public SmallAllocator {
    unsigned int m_uiSize;
} SmallArrayOfCombatDelegateBase;

void* BSTSmallArray_scalar_deleting_destructor(SmallArrayOfCombatDelegateBase* pArray, unsigned int uiFlags)
{
    if (pArray->Data() != 0) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(pArray);
        pArray->m_uiSize = 0;
    }
    BSTArrayBase_dtor(&pArray->m_uiSize);

    if (uiFlags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, pArray, false);
    }
    return pArray;
}
}   // namespace f4m_140865ca0

// @f4 0x140865d10
// CombatBehaviorDynamicSelector<ConditionalChildSelector>::`scalar deleting destructor'
namespace f4m_140865d20 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* CombatBehaviorThread_dtor(void*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

Object* CombatBehaviorDynamicSelector_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    void* value5 = apArg1->m8;
    if (apArg1->m8 != 0)
    {
        void* value = apArg1->m8;
        CombatBehaviorThread_dtor(apArg1->m8, apArg2);
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, value, 0);
        value5 = value;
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
}   // namespace f4m_140865d20

// @f4 0x140865db0
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (__cdecl*)(float),CombatBehaviorExpression<CombatBehaviorFunc<float (__cdecl*)(void)> > > > >::`scalar deleting dest
namespace f4m_140865dc0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeConditionalNode_scalar_deleting_destructor(void* apArg1, int apArg2)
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
}   // namespace f4m_140865dc0

// @f4 0x140866050
// CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>,float>::`scalar deleting destructor'
namespace f4m_140866060 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject1_scalar_deleting_destructor(void* apArg1, int apArg2)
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
}   // namespace f4m_140866060

// @f4 0x140866110
// CombatBehaviorTreeNodeObject1<CombatBehaviorIdle,float>::`scalar deleting destructor'
namespace f4m_140866120 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject1_scalar_deleting_destructor_3(void* apArg1, int apArg2)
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
}   // namespace f4m_140866120

// @f4 0x1408662f0
// CombatBehaviorTreeNodeObject<CombatBehaviorChildSelector<RandomChanceChildSelector> >::`scalar deleting destructor'
namespace f4m_140866300 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject_scalar_deleting_destructor(void* apArg1, int apArg2)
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
}   // namespace f4m_140866300

// @f4 0x140866350
// CombatBehaviorTreeNodeObject<CombatBehaviorFallbackSelector<NextChildSelector> >::`scalar deleting destructor'
namespace f4m_140866360 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject_scalar_deleting_destructor_2(void* apArg1, int apArg2)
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
}   // namespace f4m_140866360

// @f4 0x140866650
// CombatBehaviorTreeNodeObject<CombatBehaviorForceFail>::`scalar deleting destructor'
namespace f4m_140866660 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject_scalar_deleting_destructor_10(void* apArg1, int apArg2)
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
}   // namespace f4m_140866660

// @f4 0x1408666b0
// CombatBehaviorTreeNodeObject<CombatBehaviorRepeat>::`scalar deleting destructor'
namespace f4m_1408666c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject_scalar_deleting_destructor_11(void* apArg1, int apArg2)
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
}   // namespace f4m_1408666c0

// @f4 0x140866770
// CombatBehaviorTreeNodeObject<CombatBehaviorSequence>::`scalar deleting destructor'
namespace f4m_140866780 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject_scalar_deleting_destructor_13(void* apArg1, int apArg2)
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
}   // namespace f4m_140866780

// @f4 0x140866950
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<RandomChanceChildSelector> >::`scalar deleting destructor'
namespace f4m_140866960 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObjectBase_scalar_deleting_destructor(void* apArg1, int apArg2)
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
}   // namespace f4m_140866960

// @f4 0x1408669b0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorDynamicSelector<ConditionalChildSelector> >::`scalar deleting destructor'
namespace f4m_1408669c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObjectBase_scalar_deleting_destructor_2(void* apArg1, int apArg2)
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
}   // namespace f4m_1408669c0

// @f4 0x140866a10
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<NextChildSelector> >::`scalar deleting destructor'
namespace f4m_140866a20 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObjectBase_scalar_deleting_destructor_3(void* apArg1, int apArg2)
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
}   // namespace f4m_140866a20

// @f4 0x140866d70
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorForceFail>::`scalar deleting destructor'
namespace f4m_140866d80 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObjectBase_scalar_deleting_destructor_12(void* apArg1, int apArg2)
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
}   // namespace f4m_140866d80

// @f4 0x140866dd0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorIdle>::`scalar deleting destructor'
namespace f4m_140866de0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObjectBase_scalar_deleting_destructor_13(void* apArg1, int apArg2)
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
}   // namespace f4m_140866de0

// @f4 0x140866e30
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorRepeat>::`scalar deleting destructor'
namespace f4m_140866e40 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObjectBase_scalar_deleting_destructor_14(void* apArg1, int apArg2)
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
}   // namespace f4m_140866e40

// @f4 0x140866ef0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorSequence>::`scalar deleting destructor'
namespace f4m_140866f00 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObjectBase_scalar_deleting_destructor_16(void* apArg1, int apArg2)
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
}   // namespace f4m_140866f00

// @f4 0x140867130
// CombatBehaviorTreeValueNode<unsigned int>::`scalar deleting destructor'
namespace f4m_140867140 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeValueNode_scalar_deleting_destructor(void* apArg1, int apArg2)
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
}   // namespace f4m_140867140

// @f4 0x140867190
// CombatBehaviorTreeValueNode<float>::`scalar deleting destructor'
namespace f4m_1408671a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeValueNode_scalar_deleting_destructor_2(void* apArg1, int apArg2)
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
}   // namespace f4m_1408671a0

// @f4 0x1408671f0
// CombatBehaviorTreeValueNodeT<unsigned int,int>::`scalar deleting destructor'
namespace f4m_140867200 {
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
}   // namespace f4m_140867200

// @f4 0x140867370
// CombatBehaviorTreeValueNodeT<float,CombatBehaviorExpression<CombatBehaviorFunc1<float (__cdecl*)(Actor *),CombatBehaviorTree::CombatBehaviorAttacker> > >::`scalar deleting destructor'
namespace f4m_140867380 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeValueNodeT_scalar_deleting_destructor_5(void* apArg1, int apArg2)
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
}   // namespace f4m_140867380

// @f4 0x140867d90
// IBSTCreator<CombatObjectBase>::`scalar deleting destructor'
namespace f4m_140867da0 {
class CombatObjectBase;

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

// src: RTTI (IBSTCreator<CombatObjectBase> vtable slot 0, the scalar deleting destructor)
IBSTCreator<CombatObjectBase>* IBSTCreator_CombatObjectBase_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_140867da0

// @f4 0x140868360
// CombatBehaviorThread::`scalar deleting destructor'
namespace f4m_140868370 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorThread_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorThread_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    CombatBehaviorThread_dtor(apArg1, apArg2);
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
}   // namespace f4m_140868370

// @f4 0x1408683c0
// CombatBehaviorTreeCreateContextNodeBase::`scalar deleting destructor'
namespace f4m_1408683d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeCreateContextNodeBase_scalar_deleting_destructor(void* apArg1, int apArg2)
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
}   // namespace f4m_1408683d0

// @f4 0x140868420
// CombatBehaviorTreeWrapperNode::`scalar deleting destructor'
namespace f4m_140868430 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeWrapperNode_scalar_deleting_destructor(void* apArg1, int apArg2)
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
}   // namespace f4m_140868430

// @f4 0x1408686d0
// CombatBehaviorDynamicSelector<ConditionalChildSelector>::Abort   combatbehaviorflowcontrol.inl:263
namespace f4m_1408686e0 {
struct Ctx_1408686e0 {
    char pad[0x150];
    uint32_t flags;
};

struct Inner_1408686e0 {
    char pad[0x138];
    void* handle;
};

struct Obj_1408686e0 {
    char pad[8];
    Inner_1408686e0* inner;
};

extern __declspec(thread) Ctx_1408686e0* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(Ctx_1408686e0* ctx);
void CombatBehaviorThread_Abort(Inner_1408686e0* inner);

void CombatBehaviorDynamicSelector_Abort(Obj_1408686e0* self)
{
    Inner_1408686e0* inner = self->inner;
    if (inner->handle == 0) {
        CombatBehaviorThread_Ascend((Ctx_1408686e0*)CombatBehaviorController_pCurrentThread);
        return;
    }
    CombatBehaviorThread_Abort(inner);
    CombatBehaviorController_pCurrentThread->flags |= 1;
}
}   // namespace f4m_1408686e0

// @f4 0x140868750
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<RandomChanceChildSelector> >::Abort   combatbehaviortreenode.inl:48
namespace f4m_140868760 {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void CombatBehaviorTreeNodeObjectBase_Abort()
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_140868760

// @f4 0x140868780
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorDynamicSelector<ConditionalChildSelector> >::Abort   combatbehaviortreenode.inl:48
namespace f4m_140868790 {
void CombatBehaviorDynamicSelector_Abort(unsigned char* apData);

void CombatBehaviorTreeNodeObjectBase_Abort_2(void* apUnused, unsigned char** appBase)
{
	CombatBehaviorDynamicSelector_Abort(*appBase + *(unsigned int*)((unsigned char*)appBase + 0x120));
}
}   // namespace f4m_140868790

// @f4 0x140868790
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<NextChildSelector> >::Abort   combatbehaviortreenode.inl:48
namespace f4m_1408687a0 {
struct CombatController;
extern __declspec(thread) CombatController* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatController* controller);

struct CombatFallbackSelector
{
    void CombatBehaviorTreeNodeObjectBase_Abort_3();
};

void CombatFallbackSelector::CombatBehaviorTreeNodeObjectBase_Abort_3()
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_1408687a0

// @f4 0x140868940
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorForceFail>::Abort   combatbehaviortreenode.inl:48
namespace f4m_140868950 {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void CombatBehaviorTreeNodeObjectBase_Abort_12()
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_140868950

// @f4 0x140868970
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorIdle>::Abort   combatbehaviortreenode.inl:48
namespace f4m_140868980 {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void CombatBehaviorTreeNodeObjectBase_Abort_13()
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_140868980

// @f4 0x1408689a0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorRepeat>::Abort   combatbehaviortreenode.inl:48
namespace f4m_1408689b0 {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void CombatBehaviorTreeNodeObjectBase_Abort_14()
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_1408689b0

// @f4 0x140868a00
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorSequence>::Abort   combatbehaviortreenode.inl:48
namespace f4m_140868a10 {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void CombatBehaviorTreeNodeObjectBase_Abort_16()
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_140868a10

// @f4 0x140868b20
// CombatBehavior::Abort   combatbehavior.h:71
namespace f4m_140868b30 {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void CombatBehavior_Abort()
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_140868b30

// @f4 0x140868b80
// NiPointer<CombatAimController>::Acquire   nismartpointer.h:72
namespace f4m_140868b90 {
// src: modding community (NiRefObject: reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();

    long refCount;  // 08
};

// src: reasoned name (one instance of a smart-pointer helper template). Takes a reference to the object, if any,
// and returns it; the first argument is unused.
NiRefObject* NiPointer_Acquire(void* unused, NiRefObject* object)
{
    if (object) {
        _InterlockedIncrement(&object->refCount);
    }
    return object;
}
}   // namespace f4m_140868b90

// @f4 0x140868bb0
// NiPointer<CombatDisableAimController>::Acquire   nismartpointer.h:72
namespace f4m_140868bc0 {
// src: modding community (NiRefObject: reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();

    long refCount;  // 08
};

// src: reasoned name (one instance of a smart-pointer helper template). Takes a reference to the object, if any,
// and returns it; the first argument is unused.
NiRefObject* NiPointer_Acquire_4(void* unused, NiRefObject* object)
{
    if (object) {
        _InterlockedIncrement(&object->refCount);
    }
    return object;
}
}   // namespace f4m_140868bc0

// @f4 0x140868c10
// NiPointer<CombatTargetSelectorPreferred>::Acquire   nismartpointer.h:72
namespace f4m_140868c20 {
// src: modding community (NiRefObject: reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();

    long refCount;  // 08
};

// src: reasoned name (one instance of a smart-pointer helper template). Takes a reference to the object, if any,
// and returns it; the first argument is unused.
NiRefObject* NiPointer_Acquire_10(void* unused, NiRefObject* object)
{
    if (object) {
        _InterlockedIncrement(&object->refCount);
    }
    return object;
}
}   // namespace f4m_140868c20

// @f4 0x140868ca0
// BSTArray<CombatDelegateBase,BSTSmallArrayHeapAllocator<48> >::Add   bstarray.inl:584
namespace f4m_140868cb0 {
extern uint8_t DAT_142c5bf48;
uint32_t BSTArrayBase_AddUninitialized(uint8_t *, uint8_t *, uint32_t, uint32_t);

uint32_t BSTArray_Add_4(uint8_t *self,uint8_t *a1)
{
    uint32_t v1;
    uint8_t *v2;
    struct { uint8_t **f0; uint8_t *f1; } m_s18;

    m_s18.f0 = (uint8_t **)(&DAT_142c5bf48);
    m_s18.f1 = self;
    v1 = BSTArrayBase_AddUninitialized((uint8_t *)(self + 0x38),(uint8_t *)&m_s18.f0, *(uint32_t *)self & 0x7fffffff,0x18);
    if (v1 != 0xffffffff) {
        if ((*(uint32_t *)self & 0x80000000) != 0) {
            v2 = self + 8;
        }
        else {
            v2 = *(uint8_t **)(self + 8);
        }
        v2 = v2 + (uint64_t)v1 * 0x18;
        if (v2 != (uint8_t *)0x0) {
            *(uint64_t *)v2 = *(uint64_t *)a1;
            *(uint64_t *)(v2 + 8) = *(uint64_t *)(a1 + 8);
            *(uint64_t *)(v2 + 0x10) = *(uint64_t *)(a1 + 0x10);
        }
    }
    return v1;
}
}   // namespace f4m_140868cb0

// @f4 0x14086a670
// BSTArray<CombatDelegateBase,BSTSmallArrayHeapAllocator<48> >::AddUninitialized   bstarray.inl:731
namespace f4m_14086a680 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x30 bytes inline (count after the inline space).
struct SmallArray30 : public BSTSmallArrayHeapAllocator<0x30>, public BSTArrayBase {
};

// src: reasoned name (BSTSmallArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0x18-byte item through the small-array allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_3(SmallArray30* array)
{
    uint32_t capacity = array->capacityAndFlag & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x30>> allocator(array);
    return array->AddUninitialized(allocator, capacity, 0x18);
}
}   // namespace f4m_14086a680

// @f4 0x14086a810
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BSTSmallArray<CombatDelegateBase,2> *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_14086a820 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_14086a820

// @f4 0x14086a860
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BSTTuple<unsigned char,bool>,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_14086a870 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_2(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_14086a870

// @f4 0x14086a910
// CombatBehaviorStack::AllocateObject   combatbehaviorstack.inl:48
namespace f4m_14086a920 {
struct CombatBehaviorStack;

// Where an object lives: its stack and the byte offset on it.
struct StackLocation
{
    CombatBehaviorStack* stack;
    uint32_t offset;
};

// Byte stack the behavior tree builds its contexts on.
struct CombatBehaviorStack
{
    uint8_t* data;      // 0x00
    uint32_t capacity;  // 0x08
    uint32_t top;       // 0x0c

    StackLocation CombatBehaviorStack_AllocateObject(uint32_t size);
};

void CombatBehaviorStack_CheckBuffer(CombatBehaviorStack* stack, uint32_t size);

// Reserves size bytes (rounded up to four) on top of the stack and returns where they start.
StackLocation CombatBehaviorStack::CombatBehaviorStack_AllocateObject(uint32_t size)
{
    uint32_t newTop = top + ((size + 3) & ~3);
    CombatBehaviorStack_CheckBuffer(this, newTop);
    StackLocation location;
    location.stack = this;
    location.offset = top;
    top = newTop;
    return location;
}
}   // namespace f4m_14086a920

// @f4 0x14086c040
// CombatBehaviorStack::CheckBuffer   combatbehaviorstack.inl:26
namespace f4m_14086c050 {
struct HeapManager;

extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(HeapManager* manager, int* state);
void* MemoryManager_Allocate(HeapManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(HeapManager* manager, void* memory, bool aligned);

inline HeapManager* GetHeap()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return &DAT_1438cc980;
}

inline void* Allocate(size_t size)
{
    return MemoryManager_Allocate(GetHeap(), size, 0, false);
}

inline void Free(void* memory)
{
    MemoryManager_Deallocate(GetHeap(), memory, false);
}

// Growable byte buffer: heap block, its capacity and the bytes in use.
struct ByteBuffer
{
    void* data;         // 00
    uint32_t capacity;  // 08
    uint32_t size;      // 0C

    void CombatBehaviorStack_CheckBuffer(uint32_t required);
};

// Grows the block to at least twice the requested size (minimum 16 bytes), keeping its contents.
void ByteBuffer::CombatBehaviorStack_CheckBuffer(uint32_t required)
{
    if (required > capacity)
    {
        required *= 2;
        capacity = required > 16 ? required : 16;
        void* old = data;
        data = Allocate(capacity);
        if (old)
        {
            memcpy_s(data, capacity, old, size);
            Free(old);
        }
    }
}
}   // namespace f4m_14086c050

// @f4 0x14086c450
// BSTArray<CombatBehaviorTreeNode *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_14086c460 {
struct CombatBehaviorTreeNode;  // CombatBehaviorTreeNode

// BSTArray<CombatBehaviorTreeNode*, BSTArrayHeapAllocator>
struct CombatBehaviorTreeNodePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void CombatBehaviorTreeNodePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14086c460

// @f4 0x14086c480
// BSTArray<CombatStaticBlackboardMemberBase const *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_14086c490 {
struct CombatStaticBlackboardMemberBase;  // CombatStaticBlackboardMemberBase

// BSTArray<CombatStaticBlackboardMemberBase*, BSTArrayHeapAllocator>
struct CombatStaticBlackboardMemberBasePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void CombatStaticBlackboardMemberBasePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14086c490

// @f4 0x14086c4b0
// BSTArray<BSTTuple<float,BSTTuple<unsigned int,bool> >,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_14086c4c0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_2(bool enable);
};

void NiCamera::BSTArray_Clear_2(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_14086c4c0

// @f4 0x14086c510
// BSTArray<CombatDelegateBase,BSTSmallArrayHeapAllocator<48> >::Clear   bstarray.inl:1188
namespace f4m_14086c520 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x30 bytes inline (count after the inline space).
struct SmallArrayClr30 : public BSTSmallArrayHeapAllocator<0x30>, public BSTArrayBase {
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(void* allocator);  // frees the heap block of a small array

// src: reasoned name (BSTSmallArray<T>::clear, one instance of the template, written out as a free function; the
// items need no destructor). Empties the array, freeing the heap block when asked to.
void BSTArray_Clear_4(SmallArrayClr30* array, bool freeMemory)
{
    void* data = (array->capacityAndFlag & 0x80000000) ? array->inlineData : array->heapData;
    if (data) {
        if (freeMemory) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(array);
        }
        array->size = 0;
    }
}
}   // namespace f4m_14086c520

// @f4 0x14086cf00
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmallArray<CombatDelegateBase,2> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocat   bstscattertable.h:209
namespace f4m_14086cf10 {
// src: reasoned name. A small record built in place from a value, a pointer and an owner.
struct PlacedRecord {
    uint32_t value;  // 00
    uint32_t pad04;  // 04
    void* pointer;   // 08
    void* owner;     // 10
};

// src: reasoned name (one instance of a construct-in-place helper). Fills the record at place, if any.
void BSTScatterTableKernel_ConstructEntry(PlacedRecord* place, void* owner, const uint32_t* value, void* const* pointer)
{
    if (place) {
        place->value = *value;
        place->pointer = *pointer;
        place->owner = owner;
    }
}
}   // namespace f4m_14086cf10

// @f4 0x14086cf20
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IBSTCreator<CombatObjectBase> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsig   bstscattertable.h:209
namespace f4m_14086cf30 {
// src: reasoned name. A small record built in place from a value, a pointer and an owner.
struct PlacedRecord {
    uint32_t value;  // 00
    uint32_t pad04;  // 04
    void* pointer;   // 08
    void* owner;     // 10
};

// src: reasoned name (one instance of a construct-in-place helper). Fills the record at place, if any.
void BSTScatterTableKernel_ConstructEntry_2(PlacedRecord* place, void* owner, const uint32_t* value, void* const* pointer)
{
    if (place) {
        place->value = *value;
        place->pointer = *pointer;
        place->owner = owner;
    }
}
}   // namespace f4m_14086cf30

// @f4 0x14086cf40
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTTuple<unsigned char,bool>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:209
namespace f4m_14086cf50 {
// name: placement copy

// src: reasoned name (null-checked copy of a small value struct into a destination)
void ConstructIdFlagsRecord_14086cf50(void* dest, void* value, const uint32_t* id, const uint8_t* flags)
{
    if (dest) {
        *static_cast<uint32_t*>(dest) = *id;
        static_cast<uint8_t*>(dest)[4] = flags[0];
        static_cast<uint8_t*>(dest)[5] = flags[1];
        *reinterpret_cast<void**>(static_cast<uint8_t*>(dest) + 8) = value;
    }
}
}   // namespace f4m_14086cf50

// @f4 0x14086e8b0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BSTSmallArray<CombatDelegateBase,2> *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_14086e8c0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14086e8c0

// @f4 0x14086e8f0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BSTTuple<unsigned char,bool>,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_14086e900 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_2(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14086e900

// @f4 0x14086eb20
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmallArray<CombatDelegateBase,2> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocat   bstscattertable.h:211
namespace f4m_14086eb30 {
void BSTScatterTableKernel_DestructEntry(void* rcx)
{
    *(void**)((char*)rcx + 0x10) = nullptr;
}
}   // namespace f4m_14086eb30

// @f4 0x14086eb30
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IBSTCreator<CombatObjectBase> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsig   bstscattertable.h:211
namespace f4m_14086eb40 {
void BSTScatterTableKernel_DestructEntry_2(void* rcx)
{
    *(void**)((char*)rcx + 0x10) = nullptr;
}
}   // namespace f4m_14086eb40

// @f4 0x14086eb40
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTTuple<unsigned char,bool>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:211
namespace f4m_14086eb50 {
void BSTScatterTableKernel_DestructEntry_3(void *object) {
  char *bytes = static_cast<char *>(object);
  *reinterpret_cast<uint64_t *>(bytes + 8) = 0;
}
}   // namespace f4m_14086eb50

// @f4 0x14086eb60
// BSTArray<CombatBehaviorTreeNode *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_14086eb70 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_2()
{
}
}   // namespace f4m_14086eb70

// @f4 0x14086eb70
// BSTArray<CombatStaticBlackboardMemberBase const *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_14086eb80 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_3()
{
}
}   // namespace f4m_14086eb80

// @f4 0x14086eb80
// BSTArray<BSTTuple<float,BSTTuple<unsigned int,bool> >,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_14086eb90 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_4()
{
}
}   // namespace f4m_14086eb90

// @f4 0x14086eba0
// BSTArray<CombatDelegateBase,BSTSmallArrayHeapAllocator<48> >::DestructItems   bstarray.inl:1452
namespace f4m_14086ebb0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_6()
{
}
}   // namespace f4m_14086ebb0

// @f4 0x14086ebd0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTTuple<unsigned char,bool>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:1340
namespace f4m_14086ebe0 {
// src: modding community (BSTScatterTable entry, 0x10 bytes).
struct ScatterEntry10 {
    char bytes[0x10];
};

// src: reasoned name. A BSTScatterTable iterator: the current entry and the end of the entries.
struct ScatterIterator10 {
    ScatterIterator10(ScatterEntry10* entry, ScatterEntry10* end) : entry(entry), end(end) {}

    ScatterEntry10* entry;  // 00
    ScatterEntry10* end;    // 08
};

// src: modding community (BSTScatterTable with 0x10-byte entries).
struct ScatterTable10 {
    uint32_t unk00;            // 00
    uint32_t capacity;         // 04
    char unk08[0x18];          // 08
    ScatterEntry10* entries;   // 20
};

class ScatterTable10Ends_14086ebe0 : public ScatterTable10 {
public:
    ScatterIterator10 BSTScatterTableBase_EndImpl();
};

// src: reasoned name (BSTScatterTable::end, one instance of the template; the class exists only to make it a
// member). The past-the-end iterator, or a null one when no entries are allocated.
ScatterIterator10 ScatterTable10Ends_14086ebe0::BSTScatterTableBase_EndImpl()
{
    if (entries) {
        ScatterEntry10* end = entries + capacity;
        return ScatterIterator10(end, end);
    }
    return ScatterIterator10(0, 0);
}
}   // namespace f4m_14086ebe0

// @f4 0x14086ec00
// CombatBehaviorChildSelector<RandomChanceChildSelector>::Enter   combatbehaviorflowcontrol.inl:29
namespace f4m_14086ec10 {
// src: PC_PDB_2019 0x14086ec10 (declaration types; members are read and written at byte offsets)

extern __declspec(thread) uint8_t CombatBehaviorController_pCurrentThread[];
uint32_t RandomChanceChildSelector_SelectChild(uint8_t*, uint8_t*, uint32_t);
void CombatBehaviorThread_Ascend(uint8_t*);
void CombatBehaviorThread_Descend(uint8_t*, uint32_t);
void CombatBehaviorThread_SetFailed(uint8_t*, bool);

void CombatBehaviorChildSelector_Enter(uint8_t* self)
{
    uint64_t t0;
    uint64_t t1;
    uint32_t r2;
    uint64_t t3;
    t0 = *(uint64_t*)(CombatBehaviorController_pCurrentThread);
    t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x138);
    r2 = RandomChanceChildSelector_SelectChild((self + 0x4), (uint8_t*)t1, 0xffffffffu);
    t3 = *(uint64_t*)(CombatBehaviorController_pCurrentThread);
    if ((r2 != 0xffffffffu)) {
        CombatBehaviorThread_Descend((uint8_t*)t3, r2);
        return;
    } else {
        CombatBehaviorThread_SetFailed((uint8_t*)t3, true);
        CombatBehaviorThread_Ascend((uint8_t*)*(uint64_t*)(CombatBehaviorController_pCurrentThread));
        return;
    }
}
}   // namespace f4m_14086ec10

// @f4 0x14086ec70
// CombatBehaviorDynamicSelector<ConditionalChildSelector>::Enter   combatbehaviorflowcontrol.inl:205
namespace f4m_14086ec80 {
class CombatBehaviorTreeNode;

class CombatBehaviorThread
{
public:
    void Ascend();
    void SetFailed(bool abFailed);

    CombatBehaviorTreeNode* GetNode() const { return pNode; }
    char pad00[0x138];
    CombatBehaviorTreeNode* pNode;      // 0x138
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatBehavior
{
protected:
    CombatBehaviorThread* CreateChildThread(unsigned int auiChild, bool abFlag) const;
};

class CombatBehaviorNode : public CombatBehavior
{
public:
    char node;
};

class ConditionalChildSelector
{
public:
    unsigned int SelectChild(const CombatBehaviorTreeNode* apNode, unsigned int auiPrev) const;
    char sel;
};

template <class Selector>
class CombatBehaviorDynamicSelector : public CombatBehaviorNode, public Selector
{
public:
    void Enter();

    CombatBehaviorThread* pChildThread;     // 0x08
    unsigned int uiCurrentChild;            // 0x10
};

// src: PC_PDB_2019 0x14086ec80
template <>
void CombatBehaviorDynamicSelector<ConditionalChildSelector>::Enter()
{
    uiCurrentChild = SelectChild(CombatBehaviorController_pCurrentThread->GetNode(), 0xffffffff);
    if (uiCurrentChild != 0xffffffff)
    {
        pChildThread = CreateChildThread(uiCurrentChild, true);
    }
    else
    {
        CombatBehaviorThread* thread = CombatBehaviorController_pCurrentThread;
        thread->SetFailed(true);
        thread->Ascend();
    }
}
}   // namespace f4m_14086ec80

// @f4 0x14086ed00
// CombatBehaviorFallbackSelector<NextChildSelector>::Enter   combatbehaviorflowcontrol.inl:79
namespace f4m_14086ed10 {
// src: PC_PDB_2019 0x14086ed10 (declaration types; members are read and written at byte offsets)

extern __declspec(thread) uint8_t CombatBehaviorController_pCurrentThread[];
uint32_t NextChildSelector_SelectChild(uint8_t*, uint8_t*, uint32_t);
void CombatBehaviorThread_Ascend(uint8_t*);
void CombatBehaviorThread_Descend(uint8_t*, uint32_t);
void CombatBehaviorThread_SetFailed(uint8_t*, bool);

void CombatBehaviorFallbackSelector_Enter(uint8_t* self)
{
    uint32_t t0;
    uint64_t t1;
    uint64_t t2;
    uint32_t r3;
    uint64_t t4;
    t0 = *(uint32_t*)(self + 0x4);
    t1 = *(uint64_t*)(CombatBehaviorController_pCurrentThread);
    t2 = *(uint64_t*)((uint8_t*)(uint8_t*)t1 + 0x138);
    r3 = NextChildSelector_SelectChild((self + 0x1), (uint8_t*)t2, t0);
    *(uint32_t*)(self + 0x4) = r3;
    t4 = *(uint64_t*)(CombatBehaviorController_pCurrentThread);
    if ((r3 != 0xffffffffu)) {
        CombatBehaviorThread_Descend((uint8_t*)t4, r3);
        return;
    } else {
        CombatBehaviorThread_SetFailed((uint8_t*)t4, true);
        CombatBehaviorThread_Ascend((uint8_t*)*(uint64_t*)(CombatBehaviorController_pCurrentThread));
        return;
    }
}
}   // namespace f4m_14086ed10

// @f4 0x14086ed80
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (__cdecl*)(float),CombatBehaviorExpression<CombatBehaviorFunc<float (__cdecl*)(void)> > > > >::Enter   combatbehaviortreenode.inl:214
namespace f4m_14086ed90 {
typedef uint64_t (*Callback0R)(void);
typedef void (*Callback0V)(void);
extern void CombatBehaviorThread_Ascend(uint64_t);
extern void CombatBehaviorThread_Descend(uint64_t, uint64_t);

void CombatBehaviorTreeConditionalNode_Enter(int64_t argument1,int64_t argument2)
{
  char value1;

  ((Callback0V)(*(uint64_t *)(argument1 + 0x30)))();
  value1 = (char)(((Callback0R)(*(uint64_t *)(argument1 + 0x28)))());
  if (value1 != '\0') {
    CombatBehaviorThread_Descend((uint64_t)(argument2), (uint64_t)(0));
    return;
  }
  if (*(char *)(argument1 + 0x38) != '\0') {
    *(uint32_t *)(argument2 + 0x148) = 1;
  }
  CombatBehaviorThread_Ascend((uint64_t)(argument2));
  return;
}
}   // namespace f4m_14086ed90

// @f4 0x14086f3e0
// CombatBehaviorTreeNodeObject<CombatBehaviorFallbackSelector<NextChildSelector> >::Enter   combatbehaviortreenode.inl:95
namespace f4m_14086f3f0 {
void CombatBehaviorStack_CheckBuffer(void* object, int value);
void CombatBehaviorFallbackSelector_Enter(void* pointer);

struct Element
{
    uint32_t unknown000;
    uint32_t unknown004;
};

struct Object
{
    uint8_t* base;
    uint8_t unknown008[4];
    uint32_t unknown00c;
    uint8_t unknown010[0x110];
    uint32_t unknown120;
};

void CombatBehaviorTreeNodeObject_Enter_2(void* context, Object* object)
{
    uint32_t nextOffset = object->unknown00c + 8;
    CombatBehaviorStack_CheckBuffer(object, nextOffset);
    uint32_t currentOffset = object->unknown00c;
    object->unknown00c = nextOffset;
    Element* element = (Element*)(object->base + currentOffset);
    if (element != nullptr)
    {
        element->unknown004 = 0xffffffff;
    }
    CombatBehaviorFallbackSelector_Enter(object->base + object->unknown120);
}
}   // namespace f4m_14086f3f0

// @f4 0x14086f830
// CombatBehaviorTreeNodeObject<CombatBehaviorSequence>::Enter   combatbehaviortreenode.inl:95
namespace f4m_14086f840 {
// src: reasoned name. A byte stack of entries: the block, the byte offset past the top entry, and the offset of a
// marked entry.
struct MarkedByteStack {
    char* data;           // 000
    uint32_t unk08;       // 008
    uint32_t top;         // 00C  byte offset past the top entry
    char pad010[0x110];   // 010
    uint32_t markOffset;  // 120  byte offset of the marked entry
};

// src: reasoned name. The 0x4-byte entry pushed here; it starts zeroed.
struct PushedEntry4 {
    PushedEntry4() : value(0) {}

    uint32_t value;  // 00
};

void CombatBehaviorStack_CheckBuffer(MarkedByteStack* stack, uint32_t size);  // makes room for the given byte size
void CombatBehaviorSequence_Enter(void* entry);  // handles the marked entry

// src: reasoned name (one instance of a template; the first parameter is the unused owner). Pushes a zeroed
// 0x4-byte entry, then hands the marked entry to 0x1410c3680.
void CombatBehaviorTreeNodeObject_Enter_7(void* owner, MarkedByteStack* stack)
{
    uint32_t top = stack->top + 0x4;
    CombatBehaviorStack_CheckBuffer(stack, top);
    uint32_t offset = stack->top;
    stack->top = top;
    new (stack->data + offset) PushedEntry4;
    CombatBehaviorSequence_Enter(stack->data + stack->markOffset);
}
}   // namespace f4m_14086f840

// @f4 0x14086fe60
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<RandomChanceChildSelector> >::Exit   combatbehaviortreenode.inl:25
namespace f4m_14086fe70 {
// Virtual function slot 3 of ?$CombatBehaviorTreeNodeObjectBase@V?$CombatBehaviorChildSelector@VRandomChanceChildSelector@@
// (RTTI). Shrinks a signed counter at +0x0C of the given node by 8.
// src: RTTI

class CombatBehaviorTreeNodeObjectBase
{
public:
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void ShrinkChildCount(void* node);
};

void CombatBehaviorTreeNodeObjectBase::ShrinkChildCount(void* node)
{
    int* counter = static_cast<int*>(node);
    counter[3] += -8;
}
}   // namespace f4m_14086fe70

// @f4 0x14086fe70
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorDynamicSelector<ConditionalChildSelector> >::Exit   combatbehaviortreenode.inl:25
namespace f4m_14086fe80 {
extern void CombatBehaviorStack_Deallocate(void* value);

void CombatBehaviorTreeNodeObjectBase_Exit(void*, void* value)
{
    CombatBehaviorStack_Deallocate(value);
}
}   // namespace f4m_14086fe80

// @f4 0x14086fe80
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<NextChildSelector> >::Exit   combatbehaviortreenode.inl:25
namespace f4m_14086fe90 {
// stand-in for the per-thread data stack the combat behaviour nodes push their state on; only the size is known
struct CombatBehaviorDataStack {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t size;
};

class NextChildSelector;

template <class Selector>
class CombatBehaviorFallbackSelector;

// src: RTTI (CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<NextChildSelector> >, vtable slot 3)
template <class Node>
class CombatBehaviorTreeNodeObjectBase {
public:
    // pops this node's 8 bytes of state off the thread's data stack
    virtual void CombatBehaviorTreeNodeObjectBase_Exit_2(CombatBehaviorDataStack* stack)
    {
        stack->size -= 8;
    }
};

template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<NextChildSelector> >::CombatBehaviorTreeNodeObjectBase_Exit_2(CombatBehaviorDataStack* stack);
}   // namespace f4m_14086fe90

// @f4 0x1408700a0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorForceFail>::Exit   combatbehaviortreenode.inl:25
namespace f4m_1408700b0 {
// src: RTTI — vtable of CombatBehaviorTreeNodeObjectBase<CombatBehaviorForceFail>, virtual function slot 3.

struct CombatBehaviorTreeNodeObjectPool
{
    // src: reasoned — a block of node objects the pool hands out
    void* unk00;
    int unk08;
    int unk0C; // next free offset within the block
};

class CombatBehaviorTreeNodeObjectBase
{
public:
    virtual void CombatBehaviorTreeNodeObjectBase_Exit_10(CombatBehaviorTreeNodeObjectPool* pool);
};

// Returns a four-byte slot from the pool.
void CombatBehaviorTreeNodeObjectBase::CombatBehaviorTreeNodeObjectBase_Exit_10(CombatBehaviorTreeNodeObjectPool* pool)
{
    pool->unk0C -= 4;
}
}   // namespace f4m_1408700b0

// @f4 0x1408700b0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorIdle>::Exit   combatbehaviortreenode.inl:25
namespace f4m_1408700c0 {
// Virtual slot 3 of the combat idle behavior node
// (?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorIdle, from the game's own type information).
// Lowers the 32-bit state word at offset 0xC of the node's state by 8.
void CombatBehaviorTreeNodeObjectBase_Exit_11(void* a, int* b)
{
    b[3] -= 8;
}
}   // namespace f4m_1408700c0

// @f4 0x1408700c0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorRepeat>::Exit   combatbehaviortreenode.inl:25
namespace f4m_1408700d0 {
// src: RTTI ?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorRepeat
class CombatBehaviorRepeat;

// Execution state handed to the node; the dword at 0x0C tracks allocated bytes.
struct CombatBehaviorNodeState
{
    void* unk00;
    int   unk08;
    int   unk0C;
};
static_assert(offsetof(CombatBehaviorNodeState, unk0C) == 0x0C, "");

template <typename T>
class CombatBehaviorTreeNodeObjectBase
{
public:
    virtual void CombatBehaviorTreeNodeObjectBase_Exit_12(CombatBehaviorNodeState* state);
};

template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorRepeat>::CombatBehaviorTreeNodeObjectBase_Exit_12(CombatBehaviorNodeState* state)
{
    state->unk0C += -16;
}
}   // namespace f4m_1408700d0

// @f4 0x140870100
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorSequence>::Exit   combatbehaviortreenode.inl:25
namespace f4m_140870110 {
// Memory block the combat behavior tree nodes allocate from.
struct CombatBehaviorTreeMemory
{
    void* base;   // 0x00
    int unk08;    // 0x08
    int offset;   // 0x0C
};

class CombatBehaviorSequence;

// src: RTTI ?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorSequence
template <class T>
class CombatBehaviorTreeNodeObjectBase
{
public:
    virtual void CombatBehaviorTreeNodeObjectBase_Exit_14(CombatBehaviorTreeMemory* memory);
};

// Rewinds the block's offset by four bytes.
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorSequence>::CombatBehaviorTreeNodeObjectBase_Exit_14(CombatBehaviorTreeMemory* memory)
{
    memory->offset -= 4;
}
}   // namespace f4m_140870110

// @f4 0x140870270
// CombatBehaviorAccessors::Fail   combatbehavior.h:62
namespace f4m_140870280 {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* CombatBehaviorController_pCurrentThread;  // this thread's current state object

void CombatBehaviorThread_SetFailed(ThreadState* state, bool flag);  // the first step
void CombatBehaviorThread_Ascend(ThreadState* state);  // the second step

// src: reasoned name (one instance of a template). Runs both steps on this thread's state object.
void CombatBehaviorAccessors_Fail()
{
    ThreadState* state = CombatBehaviorController_pCurrentThread;
    CombatBehaviorThread_SetFailed(state, true);
    CombatBehaviorThread_Ascend(state);
}
}   // namespace f4m_140870280

// @f4 0x1408704e0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmallArray<CombatDelegateBase,2> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocat   bstscattertable.h:301
namespace f4m_1408704f0 {
// One entry of the hash map: key, value, chain link.
struct Entry1408704f0 {
    uint32_t key;            // 00
    void* value;             // 08
    Entry1408704f0* next;    // 10 (null when the slot is empty)
};

// A BSTScatterTable keyed by uint32_t.
struct ScatterTable1408704f0 {
    char pad00[4];
    uint32_t capacity;          // 04
    char pad08[8];
    Entry1408704f0* sentinel;   // 10 (end of chain)

    Entry1408704f0* BSTScatterTableKernel_GetAt_2(Entry1408704f0* entries, uint32_t hash, const uint32_t& key);
};

// BSTScatterTable::find: the entry for `key` in the chain of its bucket, or null.
Entry1408704f0* ScatterTable1408704f0::BSTScatterTableKernel_GetAt_2(Entry1408704f0* entries, uint32_t hash, const uint32_t& key)
{
    Entry1408704f0* result = NULL;
    if (entries != NULL)
    {
        Entry1408704f0* entry = &entries[hash & (capacity - 1)];
        if (entry != NULL && entry->next != NULL)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != NULL && entry != sentinel);
        }
    }
    return result;
}
}   // namespace f4m_1408704f0

// @f4 0x140870660
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmallArray<CombatDelegateBase,2> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator   bstscattertable.h:1133
namespace f4m_140870670 {
// One 24-byte slot of the table's bucket array, also used as the node of a
// collision chain.
struct TableBucket
{
    uint32_t key;       // 0x00
    uint32_t unk04;     // 0x04
    uint64_t value;     // 0x08
    TableBucket* next;  // 0x10
};

struct HashTable
{
    uint32_t unk00;        // 0x00
    uint32_t mask;         // 0x04
    uint64_t unk08;        // 0x08
    TableBucket* end;      // 0x10
    uint64_t unk18;        // 0x18
    TableBucket* buckets;  // 0x20
};

// Hashes a key into the table's bucket index space.
void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);

// Looks a key up in the hash table and reports its stored value.
bool BSTScatterTableBase_GetAtImpl(HashTable* table, const uint32_t* key, uint64_t* out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    TableBucket* found = nullptr;
    if (table->buckets != nullptr)
    {
        TableBucket* bucket = &table->buckets[hash & (table->mask - 1)];
        if (bucket != nullptr && bucket->next != nullptr)
        {
            do
            {
                if (bucket->key == *key)
                {
                    found = bucket;
                    break;
                }
                bucket = bucket->next;
            } while (bucket != nullptr && bucket != table->end);
        }
    }

    bool any = found != nullptr;
    if (any)
        *out = found->value;
    return any;
}
}   // namespace f4m_140870670

// @f4 0x1408706f0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTTuple<unsigned char,bool>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:1133
namespace f4m_140870700 {
void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);

struct SmallHashEntry_140870700 {
    uint32_t key;       
    uint8_t flagA;      
    uint8_t flagB;      
    uint8_t pad06[2];   
    uint64_t unk08;     
};

struct SmallHashTable_140870700 {
    uint32_t unk00;     
    uint32_t mask;      
    uint64_t unk08;     
    SmallHashEntry_140870700* end;   
    uint64_t unk18;     
    SmallHashEntry_140870700* buckets; 
};

bool BSTScatterTableBase_GetAtImpl_2(SmallHashTable_140870700* table, const uint32_t* key, uint8_t* out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    SmallHashEntry_140870700* found = 0;
    SmallHashEntry_140870700* buckets = table->buckets;
    if (buckets) {
        uint64_t index = (uint64_t)(table->mask - 1) & (uint64_t)hash;
        SmallHashEntry_140870700* entry = &buckets[index];
        if (entry && entry->unk08) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = (SmallHashEntry_140870700*)entry->unk08;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result) {
        uint8_t* src = (uint8_t*)found + 4;
        if (src != out) {
            out[0] = src[0];
            out[1] = src[1];
        }
    }

    return result;
}
}   // namespace f4m_140870700

// @f4 0x140870b10
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (__cdecl*)(float),CombatBehaviorExpression<CombatBehaviorFunc<float (__cdecl*)(void)> > > > >::GetClassType   combatbehaviortreenode.h:231
namespace f4m_140870b20 {
extern int DAT_145a5c7b0;
extern unsigned char DAT_145a5c7a8[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type();

void* CombatBehaviorTreeConditionalNode_GetClassType()
{
    if ((DAT_145a5c7b0 & 1) == 0)
    {
        DAT_145a5c7b0 = DAT_145a5c7b0 | 1;
        BSFixedString_ctor(DAT_145a5c7a8, "CombatBehaviorTreeConditionalNode");
        atexit_f(GetClassType_2_destroy_type);
    }
    return DAT_145a5c7a8;
}
}   // namespace f4m_140870b20

// @f4 0x140870d50
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<RandomChanceChildSelector> >::GetClassType   combatbehaviortreenode.h:92
namespace f4m_140870d60 {
extern int DAT_145a5c738;
extern unsigned char DAT_145a5c730[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_7();

void* CombatBehaviorTreeNodeObjectBase_GetClassType()
{
    if ((DAT_145a5c738 & 1) == 0)
    {
        DAT_145a5c738 = DAT_145a5c738 | 1;
        BSFixedString_ctor(DAT_145a5c730, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_7);
    }
    return DAT_145a5c730;
}
}   // namespace f4m_140870d60

// @f4 0x140870db0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorDynamicSelector<ConditionalChildSelector> >::GetClassType   combatbehaviortreenode.h:92
namespace f4m_140870dc0 {
extern int DAT_145a5c6d8;
extern unsigned char DAT_145a5c6d0[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_8();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_2()
{
    if ((DAT_145a5c6d8 & 1) == 0)
    {
        DAT_145a5c6d8 = DAT_145a5c6d8 | 1;
        BSFixedString_ctor(DAT_145a5c6d0, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_8);
    }
    return DAT_145a5c6d0;
}
}   // namespace f4m_140870dc0

// @f4 0x140870e10
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<NextChildSelector> >::GetClassType   combatbehaviortreenode.h:92
namespace f4m_140870e20 {
extern int DAT_145a5c618;
extern unsigned char DAT_145a5c610[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_9();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_3()
{
    if ((DAT_145a5c618 & 1) == 0)
    {
        DAT_145a5c618 = DAT_145a5c618 | 1;
        BSFixedString_ctor(DAT_145a5c610, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_9);
    }
    return DAT_145a5c610;
}
}   // namespace f4m_140870e20

// @f4 0x140871170
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorForceFail>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_140871180 {
extern int DAT_145a5c6e8;
extern unsigned char DAT_145a5c6e0[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_18();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_12()
{
    if ((DAT_145a5c6e8 & 1) == 0)
    {
        DAT_145a5c6e8 = DAT_145a5c6e8 | 1;
        BSFixedString_ctor(DAT_145a5c6e0, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_18);
    }
    return DAT_145a5c6e0;
}
}   // namespace f4m_140871180

// @f4 0x1408711d0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorIdle>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_1408711e0 {
struct StringEntry;
struct FixedString
{
    StringEntry* entry;
};

extern FixedString DAT_145a5c710;
extern uint32_t DAT_145a5c718;

void BSFixedString_ctor(FixedString* name, const char* text);
int atexit_f(void (*cleanup)());
void GetClassType_2_destroy_type_19();

FixedString* CombatBehaviorTreeNodeObjectBase_GetClassType_13()
{
    if (!(DAT_145a5c718 & 1))
    {
        DAT_145a5c718 |= 1;
        BSFixedString_ctor(&DAT_145a5c710, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_19);
    }
    return &DAT_145a5c710;
}
}   // namespace f4m_1408711e0

// @f4 0x140871230
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorRepeat>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_140871240 {
extern int DAT_145a5c608;
extern unsigned char DAT_145a5c600[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_20();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_14()
{
    if ((DAT_145a5c608 & 1) == 0)
    {
        DAT_145a5c608 = DAT_145a5c608 | 1;
        BSFixedString_ctor(DAT_145a5c600, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_20);
    }
    return DAT_145a5c600;
}
}   // namespace f4m_140871240

// @f4 0x1408712f0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorSequence>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_140871300 {
extern int DAT_145a5c628;
extern unsigned char DAT_145a5c620[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_22();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_16()
{
    if ((DAT_145a5c628 & 1) == 0)
    {
        DAT_145a5c628 = DAT_145a5c628 | 1;
        BSFixedString_ctor(DAT_145a5c620, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_22);
    }
    return DAT_145a5c620;
}
}   // namespace f4m_140871300

// @f4 0x140872110
// CombatBehaviorTreeCreateContextNodeBase::GetClassType   combatbehaviortreenode.h:326
namespace f4m_140872120 {
struct FixedString
{
    const char* entry;
};

extern FixedString DAT_145a59508;
extern uint32_t DAT_145a59510;

void BSFixedString_ctor(FixedString* destination, const char* text);
int atexit_f(void (*cleanup)());
void GetClassType_2_destroy_type_28();

const FixedString* CombatBehaviorTreeCreateContextNodeBase_GetClassType()
{
    if (!(DAT_145a59510 & 1))
    {
        DAT_145a59510 |= 1;
        BSFixedString_ctor(&DAT_145a59508, "CombatBehaviorTreeCreateContextNode");
        atexit_f(GetClassType_2_destroy_type_28);
    }
    return &DAT_145a59508;
}
}   // namespace f4m_140872120

// @f4 0x1408725d0
// CombatBehaviorAccessors::GetFailed   combatbehavior.h:59
namespace f4m_1408725e0 {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* CombatBehaviorController_pCurrentThread;  // this thread's current state object

// src: reasoned name. The part of the state object this test reads (+0x148).
struct ThreadStateMode {
    char unk000[0x148];
    uint32_t mode;  // 148
};

// src: reasoned name. Whether this thread's state object is in mode 1.
bool CombatBehaviorAccessors_GetFailed()
{
    return reinterpret_cast<ThreadStateMode*>(CombatBehaviorController_pCurrentThread)->mode == 1;
}
}   // namespace f4m_1408725e0

// @f4 0x140872600
// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::GetFirst   bstarray.inl:510
namespace f4m_140872610 {
// src: reasoned name. An object with a void* field at +0x0.
struct FieldHolder_ptr_0 {
    void* field;  // 0
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* BSTArray_GetFirst(const FieldHolder_ptr_0* holder)
{
    return holder->field;
}
}   // namespace f4m_140872610

// @f4 0x1408728a0
// BSTArray<CombatDelegateBase,BSTSmallArrayHeapAllocator<48> >::GetIndex   bstarray.inl:865
namespace f4m_1408728b0 {
struct BSSmallString_1408728b0 {
    unsigned int flags;
    unsigned int unk04;
    union {
        const char* heapData;
        char inlineData[0x30];
    };
    unsigned int length;
};

int64_t BSTArray_GetIndex(BSSmallString_1408728b0* self, const char** ptr)
{
    const char* data;
    if ((self->flags & 0x80000000u) != 0)
        data = self->inlineData;
    else
        data = self->heapData;

    return (*ptr - data) / 24;
}
}   // namespace f4m_1408728b0

// @f4 0x140872910
// CombatFlagsT<int>::GetMasked   combatdefs.h:41
namespace f4m_140872920 {
// Returns the bits of *value that are also set in mask.
unsigned int CombatFlagsT_GetMasked(const unsigned int* value, unsigned int mask)
{
    return *value & mask;
}
}   // namespace f4m_140872920

// @f4 0x140872960
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmallArray<CombatDelegateBase,2> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocat   bstscattertable.h:236
namespace f4m_140872970 {
// BSTScatterTableEntry<uint, BSTSmallArray<CombatDelegateBase,2>*>: one slot of the hash table.
struct UintBSTSmallArrayCombatDelegateBase2Entry {
    uint32_t key;
    void* value;
    UintBSTSmallArrayCombatDelegateBase2Entry* next;
};

// BSTScatterTableKernel for keys uint and values BSTSmallArray<CombatDelegateBase,2>*: the counts of a hash table.
struct UintBSTSmallArrayCombatDelegateBase2EntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSTSmallArrayCombatDelegateBase2Entry* GetNewEntry(UintBSTSmallArrayCombatDelegateBase2Entry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSTSmallArrayCombatDelegateBase2Entry* UintBSTSmallArrayCombatDelegateBase2EntryKernel::GetNewEntry(UintBSTSmallArrayCombatDelegateBase2Entry* entries)
{
    UintBSTSmallArrayCombatDelegateBase2Entry* entry = nullptr;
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
}   // namespace f4m_140872970

// @f4 0x1408729c0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IBSTCreator<CombatObjectBase> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsig   bstscattertable.h:236
namespace f4m_1408729d0 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t entryCount;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;

    ScatterEntry* BSTScatterTableKernel_GetNewEntry_2(ScatterEntry* entries);
};

ScatterEntry* ScatterTable::BSTScatterTableKernel_GetNewEntry_2(ScatterEntry* entries)
{
    ScatterEntry* entry = 0;
    if (freeCount)
    {
        const uint32_t mask = capacity - 1;
        do
        {
            freeHint = (freeHint - 1) & mask;
            ScatterEntry* candidate = &entries[freeHint];
            if (candidate->next == 0)
                entry = candidate;
        }
        while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_1408729d0

// @f4 0x140872a20
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTTuple<unsigned char,bool>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:236
namespace f4m_140872a30 {
struct HashEntry_140872a30
{
    uint64_t value;     // 00
    HashEntry_140872a30* next;    // 08
};

struct HashTable_140872a30
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_140872a30* BSTScatterTableKernel_GetNewEntry_3(HashTable_140872a30* table, HashEntry_140872a30* entries)
{
    HashEntry_140872a30* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_140872a30* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_140872a30

// @f4 0x140872a70
// CombatBehaviorAccessors::GetNode   combatbehavior.h:41
namespace f4m_140872a80 {
struct ThreadState140872a80 {
    char pad000[0x138];
    void* current;  // 138
};

// The current thread's state object (thread-local).
extern __declspec(thread) ThreadState140872a80* CombatBehaviorController_pCurrentThread;

// The current thread's object at +0x138 of its state.
void* CombatBehaviorAccessors_GetNode()
{
    return CombatBehaviorController_pCurrentThread->current;
}
}   // namespace f4m_140872a80

// @f4 0x140875a70
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (__cdecl*)(float),CombatBehaviorExpression<CombatBehaviorFunc<float (__cdecl*)(void)> > > > >::GetType   combatbehaviortreenode.h:230
namespace f4m_140875a80 {
extern int DAT_145a5c7b0;
extern unsigned char DAT_145a5c7a8[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type();

void* CombatBehaviorTreeConditionalNode_GetType()
{
    if ((DAT_145a5c7b0 & 1) == 0)
    {
        DAT_145a5c7b0 = DAT_145a5c7b0 | 1;
        BSFixedString_ctor(DAT_145a5c7a8, "CombatBehaviorTreeConditionalNode");
        atexit_f(GetClassType_2_destroy_type);
    }
    return DAT_145a5c7a8;
}
}   // namespace f4m_140875a80

// @f4 0x140875cb0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<RandomChanceChildSelector> >::GetType   combatbehaviortreenode.h:91
namespace f4m_140875cc0 {
extern int DAT_145a5c738;
extern unsigned char DAT_145a5c730[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_7();

void* CombatBehaviorTreeNodeObjectBase_GetType()
{
    if ((DAT_145a5c738 & 1) == 0)
    {
        DAT_145a5c738 = DAT_145a5c738 | 1;
        BSFixedString_ctor(DAT_145a5c730, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_7);
    }
    return DAT_145a5c730;
}
}   // namespace f4m_140875cc0

// @f4 0x140875d10
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorDynamicSelector<ConditionalChildSelector> >::GetType   combatbehaviortreenode.h:91
namespace f4m_140875d20 {
extern int DAT_145a5c6d8;
extern unsigned char DAT_145a5c6d0[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_8();

void* CombatBehaviorTreeNodeObjectBase_GetType_2()
{
    if ((DAT_145a5c6d8 & 1) == 0)
    {
        DAT_145a5c6d8 = DAT_145a5c6d8 | 1;
        BSFixedString_ctor(DAT_145a5c6d0, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_8);
    }
    return DAT_145a5c6d0;
}
}   // namespace f4m_140875d20

// @f4 0x140875d70
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<NextChildSelector> >::GetType   combatbehaviortreenode.h:91
namespace f4m_140875d80 {
extern int DAT_145a5c618;
extern unsigned char DAT_145a5c610[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_9();

void* CombatBehaviorTreeNodeObjectBase_GetType_3()
{
    if ((DAT_145a5c618 & 1) == 0)
    {
        DAT_145a5c618 = DAT_145a5c618 | 1;
        BSFixedString_ctor(DAT_145a5c610, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_9);
    }
    return DAT_145a5c610;
}
}   // namespace f4m_140875d80

// @f4 0x1408760d0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorForceFail>::GetType   combatbehaviortreenode.h:91
namespace f4m_1408760e0 {
struct FixedString
{
    const char* text;
};

extern FixedString DAT_145a5c6e0;
extern uint32_t DAT_145a5c6e8;
void GetClassType_2_destroy_type_31();

void BSFixedString_ctor(FixedString* name, const char* text);
int atexit_f(void (*cleanup)());

FixedString* CombatBehaviorTreeNodeObjectBase_GetType_12()
{
    if (!(DAT_145a5c6e8 & 1))
    {
        DAT_145a5c6e8 |= 1;
        BSFixedString_ctor(&DAT_145a5c6e0, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_31);
    }
    return &DAT_145a5c6e0;
}
}   // namespace f4m_1408760e0

// @f4 0x140876130
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorIdle>::GetType   combatbehaviortreenode.h:91
namespace f4m_140876140 {
extern int DAT_145a5c718;
extern unsigned char DAT_145a5c710[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_32();

void* CombatBehaviorTreeNodeObjectBase_GetType_13()
{
    if ((DAT_145a5c718 & 1) == 0)
    {
        DAT_145a5c718 = DAT_145a5c718 | 1;
        BSFixedString_ctor(DAT_145a5c710, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_32);
    }
    return DAT_145a5c710;
}
}   // namespace f4m_140876140

// @f4 0x140876190
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorRepeat>::GetType   combatbehaviortreenode.h:91
namespace f4m_1408761a0 {
extern int DAT_145a5c608;
extern unsigned char DAT_145a5c600[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_20();

void* CombatBehaviorTreeNodeObjectBase_GetType_14()
{
    if ((DAT_145a5c608 & 1) == 0)
    {
        DAT_145a5c608 = DAT_145a5c608 | 1;
        BSFixedString_ctor(DAT_145a5c600, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_20);
    }
    return DAT_145a5c600;
}
}   // namespace f4m_1408761a0

// @f4 0x140876250
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorSequence>::GetType   combatbehaviortreenode.h:91
namespace f4m_140876260 {
extern int DAT_145a5c628;
extern unsigned char DAT_145a5c620[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_22();

void* CombatBehaviorTreeNodeObjectBase_GetType_16()
{
    if ((DAT_145a5c628 & 1) == 0)
    {
        DAT_145a5c628 = DAT_145a5c628 | 1;
        BSFixedString_ctor(DAT_145a5c620, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_22);
    }
    return DAT_145a5c620;
}
}   // namespace f4m_140876260

// @f4 0x140876490
// CombatBehaviorTreeValueNode<unsigned int>::GetType   combatbehaviortreenode.h:272
namespace f4m_1408764a0 {
void CombatBehaviorTreeValueNode_GetClassType();

void CombatBehaviorTreeValueNode_GetType(void)
{
    CombatBehaviorTreeValueNode_GetClassType();
    return;
}
}   // namespace f4m_1408764a0

// @f4 0x1408764a0
// CombatBehaviorTreeValueNode<float>::GetType   combatbehaviortreenode.h:272
namespace f4m_1408764b0 {
void CombatBehaviorTreeValueNode_GetClassType_2();

void CombatBehaviorTreeValueNode_GetType_2(void)
{
    CombatBehaviorTreeValueNode_GetClassType_2();
    return;
}
}   // namespace f4m_1408764b0

// @f4 0x1408764d0
// CombatBehaviorTreeCreateContextNodeBase::GetType   combatbehaviortreenode.h:325
namespace f4m_1408764e0 {
extern int DAT_145a59510;
extern unsigned char DAT_145a59508[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_28();

void* CombatBehaviorTreeCreateContextNodeBase_GetType()
{
    if ((DAT_145a59510 & 1) == 0)
    {
        DAT_145a59510 = DAT_145a59510 | 1;
        BSFixedString_ctor(DAT_145a59508, "CombatBehaviorTreeCreateContextNode");
        atexit_f(GetClassType_2_destroy_type_28);
    }
    return DAT_145a59508;
}
}   // namespace f4m_1408764e0

// @f4 0x140876530
// CombatBehaviorTreeValueNodeT<unsigned int,int>::GetValue   combatbehaviortreenode.h:283
namespace f4m_140876540 {
// src: reasoned name. An object with a uint32_t field at +0x30.
struct FieldHolder_u32_30 {
    char unk00[0x30];
    uint32_t field;  // 30
};

// src: reasoned name (one instance of a field getter). Returns the field.
uint32_t CombatBehaviorTreeValueNodeT_GetValue(const FieldHolder_u32_30* holder)
{
    return holder->field;
}
}   // namespace f4m_140876540

// @f4 0x140876670
// CombatBehaviorTreeValueNodeT<float,CombatBehaviorExpression<CombatBehaviorFunc1<float (__cdecl*)(Actor *),CombatBehaviorTree::CombatBehaviorAttacker> > >::GetValue   combatbehaviortreenode.h:283
namespace f4m_140876680 {
class StepTarget;

// src: reasoned name. A step: what it is run on at +0x30 (a function) and the source of its argument at +0x38.
struct DeferredCall {
    char unk00[0x30];
    void (*run)(StepTarget* target);  // 30
    char source[8];                   // 38
};

StepTarget* CombatBehaviorTree_CombatBehaviorAttacker_op_convert(void* source);  // resolves the argument

// src: reasoned name (one instance of a template). Resolves the argument and runs the call on it.
void CombatBehaviorTreeValueNodeT_GetValue_4(DeferredCall* call)
{
    call->run(CombatBehaviorTree_CombatBehaviorAttacker_op_convert(call->source));
}
}   // namespace f4m_140876680

// @f4 0x140876790
// BSTArray<BSTTuple<float,BSTTuple<unsigned int,bool> >,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1408767a0 {
// A BSTArray on a scrap heap, seen as its allocator and base parts.
struct ScrapArrayParts {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::reserve, one instance of the template). Makes room for count items of
// 0xc bytes through a temporary scrap-allocator functor.
void BSTArray_InitialReserve(ScrapArrayParts* array, uint32_t count)
{
    BSTArrayBase_InitialReserve(&array->base, BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&array->allocator), count, 0xc);
}
}   // namespace f4m_1408767a0

// @f4 0x140876870
// BSTArray<BSTTuple<float,BSTTuple<unsigned int,bool> >,BSScrapArrayAllocator>::Insert   bstarray.inl:745
namespace f4m_140876880 {
// addr: 0x140876880
// src: PC_PDB_2019 0x140876880
// src: reasoned layouts from the disassembly
// BSTArray<BSTTuple<float,BSTTuple<unsigned int,bool> >,BSScrapArrayAllocator>::Insert

extern unsigned char DAT_142c49db8[];

struct AllocatorFunctor_140876880 {
    void* vtbl;
    void* allocator;
};

bool BSTArrayBase_InsertUninitialized(void* base, AllocatorFunctor_140876880& allocator, void* items,
                   uint32_t capacity, uint32_t position, uint32_t itemSize);

struct InnerTuple_140876880 {
    InnerTuple_140876880(const InnerTuple_140876880& rhs) : first(rhs.first), second(rhs.second)  // memberwise
    {
    }
    uint32_t first;
    bool second;
};

struct OuterTuple_140876880 {
    OuterTuple_140876880(const OuterTuple_140876880& rhs) : first(rhs.first), second(rhs.second)  // memberwise
    {
    }
    float first;
    InnerTuple_140876880 second;
};

struct ScrapTupleArray_140876880 {
    void* heap;
    OuterTuple_140876880* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;
};

bool BSTArray_Insert(ScrapTupleArray_140876880* self, uint32_t aiIndex, const OuterTuple_140876880& aValue) {
    AllocatorFunctor_140876880 functor;
    functor.vtbl = DAT_142c49db8;
    functor.allocator = self;
    OuterTuple_140876880* p = self->data;
    bool result = BSTArrayBase_InsertUninitialized(&self->size, functor, p, self->capacity, aiIndex, sizeof(OuterTuple_140876880));
    if (result) {
        p = &self->data[aiIndex];
        new (p) OuterTuple_140876880(aValue);
    }
    return result;
}
}   // namespace f4m_140876880

// @f4 0x140876900
// BSTArray<BSFastNavmeshEdgeHandle,BSTArrayHeapAllocator>::Insert   bstarray.inl:763
namespace f4m_140876910 {
struct ScrapEntry_140876910 {
    uint64_t key;            
    uint16_t flags;          
    uint8_t unk0a;           
    uint8_t unk0b;           
    uint32_t unk0c;          
    uint32_t value;          
    uint32_t unk14;          
};

struct ScrapEntryArray_140876910 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;             
};

typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> ScrapEntryAllocatorFunctor_140876910;

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* items,
                   uint32_t capacity, uint32_t index, uint32_t itemSize);

bool BSTArray_Insert_2(ScrapEntryArray_140876910* array, uint32_t index, const ScrapEntry_140876910* entry)
{
    ScrapEntryAllocatorFunctor_140876910 allocator(&array->allocator);
    bool added = BSTArrayBase_InsertUninitialized(&array->base, allocator, array->allocator.data, array->allocator.capacity, index, sizeof(ScrapEntry_140876910));
    if (added)
    {
        ScrapEntry_140876910* slot = (ScrapEntry_140876910*)array->allocator.data + index;
        if (slot)
        {
            slot->key = entry->key;
            slot->flags = entry->flags;
            slot->value = entry->value;
        }
    }
    return added;
}
}   // namespace f4m_140876910

// @f4 0x140876a50
// BSTArray<BSTTuple<float,BSTTuple<unsigned int,bool> >,BSScrapArrayAllocator>::InsertUninitialized   bstarray.inl:1024
namespace f4m_140876a60 {
// A BSTArray on the scrap heap (allocator first, then the count).
struct ScrapArrayForResize : public BSScrapArrayAllocator, public BSTArrayBase {
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, void* data,
                   uint32_t capacity, uint32_t count, uint32_t itemSize);  // sets the item count, growing the block

// src: reasoned name (BSScrapArray<T>::resize, one instance of the template). Sets the count to the given number of
// 0xc-byte items, passing the current block and capacity with a scrap-allocator functor.
void BSTArray_InsertUninitialized(ScrapArrayForResize* array, uint32_t count)
{
    uint32_t capacity = array->capacity;
    void* data = array->data;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    BSTArrayBase_InsertUninitialized(&static_cast<BSTArrayBase&>(*array), allocator, data, capacity, count, 0xc);
}
}   // namespace f4m_140876a60

// @f4 0x140876a90
// BSTArray<BSFastNavmeshEdgeHandle,BSTArrayHeapAllocator>::InsertUninitialized   bstarray.inl:1024
namespace f4m_140876aa0 {
// A BSTArray on the engine heap (allocator first, then the count).
struct HeapArrayForResize : public BSTArrayHeapAllocator, public BSTArrayBase {
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, void* data,
                   uint32_t capacity, uint32_t count, uint32_t itemSize);  // sets the item count, growing the block

// src: reasoned name (BSTArray<T>::resize, one instance of the template). Sets the count to the given number of
// 0x18-byte items, passing the current block and capacity with a heap-allocator functor.
void BSTArray_InsertUninitialized_2(HeapArrayForResize* array, uint32_t count)
{
    uint32_t capacity = array->capacity;
    void* data = array->data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    BSTArrayBase_InsertUninitialized(&static_cast<BSTArrayBase&>(*array), allocator, data, capacity, count, 0x18);
}
}   // namespace f4m_140876aa0

// @f4 0x140876e60
// BSSpinLock::IsLockedByUs   bsspinlock.h:156
namespace f4m_140876e70 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

// src: reasoned name. Whether the recorded thread id is the calling thread's.
bool BSSpinLock_IsLockedByUs(const uint32_t* threadId)
{
    return *threadId == GetCurrentThreadId();
}
}   // namespace f4m_140876e70

// @f4 0x140876ec0
// CombatBehaviorDynamicSelector<ConditionalChildSelector>::LoadGame   combatbehaviorflowcontrol.inl:314
namespace f4m_140876ed0 {
struct Object;
struct Type_146a8c8f0;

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
	char pad00[0x8];
	unsigned __int64 u8;
	Member10_Object k10;
	Member14_Object k14;
	Member18_Object k18;
};

struct Type_146a8c8f0
{
	char pad00[0x138];
	unsigned __int64 u138;
	char pad140[0x18];
	unsigned __int64 u158;
};

extern unsigned int DAT_1438cce00;
extern __declspec(thread) Type_146a8c8f0* CombatBehaviorController_pCurrentThread;
extern MemoryManager DAT_1438cc980;
void BGSLoadGameBuffer_LoadDataEndian(unsigned __int64, void*, unsigned int, unsigned int);
void AITimer_LoadGame(void*, unsigned __int64);
void MemoryManager_UpdateInitState(void*, void*);
unsigned __int64 CombatBehaviorThread_ctor(unsigned __int64, unsigned __int64, Type_146a8c8f0*);
void CombatBehaviorThread_Descend_2(unsigned __int64, unsigned __int64);
void CombatBehaviorThread_Load(unsigned __int64, unsigned __int64);

void CombatBehaviorDynamicSelector_LoadGame(Object* apThis, unsigned __int64 auiArg1)
{
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->k10, 4, 4);
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->k14, 4, 4);
	AITimer_LoadGame(&apThis->k18, auiArg1);
	Type_146a8c8f0* v0 = CombatBehaviorController_pCurrentThread;
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r4 = (unsigned __int64)DAT_1438cc980.Allocate(0x198, 0, false);
	unsigned __int64 v1;
	v1 = r4;
	if (r4)
	{
	unsigned __int64 r5 = CombatBehaviorThread_ctor(r4, v0->u158, v0);
	v1 = r5;
	}
	apThis->u8 = v1;
	CombatBehaviorThread_Descend_2(v1, v0->u138);
	CombatBehaviorThread_Load(auiArg1, apThis->u8);
}
}   // namespace f4m_140876ed0

// @f4 0x140877170
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<NextChildSelector> >::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_140877180 {
void CombatBehaviorStack_CheckBuffer(void* object, int value);
void BGSLoadGameBuffer_LoadDataEndian(void* object, void* pointer, uint32_t count, uint32_t size);

struct Element
{
    uint32_t unknown000;
    uint32_t unknown004;
};

struct Object
{
    uint8_t* base;
    uint8_t unknown008[4];
    uint32_t unknown00c;
    uint8_t unknown010[0x110];
    uint32_t unknown120;
};

void CombatBehaviorTreeNodeObjectBase_LoadGame_2(void* context, Object* object, void* destination)
{
    uint32_t nextOffset = object->unknown00c + 8;
    CombatBehaviorStack_CheckBuffer(object, nextOffset);
    uint32_t currentOffset = object->unknown00c;
    object->unknown00c = nextOffset;
    Element* element = (Element*)(object->base + currentOffset);
    if (element != nullptr)
    {
        element->unknown004 = 0xffffffff;
    }
    BGSLoadGameBuffer_LoadDataEndian(destination, object->base + object->unknown120 + 4, 4, 4);
}
}   // namespace f4m_140877180

// @f4 0x140877590
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorForceFail>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_1408775a0 {
struct CombatAction;

struct ActionBuffer
{
    char* data;
    uint32_t capacity;
    uint32_t usedSize;
};

void CombatBehaviorStack_CheckBuffer(ActionBuffer* buffer, uint32_t size);

void CombatBehaviorTreeNodeObjectBase_LoadGame_8(CombatAction*, ActionBuffer* buffer)
{
    const uint32_t newSize = buffer->usedSize + sizeof(uint32_t);
    CombatBehaviorStack_CheckBuffer(buffer, newSize);
    buffer->usedSize = newSize;
}
}   // namespace f4m_1408775a0

// @f4 0x1408775c0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorIdle>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_1408775d0 {
void CombatBehaviorStack_CheckBuffer(void* object, int value);
void CombatBehaviorIdle_ctor(void* element, float value);
void CombatBehaviorIdle_LoadGame(void* pointer, void* source);

extern float DAT_142c5fdb0;

struct Element
{
    float unknown000;
};

struct Object
{
    uint8_t* base;
    uint8_t unknown008[4];
    uint32_t unknown00c;
    uint8_t unknown010[0x110];
    uint32_t unknown120;
};

void CombatBehaviorTreeNodeObjectBase_LoadGame_9(void* context, Object* object, void* source)
{
    uint32_t nextOffset = object->unknown00c + 8;
    CombatBehaviorStack_CheckBuffer(object, nextOffset);
    uint32_t currentOffset = object->unknown00c;
    object->unknown00c = nextOffset;
    Element* element = (Element*)(object->base + currentOffset);
    if (element != nullptr)
    {
        CombatBehaviorIdle_ctor(element, DAT_142c5fdb0);
    }
    CombatBehaviorIdle_LoadGame(object->base + object->unknown120, source);
}
}   // namespace f4m_1408775d0

// @f4 0x140877620
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorRepeat>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_140877630 {
inline void* operator new(size_t, void* where) throw() { return where; }
inline void operator delete(void*, void*) throw() {}

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // CombatBehaviorStack::CheckBuffer  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t newSize);

    // Pushes a new T (its size rounded up to 4 bytes).  src: reasoned
    template <class T>
    T* Allocate()
    {
        uint32_t newSize = size + ((sizeof(T) + 3) & ~3u);
        CombatBehaviorStack_CheckBuffer(newSize);
        uint32_t offset = size;
        size = newSize;
        return new (buffer + offset) T;
    }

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

// src: RTTI (class key)
class BGSLoadFormBuffer;

// class key unknown (no RTTI)
class CombatBehaviorRepeat {
public:
    // src: reasoned (the values the game stores, in its order)
    CombatBehaviorRepeat()
    {
        value00 = 3;
        value04 = 0x3A83126F;
        value08 = -3.402823466e+38f;
        value0C = -3.402823466e+38f;
    }

    uint32_t value00;
    uint32_t value04;
    float value08;
    float value0C;

    // CombatBehaviorRepeat::LoadGame  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorRepeat_LoadGame(BGSLoadFormBuffer* buffer);
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void LoadGame(CombatBehaviorThread* thread, BGSLoadFormBuffer* buffer);
};

// Pushes a new CombatBehaviorRepeat and loads its state.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorRepeat>::LoadGame(CombatBehaviorThread* thread, BGSLoadFormBuffer* buffer)
{
    thread->stack.Allocate<CombatBehaviorRepeat>();
    thread->GetObject<CombatBehaviorRepeat>()->CombatBehaviorRepeat_LoadGame(buffer);
}
}   // namespace f4m_140877630

// @f4 0x140877700
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorSequence>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_140877710 {
inline void* operator new(size_t, void* where) throw() { return where; }
inline void operator delete(void*, void*) throw() {}

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // CombatBehaviorStack::CheckBuffer  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t newSize);

    // Pushes a new T (its size rounded up to 4 bytes).  src: reasoned
    template <class T>
    T* Allocate()
    {
        uint32_t newSize = size + ((sizeof(T) + 3) & ~3u);
        CombatBehaviorStack_CheckBuffer(newSize);
        uint32_t offset = size;
        size = newSize;
        return new (buffer + offset) T;
    }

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

// src: RTTI (class key)
class BGSLoadFormBuffer;

// class key unknown (no RTTI)
class CombatBehaviorSequence {
public:
    // src: reasoned (the values the game stores, in its order)
    CombatBehaviorSequence()
    {
        value00 = 0;
    }

    uint32_t value00;

    // CombatBehaviorSequence::LoadGame  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorSequence_LoadGame(BGSLoadFormBuffer* buffer);
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void LoadGame(CombatBehaviorThread* thread, BGSLoadFormBuffer* buffer);
};

// Pushes a new CombatBehaviorSequence and loads its state.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorSequence>::LoadGame(CombatBehaviorThread* thread, BGSLoadFormBuffer* buffer)
{
    thread->stack.Allocate<CombatBehaviorSequence>();
    thread->GetObject<CombatBehaviorSequence>()->CombatBehaviorSequence_LoadGame(buffer);
}
}   // namespace f4m_140877710

// @f4 0x140878c60
// CombatAutoSwapSpinlocks::Lock   combatevent.h:117
namespace f4m_140878c70 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

void BSSpinLock_Lock(void* obj, int flag);

struct Holder140878c70 {
    BSSpinLock* lock;
    void* obj;

    void CombatAutoSwapSpinlocks_Lock(BSSpinLock* a_lock, void* a_obj);
};

// Records the lock and object, releases one level of the lock held by the current thread, then hands the object on.
// src: reasoned name unknown; kept as the placeholder.
void Holder140878c70::CombatAutoSwapSpinlocks_Lock(BSSpinLock* a_lock, void* a_obj)
{
    if (a_lock->owningThread == GetCurrentThreadId()) {
        lock = a_lock;
        obj = a_obj;
        uint32_t count = a_lock->lockCount;
        uint32_t newCount = count - 1;
        if (newCount == 0) {
            a_lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&a_lock->lockCount, newCount, count);
        } else {
            _InterlockedDecrement((long*)&a_lock->lockCount);
        }
        BSSpinLock_Lock(obj, 0);
    }
}
}   // namespace f4m_140878c70

// @f4 0x140878cd0
// BSTArray<CombatDelegateBase,BSTSmallArrayHeapAllocator<48> >::MoveItems   bstarray.inl:1478
namespace f4m_140878ce0 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x30 bytes inline (count after the inline space).
struct SmallArray30 : public BSTSmallArrayHeapAllocator<0x30>, public BSTArrayBase {
};

// src: reasoned name (BSTSmallArray<T>::MoveItems, one instance of the template). Moves count 0x18-byte items
// from srcIndex to destIndex within the array's storage (inline or heap).
void BSTArray_MoveItems(SmallArray30* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    void* data = (array->capacityAndFlag & 0x80000000) ? static_cast<void*>(array->inlineData) : array->heapData;
    array->MoveItems(data, destIndex, srcIndex, count, 0x18);
}
}   // namespace f4m_140878ce0

// @f4 0x140878e30
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IBSTCreator<CombatObjectBase> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsig   bstscattertable.h:148
namespace f4m_140878e40 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_2()
{
}
}   // namespace f4m_140878e40

// @f4 0x140878e40
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTTuple<unsigned char,bool>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:148
namespace f4m_140878e50 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_140878e50

// @f4 0x140878e60
// CombatBehaviorThread::Pause   combatbehaviorthread.h:91
namespace f4m_140878e70 {
// Sets bit 0 of the flags word at +0x150.
void CombatBehaviorThread_Pause(void* obj)
{
    *(uint32_t*)((char*)obj + 0x150) |= 1u;
}
}   // namespace f4m_140878e70

// @f4 0x140878ed0
// CombatBehaviorThread::QAborted   combatbehaviorthread.h:81
namespace f4m_140878ee0 {
// src: reasoned name. The fields this function touches.
struct Record_140878ee0 {
    char unk0[0x148];
    uint32_t state;  // 148
};

// src: reasoned name. Whether the state is 2.
bool CombatBehaviorThread_QAborted(const Record_140878ee0* record)
{
    return record->state == 2;
}
}   // namespace f4m_140878ee0

// @f4 0x140878f40
// CombatActorHitEvent::QAttacker   combatevents.h:37
namespace f4m_140878f50 {
// src: reasoned name. An object with a void* field at +0x0.
struct FieldHolder_ptr_0 {
    void* field;  // 0
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* CombatActorHitEvent_QAttacker(const FieldHolder_ptr_0* holder)
{
    return holder->field;
}
}   // namespace f4m_140878f50

// @f4 0x140878f50
// CombatMeleeAttackEvent::QAttacker   combatevents.h:61
namespace f4m_140878f60 {
// src: reasoned name. An object with a void* field at +0x0.
struct FieldHolder_ptr_0 {
    void* field;  // 0
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* CombatMeleeAttackEvent_QAttacker(const FieldHolder_ptr_0* holder)
{
    return holder->field;
}
}   // namespace f4m_140878f60

// @f4 0x140878f70
// BSTSmallArrayHeapAllocator<256>::QBuffer   bstsmallarray.inl:77
namespace f4m_140878f80 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls140878f80 {
public:
    uint32_t f00;           // +0x00 flag word (0x80000000 = embedded form)
    uint32_t unk04;         // +0x04 (Q4 debt)
    void* f08;              // +0x08 embedded base or pointer

    void* BSTSmallArrayHeapAllocator_QBuffer();
};

void* Cls140878f80::BSTSmallArrayHeapAllocator_QBuffer()
{
    if (f00 & 0x80000000u) {
        return &f08;
    }
    return f08;
}
}   // namespace f4m_140878f80

// @f4 0x140878f90
// BSTSmallArrayHeapAllocator<320>::QBuffer   bstsmallarray.inl:77
namespace f4m_140878fa0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls140878fa0 {
public:
    uint32_t f00;           // +0x00 flag word (0x80000000 = embedded form)
    uint32_t unk04;         // +0x04 (Q4 debt)
    void* f08;              // +0x08 embedded base or pointer

    void* BSTSmallArrayHeapAllocator_QBuffer_2();
};

void* Cls140878fa0::BSTSmallArrayHeapAllocator_QBuffer_2()
{
    if (f00 & 0x80000000u) {
        return &f08;
    }
    return f08;
}
}   // namespace f4m_140878fa0

// @f4 0x140879010
// CombatBehaviorTreeNode::QChildCount   combatbehaviortreenode.h:41
namespace f4m_140879020 {
// src: reasoned name. An object with a uint32_t field at +0x20.
struct FieldHolder_u32_20 {
    char unk00[0x20];
    uint32_t field;  // 20
};

// src: reasoned name (one instance of a field getter). Returns the field.
uint32_t CombatBehaviorTreeNode_QChildCount(const FieldHolder_u32_20* holder)
{
    return holder->field;
}
}   // namespace f4m_140879020

// @f4 0x140879030
// IMovementQueryStaticAvoider::QClassType   imovementstaticavoider.h:74
namespace f4m_140879040 {
struct StaticObject;

extern StaticObject IMovementQueryStaticAvoider_TypeString;  // a static object

// src: reasoned name (one instance of a singleton getter). Returns the static object.
StaticObject* IMovementQueryStaticAvoider_QClassType()
{
    return &IMovementQueryStaticAvoider_TypeString;
}
}   // namespace f4m_140879040

// @f4 0x140879040
// CombatController::QCombatBlackboard   combatcontroller.h:121
namespace f4m_140879050 {
// src: reasoned name. An object with a void* field at +0x58.
struct FieldHolder_ptr_58 {
    char unk00[0x58];
    void* field;  // 58
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* CombatController_QCombatBlackboard(const FieldHolder_ptr_58* holder)
{
    return holder->field;
}
}   // namespace f4m_140879050

// @f4 0x140879050
// CombatBehaviorController::QCombatController   combatbehaviorcontroller.h:42
namespace f4m_140879060 {
// src: reasoned name. An object with a void* field at +0x68.
struct FieldHolder_ptr_68 {
    char unk00[0x68];
    void* field;  // 68
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* CombatBehaviorController_QCombatController(const FieldHolder_ptr_68* holder)
{
    return holder->field;
}
}   // namespace f4m_140879060

// @f4 0x140879060
// CombatController::QCombatInventory   combatcontroller.h:120
namespace f4m_140879070 {
// src: reasoned name. An object with a void* field at +0x50.
struct FieldHolder_ptr_50 {
    char unk00[0x50];
    void* field;  // 50
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* CombatController_QCombatInventory(const FieldHolder_ptr_50* holder)
{
    return holder->field;
}
}   // namespace f4m_140879070

// @f4 0x140879070
// CombatBehaviorThread::QCompleted   combatbehaviorthread.h:75
namespace f4m_140879080 {
// src: reasoned name. The fields this function touches.
struct Record_140879080 {
    char unk0[0x138];
    void* pointer;  // 138
};

// src: reasoned name. Whether the pointer at +0x138 is null.
bool CombatBehaviorThread_QCompleted(const Record_140879080* record)
{
    return record->pointer == 0;
}
}   // namespace f4m_140879080

// @f4 0x1408790a0
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BSTTuple<unsigned char,bool>,BSTDefaultScatterTable<unsigned int,BSTTuple<unsigned char,bool> > > >::QContainsKey   bsthashmap.h:216
namespace f4m_1408790b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_QContainsKeyImpl(void*);

void BSTHashMapBase_QContainsKey(Object* apArg1)
{
    BSTScatterTableBase_QContainsKeyImpl(&apArg1->m8);
}
}   // namespace f4m_1408790b0

// @f4 0x1408790b0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTTuple<unsigned char,bool>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:360
namespace f4m_1408790c0 {
struct BSTTuple8790c0 {
    uint8_t first;
    bool second;
};

struct BSTScatterTableEntry8790c0 {
    uint32_t key;
    BSTTuple8790c0 value;
    BSTScatterTableEntry8790c0* next;
};

struct BSTScatterTableKernel8790c0 {
    int32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry8790c0* pTerminator;

    bool QContainsKey(BSTScatterTableEntry8790c0 const* apTable, unsigned int auiHashValue, unsigned int const& aKey) const;
};

// src: PC_PDB_2019 0x1408790c0
bool BSTScatterTableKernel8790c0::QContainsKey(BSTScatterTableEntry8790c0 const* apTable, unsigned int auiHashValue, unsigned int const& aKey) const
{
    BSTScatterTableEntry8790c0 const* result = 0;
    if (apTable) {
        BSTScatterTableEntry8790c0 const* entry = &apTable[(uiSize - 1) & auiHashValue];
        if (entry && entry->next) {
            unsigned int wanted;
            wanted = aKey;
            do {
                if (entry->key == wanted) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != pTerminator);
        }
    }
    return result ? true : false;
}
}   // namespace f4m_1408790c0

// @f4 0x140879100
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTTuple<unsigned char,bool>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:1138
namespace f4m_140879110 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);

struct Entry_140879110 { uint32_t key; Entry_140879110* next; };

struct Table_140879110 {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry_140879110* sentinel;
    uint8_t pad18[0x8];
    Entry_140879110* entries;

    __forceinline Entry_140879110* find(const uint32_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        Entry_140879110* result = 0;
        if (entries) {
            Entry_140879110* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

// src: reasoned name (hash-table membership test)
bool ScatterSetContains_140879110(Table_140879110* table, const uint32_t& key)
{
    return table->find(key) ? true : false;
}
}   // namespace f4m_140879110

// @f4 0x140879640
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<CombatObjectBase>,512,BSTSingletonImplicit> >::QInstance   bstsingleton.h:412
namespace f4m_140879650 {
// src: PC_PDB_2019 0x140879650
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<CombatObjectBase>,64,BSTSingletonImplicit> >::QInstance


extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class CombatObjectBase;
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
extern char DAT_14374dd44;

// src: PC_PDB_2019 (BSTFactoryManager: a BSTStaticHashMap<Key, const Creator*, N>, reduced)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    typedef FactoryMapEntry<Key, Creator> Entry;

    BSTFactoryManager() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((Entry*)&DAT_14374dd44), pEntries(0) {}
    ~BSTFactoryManager();

    uint64_t uiHashPad;                 // 00
    uint32_t uiPad08;                   // 08
    uint32_t uiCapacity;                // 0c
    uint32_t uiFree;                    // 10
    uint32_t uiGood;                    // 14
    Entry* pSentinel;                   // 18
    Entry staticEntries[(N<=8?8:N<=16?16:N<=32?32:N<=64?64:N<=128?128:N<=256?256:N<=512?512:1024)];             // 20
    Entry* pEntries;                    // 620 (N = 64)
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef BSTFactoryManager<unsigned int, IBSTCreator<CombatObjectBase>, 512, BSTSingletonImplicit> FactoryInstance;

extern unsigned int DAT_145a595cc;
extern uint32_t DAT_145a5c5f8;
extern FactoryInstance DAT_145a595d0;
void QInstance_10_destroy_instance();

template <>
FactoryInstance& BSTSingletonImplicit<FactoryInstance>::QInstance()
{
    struct SpinCounter { unsigned int uiCount; };
    unsigned int uiBarrier = DAT_145a595cc;
    if (uiBarrier != 2)
    {
        uiBarrier = (unsigned int)_InterlockedCompareExchange((long*)&DAT_145a595cc, 1, 0);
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
                uiBarrier = DAT_145a595cc;
            } while (uiBarrier == 1);
        }
    }

    if (!(DAT_145a5c5f8 & 1))
    {
        DAT_145a5c5f8 |= 1;
        new (&DAT_145a595d0) FactoryInstance;
        atexit(QInstance_10_destroy_instance);
    }

    if (uiBarrier == 0)
    {
        _mm_mfence();
        DAT_145a595cc = 2;
    }
    return DAT_145a595d0;
}
}   // namespace f4m_140879650

// @f4 0x14087a540
// BSTFactoryManager<unsigned int,IBSTCreator<CombatObjectBase>,512,BSTSingletonImplicit>::RegisterFactory   bstfactory.h:100
namespace f4m_14087a550 {
void BSTScatterTableBase_SetAtImpl_3(uint64_t* next, uint64_t value, uint64_t* count);

bool BSTFactoryManager_RegisterFactory(uint64_t* object, uint64_t source, uint64_t count)
{
    BSTScatterTableBase_SetAtImpl_3(object + 1, source, &count);
    return true;
}
}   // namespace f4m_14087a550

// @f4 0x14087a560
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmallArray<CombatDelegateBase,2> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator   bstscattertable.h:916
namespace f4m_14087a570 {
// Resizes a scatter table and re-inserts the occupied entries of the old table.
// src: PDB 1.10.155 (BSTScatterTableBase<...>::Rehash)

extern unsigned char DAT_1438cc980[];  // memory manager buffer
extern unsigned DAT_1438cce00;         // memory manager init fence

void MemoryManager_UpdateInitState(void* buffer, unsigned* fence);                         // MemoryManager::UpdateInitState
void* MemoryManager_Allocate(void* buffer, size_t bytes, unsigned align, bool aligned); // MemoryManager::Allocate
void MemoryManager_Deallocate(void* buffer, const void* memory, bool aligned);        // MemoryManager::Deallocate
void BSCRC32_GenerateCRC(unsigned* crc, unsigned key, unsigned seed);            // BSCRC32::GenerateCRC
void BSTScatterTableKernel_SetAt_6(void* table, void* entries, unsigned crc, void* entry); // SetAt

// BSTScatterTableEntry<unsigned, BSTSmallArray<CombatDelegateBase, 2> *, ...>  src: PDB 1.10.155
struct RehashEntry
{
    unsigned Key;
    void* Value;
    RehashEntry* pNext;
};

// BSTScatterTableBase<...>  src: PDB 1.10.155
struct RehashTable
{
    unsigned char gap0;
    unsigned uiSize;
    unsigned uiFree;
    unsigned uiLastFree;
    unsigned char gap10[0x10];
    RehashEntry* pTable;
};

void BSTScatterTableBase_Rehash_2(RehashTable* table)
{
    unsigned uiSize = table->uiSize;
    RehashEntry* pTable = table->pTable;
    unsigned newSize = uiSize ? 2 * uiSize : 8;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

    RehashEntry* newTable = (RehashEntry*)MemoryManager_Allocate(DAT_1438cc980, (size_t)newSize * 24, 0, false);
    table->uiSize = newSize;
    table->uiFree = newSize;
    table->pTable = newTable;
    table->uiLastFree = newSize;

    if (newTable != nullptr && newSize != 0)
    {
        RehashEntry** pNext = &newTable->pNext;
        do
        {
            *pNext = nullptr;
            pNext += 3;
            --newSize;
        } while (newSize != 0);
    }

    if (pTable != nullptr)
    {
        for (RehashEntry* entry = pTable; uiSize != 0; ++entry)
        {
            --uiSize;
            if (entry->pNext != nullptr)
            {
                unsigned crc;
                BSCRC32_GenerateCRC(&crc, entry->Key, 0);
                BSTScatterTableKernel_SetAt_6(table, table->pTable, crc, entry);
            }
        }

        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, pTable, false);
    }
}
}   // namespace f4m_14087a570

// @f4 0x14087a670
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,IBSTCreator<CombatObjectBase> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsigne   bstscattertable.h:916
namespace f4m_14087a680 {
struct TableEntry
{
    uint32_t key;
    uint64_t value;
    TableEntry* next;
};

struct InlineTable
{
    uint32_t allocatorState;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    TableEntry* sentinel;
    TableEntry inlineEntries[512];
    TableEntry* entries;

    void BSTScatterTableBase_Rehash_3();
};

uint32_t* BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
void BSTScatterTableKernel_SetAt_7(InlineTable* table, TableEntry* entries, uint32_t hash, const TableEntry* source);

void InlineTable::BSTScatterTableBase_Rehash_3()
{
    uint32_t oldCount = capacity;
    TableEntry* oldEntry = entries;
    uint32_t newCapacity = oldCount ? oldCount * 2 : 512;
    TableEntry* newEntries = reinterpret_cast<TableEntry*>(reinterpret_cast<uintptr_t>(this) + offsetof(InlineTable, inlineEntries));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    freeIndex = newCapacity;
    if (newEntries)
    {
        for (uint32_t remaining = newCapacity; remaining; --remaining, ++newEntries)
            newEntries->next = 0;
    }

    if (oldEntry && oldCount)
    {
        do
        {
            --oldCount;
            if (oldEntry->next)
            {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, oldEntry->key, 0);
                BSTScatterTableKernel_SetAt_7(this, entries, hash, oldEntry);
            }
            ++oldEntry;
        } while (oldCount);
    }
}
}   // namespace f4m_14087a680

// @f4 0x14087aa10
// BSTArray<CombatDelegateBase,BSTSmallArrayHeapAllocator<48> >::Remove   bstarray.inl:1040
namespace f4m_14087aa20 {
// 0x18-byte array element.
struct Item
{
    uint8_t bytes[0x18];
};

// Small-buffer allocator: two items inline, heap block once grown (top bit of the capacity word marks inline).
struct SmallArrayAllocator
{
    uint32_t capacity;
    uint32_t pad04;
    union
    {
        void* heap;
        uint8_t local[2 * sizeof(Item)];
    };  // 0x08

    void* GetData() { return (capacity & 0x80000000) ? local : heap; }
};

// BSTSmallArray of 0x18-byte items.
struct SmallItemArray : SmallArrayAllocator
{
    BSTArrayBase base;  // 0x38

    void BSTArray_Remove(uint32_t index, uint32_t count);
};

// Removes count items starting at index, shifting the rest down.
void SmallItemArray::BSTArray_Remove(uint32_t index, uint32_t count)
{
    if (count == base.size)
    {
        if (GetData())
            base.size = 0;
    }
    else
    {
        uint32_t tailCount = base.size - index - count;
        base.MoveItems(GetData(), index, index + count, tailCount, sizeof(Item));
        base.size -= count;
    }
}
}   // namespace f4m_14087aa20

// @f4 0x14087aaf0
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BSTSmallArray<CombatDelegateBase,2> *,BSTDefaultScatterTable<unsigned int,BSTSmallArray<CombatDelegateBase,2> *> > >::Remove   bsthashmap.h:238
namespace f4m_14087ab00 {
struct UnkMap_14087ab00
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_14087ab00
{
    uint64_t unk00;
    UnkMap_14087ab00 map;  // 08
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt(UnkMap_14087ab00* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove(UnkOwner_14087ab00* a_this, const uint32_t* a_key)
{
    UnkMap_14087ab00* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *a_key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_14087ab00

// @f4 0x14087ab40
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmallArray<CombatDelegateBase,2> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocat   bstscattertable.h:691
namespace f4m_14087ab50 {
// Removes a key from the chain of its bucket in a scatter table, for callers that do not want the removed key and
// value back; returns whether the key was there.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

// A BSTScatterTable keyed by 32-bit values; a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Pair
    {
        uint32_t key;
        uint64_t value;
    };

    struct Entry
    {
        Pair pair;
        Entry* next;
    };

    // The last argument receives the removed key and value (this callee does not fill it).
    bool BSTScatterTableKernel_ConditionalRemoveAt(Entry* table, uint32_t hash, const uint32_t& key, Pair& removed);
    bool BSTScatterTableKernel_Remove(Entry* table, uint32_t hash, const uint32_t& key);
};

bool ScatterTable::BSTScatterTableKernel_Remove(Entry* table, uint32_t hash, const uint32_t& key)
{
    Pair removed;
    return BSTScatterTableKernel_ConditionalRemoveAt(table, hash, key, removed);
}
}   // namespace f4m_14087ab50

// @f4 0x14087ab60
// BSTArray<CombatDelegateBase,BSTSmallArrayHeapAllocator<48> >::RemoveAt   bstarray.inl:1076
namespace f4m_14087ab70 {
// An element of the array; its fields are not identified yet.  src: PC_PDB_2019 (class name)
class CombatDelegateBase
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

// The block of a BSTArray that keeps up to N bytes of elements inside the object.  src: RTTI (class key)
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetData() { return local ? static_cast<void*>(localData) : heapData; }

    uint32_t capacity : 31;
    uint32_t local : 1;
    union {
        void* heapData;
        char localData[N];
    };
};

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019
    void Remove(uint32_t index, uint32_t count);

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->GetData())); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x14087ab70
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> it)
{
    uint32_t index = IndexOf(it);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->GetData()) + index);
}

template BSTArrayIterator<CombatDelegateBase> BSTArray<CombatDelegateBase, BSTSmallArrayHeapAllocator<48 > >::RemoveAt(BSTArrayIterator<CombatDelegateBase>);
}   // namespace f4m_14087ab70

// @f4 0x14087ad90
// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::RemoveFirst   bstarray.h:588
namespace f4m_14087ada0 {
// Removes the first element of an array of 32-bit values (clearing it when that was the only one).

struct UInt32Array
{
	void BSTArray_RemoveFirst();

	BSTArrayHeapAllocator allocator;  // 00
	BSTArrayBase base;                // 10
};

void UInt32Array::BSTArray_RemoveFirst()
{
	if (base.size == 1) {
		if (allocator.data)
			base.size = 0;
	} else {
		base.MoveItems(allocator.data, 0, 1, base.size - 1, sizeof(uint32_t));
		--base.size;
	}
}
}   // namespace f4m_14087ada0

// @f4 0x14087ae60
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmallArray<CombatDelegateBase,2> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator   bstscattertable.h:1159
namespace f4m_14087ae70 {
struct UnkMap_14087ae70
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt(UnkMap_14087ae70* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl(UnkMap_14087ae70* map, const uint32_t* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt(map, map->entries, hash, key, &found);
}
}   // namespace f4m_14087ae70

// @f4 0x14087b180
// CombatBehaviorDynamicSelector<ConditionalChildSelector>::SaveGame   combatbehaviorflowcontrol.inl:299
namespace f4m_14087b190 {
struct ByteBuffer {
    uint64_t unk00;
    uint8_t* data;
    uint32_t capacity;
    uint32_t position;
};

struct SubRecord {
    uint64_t unk00;
};

struct Record {
    uint64_t unk00;
    void* link;
    uint32_t id;
    float value;
    SubRecord sub;

    void CombatBehaviorDynamicSelector_SaveGame(ByteBuffer* buffer);
};

void BGSSaveGameBuffer_ExpandBuffer(ByteBuffer* buffer, uint32_t size);
void AITimer_SaveGame(SubRecord* sub, ByteBuffer* buffer);
void CombatBehaviorThread_Save(ByteBuffer* buffer, void* link);

static inline void WriteDword(ByteBuffer* b, uint32_t v)
{
    uint32_t end = b->position + 4;
    if (end > b->capacity)
        BGSSaveGameBuffer_ExpandBuffer(b, end);
    *(uint32_t*)(b->data + b->position) = v;
    b->position = end;
}

static inline void WriteFloat(ByteBuffer* b, float v)
{
    uint32_t end = b->position + 4;
    if (end > b->capacity)
        BGSSaveGameBuffer_ExpandBuffer(b, end);
    *(float*)(b->data + b->position) = v;
    b->position = end;
}

void Record::CombatBehaviorDynamicSelector_SaveGame(ByteBuffer* buffer)
{
    WriteDword(buffer, id);
    WriteFloat(buffer, value);
    AITimer_SaveGame(&sub, buffer);
    CombatBehaviorThread_Save(buffer, link);
}
}   // namespace f4m_14087b190

// @f4 0x14087b220
// CombatBehaviorFallbackSelector<NextChildSelector>::SaveGame   combatbehaviorflowcontrol.inl:113
namespace f4m_14087b230 {
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t newCapacity);

// A growable byte buffer: element size four, capacity and length both in bytes.
// src: reasoned name
struct GrowBuffer {
    void* unknown0;     // +0x00
    uint8_t* data;      // +0x08
    uint32_t capacity;  // +0x10
    uint32_t length;    // +0x14
};

// Appends the four-byte value stored after the source's first field.
// src: reasoned name
void AppendValue(uint32_t* source, GrowBuffer* buffer)
{
    uint32_t value = source[1];
    uint32_t newLength = buffer->length + 4;
    if (newLength > buffer->capacity)
        BGSSaveGameBuffer_ExpandBuffer(buffer, newLength);
    *reinterpret_cast<uint32_t*>(buffer->data + buffer->length) = value;
    buffer->length = newLength;
}
}   // namespace f4m_14087b230

// @f4 0x14087b290
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<RandomChanceChildSelector> >::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_14087b2a0 {
// src: reasoned name. A byte stack of fixed-size entries: the block, the byte offset past the top entry, and the
// offset of a marked entry.
struct EntryByteStack {
    char* data;           // 000
    uint32_t unk08;       // 008
    uint32_t top;         // 00C  byte offset past the top entry
    char pad010[0x110];   // 010
    uint32_t markOffset;  // 120  byte offset of the marked entry
};

void RandomChanceChildSelector_SaveGame(void* entry, void* argument);  // works on the entry with the argument

// src: reasoned name (one instance of a template; the first parameter is the unused owner). Passes the 4 bytes
// after the marked entry's start and the argument to 0x1410c3af0.
void CombatBehaviorTreeNodeObjectBase_SaveGame(void* owner, EntryByteStack* stack, void* argument)
{
    RandomChanceChildSelector_SaveGame(stack->data + (static_cast<uint64_t>(stack->markOffset) + 4), argument);
}
}   // namespace f4m_14087b2a0

// @f4 0x14087b2b0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorDynamicSelector<ConditionalChildSelector> >::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_14087b2c0 {
void CombatBehaviorDynamicSelector_SaveGame(uint64_t address, void* context);

struct Data
{
    uint64_t base;
    uint8_t unknown008[0x118];
    uint32_t offset;
};

void CombatBehaviorTreeNodeObjectBase_SaveGame_2(void* object, Data* data, void* context)
{
    CombatBehaviorDynamicSelector_SaveGame(data->offset + data->base, context);
}
}   // namespace f4m_14087b2c0

// @f4 0x14087b2d0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<NextChildSelector> >::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_14087b2e0 {
struct RecordInput
{
    const uint8_t* bytes;
    uint8_t readerState[0x118];
    uint32_t offset;
};

struct RecordOutput
{
    void* allocator;
    uint8_t* bytes;
    uint32_t capacity;
    uint32_t size;
};

void BGSSaveGameBuffer_ExpandBuffer(RecordOutput* output, uint32_t capacity);

struct RecordCopier
{
    void CombatBehaviorTreeNodeObjectBase_SaveGame_3(const RecordInput& input, RecordOutput& output);
};

void RecordCopier::CombatBehaviorTreeNodeObjectBase_SaveGame_3(const RecordInput& input, RecordOutput& output)
{
    const uint32_t newSize = output.size + sizeof(uint32_t);
    uint32_t value;
    memcpy(&value, input.bytes + input.offset + 4, sizeof(value));
    if (newSize > output.capacity)
    {
        BGSSaveGameBuffer_ExpandBuffer(&output, newSize);
    }
    memcpy(output.bytes + output.size, &value, sizeof(value));
    output.size = newSize;
}
}   // namespace f4m_14087b2e0

// @f4 0x14087b460
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorForceFail>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_14087b470 {
// Does nothing (an empty override or callback).
void CombatBehaviorTreeNodeObjectBase_SaveGame_11()
{
}
}   // namespace f4m_14087b470

// @f4 0x14087b470
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorIdle>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_14087b480 {
void CombatBehaviorIdle_SaveGame(void* apA, void* apB);

void CombatBehaviorTreeNodeObjectBase_SaveGame_12(void* apUnused, char* apThis, void* apArg)
{
	CombatBehaviorIdle_SaveGame(*reinterpret_cast<char**>(apThis) + *reinterpret_cast<unsigned int*>(apThis + 0x120), apArg);
}
}   // namespace f4m_14087b480

// @f4 0x14087b490
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorRepeat>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_14087b4a0 {
void CombatBehaviorRepeat_SaveGame(void* apA, void* apB);

void CombatBehaviorTreeNodeObjectBase_SaveGame_13(void* apUnused, char* apThis, void* apArg)
{
	CombatBehaviorRepeat_SaveGame(*reinterpret_cast<char**>(apThis) + *reinterpret_cast<unsigned int*>(apThis + 0x120), apArg);
}
}   // namespace f4m_14087b4a0

// @f4 0x14087b4d0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorSequence>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_14087b4e0 {
struct Ptr {
    unsigned __int64 m_base;
    char m_pad_0x8[0x118];
    unsigned m_off;
};

extern "C" void CombatBehaviorSequence_SaveGame(unsigned __int64, void*);
void CombatBehaviorTreeNodeObjectBase_SaveGame_15(int, Ptr* p, void* v) { CombatBehaviorSequence_SaveGame(p->m_off + p->m_base, v); }
}   // namespace f4m_14087b4e0

// @f4 0x14087d200
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmallArray<CombatDelegateBase,2> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocat   bstscattertable.h:370
namespace f4m_14087d210 {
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

bool BSTScatterTableKernel_SetAt_6(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_14087d210

// @f4 0x14087d350
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IBSTCreator<CombatObjectBase> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsig   bstscattertable.h:370
namespace f4m_14087d360 {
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

extern HashEntry* BSTScatterTableKernel_GetNewEntry_2(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_7(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_2(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_14087d360

// @f4 0x14087d4a0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTTuple<unsigned char,bool>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:370
namespace f4m_14087d4b0 {
struct SetEntry
{
    uint32_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_8(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace f4m_14087d4b0

// @f4 0x14087d770
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmallArray<CombatDelegateBase,2> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator   bstscattertable.h:1077
namespace f4m_14087d780 {
// A hash map whose entry table sits at +0x20.
struct HashMap_14087d780
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_2(HashMap_14087d780* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_2(HashMap_14087d780* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_6(HashMap_14087d780* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_2(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_2(map);
    }
}
}   // namespace f4m_14087d780

// @f4 0x14087d800
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,IBSTCreator<CombatObjectBase> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsigne   bstscattertable.h:1077
namespace f4m_14087d810 {
struct Cache;
struct Engine;

void BSCRC32_GenerateCRC(uint32_t* out, uint32_t value, uint32_t flags);
bool BSTScatterTableKernel_SetAt_3(Engine* self, Cache* cache, uint32_t key, const uint32_t* id, void* extra, void* result);
void BSTScatterTableBase_Rehash_3(Engine* self);

static inline Cache* CacheOf(Engine* self)
{
    return *(Cache**)((uint8_t*)self + 0x3018);
}

void BSTScatterTableBase_SetAtImpl_3(Engine* self, const uint32_t* id, void* extra)
{
    uint8_t result;
    uint32_t scratch;
    BSCRC32_GenerateCRC(&scratch, *id, 0);
    uint32_t key = scratch;
    if (!BSTScatterTableKernel_SetAt_3(self, CacheOf(self), key, id, extra, &result)) {
        do {
            BSTScatterTableBase_Rehash_3(self);
        } while (!BSTScatterTableKernel_SetAt_3(self, CacheOf(self), key, id, extra, &result));
    }
}
}   // namespace f4m_14087d810

// @f4 0x14087d890
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTTuple<unsigned char,bool>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:1077
namespace f4m_14087d8a0 {
// A hash map whose entry table sits at +0x20.
struct HashMap_14087d8a0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_14087d8a0* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash(HashMap_14087d8a0* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_5(HashMap_14087d8a0* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash(map);
    }
}
}   // namespace f4m_14087d8a0

// @f4 0x14087dab0
// CombatBehaviorTreeNode::SetName   combatbehaviortreenode.h:33
namespace f4m_14087dac0 {
// src: modding community (BSFixedString: one pooled string handle).
struct PooledStringHandle {
    void* handle;  // 00
};

PooledStringHandle* BSFixedString_ctor(PooledStringHandle* string, const char* text);  // BSFixedString's constructor from text
void BSFixedString_op_assign(PooledStringHandle* string, const PooledStringHandle* other);  // sets the string from another
void BSFixedString_dtor(PooledStringHandle* string);                                  // BSFixedString's destructor

// src: reasoned name. An object with a name at +8.
struct NamedAt8 {
    void* unk00;               // 00
    PooledStringHandle name;   // 08
};

// src: reasoned name. Sets the name from text, through a temporary BSFixedString.
void CombatBehaviorTreeNode_SetName(NamedAt8* object, const char* text)
{
    PooledStringHandle temporary;
    BSFixedString_op_assign(&object->name, BSFixedString_ctor(&temporary, text));
    BSFixedString_dtor(&temporary);
}
}   // namespace f4m_14087dac0

// @f4 0x14087ec60
// CombatAutoSwapSpinlocks::Unlock   combatevent.h:118
namespace f4m_14087ec70 {
// A pair of spin locks to swap.  src: PC_PDB_2019
class CombatAutoSwapSpinlocks
{
public:
    BSSpinLock* pSpinLock1;   // 0x00
    BSSpinLock* pSpinLock2;   // 0x08

    void Unlock();
};

// src: PC_PDB_2019 0x14087ec70
void CombatAutoSwapSpinlocks::Unlock()
{
    if (pSpinLock1 != NULL && pSpinLock2 != NULL)
    {
        pSpinLock2->Unlock();
        pSpinLock1->Lock();
        pSpinLock1 = NULL;
        pSpinLock2 = NULL;
    }
}
}   // namespace f4m_14087ec70

// @f4 0x14087f000
// CombatBehaviorFallbackSelector<NextChildSelector>::Update   combatbehaviorflowcontrol.inl:97
namespace f4m_14087f010 {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* CombatBehaviorController_pCurrentThread;  // this thread's current state object

// src: reasoned name. The part of the state object this test reads (+0x148).
struct ThreadStateMode {
    char unk000[0x148];
    uint32_t mode;  // 148
};

void CombatBehaviorThread_SetFailed(ThreadState* state, bool flag);  // the first step
void CombatBehaviorThread_Ascend(ThreadState* state);  // the second step
void CombatBehaviorFallbackSelector_Enter(void* object);  // the follow-up in mode 1

// src: reasoned name (one instance of a template). In mode 1 runs the first step (false) and hands the object to
// 0x14086ed10; otherwise runs the second step on the state.
void CombatBehaviorFallbackSelector_Update(void* object)
{
    ThreadState* state = CombatBehaviorController_pCurrentThread;
    if (reinterpret_cast<ThreadStateMode*>(state)->mode != 1) {
        CombatBehaviorThread_Ascend(state);
    } else {
        CombatBehaviorThread_SetFailed(state, false);
        CombatBehaviorFallbackSelector_Enter(object);
    }
}
}   // namespace f4m_14087f010

// @f4 0x14087f170
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<RandomChanceChildSelector> >::Update   combatbehaviortreenode.inl:38
namespace f4m_14087f180 {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void CombatBehaviorTreeNodeObjectBase_Update()
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_14087f180

// @f4 0x14087f1a0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorDynamicSelector<ConditionalChildSelector> >::Update   combatbehaviortreenode.inl:38
namespace f4m_14087f1b0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread14087f1b0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorDynamicSelector_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode14087f1b0 {
    void CombatBehaviorTreeNodeObjectBase_Update_2(BehaviorThread14087f1b0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode14087f1b0::CombatBehaviorTreeNodeObjectBase_Update_2(BehaviorThread14087f1b0* thread)
{
    CombatBehaviorDynamicSelector_Update(thread->stack + thread->frameOffset);
}
}   // namespace f4m_14087f1b0

// @f4 0x14087f1b0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<NextChildSelector> >::Update   combatbehaviortreenode.inl:38
namespace f4m_14087f1c0 {
struct SelectorRecord
{
    uint32_t state;
    int32_t childIndex;
};

struct SelectorSaveBuffer
{
    unsigned char* records;
    uint32_t capacity;
    uint32_t usedBytes;
    unsigned char recordState[0x110];
    uint32_t selectorOffset;
};

struct BehaviorChildArray;

struct BehaviorSaveRegistry
{
    unsigned char registryState[0x138];
    BehaviorChildArray* children;
    void* activeChild;
    uint32_t mode;
};

extern __declspec(thread) BehaviorSaveRegistry* CombatBehaviorController_pCurrentThread;
void CombatBehaviorThread_Ascend(BehaviorSaveRegistry* registry);
void CombatBehaviorThread_SetFailed(BehaviorSaveRegistry* registry, bool release);
void CombatBehaviorFallbackSelector_Enter(SelectorRecord* record);

struct FallbackSelector
{
    void CombatBehaviorTreeNodeObjectBase_Update_3(SelectorSaveBuffer& buffer);
};

void FallbackSelector::CombatBehaviorTreeNodeObjectBase_Update_3(SelectorSaveBuffer& buffer)
{
    SelectorRecord* record = reinterpret_cast<SelectorRecord*>(buffer.records + buffer.selectorOffset);
    BehaviorSaveRegistry* registry = CombatBehaviorController_pCurrentThread;
    if (registry->mode != 1)
        return CombatBehaviorThread_Ascend(registry);

    CombatBehaviorThread_SetFailed(registry, false);
    return CombatBehaviorFallbackSelector_Enter(record);
}
}   // namespace f4m_14087f1c0

// @f4 0x14087f290
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorForceFail>::Update   combatbehaviortreenode.inl:38
namespace f4m_14087f2a0 {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void CombatBehaviorTreeNodeObjectBase_Update_12()
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_14087f2a0

// @f4 0x14087f2c0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorIdle>::Update   combatbehaviortreenode.inl:38
namespace f4m_14087f2d0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread14087f2d0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorIdle_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode14087f2d0 {
    void CombatBehaviorTreeNodeObjectBase_Update_13(BehaviorThread14087f2d0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode14087f2d0::CombatBehaviorTreeNodeObjectBase_Update_13(BehaviorThread14087f2d0* thread)
{
    CombatBehaviorIdle_Update(thread->stack + thread->frameOffset);
}
}   // namespace f4m_14087f2d0

// @f4 0x14087f2d0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorRepeat>::Update   combatbehaviortreenode.inl:38
namespace f4m_14087f2e0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread14087f2e0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorRepeat_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode14087f2e0 {
    void CombatBehaviorTreeNodeObjectBase_Update_14(BehaviorThread14087f2e0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode14087f2e0::CombatBehaviorTreeNodeObjectBase_Update_14(BehaviorThread14087f2e0* thread)
{
    CombatBehaviorRepeat_Update(thread->stack + thread->frameOffset);
}
}   // namespace f4m_14087f2e0

// @f4 0x14087f2f0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorSequence>::Update   combatbehaviortreenode.inl:38
namespace f4m_14087f300 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread14087f300 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorSequence_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode14087f300 {
    void CombatBehaviorTreeNodeObjectBase_Update_16(BehaviorThread14087f300* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode14087f300::CombatBehaviorTreeNodeObjectBase_Update_16(BehaviorThread14087f300* thread)
{
    CombatBehaviorSequence_Update(thread->stack + thread->frameOffset);
}
}   // namespace f4m_14087f300

// @f4 0x140881f50
// CombatBehaviorChildSelector<RandomChanceChildSelector>::Validate   combatbehaviorflowcontrol.inl:65
namespace f4m_140881f60 {
bool CombatBehaviorNode_Validate(void* apThis);
bool RandomChanceChildSelector_Validate(void* apThis);

bool CombatBehaviorChildSelector_Validate_2(void* apThis)
{
	bool bA = CombatBehaviorNode_Validate(apThis);
	if (!RandomChanceChildSelector_Validate(apThis))
		bA = false;
	return bA;
}
}   // namespace f4m_140881f60

// @f4 0x140881f90
// CombatBehaviorDynamicSelector<ConditionalChildSelector>::Validate   combatbehaviorflowcontrol.h:122
namespace f4m_140881fa0 {
bool CombatBehaviorNode_Validate(void* apThis);
bool ConditionalChildSelector_Validate(void* apThis);

bool CombatBehaviorDynamicSelector_Validate(void* apThis)
{
	bool bA = CombatBehaviorNode_Validate(apThis);
	if (!ConditionalChildSelector_Validate(apThis))
		bA = false;
	return bA;
}
}   // namespace f4m_140881fa0

// @f4 0x140881fe0
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (__cdecl*)(float),CombatBehaviorExpression<CombatBehaviorFunc<float (__cdecl*)(void)> > > > >::Validate   combatbehaviortreenode.inl:231
namespace f4m_140881ff0 {
// src: reasoned name. A record whose 32-bit field at +0x20 holds its state.
struct StateRecord {
    char unk00[0x20];
    uint32_t state;  // 20
};

// src: reasoned name (one instance of a filter functor template). Whether the record's state is 1; the functor
// itself is unused.
struct StateIsOneFilter {
    bool CombatBehaviorTreeConditionalNode_Validate(const StateRecord* record) const;
};

bool StateIsOneFilter::CombatBehaviorTreeConditionalNode_Validate(const StateRecord* record) const
{
    return record->state == 1;
}
}   // namespace f4m_140881ff0

// @f4 0x140882030
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<RandomChanceChildSelector> >::Validate   combatbehaviortreenode.h:89
namespace f4m_140882040 {
// CombatBehaviorTreeNodeObjectBase_Validate: a filter's test of an object: true when both CombatBehaviorNode_Validate and RandomChanceChildSelector_Validate accept it (both are
// always asked). The filter's own fields are not used. The filter and the object are private stand-ins in own words.

struct TestedObject;

bool CombatBehaviorNode_Validate(TestedObject* object);
bool RandomChanceChildSelector_Validate(TestedObject* object);

struct ObjectFilter
{
    bool CombatBehaviorTreeNodeObjectBase_Validate(TestedObject* object);
};

bool ObjectFilter::CombatBehaviorTreeNodeObjectBase_Validate(TestedObject* object)
{
    bool accepted = CombatBehaviorNode_Validate(object);
    if (!RandomChanceChildSelector_Validate(object))
        accepted = false;
    return accepted;
}
}   // namespace f4m_140882040

// @f4 0x140882070
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorDynamicSelector<ConditionalChildSelector> >::Validate   combatbehaviortreenode.h:89
namespace f4m_140882080 {
// CombatBehaviorTreeNodeObjectBase_Validate_2: a filter's test of an object: true when both CombatBehaviorNode_Validate and ConditionalChildSelector_Validate accept it (both are
// always asked). The filter's own fields are not used. The filter and the object are private stand-ins in own words.

struct TestedObject;

bool CombatBehaviorNode_Validate(TestedObject* object);
bool ConditionalChildSelector_Validate(TestedObject* object);

struct ObjectFilter
{
    bool CombatBehaviorTreeNodeObjectBase_Validate_2(TestedObject* object);
};

bool ObjectFilter::CombatBehaviorTreeNodeObjectBase_Validate_2(TestedObject* object)
{
    bool accepted = CombatBehaviorNode_Validate(object);
    if (!ConditionalChildSelector_Validate(object))
        accepted = false;
    return accepted;
}
}   // namespace f4m_140882080

// @f4 0x140882140
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorForceFail>::Validate   combatbehaviortreenode.h:89
namespace f4m_140882150 {
extern void CombatBehaviorAction_Validate(void* value);

void CombatBehaviorTreeNodeObjectBase_Validate_12(void*, void* value)
{
    CombatBehaviorAction_Validate(value);
}
}   // namespace f4m_140882150

// @f4 0x140882150
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorIdle>::Validate   combatbehaviortreenode.h:89
namespace f4m_140882160 {
extern void CombatBehaviorAction_Validate(void* value);

void CombatBehaviorTreeNodeObjectBase_Validate_13(void*, void* value)
{
    CombatBehaviorAction_Validate(value);
}
}   // namespace f4m_140882160

// @f4 0x140882160
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorRepeat>::Validate   combatbehaviortreenode.h:89
namespace f4m_140882170 {
extern void CombatBehaviorBranch_Validate(void* value);

void CombatBehaviorTreeNodeObjectBase_Validate_14(void*, void* value)
{
    CombatBehaviorBranch_Validate(value);
}
}   // namespace f4m_140882170

// @f4 0x140882180
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorSequence>::Validate   combatbehaviortreenode.h:89
namespace f4m_140882190 {
extern void CombatBehaviorNode_Validate(void* value);

void CombatBehaviorTreeNodeObjectBase_Validate_16(void*, void* value)
{
    CombatBehaviorNode_Validate(value);
}
}   // namespace f4m_140882190

// @f4 0x1408821f0
// BSTArray<BSFastNavmeshTriLocation,BSScrapArrayAllocator>::begin   bstarray.inl:276
namespace f4m_140882200 {
struct SourceStruct
{
    uint8_t unk00[24];
};

extern "C" uint64_t* BSTArray_begin(SourceStruct* self, uint64_t* dest)
{
    SourceStruct* pSelf = self;
    uint32_t* pUnk18 = (uint32_t*)((uint8_t*)pSelf + 0x18);

    if (*pUnk18 == 0)
    {
        *dest = 0;
    }
    else
    {
        uint64_t* pUnk08 = (uint64_t*)((uint8_t*)pSelf + 0x8);
        uint64_t val = *pUnk08;
        *dest = val;
    }
    return dest;
}
}   // namespace f4m_140882200

// @f4 0x140882210
// BSTArray<CombatDelegateBase,BSTSmallArrayHeapAllocator<48> >::begin   bstarray.inl:286
namespace f4m_140882220 {
// src: reasoned name (a small string container: the high flag bit selects the inline buffer)

// A string body that keeps short contents inside the object and long ones on the heap.
struct BSSmallString {
    unsigned int flags;
    unsigned int unk04;
    union {
        const char* heapData;
        char inlineData[0x30];
    };
    unsigned int length;
};

// Hands out a pointer to the characters, or null when the string is empty.
const char** BSTArray_begin_2(BSSmallString* self, const char** out)
{
    if (self->length == 0) {
        *out = nullptr;
        return out;
    }

    if ((self->flags & 0x80000000u) != 0) {
        *out = self->inlineData;
    } else {
        *out = self->heapData;
    }
    return out;
}
}   // namespace f4m_140882220

// @f4 0x140882240
// BSTArray<CombatMathUtilities::GenericShape,BSTSmallArrayHeapAllocator<320> >::begin   bstarray.inl:276
namespace f4m_140882250 {
struct Object
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* value;
    uint8_t unknown010[0x138];
    uint32_t unknown148;
};

uint64_t* BSTArray_begin_3(Object* object, uint64_t* result)
{
    if (object->unknown148 == 0)
    {
        *result = 0;
        return result;
    }
    if ((object->flags & 0x80000000u) != 0)
        *result = (uint64_t)&object->value;
    else
        *result = (uint64_t)object->value;
    return result;
}
}   // namespace f4m_140882250

// @f4 0x140882290
// BSTArray<BSFastNavmeshTriLocation,BSScrapArrayAllocator>::end   bstarray.inl:297
namespace f4m_1408822a0 {
// src: reasoned name. One 0x20-byte item of the array.
struct ArrayItem20 {
    char unk[0x20];
};

// src: reasoned name. An array of 0x20-byte items: the block at +8, the count at +0x18.
struct ItemArray20 {
    char unk00[8];
    ArrayItem20* items;  // 08
    char unk10[8];
    uint32_t count;      // 18
};

// src: reasoned name. A position in the array.
struct ItemArray20Iterator {
    ArrayItem20* item;  // 00
};

// src: reasoned name (one instance of an end() template). The position past the last item (null when empty).
ItemArray20Iterator* BSTArray_end(ItemArray20* array, ItemArray20Iterator* result)
{
    uint32_t count = array->count;
    if (!count) {
        result->item = 0;
        return result;
    }
    result->item = array->items + count;
    return result;
}
}   // namespace f4m_1408822a0

// @f4 0x1408822c0
// BSTArray<CombatDelegateBase,BSTSmallArrayHeapAllocator<48> >::end   bstarray.inl:308
namespace f4m_1408822d0 {
struct FUN_1403725e0_Array {
    uint32_t flags;
    uint32_t pad04;
    void* data;
    uint32_t pad10;
    uint32_t pad14;
    uint32_t pad18;
    uint32_t pad1c;
    uint32_t pad20;
    uint32_t pad24;
    uint32_t pad28;
    uint32_t pad2c;
    uint32_t pad30;
    uint32_t pad34;
    uint32_t size;
};

extern "C" void** BSTArray_end_2(FUN_1403725e0_Array* self, void** out)
{
    uint32_t size = self->size;
    if (size == 0) {
        *out = nullptr;
        return out;
    }
    uint8_t* base;
    if ((self->flags & 0x80000000U) != 0) {
        base = reinterpret_cast<uint8_t*>(&self->data);
    } else {
        base = reinterpret_cast<uint8_t*>(self->data);
    }
    *out = base + static_cast<uint64_t>(size) * 24;
    return out;
}
}   // namespace f4m_1408822d0

// @f4 0x140882300
// BSTArray<CombatMathUtilities::GenericShape,BSTSmallArrayHeapAllocator<320> >::end   bstarray.inl:297
namespace f4m_140882310 {
extern "C" void* BSTArray_end_3(void* self, void** out)
{
    uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x148);
    if (count == 0) {
        *out = nullptr;
        return out;
    }
    uint8_t* data;
    if ((*reinterpret_cast<uint32_t*>(self) & 0x80000000U) != 0) {
        data = reinterpret_cast<uint8_t*>(self) + 8;
    } else {
        data = *reinterpret_cast<uint8_t**>(reinterpret_cast<uint8_t*>(self) + 8);
    }
    uint64_t offset = static_cast<uint64_t>(count) * 0xA0;
    *out = data + offset;
    return out;
}
}   // namespace f4m_140882310

// @f4 0x142a70f70
// `dynamic initializer for 'CombatEventT<CombatActorHitEvent>::uiEventID''   combatevent.inl:23
namespace f4m_142a70f80 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern int DAT_145a594e0;
extern int CombatEventT_uiEventID_2;

void init_uiEventID()
{
    CombatEventT_uiEventID_2 = DAT_145a594e0++;
}
}   // namespace f4m_142a70f80

// @f4 0x142a70f90
// `dynamic initializer for 'CombatEventT<CombatMeleeAttackEvent>::uiEventID''   combatevent.inl:23
namespace f4m_142a70fa0 {
extern uint32_t DAT_145a594e0;
extern uint32_t CombatEventT_uiEventID_3;

void init_uiEventID_2()
{
    uint32_t value = DAT_145a594e0;
    CombatEventT_uiEventID_3 = value;
    DAT_145a594e0 = value + 1;
}
}   // namespace f4m_142a70fa0

// @f4 0x142bc4e60
// `BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<CombatObjectBase>,512,BSTSingletonImplicit> >::QInstance'::`10'::`dynamic atexit destructor for 'instance''
namespace f4m_142bc4e70 {
// A hash map that keeps its entries in the object itself.
struct StaticHashMap;
void BSTScatterTableBase_dtor_2(StaticHashMap* map);
extern StaticHashMap DAT_145a595d8;

// Exit-time destructor of a global hash map: calls its destructor.
void QInstance_10_destroy_instance()
{
    BSTScatterTableBase_dtor_2(&DAT_145a595d8);
}
}   // namespace f4m_142bc4e70

// @f4 0x142bc4ee0
// `CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (__cdecl*)(float),CombatBehaviorExpression<CombatBehaviorFunc<float (__cdecl*)(void)> > > > >::GetClassType'::`2'::
namespace f4m_142bc4ef0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5c7a8;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type() { BSFixedString_dtor(&DAT_145a5c7a8); }
}   // namespace f4m_142bc4ef0

// @f4 0x142bc4f40
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<RandomChanceChildSelector> >::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bc4f50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5c730;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_7() { BSFixedString_dtor(&DAT_145a5c730); }
}   // namespace f4m_142bc4f50

// @f4 0x142bc4f50
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorDynamicSelector<ConditionalChildSelector> >::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bc4f60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5c6d0;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_8() { BSFixedString_dtor(&DAT_145a5c6d0); }
}   // namespace f4m_142bc4f60

// @f4 0x142bc4f60
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<NextChildSelector> >::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bc4f70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5c610;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_9() { BSFixedString_dtor(&DAT_145a5c610); }
}   // namespace f4m_142bc4f70

// @f4 0x142bc4ff0
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorForceFail>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bc5000 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5c6e0;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_18() { BSFixedString_dtor(&DAT_145a5c6e0); }
}   // namespace f4m_142bc5000

// @f4 0x142bc5000
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorIdle>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bc5010 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5c710;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_32() { BSFixedString_dtor(&DAT_145a5c710); }
}   // namespace f4m_142bc5010

// @f4 0x142bc5010
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorRepeat>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bc5020 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5c600;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_20() { BSFixedString_dtor(&DAT_145a5c600); }
}   // namespace f4m_142bc5020

// @f4 0x142bc5030
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorSequence>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bc5040 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5c620;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_22() { BSFixedString_dtor(&DAT_145a5c620); }
}   // namespace f4m_142bc5040

// @f4 0x142bc5090
// `CombatBehaviorTreeValueNode<unsigned int>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bc50a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5c7b8;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_34() { BSFixedString_dtor(&DAT_145a5c7b8); }
}   // namespace f4m_142bc50a0

// @f4 0x142bc50a0
// `CombatBehaviorTreeValueNode<float>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bc50b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5c7c8;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_35() { BSFixedString_dtor(&DAT_145a5c7c8); }
}   // namespace f4m_142bc50b0

// @f4 0x142bc50b0
// `CombatBehaviorTreeCreateContextNodeBase::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bc50c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a59508;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_28() { BSFixedString_dtor(&DAT_145a59508); }
}   // namespace f4m_142bc50c0
