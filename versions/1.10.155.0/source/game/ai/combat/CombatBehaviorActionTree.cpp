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

// @f4 0x1410dbba0
// CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatInventory,unsigned int (__cdecl CombatInventory::*)(void)const> >::operator<unsigned int> unsigned int   combatbehaviorexpression.h:63
namespace f4m_1410dbbb0 {
extern "C" {
    void* CombatBehaviorController_GetCurrentCombatInventory();
}

void CombatBehaviorExpression_op_lessunsigned(void* self) {
    void* target_func = CombatBehaviorController_GetCurrentCombatInventory();
    void* vtable_entry = *(void**)self;
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    typedef void (*FuncType)(void*);
    FuncType func = (FuncType)(*(void**)self);
    func(target_func);
}
}   // namespace f4m_1410dbbb0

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

// @f4 0x1410dbd60
// CombatBehaviorMemberFunc<CombatInventory,unsigned int (__cdecl CombatInventory::*)(void)const>::operator<unsigned int> unsigned int   combatbehaviorexpression.h:144
namespace f4m_1410dbd70 {
extern "C" {
    void* CombatBehaviorController_GetCurrentCombatInventory();
}

void CombatBehaviorMemberFunc_op_lessunsigned(void* self) {
    void* target_func = CombatBehaviorController_GetCurrentCombatInventory();
    void* vtable_entry = *(void**)self;
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    typedef void (*FuncType)(void*);
    FuncType func = (FuncType)(*(void**)self);
    func(target_func);
}
}   // namespace f4m_1410dbd70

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

// @f4 0x1410dbfd0
// CombatBehaviorTree::AddValueNode<CombatBehaviorExpression<CombatBehaviorFunc1<enum COMBAT_WEAPON_TYPE (__cdecl*)(CombatInventoryItem const *),CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBe   combatbehaviortree.h:72
namespace f4m_1410dbfe0 {
void CombatBehaviorTree_AddValueNodeT(void* apThis);

void* CombatBehaviorTree_AddValueNode(void* apThis)
{
	CombatBehaviorTree_AddValueNodeT(apThis);
	return apThis;
}
}   // namespace f4m_1410dbfe0

// @f4 0x1410dbff0
// CombatBehaviorTree::AddValueNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext,enum CombatInventoryItem::TYPE (__cdecl CombatBehaviorEquipContext::*)(void)const> > >   combatbehaviortree.h:72
namespace f4m_1410dc000 {
void CombatBehaviorTree_AddValueNodeT_2(void* apThis);

void* CombatBehaviorTree_AddValueNode_2(void* apThis)
{
	CombatBehaviorTree_AddValueNodeT_2(apThis);
	return apThis;
}
}   // namespace f4m_1410dc000

// @f4 0x1410dc010
// CombatBehaviorTree::AddValueNode<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext,bool (__cdecl CombatBehaviorEquipContext::*)(void)>,OpNot> >   combatbehaviortree.h:72
namespace f4m_1410dc020 {
void CombatBehaviorTree_AddValueNodeT_3(void* apThis);

void* CombatBehaviorTree_AddValueNode_3(void* apThis)
{
	CombatBehaviorTree_AddValueNodeT_3(apThis);
	return apThis;
}
}   // namespace f4m_1410dc020

// @f4 0x1410dc030
// CombatBehaviorTree::AddValueNode<enum COMBAT_WEAPON_TYPE>   combatbehaviortree.h:72
namespace f4m_1410dc040 {
void CombatBehaviorTree_AddValueNodeT_4(void* apThis);

void* CombatBehaviorTree_AddValueNode_4(void* apThis)
{
	CombatBehaviorTree_AddValueNodeT_4(apThis);
	return apThis;
}
}   // namespace f4m_1410dc040

// @f4 0x1410dc050
// CombatBehaviorTree::AddValueNode<enum CombatInventoryItem::TYPE>   combatbehaviortree.h:72
namespace f4m_1410dc060 {
struct BehaviorTreeValueBinding;
struct CombatInventoryItem;

void CombatBehaviorTree_AddValueNodeT_5(BehaviorTreeValueBinding* binding, const char* name,
                   const uint32_t* itemCategory, CombatInventoryItem* item);

BehaviorTreeValueBinding* CombatBehaviorTree_AddValueNode_5(BehaviorTreeValueBinding* binding, const char* name,
                                       const uint32_t* itemCategory, CombatInventoryItem* item)
{
    CombatBehaviorTree_AddValueNodeT_5(binding, name, itemCategory, item);
    return binding;
}
}   // namespace f4m_1410dc060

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

// @f4 0x1410dc530
// CombatBehaviorStack::Allocate<CombatBehaviorChildSelector<ValueChildSelector> >   combatbehaviorstack.inl:74
namespace f4m_1410dc540 {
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
Cursor* CombatBehaviorStack_Allocate(Buffer* buffer, Cursor* out)
{
    uint32_t newSize = buffer->size + 4;
    CombatBehaviorStack_CheckBuffer(buffer, newSize);
    uint32_t offset = buffer->size;
    out->buffer = buffer;
    out->offset = offset;
    buffer->size = newSize;
    return out;
}
}   // namespace f4m_1410dc540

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

// @f4 0x1410dc640
// CombatBehaviorStack::Allocate<CombatBehaviorEquipContext,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorThread,unsigned int (__cdecl CombatBehaviorThread::*)(void)const> > >   combatbehaviorstack.inl:86
namespace f4m_1410dc650 {
struct SingletonArray_1410dc650 {
    unsigned char pad[0x18];
    uint32_t elementSize;
};

struct Buffer_1410dc650 {
    char* data;             // +0x00
    unsigned char pad[4];
    uint32_t used;          // +0x0c
};

struct BufferSlot_1410dc650 {
    Buffer_1410dc650* buffer;
    uint32_t offset;
};

struct Context_1410dc650;
extern __declspec(thread) Context_1410dc650* CombatBehaviorController_pCurrentThread;

SingletonArray_1410dc650* BSTSingletonImplicit_QInstance();
void CombatBehaviorStack_CheckBuffer(Buffer_1410dc650* buffer, uint32_t size);
void CombatBehaviorEquipContext_ctor(void* element, uint32_t size);

BufferSlot_1410dc650* CombatBehaviorStack_Allocate_3(Buffer_1410dc650* buffer, BufferSlot_1410dc650* slot, uint32_t (**provider)(Context_1410dc650*))
{
    uint32_t size = ((BSTSingletonImplicit_QInstance()->elementSize + 3) & ~3u) + 0x18;
    size = (size & ~3u) + buffer->used;
    CombatBehaviorStack_CheckBuffer(buffer, size);
    uint32_t offset = buffer->used;
    buffer->used = size;
    slot->buffer = buffer;
    slot->offset = offset;
    char* element = buffer->data + offset;
    if (element) {
        Context_1410dc650* ctx = CombatBehaviorController_pCurrentThread;
        uint32_t n = (*provider)(ctx);
        CombatBehaviorEquipContext_ctor(element, n);
    }
    return slot;
}
}   // namespace f4m_1410dc650

// @f4 0x1410dc6e0
// CombatBehaviorStack::Allocate<CombatBehaviorEquipObject>   combatbehaviorstack.inl:74
namespace f4m_1410dc6f0 {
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
Cursor* CombatBehaviorStack_Allocate_4(Buffer* buffer, Cursor* out)
{
    uint32_t newSize = buffer->size + 4;
    CombatBehaviorStack_CheckBuffer(buffer, newSize);
    uint32_t offset = buffer->size;
    out->buffer = buffer;
    out->offset = offset;
    buffer->size = newSize;
    return out;
}
}   // namespace f4m_1410dc6f0

// @f4 0x1410dc730
// CombatBehaviorStack::Allocate<CombatBehaviorEquipRangedWeapon>   combatbehaviorstack.inl:74
namespace f4m_1410dc740 {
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
Cursor* CombatBehaviorStack_Allocate_5(Buffer* buffer, Cursor* out)
{
    uint32_t newSize = buffer->size + 4;
    CombatBehaviorStack_CheckBuffer(buffer, newSize);
    uint32_t offset = buffer->size;
    out->buffer = buffer;
    out->offset = offset;
    buffer->size = newSize;
    return out;
}
}   // namespace f4m_1410dc740

// @f4 0x1410dc780
// CombatBehaviorStack::Allocate<CombatBehaviorEquipSpell>   combatbehaviorstack.inl:74
namespace f4m_1410dc790 {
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
}   // namespace f4m_1410dc790

// @f4 0x1410dc7d0
// CombatBehaviorStack::Allocate<CombatBehaviorPause>   combatbehaviorstack.inl:74
namespace f4m_1410dc7e0 {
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
Cursor* CombatBehaviorStack_Allocate_7(Buffer* buffer, Cursor* out)
{
    uint32_t newSize = buffer->size + 4;
    CombatBehaviorStack_CheckBuffer(buffer, newSize);
    uint32_t offset = buffer->size;
    out->buffer = buffer;
    out->offset = offset;
    buffer->size = newSize;
    return out;
}
}   // namespace f4m_1410dc7e0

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

// @f4 0x1410dc930
// CombatBehaviorTree::CreateConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext,bool (__cdecl CombatBehaviorEquipContext::*)(void)const> > >   combatbehaviortree.inl:178
namespace f4m_1410dc940 {
// Heap that node allocations come from, and its initialisation flag.
extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142d67c88;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint32_t size, uint32_t alignment, bool clear);
void CombatBehaviorTreeNode_ctor(void* node);

// Node with a vtable, a 64-bit value and a flag byte, 0x38 bytes.
struct TreeNode {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    uint64_t value;
    bool flag;
};

static inline void* AllocateFromHeap(uint32_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

// Allocates a node, constructs its base, and stores the flag and a copy of the source value.
TreeNode* CombatBehaviorTree_CreateConditionalNode(const uint64_t* source, bool flag)
{
    TreeNode* node = static_cast<TreeNode*>(AllocateFromHeap(0x38));
    if (node != 0) {
        CombatBehaviorTreeNode_ctor(node);
        node->vtable = &DAT_142d67c88;
        node->value = *source;
        node->flag = flag;
        return node;
    }
    return 0;
}
}   // namespace f4m_1410dc940

// @f4 0x1410dc9c0
// CombatBehaviorTree::CreateContext<CombatBehaviorEquipContext,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorThread,unsigned int (__cdecl CombatBehaviorThread::*)(void)const> > >   combatbehaviortree.inl:195
namespace f4m_1410dc9d0 {
struct Node {
    void* vtable;
    uint8_t field_08[0x20];
    uint64_t field_28;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142d676e8;

extern void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool flag);
extern void MemoryManager_UpdateInitState(void* heap, void* state);
extern void CombatBehaviorTreeNode_ctor(Node* node);

// Allocates and constructs a node holding a copy of the source value.
Node* CombatBehaviorTree_CreateContext(uint64_t* source)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    Node* node = static_cast<Node*>(MemoryManager_Allocate(&DAT_1438cc980, 0x30, 0, false));
    if (node != 0) {
        CombatBehaviorTreeNode_ctor(node);
        node->vtable = &DAT_142d676e8;
        node->field_28 = *source;
        return node;
    }
    return 0;
}
}   // namespace f4m_1410dc9d0

// @f4 0x1410dcaa0
// CombatBehaviorTree::CreateObject<CombatBehaviorChildSelector<ValueChildSelector> >   combatbehaviortree.inl:100
namespace f4m_1410dcab0 {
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
class ValueChildSelector;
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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorChildSelector<ValueChildSelector> >::Create();
}   // namespace f4m_1410dcab0

// @f4 0x1410dcb10
// CombatBehaviorTree::CreateObject<CombatBehaviorDynamicConditionalNode>   combatbehaviortree.inl:100
namespace f4m_1410dcb20 {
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

class CombatBehaviorDynamicConditionalNode;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorDynamicConditionalNode>::Create();
}   // namespace f4m_1410dcb20

// @f4 0x1410dcb80
// CombatBehaviorTree::CreateObject<CombatBehaviorEquipObject>   combatbehaviortree.inl:100
namespace f4m_1410dcb90 {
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

class CombatBehaviorEquipObject;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorEquipObject>::Create();
}   // namespace f4m_1410dcb90

// @f4 0x1410dcbf0
// CombatBehaviorTree::CreateObject<CombatBehaviorEquipRangedWeapon>   combatbehaviortree.inl:100
namespace f4m_1410dcc00 {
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

class CombatBehaviorEquipRangedWeapon;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorEquipRangedWeapon>::Create();
}   // namespace f4m_1410dcc00

// @f4 0x1410dcc60
// CombatBehaviorTree::CreateObject<CombatBehaviorEquipSpell>   combatbehaviortree.inl:100
namespace f4m_1410dcc70 {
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

class CombatBehaviorEquipSpell;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorEquipSpell>::Create();
}   // namespace f4m_1410dcc70

// @f4 0x1410dccd0
// CombatBehaviorTree::CreateObject<CombatBehaviorPause>   combatbehaviortree.inl:100
namespace f4m_1410dcce0 {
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

class CombatBehaviorPause;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorPause>::Create();
}   // namespace f4m_1410dcce0

// @f4 0x1410dcd40
// CombatBehaviorTree::CreateObject<CombatBehaviorSpawnParallel,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatInventory,unsigned int (__cdecl CombatInventory::*)(void)const> >,enum CombatBehavi   combatbehaviortree.inl:119
namespace f4m_1410dcd50 {
// Creates a combat behavior spawn-parallel tree node from the shared node pool.
// src: RTTI vftable of CombatBehaviorTreeNodeObject2 for CombatBehaviorSpawnParallel

extern "C" {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
extern char DAT_142d67628[];
void MemoryManager_UpdateInitState(void* pool, int* state);
void* MemoryManager_Allocate(void* pool, unsigned int size, unsigned int flags, unsigned int align);
void CombatBehaviorTreeNode_ctor(void* node);
}

struct CombatNode {
    void* vfptr;        // +0x00
    uint64_t unk08;     // +0x08
    uint64_t unk10;     // +0x10
    uint64_t unk18;     // +0x18
    uint64_t unk20;     // +0x20
    void* expression;   // +0x28
    uint32_t value;     // +0x30
};

CombatNode* CombatBehaviorTree_CreateObject(void* expression, void* value)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    CombatNode* node = (CombatNode*)MemoryManager_Allocate(&DAT_1438cc980, 0x38, 0, 0);
    if (node) {
        CombatBehaviorTreeNode_ctor(node);
        node->vfptr = &DAT_142d67628;
        node->expression = *(void**)expression;
        node->value = *(uint32_t*)value;
        return node;
    }
    return nullptr;
}
}   // namespace f4m_1410dcd50

// @f4 0x1410dcde0
// CombatBehaviorStack::Deallocate<CombatBehaviorDynamicConditionalNode>   combatbehaviorstack.inl:138
namespace f4m_1410dcdf0 {
extern "C" {
    void CombatBehaviorDynamicConditionalNode_dtor(void* param);
}

struct TargetObject {
    void* vtable;
    uint32_t unk_field_1;
    uint32_t unk_field_0x0c;
};

void CombatBehaviorStack_Deallocate(TargetObject* self) {
    uint32_t val = self->unk_field_0x0c;
    val -= 0x10;
    
    void* base = self->vtable;
    void* param = (uint8_t*)base + val;
    
    CombatBehaviorDynamicConditionalNode_dtor(param);
    
    self->unk_field_0x0c -= 0x10;
}
}   // namespace f4m_1410dcdf0

// @f4 0x1410dce10
// CombatBehaviorStack::Deallocate<CombatBehaviorEquipContext>   combatbehaviorstack.inl:138
namespace f4m_1410dce20 {
struct Block_1410dce20;

struct Header_1410dce20
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t size;
};

struct Arena_1410dce20
{
    uint8_t* base;
    uint32_t unk08;
    uint32_t used;
};

Header_1410dce20* BSTSingletonImplicit_QInstance(Arena_1410dce20* arena);
void CombatBehaviorEquipContext_dtor(uint8_t* address);

void CombatBehaviorStack_Deallocate_2(Arena_1410dce20* arena)
{
    Header_1410dce20* header = BSTSingletonImplicit_QInstance(arena);
    uint32_t aligned = (header->size + 3) & 0xfffffffc;
    uint32_t block = aligned + 0x18;
    CombatBehaviorEquipContext_dtor(arena->base + (arena->used - block));
    arena->used -= (block + 3) & 0xfffffffc;
}
}   // namespace f4m_1410dce20

// @f4 0x1410dce90
// CombatBehaviorStack::Deallocate<CombatBehaviorSpawnParallel>   combatbehaviorstack.inl:138
namespace f4m_1410dcea0 {
// A 0x28-byte record in the buffer.
struct Record_1410dcea0
{
    void CombatBehaviorParallel_dtor(); // destructor

    uint8_t unk00[0x28];
};

// A growable byte buffer of records.
struct Buffer_1410dcea0
{
    void CombatBehaviorStack_Deallocate_3();

    uint8_t* data;  // 0x00
    uint32_t unk08;
    uint32_t used;  // 0x0C
};

// Removes the last record.
void Buffer_1410dcea0::CombatBehaviorStack_Deallocate_3()
{
    uint32_t offset = used - 0x28;
    reinterpret_cast<Record_1410dcea0*>(data + offset)->CombatBehaviorParallel_dtor();
    used -= sizeof(Record_1410dcea0);
}
}   // namespace f4m_1410dcea0

// @f4 0x1410dcec0
// CombatBehaviorTree::EvaluateFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext,bool (__cdecl CombatBehaviorEquipContext::*)(void)> > >   combatbehaviortree.inl:160
namespace f4m_1410dced0 {
class CombatBehaviorEquipContext {};
struct MemoryManager;
struct StringEntry;
struct BehaviorNode;

typedef bool (CombatBehaviorEquipContext::*EquipPredicate)();

struct EvaluateEquipNode
{
    const void* dispatch;
    StringEntry* name;
    BehaviorNode* parent;
    BehaviorNode** children;
    uint32_t childCount;
    EquipPredicate predicate;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* const DAT_142d67b08[];

void CombatBehaviorTreeNode_ctor(EvaluateEquipNode* node);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

EvaluateEquipNode* CombatBehaviorTree_EvaluateFunction(const EquipPredicate& predicate)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    EvaluateEquipNode* node = static_cast<EvaluateEquipNode*>(
        MemoryManager_Allocate(&DAT_1438cc980, sizeof(EvaluateEquipNode), 0, false));
    if (node)
    {
        CombatBehaviorTreeNode_ctor(node);
        node->dispatch = DAT_142d67b08;
        node->predicate = predicate;
        return node;
    }
    return 0;
}
}   // namespace f4m_1410dced0

// @f4 0x1410dd040
// CombatBehaviorStack::GetObjectSize<CombatBehaviorEquipContext>   combatbehaviorstack.h:97
namespace f4m_1410dd050 {
struct UnkStruct_1410dfad0 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct_1410dfad0* BSTSingletonImplicit_QInstance();

extern "C" uint32_t CombatBehaviorStack_GetObjectSize()
{
    UnkStruct_1410dfad0* ptr = BSTSingletonImplicit_QInstance();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    val += 0x18;
    return val;
}
}   // namespace f4m_1410dd050

// @f4 0x1410dd060
// CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorEquipContext>   combatbehaviorstack.h:50
namespace f4m_1410dd070 {
struct UnkStruct_1410dfad0 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct_1410dfad0* BSTSingletonImplicit_QInstance();

extern "C" uint32_t CombatBehaviorStackUtilities_GetObjectSize()
{
    UnkStruct_1410dfad0* ptr = BSTSingletonImplicit_QInstance();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    val += 0x18;
    return val;
}
}   // namespace f4m_1410dd070

// @f4 0x1410dd130
// CombatBehaviorContext<CombatBehaviorEquipContext>::CombatBehaviorContext<CombatBehaviorEquipContext>
namespace f4m_1410dd140 {
void CombatStaticBlackboard_ctor(void* apThis);

void* CombatBehaviorContext_ctor(void* apThis)
{
	CombatStaticBlackboard_ctor(apThis);
	return apThis;
}
}   // namespace f4m_1410dd140

// @f4 0x1410dd230
// CombatBehaviorStaticBlackboard<CombatBehaviorEquipContext,CombatBehaviorContextBase>::CombatBehaviorStaticBlackboard<CombatBehaviorEquipContext,CombatBehaviorContextBase>
namespace f4m_1410dd240 {
void CombatStaticBlackboard_ctor(void* apThis);

void* CombatBehaviorStaticBlackboard_ctor(void* apThis)
{
	CombatStaticBlackboard_ctor(apThis);
	return apThis;
}
}   // namespace f4m_1410dd240

// @f4 0x1410dd250
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext,bool (__cdecl CombatBehaviorEquipContext::*)(void)const> > >::CombatBehaviorTreeCondition   combatbehaviortreenode.h:224
namespace f4m_1410dd260 {
// src: RTTI (complete, so member-function pointers to it are 8 bytes)
class CombatBehaviorEquipContext
{
};

// src: RTTI
template <class Context, class Function>
class CombatBehaviorMemberFunc
{
public:
    Function function; // 0x00
};

// src: RTTI
template <class Func>
class CombatBehaviorExpression
{
public:
    Func func;
};

typedef CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)() const> >
    Expression_1410dd260;

// src: RTTI
template <class Expression>
class CombatBehaviorTreeConditionalNode
{
public:
    CombatBehaviorTreeConditionalNode() {}
    virtual ~CombatBehaviorTreeConditionalNode() {}

    CombatBehaviorTreeConditionalNode* CombatBehaviorTreeConditionalNode_ctor(const Expression& expression, bool expected);

    uint8_t    unk08[0x20];
    Expression expression; // 0x28
    bool       expected;   // 0x30
};

typedef CombatBehaviorTreeConditionalNode<Expression_1410dd260> Node_1410dd260;

void CombatBehaviorTreeNode_ctor(Node_1410dd260* node); // base class constructor

// Constructor: builds the base, then stores the condition and the expected result.
template <>
Node_1410dd260* Node_1410dd260::CombatBehaviorTreeConditionalNode_ctor(const Expression_1410dd260& expression, bool expected)
{
    CombatBehaviorTreeNode_ctor(this);
    this->Node_1410dd260::CombatBehaviorTreeConditionalNode();
    this->expression = expression;
    this->expected = expected;
    return this;
}
}   // namespace f4m_1410dd260

// @f4 0x1410dd2a0
// CombatBehaviorTreeCreateContextNode1<CombatBehaviorEquipContext,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorThread,unsigned int (__cdecl CombatBehaviorThread::*)(void)const> > >::C   combatbehaviortreenode.h:351
namespace f4m_1410dd2b0 {
extern void* DAT_142d676e8[];
void CombatBehaviorTreeNode_ctor(void* apThis);

void** CombatBehaviorTreeCreateContextNode1_ctor(void** apThis, void* const* apFunc)
{
	CombatBehaviorTreeNode_ctor(apThis);
	*apThis = DAT_142d676e8;
	apThis[5] = *apFunc;
	return apThis;
}
}   // namespace f4m_1410dd2b0

// @f4 0x1410dd2e0
// CombatBehaviorTreeCreateContextNode<CombatBehaviorEquipContext>::CombatBehaviorTreeCreateContextNode<CombatBehaviorEquipContext>
namespace f4m_1410dd2f0 {
struct DispatchObject1410dd2f0 { const void* dispatch; };
extern const char DAT_142d67688[];
void CombatBehaviorTreeNode_ctor(DispatchObject1410dd2f0* self);

DispatchObject1410dd2f0* CombatBehaviorTreeCreateContextNode_ctor(DispatchObject1410dd2f0* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = DAT_142d67688;
    return self;
}
}   // namespace f4m_1410dd2f0

// @f4 0x1410dd310
// CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext,bool (__cdecl CombatBehaviorEquipContext::*)(void)> > >::CombatBehaviorTreeNodeEvalu   combatbehaviortreenode.h:194
namespace f4m_1410dd320 {
extern void* DAT_142d67b08[];
void CombatBehaviorTreeNode_ctor(void* apThis);

void** CombatBehaviorTreeNodeEvaluateFunction_ctor(void** apThis, void* const* apFunc)
{
	CombatBehaviorTreeNode_ctor(apThis);
	*apThis = DAT_142d67b08;
	apThis[5] = *apFunc;
	return apThis;
}
}   // namespace f4m_1410dd320

// @f4 0x1410dd350
// CombatBehaviorTreeNodeObject2<CombatBehaviorSpawnParallel,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatInventory,unsigned int (__cdecl CombatInventory::*)(void)const> >,enum CombatBehaviorP   combatbehaviortreenode.h:122
namespace f4m_1410dd360 {
extern "C" void CombatBehaviorTreeNode_ctor(void* self);
extern "C" void* DAT_142d67628;

struct FUN_1410dd360_Struct
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t unk30;
};

extern "C" FUN_1410dd360_Struct* CombatBehaviorTreeNodeObject2_ctor(FUN_1410dd360_Struct* self, void** src, uint32_t* flags)
{
    CombatBehaviorTreeNode_ctor(self);
    self->vtable = &DAT_142d67628;
    self->unk28 = *reinterpret_cast<uint64_t*>(src);
    self->unk30 = *flags;
    return self;
}
}   // namespace f4m_1410dd360

// @f4 0x1410dd3a0
// CombatBehaviorTreeNodeObject<CombatBehaviorChildSelector<ValueChildSelector> >::CombatBehaviorTreeNodeObject<CombatBehaviorChildSelector<ValueChildSelector> >
namespace f4m_1410dd3b0 {
struct DispatchObject1410dd3b0 { const void* dispatch; };
extern const char DAT_142d67868[];
void CombatBehaviorTreeNode_ctor(DispatchObject1410dd3b0* self);

DispatchObject1410dd3b0* CombatBehaviorTreeNodeObject_ctor(DispatchObject1410dd3b0* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = DAT_142d67868;
    return self;
}
}   // namespace f4m_1410dd3b0

// @f4 0x1410dd3d0
// CombatBehaviorTreeNodeObject<CombatBehaviorDynamicConditionalNode>::CombatBehaviorTreeNodeObject<CombatBehaviorDynamicConditionalNode>
namespace f4m_1410dd3e0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d677a8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObject_ctor_2();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObject_ctor_2()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = DAT_142d677a8;
    return this;
}
}   // namespace f4m_1410dd3e0

// @f4 0x1410dd400
// CombatBehaviorTreeNodeObject<CombatBehaviorEquipObject>::CombatBehaviorTreeNodeObject<CombatBehaviorEquipObject>
namespace f4m_1410dd410 {
struct DispatchObject1410dd410 { const void* dispatch; };
extern const char DAT_142d67928[];
void CombatBehaviorTreeNode_ctor(DispatchObject1410dd410* self);

DispatchObject1410dd410* CombatBehaviorTreeNodeObject_ctor_3(DispatchObject1410dd410* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = DAT_142d67928;
    return self;
}
}   // namespace f4m_1410dd410

// @f4 0x1410dd430
// CombatBehaviorTreeNodeObject<CombatBehaviorEquipRangedWeapon>::CombatBehaviorTreeNodeObject<CombatBehaviorEquipRangedWeapon>
namespace f4m_1410dd440 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d679e8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObject_ctor_4();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObject_ctor_4()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = DAT_142d679e8;
    return this;
}
}   // namespace f4m_1410dd440

// @f4 0x1410dd460
// CombatBehaviorTreeNodeObject<CombatBehaviorEquipSpell>::CombatBehaviorTreeNodeObject<CombatBehaviorEquipSpell>
namespace f4m_1410dd470 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d67aa8[];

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
    vftable = DAT_142d67aa8;
    return this;
}
}   // namespace f4m_1410dd470

// @f4 0x1410dd490
// CombatBehaviorTreeNodeObject<CombatBehaviorPause>::CombatBehaviorTreeNodeObject<CombatBehaviorPause>
namespace f4m_1410dd4a0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d67bc8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObject_ctor_6();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObject_ctor_6()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = DAT_142d67bc8;
    return this;
}
}   // namespace f4m_1410dd4a0

// @f4 0x1410dd4c0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<ValueChildSelector> >::CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<ValueChildSelector> >
namespace f4m_1410dd4d0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d67808[];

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
    vftable = DAT_142d67808;
    return this;
}
}   // namespace f4m_1410dd4d0

// @f4 0x1410dd4f0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorDynamicConditionalNode>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorDynamicConditionalNode>
namespace f4m_1410dd500 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d67748[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_ctor_2();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_ctor_2()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = DAT_142d67748;
    return this;
}
}   // namespace f4m_1410dd500

// @f4 0x1410dd520
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipObject>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipObject>
namespace f4m_1410dd530 {
struct DispatchObject1410dd530 { const void* dispatch; };
extern const char DAT_142d678c8[];
void CombatBehaviorTreeNode_ctor(DispatchObject1410dd530* self);

DispatchObject1410dd530* CombatBehaviorTreeNodeObjectBase_ctor_3(DispatchObject1410dd530* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = DAT_142d678c8;
    return self;
}
}   // namespace f4m_1410dd530

// @f4 0x1410dd550
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipRangedWeapon>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipRangedWeapon>
namespace f4m_1410dd560 {
struct DispatchObject1410dd560 { const void* dispatch; };
extern const char DAT_142d67988[];
void CombatBehaviorTreeNode_ctor(DispatchObject1410dd560* self);

DispatchObject1410dd560* CombatBehaviorTreeNodeObjectBase_ctor_4(DispatchObject1410dd560* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = DAT_142d67988;
    return self;
}
}   // namespace f4m_1410dd560

// @f4 0x1410dd580
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipSpell>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipSpell>
namespace f4m_1410dd590 {
struct DispatchObject1410dd590 { const void* dispatch; };
extern const char DAT_142d67a48[];
void CombatBehaviorTreeNode_ctor(DispatchObject1410dd590* self);

DispatchObject1410dd590* CombatBehaviorTreeNodeObjectBase_ctor_5(DispatchObject1410dd590* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = DAT_142d67a48;
    return self;
}
}   // namespace f4m_1410dd590

// @f4 0x1410dd5b0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorPause>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorPause>
namespace f4m_1410dd5c0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d67b68[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_ctor_6();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_ctor_6()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = DAT_142d67b68;
    return this;
}
}   // namespace f4m_1410dd5c0

// @f4 0x1410dd5e0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpawnParallel>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpawnParallel>
namespace f4m_1410dd5f0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d675c8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_ctor_7();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_ctor_7()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = DAT_142d675c8;
    return this;
}
}   // namespace f4m_1410dd5f0

// @f4 0x1410dd610
// CombatBehaviorTreeValueNodeT<unsigned int,CombatBehaviorExpression<CombatBehaviorFunc1<enum COMBAT_WEAPON_TYPE (__cdecl*)(CombatInventoryItem const *),CombatBehaviorExpression<CombatBehaviorMemberFunc   combatbehaviortreenode.h:281
namespace f4m_1410dd620 {
// CombatBehaviorTreeValueNodeT<I, CombatBehaviorExpression<...>>: a behavior tree node that evaluates a bound
// member-function expression.  src: RTTI
struct CombatBehaviorExpressionMemberFunc16 {
    void* function;
    uintptr_t adjustor;
};
struct CombatBehaviorTreeValueNodeT_1410dd620 {
    const void* const* vtable;
    uint8_t node[0x20];
    void* value;
    CombatBehaviorExpressionMemberFunc16 expression;
};

// vtable of this CombatBehaviorTreeValueNodeT instantiation (src: RTTI)
extern const void* const DAT_142d67da8[];
// CombatBehaviorTreeNode base constructor
void CombatBehaviorTreeNode_ctor(void* node);

// src: RTTI: constructor of
// ??_7?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorFunc1@P6A?AW4COMBAT_WEAPON_TYPE@@PEBVCombatInventoryItem@@@ZV?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorEquipContext@@P81@EBAAEBV?$NiPointer@VCombatInventoryItem@@@@XZ@@@@@@@@@@6B@
CombatBehaviorTreeValueNodeT_1410dd620* ConstructCombatBehaviorTreeValueNodeT_1410dd620(CombatBehaviorTreeValueNodeT_1410dd620* object, const CombatBehaviorExpressionMemberFunc16& expression, void* value)
{
    CombatBehaviorTreeNode_ctor(object);
    object->value = value;
    object->vtable = DAT_142d67da8;
    object->expression = expression;
    return object;
}
}   // namespace f4m_1410dd620

// @f4 0x1410dd660
// CombatBehaviorTreeValueNodeT<unsigned int,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext,enum CombatInventoryItem::TYPE (__cdecl CombatBehaviorEquipContext::*)(void)const   combatbehaviortreenode.h:281
namespace f4m_1410dd670 {
// CombatBehaviorTreeValueNodeT<I, CombatBehaviorExpression<...>>: a behavior tree node that evaluates a bound
// member-function expression.  src: RTTI
struct CombatBehaviorExpressionMemberFunc8 {
    void* function;
};
struct CombatBehaviorTreeValueNodeT_1410dd670 {
    const void* const* vtable;
    uint8_t node[0x20];
    void* value;
    CombatBehaviorExpressionMemberFunc8 expression;
};

// vtable of this CombatBehaviorTreeValueNodeT instantiation (src: RTTI)
extern const void* const DAT_142d67ce8[];
// CombatBehaviorTreeNode base constructor
void CombatBehaviorTreeNode_ctor(void* node);

// src: RTTI: constructor of
// ??_7?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorEquipContext@@P81@EBA?AW4TYPE@CombatInventoryItem@@XZ@@@@@@6B@
CombatBehaviorTreeValueNodeT_1410dd670* ConstructCombatBehaviorTreeValueNodeT_1410dd670(CombatBehaviorTreeValueNodeT_1410dd670* object, const CombatBehaviorExpressionMemberFunc8& expression, void* value)
{
    CombatBehaviorTreeNode_ctor(object);
    object->value = value;
    object->vtable = DAT_142d67ce8;
    object->expression = expression;
    return object;
}
}   // namespace f4m_1410dd670

// @f4 0x1410dd6b0
// CombatBehaviorTreeValueNodeT<unsigned int,CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext,bool (__cdecl CombatBehaviorEquipContext::*)(void)>   combatbehaviortreenode.h:281
namespace f4m_1410dd6c0 {
class CombatBehaviorTreeNode;
void CombatBehaviorTreeNode_ctor(CombatBehaviorTreeNode* node);

// The base of the combat behavior tree nodes.  src: RTTI (base class name)
// Its own constructor is out of line in the game; here it is the one call.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }

    virtual void Unknown0();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

class __single_inheritance CombatBehaviorEquipContext;

// Logical not.  src: RTTI
struct OpNot {
};

// A member function of a context, called to get a value.  src: RTTI
template <class Context, class Function>
class CombatBehaviorMemberFunc {
public:
    Function function;
};

// An expression with one operand.  src: RTTI
template <class Operand, class Operator>
class CombatBehaviorUnaryExpression {
public:
    Operand operand;
};

// An expression a behavior tree node evaluates.  src: RTTI
template <class Expression>
class CombatBehaviorExpression {
public:
    Expression expression;
};

// A behavior tree node that takes its value from an expression.  src: RTTI
template <class Value, class Expression>
class CombatBehaviorTreeValueNodeT : public CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeValueNodeT(const Expression& expression, void* unk28);

    virtual void Unknown0();

    void* unk28;
    Expression expression;
};

// src: RTTI (the vtable this constructor installs)
template <class Value, class Expression>
CombatBehaviorTreeValueNodeT<Value, Expression>::CombatBehaviorTreeValueNodeT(const Expression& expression, void* unk28)
    : unk28(unk28), expression(expression)
{
}

typedef CombatBehaviorExpression<CombatBehaviorUnaryExpression<
    CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)()>, OpNot> >
    NotEquipContextCheck;

template CombatBehaviorTreeValueNodeT<unsigned int, NotEquipContextCheck>::CombatBehaviorTreeValueNodeT(
    const NotEquipContextCheck& expression, void* unk28);
}   // namespace f4m_1410dd6c0

// @f4 0x1410dd700
// CombatBehaviorTreeValueNodeT<unsigned int,enum COMBAT_WEAPON_TYPE>::CombatBehaviorTreeValueNodeT<unsigned int,enum COMBAT_WEAPON_TYPE>   combatbehaviortreenode.h:281
namespace f4m_1410dd710 {
extern "C" void CombatBehaviorTreeNode_ctor(void* self);
extern "C" void* DAT_142d67e08;

struct Node_1410dd710 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
    uint32_t unk30;
};

extern "C" Node_1410dd710* CombatBehaviorTreeValueNodeT_ctor(Node_1410dd710* self, uint32_t* value, void* ptr)
{
    CombatBehaviorTreeNode_ctor(self);
    self->unk28 = ptr;
    self->vtable = &DAT_142d67e08;
    self->unk30 = *value;
    return self;
}
}   // namespace f4m_1410dd710

// @f4 0x1410dd750
// CombatBehaviorTreeValueNodeT<unsigned int,enum CombatInventoryItem::TYPE>::CombatBehaviorTreeValueNodeT<unsigned int,enum CombatInventoryItem::TYPE>   combatbehaviortreenode.h:281
namespace f4m_1410dd760 {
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

extern void* DAT_142d67d48[];
void CombatBehaviorTreeNode_ctor();

Object* CombatBehaviorTreeValueNodeT_ctor_2(Object* apThis, Arg1* apArg1, unsigned __int64 auiArg2)
{
	CombatBehaviorTreeNode_ctor();
	apThis->u28 = auiArg2;
	apThis->pVtable = DAT_142d67d48;
	apThis->u30 = apArg1->u0;
	return apThis;
}
}   // namespace f4m_1410dd760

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

// @f4 0x1410dd830
// CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorEquipContext,CombatBehaviorContextBase> >::CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<Comba
namespace f4m_1410dd840 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// CombatStaticBlackboardMemberArray_ctor: construct the array allocator and base, then return it.
void* CombatStaticBlackboardMemberArray_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1410dd840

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

// @f4 0x1410dd920
// CombatBehaviorContext<CombatBehaviorEquipContext>::~CombatBehaviorContext<CombatBehaviorEquipContext>
namespace f4m_1410dd930 {
struct DescriptorArray { BSTArrayHeapAllocator allocator; BSTArrayBase base; };
extern DescriptorArray* BSTSingletonImplicit_QInstance(void* object);
// src: reasoned name; invokes field descriptors on their corresponding object storage.
void VisitObjectFieldDescriptors(void* object)
{
    DescriptorArray* descriptors = BSTSingletonImplicit_QInstance(object);
    if (descriptors->base.size) {
        for (unsigned int index = 0; index < descriptors->base.size; ++index) {
            void* descriptor = static_cast<void**>(descriptors->allocator.data)[index];
            unsigned int offset = *reinterpret_cast<unsigned int*>(static_cast<char*>(descriptor) + 0x10);
            void** vtable = *static_cast<void***>(descriptor);
            typedef void (*VisitField)(void*, void*);
            ((VisitField)vtable[4])(descriptor, static_cast<char*>(object) + offset);
        }
    }
}
}   // namespace f4m_1410dd930

// @f4 0x1410dd980
// CombatBehaviorStaticBlackboard<CombatBehaviorEquipContext,CombatBehaviorContextBase>::~CombatBehaviorStaticBlackboard<CombatBehaviorEquipContext,CombatBehaviorContextBase>
namespace f4m_1410dd990 {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An object called through a virtual slot with its address inside the owner.
struct ChildLink {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4(void* target) = 0;

    uint64_t field_8;
    uint32_t offset;
};

PointerArray* BSTSingletonImplicit_QInstance(void* object);

void CombatBehaviorStaticBlackboard_dtor(void* object) {
    PointerArray* children = BSTSingletonImplicit_QInstance(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace f4m_1410dd990

// @f4 0x1410ddb50
// CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorEquipContext,CombatBehaviorContextBase> >::~CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorEquipContext   combatblackboard.inl:601
namespace f4m_1410ddb60 {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An object called through a virtual slot with its address inside the owner.
struct ChildLink {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4(void* target) = 0;

    uint64_t field_8;
    uint32_t offset;
};

PointerArray* BSTSingletonImplicit_QInstance(void* object);

void CombatStaticBlackboard_dtor(void* object) {
    PointerArray* children = BSTSingletonImplicit_QInstance(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace f4m_1410ddb60

// @f4 0x1410ddbb0
// CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorEquipContext,CombatBehaviorContextBase> >::~CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<Comb
namespace f4m_1410ddbc0 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void CombatStaticBlackboardMemberArray_dtor(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_1410ddbc0

// @f4 0x1410ddbf0
// CombatBehaviorEquipContext::~CombatBehaviorEquipContext
namespace f4m_1410ddc00 {
class CombatInventoryItem {
public:
    virtual ~CombatInventoryItem();
    virtual void DeleteThis();
    volatile long m_uiRefCount;

    long DecRefCount()
    {
        long lCount = _InterlockedDecrement(&m_uiRefCount);
        if (lCount == 0) {
            DeleteThis();
        }
        return lCount;
    }
};

struct BehaviorSink {
    virtual ~BehaviorSink();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Apply(void* apTarget);
    void* pUnk08;
    unsigned int uiOffset;
};

struct SingletonArray_1410dfad0 {
    BehaviorSink** m_pData;
    unsigned int m_uiCapacity;
    unsigned int m_uiPad;
    unsigned int m_uiSize;
};

SingletonArray_1410dfad0* GetSingletonArray_1410dfad0();

class CombatBehaviorEquipContext {
public:
    ~CombatBehaviorEquipContext();

    unsigned int uiSlot;
    CombatInventoryItem* spItem;
    bool bEquipped;
};

// src: PC_PDB_2019 0x1410ddc00
CombatBehaviorEquipContext::~CombatBehaviorEquipContext()
{
    if (spItem) {
        spItem->DecRefCount();
    }
    SingletonArray_1410dfad0* pArray = GetSingletonArray_1410dfad0();
    if (pArray->m_uiSize != 0) {
        for (unsigned int i = 0; i < pArray->m_uiSize; i++) {
            BehaviorSink* pSink = pArray->m_pData[i];
            pSink->Apply(&reinterpret_cast<unsigned char*>(this)[pSink->uiOffset]);
        }
    }
}
}   // namespace f4m_1410ddc00

// @f4 0x1410ddca0
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext,bool (__cdecl CombatBehaviorEquipContext::*)(void)const> > >::`scalar deleting destructor
namespace f4m_1410ddcb0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorEquipContext;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T> class CombatBehaviorTreeConditionalNode;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)() const>>>* object);  // CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)() const>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)() const>>>'s vtable, .?AV?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorEquipContext@@P81@EBA_NXZ@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)() const>>>* object, unsigned int flags)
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
}   // namespace f4m_1410ddcb0

// @f4 0x1410ddd00
// CombatBehaviorTreeCreateContextNode1<CombatBehaviorEquipContext,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorThread,unsigned int (__cdecl CombatBehaviorThread::*)(void)const> > >::`
namespace f4m_1410ddd10 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeCreateContextNode1_scalar_deleting_destructor(void* apArg1, int apArg2)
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
}   // namespace f4m_1410ddd10

// @f4 0x1410ddd60
// CombatBehaviorTreeCreateContextNode<CombatBehaviorEquipContext>::`scalar deleting destructor'
namespace f4m_1410ddd70 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorEquipContext;

template <class T> class CombatBehaviorTreeCreateContextNode;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeCreateContextNode<CombatBehaviorEquipContext>* object);  // CombatBehaviorTreeCreateContextNode<CombatBehaviorEquipContext>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeCreateContextNode<CombatBehaviorEquipContext>'s vtable, .?AV?$CombatBehaviorTreeCreateContextNode@VCombatBehaviorEquipContext@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeCreateContextNode<CombatBehaviorEquipContext>* object, unsigned int flags)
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
}   // namespace f4m_1410ddd70

// @f4 0x1410dddc0
// CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext,bool (__cdecl CombatBehaviorEquipContext::*)(void)> > >::`scalar deleting destructor
namespace f4m_1410dddd0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorEquipContext;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T> class CombatBehaviorTreeNodeEvaluateFunction;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)()>>>* object);  // CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)()>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)()>>>'s vtable, .?AV?$CombatBehaviorTreeNodeEvaluateFunction@V?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorEquipContext@@P81@EAA_NXZ@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)()>>>* object, unsigned int flags)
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
}   // namespace f4m_1410dddd0

// @f4 0x1410dde20
// CombatBehaviorTreeNodeObject2<CombatBehaviorSpawnParallel,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatInventory,unsigned int (__cdecl CombatInventory::*)(void)const> >,enum CombatBehaviorP
namespace f4m_1410dde30 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject2_scalar_deleting_destructor(void* apArg1, int apArg2)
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
}   // namespace f4m_1410dde30

// @f4 0x1410dde80
// CombatBehaviorTreeNodeObject<CombatBehaviorChildSelector<ValueChildSelector> >::`scalar deleting destructor'
namespace f4m_1410dde90 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class ValueChildSelector;

template <class T> class CombatBehaviorChildSelector;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorChildSelector<ValueChildSelector>>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorChildSelector<ValueChildSelector>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorChildSelector<ValueChildSelector>>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@V?$CombatBehaviorChildSelector@VValueChildSelector@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorChildSelector<ValueChildSelector>>* object, unsigned int flags)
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
}   // namespace f4m_1410dde90

// @f4 0x1410ddee0
// CombatBehaviorTreeNodeObject<CombatBehaviorDynamicConditionalNode>::`scalar deleting destructor'
namespace f4m_1410ddef0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorDynamicConditionalNode;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorDynamicConditionalNode>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorDynamicConditionalNode>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorDynamicConditionalNode>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorDynamicConditionalNode@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorDynamicConditionalNode>* object, unsigned int flags)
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
}   // namespace f4m_1410ddef0

// @f4 0x1410ddf40
// CombatBehaviorTreeNodeObject<CombatBehaviorEquipObject>::`scalar deleting destructor'
namespace f4m_1410ddf50 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorEquipObject;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorEquipObject>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorEquipObject>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorEquipObject>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorEquipObject@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorEquipObject>* object, unsigned int flags)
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
}   // namespace f4m_1410ddf50

// @f4 0x1410ddfa0
// CombatBehaviorTreeNodeObject<CombatBehaviorEquipRangedWeapon>::`scalar deleting destructor'
namespace f4m_1410ddfb0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorEquipRangedWeapon;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorEquipRangedWeapon>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorEquipRangedWeapon>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorEquipRangedWeapon>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorEquipRangedWeapon@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorEquipRangedWeapon>* object, unsigned int flags)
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
}   // namespace f4m_1410ddfb0

// @f4 0x1410de000
// CombatBehaviorTreeNodeObject<CombatBehaviorEquipSpell>::`scalar deleting destructor'
namespace f4m_1410de010 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorEquipSpell;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorEquipSpell>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorEquipSpell>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorEquipSpell>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorEquipSpell@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorEquipSpell>* object, unsigned int flags)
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
}   // namespace f4m_1410de010

// @f4 0x1410de060
// CombatBehaviorTreeNodeObject<CombatBehaviorPause>::`scalar deleting destructor'
namespace f4m_1410de070 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorPause;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorPause>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorPause>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorPause>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorPause@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorPause>* object, unsigned int flags)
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
}   // namespace f4m_1410de070

// @f4 0x1410de0c0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<ValueChildSelector> >::`scalar deleting destructor'
namespace f4m_1410de0d0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class ValueChildSelector;

template <class T> class CombatBehaviorChildSelector;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<ValueChildSelector>>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<ValueChildSelector>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<ValueChildSelector>>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@V?$CombatBehaviorChildSelector@VValueChildSelector@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<ValueChildSelector>>* object, unsigned int flags)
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
}   // namespace f4m_1410de0d0

// @f4 0x1410de120
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorDynamicConditionalNode>::`scalar deleting destructor'
namespace f4m_1410de130 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorDynamicConditionalNode;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorDynamicConditionalNode>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorDynamicConditionalNode>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorDynamicConditionalNode>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorDynamicConditionalNode@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorDynamicConditionalNode>* object, unsigned int flags)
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
}   // namespace f4m_1410de130

// @f4 0x1410de180
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipObject>::`scalar deleting destructor'
namespace f4m_1410de190 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorEquipObject;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipObject>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipObject>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipObject>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorEquipObject@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipObject>* object, unsigned int flags)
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
}   // namespace f4m_1410de190

// @f4 0x1410de1e0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipRangedWeapon>::`scalar deleting destructor'
namespace f4m_1410de1f0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorEquipRangedWeapon;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipRangedWeapon>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipRangedWeapon>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipRangedWeapon>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorEquipRangedWeapon@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipRangedWeapon>* object, unsigned int flags)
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
}   // namespace f4m_1410de1f0

// @f4 0x1410de240
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipSpell>::`scalar deleting destructor'
namespace f4m_1410de250 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorEquipSpell;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipSpell>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipSpell>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipSpell>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorEquipSpell@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipSpell>* object, unsigned int flags)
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
}   // namespace f4m_1410de250

// @f4 0x1410de2a0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorPause>::`scalar deleting destructor'
namespace f4m_1410de2b0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorPause;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorPause>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorPause>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorPause>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorPause@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorPause>* object, unsigned int flags)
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
}   // namespace f4m_1410de2b0

// @f4 0x1410de300
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpawnParallel>::`scalar deleting destructor'
namespace f4m_1410de310 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorSpawnParallel;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpawnParallel>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpawnParallel>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpawnParallel>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorSpawnParallel@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpawnParallel>* object, unsigned int flags)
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
}   // namespace f4m_1410de310

// @f4 0x1410de360
// CombatBehaviorTreeValueNodeT<unsigned int,CombatBehaviorExpression<CombatBehaviorFunc1<enum COMBAT_WEAPON_TYPE (__cdecl*)(CombatInventoryItem const *),CombatBehaviorExpression<CombatBehaviorMemberFunc
namespace f4m_1410de370 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

enum COMBAT_WEAPON_TYPE : int;

class CombatBehaviorEquipContext;

class CombatInventoryItem;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorFunc1;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T0, class T1> class CombatBehaviorTreeValueNodeT;

template <class T> class NiPointer;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorFunc1<COMBAT_WEAPON_TYPE (*)(const CombatInventoryItem*), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*)() const>>>>>* object);  // CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorFunc1<COMBAT_WEAPON_TYPE (*)(const CombatInventoryItem*), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*)() const>>>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorFunc1<COMBAT_WEAPON_TYPE (*)(const CombatInventoryItem*), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*)() const>>>>>'s vtable, .?AV?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorFunc1@P6A?AW4COMBAT_WEAPON_TYPE@@PEBVCombatInventoryItem@@@ZV?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorEquipContext@@P81@EBAAEBV?$NiPointer@VCombatInventoryItem@@@@XZ@@@@@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorFunc1<COMBAT_WEAPON_TYPE (*)(const CombatInventoryItem*), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*)() const>>>>>* object, unsigned int flags)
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
}   // namespace f4m_1410de370

// @f4 0x1410de3c0
// CombatBehaviorTreeValueNodeT<unsigned int,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext,enum CombatInventoryItem::TYPE (__cdecl CombatBehaviorEquipContext::*)(void)const
namespace f4m_1410de3d0 {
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
}   // namespace f4m_1410de3d0

// @f4 0x1410de420
// CombatBehaviorTreeValueNodeT<unsigned int,CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext,bool (__cdecl CombatBehaviorEquipContext::*)(void)>
namespace f4m_1410de430 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorEquipContext;

struct OpNot;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T0, class T1> class CombatBehaviorTreeValueNodeT;

template <class T0, class T1> class CombatBehaviorUnaryExpression;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)()>, OpNot>>>* object);  // CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)()>, OpNot>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)()>, OpNot>>>'s vtable, .?AV?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorUnaryExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorEquipContext@@P81@EAA_NXZ@@UOpNot@@@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)()>, OpNot>>>* object, unsigned int flags)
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
}   // namespace f4m_1410de430

// @f4 0x1410de480
// CombatBehaviorTreeValueNodeT<unsigned int,enum COMBAT_WEAPON_TYPE>::`scalar deleting destructor'
namespace f4m_1410de490 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

enum COMBAT_WEAPON_TYPE : int;

template <class T0, class T1> class CombatBehaviorTreeValueNodeT;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeValueNodeT<unsigned int, COMBAT_WEAPON_TYPE>* object);  // CombatBehaviorTreeValueNodeT<unsigned int, COMBAT_WEAPON_TYPE>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeValueNodeT<unsigned int, COMBAT_WEAPON_TYPE>'s vtable, .?AV?$CombatBehaviorTreeValueNodeT@IW4COMBAT_WEAPON_TYPE@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeValueNodeT<unsigned int, COMBAT_WEAPON_TYPE>* object, unsigned int flags)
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
}   // namespace f4m_1410de490

// @f4 0x1410de4e0
// CombatBehaviorTreeValueNodeT<unsigned int,enum CombatInventoryItem::TYPE>::`scalar deleting destructor'
namespace f4m_1410de4f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeValueNodeT_scalar_deleting_destructor_2(void* apArg1, int apArg2)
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
}   // namespace f4m_1410de4f0

// @f4 0x1410de540
// CombatBehaviorDynamicConditionalNode::`scalar deleting destructor'
namespace f4m_1410de550 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorDynamicConditionalNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorDynamicConditionalNode_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    CombatBehaviorDynamicConditionalNode_dtor(apArg1, apArg2);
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
}   // namespace f4m_1410de550

// @f4 0x1410de5a0
// CombatBehaviorEquipContext::`scalar deleting destructor'
namespace f4m_1410de5b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorEquipContext_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorEquipContext_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    CombatBehaviorEquipContext_dtor(apArg1, apArg2);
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
}   // namespace f4m_1410de5b0

// @f4 0x1410de600
// CombatBehaviorSpawnParallel::`scalar deleting destructor'
namespace f4m_1410de610 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorParallel_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorSpawnParallel_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    CombatBehaviorParallel_dtor(apArg1, apArg2);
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
}   // namespace f4m_1410de610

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

// @f4 0x1410de6d0
// CombatBehaviorTreeCreateContextNode<CombatBehaviorEquipContext>::Abort   combatbehaviortreenode.inl:287
namespace f4m_1410de6e0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1410de6e0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorContext_Abort(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1410de6e0 {
    void CombatBehaviorTreeCreateContextNode_Abort(BehaviorThread1410de6e0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1410de6e0::CombatBehaviorTreeCreateContextNode_Abort(BehaviorThread1410de6e0* thread)
{
    CombatBehaviorContext_Abort(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1410de6e0

// @f4 0x1410de6e0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<ValueChildSelector> >::Abort   combatbehaviortreenode.inl:48
namespace f4m_1410de6f0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class ValueChildSelector;

template <class T> class CombatBehaviorChildSelector;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<ValueChildSelector>>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<ValueChildSelector>>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_1410de6f0

// @f4 0x1410de710
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorDynamicConditionalNode>::Abort   combatbehaviortreenode.inl:48
namespace f4m_1410de720 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1410de720 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorDynamicConditionalNode_Abort(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1410de720 {
    void CombatBehaviorTreeNodeObjectBase_Abort(BehaviorThread1410de720* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1410de720::CombatBehaviorTreeNodeObjectBase_Abort(BehaviorThread1410de720* thread)
{
    CombatBehaviorDynamicConditionalNode_Abort(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1410de720

// @f4 0x1410de720
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipObject>::Abort   combatbehaviortreenode.inl:48
namespace f4m_1410de730 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorEquipObject;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipObject>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipObject>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_1410de730

// @f4 0x1410de750
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipRangedWeapon>::Abort   combatbehaviortreenode.inl:48
namespace f4m_1410de760 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorEquipRangedWeapon;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipRangedWeapon>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipRangedWeapon>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_1410de760

// @f4 0x1410de780
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipSpell>::Abort   combatbehaviortreenode.inl:48
namespace f4m_1410de790 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorEquipSpell;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipSpell>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipSpell>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_1410de790

// @f4 0x1410de7b0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorPause>::Abort   combatbehaviortreenode.inl:48
namespace f4m_1410de7c0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorPause;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorPause>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorPause>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_1410de7c0

// @f4 0x1410de7e0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpawnParallel>::Abort   combatbehaviortreenode.inl:48
namespace f4m_1410de7f0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1410de7f0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorParallel_Abort(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1410de7f0 {
    void CombatBehaviorTreeNodeObjectBase_Abort_2(BehaviorThread1410de7f0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1410de7f0::CombatBehaviorTreeNodeObjectBase_Abort_2(BehaviorThread1410de7f0* thread)
{
    CombatBehaviorParallel_Abort(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1410de7f0

// @f4 0x1410de7f0
// CombatBehaviorStaticBlackboardBase<CombatBehaviorEquipContext,CombatBehaviorContextBase>::AllocateBuffer   combatblackboard.inl:697
namespace f4m_1410de800 {
struct Obj {
    char m_pad_0[0x18];
    char m_arr[1];
};

extern "C" void memset_f(void*, int, int);
void CombatBehaviorStaticBlackboardBase_AllocateBuffer(Obj* self, int a) { memset_f(self->m_arr, 0, a); }
}   // namespace f4m_1410de800

// @f4 0x1410de800
// CombatBehaviorStaticBlackboardBase<CombatBehaviorEquipContext,CombatBehaviorContextBase>::DeallocateBuffer   combatblackboard.inl:706
namespace f4m_1410de810 {
// Does nothing (an empty override or callback).
void CombatBehaviorStaticBlackboardBase_DeallocateBuffer()
{
}
}   // namespace f4m_1410de810

// @f4 0x1410de810
// CombatBehaviorChildSelector<ValueChildSelector>::Enter   combatbehaviorflowcontrol.inl:29
namespace f4m_1410de820 {
// Per-thread context whose name table lives at +0x138.
struct ThreadContext1410de820 {
    uint8_t unknown000[0x138];
    void* nameTable;
};

extern __declspec(thread) ThreadContext1410de820* CombatBehaviorController_pCurrentThread; // current thread's context

int ValueChildSelector_SelectChild(const char* name, void* table, int length);
void CombatBehaviorThread_Descend(ThreadContext1410de820* context, int index);
void CombatBehaviorThread_SetFailed(ThreadContext1410de820* context, bool flag);
void CombatBehaviorThread_Ascend(ThreadContext1410de820* context);

// Looks up the name (skipping its one-character prefix) in the current context's table and selects it; an unknown
// name falls back to the default entry.
void CombatBehaviorChildSelector_Enter(const char* prefixedName)
{
    void* table = CombatBehaviorController_pCurrentThread->nameTable;
    int index = ValueChildSelector_SelectChild(prefixedName + 1, table, -1);
    if (index != -1) {
        CombatBehaviorThread_Descend(CombatBehaviorController_pCurrentThread, index);
        return;
    }
    CombatBehaviorThread_SetFailed(CombatBehaviorController_pCurrentThread, true);
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_1410de820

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

// @f4 0x1410deb40
// CombatBehaviorTreeNodeObject<CombatBehaviorChildSelector<ValueChildSelector> >::Enter   combatbehaviortreenode.inl:95
namespace f4m_1410deb50 {
// src: PDB 1.10.155
struct CombatBehaviorStack
{
    unsigned char* pBuffer;     // 0x00
    unsigned int uiBufferSize;  // 0x08
    unsigned int uiSize;        // 0x0c
};

// src: PDB 1.10.155
struct CombatBehaviorThread
{
    CombatBehaviorStack Stack;          // 0x000
    char pad010[0x110];                 // 0x010 - stack frame array
    unsigned int uiStackPosition;       // 0x120
    char pad124[0x14];                  // 0x124
    void* pCurrentNode;                 // 0x138
};

// The current combat behavior thread.  // src: PDB 1.10.155
extern __declspec(thread) struct CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// CheckBuffer (src: PDB 1.10.155)
extern "C" void __fastcall CombatBehaviorStack_CheckBuffer(CombatBehaviorStack* stack, unsigned int newSize);

// IndexChildSelector::SelectChild (src: PDB 1.10.155)
extern "C" int __fastcall ValueChildSelector_SelectChild(void* selector, void* currentNode, unsigned int index);

// CombatBehaviorThread::SetFailed (src: PDB 1.10.155)
extern "C" void __fastcall CombatBehaviorThread_SetFailed(CombatBehaviorThread* thread, bool failed);

// CombatBehaviorThread::Ascend (src: PDB 1.10.155)
extern "C" void __fastcall CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// CombatBehaviorThread::Descend (src: PDB 1.10.155)
extern "C" void __fastcall CombatBehaviorThread_Descend(CombatBehaviorThread* thread, int childIndex);

// CombatBehaviorTreeNodeObject<CombatBehaviorChildSelector<IndexChildSelector> >::Enter
// src: PDB 1.10.155 - RTTI virtual slot 2
void __fastcall CombatBehaviorTreeNodeObject_Enter(void* /*this*/, CombatBehaviorThread* apThread)
{
    unsigned int newSize = apThread->Stack.uiSize + 4;
    CombatBehaviorStack_CheckBuffer(&apThread->Stack, newSize);
    apThread->Stack.uiSize = newSize;

    const unsigned int& stackPosition = apThread->uiStackPosition;
    unsigned __int64 stackAddress = (unsigned __int64)apThread->Stack.pBuffer + stackPosition;
    CombatBehaviorThread* nodeThread = CombatBehaviorController_pCurrentThread;
    void* currentNode = nodeThread->pCurrentNode;
    unsigned int childIndex = ValueChildSelector_SelectChild((void*)(stackAddress + 1), currentNode, 0xFFFFFFFFu);

    if (childIndex != -1)
    {
        CombatBehaviorThread_Descend(CombatBehaviorController_pCurrentThread, childIndex);
    }
    else
    {
        CombatBehaviorThread_SetFailed(CombatBehaviorController_pCurrentThread, true);
        CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
    }
}
}   // namespace f4m_1410deb50

// @f4 0x1410debd0
// CombatBehaviorTreeNodeObject<CombatBehaviorDynamicConditionalNode>::Enter   combatbehaviortreenode.inl:95
namespace f4m_1410debe0 {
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
void CombatBehaviorDynamicConditionalNode_ctor(unsigned __int64, float);
void CombatBehaviorDynamicConditionalNode_Enter(unsigned __int64);

void CombatBehaviorTreeNodeObject_Enter_2(void*, Arg1* apArg1)
{
	unsigned int v0 = apArg1->uc + 0x10;
	CombatBehaviorStack_CheckBuffer(apArg1, v0);
	unsigned int v1 = apArg1->uc;
	apArg1->uc = v0;
	unsigned __int64 v2 = (unsigned __int64)v1 + apArg1->u0;
	if ((v2))
	{
	CombatBehaviorDynamicConditionalNode_ctor(v2, 0.0f);
	}
	CombatBehaviorDynamicConditionalNode_Enter((unsigned __int64)apArg1->u120 + apArg1->u0);
}
}   // namespace f4m_1410debe0

// @f4 0x1410dec20
// CombatBehaviorTreeNodeObject<CombatBehaviorEquipObject>::Enter   combatbehaviortreenode.inl:95
namespace f4m_1410dec30 {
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

// class key unknown (no RTTI)
class CombatBehaviorEquipObject {
public:
    // The data it keeps on the behavior stack (4 bytes).  src: reasoned
    struct Context {
    };

    // CombatBehaviorEquipObject::Enter  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorEquipObject_Enter();
};

// A behavior tree node that runs a T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(CombatBehaviorThread* thread);
};

// Pushes T's data and enters the current T.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorEquipObject>::Enter(CombatBehaviorThread* thread)
{
    thread->stack.Allocate<CombatBehaviorEquipObject::Context>();
    thread->GetObject<CombatBehaviorEquipObject>()->CombatBehaviorEquipObject_Enter();
}
}   // namespace f4m_1410dec30

// @f4 0x1410dec60
// CombatBehaviorTreeNodeObject<CombatBehaviorEquipRangedWeapon>::Enter   combatbehaviortreenode.inl:95
namespace f4m_1410dec70 {
// src: reasoned layout from this function: the behavior stack (byte data, capacity, used size; the frame offset at +0x120;
// both volatile: the size is stored before the frame offset is read)
struct GrowStack4 {
    uint8_t* data;        // 00
    uint32_t capacity;    // 08
    volatile uint32_t size;    // 0C
    uint8_t unk10[0x110];
    volatile uint32_t frame;   // 120
};

void CombatBehaviorStack_CheckBuffer(GrowStack4* stack, uint32_t size);   // makes room for the new size
void CombatBehaviorEquipRangedWeapon_Enter(void* frame);                        // works on the current frame

// src: the function's name is not known. Grows the stack by a 4-byte element, then runs CombatBehaviorEquipRangedWeapon_Enter on the current
// frame.
void CombatBehaviorTreeNodeObject_Enter_3(void* owner, GrowStack4* stack)
{
    uint32_t size = stack->size + 4;
    CombatBehaviorStack_CheckBuffer(stack, size);
    stack->size = size;
    CombatBehaviorEquipRangedWeapon_Enter(stack->data + stack->frame);
}
}   // namespace f4m_1410dec70

// @f4 0x1410deca0
// CombatBehaviorTreeNodeObject<CombatBehaviorEquipSpell>::Enter   combatbehaviortreenode.inl:95
namespace f4m_1410decb0 {
// The growing byte buffer.  src: reasoned name
struct ByteBuffer {
    void* data;          // +0x00
    char pad08[0x04];
    uint32_t size;       // +0x0c
    char pad10[0x110];
    uint32_t offset;     // +0x120
};

extern "C" void CombatBehaviorStack_CheckBuffer(ByteBuffer* self, uint32_t size);
extern "C" void CombatBehaviorEquipSpell_Enter(void* cursor);

// Appends the four reserved bytes and moves the cursor past them.
void CombatBehaviorTreeNodeObject_Enter_4(void* unused, ByteBuffer* self)
{
    uint32_t& current = self->size;
    uint32_t size = current + 4;

    CombatBehaviorStack_CheckBuffer(self, size);
    current = size;

    CombatBehaviorEquipSpell_Enter((char*)self->data + self->offset);
}
}   // namespace f4m_1410decb0

// @f4 0x1410dece0
// CombatBehaviorTreeNodeObject<CombatBehaviorPause>::Enter   combatbehaviortreenode.inl:95
namespace f4m_1410decf0 {
// src: reasoned layout from this function: the behavior stack (byte data, capacity, used size; the frame offset at +0x120;
// both volatile: the size is stored before the frame offset is read)
struct GrowStack4 {
    uint8_t* data;        // 00
    uint32_t capacity;    // 08
    volatile uint32_t size;    // 0C
    uint8_t unk10[0x110];
    volatile uint32_t frame;   // 120
};

void CombatBehaviorStack_CheckBuffer(GrowStack4* stack, uint32_t size);   // makes room for the new size
void CombatBehaviorPause_Enter(void* frame);                        // works on the current frame

// src: the function's name is not known. Grows the stack by a 4-byte element, then runs CombatBehaviorPause_Enter on the current
// frame.
void CombatBehaviorTreeNodeObject_Enter_5(void* owner, GrowStack4* stack)
{
    uint32_t size = stack->size + 4;
    CombatBehaviorStack_CheckBuffer(stack, size);
    stack->size = size;
    CombatBehaviorPause_Enter(stack->data + stack->frame);
}
}   // namespace f4m_1410decf0

// @f4 0x1410ded20
// CombatBehaviorTreeCreateContextNode<CombatBehaviorEquipContext>::EnterContext   combatbehaviortreenode.inl:332
namespace f4m_1410ded30 {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        // The object, or none when the pointer has no stack.  src: reasoned
        template <class T>
        T* Get() const { return stack ? reinterpret_cast<T*>(stack->buffer + offset) : 0; }

        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    // Puts a copy of value on top of the stack.  src: reasoned
    template <class T>
    void Push(const T& value)
    {
        uint32_t newSize = size + sizeof(T);
        CombatBehaviorStack_CheckBuffer(newSize);
        T* slot = reinterpret_cast<T*>(buffer + size);
        size = newSize;
        *slot = value;
    }

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend(uint32_t child);

    CombatBehaviorStack stack;
    uint8_t pad010[0x108];
    uint32_t lastObjectOffset;  // src: reasoned (the new context is the object at this offset minus one)
    uint8_t pad11c[0xC];
    CombatBehaviorStack::ObjectPtr context;
    void* activeNode;  // src: reasoned (compared before and after the context's Enter)
    uint8_t pad140[0x8];
    uint32_t state;  // src: reasoned (1: do not descend)
};

// The context CombatBehaviorEquipContext behaviors run in.  src: RTTI
class CombatBehaviorEquipContext {
public:
    // Nothing to do here for this context.  src: reasoned
    void Enter() {}
    // Nothing to do here for this context.  src: reasoned
    void Update() {}
};

// A tree node that makes a new context for its children.  src: RTTI
template <class Context>
class CombatBehaviorTreeCreateContextNode {
public:
    void EnterContext(CombatBehaviorThread* thread, CombatBehaviorStack::ObjectPtr object);
};

// Saves the thread's context and makes the newest stack object the context. The context starts; unless that changed
// the thread's node, it updates once and the thread enters the first child.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorEquipContext>::EnterContext(CombatBehaviorThread* thread, CombatBehaviorStack::ObjectPtr object)
{
    thread->stack.Push(thread->context);
    CombatBehaviorStack::ObjectPtr newContext = { &thread->stack, thread->lastObjectOffset - 1 };
    thread->context = newContext;
    void* node = thread->activeNode;
    CombatBehaviorEquipContext* context = object.Get<CombatBehaviorEquipContext>();
    context->Enter();
    if (node == thread->activeNode) {
        context->Update();
        if (thread->state != 1) {
            thread->CombatBehaviorThread_Descend(0);
        }
    }
}
}   // namespace f4m_1410ded30

// @f4 0x1410dedb0
// CombatBehaviorTreeCreateContextNode<CombatBehaviorEquipContext>::Exit   combatbehaviortreenode.inl:297
namespace f4m_1410dedc0 {
class CombatBehaviorContextBase;
template <class T, class Base> class CombatBehaviorStaticBlackboardBase;
template <class T> class CombatStaticBlackboardMemberArray;

class CombatBehaviorEquipContext
{
public:
    ~CombatBehaviorEquipContext();
};

template <class T>
class CombatStaticBlackboardMemberArray
{
public:
    char pad00[0x18];
    uint32_t uiSize;            // 0x18
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

class CombatBehaviorStack
{
public:
    template <class T>
    void Pop(T& arValue)
    {
        const T* p = (const T*)(pBuffer + (uint32_t)(uiSize - sizeof(T)));
        arValue = *p;
        uiSize -= sizeof(T);
    }

    template <class T>
    void Deallocate()
    {
        uint32_t size = ((BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<T, CombatBehaviorContextBase> > >::QInstance().uiSize + 3) & ~3u) + 0x18;
        ((T*)(pBuffer + (uiSize - size)))->~T();
        uiSize -= (size + 3) & ~3u;
    }

    unsigned char* pBuffer;     // 0x00
    uint32_t uiBufferSize;      // 0x08
    uint32_t uiSize;            // 0x0c
};

class CombatBehaviorThread
{
public:
    class ObjectPtr
    {
    public:
        CombatBehaviorThread* pThread;  // 0x00
        uint32_t uiFrame;               // 0x08
    };

    CombatBehaviorStack Stack;          // 0x000
    char pad010[0x128 - 0x10];
    ObjectPtr ContextPtr;               // 0x128
};

class CombatBehaviorTreeCreateContextNodeBase
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    char pad08[0x28 - 0x8];
};

template <class Context>
class CombatBehaviorTreeCreateContextNode : public CombatBehaviorTreeCreateContextNodeBase
{
public:
    virtual void Exit(CombatBehaviorThread* apThread) const;
};

// src: PC_PDB_2019 0x1410dedc0
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorEquipContext>::Exit(CombatBehaviorThread* apThread) const
{
    CombatBehaviorThread::ObjectPtr contextPtr;
    apThread->Stack.Pop(contextPtr);
    apThread->Stack.Deallocate<CombatBehaviorEquipContext>();
    apThread->ContextPtr = contextPtr;
}
}   // namespace f4m_1410dedc0

// @f4 0x1410dee30
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<ValueChildSelector> >::Exit   combatbehaviortreenode.inl:25
namespace f4m_1410dee40 {
// The child block a combat behavior tree node adjusts: element pointer,
// capacity and the signed child count at +0x0C.
struct CombatBehaviorNodeChildBlock
{
    void* children;
    uint32_t capacity;
    int32_t childCount;
};

// Virtual slot 3 of the node object base.  src: RTTI
class CombatBehaviorTreeNodeObjectBase
{
public:
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void CombatBehaviorTreeNodeObjectBase_Exit(CombatBehaviorNodeChildBlock* block);
};

// Shrinks the child count of the block it is given by four.
void CombatBehaviorTreeNodeObjectBase::CombatBehaviorTreeNodeObjectBase_Exit(CombatBehaviorNodeChildBlock* block)
{
    block->childCount -= 4;
}
}   // namespace f4m_1410dee40

// @f4 0x1410dee40
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorDynamicConditionalNode>::Exit   combatbehaviortreenode.inl:25
namespace f4m_1410dee50 {
extern "C" {
    void CombatBehaviorDynamicConditionalNode_dtor(void* param);
}

struct TargetObject {
    void* vtable;
    uint32_t unk_field_1;
    uint32_t unk_field_0x0c;
};

void CombatBehaviorTreeNodeObjectBase_Exit_2(TargetObject* self, TargetObject* param) {
    uint32_t val = param->unk_field_0x0c;
    val -= 0x10;
    
    void* base = param->vtable;
    void* target_ptr = (uint8_t*)base + val;
    
    CombatBehaviorDynamicConditionalNode_dtor(target_ptr);
    
    param->unk_field_0x0c -= 0x10;
}
}   // namespace f4m_1410dee50

// @f4 0x1410dee70
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipObject>::Exit   combatbehaviortreenode.inl:25
namespace f4m_1410dee80 {
// Slot 3 of a behavior tree node's virtual table (RTTI): decreases the
// signed 32-bit value at +0x0C of the node it is given by 4.
void CombatBehaviorTreeNodeObjectBase_Exit_3(void* behavior, void* node)
{
    int* counter = static_cast<int*>(node);
    counter[3] += -4;
}
}   // namespace f4m_1410dee80

// @f4 0x1410dee80
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipRangedWeapon>::Exit   combatbehaviortreenode.inl:25
namespace f4m_1410dee90 {
// Virtual function slot 3 of CombatBehaviorTreeNodeObjectBase (RTTI):
// decrements the signed child counter at +0x0C of the node it is given by 4.
// src: RTTI

class CombatBehaviorTreeNodeObjectBase
{
public:
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void CombatBehaviorTreeNodeObjectBase_Exit_4(void* node);
};

void CombatBehaviorTreeNodeObjectBase::CombatBehaviorTreeNodeObjectBase_Exit_4(void* node)
{
    int* counter = static_cast<int*>(node);
    counter[3] += -4;
}
}   // namespace f4m_1410dee90

// @f4 0x1410dee90
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipSpell>::Exit   combatbehaviortreenode.inl:25
namespace f4m_1410deea0 {
class CombatBehaviorEquipSpell;

// Node state block the node object operates on.
struct CombatBehaviorNodeState {
    int32_t unk00;
    int32_t unk04;
    int32_t unk08;
    int32_t unk0C;
};

// src: RTTI vftable ?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorEquipSpell
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    virtual void CombatBehaviorTreeNodeObjectBase_Exit_5(CombatBehaviorNodeState* state);
};

template class CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipSpell>;

// Virtual slot 3: drop the pending count at 0x0C by four.
template <class T>
void CombatBehaviorTreeNodeObjectBase<T>::CombatBehaviorTreeNodeObjectBase_Exit_5(CombatBehaviorNodeState* state) {
    state->unk0C -= 4;
}
}   // namespace f4m_1410deea0

// @f4 0x1410deea0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorPause>::Exit   combatbehaviortreenode.inl:25
namespace f4m_1410deeb0 {
// Virtual function slot 3 of CombatBehaviorTreeNodeObjectBase (RTTI):
// subtracts 4 from the signed count at +0x0C of the node it is given.
// src: RTTI

class CombatBehaviorTreeNodeObjectBase
{
public:
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void CombatBehaviorTreeNodeObjectBase_Exit_6(void* node);
};

void CombatBehaviorTreeNodeObjectBase::CombatBehaviorTreeNodeObjectBase_Exit_6(void* node)
{
    int* counter = static_cast<int*>(node);
    counter[3] += -4;
}
}   // namespace f4m_1410deeb0

// @f4 0x1410deeb0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpawnParallel>::Exit   combatbehaviortreenode.inl:25
namespace f4m_1410deec0 {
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
class CombatBehaviorSpawnParallel {
public:
    // The data it keeps on the behavior stack (40 bytes).  src: reasoned
    struct Context {
        // CombatBehaviorParallel::~CombatBehaviorParallel  // src: modding community (Buffout 4 PDB)
        void CombatBehaviorParallel_dtor();

        uint8_t pad00[0x28];
    };
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void Exit(CombatBehaviorThread* thread);
};

// Leaves the current T and pops its data.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpawnParallel>::Exit(CombatBehaviorThread* thread)
{
    CombatBehaviorStack& stack = thread->stack;
    const uint32_t popped = (sizeof(CombatBehaviorSpawnParallel::Context) + 3) & ~3u;
    CombatBehaviorSpawnParallel::Context* context = reinterpret_cast<CombatBehaviorSpawnParallel::Context*>(stack.buffer + (stack.size - popped));
    context->CombatBehaviorParallel_dtor();
    stack.size -= popped;
}
}   // namespace f4m_1410deec0

// @f4 0x1410deee0
// CombatBehaviorContext<CombatBehaviorEquipContext>::Fail   combatbehaviorcontext.inl:35
namespace f4m_1410deef0 {
struct ScrapStackEntry_1410deef0
{
    void* data;            // 00
    unsigned int offset;   // 08
    unsigned int pad0C;    // 0C
};

struct ScrapStackEntryArray_1410deef0
{
    unsigned int capacity;        // 00, high bit set while the entries are stored locally
    unsigned int pad04;           // 04
    union
    {
        ScrapStackEntry_1410deef0* heap;
        ScrapStackEntry_1410deef0 local[16];
    } storage;                    // 08
    unsigned int size;            // 108

    ScrapStackEntry_1410deef0* GetData() { return (capacity & 0x80000000) ? storage.local : storage.heap; }
    ScrapStackEntry_1410deef0& operator[](unsigned int i) { return GetData()[i]; }
};

struct ScrapStack_1410deef0
{
    char* base;                   // 000
    unsigned long long unk08;     // 008
    ScrapStackEntryArray_1410deef0 entries; // 010
};

__declspec(thread) extern ScrapStack_1410deef0* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_SetFailed(ScrapStack_1410deef0* stack, bool flag);
void CombatBehaviorThread_Ascend(ScrapStack_1410deef0* stack);
void CombatBehaviorThread_Abort(ScrapStack_1410deef0* stack);

void CombatBehaviorContext_Fail(void* address)
{
    ScrapStack_1410deef0* stack = CombatBehaviorController_pCurrentThread;
    unsigned int index = stack->entries.size - 1;
    if (stack->base + stack->entries[index].offset == address)
    {
        CombatBehaviorThread_SetFailed(stack, true);
        CombatBehaviorThread_Ascend(stack);
    }
    else
    {
        CombatBehaviorThread_Abort(stack);
    }
}
}   // namespace f4m_1410deef0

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

// @f4 0x1410defc0
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext,bool (__cdecl CombatBehaviorEquipContext::*)(void)const> > >::GetClassType   combatbehaviortreenode.h:231
namespace f4m_1410defd0 {
extern int DAT_145ad8d48;
extern unsigned char DAT_145ad8d40[];
void BSFixedString_ctor_2(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type();

void* CombatBehaviorTreeConditionalNode_GetClassType()
{
    if ((DAT_145ad8d48 & 1) == 0)
    {
        DAT_145ad8d48 = DAT_145ad8d48 | 1;
        BSFixedString_ctor_2(DAT_145ad8d40, "CombatBehaviorTreeConditionalNode");
        atexit_f(GetClassType_2_destroy_type);
    }
    return DAT_145ad8d40;
}
}   // namespace f4m_1410defd0

// @f4 0x1410df020
// CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext,bool (__cdecl CombatBehaviorEquipContext::*)(void)> > >::GetClassType   combatbehaviortreenode.h:199
namespace f4m_1410df030 {
extern int DAT_145ad8d28;
extern unsigned char DAT_145ad8d20[];
void BSFixedString_ctor_2(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_2();

void* CombatBehaviorTreeNodeEvaluateFunction_GetClassType()
{
    if ((DAT_145ad8d28 & 1) == 0)
    {
        DAT_145ad8d28 = DAT_145ad8d28 | 1;
        BSFixedString_ctor_2(DAT_145ad8d20, "CombatBehaviorTreeNodeEvaluateFunction");
        atexit_f(GetClassType_2_destroy_type_2);
    }
    return DAT_145ad8d20;
}
}   // namespace f4m_1410df030

// @f4 0x1410df080
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<ValueChildSelector> >::GetClassType   combatbehaviortreenode.h:92
namespace f4m_1410df090 {
// CombatBehaviorTreeNodeObjectBase_GetClassType: returns the type name string "CombatBehaviorTreeNodeObject", building the
// shared string on first use and scheduling its release at exit.

extern uint32_t DAT_145ad8ce8;
extern BSFixedString DAT_145ad8ce0;

BSFixedString* BSFixedString_ctor_2(BSFixedString* a_string, const char* a_text);
void GetClassType_2_destroy_type_3();
int atexit_f(void (*a_function)());

const BSFixedString* CombatBehaviorTreeNodeObjectBase_GetClassType()
{
    if (!(DAT_145ad8ce8 & 1)) {
        DAT_145ad8ce8 |= 1;
        BSFixedString_ctor_2(&DAT_145ad8ce0, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_3);
    }
    return &DAT_145ad8ce0;
}
}   // namespace f4m_1410df090

// @f4 0x1410df0e0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorDynamicConditionalNode>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_1410df0f0 {
extern int DAT_145ad8cd8;
extern unsigned char DAT_145ad8cd0[];
void BSFixedString_ctor_2(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_4();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_2()
{
    if ((DAT_145ad8cd8 & 1) == 0)
    {
        DAT_145ad8cd8 = DAT_145ad8cd8 | 1;
        BSFixedString_ctor_2(DAT_145ad8cd0, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_4);
    }
    return DAT_145ad8cd0;
}
}   // namespace f4m_1410df0f0

// @f4 0x1410df140
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipObject>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_1410df150 {
extern int DAT_145ad8cf8;
extern unsigned char DAT_145ad8cf0[];
void BSFixedString_ctor_2(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_5();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_3()
{
    if ((DAT_145ad8cf8 & 1) == 0)
    {
        DAT_145ad8cf8 = DAT_145ad8cf8 | 1;
        BSFixedString_ctor_2(DAT_145ad8cf0, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_5);
    }
    return DAT_145ad8cf0;
}
}   // namespace f4m_1410df150

// @f4 0x1410df1a0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipRangedWeapon>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_1410df1b0 {
extern int DAT_145ad8d08;
extern unsigned char DAT_145ad8d00[];
void BSFixedString_ctor_2(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_6();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_4()
{
    if ((DAT_145ad8d08 & 1) == 0)
    {
        DAT_145ad8d08 = DAT_145ad8d08 | 1;
        BSFixedString_ctor_2(DAT_145ad8d00, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_6);
    }
    return DAT_145ad8d00;
}
}   // namespace f4m_1410df1b0

// @f4 0x1410df200
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipSpell>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_1410df210 {
extern int DAT_145ad8d18;
extern unsigned char DAT_145ad8d10[];
void BSFixedString_ctor_2(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_7();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_5()
{
    if ((DAT_145ad8d18 & 1) == 0)
    {
        DAT_145ad8d18 = DAT_145ad8d18 | 1;
        BSFixedString_ctor_2(DAT_145ad8d10, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_7);
    }
    return DAT_145ad8d10;
}
}   // namespace f4m_1410df210

// @f4 0x1410df260
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorPause>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_1410df270 {
extern int DAT_145ad8d38;
extern unsigned char DAT_145ad8d30[];
void BSFixedString_ctor_2(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_8();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_6()
{
    if ((DAT_145ad8d38 & 1) == 0)
    {
        DAT_145ad8d38 = DAT_145ad8d38 | 1;
        BSFixedString_ctor_2(DAT_145ad8d30, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_8);
    }
    return DAT_145ad8d30;
}
}   // namespace f4m_1410df270

// @f4 0x1410df2c0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpawnParallel>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_1410df2d0 {
extern int DAT_145ad8cc8;
extern unsigned char DAT_145ad8cc0[];
void BSFixedString_ctor_2(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_9();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_7()
{
    if ((DAT_145ad8cc8 & 1) == 0)
    {
        DAT_145ad8cc8 = DAT_145ad8cc8 | 1;
        BSFixedString_ctor_2(DAT_145ad8cc0, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_9);
    }
    return DAT_145ad8cc0;
}
}   // namespace f4m_1410df2d0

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

// @f4 0x1410df340
// CombatBehaviorStaticBlackboardBase<CombatBehaviorEquipContext,CombatBehaviorContextBase>::GetMemberSize   combatblackboard.inl:733
namespace f4m_1410df350 {
struct Object
{
    uint8_t pad0[0x18];
    int field;
};

Object* BSTSingletonImplicit_QInstance();

int CombatBehaviorStaticBlackboardBase_GetMemberSize()
{
    Object* obj = BSTSingletonImplicit_QInstance();
    return obj->field;
}
}   // namespace f4m_1410df350

// @f4 0x1410df360
// CombatBehaviorContext<CombatBehaviorEquipContext>::GetObjectExtraSize   combatbehaviorcontext.inl:67
namespace f4m_1410df370 {
struct UnkStruct_1410d8d10 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct_1410d8d10* BSTSingletonImplicit_QInstance();

extern "C" uint32_t CombatBehaviorContext_GetObjectExtraSize()
{
    UnkStruct_1410d8d10* ptr = BSTSingletonImplicit_QInstance();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    return val;
}
}   // namespace f4m_1410df370

// @f4 0x1410df380
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext,bool (__cdecl CombatBehaviorEquipContext::*)(void)const> > >::GetType   combatbehaviortreenode.h:230
namespace f4m_1410df390 {
extern int DAT_145ad8d48;
extern unsigned char DAT_145ad8d40[];
void BSFixedString_ctor_2(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type();

void* CombatBehaviorTreeConditionalNode_GetType()
{
    if ((DAT_145ad8d48 & 1) == 0)
    {
        DAT_145ad8d48 = DAT_145ad8d48 | 1;
        BSFixedString_ctor_2(DAT_145ad8d40, "CombatBehaviorTreeConditionalNode");
        atexit_f(GetClassType_2_destroy_type);
    }
    return DAT_145ad8d40;
}
}   // namespace f4m_1410df390

// @f4 0x1410df3e0
// CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext,bool (__cdecl CombatBehaviorEquipContext::*)(void)> > >::GetType   combatbehaviortreenode.h:198
namespace f4m_1410df3f0 {
extern int DAT_145ad8d28;
extern unsigned char DAT_145ad8d20[];
void BSFixedString_ctor_2(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_2();

void* CombatBehaviorTreeNodeEvaluateFunction_GetType()
{
    if ((DAT_145ad8d28 & 1) == 0)
    {
        DAT_145ad8d28 = DAT_145ad8d28 | 1;
        BSFixedString_ctor_2(DAT_145ad8d20, "CombatBehaviorTreeNodeEvaluateFunction");
        atexit_f(GetClassType_2_destroy_type_2);
    }
    return DAT_145ad8d20;
}
}   // namespace f4m_1410df3f0

// @f4 0x1410df440
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<ValueChildSelector> >::GetType   combatbehaviortreenode.h:91
namespace f4m_1410df450 {
extern int DAT_145ad8ce8;
extern unsigned char DAT_145ad8ce0[];
void BSFixedString_ctor_2(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_10();

void* CombatBehaviorTreeNodeObjectBase_GetType()
{
    if ((DAT_145ad8ce8 & 1) == 0)
    {
        DAT_145ad8ce8 = DAT_145ad8ce8 | 1;
        BSFixedString_ctor_2(DAT_145ad8ce0, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_10);
    }
    return DAT_145ad8ce0;
}
}   // namespace f4m_1410df450

// @f4 0x1410df4a0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorDynamicConditionalNode>::GetType   combatbehaviortreenode.h:91
namespace f4m_1410df4b0 {
extern int DAT_145ad8cd8;
extern unsigned char DAT_145ad8cd0[];
void BSFixedString_ctor_2(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_4();

void* CombatBehaviorTreeNodeObjectBase_GetType_2()
{
    if ((DAT_145ad8cd8 & 1) == 0)
    {
        DAT_145ad8cd8 = DAT_145ad8cd8 | 1;
        BSFixedString_ctor_2(DAT_145ad8cd0, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_4);
    }
    return DAT_145ad8cd0;
}
}   // namespace f4m_1410df4b0

// @f4 0x1410df500
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipObject>::GetType   combatbehaviortreenode.h:91
namespace f4m_1410df510 {
extern int DAT_145ad8cf8;
extern unsigned char DAT_145ad8cf0[];
void BSFixedString_ctor_2(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_5();

void* CombatBehaviorTreeNodeObjectBase_GetType_3()
{
    if ((DAT_145ad8cf8 & 1) == 0)
    {
        DAT_145ad8cf8 = DAT_145ad8cf8 | 1;
        BSFixedString_ctor_2(DAT_145ad8cf0, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_5);
    }
    return DAT_145ad8cf0;
}
}   // namespace f4m_1410df510

// @f4 0x1410df560
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipRangedWeapon>::GetType   combatbehaviortreenode.h:91
namespace f4m_1410df570 {
extern int DAT_145ad8d08;
extern unsigned char DAT_145ad8d00[];
void BSFixedString_ctor_2(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_6();

void* CombatBehaviorTreeNodeObjectBase_GetType_4()
{
    if ((DAT_145ad8d08 & 1) == 0)
    {
        DAT_145ad8d08 = DAT_145ad8d08 | 1;
        BSFixedString_ctor_2(DAT_145ad8d00, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_6);
    }
    return DAT_145ad8d00;
}
}   // namespace f4m_1410df570

// @f4 0x1410df5c0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipSpell>::GetType   combatbehaviortreenode.h:91
namespace f4m_1410df5d0 {
extern int DAT_145ad8d18;
extern unsigned char DAT_145ad8d10[];
void BSFixedString_ctor_2(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_7();

void* CombatBehaviorTreeNodeObjectBase_GetType_5()
{
    if ((DAT_145ad8d18 & 1) == 0)
    {
        DAT_145ad8d18 = DAT_145ad8d18 | 1;
        BSFixedString_ctor_2(DAT_145ad8d10, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_7);
    }
    return DAT_145ad8d10;
}
}   // namespace f4m_1410df5d0

// @f4 0x1410df620
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorPause>::GetType   combatbehaviortreenode.h:91
namespace f4m_1410df630 {
extern uint32_t DAT_145ad8d38;
extern BSFixedString DAT_145ad8d30;
void BSFixedString_ctor_2(BSFixedString* string, const char* text);
void GetClassType_2_destroy_type_11();
int atexit_f(void (*func)());

// src: STRING "CombatBehaviorTreeNodeObject" (function-local static type name)
BSFixedString* GetCombatBehaviorTreeNodeObjectString()
{
    if (!(DAT_145ad8d38 & 1)) {
        DAT_145ad8d38 |= 1;
        BSFixedString_ctor_2(&DAT_145ad8d30, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_11);
    }
    return &DAT_145ad8d30;
}
}   // namespace f4m_1410df630

// @f4 0x1410df680
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpawnParallel>::GetType   combatbehaviortreenode.h:91
namespace f4m_1410df690 {
struct FixedString
{
    const char* text;
};

extern FixedString DAT_145ad8cc0;
extern uint32_t DAT_145ad8cc8;

void BSFixedString_ctor_2(FixedString* destination, const char* text);
void GetClassType_2_destroy_type_9();
int atexit_f(void (*cleanup)());

FixedString* CombatBehaviorTreeNodeObjectBase_GetType_6()
{
    if (!(DAT_145ad8cc8 & 1))
    {
        DAT_145ad8cc8 |= 1;
        FixedString* name = &DAT_145ad8cc0;
        BSFixedString_ctor_2(name, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_9);
    }
    return &DAT_145ad8cc0;
}
}   // namespace f4m_1410df690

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

// @f4 0x1410df7f0
// CombatBehaviorTreeValueNodeT<unsigned int,enum COMBAT_WEAPON_TYPE>::GetValue   combatbehaviortreenode.h:283
namespace f4m_1410df800 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
};
int CombatBehaviorTreeValueNodeT_GetValue(const UnknownRecord* record)
{
    return record->unk30;
}
}   // namespace f4m_1410df800

// @f4 0x1410df800
// CombatBehaviorTreeValueNodeT<unsigned int,enum CombatInventoryItem::TYPE>::GetValue   combatbehaviortreenode.h:283
namespace f4m_1410df810 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
};
int CombatBehaviorTreeValueNodeT_GetValue_2(const UnknownRecord* record)
{
    return record->unk30;
}
}   // namespace f4m_1410df810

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

// @f4 0x1410df920
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorDynamicConditionalNode>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_1410df930 {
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
void CombatBehaviorDynamicConditionalNode_ctor(unsigned __int64, float);
void CombatBehaviorDynamicConditionalNode_LoadGame(unsigned __int64, unsigned __int64);

void CombatBehaviorTreeNodeObjectBase_LoadGame_2(void*, Arg1* apArg1, unsigned __int64 auiArg2)
{
	unsigned int v0 = apArg1->uc + 0x10;
	CombatBehaviorStack_CheckBuffer(apArg1, v0);
	unsigned int v1 = apArg1->uc;
	apArg1->uc = v0;
	unsigned __int64 v2 = (unsigned __int64)v1 + apArg1->u0;
	if ((v2))
	{
	CombatBehaviorDynamicConditionalNode_ctor(v2, 0.0f);
	}
	CombatBehaviorDynamicConditionalNode_LoadGame((unsigned __int64)apArg1->u120 + apArg1->u0, auiArg2);
}
}   // namespace f4m_1410df930

// @f4 0x1410df980
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipObject>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_1410df990 {
void CombatBehaviorStack_CheckBuffer(void*, int);

void CombatBehaviorTreeNodeObjectBase_LoadGame_3(void* apArg1, void* apArg2)
{
    int offset = *(int*)((uintptr_t)apArg2 + 0xc);
    offset += 4;
    CombatBehaviorStack_CheckBuffer(apArg2, offset);
    *(int*)((uintptr_t)apArg2 + 0xc) = offset;
}
}   // namespace f4m_1410df990

// @f4 0x1410df9b0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipRangedWeapon>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_1410df9c0 {
void CombatBehaviorStack_CheckBuffer(void*, int);

void CombatBehaviorTreeNodeObjectBase_LoadGame_4(void* apArg1, void* apArg2)
{
    int offset = *(int*)((uintptr_t)apArg2 + 0xc);
    offset += 4;
    CombatBehaviorStack_CheckBuffer(apArg2, offset);
    *(int*)((uintptr_t)apArg2 + 0xc) = offset;
}
}   // namespace f4m_1410df9c0

// @f4 0x1410df9e0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipSpell>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_1410df9f0 {
void CombatBehaviorStack_CheckBuffer(void*, int);

void CombatBehaviorTreeNodeObjectBase_LoadGame_5(void* apArg1, void* apArg2)
{
    int offset = *(int*)((uintptr_t)apArg2 + 0xc);
    offset += 4;
    CombatBehaviorStack_CheckBuffer(apArg2, offset);
    *(int*)((uintptr_t)apArg2 + 0xc) = offset;
}
}   // namespace f4m_1410df9f0

// @f4 0x1410dfa10
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorPause>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_1410dfa20 {
void CombatBehaviorStack_CheckBuffer(void*, int);

void CombatBehaviorTreeNodeObjectBase_LoadGame_6(void* apArg1, void* apArg2)
{
    int offset = *(int*)((uintptr_t)apArg2 + 0xc);
    offset += 4;
    CombatBehaviorStack_CheckBuffer(apArg2, offset);
    *(int*)((uintptr_t)apArg2 + 0xc) = offset;
}
}   // namespace f4m_1410dfa20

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

// @f4 0x1410dfac0
// BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorEquipContext,CombatBehaviorContextBase> > >::QInstance   bstsingleton.h:412
namespace f4m_1410dfad0 {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);
extern "C" int atexit_f(void (*function)());
void QInstance_10_destroy_instance();

// BSTArray<T> with the heap allocator.  src: shared header layout
struct SingletonArray_1410dfad0 {
    SingletonArray_1410dfad0() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// one-time initialization state: 0 = not started, 1 = in progress, 2 = done; shared between threads.  src: reasoned
extern volatile long DAT_145ad8c90;
extern uint32_t DAT_145ad8cb8;
extern SingletonArray_1410dfad0 DAT_145ad8c98;

// src: reasoned name (thread-safe accessor of a function-static BSTArray singleton)
SingletonArray_1410dfad0* GetSingletonArray_1410dfad0()
{
    long state = DAT_145ad8c90;
    if (state != 2) {
        state = _InterlockedCompareExchange(&DAT_145ad8c90, 1, 0);
        if (state == 1) {
            uint32_t spins = 0;
            do {
                Sleep(spins < 10000 ? (++spins, 0) : 1);
                state = DAT_145ad8c90;
            } while (state == 1);
        }
    }
    if (!(DAT_145ad8cb8 & 1)) {
        DAT_145ad8cb8 |= 1;
        DAT_145ad8c98.SingletonArray_1410dfad0::SingletonArray_1410dfad0();
        atexit_f(QInstance_10_destroy_instance);
    }
    if (state == 0) {
        _mm_mfence();
        DAT_145ad8c90 = 2;
    }
    return &DAT_145ad8c98;
}
}   // namespace f4m_1410dfad0

// @f4 0x1410dfbb0
// CombatBehaviorTreeCreateContextNode<CombatBehaviorEquipContext>::SaveGame   combatbehaviortreenode.inl:357
namespace f4m_1410dfbc0 {
struct Context;
struct Arg;

// A block with a base pointer and a stored offset at +0x120.  src: reasoned name
struct Blob {
    char* base;
    char unknown008[0x118];
    uint32_t offset;
};

void CombatBehaviorEquipContext_SaveGame(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void CombatBehaviorTreeCreateContextNode_SaveGame(Context* context, Blob* blob, Arg* arg)
{
    CombatBehaviorEquipContext_SaveGame(blob->base + blob->offset, arg);
}
}   // namespace f4m_1410dfbc0

// @f4 0x1410dfbd0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<ValueChildSelector> >::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_1410dfbe0 {
// Does nothing (an empty override or callback).
void CombatBehaviorTreeNodeObjectBase_SaveGame()
{
}
}   // namespace f4m_1410dfbe0

// @f4 0x1410dfbe0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorDynamicConditionalNode>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_1410dfbf0 {
struct Context;
struct Arg;

// A block with a base pointer and a stored offset at +0x120.  src: reasoned name
struct Blob {
    char* base;
    char unknown008[0x118];
    uint32_t offset;
};

void CombatBehaviorDynamicConditionalNode_SaveGame(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void CombatBehaviorTreeNodeObjectBase_SaveGame_2(Context* context, Blob* blob, Arg* arg)
{
    CombatBehaviorDynamicConditionalNode_SaveGame(blob->base + blob->offset, arg);
}
}   // namespace f4m_1410dfbf0

// @f4 0x1410dfc00
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipObject>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_1410dfc10 {
// Does nothing (an empty override or callback).
void CombatBehaviorTreeNodeObjectBase_SaveGame_3()
{
}
}   // namespace f4m_1410dfc10

// @f4 0x1410dfc10
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipRangedWeapon>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_1410dfc20 {
// Does nothing (an empty override or callback).
void CombatBehaviorTreeNodeObjectBase_SaveGame_4()
{
}
}   // namespace f4m_1410dfc20

// @f4 0x1410dfc20
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipSpell>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_1410dfc30 {
// Does nothing (an empty override or callback).
void CombatBehaviorTreeNodeObjectBase_SaveGame_5()
{
}
}   // namespace f4m_1410dfc30

// @f4 0x1410dfc30
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorPause>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_1410dfc40 {
// Does nothing (an empty override or callback).
void CombatBehaviorTreeNodeObjectBase_SaveGame_6()
{
}
}   // namespace f4m_1410dfc40

// @f4 0x1410dfc40
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpawnParallel>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_1410dfc50 {
struct Context;
struct Arg;

// A block with a base pointer and a stored offset at +0x120.  src: reasoned name
struct Blob {
    char* base;
    char unknown008[0x118];
    uint32_t offset;
};

void CombatBehaviorSpawnParallel_SaveGame(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void CombatBehaviorTreeNodeObjectBase_SaveGame_7(Context* context, Blob* blob, Arg* arg)
{
    CombatBehaviorSpawnParallel_SaveGame(blob->base + blob->offset, arg);
}
}   // namespace f4m_1410dfc50

// @f4 0x1410dfc60
// CombatBehaviorContext<CombatBehaviorEquipContext>::Update   combatbehaviorcontext.h:55
namespace f4m_1410dfc70 {
// Does nothing (an empty override or callback).
void CombatBehaviorContext_Update()
{
}
}   // namespace f4m_1410dfc70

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

// @f4 0x1410dfd00
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<ValueChildSelector> >::Update   combatbehaviortreenode.inl:38
namespace f4m_1410dfd10 {
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void CombatBehaviorTreeNodeObjectBase_Update()
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_1410dfd10

// @f4 0x1410dfd30
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorDynamicConditionalNode>::Update   combatbehaviortreenode.inl:38
namespace f4m_1410dfd40 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1410dfd40 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorDynamicConditionalNode_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1410dfd40 {
    void CombatBehaviorTreeNodeObjectBase_Update_2(BehaviorThread1410dfd40* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1410dfd40::CombatBehaviorTreeNodeObjectBase_Update_2(BehaviorThread1410dfd40* thread)
{
    CombatBehaviorDynamicConditionalNode_Update(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1410dfd40

// @f4 0x1410dfd40
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipObject>::Update   combatbehaviortreenode.inl:38
namespace f4m_1410dfd50 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1410dfd50 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorEquipObject_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1410dfd50 {
    void CombatBehaviorTreeNodeObjectBase_Update_3(BehaviorThread1410dfd50* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1410dfd50::CombatBehaviorTreeNodeObjectBase_Update_3(BehaviorThread1410dfd50* thread)
{
    CombatBehaviorEquipObject_Update(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1410dfd50

// @f4 0x1410dfd50
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipRangedWeapon>::Update   combatbehaviortreenode.inl:38
namespace f4m_1410dfd60 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1410dfd60 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorEquipObject_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1410dfd60 {
    void CombatBehaviorTreeNodeObjectBase_Update_4(BehaviorThread1410dfd60* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1410dfd60::CombatBehaviorTreeNodeObjectBase_Update_4(BehaviorThread1410dfd60* thread)
{
    CombatBehaviorEquipObject_Update(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1410dfd60

// @f4 0x1410dfd60
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipSpell>::Update   combatbehaviortreenode.inl:38
namespace f4m_1410dfd70 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1410dfd70 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorEquipSpell_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1410dfd70 {
    void CombatBehaviorTreeNodeObjectBase_Update_5(BehaviorThread1410dfd70* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1410dfd70::CombatBehaviorTreeNodeObjectBase_Update_5(BehaviorThread1410dfd70* thread)
{
    CombatBehaviorEquipSpell_Update(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1410dfd70

// @f4 0x1410dfd70
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorPause>::Update   combatbehaviortreenode.inl:38
namespace f4m_1410dfd80 {
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void CombatBehaviorTreeNodeObjectBase_Update_6()
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_1410dfd80

// @f4 0x1410dfda0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpawnParallel>::Update   combatbehaviortreenode.inl:38
namespace f4m_1410dfdb0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1410dfdb0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorParallel_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1410dfdb0 {
    void CombatBehaviorTreeNodeObjectBase_Update_7(BehaviorThread1410dfdb0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1410dfdb0::CombatBehaviorTreeNodeObjectBase_Update_7(BehaviorThread1410dfdb0* thread)
{
    CombatBehaviorParallel_Update(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1410dfdb0

// @f4 0x1410dfdb0
// CombatBehaviorTreeCreateContextNode<CombatBehaviorEquipContext>::UpdateContext   combatbehaviortreenode.inl:271
namespace f4m_1410dfdc0 {
// Thread-local slot that caches the current equip context node.
// src: reasoned name from the behavior-tree context-node role
extern "C" __declspec(thread) void* volatile CombatBehaviorController_pCurrentThread;

// CombatBehaviorTreeCreateContextNode_UpdateContext: behavior-tree equip-context node hook (virtual slot 10).
// src: RTTI (?$CombatBehaviorTreeCreateContextNode@VCombatBehaviorEquipContext)
void CombatBehaviorTreeCreateContextNode_UpdateContext()
{
    void* context = CombatBehaviorController_pCurrentThread;
    CombatBehaviorController_pCurrentThread = context;
}
}   // namespace f4m_1410dfdc0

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

// @f4 0x1410dfe20
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext,bool (__cdecl CombatBehaviorEquipContext::*)(void)const> > >::Validate   combatbehaviortreenode.inl:231
namespace f4m_1410dfe30 {
// CombatBehaviorTreeConditionalNode_Validate: true if the dword at 0x20 of arg2 equals 1.
// src: reasoned â€” cmp immediate + sete bool test on second arg (L34, Q4).
bool CombatBehaviorTreeConditionalNode_Validate(void* self, void* other) { return *(int*)((char*)other + 0x20) == 1; }
}   // namespace f4m_1410dfe30

// @f4 0x1410dfe30
// CombatBehaviorTreeCreateContextNode<CombatBehaviorEquipContext>::Validate   combatbehaviortreenode.inl:319
namespace f4m_1410dfe40 {
// CombatBehaviorTreeCreateContextNode_Validate: true if the dword at 0x20 of arg2 equals 1.
// src: reasoned â€” cmp immediate + sete bool test on second arg (L34, Q4).
bool CombatBehaviorTreeCreateContextNode_Validate(void* self, void* other) { return *(int*)((char*)other + 0x20) == 1; }
}   // namespace f4m_1410dfe40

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

// @f4 0x1410dfe80
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorDynamicConditionalNode>::Validate   combatbehaviortreenode.h:89
namespace f4m_1410dfe90 {
extern void CombatBehaviorDynamicConditionalNode_Validate(void* value);

void CombatBehaviorTreeNodeObjectBase_Validate_2(void*, void* value)
{
    CombatBehaviorDynamicConditionalNode_Validate(value);
}
}   // namespace f4m_1410dfe90

// @f4 0x1410dfe90
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipObject>::Validate   combatbehaviortreenode.h:89
namespace f4m_1410dfea0 {
class CombatBehaviorEquipObject;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipObject>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_3(CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipObject>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace f4m_1410dfea0

// @f4 0x1410dfea0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipRangedWeapon>::Validate   combatbehaviortreenode.h:89
namespace f4m_1410dfeb0 {
class CombatBehaviorEquipRangedWeapon;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipRangedWeapon>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_4(CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipRangedWeapon>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace f4m_1410dfeb0

// @f4 0x1410dfeb0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipSpell>::Validate   combatbehaviortreenode.h:89
namespace f4m_1410dfec0 {
class CombatBehaviorEquipSpell;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipSpell>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_5(CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipSpell>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace f4m_1410dfec0

// @f4 0x1410dfec0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorPause>::Validate   combatbehaviortreenode.h:89
namespace f4m_1410dfed0 {
class CombatBehaviorPause;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorPause>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_6(CombatBehaviorTreeNodeObjectBase<CombatBehaviorPause>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace f4m_1410dfed0

// @f4 0x1410dfed0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpawnParallel>::Validate   combatbehaviortreenode.h:89
namespace f4m_1410dfee0 {
class CombatBehaviorSpawnParallel;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorNode_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is above 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpawnParallel>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is above 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_7(CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpawnParallel>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorNode_Validate(thread);
}
}   // namespace f4m_1410dfee0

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

// @f4 0x142abc910
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142abc920 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142abc920

// @f4 0x142abc930
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142abc940 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142abc940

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

// @f4 0x142beb9f0
// `BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorEquipContext,CombatBehaviorContextBase> > >::QInstance'::`10'::`dynamic atexit destructor for '
namespace f4m_142beba00 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray DAT_145ad8c98;
void BSTArray_DestructItems(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void QInstance_10_destroy_instance()
{
    if (DAT_145ad8c98.heap.data) {
        BSTArray_DestructItems(&DAT_145ad8c98, 0, DAT_145ad8c98.base.size);
        DAT_145ad8c98.heap.Deallocate();
        DAT_145ad8c98.base.size = 0;
    }
    BSTArrayBase_dtor(&DAT_145ad8c98.base);
    BSTArrayHeapAllocator_dtor(&DAT_145ad8c98.heap);
}
}   // namespace f4m_142beba00

// @f4 0x142beba50
// `CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext,bool (__cdecl CombatBehaviorEquipContext::*)(void)const> > >::GetClassType'::`2'::`dynam
namespace f4m_142beba60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad8d40;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type() { BSFixedString_dtor(&DAT_145ad8d40); }
}   // namespace f4m_142beba60

// @f4 0x142beba60
// `CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext,bool (__cdecl CombatBehaviorEquipContext::*)(void)> > >::GetClassType'::`2'::`dynam
namespace f4m_142beba70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad8d20;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_2() { BSFixedString_dtor(&DAT_145ad8d20); }
}   // namespace f4m_142beba70

// @f4 0x142beba70
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<ValueChildSelector> >::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142beba80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad8ce0;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_10() { BSFixedString_dtor(&DAT_145ad8ce0); }
}   // namespace f4m_142beba80

// @f4 0x142beba80
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorDynamicConditionalNode>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142beba90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad8cd0;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_4() { BSFixedString_dtor(&DAT_145ad8cd0); }
}   // namespace f4m_142beba90

// @f4 0x142beba90
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipObject>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bebaa0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad8cf0;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_5() { BSFixedString_dtor(&DAT_145ad8cf0); }
}   // namespace f4m_142bebaa0

// @f4 0x142bebaa0
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipRangedWeapon>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bebab0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad8d00;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_6() { BSFixedString_dtor(&DAT_145ad8d00); }
}   // namespace f4m_142bebab0

// @f4 0x142bebab0
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipSpell>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bebac0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad8d10;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_7() { BSFixedString_dtor(&DAT_145ad8d10); }
}   // namespace f4m_142bebac0

// @f4 0x142bebac0
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorPause>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bebad0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad8d30;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_8() { BSFixedString_dtor(&DAT_145ad8d30); }
}   // namespace f4m_142bebad0

// @f4 0x142bebad0
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpawnParallel>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bebae0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad8cc0;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_9() { BSFixedString_dtor(&DAT_145ad8cc0); }
}   // namespace f4m_142bebae0
