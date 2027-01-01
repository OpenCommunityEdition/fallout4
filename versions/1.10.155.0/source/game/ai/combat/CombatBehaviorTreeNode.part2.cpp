#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <stddef.h>
#include <atomic>
#include <new>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1410cb9a0
// CombatBehaviorTreeNode::GetDisplayName   combatbehaviortreenode.cpp:29
namespace f4m_1410cb9b0 {
class DispatchInterface1410cb9b0_7 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t BSFixedString_QString(uint64_t);

uint64_t CombatBehaviorTreeNode_GetDisplayName(uint64_t arg1)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface1410cb9b0_7*>(arg1)->Invoke();
    const uint64_t callResult2 = BSFixedString_QString(callResult1);
    const uint8_t value4 = *reinterpret_cast<const uint8_t*>(callResult2);
    if (value4 != 0x21) {
        return callResult2;
    }
    return (callResult2 + 1);
}
}   // namespace f4m_1410cb9b0

// @f4 0x1410cb9d0
// CombatBehaviorTreeNode::AddChild   combatbehaviortreenode.cpp:44
namespace f4m_1410cb9e0 {
// The engine's heap.  src: modding community (MemoryManager)
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);

inline MemoryManager& GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

inline void* operator new[](size_t size) {
    return GetMemoryManager().Allocate(size, 0, false);
}

struct PackageGroup;

struct PackageNode {
    uint64_t unk00;
    uint64_t unk08;
    PackageGroup* group;
};

struct PackageGroup {
    void CombatBehaviorTreeNode_AddChild(PackageNode* node);

    uint8_t unk00[0x18];
    PackageNode** nodes;
    uint32_t capacity;
};

// Starts the group with node as its only member.
void PackageGroup::CombatBehaviorTreeNode_AddChild(PackageNode* node) {
    uint32_t count = 1;
    capacity = count;
    nodes = new PackageNode*[count];
    nodes[0] = node;
    node->group = this;
}
}   // namespace f4m_1410cb9e0

// @f4 0x1410cba60
// CombatBehaviorTreeNode::AddChildren   combatbehaviortreenode.cpp:56
namespace f4m_1410cba70 {
inline void* operator new[](size_t size)
{
    return MemoryManager::Instance().Allocate(size, 0, false);
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t index) const {
        return static_cast<const T*>(this->data)[index];
    }
};

class CombatBehaviorTreeNode {
public:
    virtual ~CombatBehaviorTreeNode();

    void AddChildren(const BSTArray<CombatBehaviorTreeNode*, BSTArrayHeapAllocator>& arChildArray);

    const char* Name;
    CombatBehaviorTreeNode* pParent;
    CombatBehaviorTreeNode** pChildArray;
    uint32_t uiChildCount;
};

// src: PC_PDB_2019 0x1410cba70
void CombatBehaviorTreeNode::AddChildren(const BSTArray<CombatBehaviorTreeNode*, BSTArrayHeapAllocator>& arChildArray)
{
    uiChildCount = arChildArray.size;
    pChildArray = new CombatBehaviorTreeNode*[uiChildCount];

    for (uint32_t i = 0; i < uiChildCount; ++i) {
        CombatBehaviorTreeNode* pChild = arChildArray[i];
        while (pChild->pParent) {
            pChild = pChild->pParent;
        }
        pChildArray[i] = pChild;
        pChildArray[i]->pParent = this;
    }
}
}   // namespace f4m_1410cba70

// @f4 0x1410cbb30
// CombatBehaviorTreeNode::FindChild   combatbehaviortreenode.cpp:86
namespace f4m_1410cbb40 {
struct FUN_1410cbb40_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t* unk18;
    uint32_t unk20;
    uint32_t unk24;
};

extern "C" void* CombatBehaviorTreeNode_FindChild(FUN_1410cbb40_Struct* self, uint64_t* keyPtr)
{
    uint32_t count = self->unk20;
    uint32_t index = 0;
    if (count != 0) {
        uint64_t* items = self->unk18;
        uint64_t key = *keyPtr;
        uint64_t* item = items;
        do {
            if (*(uint64_t*)(*(uint64_t*)item + 8) == key) {
                if (index != 0xFFFFFFFF) {
                    return (void*)items[index];
                }
                return nullptr;
            }
            ++index;
            ++item;
        } while (index < count);
    }
    return nullptr;
}
}   // namespace f4m_1410cbb40

// @f4 0x1410cbd30
// CombatBehaviorTreeRootNode::Enter   combatbehaviortreenode.cpp:126
namespace f4m_1410cbd40 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x4];
    int32_t mc; // +0xc
    uint8_t pad10[0x130];
    void* m140; // +0x140
};

struct Object2
{
    void* __restrict m0; // +0x0
};

void CombatBehaviorStack_CheckBuffer(Object*, unsigned int);
void CombatBehaviorThread_Descend(Object*, unsigned int);

void CombatBehaviorTreeRootNode_Enter(void* apArg1, Object* apArg2)
{
    int value = apArg2->mc + 8;
    void* __restrict value2 = apArg2->m140;
    CombatBehaviorStack_CheckBuffer(apArg2, 8 + (&apArg2->mc)[0]);
    int value3;
    value3 = (&apArg2->mc)[0];
    apArg2->mc = value;
    Object2* __restrict sub = (Object2*)((uint8_t*)apArg2->m0 + ((unsigned __int64)(unsigned int)value3));
    sub->m0 = value2;
    CombatBehaviorThread_Descend(apArg2, 0);
}
}   // namespace f4m_1410cbd40

// @f4 0x1410cbd90
// CombatBehaviorTreeRootNode::Update   combatbehaviortreenode.cpp:136
namespace f4m_1410cbda0 {
uint64_t CombatBehaviorThread_Ascend_2(uint64_t, uint64_t);

uint64_t CombatBehaviorTreeRootNode_Update(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2 + 0xc);
    const uint64_t value41 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t value171 = *reinterpret_cast<const uint64_t*>(static_cast<uint64_t>((value1 + 0xfffffff8u)) + value41);
    *reinterpret_cast<uint32_t*>(arg2 + 0xc) = (value1 + 0xfffffff8u);
    return CombatBehaviorThread_Ascend_2(arg2, value171);
}
}   // namespace f4m_1410cbda0

// @f4 0x1410cbe00
// CombatBehaviorTreeRootNode::LoadGame   combatbehaviortreenode.cpp:174
namespace f4m_1410cbe10 {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);

struct FUN_1410cbe10_Struct {
    uint8_t* data;
    uint32_t unk08;
    uint32_t offset;
    uint8_t unk10[0x130];
    uint64_t value;
};

extern "C" void CombatBehaviorTreeRootNode_LoadGame(FUN_1410cbe10_Struct* self, FUN_1410cbe10_Struct* src)
{
    uint32_t newOffset = src->offset + 8;
    uint64_t value = src->value;
    CombatBehaviorStack_CheckBuffer(src, newOffset);
    uint32_t oldOffset = src->offset;
    src->offset = newOffset;
    uint64_t* slot = reinterpret_cast<uint64_t*>(src->data + oldOffset);
    std::atomic_signal_fence(std::memory_order_seq_cst);
    *slot = value;
}
}   // namespace f4m_1410cbe10

// @f4 0x1410cbf10
// CombatBehaviorTreeLinkNode::Validate   combatbehaviortreenode.cpp:199
namespace f4m_1410cbf20 {
// src: RTTI (CombatBehaviorTreeLinkNode). Virtual slot 8: valid when the argument has no pending entries (+0x20)
// and the linked tree named at +0x28 exists in the tree registry (BSTSingletonImplicit_QInstance, looked up by CombatBehaviorTreeManager_FindTree).
// Real names unknown.

struct TreeRegistry1410cbf20;
TreeRegistry1410cbf20* BSTSingletonImplicit_QInstance();
void* CombatBehaviorTreeManager_FindTree(TreeRegistry1410cbf20* registry, const void* name);

struct Argument1410cbf20
{
    char unk00[0x20];
    uint32_t pendingCount;   // 20
};

// src: RTTI (CombatBehaviorTreeLinkNode)
class CombatBehaviorTreeLinkNode
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual bool Validate(Argument1410cbf20* argument);   // slot 8

    char unk08[0x28 - 0x08];
    char treeName[8];   // 28
};

bool CombatBehaviorTreeLinkNode::Validate(Argument1410cbf20* argument)
{
    bool valid = true;
    if (argument->pendingCount != 0)
        valid = false;
    if (!CombatBehaviorTreeManager_FindTree(BSTSingletonImplicit_QInstance(), treeName))
        valid = false;
    return valid;
}
}   // namespace f4m_1410cbf20

// @f4 0x142abc3a0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142abc3b0 {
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
}   // namespace f4m_142abc3b0

// @f4 0x142abc3d0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142abc3e0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142abc3e0

// @f4 0x142beb6d0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142beb6e0 {
// Handle-referenced object: the low 10 bits of the count are the reference count; slot 1 deletes it.
class HandleObject
{
public:
    virtual ~HandleObject();
    virtual void DeleteThis();

    volatile long handleRefCount;  // 0x08
};

// One slot of the global handle table: the object and its handle bookkeeping.
struct HandleEntry
{
    HandleObject* object;
    uint64_t bits;  // 0x08

    ~HandleEntry()
    {
        HandleObject* held = object;
        if (held && (_InterlockedDecrement(&held->handleRefCount) & 0x3ff) == 0)
            held->DeleteThis();
    }
};

extern HandleEntry DAT_1438cd038[0x200000];

// Exit-time destructor of the global handle table, last entry first.
void destroy_HandleEntries()
{
    int remaining = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; remaining >= 0; --remaining)
    {
        --entry;
        entry->~HandleEntry();
    }
}
}   // namespace f4m_142beb6e0
