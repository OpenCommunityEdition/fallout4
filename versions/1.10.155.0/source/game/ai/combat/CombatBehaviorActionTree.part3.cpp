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
