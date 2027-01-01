#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <stddef.h>
#include <atomic>
#include <new>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1410cb7e0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_1410cb7f0 {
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
}   // namespace f4m_1410cb7f0

// @f4 0x1410cb800
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_1410cb810 {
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
}   // namespace f4m_1410cb810

// @f4 0x1410cb840
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_1410cb850 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1410cb850

// @f4 0x1410cb850
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1410cb860 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1410cb860

// @f4 0x1410cb8a0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1410cb8b0 {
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
}   // namespace f4m_1410cb8b0

// @f4 0x1410cb8f0
// CombatBehaviorTreeNode::CombatBehaviorTreeNode   combatbehaviortreenode.cpp:17
namespace f4m_1410cb900 {
struct FixedString {
  const char *data;
};
void BSFixedString_ctor(FixedString *);

// src: RTTI identifies the CombatBehaviorTreeNode vtable installed by this constructor.
class CombatBehaviorTreeNode {
public:
  CombatBehaviorTreeNode();
  virtual ~CombatBehaviorTreeNode();

  FixedString name;
  CombatBehaviorTreeNode *parent;
  CombatBehaviorTreeNode **children;
  uint32_t count;
};

CombatBehaviorTreeNode::CombatBehaviorTreeNode() {
  BSFixedString_ctor(&name);
  parent = 0;
  children = 0;
  count = 0;
}
}   // namespace f4m_1410cb900

// @f4 0x1410cb930
// CombatBehaviorTreeNode::~CombatBehaviorTreeNode   combatbehaviortreenode.cpp:23
namespace f4m_1410cb940 {
extern "C" void* DAT_142d66718;
extern "C" void BSFixedString_dtor(void* self);

struct CombatBehaviorTreeNode_1410cb940 {
    void* vtable;
    uint8_t unk08[0x10];
    void** items;
    uint32_t count;
};

extern "C" void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNode_1410cb940* self)
{
    self->vtable = &DAT_142d66718;
    uint32_t i = 0;
    if (self->count > 0) {
        do {
            void* item = self->items[i];
            if (item != nullptr) {
                void** vt = *reinterpret_cast<void***>(item);
                reinterpret_cast<void(*)(void*, int)>(vt[0])(item, 1);
            }
            ++i;
        } while (i < self->count);
    }
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 8);
}
}   // namespace f4m_1410cb940

// @f4 0x1410cb990
// CombatBehaviorTreeNode::GetName   combatbehaviortreenode.cpp:28
namespace f4m_1410cb9a0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* CombatBehaviorTreeNode_GetName(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1410cb9a0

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

// @f4 0x1410cbb70
// CombatBehaviorTreeNode::FindChildIndex   combatbehaviortreenode.cpp:95
namespace f4m_1410cbb80 {
struct Cls_1410cbb80 {
    uint8_t unk00[0x18];
    void** unk18;
    uint32_t unk20;
};

extern "C" int CombatBehaviorTreeNode_FindChildIndex(Cls_1410cbb80* self, void** key)
{
    uint32_t count = self->unk20;
    uint32_t idx = 0;
    if (count != 0) {
        void* k = *key;
        void** p = self->unk18;
        do {
            void* entry = *p;
            if (*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(entry) + 8) == k) {
                return static_cast<int>(idx);
            }
            ++idx;
            ++p;
        } while (idx < count);
    }
    return -1;
}
}   // namespace f4m_1410cbb80

// @f4 0x1410cbbb0
// CombatBehaviorTreeNode::Enter   combatbehaviortreenode.cpp:30
namespace f4m_1410cbbc0 {
// Does nothing (an empty override or callback).
void CombatBehaviorTreeNode_Enter()
{
}
}   // namespace f4m_1410cbbc0

// @f4 0x1410cbbc0
// CombatBehaviorTreeNode::Exit   combatbehaviortreenode.cpp:31
namespace f4m_1410cbbd0 {
// Does nothing (an empty override or callback).
void CombatBehaviorTreeNode_Exit()
{
}
}   // namespace f4m_1410cbbd0

// @f4 0x1410cbbd0
// CombatBehaviorTreeNode::Update   combatbehaviortreenode.cpp:32
namespace f4m_1410cbbe0 {
class CombatBehaviorTreeCreateContextNodeBase;

struct CombatBehaviorThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 4 of CombatBehaviorTreeCreateContextNodeBase's vtable) and a reasoned name: the node is done, so the behavior thread it
// was given goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeCreateContextNodeBase* node, CombatBehaviorThread* thread)
{
    CombatBehaviorThread_Ascend(thread);
}
}   // namespace f4m_1410cbbe0

// @f4 0x1410cbbe0
// CombatBehaviorTreeNode::Abort   combatbehaviortreenode.cpp:33
namespace f4m_1410cbbf0 {
class CombatBehaviorTreeCreateContextNodeBase;

struct CombatBehaviorThread;

// Moves a behavior thread to the current node's parent node.
void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// Ends this node: the behavior thread it was given goes back to the parent node.
void CombatBehaviorTreeNode_Abort(CombatBehaviorTreeCreateContextNodeBase* node, CombatBehaviorThread* thread)
{
    CombatBehaviorThread_Ascend(thread);
}
}   // namespace f4m_1410cbbf0

// @f4 0x1410cbbf0
// CombatBehaviorTreeNode::SaveGame   combatbehaviortreenode.cpp:34
namespace f4m_1410cbc00 {
// Does nothing (an empty override or callback).
void CombatBehaviorTreeNode_SaveGame()
{
}
}   // namespace f4m_1410cbc00

// @f4 0x1410cbc00
// CombatBehaviorTreeNode::LoadGame   combatbehaviortreenode.cpp:35
namespace f4m_1410cbc10 {
// Does nothing (an empty override or callback).
void CombatBehaviorTreeNode_LoadGame()
{
}
}   // namespace f4m_1410cbc10

// @f4 0x1410cbc10
// CombatBehaviorTreeNode::Validate   combatbehaviortreenode.cpp:36
namespace f4m_1410cbc20 {
class CombatBehaviorTreeCreateContextNodeBase;

bool CombatBehaviorTreeNode_Validate(const CombatBehaviorTreeCreateContextNodeBase*)
{
    return true;
}
}   // namespace f4m_1410cbc20

// @f4 0x1410cbc20
// CombatBehaviorTreeNode::SetParent   combatbehaviortreenode.cpp:77
namespace f4m_1410cbc30 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void CombatBehaviorTreeNode_SetParent(UnkObject* self, void* value) {
    self->unk10 = value;
}
}   // namespace f4m_1410cbc30

// @f4 0x1410cbc30
// CombatBehaviorTreeWrapperNode::GetName   combatbehaviortreenode.cpp:220
namespace f4m_1410cbc40 {
// CombatBehaviorTreeWrapperNode_GetName: calls virtual function 1 of the object held at +0x28.
// src: reasoned (name unknown)
class Inner_1410cbc40 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08
};

struct Object_1410cbc40 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    Inner_1410cbc40* inner;  // 28

    void CombatBehaviorTreeWrapperNode_GetName();
};

void Object_1410cbc40::CombatBehaviorTreeWrapperNode_GetName()
{
    inner->Unk01();
}
}   // namespace f4m_1410cbc40

// @f4 0x1410cbc50
// CombatBehaviorTreeWrapperNode::Enter   combatbehaviortreenode.cpp:221
namespace f4m_1410cbc60 {
// CombatBehaviorTreeWrapperNode_Enter: calls virtual function 2 of the object held at +0x28.
// src: reasoned (name unknown)
class Inner_1410cbc60 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();  // 10
};

struct Object_1410cbc60 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    Inner_1410cbc60* inner;  // 28

    void CombatBehaviorTreeWrapperNode_Enter();
};

void Object_1410cbc60::CombatBehaviorTreeWrapperNode_Enter()
{
    inner->Unk02();
}
}   // namespace f4m_1410cbc60

// @f4 0x1410cbc70
// CombatBehaviorTreeWrapperNode::Exit   combatbehaviortreenode.cpp:222
namespace f4m_1410cbc80 {
// CombatBehaviorTreeWrapperNode_Exit: calls virtual function 3 of the object held at +0x28.
// src: reasoned (name unknown)
class Inner_1410cbc80 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();  // 18
};

struct Object_1410cbc80 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    Inner_1410cbc80* inner;  // 28

    void CombatBehaviorTreeWrapperNode_Exit();
};

void Object_1410cbc80::CombatBehaviorTreeWrapperNode_Exit()
{
    inner->Unk03();
}
}   // namespace f4m_1410cbc80

// @f4 0x1410cbc90
// CombatBehaviorTreeWrapperNode::Update   combatbehaviortreenode.cpp:223
namespace f4m_1410cbca0 {
// CombatBehaviorTreeWrapperNode_Update: calls virtual function 4 of the object held at +0x28.
// src: reasoned (name unknown)
class Inner_1410cbca0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();  // 20
};

struct Object_1410cbca0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    Inner_1410cbca0* inner;  // 28

    void CombatBehaviorTreeWrapperNode_Update();
};

void Object_1410cbca0::CombatBehaviorTreeWrapperNode_Update()
{
    inner->Unk04();
}
}   // namespace f4m_1410cbca0

// @f4 0x1410cbcb0
// CombatBehaviorTreeWrapperNode::Abort   combatbehaviortreenode.cpp:224
namespace f4m_1410cbcc0 {
// CombatBehaviorTreeWrapperNode_Abort: calls virtual function 5 of the object held at +0x28.
// src: reasoned (name unknown)
class Inner_1410cbcc0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();  // 28
};

struct Object_1410cbcc0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    Inner_1410cbcc0* inner;  // 28

    void CombatBehaviorTreeWrapperNode_Abort();
};

void Object_1410cbcc0::CombatBehaviorTreeWrapperNode_Abort()
{
    inner->Unk05();
}
}   // namespace f4m_1410cbcc0

// @f4 0x1410cbcd0
// CombatBehaviorTreeWrapperNode::SaveGame   combatbehaviortreenode.cpp:226
namespace f4m_1410cbce0 {
// CombatBehaviorTreeWrapperNode_SaveGame: calls virtual function 6 of the object held at +0x28.
// src: reasoned (name unknown)
class Inner_1410cbce0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();  // 30
};

struct Object_1410cbce0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    Inner_1410cbce0* inner;  // 28

    void CombatBehaviorTreeWrapperNode_SaveGame();
};

void Object_1410cbce0::CombatBehaviorTreeWrapperNode_SaveGame()
{
    inner->Unk06();
}
}   // namespace f4m_1410cbce0

// @f4 0x1410cbcf0
// CombatBehaviorTreeWrapperNode::LoadGame   combatbehaviortreenode.cpp:227
namespace f4m_1410cbd00 {
// CombatBehaviorTreeWrapperNode_LoadGame: calls virtual function 7 of the object held at +0x28.
// src: reasoned (name unknown)
class Inner_1410cbd00 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();  // 38
};

struct Object_1410cbd00 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    Inner_1410cbd00* inner;  // 28

    void CombatBehaviorTreeWrapperNode_LoadGame();
};

void Object_1410cbd00::CombatBehaviorTreeWrapperNode_LoadGame()
{
    inner->Unk07();
}
}   // namespace f4m_1410cbd00

// @f4 0x1410cbd10
// CombatBehaviorTreeWrapperNode::Validate   combatbehaviortreenode.cpp:233
namespace f4m_1410cbd20 {
// CombatBehaviorTreeWrapperNode_Validate: calls virtual function 8 of the object held at +0x28.
// src: reasoned (name unknown)
class Inner_1410cbd20 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();  // 40
};

struct Object_1410cbd20 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    Inner_1410cbd20* inner;  // 28

    void CombatBehaviorTreeWrapperNode_Validate();
};

void Object_1410cbd20::CombatBehaviorTreeWrapperNode_Validate()
{
    inner->Unk08();
}
}   // namespace f4m_1410cbd20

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

// @f4 0x1410cbdc0
// CombatBehaviorTreeRootNode::Abort   combatbehaviortreenode.cpp:236
namespace f4m_1410cbdd0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
};


void CombatBehaviorTreeRootNode_Abort(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s4();
    return;
}
}   // namespace f4m_1410cbdd0

// @f4 0x1410cbdd0
// CombatBehaviorTreeRootNode::Validate   combatbehaviortreenode.cpp:146
namespace f4m_1410cbde0 {
// Whether a node can be the root of a combat behavior tree: it has exactly one child (the count at +0x20) and no parent (+0x10).
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (CombatBehaviorTreeNode); the fields are named by their offset
class CombatBehaviorTreeNode
{
public:
    virtual ~CombatBehaviorTreeNode();

    unsigned char unknown008[0x8];
    CombatBehaviorTreeNode* unknown010;   // 010
    unsigned char unknown018[0x8];
    uint32_t unknown020;                  // 020
};

// src: RTTI (CombatBehaviorTreeRootNode)
class CombatBehaviorTreeRootNode : public CombatBehaviorTreeNode
{
public:
    bool CombatBehaviorTreeRootNode_Validate(const CombatBehaviorTreeNode* node);
};

bool CombatBehaviorTreeRootNode::CombatBehaviorTreeRootNode_Validate(const CombatBehaviorTreeNode* node)
{
    return node->unknown020 == 1 && !node->unknown010;
}
}   // namespace f4m_1410cbde0

// @f4 0x1410cbdf0
// CombatBehaviorTreeRootNode::SaveGame   combatbehaviortreenode.cpp:164
namespace f4m_1410cbe00 {
// Does nothing (an empty override or callback).
void CombatBehaviorTreeRootNode_SaveGame()
{
}
}   // namespace f4m_1410cbe00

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

// @f4 0x1410cbe50
// CombatBehaviorTreeRootNode::GetType   combatbehaviortreenode.cpp:237
namespace f4m_1410cbe60 {
struct FixedString;
void BSFixedString_ctor_2(FixedString* string, const char* text);

struct FixedString
{
    const char* text;

    explicit FixedString(const char* name) throw()
    {
        BSFixedString_ctor_2(this, name);
    }
};

extern FixedString DAT_145ad8ad0;
extern uint32_t DAT_145ad8ad8;
void GetClassType_2_destroy_type();

int atexit_f(void (*cleanup)());

FixedString* CombatBehaviorTreeRootNode_GetType()
{
    const uint32_t initialized = 1;
    if (!(DAT_145ad8ad8 & initialized))
    {
        DAT_145ad8ad8 |= initialized;
        FixedString* name = new (&DAT_145ad8ad0) FixedString("CombatBehaviorTreeRootNode");
        atexit_f(GetClassType_2_destroy_type);
    }
    return &DAT_145ad8ad0;
}
}   // namespace f4m_1410cbe60

// @f4 0x1410cbeb0
// CombatBehaviorTreeLinkNode::Enter   combatbehaviortreenode.cpp:183
namespace f4m_1410cbec0 {
extern uint8_t *CombatController_GetBehaviorTree(void *table, const void *key);
extern uint32_t CombatBehaviorThread_Descend_2(void *state, void *linkedNode);
extern uint32_t CombatBehaviorThread_Ascend(void *state);

// src: RTTI CombatBehaviorTreeLinkNode; reasoned resolution of a linked node.
uint32_t ResolveCombatBehaviorLink(const void *node, void *state) {
  uint8_t *data = static_cast<uint8_t *>(state);
  uint8_t *context = *reinterpret_cast<uint8_t **>(data + 0x158);
  void *table = *reinterpret_cast<void **>(context + 0x68);
  uint8_t *entry = CombatController_GetBehaviorTree(
      table, static_cast<const uint8_t *>(node) + 0x28);
  if (entry) {
    void *linkedNode = *reinterpret_cast<void **>(entry + 0x10);
    if (linkedNode)
      return CombatBehaviorThread_Descend_2(state, linkedNode);
  }
  *reinterpret_cast<uint32_t *>(data + 0x148) = 1;
  return CombatBehaviorThread_Ascend(state);
}
}   // namespace f4m_1410cbec0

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

// @f4 0x1410cbf70
// CombatBehaviorTreeLinkNode::GetType   combatbehaviortreenode.cpp:238
namespace f4m_1410cbf80 {
extern int DAT_145ad8ae8;
extern unsigned char DAT_145ad8ae0[];
void BSFixedString_ctor_2(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_2();

void* CombatBehaviorTreeLinkNode_GetType()
{
    if ((DAT_145ad8ae8 & 1) == 0)
    {
        DAT_145ad8ae8 = DAT_145ad8ae8 | 1;
        BSFixedString_ctor_2(DAT_145ad8ae0, "CombatBehaviorTreeLinkNode");
        atexit_f(GetClassType_2_destroy_type_2);
    }
    return DAT_145ad8ae0;
}
}   // namespace f4m_1410cbf80

// @f4 0x1410cbfe0
// <lambda_2660f22548c835875886a969dba77937>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1410cbff0 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_2660f225_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1410cbff0

// @f4 0x1410cc060
// <lambda_aad59316837a9258307e3034c6ddd2a4>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1410cc070 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_aad59316_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1410cc070

// @f4 0x1410cc0f0
// <lambda_c8794a270beba40dfebd13b82ca78886>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1410cc100 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_c8794a27_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1410cc100

// @f4 0x1410cc110
// <lambda_c8794a270beba40dfebd13b82ca78886>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1410cc120 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_c8794a27(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1410cc120

// @f4 0x1410cc160
// <lambda_96a1ecbf64cee0af8e2c8ce9a4a5a1fc>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1410cc170 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1410cc170 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1410cc170 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1410cc170* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry1410cc170* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_96a1ecbf_op_call(void* context, Entry1410cc170** item)
{
    EntryManager1410cc170* manager = DAT_1438ccfd0;
    Entry1410cc170* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1410cc170

// @f4 0x1410cc1b0
// <lambda_96a1ecbf64cee0af8e2c8ce9a4a5a1fc>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1410cc1c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_96a1ecbf(ManagedObject* const& object)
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
}   // namespace f4m_1410cc1c0

// @f4 0x1410cc2b0
// CombatBehaviorStack::StoreData<CombatBehaviorTreeNode const *>   combatbehaviorstack.inl:150
namespace f4m_1410cc2c0 {
struct CombatBehaviorTreeNode;

typedef const CombatBehaviorTreeNode* NodePtr;

class CombatBehaviorStack {
public:
    void CheckBuffer(uint32_t size);
    void CombatBehaviorStack_StoreData(const NodePtr* data);

    void* m_buffer;
    uint32_t m_capacity;
    uint32_t m_size;
};

void CombatBehaviorStack::CombatBehaviorStack_StoreData(const NodePtr* data)
{
    uint32_t newSize = m_size + sizeof(NodePtr);
    CheckBuffer(newSize);
    uint32_t pos = m_size;
    m_size = newSize;
    NodePtr* __restrict dest = (NodePtr*)((char*)m_buffer + pos);
    *dest = *data;
}
}   // namespace f4m_1410cc2c0

// @f4 0x1410cc300
// CombatBehaviorTreeNode::`scalar deleting destructor'
namespace f4m_1410cc310 {
extern "C" const void* const DAT_142d66718[];

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

struct DeletingMember_1410cc310
{
    virtual ~DeletingMember_1410cc310();
};

// src: RTTI
class BSFixedString
{
public:
    uint64_t unk00;                         
    ~BSFixedString();
};

struct Object_1410cc310
{
    const void* const* vtable;              
    BSFixedString name;                     
    uint64_t unk10;                         
    DeletingMember_1410cc310** children;    
    uint32_t childCount;                    
};
void MemoryManager_UpdateInitState(void*,int*);
void MemoryManager_Deallocate(uint64_t* heap, Object_1410cc310* object, int mode);

Object_1410cc310* CombatBehaviorTreeNode_scalar_deleting_destructor(Object_1410cc310* object, uint32_t flags)
{
    object->vtable = DAT_142d66718;

    for (uint32_t index = 0; index < object->childCount; ++index)
    {
        DeletingMember_1410cc310* child = object->children[index];
        if (child)
            delete child;
    }

    object->name.~BSFixedString();

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState((void*)reinterpret_cast<uint64_t*>(&DAT_1438cc980), &DAT_1438cce00);
        MemoryManager_Deallocate(reinterpret_cast<uint64_t*>(&DAT_1438cc980), object, 0);
    }
    return object;
}
}   // namespace f4m_1410cc310

// @f4 0x1410cc3a0
// CombatBehaviorTreeLinkNode::GetClassType   combatbehaviortreenode.h:314
namespace f4m_1410cc3b0 {
extern int DAT_145ad8ae8;
extern unsigned char DAT_145ad8ae0[];
void BSFixedString_ctor_2(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_2();

void* CombatBehaviorTreeLinkNode_GetClassType()
{
    if ((DAT_145ad8ae8 & 1) == 0)
    {
        DAT_145ad8ae8 = DAT_145ad8ae8 | 1;
        BSFixedString_ctor_2(DAT_145ad8ae0, "CombatBehaviorTreeLinkNode");
        atexit_f(GetClassType_2_destroy_type_2);
    }
    return DAT_145ad8ae0;
}
}   // namespace f4m_1410cc3b0

// @f4 0x1410cc400
// CombatBehaviorTreeRootNode::GetClassType   combatbehaviortreenode.h:301
namespace f4m_1410cc410 {
extern int DAT_145ad8ad8;
extern unsigned char DAT_145ad8ad0[];
void BSFixedString_ctor_2(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_3();

void* CombatBehaviorTreeRootNode_GetClassType()
{
    if ((DAT_145ad8ad8 & 1) == 0)
    {
        DAT_145ad8ad8 = DAT_145ad8ad8 | 1;
        BSFixedString_ctor_2(DAT_145ad8ad0, "CombatBehaviorTreeRootNode");
        atexit_f(GetClassType_2_destroy_type_3);
    }
    return DAT_145ad8ad0;
}
}   // namespace f4m_1410cc410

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

// @f4 0x142abc3e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142abc3f0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142abc3f0

// @f4 0x142abc3f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142abc400 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142abc400

// @f4 0x142abc400
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142abc410 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142abc410

// @f4 0x142abc410
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142abc420 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142abc420

// @f4 0x142abc430
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142abc440 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142abc440

// @f4 0x142abc450
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142abc460 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142abc460

// @f4 0x142abc460
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142abc470 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142abc470

// @f4 0x142abc480
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142abc490 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142abc490

// @f4 0x142abc4a0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142abc4b0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142abc4b0

// @f4 0x142abc4c0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142abc4d0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142abc4d0

// @f4 0x142abc4e0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142abc4f0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ad8ac4;
extern float DAT_145ad8ac8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145ad8ac4 = fBS2HkScaleSC_f;
	DAT_145ad8ac8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142abc4f0

// @f4 0x142abc510
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142abc520 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ad8ab4;
extern float DAT_145ad8ab8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145ad8ab4 = fHk2BSScaleSC;
	DAT_145ad8ab8 = fHk2BSScaleSC;
}
}   // namespace f4m_142abc520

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

// @f4 0x142beb730
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142beb740 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142beb740

// @f4 0x142beb740
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142beb750 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142beb750

// @f4 0x142beb750
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142beb760 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142beb760

// @f4 0x142beb760
// `CombatBehaviorTreeLinkNode::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142beb770 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad8ae0;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_2() { BSFixedString_dtor(&DAT_145ad8ae0); }
}   // namespace f4m_142beb770

// @f4 0x142beb770
// `CombatBehaviorTreeRootNode::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142beb780 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad8ad0;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_3() { BSFixedString_dtor(&DAT_145ad8ad0); }
}   // namespace f4m_142beb780
