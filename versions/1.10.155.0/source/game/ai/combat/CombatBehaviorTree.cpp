#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <new>
#include <intrin.h>

// @f4 0x1410c9380
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1410c9390 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1410c9390

// @f4 0x1410c93d0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1410c93e0 {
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
}   // namespace f4m_1410c93e0

// @f4 0x1410c9420
// CombatBehaviorTree::TreeBuilder::operator,   combatbehaviortree.cpp:44
namespace f4m_1410c9430 {
struct Node_1410c9430
{
    Node_1410c9430* first; 
    uint64_t unk08;        
    Node_1410c9430* next;  
};

struct NodeHolder_1410c9430
{
    Node_1410c9430* head; 
};

struct ItemArray_1410c9430 : BSTArrayHeapAllocator, BSTArrayBase
{
};

ItemArray_1410c9430* CombatBehaviorTree_TreeBuilder_op_convert(ItemArray_1410c9430* array, NodeHolder_1410c9430* const& holder)
{
    Node_1410c9430* node = holder->head;
    while (node->next != 0)
        node = node->next;

    uint32_t index = array->AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(array), array->capacity,
                                             sizeof(Node_1410c9430*));
    if (index != UINT32_MAX)
    {
        Node_1410c9430** slot = static_cast<Node_1410c9430**>(array->data) + index;
        if (slot)
            *slot = node;
    }
    return array;
}
}   // namespace f4m_1410c9430

// @f4 0x1410c94b0
// CombatBehaviorTree::TreeBuilder::operator[]   combatbehaviortree.cpp:58
namespace f4m_1410c94c0 {
struct Object;
struct Type1_0;

struct Object
{
	Type1_0* p0;
};

struct Type1_0
{
	unsigned __int64 u0;
};

void CombatBehaviorTreeNode_AddChildren(unsigned __int64);

Object* CombatBehaviorTree_TreeBuilder_op_at(Object* apThis)
{
	CombatBehaviorTreeNode_AddChildren(apThis->p0->u0);
	return apThis;
}
}   // namespace f4m_1410c94c0

// @f4 0x1410c94e0
// CombatBehaviorTree::TreeBuilder::GetNode   combatbehaviortree.cpp:35
namespace f4m_1410c94f0 {
// src: REASONED reads the value at the referenced address.
uintptr_t ReadIndirectValue(const uintptr_t* const* reference) {
    return **reference;
}
}   // namespace f4m_1410c94f0

// @f4 0x1410c94f0
// CombatBehaviorTree::CombatBehaviorTree   combatbehaviortree.cpp:21
namespace f4m_1410c9500 {
extern "C" void* DAT_142d66390;
extern "C" void BSFixedString_ctor(void* self);
extern "C" void* BSTSingletonImplicit_QInstance();
extern "C" void CombatBehaviorTreeManager_RegisterBehaviorTree(void* self, void* obj);

struct CombatBehaviorTree_1410c9500 {
    void* vtable;
    uint64_t unk08;
    void* unk10;
};

extern "C" CombatBehaviorTree_1410c9500* CombatBehaviorTree_ctor(CombatBehaviorTree_1410c9500* self)
{
    self->vtable = &DAT_142d66390;
    BSFixedString_ctor(&self->unk08);
    self->unk10 = nullptr;
    void* obj = BSTSingletonImplicit_QInstance();
    CombatBehaviorTreeManager_RegisterBehaviorTree(obj, self);
    return self;
}
}   // namespace f4m_1410c9500

// @f4 0x1410c9540
// CombatBehaviorTree::~CombatBehaviorTree   combatbehaviortree.cpp:27
namespace f4m_1410c9550 {
extern "C" void* DAT_142d66390;
extern "C" void BSFixedString_dtor(void* self);

struct CombatBehaviorTree_1410c9550 {
    void* vtable;
    uint64_t unk08;
    void* unk10;
};

extern "C" void CombatBehaviorTree_dtor(CombatBehaviorTree_1410c9550* self)
{
    self->vtable = &DAT_142d66390;
    void* p = self->unk10;
    if (p != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(p);
        reinterpret_cast<void(*)(void*, int)>(vtbl[0])(p, 1);
    }
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 8);
}
}   // namespace f4m_1410c9550

// @f4 0x1410c9580
// CombatBehaviorTree::ValidateTree   combatbehaviortree.cpp:129
namespace f4m_1410c9590 {
// Always true (a trivial override).
bool CombatBehaviorTree_ValidateTree()
{
    return true;
}
}   // namespace f4m_1410c9590

// @f4 0x1410c9590
// CombatBehaviorTree::AddNode   combatbehaviortree.cpp:68
namespace f4m_1410c95a0 {
uint64_t BSFixedString_ctor(uint64_t);
void BSFixedString_op_assign(uint64_t, uint64_t);
void BSFixedString_dtor(uint64_t);
void CombatBehaviorTree_TreeBuilder_ctor(uint64_t, uint64_t);

uint64_t CombatBehaviorTree_AddNode(uint64_t argument1,uint64_t argument2,int64_t argument3)

{
  uint64_t value1;
  uint8_t auStackX_8 [8];
  
  value1 = BSFixedString_ctor((uint64_t)(auStackX_8));
  BSFixedString_op_assign((uint64_t)(argument3 + 8),(uint64_t)(value1));
  BSFixedString_dtor((uint64_t)(auStackX_8));
  CombatBehaviorTree_TreeBuilder_ctor((uint64_t)(argument1),(uint64_t)(argument3));
  return argument1;
}
}   // namespace f4m_1410c95a0

// @f4 0x1410c96a0
// CombatBehaviorTree::CreateTree   combatbehaviortree.cpp:85
namespace f4m_1410c96b0 {
// src: RTTI (CombatBehaviorTree, CombatBehaviorTreeNode and CombatBehaviorTreeRootNode vtables)

class CombatBehaviorTreeRootNode;

// Interned, reference-counted string; the pointer names the shared string block.
class BSFixedString
{
public:
    void Set(const char* value);
    const char* c_str() const;

    void* data;  // 0x00
};

// One node of a combat behavior tree.
class CombatBehaviorTreeNode
{
public:
    void* vtable;                       // 0x00
    BSFixedString name;                 // 0x08
    CombatBehaviorTreeNode* parent;     // 0x10
    CombatBehaviorTreeNode** children;  // 0x18
    uint32_t childCount;                // 0x20
    uint32_t unk24;                     // 0x24
};

// The single root node of a behavior tree; it owns the tree's top-level node.
class CombatBehaviorTreeRootNode : public CombatBehaviorTreeNode
{
};

// A named combat behavior tree: a root node plus the tree's debug name.
class CombatBehaviorTree
{
public:
    void* vtable;                      // 0x00
    BSFixedString name;                // 0x08
    CombatBehaviorTreeRootNode* root;  // 0x10

    void CombatBehaviorTree_CreateTree(CombatBehaviorTreeNode* child);
};

extern "C" int32_t DAT_1438cce00;
extern "C" char DAT_1438cc980;
extern "C" char DAT_142d662d8;

extern "C" void MemoryManager_UpdateInitState(void* manager, int32_t* state);
extern "C" void* MemoryManager_Allocate(void* manager, size_t size, uint32_t flags, uint32_t align);
extern "C" void CombatBehaviorTreeNode_ctor(CombatBehaviorTreeNode* node);
extern "C" void CombatBehaviorTreeNode_AddChild(CombatBehaviorTreeNode* node, CombatBehaviorTreeNode* child);
extern "C" BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* value);
extern "C" BSFixedString* BSFixedString_op_assign(BSFixedString* first, BSFixedString* second);
extern "C" void BSFixedString_dtor(BSFixedString* string);
extern "C" const char* BSFixedString_QString(const BSFixedString* string);
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

// Take a block from the shared memory manager, starting it on first use.
inline void* AllocateNode(size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, size, 0, 0);
}

// A new root node with the root vtable, or null when the heap is out of memory.
inline CombatBehaviorTreeRootNode* CreateRootNode()
{
    CombatBehaviorTreeRootNode* node = (CombatBehaviorTreeRootNode*)AllocateNode(sizeof(CombatBehaviorTreeRootNode));
    if (node)
    {
        CombatBehaviorTreeNode_ctor(node);
        node->vtable = &DAT_142d662d8;
    }
    else
        node = 0;
    return node;
}

inline void BSFixedString::Set(const char* value)
{
    BSFixedString storage;
    BSFixedString* temp = BSFixedString_ctor(&storage, value);
    BSFixedString_op_assign(this, temp);
    BSFixedString_dtor(&storage);
}

inline const char* BSFixedString::c_str() const
{
    return BSFixedString_QString(this);
}

// Build the root node of this tree and hang the tree's top-level node under it.
void CombatBehaviorTree::CombatBehaviorTree_CreateTree(CombatBehaviorTreeNode* child)
{
    this->root = CreateRootNode();

    char buffer[0x104];
    FormatTextBuffer(buffer, 0x104, "Root - %s", this->name.c_str());
    this->root->name.Set(buffer);

    CombatBehaviorTreeNode_AddChild(this->root, child);
}
}   // namespace f4m_1410c96b0

// @f4 0x1410c9920
// <lambda_c1d547cbca068eff5ddcb054308226d5>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1410c9930 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_c1d547cb_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1410c9930

// @f4 0x1410c99a0
// <lambda_94f6421f0e45b290dfc46abfe7510578>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1410c99b0 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_94f6421f_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1410c99b0

// @f4 0x1410c9a30
// <lambda_5ad8508166f8903d18f9d6ed8f0c7827>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1410c9a40 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_5ad85081_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1410c9a40

// @f4 0x1410c9a50
// <lambda_5ad8508166f8903d18f9d6ed8f0c7827>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1410c9a60 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_5ad85081(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1410c9a60

// @f4 0x1410c9aa0
// <lambda_765e1562494bdd1442da6b388703dbb5>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1410c9ab0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_765e1562_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1410c9ab0

// @f4 0x1410c9af0
// <lambda_765e1562494bdd1442da6b388703dbb5>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1410c9b00 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_765e1562(ManagedObject* const& object)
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
}   // namespace f4m_1410c9b00

// @f4 0x1410c9b80
// BSTArray<CombatBehaviorTreeNode *,BSTArrayHeapAllocator>::BSTArray<CombatBehaviorTreeNode *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1410c9b90 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor: construct the array allocator and base, then return it.
void* BSTArray_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1410c9b90

// @f4 0x1410c9ba0
// CombatBehaviorTreeLinkNode::CombatBehaviorTreeLinkNode   combatbehaviortreenode.h:308
namespace f4m_1410c9bb0 {
extern "C" void* DAT_142d66338;
extern "C" void CombatBehaviorTreeNode_ctor(void* self);
extern "C" void BSFixedString_ctor_2(void* self, void* src);

struct CombatBehaviorTreeLinkNode_1410c9bb0 {
    void* vtable;
    uint8_t unk08[0x20];
    uint8_t unk28[0x20];
};

extern "C" CombatBehaviorTreeLinkNode_1410c9bb0* CombatBehaviorTreeLinkNode_ctor(CombatBehaviorTreeLinkNode_1410c9bb0* self, void* src)
{
    CombatBehaviorTreeNode_ctor(self);
    self->vtable = &DAT_142d66338;
    BSFixedString_ctor_2(&self->unk28, src);
    return self;
}
}   // namespace f4m_1410c9bb0

// @f4 0x1410c9be0
// CombatBehaviorTreeRootNode::CombatBehaviorTreeRootNode
namespace f4m_1410c9bf0 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void CombatBehaviorTreeNode_ctor(ConstructedObject* object);

extern const char DAT_142d662d8;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* CombatBehaviorTreeRootNode_ctor(ConstructedObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &DAT_142d662d8;
    return object;
}
}   // namespace f4m_1410c9bf0

// @f4 0x1410c9c10
// CombatBehaviorTree::TreeBuilder::TreeBuilder   combatbehaviortree.h:33
namespace f4m_1410c9c20 {
struct Object;
struct Elem1_0;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Elem1_0
{
	unsigned __int64 u0;
};

void BSTArrayHeapAllocator_ctor();
void BSTArrayBase_ctor(void*);

Object* CombatBehaviorTree_TreeBuilder_ctor(Object* apThis, unsigned __int64 auiArg1)
{
	BSTArrayHeapAllocator_ctor();
	BSTArrayBase_ctor(&apThis->k10);
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r2 = apThis->k10.AddUninitialized(kLocalm18, v0, 8);
	if ((unsigned int)r2 != 0xffffffff)
	{
	Elem1_0* v1 = (Elem1_0*)&((Elem1_0*)apThis->k0.data)[(unsigned __int64)((unsigned int)r2)];
	if (!v1)
	{
	return apThis;
	}
	v1->u0 = auiArg1;
	return apThis;
	}
	return apThis;
}
}   // namespace f4m_1410c9c20

// @f4 0x1410c9ca0
// CombatBehaviorTreeLinkNode::~CombatBehaviorTreeLinkNode
namespace f4m_1410c9cb0 {
struct Object {
    uint8_t pad0[0x28];
    uintptr_t vtable;
};

void BSFixedString_dtor(Object* obj);
void CombatBehaviorTreeNode_dtor(Object* obj);

void CombatBehaviorTreeLinkNode_dtor(Object* obj)
{
    BSFixedString_dtor(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 0x28));
    CombatBehaviorTreeNode_dtor(obj);
}
}   // namespace f4m_1410c9cb0

// @f4 0x1410c9ce0
// CombatBehaviorTreeLinkNode::`scalar deleting destructor'
namespace f4m_1410c9cf0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void BSFixedString_dtor(void* ptr);
void CombatBehaviorTreeNode_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* CombatBehaviorTreeLinkNode_scalar_deleting_destructor(uint8_t* self, uint32_t flags) {
    BSFixedString_dtor(self + 40);
    CombatBehaviorTreeNode_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1410c9cf0

// @f4 0x1410c9d50
// CombatBehaviorTreeRootNode::`scalar deleting destructor'
namespace f4m_1410c9d60 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorTreeRootNode;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeRootNode* object);  // CombatBehaviorTreeRootNode's destructor

// src: RTTI (slot 0 of CombatBehaviorTreeRootNode's vtable, .?AVCombatBehaviorTreeRootNode@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeRootNode* object, unsigned int flags)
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
}   // namespace f4m_1410c9d60

// @f4 0x1410c9db0
// BSTArray<CombatBehaviorTreeNode *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1410c9dc0 {
struct CombatBehaviorTreeNode;  // CombatBehaviorTreeNode

// BSTArray<CombatBehaviorTreeNode*, BSTArrayHeapAllocator>
struct CombatBehaviorTreeNodePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(CombatBehaviorTreeNode* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t CombatBehaviorTreeNodePtrArray::Add(CombatBehaviorTreeNode* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(CombatBehaviorTreeNode*));
    if (index != (uint32_t)-1) {
        new (&static_cast<CombatBehaviorTreeNode**>(data)[index]) CombatBehaviorTreeNode*(item);
    }
    return index;
}
}   // namespace f4m_1410c9dc0

// @f4 0x1410c9e10
// BSTArray<CombatBehaviorTreeNode *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1410c9e20 {
struct CombatBehaviorTreeNode;  // CombatBehaviorTreeNode

// BSTArray<CombatBehaviorTreeNode*, BSTArrayHeapAllocator>
struct CombatBehaviorTreeNodePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CombatBehaviorTreeNodePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(CombatBehaviorTreeNode*));
}
}   // namespace f4m_1410c9e20

// @f4 0x142abc020
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142abc030 {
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
}   // namespace f4m_142abc030

// @f4 0x142abc050
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142abc060 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142abc060

// @f4 0x142abc060
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142abc070 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142abc070

// @f4 0x142abc070
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142abc080 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142abc080

// @f4 0x142abc080
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142abc090 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142abc090

// @f4 0x142abc090
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142abc0a0 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142abc0a0

// @f4 0x142abc0b0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142abc0c0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142abc0c0

// @f4 0x142abc0d0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142abc0e0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142abc0e0

// @f4 0x142abc0e0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142abc0f0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142abc0f0

// @f4 0x142abc100
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142abc110 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142abc110

// @f4 0x142abc120
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142abc130 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142abc130

// @f4 0x142abc140
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142abc150 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142abc150

// @f4 0x142abc160
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142abc170 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ad8a14;
extern float DAT_145ad8a18;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145ad8a14 = fBS2HkScaleSC_f;
	DAT_145ad8a18 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142abc170

// @f4 0x142abc190
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142abc1a0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ad8a04;
extern float DAT_145ad8a08;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145ad8a04 = fHk2BSScaleSC;
	DAT_145ad8a08 = fHk2BSScaleSC;
}
}   // namespace f4m_142abc1a0

// @f4 0x142beb590
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142beb5a0 {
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
void DestroyNiPtrArray_142beb5a0() {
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
}   // namespace f4m_142beb5a0

// @f4 0x142beb5f0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142beb600 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142beb600

// @f4 0x142beb600
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142beb610 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142beb610

// @f4 0x142beb610
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142beb620 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142beb620
