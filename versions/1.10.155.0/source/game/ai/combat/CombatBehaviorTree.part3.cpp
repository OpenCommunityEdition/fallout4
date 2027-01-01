#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <new>
#include <intrin.h>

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
