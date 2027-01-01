#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stddef.h>
#include <intrin.h>
#include <stdint.h>
#include <string.h>
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <windows.h>
#include <emmintrin.h>

// @f4 0x1410d9580
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_1410d9590 {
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
}   // namespace f4m_1410d9590

// @f4 0x1410d95a0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_1410d95b0 {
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
}   // namespace f4m_1410d95b0

// @f4 0x1410d95e0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_1410d95f0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1410d95f0

// @f4 0x1410d95f0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1410d9600 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1410d9600

// @f4 0x1410d9640
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1410d9650 {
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
}   // namespace f4m_1410d9650

// @f4 0x1410d9690
// CombatBehaviorTreeAction::Initialize   combatbehavioractiontree.cpp:31
namespace f4m_1410d96a0 {
struct BehaviorHeap {
  void MemoryManager_UpdateInitState(unsigned *);
  void *MemoryManager_Allocate(size_t, unsigned, bool);
  void *allocate(size_t bytes);
};
extern unsigned DAT_1438cce00;
extern BehaviorHeap DAT_1438cc980;
inline void *BehaviorHeap::allocate(size_t bytes) {
  if (DAT_1438cce00 != 2)
    MemoryManager_UpdateInitState(&DAT_1438cce00);
  return MemoryManager_Allocate(bytes, 0, false);
}
struct BehaviorNodeMethods;
extern BehaviorNodeMethods DAT_142d676e8, DAT_142d67628, DAT_142d0cae8,
    DAT_142d0ac18;
struct BehaviorThread;
struct CombatInventory;
unsigned CombatBehaviorThread_GetChildIndex(const BehaviorThread *);
unsigned CombatInventory_GetEquipSlotCount(const CombatInventory *);
struct ResourceName {
  const char *name;
  void BSFixedString_ctor(const ResourceName *);
};
extern ResourceName CombatActionResource_f;
struct BehaviorNode {
  static void *operator new(size_t n) throw() {
    return DAT_1438cc980.allocate(n);
  }
  BehaviorNodeMethods *methods;
  char nodeState[0x20];
  void CombatBehaviorTreeNode_ctor();
};
struct EquipContextNode : BehaviorNode {
  EquipContextNode() throw();
  unsigned (*slot)(const BehaviorThread *);
};
struct SpawnParallelNode : BehaviorNode {
  SpawnParallelNode() throw();
  unsigned (*equipment)(const CombatInventory *);
  unsigned flags;
};
struct ResourceNode : BehaviorNode {
  ResourceNode() throw();
  ResourceName resource;
  unsigned priority;
};
struct RepeatNode : BehaviorNode {
  RepeatNode() throw();
};
inline EquipContextNode::EquipContextNode() throw() {
  CombatBehaviorTreeNode_ctor();
  methods = &DAT_142d676e8;
  slot = CombatBehaviorThread_GetChildIndex;
}
inline SpawnParallelNode::SpawnParallelNode() throw() {
  CombatBehaviorTreeNode_ctor();
  methods = &DAT_142d67628;
  equipment = CombatInventory_GetEquipSlotCount;
  flags = 1;
}
inline ResourceNode::ResourceNode() throw() {
  CombatBehaviorTreeNode_ctor();
  methods = &DAT_142d0cae8;
  resource.BSFixedString_ctor(&CombatActionResource_f);
  priority = 2;
}
inline RepeatNode::RepeatNode() throw() {
  CombatBehaviorTreeNode_ctor();
  methods = &DAT_142d0ac18;
}
struct NodeBuilder {
  BehaviorNode **children;
  unsigned capacity, allocatorState, count, iteration;
  NodeBuilder *CombatBehaviorTree_AddNode(const char *, BehaviorNode *);
  NodeBuilder *CombatBehaviorTree_TreeBuilder_op_at(NodeBuilder *);
  BehaviorNode *CombatBehaviorTree_TreeBuilder_GetNode();
  void BSTArrayHeapAllocator_Deallocate();
  void BSTArrayHeapAllocator_dtor();
  void clear();
};
void BSTArrayBase_dtor(unsigned *);
inline void NodeBuilder::clear() {
  if (children) {
    BSTArrayHeapAllocator_Deallocate();
    count = 0;
  }
  BSTArrayBase_dtor(&count);
  BSTArrayHeapAllocator_dtor();
}
BehaviorNode *CombatBehaviorTree_CreateLink(const char *);
struct CombatBehaviorTreeAction {
  void CombatBehaviorTree_CreateTree(BehaviorNode *);
};
void CombatBehaviorTreeAction_Initialize(CombatBehaviorTreeAction *tree) {
  EquipContextNode *context = new EquipContextNode;
  SpawnParallelNode *parallel = new SpawnParallelNode;
  ResourceNode *resource = new ResourceNode;
  RepeatNode *repeat = new RepeatNode;
  NodeBuilder linkBuilder, contextBuilder, parallelBuilder, resourceBuilder,
      repeatBuilder;
  NodeBuilder *link = linkBuilder.CombatBehaviorTree_AddNode(
      "Equipment Slot Action Link", CombatBehaviorTree_CreateLink("ActionEquipmentSelector"));
  NodeBuilder *slot =
      contextBuilder.CombatBehaviorTree_AddNode("Equipment Slot Context", context)
          ->CombatBehaviorTree_TreeBuilder_op_at(link);
  NodeBuilder *spawn =
      parallelBuilder.CombatBehaviorTree_AddNode("Use Equipment Parallel", parallel)
          ->CombatBehaviorTree_TreeBuilder_op_at(slot);
  NodeBuilder *acquire =
      resourceBuilder.CombatBehaviorTree_AddNode("Acquire Action Resource", resource)
          ->CombatBehaviorTree_TreeBuilder_op_at(spawn);
  tree->CombatBehaviorTree_CreateTree(repeatBuilder.CombatBehaviorTree_AddNode("Action Repeat", repeat)
                          ->CombatBehaviorTree_TreeBuilder_op_at(acquire)
                          ->CombatBehaviorTree_TreeBuilder_GetNode());
  repeatBuilder.clear();
  resourceBuilder.clear();
  parallelBuilder.clear();
  contextBuilder.clear();
  linkBuilder.clear();
}
}   // namespace f4m_1410d96a0

// @f4 0x1410d99d0
// GetWeaponType   combatbehavioractiontree.cpp:53
namespace f4m_1410d99e0 {
struct RefObject {
    virtual void Destroy(int flags);
    volatile long refCount;
};

struct Node {
    char pad[0x1a];
    unsigned char kind;
};

struct Handle {
    Node* node;
    RefObject* ref;
};

struct CleanupFlags {
    volatile int value;
};

void BGSObjectInstance_ctor(Handle* out, int node, int ref);
void BGSObjectInstance_ctor_2(Handle* out, const Handle* source);
int TESObjectWEAP_GetCombatWeaponType(Node* node, RefObject* ref);

static inline void Release(RefObject* ref)
{
    if (ref && _InterlockedDecrement(&ref->refCount) == 0)
        ref->Destroy(1);
}

int GetWeaponType_f(char* owner)
{
    Handle result;
    Handle empty;
    Handle copy;
    Handle found;
    Handle current;
    CleanupFlags cleanup;
    const Handle* source = (const Handle*)(owner + 0x10);
    cleanup.value = 0;
    BGSObjectInstance_ctor_2(&current, source);
    const Handle* chosen;
    unsigned int live;
    if (current.node->kind == 43) {
        live = 3;
        BGSObjectInstance_ctor_2(&found, source);
        BGSObjectInstance_ctor_2(&copy, &found);
        chosen = &copy;
    } else {
        live = 4;
        BGSObjectInstance_ctor(&empty, 0, 0);
        chosen = &empty;
    }
    BGSObjectInstance_ctor_2(&result, chosen);
    if (live & 4) {
        live &= ~4u;
        Release(empty.ref);
    }
    if (live & 2) {
        live &= ~2u;
        Release(copy.ref);
    }
    if (live & 1)
        Release(found.ref);
    Release(current.ref);
    int status = result.node ? TESObjectWEAP_GetCombatWeaponType(result.node, result.ref) : 7;
    Release(result.ref);
    return status;
}
}   // namespace f4m_1410d99e0

// @f4 0x1410db890
// <lambda_cec7658aaf44038c9237d10379e6e45c>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1410db8a0 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_cec7658a_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1410db8a0

// @f4 0x1410db910
// <lambda_1437afe82a8d60baee258f368597de5c>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1410db920 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_1437afe8_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1410db920

// @f4 0x1410db9a0
// <lambda_135419269ffca3c1e9e5d0de22e343b6>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1410db9b0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_13541926_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1410db9b0

// @f4 0x1410db9c0
// <lambda_135419269ffca3c1e9e5d0de22e343b6>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1410db9d0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_13541926(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1410db9d0

// @f4 0x1410dba10
// <lambda_4f53957906b786440847b97a9d3fe1d6>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1410dba20 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4f539579_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1410dba20

// @f4 0x1410dba60
// <lambda_4f53957906b786440847b97a9d3fe1d6>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1410dba70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4f539579(ManagedObject* const& object)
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
}   // namespace f4m_1410dba70

// @f4 0x1410dbac0
// CombatBehaviorExpression<CombatBehaviorFunc1<enum COMBAT_WEAPON_TYPE (__cdecl*)(CombatInventoryItem const *),CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext,NiPointer<Comb   combatbehaviorexpression.h:63
namespace f4m_1410dbad0 {
struct CombatBehaviorTreeNode;
struct CombatBehaviorStack {
    unsigned char* pBuffer;
    unsigned int uiBufferSize, uiSize;
};
struct BehaviorFrame {
    const CombatBehaviorTreeNode* node;
    unsigned int offset;
};
struct BehaviorFrames {
    unsigned int capacity;
    union { BehaviorFrame* heap; BehaviorFrame local[16]; } storage;
    unsigned int size;
    const BehaviorFrame* data() const {
        return (capacity & 0x80000000) ? storage.local : storage.heap;
    }
};
class CombatBehaviorThread {
public:
    struct ObjectPtr {
        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };
    static CombatBehaviorThread* Current();
    CombatBehaviorStack Stack;
    BehaviorFrames StackFrameArray;
    unsigned int uiStackPosition;
    ObjectPtr ContextPtr;
};
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
inline CombatBehaviorThread* CombatBehaviorThread::Current(){return CombatBehaviorController_pCurrentThread;}
enum COMBAT_WEAPON_TYPE { kCOMBAT_WEAPON_TYPE };
class CombatInventoryItem;
template<class T> class NiPointer {
public:
    T* pObject;
    operator T*() const { return pObject; }
};
class CombatBehaviorEquipContext {};
template<class Context, class FunctionType> class CombatBehaviorMemberFunc {
public:
    FunctionType Function;
};
template<class E> class CombatBehaviorExpression {
public:
    E Expression;
    template<class U> operator U() const;
};
template<class F, class E> class CombatBehaviorFunc1 {
public:
    F Function;
    E Arg1;
    template<class U> operator U() const;
};
template<class Context> inline Context* CurrentBehaviorContext() {
    CombatBehaviorThread::ObjectPtr c = CombatBehaviorThread::Current()->ContextPtr;
    return reinterpret_cast<Context*>(c.pThread->Stack.pBuffer + c.pThread->StackFrameArray.data()[c.uiStackIndex].offset);
}
// src: PC_PDB_2019 0x1410dbad0
template<> template<>
CombatBehaviorExpression<CombatBehaviorFunc1<COMBAT_WEAPON_TYPE (*)(const CombatInventoryItem*), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*)() const> > > >::operator unsigned int() const {
    return Expression.Function((CurrentBehaviorContext<CombatBehaviorEquipContext>()->*Expression.Arg1.Expression.Function)());
}
}   // namespace f4m_1410dbad0

// @f4 0x1410dbbc0
// CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext,bool (__cdecl CombatBehaviorEquipContext::*)(void)>,OpNot> >::operator<unsigned int> unsigned   combatbehaviorexpression.h:63
namespace f4m_1410dbbd0 {
struct CombatBehaviorTreeNode;
struct CombatBehaviorStack {
    unsigned char* pBuffer;
    unsigned int uiBufferSize, uiSize;
};
struct BehaviorFrame {
    const CombatBehaviorTreeNode* node;
    unsigned int offset;
};
struct BehaviorFrames {
    unsigned int capacity;
    union { BehaviorFrame* heap; BehaviorFrame local[16]; } storage;
    unsigned int size;
    const BehaviorFrame* data() const {
        return (capacity & 0x80000000) ? storage.local : storage.heap;
    }
};
class CombatBehaviorThread {
public:
    struct ObjectPtr {
        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };
    static CombatBehaviorThread* Current();
    CombatBehaviorStack Stack;
    BehaviorFrames StackFrameArray;
    unsigned int uiStackPosition;
    ObjectPtr ContextPtr;
};
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
inline CombatBehaviorThread* CombatBehaviorThread::Current(){return CombatBehaviorController_pCurrentThread;}
class CombatBehaviorEquipContext {};
template<class Context, class FunctionType> class CombatBehaviorMemberFunc {
public:
    FunctionType Function;
    template<class T> operator T() const;
};
struct OpNot {};
template<class E, class Op> class CombatBehaviorUnaryExpression {
public:
    E Operand;
    template<class T> operator T() const;
};
template<class E> class CombatBehaviorExpression {
public:
    E Expression;
    template<class T> operator T() const;
};
template<class Context> inline Context* CurrentBehaviorContext() {
    CombatBehaviorThread::ObjectPtr c = CombatBehaviorThread::Current()->ContextPtr;
    return reinterpret_cast<Context*>(c.pThread->Stack.pBuffer + c.pThread->StackFrameArray.data()[c.uiStackIndex].offset);
}
// src: PC_PDB_2019 0x1410dbbd0
template<> template<>
CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)()>, OpNot > >::operator unsigned int() const {
    return !(CurrentBehaviorContext<CombatBehaviorEquipContext>()->*Expression.Operand.Function)();
}
}   // namespace f4m_1410dbbd0

// @f4 0x1410dbc20
// CombatBehaviorFunc1<enum COMBAT_WEAPON_TYPE (__cdecl*)(CombatInventoryItem const *),CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext,NiPointer<CombatInventoryItem> const &    combatbehaviorexpression.h:99
namespace f4m_1410dbc30 {
struct CombatBehaviorTreeNode;
struct CombatBehaviorStack {
    unsigned char* pBuffer;
    unsigned int uiBufferSize, uiSize;
};
struct BehaviorFrame {
    const CombatBehaviorTreeNode* node;
    unsigned int offset;
};
struct BehaviorFrames {
    unsigned int capacity;
    union { BehaviorFrame* heap; BehaviorFrame local[16]; } storage;
    unsigned int size;
    const BehaviorFrame* data() const {
        return (capacity & 0x80000000) ? storage.local : storage.heap;
    }
};
class CombatBehaviorThread {
public:
    struct ObjectPtr {
        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };
    static CombatBehaviorThread* Current();
    CombatBehaviorStack Stack;
    BehaviorFrames StackFrameArray;
    unsigned int uiStackPosition;
    ObjectPtr ContextPtr;
};
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
inline CombatBehaviorThread* CombatBehaviorThread::Current(){return CombatBehaviorController_pCurrentThread;}
enum COMBAT_WEAPON_TYPE { kCOMBAT_WEAPON_TYPE };
class CombatInventoryItem;
template<class T> class NiPointer {
public:
    T* pObject;
    operator T*() const { return pObject; }
};
class CombatBehaviorEquipContext {};
template<class Context, class FunctionType> class CombatBehaviorMemberFunc {
public:
    FunctionType Function;
};
template<class E> class CombatBehaviorExpression {
public:
    E Expression;
    template<class U> operator U() const;
};
template<class F, class E> class CombatBehaviorFunc1 {
public:
    F Function;
    E Arg1;
    template<class U> operator U() const;
};
template<class Context> inline Context* CurrentBehaviorContext() {
    CombatBehaviorThread::ObjectPtr c = CombatBehaviorThread::Current()->ContextPtr;
    return reinterpret_cast<Context*>(c.pThread->Stack.pBuffer + c.pThread->StackFrameArray.data()[c.uiStackIndex].offset);
}
// src: PC_PDB_2019 0x1410dbc30
template<> template<>
CombatBehaviorFunc1<COMBAT_WEAPON_TYPE (*)(const CombatInventoryItem*), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*)() const> > >::operator unsigned int() const {
    return Function((CurrentBehaviorContext<CombatBehaviorEquipContext>()->*Arg1.Expression.Function)());
}
}   // namespace f4m_1410dbc30

// @f4 0x1410dbc80
// CombatBehaviorMemberFunc<CombatBehaviorEquipContext,bool (__cdecl CombatBehaviorEquipContext::*)(void)>::operator<unsigned int> unsigned int   combatbehaviorexpression.h:144
namespace f4m_1410dbc90 {
struct CombatBehaviorTreeNode;
struct CombatBehaviorStack {
    unsigned char* pBuffer;
    unsigned int uiBufferSize, uiSize;
};
struct BehaviorFrame {
    const CombatBehaviorTreeNode* node;
    unsigned int offset;
};
struct BehaviorFrames {
    unsigned int capacity;
    union { BehaviorFrame* heap; BehaviorFrame local[16]; } storage;
    unsigned int size;
    const BehaviorFrame* data() const {
        return (capacity & 0x80000000) ? storage.local : storage.heap;
    }
};
class CombatBehaviorThread {
public:
    struct ObjectPtr {
        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };
    static CombatBehaviorThread* Current();
    CombatBehaviorStack Stack;
    BehaviorFrames StackFrameArray;
    unsigned int uiStackPosition;
    ObjectPtr ContextPtr;
};
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
inline CombatBehaviorThread* CombatBehaviorThread::Current(){return CombatBehaviorController_pCurrentThread;}
class CombatBehaviorEquipContext {};
template<class Context, class FunctionType> class CombatBehaviorMemberFunc {
public:
    FunctionType Function;
    template<class T> operator T() const;
};
template<class Context> inline Context* CurrentBehaviorContext() {
    CombatBehaviorThread::ObjectPtr c = CombatBehaviorThread::Current()->ContextPtr;
    return reinterpret_cast<Context*>(c.pThread->Stack.pBuffer + c.pThread->StackFrameArray.data()[c.uiStackIndex].offset);
}
// src: PC_PDB_2019 0x1410dbc90
template<> template<>
CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)()>::operator unsigned int() const {
    return (CurrentBehaviorContext<CombatBehaviorEquipContext>()->*Function)();
}
}   // namespace f4m_1410dbc90

// @f4 0x1410dbd80
// CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext,bool (__cdecl CombatBehaviorEquipContext::*)(void)>,OpNot>::operator<unsigned int> unsigned int   combatbehaviorexpression.h:50
namespace f4m_1410dbd90 {
struct CombatBehaviorTreeNode;
struct CombatBehaviorStack {
    unsigned char* pBuffer;
    unsigned int uiBufferSize, uiSize;
};
struct BehaviorFrame {
    const CombatBehaviorTreeNode* node;
    unsigned int offset;
};
struct BehaviorFrames {
    unsigned int capacity;
    union { BehaviorFrame* heap; BehaviorFrame local[16]; } storage;
    unsigned int size;
    const BehaviorFrame* data() const {
        return (capacity & 0x80000000) ? storage.local : storage.heap;
    }
};
class CombatBehaviorThread {
public:
    struct ObjectPtr {
        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };
    static CombatBehaviorThread* Current();
    CombatBehaviorStack Stack;
    BehaviorFrames StackFrameArray;
    unsigned int uiStackPosition;
    ObjectPtr ContextPtr;
};
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
inline CombatBehaviorThread* CombatBehaviorThread::Current(){return CombatBehaviorController_pCurrentThread;}
class CombatBehaviorEquipContext {};
template<class Context, class FunctionType> class CombatBehaviorMemberFunc {
public:
    FunctionType Function;
    template<class T> operator T() const;
};
struct OpNot {};
template<class E, class Op> class CombatBehaviorUnaryExpression {
public:
    E Operand;
    template<class T> operator T() const;
};
template<class Context> inline Context* CurrentBehaviorContext() {
    CombatBehaviorThread::ObjectPtr c = CombatBehaviorThread::Current()->ContextPtr;
    return reinterpret_cast<Context*>(c.pThread->Stack.pBuffer + c.pThread->StackFrameArray.data()[c.uiStackIndex].offset);
}
// src: PC_PDB_2019 0x1410dbd90
template<> template<>
CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)()>, OpNot >::operator unsigned int() const {
    return !(CurrentBehaviorContext<CombatBehaviorEquipContext>()->*Operand.Function)();
}
}   // namespace f4m_1410dbd90

// @f4 0x1410dc170
// CombatBehaviorTree::AddValueNodeT<unsigned int,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext,enum CombatInventoryItem::TYPE (__cdecl CombatBehaviorEquipContext::*)(void)   combatbehaviortree.inl:86
namespace f4m_1410dc180 {
struct Allocator {
    uint32_t state;
};

struct FixedString {
    const char* data;
};

struct Node {
    void* vtable;
    char field_08[0x20];
    void* field_28;
    void* field_30;
};

struct Owner {
    char field_00[8];
    FixedString field_08;
};

extern Allocator DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142d67ce8;

void MemoryManager_UpdateInitState(Allocator* allocator, int* guard);
void* MemoryManager_Allocate(Allocator* allocator, size_t size, uint32_t alignment, bool flag);
void CombatBehaviorTreeNode_ctor(Node* node);
FixedString* BSFixedString_ctor_2(FixedString* string, const char* text);
void BSFixedString_op_assign(FixedString* target, FixedString* source);
void BSFixedString_dtor(FixedString* string);
int BSsprintf(char* buffer, size_t size, const char* format, ...);
void CombatBehaviorTree_AddNode(void* result, const char* text, Node* node);

// Builds a node, registers the name on the owner and hands the node to the result.
void* CombatBehaviorTree_AddValueNodeT_2(void* result, const char* name, void** value, Owner* owner)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Node* memory = static_cast<Node*>(MemoryManager_Allocate(&DAT_1438cc980, 0x38, 0, false));
    Node* node;
    if (memory) {
        CombatBehaviorTreeNode_ctor(memory);
        memory->vtable = &DAT_142d67ce8;
        memory->field_28 = owner;
        memory->field_30 = *value;
        node = memory;
    } else {
        node = 0;
    }
    FixedString string;
    BSFixedString_op_assign(&owner->field_08, BSFixedString_ctor_2(&string, name));
    BSFixedString_dtor(&string);
    char buffer[0x104];
    BSsprintf(buffer, 0x104, "ValueNode - %s", name);
    CombatBehaviorTree_AddNode(result, buffer, node);
    return result;
}
}   // namespace f4m_1410dc180

// @f4 0x1410dc260
// CombatBehaviorTree::AddValueNodeT<unsigned int,CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext,bool (__cdecl CombatBehaviorEquipContext::*)(v   combatbehaviortree.inl:86
namespace f4m_1410dc270 {
struct Allocator {
    uint32_t state;
};

struct FixedString {
    const char* data;
};

struct Node {
    void* vtable;
    char field_08[0x20];
    void* field_28;
    void* field_30;
};

struct Owner {
    char field_00[8];
    FixedString field_08;
};

extern Allocator DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142d67c28;

void MemoryManager_UpdateInitState(Allocator* allocator, int* guard);
void* MemoryManager_Allocate(Allocator* allocator, size_t size, uint32_t alignment, bool flag);
void CombatBehaviorTreeNode_ctor(Node* node);
FixedString* BSFixedString_ctor_2(FixedString* string, const char* text);
void BSFixedString_op_assign(FixedString* target, FixedString* source);
void BSFixedString_dtor(FixedString* string);
int BSsprintf(char* buffer, size_t size, const char* format, ...);
void CombatBehaviorTree_AddNode(void* result, const char* text, Node* node);

// Builds a node, registers the name on the owner and hands the node to the result.
void* CombatBehaviorTree_AddValueNodeT_3(void* result, const char* name, void** value, Owner* owner)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Node* memory = static_cast<Node*>(MemoryManager_Allocate(&DAT_1438cc980, 0x38, 0, false));
    Node* node;
    if (memory) {
        CombatBehaviorTreeNode_ctor(memory);
        memory->vtable = &DAT_142d67c28;
        memory->field_28 = owner;
        memory->field_30 = *value;
        node = memory;
    } else {
        node = 0;
    }
    FixedString string;
    BSFixedString_op_assign(&owner->field_08, BSFixedString_ctor_2(&string, name));
    BSFixedString_dtor(&string);
    char buffer[0x104];
    BSsprintf(buffer, 0x104, "ValueNode - %s", name);
    CombatBehaviorTree_AddNode(result, buffer, node);
    return result;
}
}   // namespace f4m_1410dc270

// @f4 0x1410dc440
// CombatBehaviorTree::AddValueNodeT<unsigned int,enum CombatInventoryItem::TYPE>   combatbehaviortree.inl:86
namespace f4m_1410dc450 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

extern const char DAT_142d0bf80[];     // "ValueNode - %s"

// A temporary BSFixedString: constructed by BSFixedString_ctor_2 (BSFixedString(const char*), which returns the string),
// destroyed by BSFixedString_dtor.
class BSFixedString_FUN_141b41e60
{
public:
    ~BSFixedString_FUN_141b41e60() throw();

    const char* data;
};

BSFixedString_FUN_141b41e60* BSFixedString_ctor_2(BSFixedString_FUN_141b41e60* self, const char* string) throw();

// A stored BSFixedString; its assignment is BSFixedString_op_assign.
class StoredName_FUN_141b41fc0
{
public:
    StoredName_FUN_141b41fc0& operator=(const BSFixedString_FUN_141b41e60& other) throw();

    const char* data;
};

// Stand-in for CombatBehaviorTreeCreateContextNodeBase (src: RTTI); its default constructor is CombatBehaviorTreeNode_ctor.
class CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900
{
public:
    CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900() throw();
    virtual ~CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* memory);

    char pad08[0x28 - 0x8];
};

struct CombatInventoryItem
{
    enum TYPE
    {
    };
};

struct ValueContext_1410dc450
{
    void* pad00;
    StoredName_FUN_141b41fc0 name;      // 0x08
};

// src: RTTI (vtable ??_7?$CombatBehaviorTreeValueNodeT@IW4TYPE@CombatInventoryItem@@@@6B@)
template <class T, class Value>
class CombatBehaviorTreeValueNodeT : public CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900
{
public:
    CombatBehaviorTreeValueNodeT(ValueContext_1410dc450* context, const Value& value) throw() : context(context), value(value) {}
    virtual ~CombatBehaviorTreeValueNodeT();

    ValueContext_1410dc450* context;    // 0x28
    Value value;                        // 0x30
};

// The registration entry for a named node; its constructor is CombatBehaviorTree_AddNode.
class NodeEntry_FUN_1410c95a0
{
public:
    NodeEntry_FUN_1410c95a0(const char* name, CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900* node);

    void* data[2];
};

// Creates a value node for the inventory item type, names the context, and returns its "ValueNode - <name>" entry.
NodeEntry_FUN_1410c95a0 CombatBehaviorTree_AddValueNodeT_5(const char* name, const CombatInventoryItem::TYPE* value, ValueContext_1410dc450* context)
{
    CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900* node =
        new CombatBehaviorTreeValueNodeT<uint32_t, CombatInventoryItem::TYPE>(context, *value);
    {
        BSFixedString_FUN_141b41e60 temporary;
        context->name = *BSFixedString_ctor_2(&temporary, name);
    }
    char label[0x104];
    FormatTextBuffer(label, sizeof(label), DAT_142d0bf80, name);
    return NodeEntry_FUN_1410c95a0(label, node);
}
}   // namespace f4m_1410dc450

// @f4 0x1410dc5d0
// CombatBehaviorStack::Allocate<CombatBehaviorEquipContext>   combatbehaviorstack.inl:74
namespace f4m_1410dc5e0 {
uint64_t BSTSingletonImplicit_QInstance();
uint64_t CombatBehaviorStack_CheckBuffer(uint64_t, uint32_t);
uint64_t CombatStaticBlackboard_ctor(uint64_t);

uint64_t CombatBehaviorStack_Allocate_2(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = BSTSingletonImplicit_QInstance();
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(callResult1 + 0x18);
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    CombatBehaviorStack_CheckBuffer(arg1, (((((value2 + 3) & 0xfffffffcu) + 0x18) & 0xfffffffcu) + value3));
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = (((((value2 + 3) & 0xfffffffcu) + 0x18) & 0xfffffffcu) + value3);
    *reinterpret_cast<uint64_t*>(arg2) = arg1;
    *reinterpret_cast<uint32_t*>(arg2 + 0x8) = value5;
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(arg1);
    if ((static_cast<uint64_t>(value5) + value9) == 0) {
        return arg2;
    }
    CombatStaticBlackboard_ctor((static_cast<uint64_t>(value5) + value9));
    *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(value5) + value9) + 0x8) = 0;
    return arg2;
}
}   // namespace f4m_1410dc5e0

// @f4 0x1410dc820
// CombatBehaviorStack::Allocate<CombatBehaviorSpawnParallel>   combatbehaviorstack.inl:74
namespace f4m_1410dc830 {
uint64_t CombatBehaviorStack_CheckBuffer(uint64_t, uint32_t);
uint64_t BSTArrayHeapAllocator_ctor(uint64_t);
uint64_t BSTArrayBase_ctor(uint64_t);

uint64_t CombatBehaviorStack_Allocate_8(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    CombatBehaviorStack_CheckBuffer(arg1, (value1 + 0x28));
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = (value1 + 0x28);
    *reinterpret_cast<uint64_t*>(arg2) = arg1;
    *reinterpret_cast<uint32_t*>(arg2 + 0x8) = value3;
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1);
    if ((static_cast<uint64_t>(value3) + value7) == 0) {
        return arg2;
    }
    BSTArrayHeapAllocator_ctor((static_cast<uint64_t>(value3) + value7));
    BSTArrayBase_ctor((static_cast<uint64_t>(value3) + value7) + 0x10);
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(value3) + value7) + 0x18) = 0;
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(value3) + value7) + 0x20) = 2;
    return arg2;
}
}   // namespace f4m_1410dc830

// @f4 0x1410dc890
// CombatBehaviorStack::Allocate<CombatBehaviorSpawnParallel,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatInventory,unsigned int (__cdecl CombatInventory::*)(void)const> >,enum CombatBehaviorP   combatbehaviorstack.inl:99
namespace f4m_1410dc8a0 {
struct Array_1410dc8a0
{
    void* data;
    uint32_t capacity;
    uint32_t size;
};

struct Element_1410dc8a0
{
    Array_1410dc8a0 firstArray;
    void* unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;

    void Init(uint32_t value, uint32_t callbackResult);
};

struct U32_1410dc8a0 { uint32_t v; };

typedef uint32_t (*CallbackFunc_1410dc8a0)(void*);

struct Builder_1410dc8a0;

struct Result_1410dc8a0
{
    Builder_1410dc8a0* builder;
    uint32_t used;
    Result_1410dc8a0(Builder_1410dc8a0* b, uint32_t u) : builder(b), used(u) {}
};

struct Builder_1410dc8a0
{
    uint8_t* buffer;
    uint32_t unk08;
    uint32_t used;

    Result_1410dc8a0 CombatBehaviorStack_Allocate_9(CallbackFunc_1410dc8a0* callback, uint32_t* value);
};

extern "C" void CombatBehaviorStack_CheckBuffer(Builder_1410dc8a0* builder, uint32_t count);
extern "C" void* CombatBehaviorController_GetCurrentCombatInventory();
extern "C" void BSTArrayHeapAllocator_ctor(void* array);
extern "C" void BSTArrayBase_ctor(void* array);

inline void Element_1410dc8a0::Init(uint32_t value, uint32_t callbackResult)
{
    BSTArrayHeapAllocator_ctor(&firstArray);
    BSTArrayBase_ctor(&unk10);
    unk18 = value;
    unk20 = callbackResult;
}

Result_1410dc8a0 Builder_1410dc8a0::CombatBehaviorStack_Allocate_9(CallbackFunc_1410dc8a0* callback, uint32_t* value)
{
    uint32_t grown = used + 0x28;
    CombatBehaviorStack_CheckBuffer(this, grown);

    Result_1410dc8a0 result(this, used);
    used = grown;

    Element_1410dc8a0* element = (Element_1410dc8a0*)(buffer + result.used);
    if (element != 0)
    {
        U32_1410dc8a0 flags;
        flags.v = *value;
        uint32_t callbackResult = (*callback)(CombatBehaviorController_GetCurrentCombatInventory());
        element->Init(flags.v, callbackResult);
    }
    return result;
}
}   // namespace f4m_1410dc8a0

// @f4 0x1410dd7b0
// CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorEquipContext,CombatBehaviorContextBase> >::CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorEquipContext,   combatblackboard.inl:580
namespace f4m_1410dd7c0 {
// src: reasoned name. One field of a data layout: it constructs its part of the block (virtual slot 3).
class LayoutField {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Construct(void* part);  // 03 (reasoned name)

    char unk08[8];
    uint32_t offset;  // 10
};

// src: reasoned name. A data layout: its fields and the size of the block they describe.
struct DataLayout {
    LayoutField** fields;  // 00
    uint32_t capacity;     // 08
    char unk0C[4];
    uint32_t count;        // 10
    char unk14[4];
    uint32_t size;         // 18
};

// src: reasoned name. An object whose data block at +0x18 is described by a layout.
struct LayoutData18 {
    char unk00[0x18];
    char block[1];  // 18
};

DataLayout* BSTSingletonImplicit_QInstance();  // the layout of the block

// src: reasoned name (one instance of a template). Clears the block and lets every field of the layout construct
// its part; returns the object.
LayoutData18* CombatStaticBlackboard_ctor(LayoutData18* object)
{
    DataLayout* layout = BSTSingletonImplicit_QInstance();
    if (layout->count) {
        memset(object->block, 0, layout->size);
        for (uint32_t i = 0; i < layout->count; ++i) {
            LayoutField* field = layout->fields[i];
            field->Construct(reinterpret_cast<char*>(object) + field->offset);
        }
    }
    return object;
}
}   // namespace f4m_1410dd7c0

// @f4 0x1410dd850
// CombatBehaviorEquipContext::CombatBehaviorEquipContext   combatbehaviorequip.h:28
namespace f4m_1410dd860 {
void CombatStaticBlackboard_ctor(void*);

void* CombatBehaviorEquipContext_ctor_2(void* apArg1)
{
    CombatStaticBlackboard_ctor(apArg1);
    *reinterpret_cast<uintptr_t*>(reinterpret_cast<uint8_t*>(apArg1) + 8) = 0;
    return apArg1;
}
}   // namespace f4m_1410dd860

// @f4 0x1410dd870
// CombatBehaviorSpawnParallel::CombatBehaviorSpawnParallel   combatbehaviorflowcontrol.h:271
namespace f4m_1410dd880 {
// The allocator constructor.  src: traced callee
extern "C" void BSTArrayHeapAllocator_ctor(void* pAllocator);

// The array base constructor.  src: traced callee
extern "C" void BSTArrayBase_ctor(void* pBase);

// The second constructor argument.  src: reasoned name
struct ArrayInit {
    uint32_t m_uValue;   // +0x00
};

// The array object.  src: reasoned name
struct ArrayObject {
    BSTArrayHeapAllocator m_allocator;   // +0x00
    BSTArrayBase m_base;                 // +0x10
    uint8_t m_pad14[4];
    uint32_t m_uField18;                 // +0x18
    uint32_t m_pad1c;
    uint32_t m_uField20;                 // +0x20
};

// Constructs the array and stores the two counts.  src: reasoned name
ArrayObject* CombatBehaviorSpawnParallel_ctor(ArrayObject* self, uint32_t uField20,
                           ArrayInit field18)
{
    BSTArrayHeapAllocator_ctor(&self->m_allocator);
    BSTArrayBase_ctor(&self->m_base);

    self->m_uField20 = uField20;
    self->m_uField18 = field18.m_uValue;
    return self;
}
}   // namespace f4m_1410dd880

// @f4 0x1410dd8b0
// CombatBehaviorTreeAction::CombatBehaviorTreeAction   combatbehavioractiontree.cpp:25
namespace f4m_1410dd8c0 {
// The behavior tree object constructed here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeAction {
    const void* const* vtable;
};

// vtable of CombatBehaviorTreeAction (src: RTTI)
extern const void* const DAT_142d672c0[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);

// src: RTTI + STRING "Action": constructor of CombatBehaviorTreeAction
CombatBehaviorTreeAction* ConstructCombatBehaviorTreeAction(CombatBehaviorTreeAction* tree)
{
    CombatBehaviorTree_ctor(tree, "Action");
    tree->vtable = DAT_142d672c0;
    return tree;
}
}   // namespace f4m_1410dd8c0

// @f4 0x1410dd8e0
// CombatBehaviorTreeActionEquipmentSelector::CombatBehaviorTreeActionEquipmentSelector   combatbehavioractiontree.cpp:62
namespace f4m_1410dd8f0 {
// The behavior tree object constructed here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeActionEquipmentSelector {
    const void* const* vtable;
};

// vtable of CombatBehaviorTreeActionEquipmentSelector (src: RTTI)
extern const void* const DAT_142d67348[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);

// src: RTTI + STRING "ActionEquipmentSelector": constructor of CombatBehaviorTreeActionEquipmentSelector
CombatBehaviorTreeActionEquipmentSelector* ConstructCombatBehaviorTreeActionEquipmentSelector(CombatBehaviorTreeActionEquipmentSelector* tree)
{
    CombatBehaviorTree_ctor(tree, "ActionEquipmentSelector");
    tree->vtable = DAT_142d67348;
    return tree;
}
}   // namespace f4m_1410dd8f0

// @f4 0x1410de660
// CombatBehaviorContext<CombatBehaviorEquipContext>::Abort   combatbehaviorcontext.inl:23
namespace f4m_1410de670 {
class CombatBehaviorEquipContext;
template <class T> class CombatBehaviorContext {
public:
    void Abort();
    void Fail();
};

// Partial layout: only the three fields needed by Abort are known here.
class CombatBehaviorThread {
public:
    enum State { Normal = 0, Failed = 1, Aborted = 2 };
    struct Flags {
        uint32_t bits;
        bool abortDuringUpdate() const { return (bits >> 3) & 1; }
        void clearAbort() { bits &= ~(1u << 3); }
    };
    State& state() { return *reinterpret_cast<State*>(reinterpret_cast<char*>(this) + 0x148); }
    Flags& flags() { return *reinterpret_cast<Flags*>(reinterpret_cast<char*>(this) + 0x150); }
    CombatBehaviorThread* parent() {
        return *reinterpret_cast<CombatBehaviorThread**>(reinterpret_cast<char*>(this) + 0x160);
    }
};

// Current behavior thread; no published name for this TLS variable.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// src: PC_PDB_2019 0x1410de670
template <> void CombatBehaviorContext<CombatBehaviorEquipContext>::Abort() {
    CombatBehaviorThread* thread = CombatBehaviorController_pCurrentThread;
    if (thread->state() == CombatBehaviorThread::Aborted && thread->flags().abortDuringUpdate() && (!thread->parent() || thread->parent()->state() != CombatBehaviorThread::Aborted)) {
            thread->state() = CombatBehaviorThread::Normal;
            thread->flags().clearAbort();
        }
    Fail();
}
}   // namespace f4m_1410de670

// @f4 0x1410de880
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext,bool (__cdecl CombatBehaviorEquipContext::*)(void)const> > >::Enter   combatbehaviortreenode.inl:214
namespace f4m_1410de890 {
typedef uint64_t code_t(...);


extern __declspec(thread) uint8_t CombatBehaviorController_pCurrentThread;
void CombatBehaviorThread_Ascend(int64_t a1);
void CombatBehaviorThread_Descend(int64_t a1,uint32_t a2);

void CombatBehaviorTreeConditionalNode_Enter(int64_t a1,int64_t a2)
{
  int64_t l1;
  int64_t *pl2;
  char c3;
  int64_t *pl4;
  
  l1 = *(int64_t *) ((int64_t)&CombatBehaviorController_pCurrentThread);
  pl2 = *(int64_t **)(l1 + 0x128);
  pl4 = pl2 + 3;
  if ((*(uint32_t *)(pl2 + 2) & 0x80000000) == 0) {
    pl4 = (int64_t *)(*(int64_t **)(l1 + 0x128))[3];
  }
  c3 = (char)((**(code_t **)(a1 + 0x28)) ((uint64_t)*(uint32_t *)(pl4 + (uint64_t)*(uint32_t *)(l1 + 0x130) * 2 + 1) + *(*(int64_t **)(l1 + 0x128))));
  if (c3 != '\0') {
    CombatBehaviorThread_Descend(a2,0);
    return;
  }
  if (*(char *)(a1 + 0x30) != '\0') {
    *(uint32_t *)(a2 + 0x148) = 1;
  }
  CombatBehaviorThread_Ascend(a2);
  return;
}
}   // namespace f4m_1410de890

// @f4 0x1410deac0
// CombatBehaviorTreeNodeObject2<CombatBehaviorSpawnParallel,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatInventory,unsigned int (__cdecl CombatInventory::*)(void)const> >,enum CombatBehaviorP   combatbehaviortreenode.inl:119
namespace f4m_1410dead0 {
class CombatBehaviorSpawnParallel;
class CombatBehaviorStack;
void CombatBehaviorTreeNodeObject2_Enter(uint8_t *self,uint8_t *a1);
class CombatBehaviorSpawnParallel {
public:
    void Enter();
};
class CombatBehaviorStack {
public:
    void CheckBuffer(unsigned int);
};

uint64_t CombatBehaviorController_GetCurrentCombatInventory();

uint8_t BSTArrayBase_ctor(uint8_t *);
uint8_t BSTArrayHeapAllocator_ctor(uint8_t *);

void CombatBehaviorTreeNodeObject2_Enter(uint8_t *self,uint8_t *a1)
{
    int v1;
    uint32_t v2;
    struct { uint32_t v; } w_v3;
    uint64_t v4;
    uint32_t v5;
    uint8_t *this_00;

    v1 = *(int *)(a1 + 0xc);
    ((CombatBehaviorStack *)((uint8_t *)a1))->CheckBuffer(v1 + 0x28U);
    v2 = *(uint32_t *)(a1 + 0xc);
    *(uint32_t *)(a1 + 0xc) = v1 + 0x28U;
    this_00 = (uint8_t *)((uint64_t)v2 + *(int64_t *)a1);
    if (this_00 != (uint8_t *)0x0) {
        w_v3.v = *(uint32_t *)(self + 0x30);
        v4 = CombatBehaviorController_GetCurrentCombatInventory();
        v5 = (*(uint32_t (**)(uint64_t))(self + 0x28))(v4);
        BSTArrayHeapAllocator_ctor(this_00);
        BSTArrayBase_ctor((uint8_t *)(this_00 + 0x10));
        *(uint32_t *)(this_00 + 0x18) = w_v3.v;
        *(uint32_t *)(this_00 + 0x20) = v5;
    }
    ((CombatBehaviorSpawnParallel *)((uint8_t *)((uint64_t)*(uint32_t *)(a1 + 0x120) + *(int64_t *)a1)))->Enter();
    return;
}
}   // namespace f4m_1410dead0

// @f4 0x1410def60
// CombatBehaviorThread::GetChildIndex   combatbehaviorthread.h:103
namespace f4m_1410def70 {
class CombatBehaviorThread;
struct ThreadArray
{
    unsigned int capacity : 31;             // 0x00
    unsigned int isLocal : 1;
    uint32_t unk04;
    union                                   // 0x08
    {
        CombatBehaviorThread* const* heapEntries;
        CombatBehaviorThread* localEntries[4];
    };
    unsigned int count;                     // 0x28

    __forceinline int Find(const CombatBehaviorThread* thread) const
    {
        int found = -1;
        for (unsigned int index = 0; index < count && found == -1; ++index)
        {
            if ((isLocal ? localEntries : heapEntries)[index] == thread)
                found = index;
        }
        return found;
    }
};
struct ParentBehavior
{
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98, unka0, unka8, unkb0, unkb8;
    uint64_t unkc0, unkc8, unkd0, unkd8, unke0, unke8, unkf0, unkf8, unk100, unk108, unk110, unk118;
    uint64_t unk120, unk128, unk130, unk138, unk140, unk148, unk150, unk158, unk160;
    ThreadArray childThreads;               // 0x168
};
class CombatBehaviorThread
{
public:
    unsigned int CombatBehaviorThread_GetChildIndex_2() const;

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98, unka0, unka8, unkb0, unkb8;
    uint64_t unkc0, unkc8, unkd0, unkd8, unke0, unke8, unkf0, unkf8, unk100, unk108, unk110, unk118;
    uint64_t unk120, unk128, unk130, unk138, unk140, unk148, unk150, unk158;
    ParentBehavior* parent;                 // 0x160
};

// Returns the place of this thread in the list of its parent, or -1.
unsigned int CombatBehaviorThread::CombatBehaviorThread_GetChildIndex_2() const
{
    if (parent)
        return parent->childThreads.Find(this);
    return -1;
}
}   // namespace f4m_1410def70

// @f4 0x1410df320
// CombatInventory::GetEquipSlotCount   combatinventory.h:146
namespace f4m_1410df330 {
struct CombatInventorySlots
{
    uint64_t unk00, unk08;
    unsigned int slotCount;         // 0x10
};
class CombatInventory
{
public:
    unsigned int CombatInventory_GetEquipSlotCount_2() const;

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98, unka0, unka8, unkb0, unkb8;
    uint64_t unkc0, unkc8, unkd0, unkd8;
    CombatInventorySlots* slots;    // 0xe0
};

// Number of child branches the equip part of the combat behavior tree starts: one without slot data.
unsigned int CombatInventory::CombatInventory_GetEquipSlotCount_2() const
{
    return slots ? slots->slotCount : 1;
}
}   // namespace f4m_1410df330

// @f4 0x1410df6e0
// CombatBehaviorTreeValueNodeT<unsigned int,CombatBehaviorExpression<CombatBehaviorFunc1<enum COMBAT_WEAPON_TYPE (__cdecl*)(CombatInventoryItem const *),CombatBehaviorExpression<CombatBehaviorMemberFunc   combatbehaviortreenode.h:283
namespace f4m_1410df6f0 {
struct CombatBehaviorTreeNode;
struct CombatBehaviorStack {
    unsigned char* pBuffer;
    unsigned int uiBufferSize, uiSize;
};
struct BehaviorFrame {
    const CombatBehaviorTreeNode* node;
    unsigned int offset;
};
struct BehaviorFrames {
    unsigned int capacity;
    union { BehaviorFrame* heap; BehaviorFrame local[16]; } storage;
    unsigned int size;
    const BehaviorFrame* data() const {
        return (capacity & 0x80000000) ? storage.local : storage.heap;
    }
};
class CombatBehaviorThread {
public:
    struct ObjectPtr {
        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };
    static CombatBehaviorThread* Current();
    CombatBehaviorStack Stack;
    BehaviorFrames StackFrameArray;
    unsigned int uiStackPosition;
    ObjectPtr ContextPtr;
};
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
inline CombatBehaviorThread* CombatBehaviorThread::Current(){return CombatBehaviorController_pCurrentThread;}
enum COMBAT_WEAPON_TYPE { kCOMBAT_WEAPON_TYPE };
class CombatInventoryItem;
template<class T> class NiPointer {
public:
    T* pObject;
    operator T*() const { return pObject; }
};
class CombatBehaviorEquipContext {};
template<class Context, class FunctionType> class CombatBehaviorMemberFunc {
public:
    FunctionType Function;
};
template<class E> class CombatBehaviorExpression {
public:
    E Expression;
    template<class U> operator U() const;
};
template<class F, class E> class CombatBehaviorFunc1 {
public:
    F Function;
    E Arg1;
    template<class U> operator U() const;
};
template<class Context> inline Context* CurrentBehaviorContext() {
    CombatBehaviorThread::ObjectPtr c = CombatBehaviorThread::Current()->ContextPtr;
    return reinterpret_cast<Context*>(c.pThread->Stack.pBuffer + c.pThread->StackFrameArray.data()[c.uiStackIndex].offset);
}
struct CombatBehaviorTreeNode {
    virtual ~CombatBehaviorTreeNode();
    char pad08[0x28];
};
template<class R, class E> class CombatBehaviorTreeValueNodeT : public CombatBehaviorTreeNode {
public:
    E Value;
    virtual R GetValue() const;
};
// src: PC_PDB_2019 0x1410df6f0
template<>
unsigned int CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorFunc1<COMBAT_WEAPON_TYPE (*)(const CombatInventoryItem*), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*)() const> > > > >::GetValue() const {
    return Value.Expression.Function((CurrentBehaviorContext<CombatBehaviorEquipContext>()->*Value.Expression.Arg1.Expression.Function)());
}
}   // namespace f4m_1410df6f0

// @f4 0x1410df740
// CombatBehaviorTreeValueNodeT<unsigned int,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext,enum CombatInventoryItem::TYPE (__cdecl CombatBehaviorEquipContext::*)(void)const   combatbehaviortreenode.h:283
namespace f4m_1410df750 {
struct CombatBehaviorTreeNode;
struct CombatBehaviorStack {
    unsigned char* pBuffer;
    unsigned int uiBufferSize, uiSize;
};
struct BehaviorFrame {
    const CombatBehaviorTreeNode* node;
    unsigned int offset;
};
struct BehaviorFrames {
    unsigned int capacity;
    union { BehaviorFrame* heap; BehaviorFrame local[16]; } storage;
    unsigned int size;
    const BehaviorFrame* data() const {
        return (capacity & 0x80000000) ? storage.local : storage.heap;
    }
};
class CombatBehaviorThread {
public:
    struct ObjectPtr {
        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };
    static CombatBehaviorThread* Current();
    CombatBehaviorStack Stack;
    BehaviorFrames StackFrameArray;
    unsigned int uiStackPosition;
    ObjectPtr ContextPtr;
};
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
inline CombatBehaviorThread* CombatBehaviorThread::Current(){return CombatBehaviorController_pCurrentThread;}
struct CombatInventoryItem { public: enum TYPE { kTYPE }; };
class CombatBehaviorEquipContext {};
template<class Context, class FunctionType> class CombatBehaviorMemberFunc {
public:
    FunctionType Function;
    template<class T> operator T() const;
};
template<class E> class CombatBehaviorExpression {
public:
    E Expression;
    template<class T> operator T() const;
};
template<class Context> inline Context* CurrentBehaviorContext() {
    CombatBehaviorThread::ObjectPtr c = CombatBehaviorThread::Current()->ContextPtr;
    return reinterpret_cast<Context*>(c.pThread->Stack.pBuffer + c.pThread->StackFrameArray.data()[c.uiStackIndex].offset);
}
template<class Context, class FunctionType> template<class T> inline CombatBehaviorMemberFunc<Context,FunctionType>::operator T() const {
    return (CurrentBehaviorContext<Context>()->*Function)();
}
struct CombatBehaviorTreeNode {
public:
    virtual ~CombatBehaviorTreeNode();
    char pad08[0x28];
};
template<class T, class E> class CombatBehaviorTreeValueNodeT : public CombatBehaviorTreeNode {
public:
    E Value;
    virtual T GetValue() const;
};
// src: PC_PDB_2019 0x1410df750
template<>
unsigned int CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, CombatInventoryItem::TYPE (CombatBehaviorEquipContext::*)() const> > >::GetValue() const {
    return (CurrentBehaviorContext<CombatBehaviorEquipContext>()->*Value.Expression.Function)();
}
}   // namespace f4m_1410df750

// @f4 0x1410df790
// CombatBehaviorTreeValueNodeT<unsigned int,CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext,bool (__cdecl CombatBehaviorEquipContext::*)(void)>   combatbehaviortreenode.h:283
namespace f4m_1410df7a0 {
struct CombatBehaviorTreeNode;
struct CombatBehaviorStack {
    unsigned char* pBuffer;
    unsigned int uiBufferSize, uiSize;
};
struct BehaviorFrame {
    const CombatBehaviorTreeNode* node;
    unsigned int offset;
};
struct BehaviorFrames {
    unsigned int capacity;
    union { BehaviorFrame* heap; BehaviorFrame local[16]; } storage;
    unsigned int size;
    const BehaviorFrame* data() const {
        return (capacity & 0x80000000) ? storage.local : storage.heap;
    }
};
class CombatBehaviorThread {
public:
    struct ObjectPtr {
        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };
    static CombatBehaviorThread* Current();
    CombatBehaviorStack Stack;
    BehaviorFrames StackFrameArray;
    unsigned int uiStackPosition;
    ObjectPtr ContextPtr;
};
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
inline CombatBehaviorThread* CombatBehaviorThread::Current(){return CombatBehaviorController_pCurrentThread;}
class CombatBehaviorEquipContext {};
template<class Context, class FunctionType> class CombatBehaviorMemberFunc {
public:
    FunctionType Function;
    template<class T> operator T() const;
};
struct OpNot {};
template<class E, class Op> class CombatBehaviorUnaryExpression {
public:
    E Operand;
    template<class T> operator T() const;
};
template<class E> class CombatBehaviorExpression {
public:
    E Expression;
    template<class T> operator T() const;
};
template<class Context> inline Context* CurrentBehaviorContext() {
    CombatBehaviorThread::ObjectPtr c = CombatBehaviorThread::Current()->ContextPtr;
    return reinterpret_cast<Context*>(c.pThread->Stack.pBuffer + c.pThread->StackFrameArray.data()[c.uiStackIndex].offset);
}
template<class Context, class FunctionType> template<class T> inline CombatBehaviorMemberFunc<Context,FunctionType>::operator T() const {
    return (CurrentBehaviorContext<Context>()->*Function)();
}
struct CombatBehaviorTreeNode {
public:
    virtual ~CombatBehaviorTreeNode();
    char pad08[0x28];
};
template<class T, class E> class CombatBehaviorTreeValueNodeT : public CombatBehaviorTreeNode {
public:
    E Value;
    virtual T GetValue() const;
};
// src: PC_PDB_2019 0x1410df7a0
template<>
unsigned int CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)()>, OpNot > > >::GetValue() const {
    return !(CurrentBehaviorContext<CombatBehaviorEquipContext>()->*Value.Expression.Operand.Function)();
}
}   // namespace f4m_1410df7a0

// @f4 0x1410df810
// CombatBehaviorChildSelector<ValueChildSelector>::LoadGame   combatbehaviorflowcontrol.inl:55
namespace f4m_1410df820 {
// Does nothing (an empty override or callback).
void CombatBehaviorChildSelector_LoadGame()
{
}
}   // namespace f4m_1410df820

// @f4 0x1410df8f0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<ValueChildSelector> >::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_1410df900 {
void CombatBehaviorStack_CheckBuffer(void*, int);

void CombatBehaviorTreeNodeObjectBase_LoadGame(void* apArg1, void* apArg2)
{
    int offset = *(int*)((uintptr_t)apArg2 + 0xc);
    offset += 4;
    CombatBehaviorStack_CheckBuffer(apArg2, offset);
    *(int*)((uintptr_t)apArg2 + 0xc) = offset;
}
}   // namespace f4m_1410df900

// @f4 0x1410dfa40
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpawnParallel>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_1410dfa50 {
struct Arg1;
struct Blob1;
struct Blob2;

struct Arg1
{
	unsigned __int64 u0;
	char pad08[0x4];
	unsigned int uc;
	char pad10[0x110];
	unsigned int u120;
};

struct Member10_Blob1
{
	char data[0x8];
};

struct Blob1
{
	char pad00[0x10];
	Member10_Blob1 k10;
	unsigned int u18;
	char pad1c[0x4];
	unsigned int u20;
};

void CombatBehaviorStack_CheckBuffer(Arg1*, unsigned int);
void BSTArrayHeapAllocator_ctor(Blob1*);
void BSTArrayBase_ctor(void*);
void CombatBehaviorSpawnParallel_LoadGame(Blob2*, unsigned __int64);

void CombatBehaviorTreeNodeObjectBase_LoadGame_7(void*, Arg1* apArg1, unsigned __int64 auiArg2)
{
	unsigned int v0 = apArg1->uc + 0x28;
	CombatBehaviorStack_CheckBuffer(apArg1, v0);
	unsigned int v1 = apArg1->uc;
	apArg1->uc = v0;
	Blob1* v2 = (Blob1*)((char*)apArg1->u0 + (unsigned __int64)v1);
	if (v2)
	{
	BSTArrayHeapAllocator_ctor(v2);
	BSTArrayBase_ctor(&v2->k10);
	v2->u18 = 0;
	v2->u20 = 2;
	}
	CombatBehaviorSpawnParallel_LoadGame((Blob2*)((char*)apArg1->u0 + (unsigned __int64)apArg1->u120), auiArg2);
}
}   // namespace f4m_1410dfa50

// @f4 0x1410dfbd0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<ValueChildSelector> >::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_1410dfbe0 {
// Does nothing (an empty override or callback).
void CombatBehaviorTreeNodeObjectBase_SaveGame()
{
}
}   // namespace f4m_1410dfbe0

// @f4 0x1410dfc70
// CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext,bool (__cdecl CombatBehaviorEquipContext::*)(void)> > >::Update   combatbehaviortreenode.inl:181
namespace f4m_1410dfc80 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

// src: PC_PDB_2019 0x1410dfc80
// CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextFlee,
// bool (CombatBehaviorContextFlee::*)() const> > >::Update_1410dfc80

// The game keeps the active behavior context holder in a thread-local pointer (its .tls offset is 0x8f0).
extern "C" __declspec(thread) void* g_146a8c8f0;

class CombatBehaviorThread;
class CombatBehaviorTreeNode;

// The context the expression evaluates: an empty base is enough, the code only calls a stored member function on it.
class CombatBehaviorContextFlee {
public:
    bool IsFleeing() const;
};

// One entry of the context table: the low dword pair is unused here, the offset at +8 locates the context.
struct ContextEntry {
    uint64_t unk00;
    uint32_t offset;
    uint32_t unk0C;
};

// The context table: a base address the entry offsets are relative to, a flag word and the entry storage, which is
// either inline at +0x18 or a heap block whose pointer sits there.
struct ContextTable {
    uint8_t* base;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t flags;
    uint32_t unk14;
    union {
        ContextEntry* pHeap;
        ContextEntry inlineEntries[1];
    };
};

// The thread-local holder: the table pointer and the index of the context in use.
struct ContextHolder {
    uint8_t unk00[0x128];
    ContextTable* pTable;
    uint32_t index;
};

// The stored evaluation target of the expression.
template <class TContext, class TFunc>
class CombatBehaviorMemberFunc {
public:
    bool Evaluate(TContext* apContext) const { return (apContext->*pFunc)(); }

    TFunc pFunc;
};

// The expression wrapping the member function call.
template <class TMemberFunc>
class CombatBehaviorExpression {
public:
    template <class TContext>
    bool Evaluate(TContext* apContext) const { return m_MemberFunc.Evaluate(apContext); }

    TMemberFunc m_MemberFunc;
};

class CombatBehaviorThread {
public:
    void Ascend();

    uint8_t unk00[0x138];
    const CombatBehaviorTreeNode* pCurrentNode;   // 0x138
    const CombatBehaviorTreeNode* pPreviousNode;  // 0x140
    uint32_t eStatus;                             // 0x148
};

class CombatBehaviorTreeNode {
public:
    uint8_t unk00[0x20];
};

template <class TExpression>
class CombatBehaviorTreeNodeEvaluateFunction : public CombatBehaviorTreeNode {
public:
    virtual void Update_1410dfc80(CombatBehaviorThread* apThread) const;

    TExpression Expression;
};

template <class TExpression>
void CombatBehaviorTreeNodeEvaluateFunction<TExpression>::Update_1410dfc80(CombatBehaviorThread* apThread) const
{
    const CombatBehaviorTreeNode* pCurrentNode = apThread->pCurrentNode;
    ContextHolder* pHolder = static_cast<ContextHolder*>(g_146a8c8f0);
    uint32_t uiIndex = pHolder->index;
    ContextTable* pTable = pHolder->pTable;
    ContextEntry* pEntries = (pTable->flags & 0x80000000u) ? pTable->inlineEntries : pTable->pHeap;
    CombatBehaviorContextFlee* pContext = reinterpret_cast<CombatBehaviorContextFlee*>(pTable->base + pEntries[uiIndex].offset);
    if (!Expression.Evaluate(pContext))
        apThread->eStatus = 1;
    if (pCurrentNode == apThread->pCurrentNode)
        apThread->Ascend();
}

template class CombatBehaviorTreeNodeEvaluateFunction<
    CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextFlee, bool (CombatBehaviorContextFlee::*)() const> > >;
}   // namespace f4m_1410dfc80

// @f4 0x1410dfde0
// CombatBehaviorChildSelector<ValueChildSelector>::Validate   combatbehaviorflowcontrol.inl:65
namespace f4m_1410dfdf0 {
bool CombatBehaviorNode_Validate(void* apThis);
bool ValueChildSelector_Validate(void* apThis);

bool CombatBehaviorChildSelector_Validate(void* apThis)
{
	bool bA = CombatBehaviorNode_Validate(apThis);
	if (!ValueChildSelector_Validate(apThis))
		bA = false;
	return bA;
}
}   // namespace f4m_1410dfdf0

// @f4 0x1410dfe40
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<ValueChildSelector> >::Validate   combatbehaviortreenode.h:89
namespace f4m_1410dfe50 {
// CombatBehaviorTreeNodeObjectBase_Validate: a filter's test of an object: true when both CombatBehaviorNode_Validate and ValueChildSelector_Validate accept it (both are
// always asked). The filter's own fields are not used. The filter and the object are private stand-ins in own words.

struct TestedObject;

bool CombatBehaviorNode_Validate(TestedObject* object);
bool ValueChildSelector_Validate(TestedObject* object);

struct ObjectFilter
{
    bool CombatBehaviorTreeNodeObjectBase_Validate(TestedObject* object);
};

bool ObjectFilter::CombatBehaviorTreeNodeObjectBase_Validate(TestedObject* object)
{
    bool accepted = CombatBehaviorNode_Validate(object);
    if (!ValueChildSelector_Validate(object))
        accepted = false;
    return accepted;
}
}   // namespace f4m_1410dfe50

// @f4 0x142abc7f0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142abc800 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void destroy_HandleEntries();
void atexit_f(void (*function)());

struct Entry
{
    uint64_t value;
    uint8_t unknown008[0x8];
};

extern Entry DAT_1438cd038[];

void init_HandleEntries()
{
    int count = 0x1fffff;
    Entry* entry = DAT_1438cd038;
    do
    {
        --count;
        entry->value = 0;
        ++entry;
    } while (count >= 0);
    atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142abc800

// @f4 0x142abc820
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142abc830 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142abc830

// @f4 0x142abc830
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142abc840 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142abc840

// @f4 0x142abc840
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142abc850 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142abc850

// @f4 0x142abc850
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142abc860 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142abc860

// @f4 0x142abc860
// `dynamic initializer for 'ActionEquipmentSelectorTree''   combatbehavioractiontree.cpp:132
namespace f4m_142abc870 {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeActionEquipmentSelector {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeActionEquipmentSelector ActionEquipmentSelectorTree_f;
// vtable of CombatBehaviorTreeActionEquipmentSelector (src: RTTI)
extern const void* const DAT_142d67348[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);
// destroys the global tree at exit
extern void destroy_ActionEquipmentSelectorTree();
int atexit_f(void (*func)());

// src: RTTI + STRING "ActionEquipmentSelector": dynamic initializer of the global CombatBehaviorTreeActionEquipmentSelector
void InitCombatBehaviorTreeActionEquipmentSelector()
{
    CombatBehaviorTree_ctor(&ActionEquipmentSelectorTree_f, "ActionEquipmentSelector");
    ActionEquipmentSelectorTree_f.vtable = DAT_142d67348;
    atexit_f(destroy_ActionEquipmentSelectorTree);
}
}   // namespace f4m_142abc870

// @f4 0x142abc8a0
// `dynamic initializer for 'ActionTree''   combatbehavioractiontree.cpp:47
namespace f4m_142abc8b0 {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeAction {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeAction ActionTree_f;
// vtable of CombatBehaviorTreeAction (src: RTTI)
extern const void* const DAT_142d672c0[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);
// destroys the global tree at exit
extern void destroy_ActionTree();
int atexit_f(void (*func)());

// src: RTTI + STRING "Action": dynamic initializer of the global CombatBehaviorTreeAction
void InitCombatBehaviorTreeAction()
{
    CombatBehaviorTree_ctor(&ActionTree_f, "Action");
    ActionTree_f.vtable = DAT_142d672c0;
    atexit_f(destroy_ActionTree);
}
}   // namespace f4m_142abc8b0

// @f4 0x142abc8e0
// `dynamic initializer for 'CombatActionResource''   combatbehavioractiontree.cpp:19
namespace f4m_142abc8f0 {
class BSFixedString;

extern BSFixedString CombatActionResource_f;
extern BSFixedString* BSFixedString_ctor_2(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_CombatActionResource();

// src: The initializer's string literal supplies the name.
void InitializeActionFixedString()
{
    BSFixedString_ctor_2(&CombatActionResource_f, "Action");
    atexit_f(destroy_CombatActionResource);
}
}   // namespace f4m_142abc8f0

// @f4 0x142abc950
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142abc960 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142abc960

// @f4 0x142abc960
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142abc970 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142abc970

// @f4 0x142abc980
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142abc990 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142abc990

// @f4 0x142abc9a0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142abc9b0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142abc9b0

// @f4 0x142abc9c0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142abc9d0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142abc9d0

// @f4 0x142abc9e0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142abc9f0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ad8c84;
extern float DAT_145ad8c88;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145ad8c84 = fBS2HkScaleSC_f;
	DAT_145ad8c88 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142abc9f0

// @f4 0x142abca10
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142abca20 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ad8c74;
extern float DAT_145ad8c78;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145ad8c74 = fHk2BSScaleSC;
	DAT_145ad8c78 = fHk2BSScaleSC;
}
}   // namespace f4m_142abca20

// @f4 0x142beb930
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142beb940 {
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
void DestroyNiPtrArray_142beb940() {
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
}   // namespace f4m_142beb940

// @f4 0x142beb990
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142beb9a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142beb9a0

// @f4 0x142beb9a0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142beb9b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142beb9b0

// @f4 0x142beb9b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142beb9c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142beb9c0

// @f4 0x142beb9c0
// `dynamic atexit destructor for 'ActionEquipmentSelectorTree''
namespace f4m_142beb9d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ActionEquipmentSelectorTree_f;
void CombatBehaviorTree_dtor(void *object);

void destroy_ActionEquipmentSelectorTree_2() { CombatBehaviorTree_dtor(&ActionEquipmentSelectorTree_f); }
}   // namespace f4m_142beb9d0

// @f4 0x142beb9d0
// `dynamic atexit destructor for 'ActionTree''
namespace f4m_142beb9e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ActionTree_f;
void CombatBehaviorTree_dtor(void *object);

void destroy_ActionTree_2() { CombatBehaviorTree_dtor(&ActionTree_f); }
}   // namespace f4m_142beb9e0

// @f4 0x142beb9e0
// `dynamic atexit destructor for 'CombatActionResource''
namespace f4m_142beb9f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatActionResource_f;
void BSFixedString_dtor(void *object);

void destroy_CombatActionResource() { BSFixedString_dtor(&CombatActionResource_f); }
}   // namespace f4m_142beb9f0
